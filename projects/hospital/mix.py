"""Mix VO + music + SFX into hf/assets/audio.wav (loudness -14 LUFS), from plan.json written by hf_gen.py.
Heartbeat (hook) and monitor beeps (ECG transitions) are synthesised with ffmpeg; music beds reuse the stadium project's tracks."""
import json
import os
import subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
ST = os.path.join(HERE, "..", "stadium")
P = json.load(open(os.path.join(HERE, "plan.json")))
SEC, VD, DUR = P["SEC"], P["VD"], P["DUR"]
ORDER = ["s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "s7b", "s8", "s9", "s10"]
TMP = os.path.join(HERE, "vo", "_sfx"); os.makedirs(TMP, exist_ok=True)

# synthesised motifs
beat = os.path.join(TMP, "heartbeat.wav")
subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "lavfi", "-i",
                "aevalsrc='0.9*sin(2*PI*55*t)*exp(-28*t)+0.6*sin(2*PI*48*(t-0.22))*exp(-30*(t-0.22))*gte(t,0.22)':s=48000:d=1.0",
                "-ac", "2", beat], check=True)
beep = os.path.join(TMP, "beep.wav")
subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "lavfi", "-i", "sine=frequency=1046:duration=0.14:sample_rate=48000",
                "-af", "afade=t=in:d=0.01,afade=t=out:st=0.09:d=0.05,volume=0.6", "-ac", "2", beep], check=True)

riser = os.path.join(TMP, "riser.wav")                              # 1.6 s rising sweep + noise, ends on the hit
subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "lavfi", "-i",
                "aevalsrc='(0.35*sin(2*PI*(180*t+260*t*t))+0.25*(random(0)-0.5))*pow(t/1.6,2.2)':s=48000:d=1.6",
                "-af", "highpass=f=120,afade=t=out:st=1.55:d=0.05", "-ac", "2", riser], check=True)
SF = os.path.join(ST, "sfx", "mixkit")
W = os.path.join(SF, "02_transitions", "fast_small_sweep__mixkit-166.wav")
sfx = [(beat, 0.3 + 0.9 * i, 0.55) for i in range(8)]                # slow heartbeat under the opening
# v5 (new style): no ECG transition between sections, so no monitor beep either; a soft sweep marks each new section
for k in ORDER[1:]:
    sfx += [(W, SEC[k] - 0.45, 0.12)]
sfx += [(os.path.join(SF, "06_comparison", "subtle_drum_impact__mixkit-549.wav"), SEC["s7"] + 16.2, 0.5),   # "الأكبر ✗"
        (os.path.join(SF, "06_comparison", "short_bass_hit__mixkit-2299.wav"), SEC["s5"] + 38.0, 0.45),      # open loop "؟"
        (os.path.join(SF, "07_cost", "clinking_coins__mixkit-1993.wav"), SEC["s6"] + 5.7, 0.35),
        (os.path.join(SF, "03_ui", "modern_technology_select__mixkit-3124.wav"), SEC["s10"] + 13.3, 0.35)]
HITS = [SEC["s0"] + 21.2, SEC["s0"] + 31.8, SEC["s7"] + 13.6, SEC["s7"] + 16.2, SEC["s9"] + 23.9, SEC["s7"] + 38.8]
sfx += [(riser, h - 1.6, 0.45) for h in HITS]                         # risers before the big reveals
sfx += [(os.path.join(SF, "06_comparison", "short_bass_hit__mixkit-2299.wav"), h, 0.3) for h in HITS if h not in (SEC["s7"] + 16.2,)]
# soft whoosh on cuts that carry no other sound
evt = [e[0] for e in P.get("events", [])]
for _, t0, _ in P["scenes"]:
    if t0 > 1 and all(abs(t0 - e) > 0.5 for e in evt):
        sfx.append((W, t0 - 0.35, 0.07))
# text-entrance sounds, kept quiet and spaced (>= 0.35 s apart)
UI = {"tag": (os.path.join(SF, "02_transitions", "fast_small_sweep__mixkit-166.wav"), 0.10),
      "note": (os.path.join(SF, "03_ui", "interface_click_tone__mixkit-2568.wav"), 0.16),
      "num": (os.path.join(SF, "03_ui", "explainer_pops_whoosh__mixkit-3005.wav"), 0.14),
      "key": (os.path.join(SF, "03_ui", "interface_click_tone__mixkit-2568.wav"), 0.10)}
last = -9
for t_, kind in P.get("events", []):
    if t_ - last < 0.35:
        continue
    f_, g_ = UI[kind]; sfx.append((f_, t_ - (0.05 if kind != "tag" else 0.12), g_)); last = t_
beds = [("m829.mp3", 0, SEC["s3"] + 1, 0.30), ("m587.mp3", SEC["s3"] - 1, SEC["s6"] + 1, 0.28),
        ("m680.mp3", SEC["s6"] - 1, SEC["s8"] + 1, 0.28), ("m614.mp3", SEC["s8"] - 1, SEC["s10"] + 1, 0.30),
        ("m679.mp3", SEC["s10"] - 1, DUR, 0.30)]

inp, fl, n = [], [], 0


def add(f, extra=()):
    global n
    inp.extend(list(extra) + ["-i", f]); n += 1
    return n - 1


vo = []
for k in ORDER:
    i = add(os.path.join(HERE, "vo", f"{k}_raw.wav")); ms = int(SEC[k] * 1000)
    fl.append(f"[{i}:a]aresample=48000,aformat=channel_layouts=stereo,adelay={ms}|{ms}[v{k}]"); vo.append(f"[v{k}]")
fl.append("".join(vo) + f"amix=inputs={len(vo)}:normalize=0,apad=whole_dur={DUR},asplit=2[vo][vosc]")
mus = []
for j, (f, a, b, g) in enumerate(beds):
    i = add(os.path.join(ST, "stadium", "music", f)); L = b - a; ms = int(a * 1000)
    fo = f"afade=t=out:st={L - 1.6:.2f}:d=1.6" if j < len(beds) - 1 else f"afade=t=out:st={L - 3:.2f}:d=3"
    fl.append(f"[{i}:a]aresample=48000,aformat=channel_layouts=stereo,atrim=0:{L:.2f},afade=t=in:d=1.2,{fo},volume={g},adelay={ms}|{ms}[m{j}]")
    mus.append(f"[m{j}]")
fl.append("".join(mus) + f"amix=inputs={len(mus)}:normalize=0,apad=whole_dur={DUR}[mus]")
fl.append("[mus][vosc]sidechaincompress=threshold=0.02:ratio=8:attack=30:release=450[mduck]")
sx = []
for j, (f, a, g) in enumerate(sfx):
    i = add(f); ms = max(0, int(a * 1000))
    fl.append(f"[{i}:a]aresample=48000,aformat=channel_layouts=stereo,atrim=0:5,afade=t=out:st=4:d=1,volume={g},adelay={ms}|{ms}[x{j}]")
    sx.append(f"[x{j}]")
fl.append("".join(sx) + f"amix=inputs={len(sx)}:normalize=0,apad=whole_dur={DUR}[sfx]")
fl.append(f"[vo][mduck][sfx]amix=inputs=3:normalize=0,atrim=0:{DUR:.3f},loudnorm=I=-14:TP=-1.5:LRA=11[out]")
subprocess.run(["ffmpeg", "-y", "-v", "error"] + inp + ["-filter_complex", ";".join(fl), "-map", "[out]", "-ar", "48000",
                os.path.join(HERE, "hf", "assets", "audio.wav")], check=True)
print("ok", len(sfx), "sfx,", DUR, "s")
