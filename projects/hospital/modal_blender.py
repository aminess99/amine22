"""Render the hospital Blender shots (blender/tower.py) on Modal L4 GPUs. Scale-to-zero.

    modal run modal_blender.py::stills --shot hook --frames 0,90,179
    modal run modal_blender.py::shots --names hook,facade,stack,floors,outro --chunks 4
Outputs: out_blender/<shot>.mp4 (30 fps) and stills in out_blender/stills/.
"""
import os
import subprocess
import time
from pathlib import Path

import modal

HERE = Path(__file__).resolve().parent
OUT = HERE / "out_blender"
BLENDER_URL = "https://download.blender.org/release/Blender4.2/blender-4.2.3-linux-x64.tar.xz"
N = {"hook": 180, "facade": 360, "stack": 150, "floors": 270, "outro": 360}

app = modal.App("hospital-blender")
image = (
    modal.Image.debian_slim(python_version="3.11")
    .apt_install("wget", "xz-utils", "ffmpeg", "libxi6", "libxxf86vm1", "libxfixes3", "libxrender1", "libgl1",
                 "libxkbcommon0", "libsm6", "libice6", "libx11-6", "libegl1")
    .run_commands(f"wget -q {BLENDER_URL} -O /tmp/b.tar.xz && mkdir -p /opt/blender && "
                  "tar -xf /tmp/b.tar.xz -C /opt/blender --strip-components=1 && rm /tmp/b.tar.xz")
    .env({"NVIDIA_DRIVER_CAPABILITIES": "all"})
    .add_local_dir(HERE / "blender", "/bl")
)


@app.function(image=image, gpu="L4", cpu=4, memory=16384, timeout=3 * 3600, min_containers=0, scaledown_window=60)
def render(shot: str, frames: str, samples: int = 32, pct: int = 100):
    out = Path("/tmp/f")
    t0 = time.time()
    p = subprocess.run(["/opt/blender/blender", "-b", "--factory-startup", "-P", "/bl/tower.py", "--", "--shot", shot,
                        "--frames", frames, "--out", str(out), "--samples", str(samples), "--pct", str(pct)],
                       capture_output=True, text=True)
    log = [l for l in p.stdout.splitlines() if l.startswith(("frame ", "total")) or "Error" in l or "Traceback" in l]
    print("\n".join(log[-20:]))
    if p.returncode or not any(l.startswith("total") for l in log):
        raise RuntimeError(p.stdout[-3000:] + p.stderr[-3000:])
    return {f.name: f.read_bytes() for f in sorted(out.glob("*.jpg"))}, time.time() - t0


@app.local_entrypoint()
def stills(shot: str = "hook", frames: str = "0,90,179", samples: int = 32):
    d = OUT / "stills"; d.mkdir(parents=True, exist_ok=True)
    imgs, dt = render.remote(shot, frames, samples)
    for k, v in imgs.items():
        (d / k).write_bytes(v)
    print(f"{shot}: {len(imgs)} frames in {dt:.1f}s")


@app.local_entrypoint()
def shots(names: str = "hook,facade,stack,floors,outro", chunks: int = 4, samples: int = 32):
    OUT.mkdir(exist_ok=True)
    jobs = []
    for s in names.split(","):
        n = N[s]; b = [round(i * n / chunks) for i in range(chunks + 1)]
        jobs += [(s, f"{b[i]}-{b[i + 1] - 1}", samples) for i in range(chunks)]
    t0 = time.time(); gpu_s = 0.0
    for imgs, dt in render.starmap(jobs):
        gpu_s += dt
        for k, v in imgs.items():
            (OUT / "frames").mkdir(exist_ok=True); (OUT / "frames" / k).write_bytes(v)
    for s in names.split(","):
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-framerate", "30", "-i", str(OUT / "frames" / f"{s}_%04d.jpg"),
                        "-c:v", "libx264", "-crf", "14", "-pix_fmt", "yuv420p", str(OUT / f"{s}.mp4")], check=True)
    print(f"wall {time.time() - t0:.0f}s, container {gpu_s:.0f}s, ≈ ${gpu_s / 3600 * 1.12:.2f}")
