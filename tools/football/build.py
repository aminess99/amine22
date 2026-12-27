from body import *
from PIL import Image
import fast_simplification as fs, sys
CURL=1
M='macrodetails/'
mix={M+'caucasian-male-young':.42,M+'african-male-young':.26,M+'asian-male-young':.12,M+'caucasian-male-old':.12,M+'african-male-old':.08}
# رياضي: عضلات فوق المتوسط ووزن أقل من المتوسط
for mu,a in(('averagemuscle',.72),('maxmuscle',.28)):
    for we,b in(('averageweight',.42),('minweight',.58)):
        mix[M+f'universal-male-young-{mu}-{we}']=a*b
        mix[M+f'proportions/male-young-{mu}-{we}-idealproportions']=a*b*.8
        mix[M+f'height/male-young-{mu}-{we}-maxheight']=a*b*.12
mix['mouth/mouth-angles-up']=.55; mix['eyebrows/eyebrows-trans-down']=-.0
mix={k:w for k,w in mix.items() if w}
v=shape(mix); J=mb['joints']; jp=lambda j,e='head':v[J[j+'____'+e]].mean(0)
# القامة 1.70 م قبل تكبير اللاعب الفردي، والأصل عند منتصف الجسم
SC=17.0/(v[:13380,1].max()-v[:13380,1].min()); v*=SC; VO=np.array([0,-8.3-v[:13380,1].min(),0]); v+=VO
# --- هيكل مختصر
B=[('hips',None,'spine05'),('spine','hips','spine04'),('chest','spine','spine02'),('neck','chest','neck01'),('head','neck','head')]
for s in 'LR': B+=[(f'clav{s}','chest',f'clavicle.{s}'),(f'arm{s}',f'clav{s}',f'upperarm01.{s}'),(f'fore{s}',f'arm{s}',f'lowerarm01.{s}'),(f'hand{s}',f'fore{s}',f'wrist.{s}')]
for s in 'LR': B+=[(f'thigh{s}','hips',f'upperleg01.{s}'),(f'shin{s}',f'thigh{s}',f'lowerleg01.{s}'),(f'foot{s}',f'shin{s}',f'foot.{s}'),(f'toe{s}',f'foot{s}',f'toe1-1.{s}')]
bn=[b[0] for b in B]; ix={n:i for i,n in enumerate(bn)}; par=[ix[b[1]] if b[1] else -1 for b in B]
jt=np.array([jp(b[2]) for b in B]); 
mpar={b['name']:b['parent'] for b in mb['bones']}; stop={b[2]:i for i,b in enumerate(B)}
stop.update({'spine03':1,'spine01':2,'root':0,'shoulder01.L':ix['clavL'],'shoulder01.R':ix['clavR']})
for s in 'LR':
    for k in range(1,6): stop[f'toe{k}-1.{s}']=ix[f'toe{s}']
def red(n):
    while n not in stop: n=mpar[n]
    return stop[n]
rb=[red(b['name']) for b in mb['bones']]; W=np.zeros((len(v),len(B)))
o=base['wOff']
for i in range(len(v)):
    for k in range(o[i],o[i+1]): W[i,rb[base['wBone'][k]]]+=base['wVal'][k]
# --- أصابع مرتخية بدل الكف المفتوح
def Rax(a,t): a=a/np.linalg.norm(a);K=np.array([[0,-a[2],a[1]],[a[2],0,-a[0]],[-a[1],a[0],0]]);return np.eye(3)+np.sin(t)*K+(1-np.cos(t))*K@K
bi={b['name']:i for i,b in enumerate(mb['bones'])}; FW={}
for i in range(len(v)):
    for k in range(o[i],o[i+1]):
        n=mb['bones'][base['wBone'][k]]['name']
        if n.startswith('finger'): FW.setdefault(n,[]).append((i,base['wVal'][k]))
jv={}
for s in 'LR':
    w=jp('wrist.'+s); i2=jp('finger2-1.'+s); i5=jp('finger5-1.'+s); pn=np.cross(i2-w,i5-w)*(1 if s=='L' else -1); pn/=np.linalg.norm(pn); mid=jp('finger3-3.'+s,'tail')-jp('finger3-1.'+s); mid/=np.linalg.norm(mid)
    for f in range(1,6):
        M=np.eye(4)
        for k in range(1,4):
            n=f'finger{f}-{k}.{s}'; h=jp(n); d=jp(n,'tail')-h; d/=np.linalg.norm(d); R=np.eye(3)
            if f>1:
                if k==1: R=Rax(np.cross(d,mid),np.arccos(np.clip(d@mid,-1,1))*.75)@R if f!=3 else R
                ax=np.cross(pn,mid); R=Rax(ax,CURL*np.radians([0,24+f*3,30+f*3,18][k]))@R
            elif k==1: R=Rax(np.cross(d,mid),.32)
            T=np.eye(4); T[:3,:3]=R; T[:3,3]=h-R@h; M=M@T; jv[n]=M.copy()
v0=v.copy(); acc=np.zeros_like(v); sw=np.zeros(len(v))
for n,l in FW.items():
    I=np.array([a for a,_ in l]); w=np.array([b for _,b in l]); acc[I]+=w[:,None]*((v0[I]@jv[n][:3,:3].T)+jv[n][:3,3]); sw[I]+=w
v=v0*(1-sw)[:,None]+acc
# --- قص المثلثات بحقل عددي (نبقي f>0)
class Mesh:
    def __init__(s,P,T,uv,W,part): # T: (n,3,2)
        key={};vs=[];f=[]
        for t in T:
            q=[]
            for a,b in t:
                k=(int(a),int(b)); 
                if k not in key: key[k]=len(vs); vs.append(k)
                q.append(key[k])
            f.append(q)
        a=np.array(vs); s.P=P[a[:,0]].copy(); s.uv=uv[a[:,1]].copy(); s.W=W[a[:,0]].copy(); s.src=a[:,0]; s.F=np.array(f); s.part=np.full(len(s.P),part); s.col=np.ones((len(s.P),3))
    def cut(s,g):
        P,uv,W,F=list(s.P),list(s.uv),list(s.W),[]; g=list(g); part=list(s.part);col=list(s.col);src=list(s.src);mem={}
        def mid(a,b):
            k=(min(a,b),max(a,b))
            if k not in mem:
                t=g[a]/(g[a]-g[b]); mem[k]=len(P); P.append(P[a]*(1-t)+P[b]*t); uv.append(uv[a]*(1-t)+uv[b]*t); W.append(W[a]*(1-t)+W[b]*t); g.append(0); part.append(part[a]); col.append(col[a]); src.append(-1)
            return mem[k]
        for f in s.F:
            i=[k for k in range(3) if g[f[k]]>0]
            if len(i)==3: F.append(list(f))
            elif len(i)==1: a=i[0];x,y,z=f[a],f[(a+1)%3],f[(a+2)%3]; F.append([x,mid(x,y),mid(x,z)])
            elif len(i)==2: a=({0,1,2}-set(i)).pop();x,y,z=f[a],f[(a+1)%3],f[(a+2)%3]; m,n=mid(x,y),mid(x,z); F+= [[m,y,z],[m,z,n]]
        s.P,s.uv,s.W,s.F,s.part,s.col,s.src=np.array(P),np.array(uv),np.array(W),np.array(F),np.array(part),np.array(col),np.array(src); return s.clean()
    def clean(s):
        u=np.unique(s.F); m=np.full(len(s.P),-1); m[u]=np.arange(len(u)); s.P,s.uv,s.W,s.part,s.col,s.src=s.P[u],s.uv[u],s.W[u],s.part[u],s.col[u],s.src[u]; s.F=m[s.F]; return s
    def keep(s,mask): s.F=s.F[mask[s.F].all(1)]; return s.clean()
def nrm(P,F): # ناعمة عبر حدود الخامة
    _,inv=np.unique(np.round(P,3),axis=0,return_inverse=True); inv=inv.ravel(); n=np.zeros((inv.max()+1,3)); fn=np.cross(P[F[:,1]]-P[F[:,0]],P[F[:,2]]-P[F[:,0]])
    for k in range(3): np.add.at(n,inv[F[:,k]],fn)
    n/=np.linalg.norm(n,axis=1,keepdims=True)+1e-9; return n[inv]
def prox(f,part):
    m,P,T,uv,r,w,dv=fit(f,v); wt=(W[r]*w[...,None]).sum(1); wt=np.clip(wt,0,None); wt/=wt.sum(1,keepdims=True); return Mesh(P,T,uv,wt,part)
leg=lambda P,s:(lambda a,b:((P-a)@(b-a))/((b-a)@(b-a)))(jt[ix['thigh'+s]],jt[ix['shin'+s]])
shin=lambda P,s:(lambda a,b:((P-a)@(b-a))/((b-a)@(b-a)))(jt[ix['shin'+s]],jt[ix['foot'+s]])
armt=lambda P,s:(lambda a,b:((P-a)@(b-a))/((b-a)@(b-a)))(jt[ix['arm'+s]],jt[ix['fore'+s]])
side=lambda P:np.where(P[:,0]>0,'L','R')
def by(fn,P): return np.where(P[:,0]>0,fn(P,'L'),fn(P,'R'))
def axisdist(P,j,k): # متجه من محور العظم
    out=np.zeros_like(P)
    for s,m in(('L',P[:,0]>0),('R',P[:,0]<=0)):
        a,b=jt[ix[j+s]],jt[ix[k+s]]; d=(b-a)/np.linalg.norm(b-a); q=P[m]-a; out[m]=q-np.outer(q@d,d)
    return out

# مواضع ضُبطت على جسم سابق: نحوّل ارتفاعها إلى الجسم الحالي عبر المفاصل
_o=[-8.36,-7.45,-3.69,.49,.73,2.80,5.89,6.97,8.48]; _n=[v[:13380,1].min(),*[jt[ix[b]][1] for b in('footL','shinL','thighL','hips','chest','neck','head')],v[:13380,1].max()]
Y=lambda y:float(np.interp(y,_o,_n))
