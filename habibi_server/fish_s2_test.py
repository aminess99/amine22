"""
Fish Audio S2-Pro on Modal, for RESEARCH / COMPARISON ONLY.

License: Fish Audio Research License: non-commercial use only. Do NOT put this model on the
paid website without buying a commercial license from Fish Audio (business@fish.audio).

Deploy once (Replit Shell, inside habibi_server/):
    python3 -m modal deploy fish_s2_test.py

Endpoint (header x-api-key: <API_KEY>, same secret as the other servers):
    POST /tts-clone  multipart: text, ref_text, seed ; file ref_audio   -> audio/wav
(same shape as the Habibi / VoxCPM servers, so training/evaluate.py works on it unchanged)
Stop it after the test:  python3 -m modal app stop fish-s2-test
"""

import os

import modal

image = (
    modal.Image.debian_slim(python_version="3.11")
    .apt_install("git", "ffmpeg", "portaudio19-dev", "build-essential", "libsndfile1")
    .run_commands(
        "git clone --depth 1 https://github.com/fishaudio/fish-speech.git /fish",
        "cd /fish && pip install -e . && pip install huggingface_hub requests fastapi[standard] python-multipart",
    )
    .env({"HF_HOME": "/ckpt/hf"})
)

app = modal.App("fish-s2-test")
ckpt = modal.Volume.from_name("fish-s2-cache", create_if_missing=True)
S2 = "/ckpt/s2-pro"
FISH = "http://127.0.0.1:8080"


@app.cls(
    image=image,
    gpu="L4",
    volumes={"/ckpt": ckpt},
    secrets=[modal.Secret.from_name("habibi-api-key")],
    timeout=1800,
    scaledown_window=120,
    max_containers=1,
)
@modal.concurrent(max_inputs=4)
class FishS2:
    @modal.enter()
    def start(self):
        import subprocess
        import time

        import requests
        from huggingface_hub import snapshot_download

        if not os.path.exists(f"{S2}/codec.pth"):
            snapshot_download("fishaudio/s2-pro", local_dir=S2)
            ckpt.commit()
        self.proc = subprocess.Popen(
            ["python", "tools/api_server.py", "--listen", "127.0.0.1:8080",
             "--llama-checkpoint-path", S2, "--decoder-checkpoint-path", f"{S2}/codec.pth",
             "--decoder-config-name", "modded_dac_vq"],
            cwd="/fish",
        )
        for _ in range(900):
            try:
                if requests.get(f"{FISH}/v1/health", timeout=5).ok:
                    break
            except Exception:
                pass
            if self.proc.poll() is not None:
                raise RuntimeError("fish api_server exited")
            time.sleep(1)
        print("S2-Pro ready")

    @modal.asgi_app()
    def web(self):
        import ormsgpack
        import requests
        from fastapi import FastAPI, File, Form, Header, HTTPException, UploadFile
        from fastapi.responses import Response

        api = FastAPI(title="Fish S2 test")

        @api.get("/health")
        def health():
            return {"ok": True}

        @api.post("/tts-clone")
        def tts_clone(
            text: str = Form(...),
            ref_text: str = Form(...),
            seed: int = Form(42),
            ref_audio: UploadFile = File(...),
            x_api_key: str = Header(None),
        ):
            if x_api_key != os.environ["API_KEY"]:
                raise HTTPException(401, "invalid api key")
            payload = {"text": text, "references": [{"audio": ref_audio.file.read(), "text": ref_text}],
                       "format": "wav", "seed": seed, "normalize": False}
            r = requests.post(f"{FISH}/v1/tts", data=ormsgpack.packb(payload),
                              headers={"Content-Type": "application/msgpack"}, timeout=600)
            if not r.ok:
                raise HTTPException(502, f"fish error {r.status_code}: {r.text[:300]}")
            return Response(r.content, media_type="audio/wav")

        return api
