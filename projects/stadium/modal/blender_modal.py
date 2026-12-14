"""Render the intro's 3D layer with Blender (Cycles/OptiX) on Modal GPUs, then overlay the 2D layer.

From projects/stadium (after `node blender/export.mjs`):
    modal run modal/blender_modal.py::stills --frames 100,330,600 --samples 64     # look test -> out_blender/stills/
    modal run modal/blender_modal.py::clip --start 120 --end 180                  # 2 s test clip with HUD
    modal run modal/blender_modal.py::full --chunks 10                            # whole intro -> out_blender/hook_video.mp4
"""
import json
import os
import subprocess
import time
from pathlib import Path

import modal

GPU = os.environ.get("BLENDER_GPU", "L4")
HERE = Path(__file__).resolve().parent
PROJ = HERE.parent
BL = PROJ / "blender"
OUT = PROJ / "out_blender"
BLENDER_URL = "https://download.blender.org/release/Blender4.2/blender-4.2.3-linux-x64.tar.xz"

app = modal.App("stadium-blender")
image = (
    modal.Image.debian_slim(python_version="3.11")
    .apt_install("wget", "xz-utils", "ffmpeg", "libxi6", "libxxf86vm1", "libxfixes3", "libxrender1", "libgl1",
                 "libxkbcommon0", "libsm6", "libice6", "libx11-6", "libegl1")
    .run_commands(f"wget -q {BLENDER_URL} -O /tmp/b.tar.xz && mkdir -p /opt/blender && "
                  "tar -xf /tmp/b.tar.xz -C /opt/blender --strip-components=1 && rm /tmp/b.tar.xz")
    .env({"NVIDIA_DRIVER_CAPABILITIES": "all"})
    .add_local_dir(BL, "/bl", ignore=["hud", "*.blend", "*.blend1"])
)
fn_kw = dict(image=image, gpu=GPU, cpu=4, memory=16384, timeout=3 * 3600, min_containers=0, scaledown_window=60)


def _blender(frames: str, samples: int, pct: int, out: str):
    t0 = time.time()
    p = subprocess.run(["/opt/blender/blender", "-b", "--factory-startup", "-P", "/bl/hook_blender.py", "--",
                        "--frames", frames, "--out", out, "--samples", str(samples), "--pct", str(pct), "--device", "OPTIX"],
                       capture_output=True, text=True)
    log = [l for l in p.stdout.splitlines() if l.startswith(("frame ", "total", "Error", "Traceback")) or "rror" in l]
    print("\n".join(log[-40:]))
    if p.returncode or not any(l.startswith("total") for l in log):
        raise RuntimeError((p.stdout[-3000:] + p.stderr[-3000:]))
    return time.time() - t0, log


@app.function(**fn_kw)
def render_stills(frames: str, samples: int = 64, pct: int = 100):
    out = "/tmp/f"
    dt, log = _blender(frames, samples, pct, out)
    return {f.name: f.read_bytes() for f in sorted(Path(out).glob("*.jpg"))}, dt, log


@app.function(**fn_kw)
def render_chunk(f0: int, f1: int, samples: int = 64, pct: int = 100):
    """Frames [f0, f1] -> mp4 (photo frames filled black; the HUD layer covers them)."""
    out = Path("/tmp/f")
    dt, log = _blender(f"{f0}-{f1}", samples, pct, str(out))
    black = out / "black.jpg"
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "lavfi", "-i", "color=c=black:s=1920x1080", "-frames:v", "1", str(black)], check=True)
    for f in range(f0, f1 + 1):
        p = out / f"{f:04d}.jpg"
        if not p.exists():
            p.write_bytes(black.read_bytes())
    mp4 = out / "chunk.mp4"
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-framerate", "30", "-start_number", str(f0), "-i", str(out / "%04d.jpg"),
                    "-frames:v", str(f1 - f0 + 1), "-c:v", "libx264", "-crf", "12", "-preset", "medium", "-pix_fmt", "yuv420p", str(mp4)], check=True)
    rendered = sum(1 for l in log if l.startswith("frame ") and not l.endswith("copy"))
    return mp4.read_bytes(), dt, rendered


# ------------------------------------------------------------------ local side
def _overlay(bg: Path, out: Path, start: int, n: int):
    """Overlay the HUD PNG sequence (frames start..start+n-1) on the Blender video."""
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(bg), "-framerate", "30", "-start_number", str(start),
                    "-i", str(BL / "hud" / "%04d.png"), "-filter_complex", "[0:v][1:v]overlay=0:0:shortest=1,format=yuv420p[v]",
                    "-map", "[v]", "-frames:v", str(n), "-c:v", "libx264", "-preset", "slow", "-crf", "17", "-movflags", "+faststart", str(out)], check=True)


@app.local_entrypoint()
def stills(frames: str = "100,330,600", samples: int = 64, pct: int = 100):
    d = OUT / "stills"; d.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    imgs, dt, log = render_stills.remote(frames, samples, pct)
    for name, data in imgs.items():
        (d / name).write_bytes(data)
        f = int(name[:4])
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", str(d / name), "-i", str(BL / "hud" / f"{f:04d}.png"),
                        "-filter_complex", "overlay", str(d / f"hud_{name}")], check=True)
    print(json.dumps({"gpu": GPU, "frames": frames, "samples": samples, "blender_s": round(dt, 1),
                      "wall_s": round(time.time() - t0, 1), "per_frame": [l for l in log if l.startswith("frame")]}, indent=1))


@app.local_entrypoint()
def clip(start: int = 120, end: int = 180, samples: int = 64):
    OUT.mkdir(exist_ok=True)
    t0 = time.time()
    data, dt, n = render_chunk.remote(start, end - 1, samples)
    raw = OUT / f"clip_{start}_{end}_raw.mp4"; raw.write_bytes(data)
    _overlay(raw, OUT / f"clip_{start}_{end}.mp4", start, end - start)
    print(json.dumps({"gpu": GPU, "frames": end - start, "rendered": n, "blender_s": round(dt, 1),
                      "s_per_frame": round(dt / max(n, 1), 2), "wall_s": round(time.time() - t0, 1)}, indent=1))


@app.local_entrypoint()
def full(chunks: int = 10, samples: int = 64):
    OUT.mkdir(exist_ok=True)
    N = 810
    b = [round(i * N / chunks) for i in range(chunks + 1)]
    t0 = time.time()
    res = list(render_chunk.starmap([(b[i], b[i + 1] - 1, samples) for i in range(chunks)]))
    t_render = time.time() - t0
    parts = []
    for i, (data, dt, n) in enumerate(res):
        p = OUT / f"chunk_{i:02d}.mp4"; p.write_bytes(data); parts.append(p)
    lst = OUT / "list.txt"; lst.write_text("".join(f"file '{p.resolve()}'\n" for p in parts))
    raw = OUT / "hook_raw.mp4"
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "concat", "-safe", "0", "-i", str(lst), "-c", "copy", str(raw)], check=True)
    _overlay(raw, OUT / "hook_video.mp4", 0, N)
    gpu_s = sum(r[1] for r in res)
    per_h = {"T4": 0.59, "L4": 0.80, "A10G": 1.10}.get(GPU, 1.0) + 4 * 0.047 + 16 * 0.008
    rep = {"gpu": GPU, "samples": samples, "chunks": chunks, "rendered_frames": sum(r[2] for r in res),
           "s_per_rendered_frame": round(gpu_s / max(1, sum(r[2] for r in res)), 2),
           "slowest_chunk_s": round(max(r[1] for r in res), 1), "render_wall_s": round(t_render, 1),
           "total_wall_s": round(time.time() - t0, 1), "container_seconds": round(gpu_s, 1),
           "approx_cost_usd": round(gpu_s / 3600 * per_h, 2), "out": str(OUT / "hook_video.mp4")}
    (OUT / "report.json").write_text(json.dumps(rep, indent=1))
    print(json.dumps(rep, indent=1))
