import json,os
os.chdir('/tmp/claude-0/s/158254524427/scratchpad/hfs/test30')
FONT="""@font-face{font-family:Cairo;font-weight:700;src:url('assets/fonts/cairo-arabic-700-normal.woff2') format('woff2');unicode-range:U+0600-06FF,U+0750-077F,U+FB50-FDFF,U+FE70-FEFF,U+200C-200E;}
@font-face{font-family:Cairo;font-weight:900;src:url('assets/fonts/cairo-arabic-900-normal.woff2') format('woff2');unicode-range:U+0600-06FF,U+0750-077F,U+FB50-FDFF,U+FE70-FEFF,U+200C-200E;}
@font-face{font-family:Cairo;font-weight:700;src:url('assets/fonts/cairo-latin-700-normal.woff2') format('woff2');unicode-range:U+0000-00FF,U+2000-206F;}
@font-face{font-family:Cairo;font-weight:900;src:url('assets/fonts/cairo-latin-900-normal.woff2') format('woff2');unicode-range:U+0000-00FF,U+2000-206F;}"""
CSS=FONT+"""
#root{position:absolute;inset:0;overflow:hidden;font-family:Cairo,sans-serif;direction:rtl;background:#0A1830;}
.cam{position:absolute;inset:0;}
.bg{position:absolute;left:0;top:0;width:1920px;height:1080px;object-fit:cover;}
.shade{position:absolute;inset:0;background:radial-gradient(ellipse at 50% 40%,rgba(10,24,48,0) 55%,rgba(10,24,48,.55) 100%);}
.tag{position:absolute;top:96px;left:50%;transform:translateX(-50%);}
.tagbox{background:#0A1830;color:#fff;font-weight:900;font-size:46px;line-height:1;padding:18px 34px 22px 34px;border-right:8px solid #F5B800;white-space:nowrap;box-shadow:0 10px 30px rgba(0,0,0,.35);}
.num{position:absolute;top:220px;right:150px;}
.numbox{background:rgba(10,24,48,.92);border-right:8px solid #F5B800;padding:14px 36px 18px 36px;text-align:center;box-shadow:0 10px 30px rgba(0,0,0,.35);}
.numv{min-width:440px;direction:ltr;color:#F5B800;font-weight:900;font-size:110px;line-height:1.05;}
.numc{color:#fff;font-weight:700;font-size:36px;line-height:1.2;}
.note{position:absolute;bottom:200px;left:50%;transform:translateX(-50%);}
.notebox{background:#F5B800;color:#0A1830;font-weight:900;font-size:40px;padding:10px 30px 14px;white-space:nowrap;}
.credit{position:absolute;bottom:34px;right:40px;color:rgba(255,255,255,.8);font-size:24px;font-weight:700;text-shadow:0 1px 6px rgba(0,0,0,.8);}
"""
def scene(sid, dur, body, js):
    return f"""<template>
<style>{CSS}</style>
<div id="root" data-composition-id="{sid}" data-width="1920" data-height="1080">
{body}
</div>
<script>
const tl = gsap.timeline({{ paused: true }});
const D = {dur};
// whip in / whip out
tl.fromTo("#{sid}-cam", {{ x: 260, filter: "blur(28px)" }}, {{ x: 0, filter: "blur(0px)", duration: 0.26, ease: "power3.out" }}, 0);
tl.to("#{sid}-cam", {{ x: -260, filter: "blur(28px)", duration: 0.22, ease: "power3.in" }}, D - 0.22);
{js}
window.__timelines["{sid}"] = tl;
</script>
</template>"""
def photo(sid,src,dur,kb=(1.0,1.08),pos='50% 50%'):
    body=f'<img id="{sid}-bg" class="bg" src="assets/img/{src}" style="object-position:{pos}">'
    js=f'tl.fromTo("#{sid}-bg",{{scale:{kb[0]}}},{{scale:{kb[1]},duration:D,ease:"none"}},0);'
    return body,js
def tag(sid,i,text,t,dur):
    b=f'<div id="{sid}-tag{i}" class="tag clip" data-start="{t}" data-duration="{dur}"><div id="{sid}-tag{i}b" class="tagbox">{text}</div></div>'
    j=f'tl.fromTo("#{sid}-tag{i}b",{{y:-30,opacity:0}},{{y:0,opacity:1,duration:0.3,ease:"power3.out"}},{t});'
    return b,j
def num(sid,i,v0,v1,cap,t,dur,tc=None,pre=''):
    b=f'<div id="{sid}-num{i}" class="num clip" data-start="{t}" data-duration="{dur}"><div id="{sid}-num{i}b" class="numbox"><div id="{sid}-num{i}v" class="numv">{pre}{v1:,}</div><div id="{sid}-num{i}c" class="numc">{cap}</div></div></div>'
    tc=tc if tc is not None else t+0.1
    j=(f'tl.fromTo("#{sid}-num{i}b",{{scale:0.85,opacity:0}},{{scale:1,opacity:1,duration:0.3,ease:"back.out(1.6)"}},{t});'
       f'{{const o={{v:{v0}}},el=document.querySelector("#{sid}-num{i}v");tl.fromTo(o,{{v:{v0}}},{{v:{v1},duration:1.1,ease:"power2.out",onUpdate:()=>{{el.textContent="{pre}"+Math.round(o.v).toLocaleString("en-US");}}}},{tc});}}')
    return b,j
def note(sid,i,text,t,dur):
    b=f'<div id="{sid}-note{i}" class="note clip" data-start="{t}" data-duration="{dur}"><div id="{sid}-note{i}b" class="notebox">{text}</div></div>'
    j=f'tl.fromTo("#{sid}-note{i}b",{{y:30,opacity:0}},{{y:0,opacity:1,duration:0.3,ease:"power3.out"}},{t});'
    return b,j
def credit(text): return f'<div class="credit" data-layout-ignore style="direction:{"ltr" if "Wikimedia" in text else "rtl"}">{text}</div>'

scenes=[]
# S1 gallery 0-7.2
sid='gallery';D=7.2;b,j=photo(sid,'gallery_h2.webp',D,(1.0,1.12),'50% 60%')
t1=tag(sid,1,'السؤال الكبير',0.25,1.15); t2=tag(sid,2,'الطاقة الاستيعابية المعلنة',1.45,D-1.45)
n=num(sid,1,0,115000,'متفرج',3.0,D-3.0,3.1)
scenes.append((sid,D,f'<div id="{sid}-cam" class="cam">{b}<div class="shade"></div>{t1[0]}{t2[0]}{n[0]}{credit("تصور توضيحي (ذكاء اصطناعي)")}</div>',j+t1[1]+t2[1]+n[1]))
# S2 Camp Nou 7.2-14.82
sid='campnou';D=round(14.82-7.2,2);b,j=photo(sid,'campnou.jpg',D)
t1=tag(sid,1,'كامب نو — برشلونة',0.2,D-0.2); n1=num(sid,1,0,99000,'قبل الإصلاح',2.1,4.2,2.2,'≈ '); n2=num(sid,2,99000,105000,'بعد الإصلاح',6.3,D-6.3,6.35,'≈ ')
nt=note(sid,1,'أكبر ملعب فأوروبا',1.2,D-1.2)
scenes.append((sid,D,f'<div id="{sid}-cam" class="cam">{b}<div class="shade"></div>{t1[0]}{nt[0]}{n1[0]}{n2[0]}{credit("Oh-Barcelona.com / Wikimedia Commons / CC BY 2.0")}</div>',j+t1[1]+nt[1]+n1[1]+n2[1]))
# S3 Michigan 14.82-20.76
sid='michigan';D=round(20.76-14.82,2);b,j=photo(sid,'michigan.jpg',D)
t1=tag(sid,1,'ميشيغان — أمريكا',0.2,D-0.2); n1=num(sid,1,0,107601,'متفرج',1.4,D-1.4,1.5); nt=note(sid,1,'ديال كرة القدم الأمريكية',2.85,D-2.85)
scenes.append((sid,D,f'<div id="{sid}-cam" class="cam">{b}<div class="shade"></div>{t1[0]}{nt[0]}{n1[0]}{credit("Lectrician2 / Wikimedia Commons / CC BY-SA 4.0")}</div>',j+t1[1]+nt[1]+n1[1]))
# S4 Rungrado 20.76-26.88
sid='rungrado';D=round(26.88-20.76,2);b,j=photo(sid,'rungrado.webp',D)
t1=tag(sid,1,'رونغرادو — كوريا الشمالية',0.2,D-0.2); n1=num(sid,1,0,114000,'متفرج (كيتقال)',1.4,D-1.4,1.5,'≈ '); nt=note(sid,1,'أكبر ملعب ديال الكورة دابا',2.3,D-2.3)
scenes.append((sid,D,f'<div id="{sid}-cam" class="cam">{b}<div class="shade"></div>{t1[0]}{nt[0]}{n1[0]}{credit("صورة توضيحية (ذكاء اصطناعي)")}</div>',j+t1[1]+nt[1]+n1[1]))
# S5 chart board 26.88-34.6
sid='chart';D=round(34.6-26.88,2)
bars=[('كامب نو',105000,0.35,'#8FA3C7'),('ميشيغان',107601,0.75,'#8FA3C7'),('رونغرادو',114000,1.15,'#8FA3C7'),('الحسن الثاني',115000,1.6,'#F5B800')]
maxv=120000;H=430;base=720;bw=230;gap=120;x0=(1920-(4*bw+3*gap))//2
bb='';bj=''
for i,(nm,v,t,c) in enumerate(bars):
    x=x0+i*(bw+gap);h=round(H*v/maxv)
    bb+=f'<div id="{sid}-bar{i}" style="position:absolute;left:{x}px;top:{base-h}px;width:{bw}px;height:{h}px;background:{c};transform-origin:50% 100%;"></div>'
    bb+=f'<div id="{sid}-bv{i}" style="position:absolute;left:{x-40}px;width:{bw+80}px;top:{base-h-70}px;text-align:center;direction:ltr;color:{"#F5B800" if i==3 else "#fff"};font-weight:900;font-size:48px;">{v:,}</div>'
    bb+=f'<div id="{sid}-bn{i}" style="position:absolute;left:{x-40}px;width:{bw+80}px;top:{base+18}px;text-align:center;color:{"#F5B800" if i==3 else "#cfd8ea"};font-weight:{900 if i==3 else 700};font-size:40px;">{nm}</div>'
    bj+=f'tl.fromTo("#{sid}-bar{i}",{{scaleY:0}},{{scaleY:1,duration:0.55,ease:"power3.out"}},{t});tl.fromTo(["#{sid}-bv{i}","#{sid}-bn{i}"],{{opacity:0,y:20}},{{opacity:1,y:0,duration:0.3}},{t+0.3});'
bb+=f'<div style="position:absolute;left:{x0-40}px;width:{4*bw+3*gap+80}px;top:{base}px;height:4px;background:#cfd8ea;"></div>'
t1=tag(sid,1,'الطاقة الاستيعابية (متفرج)',0.2,D-0.2); nt=note(sid,1,'أكبر ملعب ديال كرة القدم فالعالم؟',5.25,D-5.25); nt=(nt[0].replace('class="note clip"','class="note clip" style="bottom:160px"'),nt[1])
ring=f'<div id="{sid}-ring" class="clip" data-start="4.1" data-duration="{round(D-4.1,2)}" style="position:absolute;left:{x0+3*(bw+gap)-30}px;top:{base-round(H*115000/maxv)-110}px;width:{bw+60}px;height:{round(H*115000/maxv)+130}px;"><div id="{sid}-ringb" style="width:100%;height:100%;border:5px solid #F5B800;border-radius:28px;"></div></div>'
bj+=f'tl.fromTo("#{sid}-ringb",{{scale:1.25,opacity:0}},{{scale:1,opacity:1,duration:0.35,ease:"back.out(2)"}},4.1);'
scenes.append((sid,D,f'<div id="{sid}-cam" class="cam" style="background:radial-gradient(ellipse at 50% 45%,#13284d 0%,#0A1830 70%);">{t1[0]}{bb}{ring}{credit("الأرقام: الطاقة المعلنة / التقديرات المتداولة")}</div>',bj+t1[1]))

starts=[0,7.2,14.82,20.76,26.88]
hosts=''
for (sid,D,body,js),st in zip(scenes,starts):
    open(f'compositions/{sid}.html','w').write(scene(sid,D,body,js))
    hosts+=f'<div id="{sid}" data-composition-id="{sid}" data-composition-src="compositions/{sid}.html" data-start="{st}" data-duration="{D}" data-track-index="1" data-track-kind="graphics" data-width="1920" data-height="1080"></div>\n'
# overlay: logo + subtitles
subs=json.load(open('/tmp/claude-0/s/158254524427/scratchpad/stadium/main/subs.json'))['s3']
cap='';cj=''
for i,(a,b2,t) in enumerate(subs):
    if a>=34.6: break
    b2=min(b2,34.6)
    cap+=f'<div id="cap{i}" class="cap clip" data-start="{a:.2f}" data-duration="{b2-a:.2f}"><span id="cap{i}s" class="capbox">{t}</span></div>'
ov=f"""<template>
<style>{FONT}
#root{{position:absolute;inset:0;font-family:Cairo,sans-serif;direction:rtl;pointer-events:none;}}
.logo{{position:absolute;top:34px;left:46px;color:#fff;font-weight:900;font-size:40px;text-shadow:0 0 4px rgba(0,0,0,.9),0 2px 12px rgba(0,0,0,.7);display:flex;align-items:center;gap:12px;direction:ltr;}}
.mina{{width:16px;height:44px;background:#fff;border-radius:3px;position:relative;}}
.mina:before{{content:'';position:absolute;top:-12px;left:2px;width:12px;height:12px;background:#F5B800;border-radius:6px 6px 0 0;}}
.cap{{position:absolute;bottom:92px;left:0;right:0;text-align:center;}}
.capbox{{display:inline-block;background:rgba(10,24,48,.82);color:#fff;font-weight:900;font-size:46px;padding:6px 28px 12px;border-radius:12px;}}
</style>
<div id="root" data-composition-id="overlay" data-width="1920" data-height="1080" data-layout-allow-caption-zone>
<div class="logo"><div class="mina"></div><span>أرشيبال</span></div>
{cap}
</div>
<script>
const tl = gsap.timeline({{ paused: true }});
window.__timelines["overlay"] = tl;
</script>
</template>"""
open('compositions/overlay.html','w').write(ov)
idx=f"""<!doctype html>
<html lang="ar" data-resolution="landscape">
<head><meta charset="UTF-8"/><meta name="viewport" content="width=1920, height=1080"/>
<script src="https://cdn.jsdelivr.net/npm/gsap@3.15.0/dist/gsap.min.js"></script>
<style>*{{margin:0;padding:0;box-sizing:border-box;}}html,body{{width:1920px;height:1080px;overflow:hidden;background:#0A1830;}}</style>
</head>
<body>
<div id="root" data-composition-id="main" data-start="0" data-duration="34.6" data-width="1920" data-height="1080">
{hosts}<div id="overlay" data-composition-id="overlay" data-composition-src="compositions/overlay.html" data-start="0" data-duration="34.6" data-track-index="2" data-track-kind="captions" data-width="1920" data-height="1080" style="z-index:10"></div>
<audio id="mix" class="clip" src="assets/audio.wav" data-start="0" data-duration="34.6" data-track-index="3" data-volume="1"></audio>
</div>
<script>window.__timelines["main"] = gsap.timeline({{ paused: true }});</script>
</body></html>"""
open('index.html','w').write(idx)
print('ok')
