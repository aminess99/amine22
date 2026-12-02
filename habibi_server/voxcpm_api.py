"""
VoxCPM2 TTS API on Modal (Apache-2.0, 48 kHz, voice cloning + text style control).

Deploy (Replit Shell, inside habibi_server/):
    python3 -m modal deploy voxcpm_api.py

Uses the same secret as the Habibi server (habibi-api-key / API_KEY).

Endpoints (header  x-api-key: <API_KEY>):
    GET  /health
    POST /tts-clone   multipart: text, [style], [ref_text], [seed], [cfg], [model], file ref_audio  -> audio/wav
          - model "darija" (default, our LoRA if trained) or "base" (original VoxCPM2)
          - with ref_text  -> "ultimate cloning" (closest to the reference voice)
          - without        -> "controllable cloning" (style in parentheses works best here)
    POST /tts-design  JSON {"text": "...", "description": "young man, energetic advertising voice", "seed": 1}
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
    .apt_install("git")
    # same code as the trainer (training/train_voxcpm_modal.py), so LoRA checkpoints load
    .run_commands("git clone --depth 1 https://github.com/OpenBMB/VoxCPM.git /voxcpm", "pip install -e /voxcpm")
    .pip_install("fastapi[standard]", "python-multipart", "soundfile")
    .env({"HF_HOME": "/cache/hf", "MODELSCOPE_CACHE": "/cache/modelscope"})
    .add_local_dir(os.path.join(os.path.dirname(__file__), "voices"), "/voices")
    .add_local_dir(os.path.join(os.path.dirname(__file__), "web_voxcpm"), "/web")
)

app = modal.App("voxcpm-api")
cache = modal.Volume.from_name("voxcpm-cache", create_if_missing=True)
# LoRA fine-tuned on our Darija data (training/train_voxcpm_modal.py)
finetune = modal.Volume.from_name("voxcpm-finetune", create_if_missing=True)
LORA_DIR = "/vft/ckpts/darija/latest"
MAX_TEXT_CHARS = 2000


@app.cls(
    image=image,
    gpu="L4",
    volumes={"/cache": cache, "/vft": finetune},
    secrets=[modal.Secret.from_name("habibi-api-key")],
    scaledown_window=300,
    timeout=600,
    max_containers=3,
)
@modal.concurrent(max_inputs=5)
class VoxCPMTTS:
    @modal.enter()
    def setup(self):
        from voxcpm import VoxCPM

        self.has_lora = os.path.exists(os.path.join(LORA_DIR, "lora_config.json"))
        base = "/vft/VoxCPM2" if os.path.exists("/vft/VoxCPM2/config.json") else "openbmb/VoxCPM2"
        kwargs = {"lora_weights_path": LORA_DIR} if self.has_lora else {}
        self.model = VoxCPM.from_pretrained(base, load_denoiser=False, optimize=False, **kwargs)
        print(f"base={base} darija_lora={self.has_lora}")
        # saved reference voices (same voices/ folder as the Habibi server)
        self.voices = {}
        if os.path.exists("/voices/voices.json"):
            for name, v in json.load(open("/voices/voices.json", encoding="utf-8")).items():
                if os.path.exists(os.path.join("/voices", v["file"])):
                    self.voices[name] = (os.path.join("/voices", v["file"]), v["text"])
        self.sr = self.model.tts_model.sample_rate
        self.lock = threading.Lock()
        cache.commit()

    def _wav(self, wav):
        import soundfile as sf

        buf = io.BytesIO()
        sf.write(buf, wav, self.sr, format="WAV")
        return buf.getvalue()

    @modal.asgi_app()
    def web(self):
        from fastapi import FastAPI, File, Form, Header, HTTPException, UploadFile
        from fastapi.middleware.cors import CORSMiddleware
        from fastapi.responses import FileResponse, Response
        from pydantic import BaseModel

        api = FastAPI(title="VoxCPM2 API")
        api.add_middleware(CORSMiddleware, allow_origins=["*"], allow_methods=["*"], allow_headers=["*"])

        @api.get("/", include_in_schema=False)
        def site():
            return FileResponse("/web/index.html", media_type="text/html")

        def check(key, text):
            if key != os.environ["API_KEY"]:
                raise HTTPException(401, "invalid api key")
            if not text.strip() or len(text) > MAX_TEXT_CHARS:
                raise HTTPException(400, f"text must be 1..{MAX_TEXT_CHARS} characters")

        @api.get("/health")
        def health():
            return {"ok": True, "sample_rate": self.sr, "models": ["base"] + (["darija"] if self.has_lora else []),
                    "voices": list(self.voices)}

        @api.post("/tts-clone")
        def tts_clone(
            text: str = Form(...),
            style: str = Form(""),
            ref_text: str = Form(""),
            seed: int = Form(42),
            cfg: float = Form(2.0),
            model: str = Form("darija"),
            voice: str = Form(""),
            ref_audio: UploadFile = File(None),
            x_api_key: str = Header(None),
        ):
            check(x_api_key, text)
            if ref_audio is None:
                if voice not in self.voices:
                    raise HTTPException(400, f"send ref_audio or a saved voice: {list(self.voices)}")
                path, saved_text = self.voices[voice]
                # style works only in "controllable cloning" (no transcript); otherwise use the
                # transcript for the closest copy of the voice ("ultimate cloning")
                ref_text = ref_text or ("" if style.strip() else saved_text)
                with open(path, "rb") as f:
                    data = f.read()
                suffix = ".wav"
            else:
                data = ref_audio.file.read()
                suffix = os.path.splitext(ref_audio.filename or "")[1] or ".wav"
            with tempfile.NamedTemporaryFile(suffix=suffix, delete=False) as tmp:
                tmp.write(data)
            full_text = f"({style}){text}" if style.strip() else text
            kwargs = {"text": full_text, "reference_wav_path": tmp.name, "cfg_value": cfg,
                      "inference_timesteps": 10, "seed": seed}
            if ref_text.strip():
                kwargs.update(prompt_wav_path=tmp.name, prompt_text=ref_text)
            try:
                with self.lock:
                    if self.has_lora:
                        self.model.set_lora_enabled(model == "darija")
                    wav = self.model.generate(**kwargs)
            finally:
                os.unlink(tmp.name)
            return Response(self._wav(wav), media_type="audio/wav")

        class DesignRequest(BaseModel):
            text: str
            description: str
            seed: int = 42
            cfg: float = 2.0
            # the Darija LoRA was trained on one speaker and pulls designed voices toward him,
            # so voice design uses the original model by default
            model: str = "base"

        @api.post("/tts-design")
        def tts_design(req: DesignRequest, x_api_key: str = Header(None)):
            check(x_api_key, req.text)
            with self.lock:
                if self.has_lora:
                    self.model.set_lora_enabled(req.model == "darija")
                wav = self.model.generate(
                    text=f"({req.description}){req.text}", cfg_value=req.cfg, inference_timesteps=10, seed=req.seed
                )
            return Response(self._wav(wav), media_type="audio/wav")

        return api
