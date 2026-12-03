"""
ACE-Step 1.5 (MIT) song generation on Modal: lyrics + style -> full song with vocals.

Deploy (Replit Shell, inside habibi_server/):
    python3 -m modal deploy music_api.py

Uses the same secret as the other servers (habibi-api-key / API_KEY).
First start downloads the models (~10 GB) into the "acestep-cache" volume; later starts reuse them.

Our endpoints (header x-api-key: <API_KEY>):
    GET  /                      web page
    GET  /health
    POST /song   JSON {"lyrics": "...", "style": "moroccan chaabi, male vocal, violin",
                       "language": "ar", "duration": 60, "seed": -1}   -> {"task_id": "..."}
    GET  /song/{task_id}        -> {"status": "running" | "done" | "failed", "audio": "/audio?path=..."}
    GET  /audio?path=...        -> audio/mpeg
Inside the container the official ACE-Step REST server runs on 127.0.0.1:8001; we only proxy it.
"""

import json
import os
import subprocess
import time

import modal

ACE_GIT = "https://github.com/ace-step/ACE-Step-1.5.git"
here = os.path.dirname(os.path.abspath(__file__))

image = (
    modal.Image.debian_slim(python_version="3.11")
    .apt_install("git", "ffmpeg", "libsndfile1", "build-essential", "curl")
    .pip_install("uv", "fastapi[standard]", "httpx")
    .run_commands(
        f"git clone --depth 1 {ACE_GIT} /app",
        "cd /app && uv sync --frozen --no-dev --python python3.11",
    )
    .env({
        "ACESTEP_CHECKPOINTS_DIR": "/ckpt",
        "HF_HOME": "/ckpt/hf",
        "ACESTEP_CONFIG_PATH": "acestep-v15-turbo",
        "ACESTEP_LM_MODEL_PATH": "acestep-5Hz-lm-1.7B",
        "ACESTEP_INIT_LLM": "true",
        "ACESTEP_NO_INIT": "false",  # load models at startup, not on the first request
        "ACESTEP_LM_BACKEND": "pt",
        "ACESTEP_PROJECT_ROOT": "/app",
        "TOKENIZERS_PARALLELISM": "false",
    })
    .add_local_dir(os.path.join(here, "web_music"), "/web")
)

app = modal.App("music-api")
ckpt = modal.Volume.from_name("acestep-cache", create_if_missing=True)
ACE = "http://127.0.0.1:8001"


@app.cls(
    image=image,
    gpu="L4",
    volumes={"/ckpt": ckpt},
    secrets=[modal.Secret.from_name("habibi-api-key")],
    scaledown_window=300,
    timeout=1800,
    max_containers=2,
)
@modal.concurrent(max_inputs=10)
class Music:
    @modal.enter()
    def start(self):
        import httpx

        env = dict(os.environ, ACESTEP_API_KEY=os.environ["API_KEY"], ACESTEP_API_HOST="127.0.0.1")
        self.proc = subprocess.Popen(
            ["/app/.venv/bin/python", "-m", "acestep.api_server", "--host", "127.0.0.1", "--port", "8001"],
            cwd="/app", env=env,
        )
        for _ in range(1500):  # up to ~25 min on the very first start (model download)
            try:
                h = httpx.get(f"{ACE}/health", timeout=5).json()["data"]
                if h.get("models_initialized"):
                    print("health:", h)
                    break
            except Exception:
                pass
            if self.proc.poll() is not None:
                raise RuntimeError("ACE-Step server exited during startup")
            time.sleep(1)
        ckpt.commit()
        print("ACE-Step ready")

    @modal.exit()
    def stop(self):
        self.proc.terminate()

    @modal.asgi_app()
    def web(self):
        import httpx
        from fastapi import FastAPI, Header, HTTPException
        from fastapi.middleware.cors import CORSMiddleware
        from fastapi.responses import FileResponse, Response
        from pydantic import BaseModel

        api = FastAPI(title="Music API")
        api.add_middleware(CORSMiddleware, allow_origins=["*"], allow_methods=["*"], allow_headers=["*"])
        auth = {"Authorization": f"Bearer {os.environ['API_KEY']}"}

        def check(key):
            if key != os.environ["API_KEY"]:
                raise HTTPException(401, "invalid api key")

        @api.get("/", include_in_schema=False)
        def site():
            return FileResponse("/web/index.html", media_type="text/html")

        @api.get("/health")
        def health():
            return {"ok": True}

        class Song(BaseModel):
            lyrics: str = ""
            style: str
            language: str = "ar"
            duration: float = 60
            seed: int = -1
            instrumental: bool = False

        @api.post("/song")
        def song(req: Song, x_api_key: str = Header(None)):
            check(x_api_key)
            if not 10 <= req.duration <= 240:
                raise HTTPException(400, "duration must be 10..240 seconds")
            if len(req.lyrics) > 4000 or len(req.style) > 500:
                raise HTTPException(400, "lyrics max 4000 chars, style max 500")
            body = {
                "prompt": req.style,
                "lyrics": "[Instrumental]" if req.instrumental or not req.lyrics.strip() else req.lyrics,
                "vocal_language": req.language,
                "audio_duration": req.duration,
                "thinking": True,
                "audio_format": "mp3",
                "batch_size": 1,
            }
            if req.seed >= 0:
                body.update(seed=req.seed, use_random_seed=False)
            r = httpx.post(f"{ACE}/release_task", json=body, headers=auth, timeout=60)
            data = r.json()
            if r.status_code != 200 or not data.get("data"):
                raise HTTPException(502, f"ACE-Step error: {data.get('error') or r.text[:300]}")
            return {"task_id": data["data"]["task_id"]}

        @api.get("/song/{task_id}")
        def status(task_id: str, x_api_key: str = Header(None)):
            check(x_api_key)
            r = httpx.post(f"{ACE}/query_result", json={"task_id_list": [task_id]}, headers=auth, timeout=60)
            items = (r.json().get("data") or [])
            if not items:
                return {"status": "running"}
            it = items[0]
            if it.get("status") == 2:
                return {"status": "failed", "error": str(it.get("result"))[:500]}
            if it.get("status") != 1:
                return {"status": "running"}
            res = it.get("result")
            res = json.loads(res) if isinstance(res, str) else res
            first = res[0] if isinstance(res, list) else res
            return {"status": "done", "audio": first["file"].replace("/v1/audio", "/audio", 1),
                    "metas": first.get("metas")}

        @api.get("/audio")
        def audio(path: str, key: str = ""):
            check(key)  # passed as query so an <audio> tag can play it
            r = httpx.get(f"{ACE}/v1/audio", params={"path": path}, headers=auth, timeout=120)
            if r.status_code != 200:
                raise HTTPException(r.status_code, "audio not found")
            return Response(r.content, media_type=r.headers.get("content-type", "audio/mpeg"))

        return api
