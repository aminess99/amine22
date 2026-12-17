"""30 s test: the Ibn Sina hook re-directed with gsap-skills + motion-skills (see DIRECTION.md).
One HyperFrames composition, one GSAP timeline built with defaults + labels (gsap-timeline skill).
Run: python3 gen.py  -> index.html + assets/audio30.wav
"""
import json
import os
import subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
P = os.path.dirname(HERE)
DUR, VO_END = 30.0, 27.52
W = {i: w for i, w in enumerate(json.load(open(os.path.join(P, "vo", "words.json")))["s0"])}
INK, PAPER, Y = "#12161D", "#EFECE6", "#F5B800"

# ---------- assets (symlinks to the main project, nothing copied)
A = os.path.join(HERE, "assets"); os.makedirs(A, exist_ok=True)
for d in ("fonts", "img", "clips"):
    if not os.path.exists(os.path.join(A, d)):
        os.symlink(os.path.join(P, "hf", "assets", d), os.path.join(A, d))

FONT = "".join(
    f"@font-face{{font-family:Cairo;font-weight:{w};src:url('assets/fonts/cairo-{s}-{w}-normal.woff2') format('woff2');unicode-range:{r};}}"
    for w in (700, 900) for s, r in (("arabic", "U+0600-06FF,U+0750-077F,U+FB50-FDFF,U+FE70-FEFF,U+200C-200E"),
                                     ("latin", "U+0000-00FF,U+2000-206F,U+2190-21FF,U+2212")))
CSS = FONT + f"""
*{{margin:0;padding:0;box-sizing:border-box;}}
html,body{{width:1920px;height:1080px;overflow:hidden;background:{PAPER};}}
#root{{position:absolute;inset:0;overflow:hidden;font-family:Cairo,sans-serif;direction:rtl;background:{PAPER};}}
.beat{{position:absolute;inset:0;overflow:hidden;}}
.paper{{background:{PAPER};}}
.dark{{background:#0b0c0e;}}
.vig{{position:absolute;inset:-60px;background:radial-gradient(ellipse at 50% 45%,rgba(255,255,255,.0) 55%,rgba(60,50,35,.16) 100%);}}
.ph{{position:absolute;overflow:hidden;box-shadow:0 30px 80px rgba(18,22,29,.28);}}
.ph img{{width:100%;height:100%;object-fit:cover;display:block;}}
.vid{{position:absolute;top:0;height:1080px;object-fit:cover;background:#000;}}
.t{{position:absolute;color:{INK};font-weight:900;white-space:nowrap;line-height:1.15;}}
.on-dark{{color:#fff;text-shadow:0 4px 24px rgba(0,0,0,.7);}}
.w{{display:inline-block;position:relative;z-index:0;margin:0 .14em;}}
.mk{{position:absolute;left:-.12em;right:-.12em;top:.12em;bottom:.02em;background:{Y};z-index:-1;transform-origin:100% 50%;}}
.n{{direction:ltr;display:inline-block;color:{Y};font-weight:900;}}
.cap{{color:#fff;font-weight:700;}}
"""

H, J = [], []          # html, timeline js
EV = []                # (time, kind) for sfx


def wt(i):             # word start time
    return W[i][0]


def layer(bid, t0, t1, inner):           # top-level element (videos must not sit inside a timed wrapper)
    H.append(inner.replace("<video ", f'<video data-z="{bid}" ') if "<video" in inner else
             f'<div id="{bid}" class="beat clip" data-start="{t0:.2f}" data-duration="{t1 - t0:.2f}" data-track-index="5">{inner}</div>')


def beat(bid, t0, t1, cls, inner):
    H.append(f'<div id="{bid}" class="beat {cls} clip" data-start="{t0:.2f}" data-duration="{t1 - t0:.2f}" data-track-index="1">{inner}</div>')


def enter(sel, t, y=24, d=0.4):        # effect A (rise + fade), expo.out
    J.append(f'tl.fromTo("{sel}",{{opacity:0,y:{y}}},{{opacity:1,y:0,duration:{d},ease:"expo.out"}},{t:.2f});')


def leave(sel, t):                      # exit: faster, fade + slight blur
    J.append(f'tl.to("{sel}",{{opacity:0,filter:"blur(6px)",duration:0.2,ease:"power3.in"}},{t:.2f});')


def words(wid, items, key=None):
    """effect C: words one by one (RTL order = reading order), key word gets the yellow marker when spoken."""
    html = "".join(f'<span id="{wid}{n}" class="w">{"<i class=mk></i>" if n == key else ""}{w}</span>' for n, (w, _) in enumerate(items))
    for n, (_, t) in enumerate(items):
        J.append(f'tl.fromTo("#{wid}{n}",{{opacity:0,y:18}},{{opacity:1,y:0,duration:0.3,ease:"expo.out"}},{t - 0.04:.2f});')
        if n == key:
            J.append(f'tl.fromTo("#{wid}{n} .mk",{{scaleX:0}},{{scaleX:1,duration:0.4,ease:"expo.out"}},{t + 0.06:.2f});')
            EV.append((t, "key"))
    return html


def count(nid, v, t, fmt):              # effect B: count-up + small pop (6 %)
    J.append(f'{{const o={{v:0}},el=document.querySelector("#{nid}"),f={fmt};el.textContent=f(0);'
             f'tl.to(o,{{v:{v},duration:0.8,ease:"power2.out",onUpdate:()=>{{el.textContent=f(o.v);}}}},{t:.2f});}}'
             f'tl.fromTo("#{nid}",{{scale:1}},{{scale:1.06,duration:0.12,yoyo:true,repeat:1,ease:"power2.out"}},{t + 0.8:.2f});')
    EV.append((t + 0.8, "num"))


INT = "v=>Math.round(v).toLocaleString('fr-FR').replace(/\\u202f|\\u00a0/g,'.')"

# ---------- B1 0–5.0  King photo, push into the design board
beat("b1", 0, 5.4, "paper", '<div class="vig" id="v1"></div>'
     '<div class="ph" id="p1" style="left:310px;top:70px;width:1300px;height:866px"><img id="p1i" src="assets/img/king_launch_2022_map.jpg"></div>'
     f'<div class="t" id="d1" style="left:0;right:0;top:958px;text-align:center;font-size:66px">5 ماي <span class="n" style="color:{INK}">2022</span></div>')
J.append('tl.fromTo("#p1",{scale:0.96},{scale:1,duration:0.8,ease:"expo.out"},0);'
         'gsap.set("#p1i",{transformOrigin:"24% 40%"});tl.fromTo("#p1i",{scale:1},{scale:1.55,duration:5.4,ease:"sine.inOut"},0);'
         'tl.fromTo("#v1",{x:-30},{x:30,duration:5.4,ease:"none"},0);')
enter("#d1", 0.35); EV.append((0.35, "tag")); leave("#d1", 4.75)

# ---------- B2 5.0–8.2  match-cut: the board becomes the official render, push into the tower
beat("b2", 5.0, 8.6, "paper", '<div class="ph" id="p2" style="left:310px;top:70px;width:1300px;height:866px"><img id="p2i" src="assets/img/ibnsina_render_official.jpg"></div>'
     '<div class="t" id="l2" style="left:0;right:0;top:958px;text-align:center;font-size:66px">'
     + words("w2", [("برج", wt(12)), ("أبيض", wt(13))], key=1) + f' · <span class="n" id="n2" style="color:{INK}">0</span> <span id="s2">طابق</span></div>')
J.append('tl.fromTo("#b2",{opacity:0},{opacity:1,duration:0.4,ease:"power2.inOut"},5.0);'
         'gsap.set("#p2i",{transformOrigin:"38% 32%"});tl.fromTo("#p2i",{scale:1.12},{scale:1.5,duration:3.6,ease:"sine.inOut"},5.0);')
enter("#n2", wt(14) - 0.05); enter("#s2", wt(14) - 0.05); count("n2", 33, wt(14), "v=>String(Math.round(v))"); leave("#l2", 7.95)

# ---------- B3 8.2–11.1  the wow: three real vertical clips, full height, revealed right to left
vids = [("vs_tower.mp4", 0.0), ("vs_night.mp4", 4.0), ("vs_street.mp4", 0.5)]
inner = "".join(f'<video id="c3{k}" class="vid" src="assets/clips/{s}" data-start="8.20" data-duration="3.30" data-media-start="{m:.2f}" '
                f'data-track-index="{2 + k}" muted playsinline style="left:{1920 - 608 - k * 656}px;width:608px"></video>' for k, (s, m) in enumerate(vids))
beat("b3", 8.2, 11.5, "dark", ""); layer("v3", 8.2, 11.5, inner)
layer("x3", 8.2, 11.5, '<div class="t on-dark" id="t3" style="left:0;right:0;top:880px;text-align:center;font-size:80px">4 سنين من بعد…</div>')
for k in range(3):
    J.append(f'tl.fromTo("#c3{k}",{{opacity:0,y:60}},{{opacity:1,y:0,duration:0.8,ease:"expo.out"}},{8.2 + k * 0.06:.2f});'
             f'tl.fromTo("#c3{k}",{{scale:1}},{{scale:1.04,duration:3.3,ease:"none"}},8.2);')
enter("#t3", 8.45); EV.append((8.2, "whoosh")); leave("#t3", 10.85)

# ---------- B4 11.1–17.7  minister photo + quote word by word
q = [("البرج", wt(32)), ("غادي", wt(33)), ("يدخل", wt(34)), ("الخدمة", wt(35)), ("هاد", wt(36)), ("الشهر", wt(37))]
beat("b4", 11.1, 18.1, "paper", '<div class="ph" id="p4" style="left:60px;top:90px;width:1080px;height:720px"><img id="p4i" src="assets/img/minister_bjijou_map.jpg"></div>'
     f'<div class="t" id="d4" style="right:70px;top:120px;font-size:74px">8 دجنبر <span class="n" style="color:{INK}">2026</span></div>'
     '<div class="t" id="s4" style="right:70px;top:225px;font-size:36px;font-weight:700;color:#4a4f57">وزير الصحة · مجلس المستشارين</div>'
     '<div class="t" id="q4" style="right:70px;top:420px;font-size:62px;white-space:normal;width:640px;text-align:right">' + words("w4", q, key=5) + '</div>')
J.append('tl.fromTo("#p4",{opacity:0,x:-40},{opacity:1,x:0,duration:0.8,ease:"expo.out"},11.1);'
         'tl.fromTo("#p4i",{scale:1.0},{scale:1.12,duration:7,ease:"sine.inOut"},11.1);')
enter("#d4", 11.25); EV.append((11.25, "tag")); enter("#s4", 11.85, d=0.4)
J.append(f'tl.fromTo("#q4",{{opacity:0}},{{opacity:1,duration:0.2}},{wt(32) - 0.1:.2f});')
leave("#b4 .t", 17.45)

# ---------- B5 17.7–24.6  two real night clips + the two numbers
vid5 = [("vs_night.mp4", 0.0), ("vs_block.mp4", 2.0)]
inner = "".join(f'<video id="c5{k}" class="vid" src="assets/clips/{s}" data-start="17.70" data-duration="7.30" data-media-start="{m:.2f}" '
                f'data-track-index="{2 + k}" muted playsinline style="left:{k * 656}px;width:608px"></video>' for k, (s, m) in enumerate(vid5))
beat("b5", 17.7, 25.0, "dark", ""); layer("v5", 17.7, 25.0, inner)
layer("x5", 17.7, 25.0,
     '<div class="t on-dark" id="h5" style="right:80px;top:110px;font-size:54px">ابن سينا الجديد · الرباط</div>'
     '<div class="t on-dark" id="a5" style="right:80px;top:290px;text-align:right"><span class="n" id="n5a" style="font-size:190px">0</span><div class="cap" style="font-size:52px">سرير</div></div>'
     '<div class="t on-dark" id="b5x" style="right:80px;top:640px;text-align:right"><span class="n" id="n5b" style="font-size:190px">+0</span><div class="cap" style="font-size:52px">مليار درهم</div></div>')
for k in range(2):
    J.append(f'tl.fromTo("#c5{k}",{{opacity:0,y:60}},{{opacity:1,y:0,duration:0.8,ease:"expo.out"}},{17.7 + k * 0.06:.2f});'
             f'tl.fromTo("#c5{k}",{{scale:1}},{{scale:1.05,duration:7.3,ease:"none"}},17.7);')
enter("#h5", 17.85); EV.append((17.85, "tag")); leave("#h5", 20.1)
enter("#a5", wt(43) - 0.05, y=30); count("n5a", 1089, wt(43), INT)
enter("#b5x", wt(47) - 0.05, y=30); count("n5b", 6, wt(47), "v=>'+'+Math.round(v)")
leave("#x5 .t", 24.4)

# ---------- B6 24.6–30.0  the claim, then the question
beat("b6", 24.6, DUR, "paper", '<div class="vig" id="v6"></div>'
     '<div class="t" id="l6" style="left:0;right:0;top:360px;text-align:center;font-size:132px">'
     + words("w6", [("أكبر", wt(52)), ("مستشفى", wt(53)), ("فإفريقيا", wt(55))], key=0) + '</div>'
     '<div class="t" id="q6" style="left:0;right:0;top:600px;text-align:center;font-size:220px;color:#c0262d">؟</div>')
J.append('tl.fromTo("#b6",{opacity:0},{opacity:1,duration:0.4,ease:"power2.inOut"},24.6);'
         'tl.fromTo("#v6",{x:30},{x:-30,duration:5.4,ease:"none"},24.6);'
         'tl.fromTo("#q6",{opacity:0,scale:0.9},{opacity:1,scale:1,duration:0.4,ease:"expo.out"},27.95);'
         'tl.to("#l6",{y:-40,duration:0.8,ease:"power2.inOut"},27.85);'
         'tl.to("#root",{opacity:0,duration:0.8,ease:"power1.in"},29.15);')
EV.append((27.95, "hit"))

open(os.path.join(HERE, "index.html"), "w").write(f"""<!doctype html>
<html lang="ar"><head><meta charset="UTF-8"/><meta name="viewport" content="width=1920, height=1080"/>
<script src="https://cdn.jsdelivr.net/npm/gsap@3.15.0/dist/gsap.min.js"></script>
<style>{CSS}</style></head><body>
<div id="root" data-composition-id="main" data-start="0" data-duration="{DUR}" data-width="1920" data-height="1080">
{chr(10).join(H)}
<audio id="mix" class="clip" src="assets/audio30.wav" data-start="0" data-duration="{DUR}" data-track-index="9" data-volume="1"></audio>
</div>
<script>
const tl = gsap.timeline({{ paused: true }});
{chr(10).join(J)}
window.__timelines["main"] = tl;
</script></body></html>""")

# ---------- audio: VO (cut before «ولكن») + music bed + heartbeat + few, quiet sfx
ST = os.path.join(P, "..", "stadium"); SF = os.path.join(ST, "sfx", "mixkit"); TMP = os.path.join(P, "vo", "_sfx")
S = {"tag": (os.path.join(SF, "02_transitions", "fast_small_sweep__mixkit-166.wav"), 0.10),
     "key": (os.path.join(SF, "03_ui", "interface_click_tone__mixkit-2568.wav"), 0.10),
     "num": (os.path.join(SF, "03_ui", "explainer_pops_whoosh__mixkit-3005.wav"), 0.14),
     "whoosh": (os.path.join(SF, "02_transitions", "fast_small_sweep__mixkit-166.wav"), 0.22),
     "hit": (os.path.join(SF, "06_comparison", "short_bass_hit__mixkit-2299.wav"), 0.5)}
sfx = [(os.path.join(TMP, "heartbeat.wav"), 0.3 + 0.9 * i, 0.5) for i in range(6)]
last = -9
for t, k in sorted(EV):
    if k != "hit" and t - last < 0.35:
        continue
    sfx.append((S[k][0], t - 0.05, S[k][1])); last = t
inp = ["-i", os.path.join(P, "vo", "s0_raw.wav"), "-i", os.path.join(ST, "stadium", "music", "m829.mp3")]
fl = [f"[0:a]aresample=48000,aformat=channel_layouts=stereo,atrim=0:{VO_END},afade=t=out:st={VO_END - 0.06}:d=0.06,apad=whole_dur={DUR},asplit=2[vo][sc]",
      f"[1:a]aresample=48000,aformat=channel_layouts=stereo,atrim=0:{DUR},afade=t=in:d=1.0,afade=t=out:st={DUR - 2.2}:d=2.2,volume=0.30[m]",
      "[m][sc]sidechaincompress=threshold=0.02:ratio=8:attack=30:release=450[md]"]
for j, (f, t, g) in enumerate(sfx):
    inp += ["-i", f]
    fl.append(f"[{j + 2}:a]aresample=48000,aformat=channel_layouts=stereo,volume={g},adelay={int(t * 1000)}|{int(t * 1000)}[x{j}]")
fl.append("".join(f"[x{j}]" for j in range(len(sfx))) + f"amix=inputs={len(sfx)}:normalize=0,apad=whole_dur={DUR}[sx]")
fl.append(f"[vo][md][sx]amix=inputs=3:normalize=0,atrim=0:{DUR},loudnorm=I=-14:TP=-1.5:LRA=11[out]")
subprocess.run(["ffmpeg", "-y", "-v", "error"] + inp + ["-filter_complex", ";".join(fl), "-map", "[out]", "-ar", "48000",
                os.path.join(A, "audio30.wav")], check=True)
print("ok", len(H), "beats,", len(sfx), "sfx")
