"""Turn the owner's vertical phone videos (real_video/v*.mp4) into 1920x1080 clips for the edit.

- Burned-in captions/titles are blurred (boxes in normalised coords of the source).
- Creator watermarks (TOP TOURIST logo, "Aymenproduction") are NOT removed; the edit shows an on-screen credit.
- layout "panel": the 9:16 clip in a white frame in the centre over a blurred, darkened copy of itself.
- layout "cover": crop a 16:9 band (y0 = top of the band, fraction of height) and scale to full screen.
"""
import os
import subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, "real_video")
DST = os.path.join(HERE, "hf", "assets", "clips")
BLUR = {  # caption boxes to blur: (x, y, w, h) as fractions of the source frame
    "v3": [(0.20, 0.78, 0.60, 0.065)],
    "v4": [(0.25, 0.12, 0.55, 0.08)],
    "v6": [(0.05, 0.09, 0.90, 0.17)],
    "v7": [(0.18, 0.45, 0.64, 0.10)],
}
CREDIT = {"v1": "TOP TOURIST", "v3": "TOP TOURIST", "v4": "TOP TOURIST", "v5": "TOP TOURIST", "v6": "Aymenproduction", "v7": "—"}
CLIPS = [  # name, source, start, duration, layout, cover_y0
    ("rv_hook_tower", "v5", 0.0, 3.0, "cover", 0.12),
    ("rv_hook_night", "v4", 0.0, 7.0, "cover", 0.24),
    ("rv_drone_massing", "v6", 7.0, 8.0, "panel", 0),
    ("rv_facade_day", "v3", 0.0, 12.0, "panel", 0),
    ("rv_drone_site", "v6", 15.0, 7.8, "panel", 0),
    ("rv_street_day", "v1", 0.0, 6.5, "panel", 0),
    ("rv_tallest_night", "v5", 8.0, 7.2, "panel", 0),
    ("rv_block_night", "v7", 0.0, 14.3, "panel", 0),
    ("rv_outro_night", "v5", 14.0, 12.0, "panel", 0),
]


def blur_chain(v, label):
    """Filters that blur each caption box of source v on stream [label]; returns (filter_str, out_label)."""
    parts, cur = [], label
    for n, (x, y, w, h) in enumerate(BLUR.get(v, [])):
        parts.append(f"[{cur}]split[{cur}a][{cur}b];[{cur}b]crop=iw*{w}:ih*{h}:iw*{x}:ih*{y},gblur=sigma=20:steps=3[bx{n}];"
                     f"[{cur}a][bx{n}]overlay=W*{x}:H*{y}[{cur}o{n}]")
        cur = f"{cur}o{n}"
    return ";".join(parts), cur


for name, v, ss, d, layout, y0 in CLIPS:
    src = os.path.join(SRC, f"{v}.mp4")
    bf, b = blur_chain(v, "s0")
    pre = "[0:v]fps=30,setsar=1[s0]" + (";" + bf if bf else "")
    pad = f"tpad=stop_mode=clone:stop_duration=1"
    if layout == "cover":
        fc = pre + f";[{b}]scale=1920:-2,crop=1920:1080:0:ih*{y0},{pad}[out]"
    else:
        fc = (pre + f";[{b}]split[f][g];[g]scale=1920:1080:force_original_aspect_ratio=increase,crop=1920:1080,gblur=sigma=40,eq=brightness=-0.18[bg];"
              f"[f]scale=-2:1000,pad=iw+16:ih+16:8:8:white[fg];[bg][fg]overlay=(W-w)/2:(H-h)/2,{pad}[out]")
    out = os.path.join(DST, f"{name}.mp4")
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-ss", str(ss), "-t", str(d), "-i", src, "-filter_complex", fc, "-map", "[out]",
                    "-t", str(d), "-an", "-c:v", "libx264", "-crf", "16", "-preset", "medium", "-pix_fmt", "yuv420p", out], check=True)
    print(name, "ok")
