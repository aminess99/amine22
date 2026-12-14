import json,os,math
import os
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT+'/hfs/full')
DUR=264.0
NAVY='#0A1830';GOLD='#F5B800'
FONT="""@font-face{font-family:Cairo;font-weight:700;src:url('assets/fonts/cairo-arabic-700-normal.woff2') format('woff2');unicode-range:U+0600-06FF,U+0750-077F,U+FB50-FDFF,U+FE70-FEFF,U+200C-200E;}
@font-face{font-family:Cairo;font-weight:900;src:url('assets/fonts/cairo-arabic-900-normal.woff2') format('woff2');unicode-range:U+0600-06FF,U+0750-077F,U+FB50-FDFF,U+FE70-FEFF,U+200C-200E;}
@font-face{font-family:Cairo;font-weight:700;src:url('assets/fonts/cairo-latin-700-normal.woff2') format('woff2');unicode-range:U+0000-00FF,U+2000-206F,U+2190-21FF,U+2212;}
@font-face{font-family:Cairo;font-weight:900;src:url('assets/fonts/cairo-latin-900-normal.woff2') format('woff2');unicode-range:U+0000-00FF,U+2000-206F,U+2190-21FF,U+2212;}"""
CSS=FONT+"""
#root{position:absolute;inset:0;overflow:hidden;font-family:Cairo,sans-serif;direction:rtl;background:#0A1830;}
.cam{position:absolute;inset:0;}
.bg{position:absolute;left:0;top:0;width:1920px;height:1080px;object-fit:cover;}
.board{position:absolute;inset:0;background:radial-gradient(ellipse at 50% 45%,#13284d 0%,#0A1830 70%);}
.dim{position:absolute;inset:0;background:rgba(10,24,48,.55);}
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
.card{position:absolute;background:#fff;color:#0A1830;border-top:8px solid #F5B800;box-shadow:0 16px 40px rgba(0,0,0,.4);text-align:center;font-weight:900;}
.lbl{position:absolute;color:#fff;font-weight:900;font-size:38px;white-space:nowrap;text-shadow:0 2px 10px rgba(0,0,0,.9);}
.row{position:absolute;right:300px;display:flex;align-items:center;gap:30px;color:#fff;font-weight:900;font-size:56px;white-space:nowrap;}
.ico{width:84px;height:84px;border-radius:42px;display:flex;align-items:center;justify-content:center;flex:none;}
"""
X_SVG='<svg width="46" height="46" viewBox="0 0 46 46"><path d="M9 9 L37 37 M37 9 L9 37" stroke="#fff" stroke-width="8" stroke-linecap="round"/></svg>'
V_SVG='<svg width="50" height="46" viewBox="0 0 50 46"><path d="M7 24 L20 37 L43 9" fill="none" stroke="#fff" stroke-width="8" stroke-linecap="round" stroke-linejoin="round"/></svg>'
WARN_SVG='<svg width="190" height="170" viewBox="0 0 190 170"><path d="M95 10 L182 160 L8 160 Z" fill="#F5B800" stroke="#F5B800" stroke-width="10" stroke-linejoin="round"/><rect x="86" y="58" width="18" height="58" rx="8" fill="#0A1830"/><circle cx="95" cy="135" r="10" fill="#0A1830"/></svg>'
BELL_SVG='<svg width="54" height="54" viewBox="0 0 24 24"><path fill="#fff" d="M12 22a2.5 2.5 0 0 0 2.45-2h-4.9A2.5 2.5 0 0 0 12 22zm7-6V11a7 7 0 0 0-5.5-6.84V3.5a1.5 1.5 0 0 0-3 0v.66A7 7 0 0 0 5 11v5l-2 2v1h18v-1z"/></svg>'
CHAT_SVG='<svg width="70" height="70" viewBox="0 0 24 24"><path fill="#0A1830" d="M4 3h16a2 2 0 0 1 2 2v11a2 2 0 0 1-2 2H8l-5 4V5a2 2 0 0 1 2-2z"/><circle cx="8" cy="10.5" r="1.4" fill="#F5B800"/><circle cx="12" cy="10.5" r="1.4" fill="#F5B800"/><circle cx="16" cy="10.5" r="1.4" fill="#F5B800"/></svg>'
AI='صورة توضيحية (ذكاء اصطناعي)'; D3='تصور توضيحي (3D)'; GAL='تصور توضيحي (ذكاء اصطناعي)'

class Sc:
    def __init__(s,sid,t0,t1,tin):
        s.sid=sid;s.t0=t0;s.t1=t1;s.D=round(t1-t0,2);s.tin=tin;s.b=[];s.j=[];s.under=[];s.camstyle=''
    def add(s,p):
        s.b.append(p[0]);s.j.append(p[1]);return s
    def html(s,tout):
        sid=s.sid;D=s.D;c=f'#{sid}-cam';tr=''
        if s.tin=='whip': tr+=f'tl.fromTo("{c}",{{x:200,scale:1.24,filter:"blur(28px)"}},{{x:0,scale:1,filter:"blur(0px)",duration:0.26,ease:"power3.out"}},0);'
        elif s.tin=='zoom': tr+=f'tl.fromTo("{c}",{{scale:1.22,filter:"blur(20px)"}},{{scale:1,filter:"blur(0px)",duration:0.34,ease:"power3.out"}},0);'
        elif s.tin=='fade': tr+=f'tl.fromTo("{c}",{{opacity:0}},{{opacity:1,duration:0.4,ease:"power1.out"}},0);'
        elif s.tin=='push': tr+=f'tl.fromTo("{c}",{{x:-900,opacity:0,filter:"blur(14px)"}},{{x:0,opacity:1,filter:"blur(0px)",duration:0.36,ease:"power3.out"}},0);'
        if tout=='whip': tr+=f'tl.to("{c}",{{x:-200,scale:1.24,filter:"blur(28px)",duration:0.22,ease:"power3.in"}},{D-0.22:.2f});'
        elif tout=='zoom': tr+=f'tl.to("{c}",{{scale:1.3,filter:"blur(20px)",duration:0.22,ease:"power2.in"}},{D-0.22:.2f});'
        elif tout=='fade': tr+=f'tl.to("{c}",{{opacity:0,duration:0.3,ease:"power1.in"}},{D-0.3:.2f});'
        elif tout=='push': tr+=f'tl.to("{c}",{{x:900,opacity:0,filter:"blur(14px)",duration:0.25,ease:"power3.in"}},{D-0.25:.2f});'
        black=''
        if tout=='black':
            black=f'<div id="{sid}-blk" style="position:absolute;inset:0;background:#000;opacity:0;"></div>'
            tr+=f'tl.fromTo("#{sid}-blk",{{opacity:0}},{{opacity:1,duration:0.7,ease:"power1.in"}},{D-0.7:.2f});'
        return f"""<template>
<style>{CSS}</style>
<div id="root" data-composition-id="{sid}" data-width="1920" data-height="1080">
<div id="{sid}-cam" class="cam" style="{s.camstyle}"><div id="{sid}-drift" class="cam">
{''.join(s.b)}
</div></div>{black}
</div>
<script>
const tl = gsap.timeline({{ paused: true }});
const D = {D};
{tr}
tl.fromTo("#{sid}-drift",{{scale:1}},{{scale:1.035,duration:D,ease:"none"}},0);
{''.join(s.j)}
window.__timelines["{sid}"] = tl;
</script>
</template>"""

def photo(sid,i,src,t,dur,kb=(1.0,1.08),pos='50% 50%',extra=''):
    h=f'<img id="{sid}-bg{i}" class="bg clip" data-start="{t}" data-duration="{dur:.2f}" src="assets/img/{src}" style="object-position:{pos};{extra}">'
    j=f'tl.fromTo("#{sid}-bg{i}",{{scale:{kb[0]}}},{{scale:{kb[1]},duration:{dur:.2f},ease:"none"}},{t});'
    return h,j
def blurbg(sid,src): return f'<img id="{sid}-blur" class="bg" src="assets/img/{src}">', f'tl.fromTo("#{sid}-blur",{{scale:1.05}},{{scale:1.12,duration:D,ease:"none"}},0);'
def video(sid,src,dur,vs=''):
    return f'<video id="{sid}-v" class="bg" src="assets/clips/{src}" data-start="0" data-duration="{dur:.2f}" data-track-index="0" muted playsinline style="{vs}"></video>',''
def raw(h,j=''): return h,j
def tag(sid,i,text,t,dur):
    return (f'<div id="{sid}-tag{i}" class="tag clip" data-start="{t}" data-duration="{dur:.2f}"><div id="{sid}-tag{i}b" class="tagbox">{text}</div></div>',
            f'tl.fromTo("#{sid}-tag{i}b",{{y:-30,opacity:0}},{{y:0,opacity:1,duration:0.3,ease:"power3.out"}},{t});')
def num(sid,i,v0,v1,cap,t,dur,pre='',top=220):
    h=f'<div id="{sid}-num{i}" class="num clip" data-start="{t}" data-duration="{dur:.2f}" style="top:{top}px"><div id="{sid}-num{i}b" class="numbox"><div id="{sid}-num{i}v" class="numv">{pre}{v1:,}</div><div id="{sid}-num{i}c" class="numc">{cap}</div></div></div>'
    j=(f'tl.fromTo("#{sid}-num{i}b",{{scale:0.85,opacity:0}},{{scale:1,opacity:1,duration:0.3,ease:"back.out(1.6)"}},{t});'
       f'{{const o={{v:{v0}}},el=document.querySelector("#{sid}-num{i}v");tl.fromTo(o,{{v:{v0}}},{{v:{v1},duration:1.1,ease:"power2.out",onUpdate:()=>{{el.textContent="{pre}"+Math.round(o.v).toLocaleString("en-US");}}}},{t+0.1:.2f});}}')
    return h,j
def numtxt(sid,i,text,cap,t,dur,top=220):
    return (f'<div id="{sid}-num{i}" class="num clip" data-start="{t}" data-duration="{dur:.2f}" style="top:{top}px"><div id="{sid}-num{i}b" class="numbox"><div class="numv">{text}</div><div class="numc">{cap}</div></div></div>',
            f'tl.fromTo("#{sid}-num{i}b",{{scale:0.85,opacity:0}},{{scale:1,opacity:1,duration:0.3,ease:"back.out(1.6)"}},{t});')
def note(sid,i,text,t,dur,bottom=200,bg=GOLD,fg=NAVY):
    return (f'<div id="{sid}-note{i}" class="note clip" data-start="{t}" data-duration="{dur:.2f}" style="bottom:{bottom}px"><div id="{sid}-note{i}b" class="notebox" style="background:{bg};color:{fg}">{text}</div></div>',
            f'tl.fromTo("#{sid}-note{i}b",{{y:30,opacity:0}},{{y:0,opacity:1,duration:0.3,ease:"power3.out"}},{t});')
def credit(sid,i,text,t=0,dur=None):
    ltr='Wikimedia' in text
    if dur is None: return f'<div class="credit" data-layout-ignore style="direction:{"ltr" if ltr else "rtl"}">{text}</div>',''
    return f'<div id="{sid}-cr{i}" class="credit clip" data-start="{t}" data-duration="{dur:.2f}" data-layout-ignore style="direction:{"ltr" if ltr else "rtl"}">{text}</div>',''
def pop(sel,t,fr='scale:0.8,opacity:0',to='scale:1,opacity:1',d=0.32,e='back.out(1.7)'):
    return f'tl.fromTo("{sel}",{{{fr}}},{{{to},duration:{d},ease:"{e}"}},{t:.2f});'

# ---------- timing ----------
T=json.load(open(ROOT+'/stadium/main/timing.json'));ORDER=['s1','s2','s3','s4','s5','s6','s7']
SEC={};t=0.5
for k in ORDER: SEC[k]=round(t,2); t+=T[k]['dur']+0.7
S7CUT=17.38; VOEND=SEC['s7']+S7CUT
OUT0=round(VOEND+0.04,2)
print('SEC',SEC,'VOEND',VOEND)

MAP=open(ROOT+'/hfs/map_min.json').read()
def proj(lon,lat,v):
    k=math.cos(v[1]*math.pi/180); return 960+(lon-v[0])*v[2]*k, 540-(lat-v[1])*v[2]
MAPJS="""const M=%s;
function drawMap(cv,v,fills,grid){const c=cv.getContext('2d');c.fillStyle='#0A1830';c.fillRect(0,0,1920,1080);
const k=Math.cos(v[1]*Math.PI/180),P=(lo,la)=>[960+(lo-v[0])*v[2]*k,540-(la-v[1])*v[2]];
if(grid){c.strokeStyle='rgba(143,163,199,.10)';c.lineWidth=1;const st=v[2]>400?0.25:(v[2]>150?1:5);
for(let lo=Math.floor((v[0]-60)/st)*st;lo<v[0]+60;lo+=st){const a=P(lo,v[1]-50),b=P(lo,v[1]+50);if(a[0]<-10||a[0]>1930)continue;c.beginPath();c.moveTo(a[0],a[1]);c.lineTo(b[0],b[1]);c.stroke();}
for(let la=Math.floor((v[1]-40)/st)*st;la<v[1]+40;la+=st){const a=P(v[0]-80,la),b=P(v[0]+80,la);if(a[1]<-10||a[1]>1090)continue;c.beginPath();c.moveTo(a[0],a[1]);c.lineTo(b[0],b[1]);c.stroke();}}
for(const e of M){const f=fills(e.id);c.beginPath();e.ring.forEach((p,i)=>{const q=P(p[0],p[1]);i?c.lineTo(q[0],q[1]):c.moveTo(q[0],q[1]);});c.closePath();c.fillStyle=f;c.fill();
if(e.id!=='MA'&&e.id!=='EH'){c.strokeStyle='rgba(143,163,199,.45)';c.lineWidth=1.5;c.stroke();}}}
function mix(a,b,t){const h=x=>[parseInt(x.slice(1,3),16),parseInt(x.slice(3,5),16),parseInt(x.slice(5,7),16)];const A=h(a),B=h(b);return 'rgb('+A.map((x,i)=>Math.round(x+(B[i]-x)*t)).join(',')+')';}
"""%MAP

scenes=[]
def S(sid,t0,t1,tin):
    s=Sc(sid,t0,t1,tin);scenes.append(s);return s

# ================= S1 =================
V0=(-8.6,29.6,62);V1=(-7.2,33.78,1100)
s=S('s1map',0,10.1,'cut')
s.add(raw(f'<canvas id="s1map-cv" width="1920" height="1080" style="position:absolute;left:0;top:0;width:1920px;height:1080px;"></canvas>',
 MAPJS+"""const cv=document.querySelector('#s1map-cv');const st={p:0};
function dr(){const e=st.p,V0=%s,V1=%s;const v=[V0[0]+(V1[0]-V0[0])*e,V0[1]+(V1[1]-V0[1])*e,Math.exp(Math.log(V0[2])+(Math.log(V1[2])-Math.log(V0[2]))*e)];
drawMap(cv,v,id=>(id==='MA'||id==='EH')?'#E3E8F1':'#1d3157',true);}
dr();tl.fromTo(st,{p:0},{p:1,duration:2.4,ease:"power2.inOut",onUpdate:dr},0.2);"""%(list(V0),list(V1))))
casa=proj(-7.589,33.573,V1);rab=proj(-6.841,34.020,V1);site=proj(-7.27,33.74,V1)
def dot(sid,i,xy,t,col=GOLD,r=13,pulse=False):
    x,y=xy;h=f'<div id="{sid}-d{i}" class="clip" data-start="{t}" data-duration="{10.1-t:.2f}" style="position:absolute;left:{x-r:.0f}px;top:{y-r:.0f}px;width:{2*r}px;height:{2*r}px;"><div id="{sid}-d{i}b" style="width:100%;height:100%;border-radius:50%;background:{col};border:4px solid #fff;box-shadow:0 0 18px rgba(0,0,0,.6);"></div>'
    j=pop(f'#{sid}-d{i}b',t,'scale:0','scale:1',0.3,'back.out(2.5)')
    if pulse:
        h+=f'<div id="{sid}-d{i}p" style="position:absolute;left:-14px;top:-14px;width:{2*r+28}px;height:{2*r+28}px;border-radius:50%;border:4px solid {col};"></div>'
        for k in range(3): j+=f'tl.fromTo("#{sid}-d{i}p",{{scale:0.4,opacity:1}},{{scale:2.2,opacity:0,duration:1.1,ease:"power1.out"{",immediateRender:false" if k else ""}}},{t+0.2+k*1.2:.2f});'
    return h+'</div>',j
def lbl(sid,i,text,xy,t,dx=0,dy=-70,dur=None,size=38,col='#fff'):
    x,y=xy;dur=dur or 10.1-t
    return (f'<div id="{sid}-l{i}" class="lbl clip" data-start="{t}" data-duration="{dur:.2f}" style="left:{x+dx:.0f}px;top:{y+dy:.0f}px;transform:translateX(-50%);font-size:{size}px;color:{col}"><span id="{sid}-l{i}b" style="display:inline-block;background:rgba(10,24,48,.85);padding:4px 18px 8px;">{text}</span></div>',
            pop(f'#{sid}-l{i}b',t,'y:12,opacity:0','y:0,opacity:1',0.28,'power3.out'))
s.add(tag('s1map',1,'1. فين كاين الملعب؟',0.3,9.8))
s.add(dot('s1map',1,site,2.6,pulse=True)).add(lbl('s1map',1,'المنصورية — إقليم بنسليمان',site,2.75,0,-82))
s.add(dot('s1map',2,casa,4.5,'#8FA3C7',11)).add(lbl('s1map',2,'الدار البيضاء',casa,4.6,0,26))
# dashed line casa->site
dx=site[0]-casa[0];dy=site[1]-casa[1];L=math.hypot(dx,dy);ang=math.degrees(math.atan2(dy,dx))
s.add(raw(f'<div id="s1map-ln" class="clip" data-start="4.8" data-duration="5.3" style="position:absolute;left:{casa[0]:.0f}px;top:{casa[1]-3:.0f}px;width:{L-16:.0f}px;height:0;border-top:6px dashed {GOLD};transform-origin:0 50%;transform:rotate({ang:.2f}deg);"></div>',
 f'tl.fromTo("#s1map-ln",{{scaleX:0}},{{scaleX:1,duration:0.9,ease:"power2.out"}},4.8);'))
mid=((casa[0]+site[0])/2,(casa[1]+site[1])/2)
s.add(lbl('s1map',3,'≈ 38 كلم',mid,5.5,-120,-10,size=44,col=GOLD))
s.add(dot('s1map',3,rab,8.7,'#8FA3C7',11)).add(lbl('s1map',4,'الرباط',rab,8.8,0,26))

# grid scene
s=S('s1grid',10.1,17.22,'whip');s.add(raw('<div class="board"></div>'))
cols,rows=14,10;cw,ch,g=62,40,7;gx=170;gy=300
cells=''
for r in range(rows):
    for cc in range(cols):
        x=gx+cc*(cw+g);y=gy+r*(ch+g)
        cells+=f'<div class="s1g-c" style="position:absolute;left:{x}px;top:{y}px;width:{cw}px;height:{ch}px;background:#2f8a4a;border:2px solid #cfe9d6;"></div>'
s.add(raw(f'<div id="s1grid-area" style="position:absolute;left:{gx-20}px;top:{gy-20}px;width:{cols*(cw+g)-g+40}px;height:{rows*(ch+g)-g+40}px;border:4px dashed {GOLD};"></div>{cells}',
 pop('#s1grid-area',0.3,'opacity:0,scale:0.96','opacity:1,scale:1',0.4,'power2.out')+
 f'tl.fromTo(".s1g-c",{{scale:0,opacity:0}},{{scale:1,opacity:1,duration:0.25,ease:"back.out(2)",stagger:{{each:0.012,from:"end"}}}},2.3);'))
s.add(tag('s1grid',1,'المساحة ديال المشروع',0.25,6.9))
s.add(num('s1grid',1,0,100,'هكتار',0.4,6.7,'≈ ',top=300))
s.add(num('s1grid',2,0,140,'تيران ديال الكرة',3.7,3.4,'≈ ',top=590))

s=S('s1road',17.22,24.8,'whip')
s.add(photo('s1road',1,'road.jpg',0,7.58,(1.0,1.1))).add(raw('<div class="shade"></div>'))
s.add(tag('s1road',1,'ماشي غير الملعب: الطرقان',0.2,7.38)).add(note('s1road',1,'ميزانية بالمليارات ديال الدرهم',2.84,4.74))

s=S('s1teaser',24.8,SEC['s2'],'zoom')
s.add(video('s1teaser','teaser.mp4',SEC['s2']-24.8)).add(credit('s1teaser',0,D3))

# ================= S2 =================
o=SEC['s2']
s=S('s2moussem',o,o+5.82,'whip')
s.add(photo('s2moussem',1,'tbourida.webp',0,5.82,(1.0,1.12)))
s.add(raw('<div class="shade"></div>')).add(tag('s2moussem',1,'2. التصميم: روح الموسم',0.25,5.57)).add(credit('s2moussem',0,AI))

s=S('s2orbit',o+5.82,o+11.3,'zoom')
s.add(video('s2orbit','orbit.mp4',5.48,'transform:scale(1.24);transform-origin:50% 100%;')).add(tag('s2orbit',1,'سقف بحال خيمة',0.3,5.18))
s.add(note('s2orbit',1,'شبكة من الألومنيوم',0.5,4.9)).add(credit('s2orbit',0,D3))

s=S('s2design',o+11.3,o+22.48,'whip')
s.add(raw('<div class="board"></div>'))
s.add(tag('s2design',1,'شكون صمّمو؟',0.25,10.93))
s.add(raw(f'<div id="s2design-c1" class="card clip" data-start="0.4" data-duration="10.78" style="right:330px;top:300px;width:540px;padding:44px 20px 40px;"><div style="font-size:64px;line-height:1.2;">العلو + شوي</div><div style="font-size:36px;color:#3b4d6e;font-weight:700;">مكتب مغربي</div></div>',
 pop('#s2design-c1',0.4,'y:40,opacity:0','y:0,opacity:1',0.4,'power3.out')))
s.add(raw(f'<div id="s2design-plus" class="clip" data-start="3.18" data-duration="8" style="position:absolute;left:930px;top:380px;width:60px;text-align:center;color:{GOLD};font-size:90px;font-weight:900;line-height:1;">+</div>',pop('#s2design-plus',3.18)))
s.add(raw(f'<div id="s2design-c2" class="card clip" data-start="3.18" data-duration="8" style="left:330px;top:300px;width:540px;padding:44px 20px 40px;"><div style="font-size:64px;line-height:1.2;direction:ltr;">Populous</div><div style="font-size:36px;color:#3b4d6e;font-weight:700;">شركة عالمية — ملاعب كبار فالعالم</div></div>',
 pop('#s2design-c2',3.18,'y:40,opacity:0','y:0,opacity:1',0.4,'power3.out')))
s.add(raw(f'<div id="s2design-st" class="clip" data-start="7.14" data-duration="4.04" style="position:absolute;left:50%;top:620px;transform:translateX(-50%);"><div id="s2design-stb" style="border:6px solid {GOLD};color:{GOLD};background:rgba(10,24,48,.9);font-weight:900;font-size:50px;padding:8px 40px 14px;white-space:nowrap;transform:rotate(-3deg);">ربحو المسابقة — مارس 2024</div></div>',
 pop('#s2design-stb',7.14,'scale:1.8,opacity:0','scale:1,opacity:1',0.3,'power4.out')))

s=S('s2plane',o+22.48,o+28.92,'zoom')
s.add(video('s2plane','plane.mp4',6.44)).add(tag('s2plane',1,'عصري… بروح مغربية',0.3,6.14)).add(note('s2plane',1,'من الطيارة: تعرف ديريكت بلي هادا فالمغرب',3.5,2.94)).add(credit('s2plane',0,D3))

s=S('s2sub',o+28.92,SEC['s3'],'whip')
s.add(raw('<div class="board"></div>'))
s.add(raw(f"""<div id="s2sub-card" class="card" style="left:50%;top:250px;width:1100px;margin-left:-550px;padding:50px 40px 56px;">
<div style="font-size:52px;line-height:1.35;">المشاريع الكبار ديال المغرب… بالأرقام</div>
<div style="position:relative;height:130px;margin-top:36px;">
<div id="s2sub-btn" style="position:absolute;left:50%;top:0;margin-left:-230px;width:460px;height:120px;border-radius:60px;background:#E62117;display:flex;align-items:center;justify-content:center;gap:22px;">
<span id="s2sub-t1" style="color:#fff;font-size:58px;position:absolute;">اشترك</span><span id="s2sub-t2" style="color:#fff;font-size:58px;position:absolute;opacity:0;">مشترك</span></div>
<div id="s2sub-bell" style="position:absolute;left:50%;top:22px;margin-left:260px;width:76px;height:76px;border-radius:38px;background:#0A1830;display:flex;align-items:center;justify-content:center;">{BELL_SVG}</div></div></div>""",
 pop('#s2sub-card',0.35,'y:60,opacity:0','y:0,opacity:1',0.45,'power3.out')+
 'tl.to("#s2sub-btn",{scale:0.92,duration:0.1,ease:"power1.in"},4.26);tl.to("#s2sub-btn",{scale:1,backgroundColor:"#5b6475",duration:0.2,ease:"back.out(2)"},4.36);'
 'tl.to("#s2sub-t1",{opacity:0,duration:0.12},4.36);tl.to("#s2sub-t2",{opacity:1,duration:0.15},4.4);'
 'tl.fromTo("#s2sub-bell",{rotation:0},{keyframes:[{rotation:-22,duration:0.1},{rotation:20,duration:0.1},{rotation:-14,duration:0.1},{rotation:10,duration:0.1},{rotation:0,duration:0.1}]},4.7);'))
s.add(note('s2sub',1,'اشترك فالقناة 🔔'.replace(' 🔔',''),4.26,4.28,bottom=230))

# ================= S3 =================
o=SEC['s3']
s=S('s3gallery',o,o+7.2,'whip')
s.add(photo('s3gallery',1,'gallery_h2.webp',0,7.2,(1.0,1.12),'50% 60%')).add(raw('<div class="shade"></div>'))
s.add(tag('s3gallery',1,'3. واش بصح أكبر ملعب فالعالم؟',0.25,2.4)).add(tag('s3gallery',2,'الطاقة الاستيعابية المعلنة',2.7,4.5))
s.add(num('s3gallery',1,0,115000,'متفرج',3.0,4.2)).add(credit('s3gallery',0,GAL))
s=S('s3campnou',o+7.2,o+14.82,'whip');D=7.62
s.add(photo('s3campnou',1,'campnou.jpg',0,D)).add(raw('<div class="shade"></div>')).add(tag('s3campnou',1,'كامب نو — برشلونة',0.2,D-0.2))
s.add(note('s3campnou',1,'أكبر ملعب فأوروبا',1.2,D-1.2)).add(num('s3campnou',1,0,99000,'قبل الإصلاح',2.1,4.2,'≈ ')).add(num('s3campnou',2,99000,105000,'بعد الإصلاح',6.3,D-6.3,'≈ '))
s.add(credit('s3campnou',0,'Oh-Barcelona.com / Wikimedia Commons / CC BY 2.0'))
s=S('s3michigan',o+14.82,o+20.76,'whip');D=5.94
s.add(photo('s3michigan',1,'michigan.jpg',0,D)).add(raw('<div class="shade"></div>')).add(tag('s3michigan',1,'ميشيغان — أمريكا',0.2,D-0.2))
s.add(num('s3michigan',1,0,107601,'متفرج',1.4,D-1.4)).add(note('s3michigan',1,'ديال كرة القدم الأمريكية',2.85,D-2.85)).add(credit('s3michigan',0,'Lectrician2 / Wikimedia Commons / CC BY-SA 4.0'))
s=S('s3rungrado',o+20.76,o+26.88,'whip');D=6.12
s.add(photo('s3rungrado',1,'rungrado_real.jpg',0,D,(1.0,1.08))).add(raw('<div class="shade"></div>')).add(tag('s3rungrado',1,'رونغرادو — كوريا الشمالية',0.2,D-0.2))
s.add(num('s3rungrado',1,0,114000,'متفرج (كيتقال)',1.4,D-1.4,'≈ ')).add(note('s3rungrado',1,'أكبر ملعب ديال الكورة دابا',2.3,D-2.3)).add(credit('s3rungrado',0,'KCNA'))
s=S('s3chart',o+26.88,o+34.12,'whip');D=7.24
s.add(raw('<div class="board"></div>'))
bars=[('كامب نو',105000,0.35,'#8FA3C7'),('ميشيغان',107601,0.75,'#8FA3C7'),('رونغرادو',114000,1.15,'#8FA3C7'),('الحسن الثاني',115000,1.6,GOLD)]
maxv=120000;H=430;base=720;bw=230;gap=120;x0=(1920-(4*bw+3*gap))//2
for i,(nm,v,t,c) in enumerate(bars):
    x=x0+i*(bw+gap);h=round(H*v/maxv)
    s.add(raw(f'<div id="s3chart-bar{i}" style="position:absolute;left:{x}px;top:{base-h}px;width:{bw}px;height:{h}px;background:{c};transform-origin:50% 100%;"></div>'
     f'<div id="s3chart-bv{i}" style="position:absolute;left:{x-40}px;width:{bw+80}px;top:{base-h-70}px;text-align:center;direction:ltr;color:{GOLD if i==3 else "#fff"};font-weight:900;font-size:48px;">{v:,}</div>'
     f'<div id="s3chart-bn{i}" style="position:absolute;left:{x-40}px;width:{bw+80}px;top:{base+18}px;text-align:center;color:{GOLD if i==3 else "#cfd8ea"};font-weight:{900 if i==3 else 700};font-size:40px;">{nm}</div>',
     f'tl.fromTo("#s3chart-bar{i}",{{scaleY:0}},{{scaleY:1,duration:0.55,ease:"power3.out"}},{t});tl.fromTo(["#s3chart-bv{i}","#s3chart-bn{i}"],{{opacity:0,y:20}},{{opacity:1,y:0,duration:0.3}},{t+0.3:.2f});'))
s.add(raw(f'<div style="position:absolute;left:{x0-40}px;width:{4*bw+3*gap+80}px;top:{base}px;height:4px;background:#cfd8ea;"></div>'))
hh=round(H*115000/maxv)
s.add(raw(f'<div id="s3chart-ring" class="clip" data-start="4.1" data-duration="3.14" style="position:absolute;left:{x0+3*(bw+gap)-30}px;top:{base-hh-110}px;width:{bw+60}px;height:{hh+130}px;"><div id="s3chart-ringb" style="width:100%;height:100%;border:5px solid {GOLD};border-radius:28px;"></div></div>',
 'tl.fromTo("#s3chart-ringb",{scale:1.25,opacity:0},{scale:1,opacity:1,duration:0.35,ease:"back.out(2)"},4.1);'))
s.add(tag('s3chart',1,'الطاقة الاستيعابية (متفرج)',0.2,7.04)).add(credit('s3chart',0,'الأرقام: الطاقة المعلنة / التقديرات المتداولة'))
s=S('s3modi',o+34.12,o+43.58,'whip');D=9.46
s.add(photo('s3modi',1,'narendra.jpg',0,D)).add(raw('<div class="shade"></div>'))
s.add(tag('s3modi',1,'أكبر ملعب فالعالم (كل الرياضات)',1.42,D-1.42)).add(note('s3modi',1,'ناريندرا مودي — الهند · ديال الكريكيت',3.66,D-3.66))
s.add(num('s3modi',1,0,132000,'متفرج',6.2,D-6.2,'≈ ')).add(credit('s3modi',0,'A Cricket Premi / Wikimedia Commons / CC BY-SA 4.0'))

def ansrow(sid,i,ok,text,sub,t,y,dur):
    ic=V_SVG if ok else X_SVG;col='#1f9d55' if ok else '#d63a3a'
    subh=f'<div style="font-size:36px;color:#cfd8ea;font-weight:700;margin-top:-6px;">{sub}</div>' if sub else ''
    return (f'<div id="{sid}-r{i}" class="row clip" data-start="{t}" data-duration="{dur:.2f}" style="top:{y}px;"><div class="ico" style="background:{col}">{ic}</div><div><div>{text}</div>{subh}</div></div>',
            pop(f'#{sid}-r{i}',t,'x:-60,opacity:0','x:0,opacity:1',0.35,'power3.out'))
s=S('s3answer',o+43.58,SEC['s4'],'whip');D=round(SEC['s4']-(o+43.58),2)
s.add(raw('<div class="board"></div>')).add(tag('s3answer',1,'الجواب',0.2,D-0.2))
s.add(raw(f'<div id="s3answer-q" style="position:absolute;top:250px;left:0;right:0;text-align:center;color:#fff;font-weight:900;font-size:50px;">واش بصح أكبر ملعب فالعالم؟</div>',pop('#s3answer-q',0.12,'opacity:0,y:20','opacity:1,y:0',0.3,'power2.out')))
s.add(ansrow('s3answer',1,False,'أكبر ملعب فالعالم بكل الرياضات','الأول: ناريندرا مودي (الهند)',2.82,400,D-2.82))
s.add(ansrow('s3answer',2,True,'أكبر ملعب ديال كرة القدم فالعالم','إلا تكمل بـ 115,000 متفرج',5.42,580,D-5.42))
s.add(raw(f'<div id="s3answer-hl" class="clip" data-start="7.4" data-duration="{D-7.4:.2f}" style="position:absolute;right:270px;top:560px;width:1180px;height:196px;border:5px solid {GOLD};border-radius:20px;"></div>',pop('#s3answer-hl',7.4,'scale:1.15,opacity:0','scale:1,opacity:1',0.35,'back.out(2)')))
s.add(raw(f'<div id="s3answer-yes" class="clip" data-start="9.6" data-duration="{D-9.6:.2f}" style="position:absolute;left:240px;top:520px;"><div id="s3answer-yesb" style="border:7px solid #1f9d55;color:#1f9d55;background:rgba(255,255,255,.95);font-weight:900;font-size:76px;padding:0 40px 10px;transform:rotate(-8deg);">نعم</div></div>',
 pop('#s3answer-yesb',9.6,'scale:2,opacity:0','scale:1,opacity:1',0.28,'power4.out')))

# ================= S4 =================
o=SEC['s4']
def tx(y): return 1640-(y-2024)*200
TLY=640
def tline(sid,static_years=True):
    h=f'<div style="position:absolute;left:{tx(2030.75):.0f}px;width:{tx(2023.8)-tx(2030.75):.0f}px;top:{TLY-3}px;height:6px;background:#cfd8ea;"></div>'
    for yv in range(2024,2031):
        x=tx(yv);h+=f'<div style="position:absolute;left:{x-9:.0f}px;top:{TLY-9}px;width:18px;height:18px;border-radius:9px;background:#0A1830;border:4px solid #cfd8ea;"></div><div style="position:absolute;left:{x-60:.0f}px;width:120px;top:{TLY+18}px;text-align:center;color:#cfd8ea;font-weight:700;font-size:30px;">{yv}</div>'
    return h,''
def mile(sid,i,yv,title,sub,up,t,dur,col=GOLD,anim=True):
    x=min(max(tx(yv),230),1690);mx=tx(yv)
    if up: pos=f'bottom:{1080-TLY+70}px';stem=f'top:{TLY-70}px;height:70px'
    else: pos=f'top:{TLY+80}px';stem=f'top:{TLY}px;height:80px'
    h=(f'<div id="{sid}-m{i}" class="clip" data-start="{t}" data-duration="{dur:.2f}" style="position:absolute;inset:0;">'
       f'<div style="position:absolute;left:{mx-2:.0f}px;width:4px;{stem};background:{col};"></div>'
       f'<div style="position:absolute;left:{mx-16:.0f}px;top:{TLY-16}px;width:32px;height:32px;border-radius:16px;background:{col};border:4px solid #fff;"></div>'
       f'<div id="{sid}-m{i}c" class="card" style="left:{x-200:.0f}px;width:400px;{pos};padding:12px 10px 16px;border-top-color:{col};"><div style="font-size:42px;line-height:1.25;">{title}</div><div style="font-size:30px;font-weight:700;color:#3b4d6e;line-height:1.3;">{sub}</div></div></div>')
    j=pop(f'#{sid}-m{i}',t,'opacity:0,y:20','opacity:1,y:0',0.35,'power3.out') if anim else ''
    return h,j
s=S('s4time',o,o+8.3,'whip');D=8.3
s.add(photo('s4time',1,'earthworks.webp',0,D,(1.0,1.06))).add(raw('<div class="dim"></div>')).add(tline('s4time'))
s.add(tag('s4time',1,'4. فين وصلات الأشغال؟',0.2,D-0.2))
s.add(mile('s4time',1,2024.2,'مارس 2024','اختيار التصميم',True,1.14,D-1.14)).add(mile('s4time',2,2024.6,'غشت 2024','بداية الحفر والتسوية',False,4.08,D-4.08)).add(credit('s4time',0,AI))
s=S('s4build',o+8.3,o+16.38,'zoom');D=8.08
s.add(photo('s4build',1,'build_real.jpg',0,D,(1.0,1.12),'50% 40%')).add(raw('<div class="shade"></div>')).add(tag('s4build',1,'2026',0.2,D-0.2))
s.add(numtxt('s4build',1,'30–40%','نسبة الأشغال (حسب التقارير)',3.96,D-3.96)).add(note('s4build',1,'الهيكل الرئيسي والمدرجات',5.62,D-5.62))
s=S('s4crane',o+16.38,o+18.5,'cut');D=2.12
s.add(photo('s4crane',1,'crane_beam.webp',0,D,(1.04,1.12))).add(raw('<div class="shade"></div>')).add(note('s4crane',1,'آلاف ديال الخدامة فالورش',0.15,D-0.15)).add(credit('s4crane',0,AI))
s=S('s4deliver',o+18.5,o+22.12,'whip');D=3.62
s.add(raw('<div class="board"></div>')).add(tline('s4deliver'))
s.add(mile('s4deliver',1,2024.2,'مارس 2024','اختيار التصميم',True,0,D,anim=False)).add(mile('s4deliver',2,2024.6,'غشت 2024','بداية الأشغال',False,0,D,anim=False))
s.add(mile('s4deliver',3,2026.4,'2026','<span style="direction:ltr;unicode-bidi:isolate">≈ 30–40%</span>',True,0,D,anim=False))
s.add(mile('s4deliver',4,2027.75,'آخر 2027','التسليم المبرمج',False,0.25,D-0.25))
s.add(mile('s4deliver',5,2030.5,'2030','المونديال',True,1.3,D-1.3,col='#8FA3C7'))
s.add(tag('s4deliver',1,'التسليم',0.2,D-0.2))
s=S('s4lekjaa',o+22.12,o+27.72,'fade');D=5.6
s.add(raw('<div class="board"></div><div id="s4lekjaa-p" style="position:absolute;right:0;top:0;width:760px;height:1080px;overflow:hidden;border-left:6px solid '+GOLD+';"><img id="s4lekjaa-pi" src="assets/img/lekjaa.jpg" style="position:absolute;left:0;top:0;width:760px;height:1080px;object-fit:cover;object-position:50% 25%;"></div>','tl.fromTo("#s4lekjaa-pi",{scale:1.0},{scale:1.06,duration:D,ease:"none"},0);'+pop('#s4lekjaa-p',0,'x:120,opacity:0','x:0,opacity:1',0.4,'power3.out')))
s.add(raw(f'<div id="s4lekjaa-c" class="card" style="left:110px;top:300px;width:940px;padding:40px 40px 46px;"><div style="font-size:38px;color:#3b4d6e;font-weight:700;">حسب تصريح فوزي لقجع</div><div style="font-size:70px;line-height:1.35;">الملعب جاهز فبداية <span style="color:#c98f00">2028</span></div></div>',
 pop('#s4lekjaa-c',0.2,'y:40,opacity:0','y:0,opacity:1',0.45,'power3.out')))
s.add(raw(f'<div id="s4lekjaa-n" class="clip" data-start="4.04" data-duration="1.56" style="position:absolute;left:110px;width:940px;top:640px;text-align:center;"><span id="s4lekjaa-nb" style="display:inline-block;background:{GOLD};color:{NAVY};font-weight:900;font-size:46px;padding:8px 30px 14px;">≈ جوج سنين قبل المونديال</span></div>',pop("#s4lekjaa-nb",4.04,'y:30,opacity:0','y:0,opacity:1',0.3,'power3.out')))
s=S('s4sunset',o+27.72,SEC['s5'],'cut');D=round(SEC['s5']-(o+27.72),2)
s.add(photo('s4sunset',1,'site_sunset.webp',0,D,(1.0,1.07))).add(raw('<div class="shade"></div>'))
s.add(note('s4sunset',1,'باقي الطريق طويل…',0.15,1.15)).add(note('s4sunset',2,'…ولكن الوقت باقي',1.3,D-1.3)).add(credit('s4sunset',0,AI))

# ================= S5 =================
o=SEC['s5']
s=S('s5money',o,o+9.44,'whip');D=9.44
s.add(photo('s5money',1,'gallery_money.webp',0,D,(1.0,1.1))).add(raw('<div class="shade"></div>'))
s.add(tag('s5money',1,'5. شحال كيكلف؟',0.25,D-0.25)).add(num('s5money',1,0,5,'مليار درهم',5.38,D-5.38,'+')).add(note('s5money',1,'الملعب والمرافق ديالو',6.4,D-6.4)).add(credit('s5money',0,AI))

s=S('s5cost',o+9.44,o+22.64,'whip');D=13.2
s.add(raw('<div class="board"></div>')).add(tag('s5cost',1,'ملي كتجمع الصفقات',0.2,D-0.2))
RX=1480;PX=140
def crow(i,name,val,valtxt,y,t,col,dashed=False):
    w=round(val*PX);sty=f'border:4px dashed {col};background:repeating-linear-gradient(90deg,rgba(143,163,199,.25) 0 18px,transparent 18px 30px);' if dashed else f'background:{col};'
    return (f'<div id="s5cost-r{i}" class="clip" data-start="{t}" data-duration="{D-t:.2f}" style="position:absolute;inset:0;">'
            f'<div style="position:absolute;left:{RX+30}px;width:360px;top:{y}px;height:70px;line-height:66px;color:#fff;font-weight:900;font-size:42px;text-align:right;">{name}</div>'
            f'<div id="s5cost-b{i}" style="position:absolute;left:{RX-w}px;width:{w}px;top:{y}px;height:70px;{sty}transform-origin:100% 50%;"></div>'
            f'<div id="s5cost-v{i}" style="position:absolute;right:{1920-(RX-w)+20}px;top:{y}px;height:70px;line-height:66px;color:{GOLD};font-weight:900;font-size:44px;white-space:nowrap;">{valtxt}</div></div>',
            pop(f'#s5cost-r{i}',t,'opacity:0','opacity:1',0.2,'none')+f'tl.fromTo("#s5cost-b{i}",{{scaleX:0}},{{scaleX:1,duration:0.6,ease:"power3.out"}},{t:.2f});'+pop(f'#s5cost-v{i}',t+0.45,'opacity:0,x:-20','opacity:1,x:0',0.3,'power2.out'))
s.add(crow(1,'البناء',3,'≈ 3 مليار',280,0.6,'#8FA3C7'))
s.add(crow(2,'التهيئة الخارجية',2.68,'2.68 مليار',400,4.48,'#b9c6de'))
s.add(crow(3,'الطرقان',2.6,'بالمليارات؟',520,7.32,'#8FA3C7',True))
# total stacked
w1,w2,w3=round(3*PX),round(2.68*PX),round(2.6*PX);ty=680
s.add(raw(f'<div id="s5cost-tot" class="clip" data-start="9.64" data-duration="{D-9.64:.2f}" style="position:absolute;inset:0;">'
 f'<div style="position:absolute;left:{RX+30}px;width:360px;top:{ty}px;height:80px;line-height:76px;color:{GOLD};font-weight:900;font-size:46px;text-align:right;">المجموع</div>'
 f'<div id="s5cost-t1" style="position:absolute;left:{RX-w1}px;width:{w1}px;top:{ty}px;height:80px;background:#8FA3C7;transform-origin:100% 50%;"></div>'
 f'<div id="s5cost-t2" style="position:absolute;left:{RX-w1-w2}px;width:{w2}px;top:{ty}px;height:80px;background:#b9c6de;transform-origin:100% 50%;"></div>'
 f'<div id="s5cost-t3" style="position:absolute;left:{RX-w1-w2-w3}px;width:{w3}px;top:{ty}px;height:80px;border:4px dashed #8FA3C7;box-sizing:border-box;background:repeating-linear-gradient(90deg,rgba(143,163,199,.25) 0 18px,transparent 18px 30px);transform-origin:100% 50%;"></div>'
 f'<div id="s5cost-mk" style="position:absolute;left:{RX-5*PX-3}px;width:6px;top:{ty-30}px;height:140px;background:{GOLD};"></div>'
 f'<div id="s5cost-mkl" style="position:absolute;left:{RX-5*PX-120}px;width:240px;top:{ty-82}px;text-align:center;color:{GOLD};font-weight:900;font-size:38px;">5 مليار</div></div>',
 pop('#s5cost-tot',9.64,'opacity:0','opacity:1',0.2,'none')+
 'tl.fromTo("#s5cost-t1",{scaleX:0},{scaleX:1,duration:0.35,ease:"power2.out"},9.7);tl.fromTo("#s5cost-t2",{scaleX:0},{scaleX:1,duration:0.35,ease:"power2.out"},10.0);tl.fromTo("#s5cost-t3",{scaleX:0},{scaleX:1,duration:0.35,ease:"power2.out"},10.3);'
 +pop('#s5cost-mk',10.5,'scaleY:0,opacity:0','scaleY:1,opacity:1',0.3,'power3.out')+pop('#s5cost-mkl',10.6,'opacity:0,y:10','opacity:1,y:0',0.3,'power2.out')))
s.add(note('s5cost',1,'المجموع: أكبر من 5 مليار بزاف',11.2,D-11.2,bottom=190))

s=S('s5warn',o+22.64,o+27.2,'cut');D=4.56
s.add(raw('<div style="position:absolute;inset:0;background:radial-gradient(ellipse at 50% 45%,#3a1414 0%,#140808 75%);"></div>'))
s.add(raw(f'<div id="s5warn-i" style="position:absolute;left:50%;top:170px;margin-left:-95px;">{WARN_SVG}</div>',
 pop('#s5warn-i',0.05,'scale:0.4,opacity:0','scale:1,opacity:1',0.3,'back.out(2.5)')+'tl.fromTo("#s5warn-i",{x:0},{keyframes:[{x:-14,duration:0.05},{x:12,duration:0.05},{x:-8,duration:0.05},{x:0,duration:0.05}]},0.35);'))
s.add(raw(f'<div id="s5warn-t" style="position:absolute;top:400px;left:0;right:0;text-align:center;color:#fff;font-weight:900;font-size:80px;line-height:1.3;">حتى لدابا: ما كاينش رقم رسمي نهائي</div><div id="s5warn-s" style="position:absolute;top:530px;left:0;right:0;text-align:center;color:{GOLD};font-weight:900;font-size:56px;">للتكلفة الكاملة ديال المشروع</div>',
 pop('#s5warn-t',0.3,'opacity:0,y:20','opacity:1,y:0',0.3,'power3.out')+pop('#s5warn-s',2.44,'opacity:0,y:20','opacity:1,y:0',0.3,'power3.out')))

s=S('s5split',o+27.2,o+34.84,'whip');D=7.64
s.add(raw(f'<div id="s5split-a" style="position:absolute;right:0;top:0;width:960px;height:1080px;overflow:hidden;"><img id="s5split-ai" src="assets/img/hospital.webp" style="position:absolute;left:-480px;top:0;width:1920px;height:1080px;object-fit:cover;"></div>'
 f'<div id="s5split-b" style="position:absolute;left:0;top:0;width:960px;height:1080px;overflow:hidden;"><img id="s5split-bi" src="assets/img/classroom.webp" style="position:absolute;left:-480px;top:0;width:1920px;height:1080px;object-fit:cover;"></div>'
 f'<div style="position:absolute;left:957px;top:0;width:6px;height:1080px;background:{GOLD};"></div><div class="shade"></div>',
 'tl.fromTo("#s5split-ai",{scale:1.0},{scale:1.08,duration:D,ease:"none"},0);tl.fromTo("#s5split-bi",{scale:1.0},{scale:1.08,duration:D,ease:"none"},0);'
 +pop('#s5split-b',0.0,'opacity:0.25','opacity:1',1.2,'power1.out')))
s.add(tag('s5split',1,'واش هاد الفلوس كانت تقدر تمشي…؟',0.2,D-0.2))
s.add(raw(f'<div id="s5split-l1" class="lbl" style="right:330px;top:330px;font-size:64px;"><span style="background:{NAVY};padding:6px 30px 12px;border-bottom:6px solid {GOLD};">للصحة</span></div>'
 f'<div id="s5split-l2" class="lbl" style="left:340px;top:330px;font-size:64px;"><span style="background:{NAVY};padding:6px 30px 12px;border-bottom:6px solid {GOLD};">للتعليم</span></div>',
 pop('#s5split-l1',0.98,'opacity:0,y:20','opacity:1,y:0',0.3,'power3.out')+pop('#s5split-l2',2.0,'opacity:0,y:20','opacity:1,y:0',0.3,'power3.out')))
s.add(note('s5split',1,'نقاش مشروع',2.74,D-2.74)).add(credit('s5split',0,AI))

s=S('s5chips',o+34.84,o+44.38,'push');D=9.54
s.add(photo('s5chips',1,'stadium_city.webp',0,D,(1.0,1.08))).add(raw('<div class="dim" style="background:rgba(10,24,48,.35)"></div>'))
s.add(tag('s5chips',1,'الجهة الأخرى: ماشي غير ملعب',0.3,D-0.3))
chips=[('طرقان',3.78),('خدمة',4.5),('سياحة',5.1)]
ch='';cj=''
for i,(tx_,t_) in enumerate(chips):
    xr=430+i*390
    ch+=f'<div id="s5chips-c{i}" class="card clip" data-start="{t_}" data-duration="{D-t_:.2f}" style="right:{xr}px;top:360px;width:330px;padding:18px 0 26px;font-size:60px;">{tx_}</div>'
    cj+=pop(f'#s5chips-c{i}',t_,'scale:0.6,opacity:0','scale:1,opacity:1',0.32)
ch+=f'<div id="s5chips-c3" class="clip" data-start="5.98" data-duration="{D-5.98:.2f}" style="position:absolute;left:50%;top:560px;transform:translateX(-50%);"><div id="s5chips-c3b" style="background:{NAVY};color:{GOLD};font-weight:900;font-size:58px;padding:16px 46px 24px;border-right:8px solid {GOLD};white-space:nowrap;">صورة المغرب فالعالم — 2030</div></div>'
cj+=pop('#s5chips-c3b',5.98,'y:30,opacity:0','y:0,opacity:1',0.35,'power3.out')
s.add(raw(ch,cj)).add(credit('s5chips',0,AI))

s=S('s5empty',o+44.38,o+50.32,'whip');D=5.94
s.add(photo('s5empty',1,'stadium_amazon.webp',0,2.9,(1.0,1.05))).add(photo('s5empty',2,'empty_real_blur.jpg',2.9,3.04,(1.05,1.1))).add(raw('<img id="s5empty-pt" class="clip" data-start="2.9" data-duration="3.04" src="assets/img/empty_real.jpg" style="position:absolute;left:50%;top:60px;height:960px;width:720px;margin-left:-360px;object-fit:cover;border:6px solid #fff;box-shadow:0 20px 60px rgba(0,0,0,.5);">','tl.fromTo("#s5empty-pt",{scale:1.04},{scale:1.0,duration:3.04,ease:"power1.out"},2.9);'))
s.add(raw('<div class="shade"></div>')).add(tag('s5empty',1,'الخطر الحقيقي',0.3,D-0.3)).add(note('s5empty',1,'ملاعب ضخمة… خاوية من بعد البطولة',1.9,D-1.9)).add(credit('s5empty',1,AI,0,2.9))

s=S('s5q',o+50.32,o+54.26,'zoom');D=3.94
s.add(raw('<div class="board"></div>'))
s.add(raw(f'<div id="s5q-a" style="position:absolute;top:250px;left:0;right:0;text-align:center;color:#fff;font-weight:900;font-size:66px;">شكون غادي يعمّر</div>'
 f'<div id="s5q-n" style="position:absolute;top:340px;left:0;right:0;text-align:center;color:{GOLD};font-weight:900;font-size:200px;line-height:1.2;direction:ltr;">115,000</div>'
 f'<div id="s5q-b" style="position:absolute;top:610px;left:0;right:0;text-align:center;color:#fff;font-weight:900;font-size:66px;">بلاصة… كل سيمانة؟</div>',
 pop('#s5q-a',0.25,'opacity:0,y:20','opacity:1,y:0',0.3,'power3.out')+pop('#s5q-n',0.9,'scale:0.6,opacity:0','scale:1,opacity:1',0.4,'back.out(1.6)')
 +'{const o={v:0},el=document.querySelector("#s5q-n");tl.fromTo(o,{v:0},{v:115000,duration:1.0,ease:"power2.out",onUpdate:()=>{el.textContent=Math.round(o.v).toLocaleString("en-US");}},0.95);}'
 +pop('#s5q-b',2.2,'opacity:0,y:20','opacity:1,y:0',0.3,'power3.out')))

s=S('s5derby',o+54.26,SEC['s6'],'whip');D=round(SEC['s6']-(o+54.26),2)
s.add(photo('s5derby',1,'mohammedv.jpg',0,3.66,(1.0,1.06))).add(photo('s5derby',2,'raja.jpg',3.66,D-3.66,(1.02,1.08)))
s.add(raw('<div class="shade"></div>')).add(tag('s5derby',1,'الرجاء والوداد؟',1.78,D-1.78)).add(note('s5derby',1,'الحل باش يبقى الملعب حي',3.8,D-3.8))
s.add(credit('s5derby',1,'DRONE PROD-CINE MAROC / Wikimedia Commons / CC0',0,3.66)).add(credit('s5derby',2,'mustapha ennaimi / Wikimedia Commons / CC BY 2.0',3.66,D-3.66))

# ================= S6 =================
o=SEC['s6']
VW=(-5.0,35.0,58)
s=S('s6map',o,o+9.02,'whip');D=9.02
s.add(raw(f'<canvas id="s6map-cv" width="1920" height="1080" style="position:absolute;left:0;top:0;width:1920px;height:1080px;"></canvas>',
 MAPJS+"""const cv=document.querySelector('#s6map-cv');const st={ma:0,es:0,pt:0,z:0};
function dr(){const v=[%f,%f,%f*(1+0.06*st.z)];drawMap(cv,v,id=>(id==='MA'||id==='EH')?mix('#1d3157','#F5B800',st.ma):id==='ES'?mix('#1d3157','#E3E8F1',st.es):id==='PT'?mix('#1d3157','#E3E8F1',st.pt):'#1d3157',true);}
dr();tl.fromTo(st,{z:0},{z:1,duration:%f,ease:"none",onUpdate:dr},0);
tl.fromTo(st,{ma:0},{ma:1,duration:0.4,ease:"power2.out",onUpdate:dr},2.6);tl.fromTo(st,{es:0},{es:1,duration:0.4,ease:"power2.out",onUpdate:dr},3.7);tl.fromTo(st,{pt:0},{pt:1,duration:0.4,ease:"power2.out",onUpdate:dr},4.2);"""%(VW[0],VW[1],VW[2],D)))
# labels at mid-zoom approx (z small) -> compute at z=0.5
VWm=(VW[0],VW[1],VW[2]*1.03)
def L6(i,text,ll,t,col=NAVY,bg='#fff'):
    x,y=proj(ll[0],ll[1],VWm)
    return (f'<div id="s6map-l{i}" class="lbl clip" data-start="{t}" data-duration="{D-t:.2f}" style="left:{x:.0f}px;top:{y:.0f}px;transform:translate(-50%,-50%);"><span id="s6map-l{i}b" style="display:inline-block;background:{bg};color:{col};padding:2px 20px 8px;font-size:40px;">{text}</span></div>',
            pop(f'#s6map-l{i}b',t,'scale:0.6,opacity:0','scale:1,opacity:1',0.3))
s.add(L6(1,'المغرب',(-6.0,32.6),2.7,NAVY,GOLD)).add(L6(2,'إسبانيا',(-3.6,40.0),3.8)).add(L6(3,'البرتغال',(-8.1,39.8),4.3))
s.add(tag('s6map',1,'6. نهائي مونديال 2030؟',0.25,D-0.25)).add(note('s6map',1,'فين غادي يكون النهائي؟',6.76,D-6.76))

s=S('s6vs',o+9.02,o+14.58,'whip');D=5.56
s.add(raw(f'<div id="s6vs-a" style="position:absolute;right:0;top:0;width:1920px;height:1080px;overflow:hidden;"><img id="s6vs-ai" src="assets/img/bernabeu.jpg" style="position:absolute;left:0;top:0;width:1920px;height:1080px;object-fit:cover;"></div>'
 f'<div id="s6vs-b" style="position:absolute;left:0;top:0;width:960px;height:1080px;overflow:hidden;"><video id="s6vs-bv" src="assets/clips/panel.mp4" data-start="3.02" data-duration="{D-3.02:.2f}" data-track-index="0" muted playsinline style="position:absolute;left:-480px;top:0;width:1920px;height:1080px;object-fit:cover;"></video></div><div class="shade"></div>'
 f'<div id="s6vs-dv" class="clip" data-start="3.3" data-duration="{D-3.3:.2f}" style="position:absolute;left:957px;top:0;width:6px;height:1080px;background:{GOLD};"></div>',
 'tl.fromTo("#s6vs-ai",{scale:1.0},{scale:1.07,duration:D,ease:"none"},0);tl.fromTo("#s6vs-a",{width:1920},{width:960,duration:0.35,ease:"power3.out"},3.02);tl.fromTo("#s6vs-ai",{x:0},{x:-480,duration:0.35,ease:"power3.out"},3.02);'+pop('#s6vs-b',3.02,'x:-300,opacity:0','x:0,opacity:1',0.35,'power3.out')))
s.add(raw(f'<div id="s6vs-l1" class="lbl" style="right:250px;top:300px;font-size:56px;text-align:center;"><div style="background:{NAVY};padding:8px 30px 14px;border-bottom:6px solid #fff;">إسبانيا</div><div style="font-size:36px;margin-top:10px;background:rgba(10,24,48,.8);padding:4px 20px 8px;">برنابيو · كامب نو</div></div>',
 pop('#s6vs-l1',0.3,'opacity:0,y:20','opacity:1,y:0',0.3,'power3.out')))
s.add(raw(f'<div id="s6vs-l2" class="lbl clip" data-start="3.1" data-duration="{D-3.1:.2f}" style="left:250px;top:300px;font-size:56px;text-align:center;"><div style="background:{GOLD};color:{NAVY};padding:8px 30px 14px;">المغرب</div><div style="font-size:36px;margin-top:10px;background:rgba(10,24,48,.8);padding:4px 20px 8px;">الحسن الثاني</div></div>',
 pop('#s6vs-l2',3.1,'opacity:0,y:20','opacity:1,y:0',0.3,'power3.out')))
s.add(raw(f'<div id="s6vs-vs" class="clip" data-start="3.2" data-duration="{D-3.2:.2f}" style="position:absolute;left:885px;top:465px;width:150px;height:150px;border-radius:75px;background:{NAVY};border:6px solid {GOLD};color:#fff;font-weight:900;font-size:60px;line-height:128px;text-align:center;direction:ltr;">VS</div>',pop('#s6vs-vs',3.2,'scale:0,rotation:-90','scale:1,rotation:0',0.4,'back.out(2)')))
s.add(credit('s6vs',1,'برنابيو: تصور رسمي — Real Madrid',0,3.02)).add(credit('s6vs',2,'الحسن الثاني: '+D3,3.02,D-3.02))

s=S('s6lekjaa',o+14.58,o+17.22,'fade');D=2.64
s.add(raw('<div class="board"></div>'))
s.add(raw(f'<div id="s6lekjaa-c" class="card" style="left:50%;top:290px;width:1100px;margin-left:-550px;padding:36px 40px 44px;"><div style="font-size:38px;color:#3b4d6e;font-weight:700;">حسب فوزي لقجع</div><div style="font-size:66px;line-height:1.35;">حظوظ قوية باش يحتضن <span style="color:#c98f00">النهائي</span></div></div>',
 pop('#s6lekjaa-c',0.18,'y:40,opacity:0','y:0,opacity:1',0.4,'power3.out')))

s=S('s6fifa',o+17.22,o+23.1,'cut');D=5.88
s.add(raw('<div class="board"></div>')).add(tag('s6fifa',1,'خاصنا نكونو واضحين',0.15,D-0.15))
s.add(raw(f'<div id="s6fifa-c" class="clip" data-start="0.45" data-duration="{D-0.45:.2f}" style="position:absolute;left:50%;top:330px;transform:translateX(-50%);"><div id="s6fifa-cb" style="display:flex;align-items:center;gap:36px;background:#fff;color:{NAVY};padding:34px 50px 40px;border-right:10px solid #d63a3a;white-space:nowrap;"><div class="ico" style="background:#d63a3a">{X_SVG}</div><div><div style="font-weight:900;font-size:64px;line-height:1.3;">الفيفا ما أعلنات حتى قرار رسمي</div><div style="font-weight:700;font-size:40px;color:#3b4d6e;">على بلاصة النهائي — لدابا</div></div></div></div>',
 pop('#s6fifa-cb',0.45,'y:40,opacity:0','y:0,opacity:1',0.4,'power3.out')))

s=S('s6fans',o+23.1,SEC['s7'],'whip');D=round(SEC['s7']-(o+23.1),2)
s.add(photo('s6fans',1,'fans_afcon.jpg',0,D,(1.0,1.1))).add(raw('<div class="shade"></div>'))
s.add(tag('s6fans',1,'نهائي كأس العالم فالمغرب؟',0.2,D-0.2))
s.add(note('s6fans',1,'معركة رياضية…',2.56,D-2.56,bottom=290)).add(note('s6fans',2,'…وسياسية حتى هي',3.4,D-3.4,bottom=200,bg='#d63a3a',fg='#fff'))

# ================= S7 =================
o=SEC['s7']
s=S('s7night',o,o+4.02,'zoom');D=4.02
s.add(video('s7night','night.mp4',D)).add(tag('s7night',1,'7. الخلاصة',0.25,D-0.25)).add(credit('s7night',0,D3))
s=S('s7recap',o+4.02,o+10.82,'whip');D=6.8
s.add(raw('<div class="board"></div>')).add(tag('s7recap',1,'ملعب الحسن الثاني الكبير',0.2,D-0.2))
s.add(ansrow('s7recap',1,False,'أكبر ملعب فالعالم؟','ماشي فكل الرياضات',0.1,330,D-0.1))
s.add(ansrow('s7recap',2,True,'أكبر ملعب ديال كرة القدم فالعالم','إلا تكمل بـ 115,000 متفرج',1.14,520,D-1.14))
s.add(raw(f'<div id="s7recap-hl" class="clip" data-start="4.46" data-duration="{D-4.46:.2f}" style="position:absolute;right:270px;top:492px;width:1180px;height:196px;border:5px solid {GOLD};border-radius:20px;"></div>',pop('#s7recap-hl',4.46,'scale:1.15,opacity:0','scale:1,opacity:1',0.35,'back.out(2)')))

s=S('s7cta',o+10.82,OUT0,'whip');D=round(OUT0-(o+10.82),2)
s.add(blurbg('s7cta','fans_blur.jpg')).add(raw('<div class="dim" style="background:rgba(10,24,48,.4)"></div>'))
s.add(raw(f'<div id="s7cta-q" style="position:absolute;top:150px;left:0;right:0;text-align:center;color:#fff;font-weight:900;font-size:92px;text-shadow:0 4px 20px rgba(0,0,0,.6);">شنو رأيك؟</div>',pop('#s7cta-q',0.25,'scale:0.7,opacity:0','scale:1,opacity:1',0.35)))
s.add(raw(f'<div id="s7cta-a" class="card clip" data-start="1.34" data-duration="{D-1.34:.2f}" style="right:250px;top:360px;width:640px;padding:30px 20px 36px;font-size:50px;line-height:1.35;">استثمار فالمستقبل</div>'
 f'<div id="s7cta-or" class="clip" data-start="3.24" data-duration="{D-3.24:.2f}" style="position:absolute;left:910px;top:385px;width:100px;text-align:center;color:{GOLD};font-weight:900;font-size:56px;">ولا</div>'
 f'<div id="s7cta-b" class="card clip" data-start="3.24" data-duration="{D-3.24:.2f}" style="left:250px;top:360px;width:640px;padding:30px 20px 36px;font-size:50px;line-height:1.35;">فلوس كان خاصها تمشي لحاجة أخرى</div>',
 pop('#s7cta-a',1.34,'y:40,opacity:0','y:0,opacity:1',0.35,'power3.out')+pop('#s7cta-or',3.24)+pop('#s7cta-b',3.3,'y:40,opacity:0','y:0,opacity:1',0.35,'power3.out')))
s.add(raw(f'<div id="s7cta-c" class="clip" data-start="4.94" data-duration="{D-4.94:.2f}" style="position:absolute;left:50%;top:640px;transform:translateX(-50%);"><div id="s7cta-cb" style="display:flex;align-items:center;gap:24px;background:{GOLD};color:{NAVY};font-weight:900;font-size:54px;padding:12px 40px 18px;white-space:nowrap;">{CHAT_SVG}<span>كتب رأيك فالتعليقات</span></div></div>',
 pop('#s7cta-cb',4.94,'y:30,opacity:0','y:0,opacity:1',0.35,'back.out(1.6)')))

s=S('s7outro',OUT0,DUR,'fade');D=round(DUR-OUT0,2)
s.add(raw('<div class="board"></div>'))
s.add(raw(f'<div id="s7outro-lg" style="position:absolute;left:0;right:0;top:400px;display:flex;justify-content:center;align-items:center;gap:30px;direction:ltr;"><div style="width:40px;height:120px;background:#fff;border-radius:6px;position:relative;"><div style="position:absolute;top:-30px;left:5px;width:30px;height:30px;background:{GOLD};border-radius:15px 15px 0 0;"></div></div><span style="color:#fff;font-weight:900;font-size:130px;">أرشيبال</span></div>'
 f'<div id="s7outro-s" style="position:absolute;left:0;right:0;top:600px;text-align:center;color:{GOLD};font-weight:900;font-size:46px;">المغرب… بالأرقام</div>',
 pop('#s7outro-lg',0.3,'scale:0.85,opacity:0','scale:1,opacity:1',0.6,'power3.out')+pop('#s7outro-s',0.9,'y:20,opacity:0','y:0,opacity:1',0.4,'power2.out')))

# ---------- write ----------
for i,sc in enumerate(scenes):
    nxt=scenes[i+1].tin if i+1<len(scenes) else 'black'
    tout={'whip':'whip','zoom':'zoom','fade':'fade','push':'push'}.get(nxt,'none') if nxt!='black' else 'black'
    open(f'compositions/{sc.sid}.html','w').write(sc.html(tout))
# sanity: contiguous
for a,b in zip(scenes,scenes[1:]): assert abs(a.t1-b.t0)<0.011,(a.sid,a.t1,b.sid,b.t0)
assert abs(scenes[-1].t1-DUR)<0.01
hosts=''.join(f'<div id="{sc.sid}" data-composition-id="{sc.sid}" data-composition-src="compositions/{sc.sid}.html" data-start="{sc.t0:.2f}" data-duration="{sc.t1-sc.t0:.2f}" data-track-index="1" data-track-kind="graphics" data-width="1920" data-height="1080"></div>\n' for sc in scenes)
subs=json.load(open(ROOT+'/stadium/main/subs.json'))
cap=''
SRT=[]
n=0
for k in ORDER:
    for a,b2,tx_ in subs[k]:
        if k=='s7' and a>=S7CUT-0.01: break
        A=SEC[k]+a;B=SEC[k]+b2
        SRT.append((A,B,tx_));n+=1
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
<div id="logo" class="logo clip" data-start="0" data-duration="{OUT0:.2f}"><div class="mina"></div><span>أرشيبال</span></div>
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
<div id="root" data-composition-id="main" data-start="0" data-duration="{DUR}" data-width="1920" data-height="1080">
{hosts}<div id="overlay" data-composition-id="overlay" data-composition-src="compositions/overlay.html" data-start="0" data-duration="{DUR}" data-track-index="2" data-track-kind="captions" data-width="1920" data-height="1080" style="z-index:10"></div>
<audio id="mix" class="clip" src="assets/audio.wav" data-start="0" data-duration="{DUR}" data-track-index="3" data-volume="1"></audio>
</div>
<script>window.__timelines["main"] = gsap.timeline({{ paused: true }});</script>
</body></html>"""
open('index.html','w').write(idx)
json.dump({'SEC':SEC,'VOEND':VOEND,'OUT0':OUT0,'DUR':DUR,'cuts':[(sc.sid,sc.t0,sc.tin) for sc in scenes]},open(ROOT+'/hfs/full_plan.json','w'),ensure_ascii=False,indent=0)
json.dump(SRT,open(ROOT+'/hfs/main_srt.json','w'),ensure_ascii=False)
print('scenes',len(scenes),'caps(srt only)',n)
