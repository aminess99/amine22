"""
Habibi-TTS API server on Modal (serverless GPU).

Deploy (from the Replit Shell or any terminal):
    pip install modal
    modal setup
    modal secret create habibi-api-key API_KEY=<choose-a-long-random-key>
    modal deploy habibi_api.py

Endpoints (all need header  x-api-key: <API_KEY>):
    GET  /health
    GET  /voices                       -> list of saved voices and allowed dialects
    POST /tts        JSON              -> audio/wav
         {"text": "...", "dialect": "EGY", "voice": "karim", "speed": 1.0}
    POST /tts-clone  multipart/form    -> audio/wav
         fields: text, dialect, ref_text, speed ; file: ref_audio

    dialect "MAR_FT" = our Moroccan model fine-tuned on our own voice data
    (checkpoint from the "habibi-finetune" volume, see training/train_modal.py).

Licensing: only the Specialized checkpoints released under Apache-2.0
(MSA, EGY, IRQ, MAR, ALG) are enabled, so the API can be used commercially.
The Unified / SAU / UAE checkpoints are CC-BY-NC-SA and are NOT exposed here.
"""

import io
import json
import os
import tempfile
import threading

import modal

image = (
    modal.Image.debian_slim(python_version="3.11")
    .apt_install("ffmpeg")
    .pip_install(
        "habibi-tts",
        "torch==2.8.0",
        "torchaudio==2.8.0",
        "torchvision==0.23.0",
        "fastapi[standard]",
        "python-multipart",
    )
    .env({"HF_HOME": "/cache/hf", "CACHED_PATH_CACHE_ROOT": "/cache/cached_path", "TORCH_HOME": "/cache/torch"})
    .add_local_dir(os.path.join(os.path.dirname(__file__), "voices"), "/voices")
    .add_local_dir(os.path.join(os.path.dirname(__file__), "web"), "/web")
)

app = modal.App("habibi-tts-api")
cache = modal.Volume.from_name("habibi-tts-cache", create_if_missing=True)
# Fine-tuned checkpoints written by training/train_modal.py
finetune = modal.Volume.from_name("habibi-finetune", create_if_missing=True)

# Commercial-use (Apache-2.0) specialized checkpoints and their training steps.
DIALECT_STEPS = {"MSA": 200000, "EGY": 100000, "IRQ": 100000, "MAR": 100000, "ALG": 100000}
# Our own fine-tuned models: name -> (checkpoint on the finetune volume, base dialect for the vocab)
FINETUNED = {"MAR_FT": ("/ft/ckpts/tamgharbit/model_last.pt", "MAR")}
ALL_DIALECTS = list(DIALECT_STEPS) + list(FINETUNED)
MAX_TEXT_CHARS = 3000


@app.cls(
    image=image,
    gpu="L4",
    volumes={"/cache": cache, "/ft": finetune},
    secrets=[modal.Secret.from_name("habibi-api-key")],
    scaledown_window=300,  # keep the GPU warm 5 min after the last request
    timeout=600,
    max_containers=3,  # at most 3 GPUs at once (cost cap); raise it for more traffic
    # min_containers=1,  # uncomment to keep one GPU always on (no cold start, paid 24/7)
)
@modal.concurrent(max_inputs=5)  # one GPU accepts 5 requests; they queue on the GPU lock
class HabibiTTS:
    @modal.enter()
    def setup(self):
        from importlib.resources import files

        import torch
        from f5_tts.infer.utils_infer import load_vocoder, preprocess_ref_audio_text
        from omegaconf import OmegaConf

        self.device = "cuda" if torch.cuda.is_available() else "cpu"
        self.model_cfg = OmegaConf.load(str(files("f5_tts").joinpath("configs/F5TTS_v1_Base.yaml")))
        self.vocoder_name = self.model_cfg.model.mel_spec.mel_spec_type
        self.vocoder = load_vocoder(vocoder_name=self.vocoder_name, device=self.device)
        self.models = {}
        self.lock = threading.Lock()

        # Saved voices: /voices/voices.json -> {"name": {"file": "x.wav", "text": "transcript"}}
        self.voices = {}
        cfg_path = "/voices/voices.json"
        if os.path.exists(cfg_path):
            with open(cfg_path, encoding="utf-8") as f:
                for name, v in json.load(f).items():
                    path = os.path.join("/voices", v["file"])
                    if os.path.exists(path):
                        self.voices[name] = preprocess_ref_audio_text(path, v["text"])
        print(f"Loaded voices: {list(self.voices)}")

    def _model(self, dialect):
        if dialect not in self.models:
            from cached_path import cached_path
            from f5_tts.infer.utils_infer import load_model
            from hydra.utils import get_class

            if dialect in FINETUNED:
                ckpt, base = FINETUNED[dialect]
                if not os.path.exists(ckpt):
                    raise FileNotFoundError(f"fine-tuned checkpoint not found: {ckpt}")
            else:
                base = dialect
                step = DIALECT_STEPS[dialect]
                ckpt = str(cached_path(f"hf://SWivid/Habibi-TTS/Specialized/{dialect}/model_{step}.safetensors"))
            vocab = str(cached_path(f"hf://SWivid/Habibi-TTS/Specialized/{base}/vocab.txt"))
            model_cls = get_class(f"f5_tts.model.{self.model_cfg.model.backbone}")
            self.models[dialect] = load_model(
                model_cls,
                self.model_cfg.model.arch,
                ckpt,
                mel_spec_type=self.vocoder_name,
                vocab_file=vocab,
                device=self.device,
            )
            cache.commit()
        return self.models[dialect]

    def _synthesize(self, text, dialect, ref_audio, ref_text, speed):
        import soundfile as sf
        from habibi_tts.infer.utils_infer import infer_process

        with self.lock:
            wave, sr, _ = infer_process(
                ref_audio,
                ref_text,
                text,
                self._model(dialect),
                self.vocoder,
                mel_spec_type=self.vocoder_name,
                speed=speed,
                device=self.device,
                dialect_id=None,  # specialized models take no dialect id
            )
        buf = io.BytesIO()
        sf.write(buf, wave, sr, format="WAV")
        return buf.getvalue()

    @modal.asgi_app()
    def web(self):
        from fastapi import FastAPI, File, Form, Header, HTTPException, UploadFile
        from fastapi.middleware.cors import CORSMiddleware
        from fastapi.responses import FileResponse, Response
        from pydantic import BaseModel

        api = FastAPI(title="Habibi-TTS API")
        api.add_middleware(CORSMiddleware, allow_origins=["*"], allow_methods=["*"], allow_headers=["*"])

        def check(key, text, dialect, speed):
            if key != os.environ["API_KEY"]:
                raise HTTPException(401, "invalid api key")
            if dialect not in ALL_DIALECTS:
                raise HTTPException(400, f"dialect must be one of {ALL_DIALECTS}")
            if not text.strip() or len(text) > MAX_TEXT_CHARS:
                raise HTTPException(400, f"text must be 1..{MAX_TEXT_CHARS} characters")
            if not 0.5 <= speed <= 2.0:
                raise HTTPException(400, "speed must be between 0.5 and 2.0")

        class TTSRequest(BaseModel):
            text: str
            dialect: str = "MSA"
            voice: str
            speed: float = 1.0

        @api.get("/", include_in_schema=False)
        def site():
            return FileResponse("/web/index.html", media_type="text/html")

        @api.get("/health")
        def health():
            return {"ok": True}

        @api.get("/voices")
        def voices(x_api_key: str = Header(None)):
            if x_api_key != os.environ["API_KEY"]:
                raise HTTPException(401, "invalid api key")
            return {"voices": list(self.voices), "dialects": ALL_DIALECTS}

        @api.post("/tts")
        def tts(req: TTSRequest, x_api_key: str = Header(None)):
            check(x_api_key, req.text, req.dialect, req.speed)
            if req.voice not in self.voices:
                raise HTTPException(404, f"unknown voice; available: {list(self.voices)}")
            ref_audio, ref_text = self.voices[req.voice]
            audio = self._synthesize(req.text, req.dialect, ref_audio, ref_text, req.speed)
            return Response(audio, media_type="audio/wav")

        @api.post("/tts-clone")
        def tts_clone(
            text: str = Form(...),
            dialect: str = Form("MSA"),
            ref_text: str = Form(""),
            speed: float = Form(1.0),
            ref_audio: UploadFile = File(...),
            x_api_key: str = Header(None),
        ):
            from f5_tts.infer.utils_infer import preprocess_ref_audio_text

            check(x_api_key, text, dialect, speed)
            suffix = os.path.splitext(ref_audio.filename or "")[1] or ".wav"
            with tempfile.NamedTemporaryFile(suffix=suffix, delete=False) as tmp:
                tmp.write(ref_audio.file.read())
            try:
                ra, rt = preprocess_ref_audio_text(tmp.name, ref_text)
                audio = self._synthesize(text, dialect, ra, rt, speed)
            finally:
                os.unlink(tmp.name)
            return Response(audio, media_type="audio/wav")

        return api
