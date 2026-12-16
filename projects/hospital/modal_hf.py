"""Render hf/ (HyperFrames) on Modal, split by time ranges, then concat + mux the mixed audio.

    modal run modal_hf.py::full --chunks 12          -> out_hf/hospital_final.mp4
    modal run modal_hf.py::part --start 0 --end 40   -> out_hf/part_0_40.mp4 (preview)
"""
import json
import subprocess
import time
from pathlib import Path

import modal

HERE = Path(__file__).resolve().parent
OUT = HERE / "out_hf"
app = modal.App("hospital-hf")
image = (
    modal.Image.from_registry("node:22-bookworm-slim", add_python="3.12")
    .apt_install("ffmpeg", "ca-certificates", "fonts-noto-core", "fonts-noto-color-emoji", "libnss3", "libnspr4", "libatk1.0-0",
                 "libatk-bridge2.0-0", "libcups2", "libdrm2", "libxkbcommon0", "libatspi2.0-0", "libxcomposite1", "libxdamage1",
                 "libxfixes3", "libxrandr2", "libgbm1", "libpango-1.0-0", "libcairo2", "libasound2")
    .env({"HYPERFRAMES_NO_TELEMETRY": "1", "HYPERFRAMES_NO_UPDATE_CHECK": "1", "HYPERFRAMES_SKIP_SKILLS": "1"})
    .run_commands("mkdir -p /deps && cd /deps && npm init -y >/dev/null && npm install --no-audit --no-fund hyperframes@0.10.41",
                  "cd /deps && npx hyperframes browser ensure")
    .add_local_dir(HERE / "hf", "/proj/hf", ignore=[".hyperframes", "renders", "*.mp4.tmp", "fxtest.mp4"])
)


@app.function(image=image, cpu=8, memory=16384, timeout=3 * 3600, min_containers=0, scaledown_window=60)
def chunk(start: float, end: float):
    out = f"/tmp/c_{start:.0f}.mp4"
    nm = Path("/proj/hf/node_modules")
    if not nm.exists():
        nm.symlink_to("/deps/node_modules")
    t0 = time.time()
    p = subprocess.run(["npx", "hyperframes", "render", "--start", str(start), "--end", str(end), "--workers", "6", "--quiet", "-o", out],
                       cwd="/proj/hf", capture_output=True, text=True)
    if p.returncode:
        raise RuntimeError(p.stderr[-3000:] or p.stdout[-3000:])
    return Path(out).read_bytes(), time.time() - t0


def _assemble(parts, dst):
    lst = OUT / "list.txt"
    lst.write_text("".join(f"file '{p.resolve()}'\n" for p in parts))
    v = OUT / "video_only.mp4"
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "concat", "-safe", "0", "-i", str(lst), "-an", "-c", "copy", str(v)], check=True)
    return v


@app.local_entrypoint()
def part(start: float = 0, end: float = 40):
    OUT.mkdir(exist_ok=True)
    data, dt = chunk.remote(start, end)
    p = OUT / f"part_{start:.0f}_{end:.0f}.mp4"; p.write_bytes(data)
    print(f"{p} in {dt:.0f}s")


@app.local_entrypoint()
def full(chunks: int = 12):
    OUT.mkdir(exist_ok=True)
    D = json.load(open(HERE / "plan.json"))["DUR"]
    b = [round(i * D / chunks) for i in range(chunks + 1)]; b[-1] = D
    t0 = time.time()
    res = list(chunk.starmap([(b[i], b[i + 1]) for i in range(chunks)]))
    parts = []
    for i, (data, dt) in enumerate(res):
        p = OUT / f"chunk_{i:02d}.mp4"; p.write_bytes(data); parts.append(p)
    v = _assemble(parts, OUT)
    final = OUT / "hospital_final.mp4"
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(v), "-i", str(HERE / "hf/assets/audio.wav"), "-map", "0:v", "-map", "1:a",
                    "-c:v", "copy", "-c:a", "aac", "-b:a", "256k", "-shortest", "-movflags", "+faststart", str(final)], check=True)
    cs = sum(r[1] for r in res)
    print(json.dumps({"chunks": chunks, "wall_s": round(time.time() - t0), "slowest_chunk_s": round(max(r[1] for r in res)),
                      "container_s": round(cs), "approx_usd": round(cs / 3600 * (8 * 0.047 + 16 * 0.008), 2), "out": str(final)}, indent=1))
