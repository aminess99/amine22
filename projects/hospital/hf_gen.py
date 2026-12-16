"""Generate the HyperFrames project for the Ibn Sina hospital video (hf/index.html + hf/compositions/*.html).

Effects (only three, as agreed): A = title in (rise+fade 0.3 s) / out (fade+blur 0.2 s);
B = number count-up + pop; C = words one by one (RTL) with one key word in yellow.
Recurring motifs: Fatima (illustrative AI character), yellow ECG line between sections, 3D tower (Blender).
Run: python3 hf_gen.py   (needs vo/words.json + vo/s*_raw.wav durations)
"""
import json
import math
import os
import subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
HF = os.path.join(HERE, "hf")
GOLD, NAVY, RED, GREEN = "#F5B800", "#0A1830", "#e1262d", "#2ecc71"
GAP, START = 0.9, 0.5
ORDER = ["s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "s7b", "s8", "s9", "s10"]
END_CARD = 6.0


def dur(k):
    return float(subprocess.check_output(["ffprobe", "-v", "error", "-show_entries", "format=duration", "-of", "csv=p=0",
                                          os.path.join(HERE, "vo", f"{k}_raw.wav")]).decode())


SEC, t = {}, START
VD = {k: round(dur(k), 2) for k in ORDER}
for k in ORDER:
    SEC[k] = round(t, 2)
    t += VD[k] + GAP
VOEND = round(t - GAP, 2)
DUR = round(VOEND + 0.6 + END_CARD, 2)

FONT = "".join(
    f"@font-face{{font-family:Cairo;font-weight:{w};src:url('assets/fonts/cairo-{s}-{w}-normal.woff2') format('woff2');unicode-range:{r};}}"
    for w in (700, 900) for s, r in (("arabic", "U+0600-06FF,U+0750-077F,U+FB50-FDFF,U+FE70-FEFF,U+200C-200E"),
                                     ("latin", "U+0000-00FF,U+2000-206F,U+2190-21FF,U+2212")))
CSS = FONT + """
#root{position:absolute;inset:0;overflow:hidden;font-family:Cairo,sans-serif;direction:rtl;background:#0A1830;}
.cam{position:absolute;inset:0;}
.bg{position:absolute;left:0;top:0;width:1920px;height:1080px;object-fit:cover;}
.blur{filter:blur(38px) brightness(.55) saturate(1.1);transform:scale(1.15);}
.board{position:absolute;inset:0;background:radial-gradient(ellipse at 50% 45%,#13284d 0%,#0A1830 72%);}
.dim{position:absolute;inset:0;background:linear-gradient(180deg,rgba(10,24,48,.55) 0%,rgba(10,24,48,.1) 40%,rgba(10,24,48,.7) 100%);}
.pc{position:absolute;border:10px solid #fff;box-shadow:0 24px 60px rgba(0,0,0,.55);background:#000;overflow:hidden;}
.pc img{width:100%;height:100%;object-fit:cover;display:block;}
.tag{position:absolute;top:110px;left:0;right:0;text-align:center;}
.tagb{display:inline-block;background:#0A1830;color:#fff;font-weight:900;font-size:56px;line-height:1;padding:20px 40px 26px;border-right:10px solid #F5B800;white-space:nowrap;box-shadow:0 10px 30px rgba(0,0,0,.4);}
.sub{margin-top:14px;color:#dfe6f3;font-weight:700;font-size:34px;text-shadow:0 2px 8px rgba(0,0,0,.85);}
.line{position:absolute;left:0;right:0;text-align:center;}
.line span{display:inline-block;color:#fff;font-weight:900;font-size:66px;margin:0 10px;text-shadow:0 3px 16px rgba(0,0,0,.9);}
.nums{position:absolute;left:0;right:0;display:flex;justify-content:center;gap:48px;direction:rtl;}
.num{background:rgba(10,24,48,.92);border-top:8px solid #F5B800;padding:16px 38px 22px;text-align:center;box-shadow:0 14px 40px rgba(0,0,0,.45);min-width:300px;}
.nv{direction:ltr;color:#F5B800;font-weight:900;font-size:104px;line-height:1.05;white-space:nowrap;}
.nc{color:#fff;font-weight:700;font-size:38px;white-space:nowrap;}
.note{position:absolute;left:0;right:0;text-align:center;}
.noteb{display:inline-block;background:#F5B800;color:#0A1830;font-weight:900;font-size:42px;padding:10px 32px 16px;white-space:nowrap;}
.ai{position:absolute;bottom:36px;left:52px;color:rgba(255,255,255,.9);font-weight:700;font-size:28px;background:rgba(10,24,48,.65);padding:4px 16px 8px;border-radius:6px;}
.cr{position:absolute;bottom:36px;right:52px;color:rgba(255,255,255,.85);font-weight:700;font-size:28px;text-shadow:0 1px 6px rgba(0,0,0,.9);}
.card{position:absolute;background:#fff;color:#0A1830;border-top:10px solid #F5B800;box-shadow:0 18px 44px rgba(0,0,0,.45);text-align:center;font-weight:900;}
.qc{position:absolute;width:300px;height:250px;background:#fff;border-top:10px solid #F5B800;box-shadow:0 18px 44px rgba(0,0,0,.45);text-align:center;}
.qn{color:#F5B800;font-weight:900;font-size:84px;line-height:1.1;margin-top:18px;}
.qt{color:#0A1830;font-weight:900;font-size:38px;line-height:1.25;padding:0 18px;}
.stamp{position:absolute;border:8px solid;border-radius:16px;font-weight:900;font-size:62px;padding:6px 34px 14px;transform:rotate(-6deg);background:rgba(10,24,48,.55);white-space:nowrap;}
.bar{position:absolute;transform-origin:50% 100%;}
.hbar{position:absolute;height:74px;transform-origin:100% 50%;}
.lab{position:absolute;color:#fff;font-weight:900;font-size:38px;white-space:nowrap;text-shadow:0 2px 10px rgba(0,0,0,.9);}
"""


def IN(sel, t, y=30):
    return f'tl.fromTo("{sel}",{{opacity:0,y:{y}}},{{opacity:1,y:0,duration:0.3,ease:"power3.out"}},{t:.2f});'


def OUT(sel, t):
    return f'tl.to("{sel}",{{opacity:0,filter:"blur(8px)",duration:0.2,ease:"power2.in"}},{t:.2f});'


class Scene:
    n = 0

    def __init__(self, sec, t0, t1):
        Scene.n += 1
        self.sid = f"{sec}_{Scene.n:02d}"
        self.T0 = SEC[sec] + t0                       # absolute start
        self.D = round(t1 - t0, 2)
        self.lo = t0                                  # local offset inside the section (word times are section-relative)
        self.h, self.j, self.k = [], [], 0
        SCENES.append(self)

    def id(self, p="e"):
        self.k += 1
        return f"{self.sid}-{p}{self.k}"

    def at(self, tw):                                 # section word time -> scene time
        return max(0.05, min(self.D - 0.3, tw - self.lo))

    # ---------- layers
    def image(self, src, kb=(1.0, 1.08), pos="50% 50%", ai=False, credit=None, dim=True):
        i = self.id("bg")
        self.h.append(f'<img id="{i}" class="bg" src="assets/img/{src}" style="object-position:{pos};">')
        self.j.append(f'tl.fromTo("#{i}",{{scale:{kb[0]}}},{{scale:{kb[1]},duration:{self.D},ease:"none"}},0);')
        if dim:
            self.h.append('<div class="dim"></div>')
        if ai:
            self.h.append('<div class="ai">ذكاء اصطناعي</div>')
        if credit:
            self.h.append(f'<div class="cr">{credit}</div>')
        return self

    def photocard(self, src, w=1280, h=720, x=None, y=None, kb=(1.0, 1.06), pos="50% 50%", credit=None, push=None):
        """Low-res real photo: blurred fill behind + framed card in front."""
        x = (1920 - w) // 2 if x is None else x
        y = (1080 - h) // 2 + 30 if y is None else y
        b, c, im = self.id("bl"), self.id("pc"), self.id("pi")
        self.h.append(f'<img id="{b}" class="bg blur" src="assets/img/{src}">')
        self.h.append(f'<div id="{c}" class="pc" style="left:{x}px;top:{y}px;width:{w}px;height:{h}px;">'
                      f'<img id="{im}" src="assets/img/{src}" style="object-position:{pos};"></div>')
        self.j.append(f'tl.fromTo("#{c}",{{opacity:0,scale:0.94}},{{opacity:1,scale:1,duration:0.35,ease:"power3.out"}},0);')
        if push:                                   # zoom into a point of the photo: (scale, origin%)
            self.j.append(f'gsap.set("#{im}",{{transformOrigin:"{push[1]}"}});tl.fromTo("#{im}",{{scale:1}},{{scale:{push[0]},duration:{self.D},ease:"power1.inOut"}},0);')
        else:
            self.j.append(f'tl.fromTo("#{im}",{{scale:{kb[0]}}},{{scale:{kb[1]},duration:{self.D},ease:"none"}},0);')
        if credit:
            self.h.append(f'<div class="cr">{credit}</div>')
        return self

    def video(self, src, start=0.0, credit="تصور توضيحي (3D)", cr=None):
        i = self.id("v")
        if cr:
            self.h.append(f'<div class="cr" style="z-index:3">الفيديو: {cr}</div>')
        self.h.append(f'<video id="{i}" class="bg" src="assets/clips/{src}" data-start="0" data-duration="{self.D:.2f}" '
                      f'data-media-start="{start:.2f}" data-track-index="0" muted playsinline></video>')
        if credit:
            self.h.append(f'<div class="ai">{credit}</div>')
        return self

    def board(self):
        self.h.append('<div class="board"></div>')
        return self

    def raw(self, h, j=""):
        self.h.append(h); self.j.append(j)
        return self

    # ---------- effect A: titles / notes
    def ev(self, kind, t):
        EVENTS.append((round(self.T0 + t, 2), kind))

    def tag(self, text, tw, sub=None, top=110, out=None):
        i = self.id("tag"); t = self.at(tw); self.ev("tag", t)
        s = f'<div id="{i}s" class="sub">{sub}</div>' if sub else ""
        self.h.append(f'<div id="{i}" class="tag" style="top:{top}px"><div id="{i}b" class="tagb">{text}</div>{s}</div>')
        self.j.append(IN(f"#{i}b", t) + (IN(f"#{i}s", t + 0.6) if sub else ""))
        self.j.append(OUT(f"#{i}", (self.at(out) if out else self.D - 0.25)))
        return self

    def note(self, text, tw, bottom=190, bg=GOLD, fg=NAVY, out=None):
        i = self.id("nt"); t = self.at(tw); self.ev("note", t)
        self.h.append(f'<div id="{i}" class="note" style="bottom:{bottom}px"><div class="noteb" style="background:{bg};color:{fg}">{text}</div></div>')
        self.j.append(IN(f"#{i}", t) + OUT(f"#{i}", self.at(out) if out else self.D - 0.25))
        return self

    # ---------- effect C: words one by one, key words yellow
    def words(self, items, keys=(), y=860, size=66, out=None):
        """items: list of (word, section_time)."""
        i = self.id("ln")
        spans = "".join(f'<span id="{i}w{n}" style="font-size:{size}px">{w}</span>' for n, (w, _) in enumerate(items))
        self.h.append(f'<div id="{i}" class="line" style="top:{y}px">{spans}</div>')
        js = ""
        for n, (w, tw) in enumerate(items):
            js += f'tl.fromTo("#{i}w{n}",{{opacity:0,y:22}},{{opacity:1,y:0,duration:0.22,ease:"power3.out"}},{self.at(tw) - 0.05:.2f});'
            if n in keys:
                js += f'tl.to("#{i}w{n}",{{color:"{GOLD}",duration:0.2}},{self.at(tw) + 0.05:.2f});'
                if n == keys[0]:
                    self.ev("key", self.at(tw))
        js += OUT(f"#{i}", self.at(out) if out else self.D - 0.25)
        self.j.append(js)
        return self

    # ---------- effect B: numbers count-up + pop
    def nums(self, items, top=330, out=None):
        """items: list of (target_number, fmt_js, caption, section_time). fmt_js: JS arrow v=>string."""
        i = self.id("nm")
        cards = "".join(f'<div id="{i}c{n}" class="num"><div id="{i}v{n}" class="nv">&nbsp;</div><div class="nc">{cap}</div></div>'
                        for n, (_, _, cap, _) in enumerate(items))
        self.h.append(f'<div id="{i}" class="nums" style="top:{top}px">{cards}</div>')
        js = ""
        for n, (v, fmt, _, tw) in enumerate(items):
            t = self.at(tw); self.ev("num", t + 0.8)
            js += (f'gsap.set("#{i}c{n}",{{opacity:0}});'
                   f'tl.fromTo("#{i}c{n}",{{opacity:0,y:30,scale:0.9}},{{opacity:1,y:0,scale:1,duration:0.3,ease:"power3.out"}},{t:.2f});'
                   f'{{const o={{v:0}},el=document.querySelector("#{i}v{n}"),f={fmt};el.textContent=f(0);'
                   f'tl.to(o,{{v:{v},duration:0.8,ease:"power2.out",onUpdate:()=>{{el.textContent=f(o.v);}}}},{t:.2f});}}'
                   f'tl.fromTo("#{i}v{n}",{{scale:1}},{{scale:1.14,duration:0.12,yoyo:true,repeat:1,ease:"power2.out"}},{t + 0.8:.2f});')
        js += OUT(f"#{i}", self.at(out) if out else self.D - 0.25)
        self.j.append(js)
        return self

    def html(self):
        return f"""<template>
<style>{CSS}</style>
<div id="root" data-composition-id="{self.sid}" data-width="1920" data-height="1080">
<div id="{self.sid}-cam" class="cam">
{''.join(self.h)}
</div></div>
<script>
const tl = gsap.timeline({{ paused: true }});
const D = {self.D};
tl.fromTo("#{self.sid}-cam",{{opacity:0,x:{140 if Scene.n % 2 else -140},filter:"blur(18px)"}},{{opacity:1,x:0,filter:"blur(0px)",duration:0.3,ease:"power3.out"}},0);
tl.fromTo("#{self.sid}-cam",{{scale:1}},{{scale:1.035,duration:D,ease:"none"}},0);
{''.join(self.j)}
window.__timelines["{self.sid}"] = tl;
</script>
</template>"""


SCENES = []
EVENTS = []
I = lambda v: f"v=>Math.round(v).toLocaleString('fr-FR').replace(/\\u202f|\\u00a0/g,'.')"   # 1.089
PRE = lambda p, s="": f"v=>'{p}'+Math.round(v)+'{s}'"
IP = "v=>'+'+Math.round(v).toLocaleString('fr-FR').replace(/\\u202f|\\u00a0/g,'.')"
DEC = lambda d, s="": f"v=>v.toFixed({d}).replace('.',',')+'{s}'"


def S(sec, t0, t1):
    return Scene(sec, t0, t1)


def end(sec):
    return VD[sec] + GAP


# ================================================================ s0 — hook
S("s0", 0, 8.2).photocard("king_launch_2022_map.jpg", 1300, 866, y=150, push=(1.9, "52% 42%"), credit="الصورة: MAP") \
    .tag("5 ماي 2022 · انطلاق الأشغال", 0.3).nums([(33, PRE(""), "طابق", 6.5)], top=640)
S("s0", 8.2, 11.1).video("rv_hook_tower.mp4", 0.0, credit=None, cr="TOP TOURIST").tag("4 سنين من بعد…", 8.3)
S("s0", 11.1, 17.7).photocard("minister_bjijou_map.jpg", 870, 580, x=830, y=290, credit="الصورة: MAP Archive") \
    .tag("8 دجنبر 2026 · مجلس المستشارين", 11.2, sub="وزير الصحة يونس بجيجو") \
    .words([("هاد", 14.9), ("البرج", 15.6), ("غادي", 15.9), ("يدخل", 16.2), ("الخدمة", 16.4), ("هاد", 16.8), ("الشهر", 17.0)], keys=(5, 6), y=915)
S("s0", 17.7, 24.6).video("rv_hook_night.mp4", 0.0, credit=None, cr="TOP TOURIST").nums([(1089, I(0), "سرير", 20.4), (6, PRE("+"), "مليار درهم", 23.6)], top=300)
s = S("s0", 24.6, 32.4).board()
s.raw('<img id="g0" src="assets/img/logo_guinness.png" style="position:absolute;left:810px;top:180px;width:300px;height:300px;">',
      'tl.fromTo("#g0",{opacity:0,scale:0.85},{opacity:1,scale:1,duration:0.35,ease:"back.out(1.7)"},0.1);')
s.words([("أكبر", 26.1), ("مستشفى", 26.4), ("فإفريقيا", 27.1), ("؟", 27.3)], keys=(0,), y=540, size=110, out=28.4)
s.raw(f'<div id="g1" class="pc" style="left:460px;top:520px;width:1000px;height:420px;"><img src="assets/img/baragwanath.jpg"></div>'
      f'<div id="g2" class="lab" style="left:0;right:0;top:960px;text-align:center;font-size:34px">مستشفى كريس هاني باراغواناث · جنوب إفريقيا</div>',
      IN("#g1", 28.5 - 24.6) + IN("#g2", 28.8 - 24.6))
s.nums([(3, PRE("×"), "الأسرة", 31.0)], top=180)
S("s0", 24.6 + 7.8, end("s0")).photocard("ibnsina_render_official.jpg", 1200, 800, credit="التصميم: AIA Life Designers / AWMountassir") \
    .nums([(150, PRE("", " م"), "حسب الوزير", 34.9), (140, PRE("", " م"), "حسب المهندسين", 36.5)], top=360)

# ================================================================ s1 — Fatima + questions
S("s1", 0, 14.0).image("fatima_bus.jpg", kb=(1.28, 1.36), pos="38% 85%", ai=True) \
    .tag("فاطمة · 58 عام · سلا", 1.9).note("شخصية توضيحية", 5.6, bottom=150)
s = S("s1", 14.0, end("s1")).board().tag("5 ديال الأسئلة", 20.0, top=90)
Q = [("علاش بالطول؟", 21.6), ("شكون صمّمو؟", 23.3), ("شحال كلّف؟", 24.6), ("الأكبر ولا الأعلى؟", 27.4), ("شكون غادي يخدم فيه؟", 33.3)]
for n, (q, tw) in enumerate(Q):
    x = 1920 - 120 - 300 - n * 340
    s.raw(f'<div id="q{n}" class="qc" style="left:{x}px;top:{420 if n % 2 == 0 else 470}px;"><div class="qn">{n + 1}</div><div class="qt">{q}</div></div>',
          f'tl.fromTo("#q{n}",{{opacity:0,y:40,scale:0.9}},{{opacity:1,y:0,scale:1,duration:0.3,ease:"power3.out"}},{s.at(tw):.2f});')
s.raw('', f'tl.to("#q4",{{boxShadow:"0 0 0 10px {GOLD}, 0 18px 44px rgba(0,0,0,.45)",duration:0.3}},{s.at(33.8):.2f});')

# ================================================================ s2 — 1954 → 2026
S("s2", 0, 17.3).photocard("old_ibnsina.jpg", 1300, 866, y=140, credit="المستشفى القديم ابن سينا") \
    .tag("ابن سينا · الرباط · 1954", 4.9).nums([(70, PRE("+", ""), "عام", 7.6)], top=700)
S("s2", 17.3, 26.4).image("canon_book.jpg", kb=(1.05, 1.15), ai=True) \
    .tag("ابن سينا (980–1037)", 18.9, sub="طبيب وفيلسوف").note("«القانون في الطب»", 23.3, bottom=200)
s = S("s2", 26.4, 33.6).photocard("old_ibnsina.jpg", 1100, 733, x=760, y=200, pos="70% 50%")
for n, (txt, tw) in enumerate([("الأجهزة تبدّلات", 29.0), ("عدد السكان كبر", 30.4), ("الضغط ولّى كبير", 31.6)]):
    s.raw(f'<div id="p{n}" class="noteb" style="position:absolute;right:{1920 - 700}px;top:{330 + n * 130}px;font-size:46px">{txt}</div>',
          IN(f"#p{n}", s.at(tw)))
S("s2", 33.6, 41.2).image("fatima_old_er.jpg", kb=(1.05, 1.12), ai=True) \
    .words([("كتاخد", 36.7), ("النمرة", 37.3), ("ديالها", 37.7), ("وكتسنا", 38.4)], keys=(1,), y=880)
s = S("s2", 41.2, end("s2")).board().tag("من 1954 لـ 2026", 41.3, top=90)
TL = [("1954", "المستشفى القديم", 41.4), ("2019", "المسابقة الدولية", 41.9), ("2022", "انطلاق الأشغال", 46.5), ("دجنبر 2026", "الدخول للخدمة", 51.3)]
s.raw(f'<svg id="tl0" width="1920" height="1080" style="position:absolute;left:0;top:0"><path id="tlp" d="M1700 560 L1480 560 L1440 470 L1400 650 L1360 560 L1120 560 L1080 470 L1040 650 L1000 560 L760 560 L720 470 L680 650 L640 560 L220 560" '
      f'fill="none" stroke="{GOLD}" stroke-width="8" stroke-linejoin="round" stroke-dasharray="2600" stroke-dashoffset="2600"/></svg>',
      f'tl.to("#tlp",{{strokeDashoffset:0,duration:{51.6 - 41.4:.1f},ease:"none"}},{s.at(41.4):.2f});')
for n, (yr, cap, tw) in enumerate(TL):
    x = [1700, 1340, 980, 420][n]
    s.raw(f'<div id="tl{n}" style="position:absolute;left:{x - 170}px;top:640px;width:340px;text-align:center;">'
          f'<div style="color:{GOLD};font-weight:900;font-size:64px;direction:ltr">{yr}</div><div style="color:#fff;font-weight:700;font-size:36px">{cap}</div></div>',
          IN(f"#tl{n}", s.at(tw)))

# ================================================================ s3 — who designed / built
S("s3", 0, 9.0).photocard("ibnsina_render_official.jpg", 1300, 866, y=150, credit="التصميم الرسمي: AIA Life Designers / AWMountassir") \
    .tag("2. شكون صمّمو؟", 0.2).note("AIA Life Designers · فرنسا", 5.1, bottom=230).note("AWMountassir · المغرب", 7.8, bottom=130)
s = S("s3", 9.0, 17.0).video("rv_drone_massing.mp4", 0.0, credit=None, cr="Aymenproduction")
s.raw('<div id="lb1" class="noteb" style="position:absolute;right:150px;top:300px">برج · 33 طابق</div>'
      '<div id="lb2" class="noteb" style="position:absolute;left:150px;top:560px">بناية · 10 طوابق</div>'
      '<div id="lb3" class="noteb" style="position:absolute;right:150px;top:780px">قاعدة وحدة</div>',
      IN("#lb1", s.at(12.6)) + IN("#lb2", s.at(14.4)) + IN("#lb3", s.at(16.0)))
S("s3", 17.0, 29.0).video("rv_facade_day.mp4", 0.0, credit=None, cr="TOP TOURIST").tag("الواجهة", 17.3) \
    .note("صفائح ديال الحديد مثقوبين", 21.0, bottom=200, out=23.9).note("كتحمي من الشمس", 24.0, bottom=200, out=25.2) \
    .note("كتعاون على إنتاج الطاقة", 25.3, bottom=200, out=26.6).note("الضو مدمج فيها فالليل", 26.7, bottom=200)
S("s3", 29.0, end("s3")).video("rv_drone_site.mp4", 0.0, credit=None, cr="Aymenproduction").tag("البناء", 29.0).note("JET Contractors", 32.3, bottom=640) \
    .nums([(1, PRE(""), "مليار درهم · صفقة 2023", 34.2)], top=520)

# ================================================================ s4 — why vertical
S("s4", 0, 3.6).board().tag("1. علاش بالطول؟", 0.2, top=420)
S("s4", 3.6, 8.6).video("stack.mp4", 0.0).words([("عادة", 3.9), ("بالعرض", 4.7)], keys=(1,), y=160, size=72)
S("s4", 8.6, 15.0).video("rv_street_day.mp4", 0.0, credit=None, cr="TOP TOURIST") \
    .tag("نفس البلاصة ديال القديم", 9.8).note("حدا كلية الطب", 11.5, bottom=260).note("الأرض قليلة وغالية", 13.7, bottom=150)
s = S("s4", 15.0, 23.0).video("floors.mp4", 0.0, credit="تصور توضيحي (3D) · التوزيع الرسمي ما منشورش")
for n, (txt, col, tw) in enumerate([("تقنية", "#8E9AAF", 18.4), ("الأسرة", "#27AE60", 18.9), ("العمليات", "#2F80ED", 19.5), ("المستعجلات والأشعة", "#D94141", 20.0)]):
    s.raw(f'<div id="fl{n}" style="position:absolute;right:160px;top:{250 + n * 120}px;display:flex;align-items:center;gap:22px;color:#fff;font-weight:900;font-size:44px;text-shadow:0 2px 10px rgba(0,0,0,.8)">'
          f'<span style="width:56px;height:56px;background:{col};border-radius:10px;display:inline-block"></span>{txt}</div>', IN(f"#fl{n}", s.at(tw)))
s.tag("كلشي فوق بعضياتو", 17.5, top=90)
s = S("s4", 23.0, 29.9).board().tag("نفق تحت الأرض", 23.1)
s.raw('<div id="tb1" class="card" style="left:1180px;top:400px;width:480px;padding:40px 0;font-size:54px">المستشفى</div>'
      '<div id="tb2" class="card" style="left:260px;top:400px;width:480px;padding:40px 0;font-size:54px">كلية الطب</div>'
      f'<div id="tbl" style="position:absolute;left:740px;top:520px;width:440px;height:0;border-top:12px dashed {GOLD};transform-origin:100% 50%"></div>'
      '<div id="tbn" class="lab" style="left:0;right:0;top:600px;text-align:center">للطلبة</div>',
      IN("#tb1", s.at(24.3)) + IN("#tb2", s.at(25.5)) + f'tl.fromTo("#tbl",{{scaleX:0}},{{scaleX:1,duration:0.8,ease:"power2.out"}},{s.at(26.1):.2f});' + IN("#tbn", s.at(27.3)))
s = S("s4", 29.9, 40.7).board().tag("التحديات ديال البرج", 30.4, top=90)
for n, (txt, ico, tw) in enumerate([("المصاعد", "🛗", 32.4), ("الحماية من الحريق", "🔥", 34.8), ("نقل المرضى بين الطوابق", "🛏️", 37.9)]):
    s.raw(f'<div id="ch{n}" class="card" style="left:{1920 - 220 - 480 - n * 520}px;top:380px;width:480px;padding:30px 10px 50px;font-size:46px">'
          f'<div id="ci{n}" style="font-size:110px;line-height:1.3">{ico}</div>{txt}</div>',
          f'tl.fromTo("#ch{n}",{{opacity:0,y:40}},{{opacity:1,y:0,duration:0.3,ease:"power3.out"}},{s.at(tw):.2f});'
          f'tl.fromTo("#ci{n}",{{scale:0.4,rotation:-12}},{{scale:1,rotation:0,duration:0.45,ease:"back.out(2.4)"}},{s.at(tw) + 0.1:.2f});'
          f'tl.to("#ci{n}",{{y:-8,duration:0.6,yoyo:true,repeat:{int((s.D - s.at(tw)) / 0.6) - 1},ease:"sine.inOut"}},{s.at(tw) + 0.6:.2f});')
    s.ev("note", s.at(tw))
S("s4", 40.7, end("s4")).video("floors.mp4", 4.0).note("التوزيع طابق بطابق: ما منشورش رسمياً", 42.3, bottom=200)

# ================================================================ s5 — what's inside + open loop
S("s5", 0, 11.6).image("operating_room.jpg", kb=(1.04, 1.12), ai=True).tag("3. شنو فيه؟", 0.2) \
    .nums([(1089, I(0), "سرير", 3.1), (33, PRE(""), "قاعة عمليات", 9.9)], top=380)
S("s5", 11.6, 23.4).image("mri_room.jpg", kb=(1.04, 1.12), ai=True) \
    .nums([(29, PRE(""), "قاعة أشعة", 11.9), (4, PRE(""), "IRM", 14.5), (6, PRE(""), "سكانير", 15.7), (130, PRE("~"), "سرير إنعاش", 20.2)], top=360)
S("s5", 23.4, 37.1).image("fatima_new.jpg", kb=(1.04, 1.12), ai=True) \
    .note("سكانير أقرب", 25.4, bottom=300, out=27.9).note("عملية فوقت أقل", 26.4, bottom=190, out=27.9) \
    .words([("كلشي", 32.0), ("فنفس", 33.2), ("البناية", 33.5)], keys=(2,), y=860)
s = S("s5", 37.1, end("s5")).board()
s.raw(f'<svg width="1920" height="1080" style="position:absolute;left:0;top:0"><path id="ecg5" d="M1920 560 L1300 560 L1260 470 L1220 650 L1180 560 L0 560" fill="none" stroke="{GOLD}" stroke-width="8" stroke-dasharray="2400" stroke-dashoffset="2400"/></svg>'
      f'<div id="q5" style="position:absolute;left:0;right:0;top:330px;text-align:center;color:{RED};font-weight:900;font-size:260px">؟</div>',
      f'tl.to("#ecg5",{{strokeDashoffset:0,duration:2.0,ease:"none"}},0.1);' + f'tl.fromTo("#q5",{{opacity:0,scale:2}},{{opacity:1,scale:1,duration:0.35,ease:"back.out(2)"}},{s.at(38.0):.2f});')
s.words([("رقم", 38.0), ("واحد", 38.3), ("غادي", 38.6), ("نشوفوه", 39.1), ("فاللخر", 39.4)], keys=(1,), y=820)

# ================================================================ s6 — cost
s = S("s6", 0, 20.6).board().tag("4. شحال كلّف؟", 0.2, top=90)
s.nums([(6, PRE("+"), "مليار درهم · 2022", 5.7), (650, PRE("", " M$"), "حسب الصحافة", 9.4), (1, PRE("", " Md$"), "حسب الصحافة", 11.5)], top=300)
for n, (txt, tw) in enumerate([("غير البناء", 14.6), ("+ التجهيزات الطبية", 16.4), ("سعر الصرف", 18.4)]):
    s.raw(f'<div id="rs{n}" class="noteb" style="position:absolute;right:{240 + n * 520}px;top:720px">{txt}</div>', IN(f"#rs{n}", s.at(tw)))
s = S("s6", 20.6, end("s6")).board()
s.raw(f'<div id="ok" class="card" style="left:1000px;top:250px;width:700px;padding:30px;font-size:44px;text-align:right">'
      f'<div style="color:{GREEN};font-size:56px">✓ ثابت</div><div style="margin-top:20px">+6 مليار درهم (إعلان 2022)</div><div>1.089 سرير · 33 طابق</div></div>'
      f'<div id="ko" class="card" style="left:220px;top:250px;width:700px;padding:30px;font-size:44px;text-align:right;border-top-color:{RED}">'
      f'<div style="color:{RED};font-size:56px">؟ ما معروفش</div><div style="margin-top:20px">التكلفة النهائية مع التجهيزات</div><div>النهار بالضبط ديال الافتتاح</div></div>',
      IN("#ok", s.at(20.7)) + IN("#ko", s.at(23.7)))

# ================================================================ s7 — biggest or tallest
S("s7", 0, 8.2).board().raw('<img id="g7" src="assets/img/logo_guinness.png" style="position:absolute;left:810px;top:160px;width:300px;height:300px;">',
                            'tl.fromTo("#g7",{opacity:0,scale:0.85},{opacity:1,scale:1,duration:0.35,ease:"back.out(1.7)"},0.1);') \
    .tag("5. الأكبر ولا الأعلى؟", 0.2, top=560).words([("أكبر", 2.2), ("مستشفى", 2.6), ("فإفريقيا؟", 3.3)], keys=(0,), y=760, size=84)
s = S("s7", 8.2, 18.7).photocard("baragwanath.jpg", 760, 450, x=1060, y=180, credit="مستشفى كريس هاني باراغواناث · سويطو")
for n, (name, v, col, tw) in enumerate([("ابن سينا الجديد", 1089, "#8FA3C7", 9.5), ("باراغواناث", 3294, GOLD, 10.0)]):
    w = int(820 * v / 3294)
    s.raw(f'<div id="hb{n}" style="position:absolute;left:140px;top:{720 + n * 130}px;width:{w}px;height:80px;background:{col};transform-origin:0 50%"></div>'
          f'<div id="hl{n}" class="lab" style="left:{170 + w}px;top:{728 + n * 130}px;direction:rtl">{name} · {v:,}</div>'.replace(",", "."),
          f'tl.fromTo("#hb{n}",{{scaleX:0}},{{scaleX:1,duration:0.7,ease:"power3.out"}},{s.at(tw):.2f});' + IN(f"#hl{n}", s.at(tw) + 0.4))
s.nums([(3, PRE("×"), "الأسرة", 12.8)], top=230).raw(f'<div id="st7" class="stamp" style="left:1180px;top:700px;color:{RED};border-color:{RED}">الأكبر ✗</div>',
                                                       f'tl.fromTo("#st7",{{opacity:0,scale:1.8}},{{opacity:1,scale:1,duration:0.3,ease:"back.out(2)"}},{s.at(16.2):.2f});')
s = S("s7", 18.7, 38.1).board().tag("العلو", 19.5, top=70)
HB = [("ابن سينا\n(الوزير)", 150, GOLD, 21.7), ("ابن سينا\n(المهندسين)", 140, "#d9a400", 27.0), ("Guy's · لندن", 148.65, "#8FA3C7", 32.6), ("المكسيك", 179, "#8FA3C7", 36.5)]
for n, (name, v, col, tw) in enumerate(HB):
    h = int(620 * v / 179); x = 1920 - 300 - n * 400
    s.raw(f'<div id="vb{n}" class="bar" style="left:{x - 110}px;top:{900 - h}px;width:220px;height:{h}px;background:{col}"></div>'
          f'<div id="vv{n}" class="lab" style="left:{x - 150}px;width:300px;text-align:center;top:{900 - h - 64}px;direction:ltr;color:{GOLD}">{str(v).replace(".", ",")} م</div>'
          f'<div id="vn{n}" class="lab" style="left:{x - 170}px;width:340px;text-align:center;top:920px;font-size:32px;white-space:pre-line">{name}</div>',
          f'tl.fromTo("#vb{n}",{{scaleY:0}},{{scaleY:1,duration:0.7,ease:"power3.out"}},{s.at(tw):.2f});' + IN(f"#vv{n}", s.at(tw) + 0.5) + IN(f"#vn{n}", s.at(tw) + 0.2))
S("s7", 38.1, end("s7")).video("rv_tallest_night.mp4", 0.0, credit=None, cr="TOP TOURIST") \
    .raw(f'<div id="st8" class="stamp" style="left:560px;top:420px;color:{GOLD};border-color:{GOLD}">الأعلى فإفريقيا؟ حسب الوزير</div>',
         f'tl.fromTo("#st8",{{opacity:0,scale:1.8}},{{opacity:1,scale:1,duration:0.3,ease:"back.out(2)"}},0.5);') \
    .note("الرقم بالضبط خاصو يتأكد ملي يتفتح", 41.6, bottom=170)

# ================================================================ s7b — beds per 1,000
s = S("s7b", 0, 19.9).board().tag("سرير لكل 1.000 نسمة", 4.2, top=90, sub="آخر أرقام دولية متاحة (2015–2017)")
for n, (name, v, tw) in enumerate([("المغرب", 1.0, 7.7), ("مصر", 1.4, 9.7), ("الجزائر", 1.9, 12.8), ("تونس", 2.2, 14.6)]):
    w = int(1100 * v / 2.2); col = GOLD if n == 0 else "#8FA3C7"
    s.raw(f'<div id="bb{n}" class="hbar" style="right:420px;top:{360 + n * 140}px;width:{w}px;background:{col}"></div>'
          f'<div id="bn{n}" class="lab" style="right:120px;width:280px;text-align:left;top:{368 + n * 140}px">{name}</div>'
          f'<div id="bv{n}" class="lab" style="right:{440 + w}px;top:{368 + n * 140}px;color:{GOLD};direction:ltr">{str(v).replace(".", ",")}</div>',
          IN(f"#bn{n}", s.at(tw) - 0.2) + f'tl.fromTo("#bb{n}",{{scaleX:0}},{{scaleX:1,duration:0.6,ease:"power3.out"}},{s.at(tw):.2f});' + IN(f"#bv{n}", s.at(tw) + 0.4))
S("s7b", 19.9, end("s7b")).video("rv_block_night.mp4", 0.0, credit=None) \
    .tag("جهة الرباط-سلا-القنيطرة", 20.3).nums([(4433, I(0), "سرير · 2022", 23.9)], top=330) \
    .note("ابن سينا الجديد كيعوّض القديم", 28.9, bottom=180)

# ================================================================ s8 — national map
MAP = open(os.path.join(HERE, "hf_map_min.json")).read()
V = (-5.0, 31.9, 88.0)


def proj(lon, lat):
    k = math.cos(V[1] * math.pi / 180)
    return 960 + (lon - V[0]) * V[2] * k, 540 - (lat - V[1]) * V[2]


CHU = [("الرباط · ابن سينا", -6.85, 34.0, 0.2, GOLD), ("طنجة · 2023", -5.81, 35.76, 1.9, "#fff"), ("أكادير · 867 سرير", -9.6, 30.42, 5.8, "#fff"),
       ("العيون · 500 سرير", -13.2, 27.15, 12.6, "#fff"), ("كلميم", -10.06, 28.99, 17.4, "#8FA3C7"), ("الرشيدية", -4.43, 31.93, 17.8, "#8FA3C7"),
       ("بني ملال", -6.35, 32.34, 18.7, "#8FA3C7")]
s = S("s8", 0, end("s8"))
s.raw('<div id="mapw" style="position:absolute;inset:0">', '')
s.raw('<canvas id="mapc" width="1920" height="1080" style="position:absolute;left:0;top:0"></canvas>',
      "const M=" + MAP + ";(function(){const cv=document.querySelector('#mapc'),c=cv.getContext('2d');c.fillStyle='#0A1830';c.fillRect(0,0,1920,1080);"
      f"const v={list(V)},k=Math.cos(v[1]*Math.PI/180),P=(lo,la)=>[960+(lo-v[0])*v[2]*k,540-(la-v[1])*v[2]];"
      "for(const e of M){c.beginPath();e.ring.forEach((p,i)=>{const q=P(p[0],p[1]);i?c.lineTo(q[0],q[1]):c.moveTo(q[0],q[1]);});c.closePath();"
      "c.fillStyle=(e.id==='MA'||e.id==='EH')?'#E3E8F1':'#10213f';c.fill();}})();")
pts = [proj(lo, la) for _, lo, la, _, _ in CHU]
order = [1, 0, 6, 5, 2, 4, 3]
path = "M" + " L".join(f"{pts[i][0]:.0f} {pts[i][1]:.0f}" for i in order)
s.raw(f'<svg width="1920" height="1080" style="position:absolute;left:0;top:0"><path id="mp" d="{path}" fill="none" stroke="{GOLD}" stroke-width="6" stroke-dasharray="3000" stroke-dashoffset="3000"/></svg>',
      f'tl.to("#mp",{{strokeDashoffset:0,duration:19,ease:"none"}},0.2);')
for n, ((name, lo, la, tw, col), (x, y)) in enumerate(zip(CHU, pts)):
    s.raw(f'<div id="cd{n}" style="position:absolute;left:{x - 16:.0f}px;top:{y - 16:.0f}px;width:32px;height:32px;border-radius:50%;background:{col};border:5px solid #0A1830;box-shadow:0 0 0 4px {GOLD}"></div>'
          f'<div id="cl{n}" class="lab" style="left:{x + 30:.0f}px;top:{y - 30:.0f}px;font-size:34px;color:#0A1830;text-shadow:none;background:rgba(255,255,255,.85);padding:0 12px 4px;border-radius:6px">{name}</div>',
          f'tl.fromTo("#cd{n}",{{opacity:0,scale:2.4}},{{opacity:1,scale:1,duration:0.35,ease:"back.out(2)"}},{s.at(tw):.2f});' + IN(f"#cl{n}", s.at(tw) + 0.15))
rx, ry = proj(-6.85, 34.0)
s.raw('</div>', f'gsap.set("#mapw",{{transformOrigin:"{rx:.0f}px {ry:.0f}px"}});tl.fromTo("#mapw",{{scale:2.6}},{{scale:1,duration:3.2,ease:"power2.inOut"}},0);')
s.tag("المستشفيات الجامعية", 0.3, top=40).nums([(3852, IP, "سرير جديد فالـ CHU", 23.6)], top=780)

# ================================================================ s9 — who will work there (open-loop answer)
S("s9", 0, 8.4).image("nurses.jpg", kb=(1.04, 1.12), ai=True).tag("6. شكون غادي يخدم فيه؟", 0.2) \
    .nums([(8, PRE("~"), "أطباء لكل 10.000 نسمة", 4.1)], top=600)
s = S("s9", 8.4, 19.0).board()
s.raw('<img id="who" src="assets/img/logo_who.svg" style="position:absolute;left:810px;top:120px;width:300px;height:200px;border:6px solid #fff">', IN("#who", 0.2))
s.nums([(4.45, DEC(2), "عتبة WHO · مهنيي الصحة / 1.000", 11.4), (2, PRE("~"), "المغرب", 16.1)], top=420)
S("s9", 19.0, 28.8).image("doctor_corridor.jpg", kb=(1.04, 1.12), ai=True) \
    .nums([(83000, I(0), "خصاص فمهنيي الصحة", 23.1)], top=380).note("ما غاديش يتعمّر قبل 2029", 26.3, bottom=200)
S("s9", 28.8, 34.7).image("coat_airport.jpg", kb=(1.04, 1.12), ai=True).nums([(700, PRE("600–"), "طبيب كيهاجرو كل عام", 30.8)], top=380)
S("s9", 34.7, 43.9).board().tag("مناصب 2026", 34.8, top=90) \
    .nums([(8000, I(0), "منصب فالصحة", 36.6), (5000, I(0), "ممرضين وتقنيين", 38.5), (250, PRE(""), "أطباء عامين", 41.7)], top=380)
S("s9", 43.9, end("s9")).image("fatima_old_er.jpg", kb=(1.12, 1.04), ai=True) \
    .words([("إلا", 48.1), ("ما", 48.6), ("كانش", 48.7), ("الطبيب", 49.0), ("…", 49.4), ("النمرة", 49.9), ("غادي", 50.5), ("تبقى", 50.9), ("طويلة", 51.1)], keys=(3,), y=860, size=60)

# ================================================================ s10 — conclusion + end card
s = S("s10", 0, 12.0).video("rv_outro_night.mp4", 0.0, credit=None, cr="TOP TOURIST")
s.raw(f'<div id="r1" class="stamp" style="left:1220px;top:220px;color:{RED};border-color:{RED}">الأكبر ✗</div>'
      f'<div id="r2" class="stamp" style="left:420px;top:220px;color:{GOLD};border-color:{GOLD}">الأعلى · حسب الوزير</div>',
      f'tl.fromTo("#r1",{{opacity:0,scale:1.8}},{{opacity:1,scale:1,duration:0.3,ease:"back.out(2)"}},{s.at(2.1):.2f});'
      f'tl.fromTo("#r2",{{opacity:0,scale:1.8}},{{opacity:1,scale:1,duration:0.3,ease:"back.out(2)"}},{s.at(6.2):.2f});')
s.words([("بالوقت", 10.6), ("اللي", 11.1), ("كتسنا", 11.2), ("فاطمة", 11.7)], keys=(0,), y=840)
S("s10", 12.0, VD["s10"] + 0.6).image("fatima_bus.jpg", kb=(1.3, 1.22), pos="38% 85%", ai=True) \
    .raw(f'<div id="cta" class="card" style="left:360px;top:300px;width:1200px;padding:40px 30px;font-size:58px;line-height:1.4">شحال كتسناو فالمستعجلات؟<div style="color:{GOLD};font-size:46px">كتبوه فالتعليقات 👇</div></div>',
         IN("#cta", 0.3))
s = S("s10", VD["s10"] + 0.6, VD["s10"] + 0.6 + END_CARD).board()
s.raw(f'<div id="ec" style="position:absolute;left:0;right:0;top:360px;text-align:center;color:#fff;font-weight:900;font-size:110px">أرشيبال</div>'
      f'<div id="ec2" style="position:absolute;left:0;right:0;top:530px;text-align:center;color:{GOLD};font-weight:900;font-size:54px">المشاريع الكبار ديال المغرب… بالأرقام</div>',
      IN("#ec", 0.2) + IN("#ec2", 0.6) + 'tl.to("#root",{opacity:0,duration:0.8},' + f"{END_CARD - 0.8:.2f});")

# ---------------------------------------------------------------- overlay: logo + ECG transitions + chapter pin
PIN = {"s3": "2. شكون صمّمو؟", "s4": "1. علاش بالطول؟", "s5": "3. شنو فيه؟", "s6": "4. شحال كلّف؟", "s7": "5. الأكبر ولا الأعلى؟",
       "s7b": "5. الأكبر ولا الأعلى؟", "s9": "6. شكون غادي يخدم فيه؟"}
ecg, pins, js = "", "", ""
for n, k in enumerate(ORDER[1:]):
    t0 = SEC[k] - GAP
    ecg += (f'<div id="ecgw{n}" class="clip" data-start="{t0:.2f}" data-duration="{GAP + 0.3:.2f}" style="position:absolute;inset:0;background:rgba(10,24,48,.0)">'
            f'<svg width="1920" height="1080"><path id="ecg{n}" d="M1920 540 L1150 540 L1110 430 L1070 660 L1030 540 L0 540" fill="none" stroke="{GOLD}" stroke-width="10" '
            f'stroke-dasharray="2500" stroke-dashoffset="2500"/></svg></div>')
    js += f'tl.fromTo("#ecg{n}",{{strokeDashoffset:2500,opacity:1}},{{strokeDashoffset:0,duration:{GAP:.2f},ease:"power1.inOut"}},{t0:.2f});tl.to("#ecg{n}",{{opacity:0,duration:0.25}},{t0 + GAP:.2f});'
for k, txt in PIN.items():
    pins += (f'<div class="pin clip" data-start="{SEC[k] + 2.5:.2f}" data-duration="{VD[k] - 3.0:.2f}">{txt}</div>')
ov = f"""<template>
<style>{FONT}
#root{{position:absolute;inset:0;font-family:Cairo,sans-serif;direction:rtl;pointer-events:none;}}
.logo{{position:absolute;top:34px;left:46px;color:#fff;font-weight:900;font-size:40px;text-shadow:0 0 4px rgba(0,0,0,.9),0 2px 12px rgba(0,0,0,.7);display:flex;align-items:center;gap:12px;direction:ltr;}}
.mina{{width:16px;height:44px;background:#fff;border-radius:3px;position:relative;}}
.mina:before{{content:'';position:absolute;top:-12px;left:2px;width:12px;height:12px;background:#F5B800;border-radius:6px 6px 0 0;}}
.pin{{position:absolute;top:40px;right:46px;background:rgba(10,24,48,.85);color:#fff;font-weight:900;font-size:32px;padding:6px 22px 10px;border-right:6px solid #F5B800;}}
</style>
<div id="root" data-composition-id="overlay" data-width="1920" data-height="1080">
<div class="logo clip" data-start="0" data-duration="{VOEND + 0.6:.2f}"><div class="mina"></div><span>أرشيبال</span></div>
{pins}{ecg}
</div>
<script>
const tl = gsap.timeline({{ paused: true }});
{js}
window.__timelines["overlay"] = tl;
</script>
</template>"""

os.makedirs(os.path.join(HF, "compositions"), exist_ok=True)
for f in os.listdir(os.path.join(HF, "compositions")):
    os.remove(os.path.join(HF, "compositions", f))
for sc in SCENES:
    open(os.path.join(HF, "compositions", f"{sc.sid}.html"), "w").write(sc.html())
open(os.path.join(HF, "compositions", "overlay.html"), "w").write(ov)
hosts = "".join(f'<div id="{sc.sid}" data-composition-id="{sc.sid}" data-composition-src="compositions/{sc.sid}.html" data-start="{sc.T0:.2f}" '
                f'data-duration="{sc.D:.2f}" data-track-index="1" data-track-kind="graphics" data-width="1920" data-height="1080"></div>\n' for sc in SCENES)
open(os.path.join(HF, "index.html"), "w").write(f"""<!doctype html>
<html lang="ar" data-resolution="landscape">
<head><meta charset="UTF-8"/><meta name="viewport" content="width=1920, height=1080"/>
<script src="https://cdn.jsdelivr.net/npm/gsap@3.15.0/dist/gsap.min.js"></script>
<style>*{{margin:0;padding:0;box-sizing:border-box;}}html,body{{width:1920px;height:1080px;overflow:hidden;background:#0A1830;}}</style>
</head>
<body>
<div id="root" data-composition-id="main" data-start="0" data-duration="{DUR}" data-width="1920" data-height="1080">
{hosts}<div id="overlay" data-composition-id="overlay" data-composition-src="compositions/overlay.html" data-start="0" data-duration="{DUR}" data-track-index="2" data-track-kind="captions" data-width="1920" data-height="1080" style="z-index:10"></div>
<audio id="mix" class="clip" src="assets/audio.wav" data-start="0" data-duration="{DUR}" data-track-index="3" data-volume="1"></audio>
</div>
<script>window.__timelines["main"] = gsap.timeline({{ paused: true }});</script>
</body></html>""")
json.dump({"SEC": SEC, "VD": VD, "VOEND": VOEND, "DUR": DUR, "scenes": [(s.sid, round(s.T0, 2), s.D) for s in SCENES], "events": sorted(EVENTS)},
          open(os.path.join(HERE, "plan.json"), "w"), indent=0)
gaps = [(a.sid, round(b.T0 - (a.T0 + a.D), 2)) for a, b in zip(SCENES, SCENES[1:]) if abs(b.T0 - (a.T0 + a.D)) > 0.02]
print(f"{len(SCENES)} scenes, DUR {DUR}s ({DUR / 60:.1f} min), VO end {VOEND}; gaps/overlaps:", gaps)
