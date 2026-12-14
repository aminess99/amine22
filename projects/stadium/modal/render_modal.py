"""Render the Hassan II stadium video on Modal GPUs (scale-to-zero, no always-on machines).

Usage (from projects/stadium):
    modal run modal/render_modal.py::probe                 # which Chrome GL flags reach the GPU
    modal run modal/render_modal.py::test_panel            # step 2: short 3D shot, s/frame vs CPU
    modal run modal/render_modal.py::full --hook-chunks 6 --main-chunks 12
                                                            # step 3: hook + main split across containers, then assemble

Outputs land in projects/stadium/out_modal/ (git-ignored).
"""
import json
import os
import subprocess
import time
from pathlib import Path

import modal

GPU = os.environ.get("STADIUM_GPU", "T4")  # T4 or L4
HERE = Path(__file__).resolve().parent
PROJ = HERE.parent  # projects/stadium
OUT = PROJ / "out_modal"
FPS = 30

app = modal.App("stadium-render")

image = (
    modal.Image.from_registry("node:22-bookworm-slim", add_python="3.12")
    .apt_install(
        "ffmpeg", "ca-certificates", "fonts-noto-core", "fonts-noto-color-emoji",
        # GL/Vulkan loaders so Chrome can talk to the NVIDIA driver that Modal mounts at runtime
        "libvulkan1", "libegl1", "libgl1", "libgles2", "libglvnd0", "mesa-vulkan-drivers", "vulkan-tools",
    )
    .env({"NVIDIA_DRIVER_CAPABILITIES": "all", "HYPERFRAMES_NO_TELEMETRY": "1",
          "HYPERFRAMES_NO_UPDATE_CHECK": "1", "HYPERFRAMES_SKIP_SKILLS": "1"})
    .run_commands(
        # ICD / vendor files pointing at the NVIDIA userspace libs (present only on GPU workers)
        "mkdir -p /usr/share/vulkan/icd.d /usr/share/glvnd/egl_vendor.d",
        """echo '{"file_format_version":"1.0.0","ICD":{"library_path":"libGLX_nvidia.so.0","api_version":"1.3"}}' > /usr/share/vulkan/icd.d/nvidia_icd.json""",
        """echo '{"file_format_version":"1.0.0","ICD":{"library_path":"libEGL_nvidia.so.0"}}' > /usr/share/glvnd/egl_vendor.d/10_nvidia.json""",
        "mkdir -p /deps && cd /deps && npm init -y >/dev/null && "
        "npm install --no-audit --no-fund three@0.170.0 topojson-client@3 world-atlas@2 playwright@1.49.1 hyperframes@0.10.41",
        "cd /deps && npx playwright install --with-deps chromium",
        "cd /deps && npx hyperframes browser ensure",
    )
    # project files last so code edits don't rebuild the deps layers
    .add_local_dir(PROJ / "stadium" / "3d", "/proj/stadium/3d", ignore=["node_modules", "*.mp4", "still_*"])
    .add_local_dir(PROJ / "stadium" / "main", "/proj/stadium/main", ignore=["node_modules", "clips", "*.mp4", "ai/*.py", "ai/*.sh"])
    .add_local_dir(PROJ / "hfs" / "full", "/proj/hfs/full", ignore=["node_modules", "renders", ".debug"])
)

GL_CANDIDATES = [
    "--use-angle=vulkan --enable-features=Vulkan,VulkanFromANGLE,DefaultANGLEVulkan --disable-vulkan-surface --ignore-gpu-blocklist",
    "--use-gl=angle --use-angle=gl-egl --ignore-gpu-blocklist",
    "--use-gl=egl --ignore-gpu-blocklist",
]
CPU_GL = "--use-gl=angle --use-angle=swiftshader-webgl --enable-unsafe-swiftshader"

fn_kw = dict(image=image, gpu=GPU, cpu=8, memory=16384, timeout=3 * 3600, min_containers=0, scaledown_window=60)


def _link_deps():
    for d in ("/proj/stadium/3d", "/proj/stadium/main", "/proj/hfs/full"):
        nm = Path(d) / "node_modules"
        if not nm.exists():
            nm.symlink_to("/deps/node_modules")


def _chrome_path():
    import glob
    return sorted(glob.glob("/root/.cache/ms-playwright/chromium-*/chrome-linux/chrome"))[-1]


def _probe_gl():
    """Return (flags, renderer) of the first flag set that gives a non-SwiftShader WebGL renderer."""
    js = r"""
const { chromium } = require('/deps/node_modules/playwright');
(async () => {
  const b = await chromium.launch({ executablePath: process.env.CHROME_PATH, args: process.env.GL_ARGS.split(' ') });
  const p = await b.newPage();
  const r = await p.evaluate(() => { const g = document.createElement('canvas').getContext('webgl2');
    const e = g && g.getExtension('WEBGL_debug_renderer_info'); return e ? g.getParameter(e.UNMASKED_RENDERER_WEBGL) : 'none'; });
  console.log(r); await b.close();
})().catch(e => { console.log('ERR ' + e.message.split('\n')[0]); });
"""
    Path("/tmp/probe.cjs").write_text(js)
    results = []
    for flags in GL_CANDIDATES + [CPU_GL]:
        env = dict(os.environ, GL_ARGS=flags, CHROME_PATH=_chrome_path())
        r = subprocess.run(["node", "/tmp/probe.cjs"], env=env, capture_output=True, text=True, timeout=120).stdout.strip()
        results.append((flags, r))
        print(f"[probe] {r!r:60}  <- {flags}")
    for flags, r in results:
        if r and "SwiftShader" not in r and not r.startswith(("ERR", "none")):
            return flags, r, results
    return CPU_GL, "SwiftShader (no GPU path found)", results


@app.function(**fn_kw)
def probe():
    print(subprocess.run(["nvidia-smi", "--query-gpu=name,driver_version", "--format=csv"], capture_output=True, text=True).stdout)
    print(subprocess.run("ls /usr/lib/x86_64-linux-gnu | grep -iE 'nvidia|libEGL|libGLX' | head -30", shell=True, capture_output=True, text=True).stdout)
    flags, r, results = _probe_gl()
    return {"chosen": flags, "renderer": r, "all": results}


def _render3d(subdir: str, page: str, f0: int, f1: int | None, gl: str | None):
    """Run render.mjs for frames [f0, f1). Returns (mp4 bytes, frames, seconds, renderer)."""
    _link_deps()
    if gl is None:
        gl, _, _ = _probe_gl()
    out = f"chunk_{f0}.mp4"
    env = dict(os.environ, PAGE=page, OUT=out, F0=str(f0), GL_ARGS=gl, CHROME_PATH=_chrome_path())
    if f1 is not None:
        env["F1"] = str(f1)
    t0 = time.time()
    p = subprocess.run(["node", "render.mjs"], cwd=f"/proj/stadium/{subdir}", env=env, capture_output=True, text=True)
    dt = time.time() - t0
    log = [l for l in p.stdout.splitlines() if not l.startswith("page:")]
    print("\n".join(log[-6:]))
    if p.returncode:
        raise RuntimeError(p.stderr[-3000:])
    renderer = next((l[4:] for l in log if l.startswith("gl: ")), "?")
    data = (Path(f"/proj/stadium/{subdir}") / out).read_bytes()
    frames = int(subprocess.run(["ffprobe", "-v", "error", "-count_frames", "-select_streams", "v:0", "-show_entries",
                                 "stream=nb_read_frames", "-of", "csv=p=0", "-"], input=data, capture_output=True).stdout or 0)
    return data, frames, dt, renderer


@app.function(**fn_kw)
def render3d(subdir: str, page: str, f0: int = 0, f1: int | None = None, gl: str | None = None):
    return _render3d(subdir, page, f0, f1, gl)


@app.function(**fn_kw)
def render_main_chunk(start: float, end: float):
    """HyperFrames render of hfs/full for [start, end) seconds, with browser GPU."""
    _link_deps()
    out = f"/tmp/main_{start:.0f}.mp4"
    cmd = ["npx", "hyperframes", "render", "--start", str(start), "--end", str(end), "--browser-gpu",
           "--workers", "6", "--quiet", "-o", out]
    t0 = time.time()
    p = subprocess.run(cmd, cwd="/proj/hfs/full", capture_output=True, text=True,
                       env=dict(os.environ, PATH="/deps/node_modules/.bin:" + os.environ["PATH"]))
    dt = time.time() - t0
    print(p.stdout[-1500:], p.stderr[-1500:])
    if p.returncode:
        raise RuntimeError(p.stderr[-3000:] or p.stdout[-3000:])
    return Path(out).read_bytes(), dt


# ---------------------------------------------------------------- local entrypoints

def _save(name, data):
    OUT.mkdir(exist_ok=True)
    (OUT / name).write_bytes(data)
    return OUT / name


@app.local_entrypoint()
def test_panel():
    t0 = time.time()
    data, frames, dt, renderer = render3d.remote("main", "main.html?shot=panel&dur=2.7")
    path = _save("panel_gpu.mp4", data)
    print(json.dumps({"gpu": GPU, "renderer": renderer, "frames": frames, "render_s": round(dt, 1),
                      "s_per_frame": round(dt / max(frames, 1), 3), "cpu_baseline_s_per_frame": "0.8-1.4",
                      "wall_incl_cold_start_s": round(time.time() - t0, 1), "out": str(path)}, indent=1))


def _concat(parts, out, extra=()):
    lst = OUT / (out.stem + "_list.txt")
    lst.write_text("".join(f"file '{p.resolve()}'\n" for p in parts))
    subprocess.run(["ffmpeg", "-y", "-v", "error", "-f", "concat", "-safe", "0", "-i", str(lst), *extra, "-c", "copy", str(out)], check=True)


@app.local_entrypoint()
def full(hook_chunks: int = 6, main_chunks: int = 12):
    t_all = time.time()
    OUT.mkdir(exist_ok=True)
    # probe once so every chunk uses the same GL flags
    pr = probe.remote()
    gl = pr["chosen"]
    print("GL:", pr["renderer"], "<-", gl)

    # hook: 27 s * 30 = 810 frames
    H = 810
    hb = [round(i * H / hook_chunks) for i in range(hook_chunks + 1)]
    hook_args = [("3d", "hook.html", hb[i], hb[i + 1], gl) for i in range(hook_chunks)]
    # main: DUR seconds, whole-second boundaries
    dur = json.load(open(PROJ / "hfs" / "full_plan.json"))["DUR"]
    mb = [round(i * dur / main_chunks) for i in range(main_chunks + 1)]
    mb[-1] = dur
    main_args = [(mb[i], mb[i + 1]) for i in range(main_chunks)]

    t0 = time.time()
    hook_calls = [render3d.spawn(*a) for a in hook_args]
    main_res = list(render_main_chunk.starmap(main_args))
    hook_res = [c.get() for c in hook_calls]
    t_render = time.time() - t0

    hook_parts = [_save(f"hook_{i:02d}.mp4", r[0]) for i, r in enumerate(hook_res)]
    main_parts = [_save(f"main_{i:02d}.mp4", r[0]) for i, r in enumerate(main_res)]
    _concat(hook_parts, OUT / "hook_video.mp4")
    _concat(main_parts, OUT / "main_video.mp4", extra=("-an",))
    # main audio = the mixed wav (chunk audio is dropped so boundaries can't click)
    subprocess.run(["ffmpeg", "-y", "-v", "error", "-i", str(OUT / "main_video.mp4"), "-i", str(PROJ / "hfs/full/assets/audio.wav"),
                    "-map", "0:v", "-map", "1:a", "-c:v", "copy", "-c:a", "aac", "-b:a", "256k", "-shortest",
                    str(OUT / "main.mp4")], check=True)
    # final assembly, as in README
    subprocess.run(["ffmpeg", "-y", "-v", "error", "-i", str(OUT / "hook_video.mp4"), "-i", str(PROJ / "stadium/vo/hook_mix2.wav"),
                    "-i", str(OUT / "main.mp4"), "-filter_complex", "[0:v][1:a][2:v][2:a]concat=n=2:v=1:a=1[v][a]",
                    "-map", "[v]", "-map", "[a]", "-c:v", "libx264", "-crf", "17", "-pix_fmt", "yuv420p",
                    "-c:a", "aac", "-b:a", "256k", "-movflags", "+faststart", str(OUT / "final.mp4")], check=True)

    gpu_s = sum(r[2] for r in hook_res) + sum(r[1] for r in main_res)
    rate = {"T4": 0.59, "L4": 0.80}.get(GPU, 1.0)  # $/h GPU (Modal list price) + ~8 cores*0.047 + 16GiB*0.008
    per_h = rate + 8 * 0.047 + 16 * 0.008
    report = {
        "gpu": GPU, "gl_renderer": pr["renderer"],
        "hook": {"chunks": hook_chunks, "frames": sum(r[1] for r in hook_res),
                 "s_per_frame": round(sum(r[2] for r in hook_res) / max(1, sum(r[1] for r in hook_res)), 3),
                 "slowest_chunk_s": round(max(r[2] for r in hook_res), 1)},
        "main": {"chunks": main_chunks, "seconds": dur, "slowest_chunk_s": round(max(r[1] for r in main_res), 1)},
        "render_wall_s": round(t_render, 1), "total_wall_s": round(time.time() - t_all, 1),
        "container_seconds": round(gpu_s, 1), "approx_cost_usd": round(gpu_s / 3600 * per_h, 2),
        "out": str(OUT / "final.mp4"),
    }
    (OUT / "report.json").write_text(json.dumps(report, indent=1))
    print(json.dumps(report, indent=1))
