# رأس مبسّط يحافظ على الجفون والشفاه، مع ملامح (AX) وتعابير (EXPR)
from build import *
from face import EXPR,delta
import heapq,copy
def two(p,k=1): return {p+'-incr':k*.5,p+'-decr':-k*.5}
def lr(n,w): return {'eyes/'+s+n if 'eye' in n else ('cheek/' if 'cheek' in n else 'ears/')+s+n:w for s in('l-','r-')}
mac=lambda e,a='young':'macrodetails/'+f'{e}-male-{a}'
base={k:w for k,w in mix.items() if k in [mac(e,a) for e in('caucasian','african','asian') for a in('young','old')]}
def eth(e): return {**{k:-w*.8 for k,w in base.items()},mac(e):.8}
def pm(a,b,k=.5): return {a:k,b:-k}
AX=[('af',eth('african')),('as',eth('asian')),('eu',eth('caucasian')),('old',{mac('caucasian','old'):.34,mac('african','old'):.22,mac('asian','old'):.1,mac('caucasian'):-.34,mac('african'):-.22,mac('asian'):-.1}),
 ('noseW',{**two('nose/nose-scale-horiz',.9),**two('nose/nose-nostrils-width',.6),**two('nose/nose-point-width',.6)}),
 ('noseL',{**two('nose/nose-scale-vert',.8),**two('nose/nose-scale-depth',.8),**two('nose/nose-hump',.9)}),
 ('jaw',{**pm('head/head-square','head/head-invertedtriangular',.45),**two('chin/chin-width',.8),**two('chin/chin-bones',.7)}),
 ('chin',{**two('chin/chin-height',.9),**two('chin/chin-prominent',.9)}),
 ('lips',{**two('mouth/mouth-upperlip-volume',1),**two('mouth/mouth-lowerlip-volume',1),**two('mouth/mouth-scale-horiz',.5)}),
 ('long',{**pm('head/head-oval','head/head-round',.55),**two('head/head-scale-vert',.7)}),
 ('eyes',{**lr('eye-scale-incr',.4),**lr('eye-scale-decr',-.4),**lr('eye-height2-incr',.4),**lr('eye-height2-decr',-.4)}),
 ('brow',{**pm('eyebrows/eyebrows-trans-down','eyebrows/eyebrows-trans-up',.6),**pm('eyebrows/eyebrows-angle-down','eyebrows/eyebrows-angle-up',.35),**pm('forehead/forehead-trans-forward','forehead/forehead-trans-backward',.4)}),
 ('cheek',{**lr('cheek-bones-incr',.6),**lr('cheek-bones-decr',-.6),**lr('cheek-volume-decr',.45),**lr('cheek-volume-incr',-.45)}),
 ('ears',{**lr('ear-wing-incr',.45),**lr('ear-wing-decr',-.45),**lr('ear-scale-incr',.4),**lr('ear-scale-decr',-.4)})]
AXN=[a for a,_ in AX]; EXPN=[e for e,_ in EXPR]
G='body_male_generic'; sm=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
face0=(np.abs(v[:13380,0])<1.1)&(v[:13380,1]>Y(6.4))
VV=[]
for k,(n,m) in enumerate(EXPR+AX):
    d=delta(m)*SC
    if k>=len(EXPR): d-=d[:13380][face0].mean(0) # بلا إزاحة كلية للرأس
    VV.append(v+d)
def fits(f): return fit(f'proxies/{f}.pack',v)[1],[fit(f'proxies/{f}.pack',w)[1] for w in VV]
def fade(P,D): return D*sm(Y(5.45),Y(6.2),P[:,1])[:,None,None]
def D_eye(): p,l=fits('eyes_low-poly'); return np.stack([q-p for q in l],1)
def D_hair(n): p,l=fits(n); return np.stack([q-p for q in l],1)
# نحمل الإزاحات عبر القص داخل col
m_,P_,T_,uv_,r_,w_,_=fit(f'proxies/{G}.pack',v); wt=np.clip((W[r_]*w_[...,None]).sum(1),0,None); wt/=wt.sum(1,keepdims=True)
_,l=fits(G); Dl=fade(P_,np.stack([q-P_ for q in l],1))
h=Mesh(P_,T_,uv_,wt,0); h.col=Dl[h.src].reshape(len(h.P),-1); h.cut(np.where(np.abs(h.P[:,0])<1.25,h.P[:,1]-Y(5.25),-1))
# نبقي المركبة المتصلة بالرأس فقط
import scipy.sparse as sp,scipy.sparse.csgraph as cg
def comps(P,F):
    _,inv=np.unique(np.round(P,4),axis=0,return_inverse=True); inv=inv.ravel(); E=np.concatenate([inv[F[:,[0,1]]],inv[F[:,[1,2]]]]); n=inv.max()+1; return cg.connected_components(sp.coo_matrix((np.ones(len(E)),(E[:,0],E[:,1])),(n,n)),directed=False)[1][inv]
c=comps(h.P,h.F); b=np.bincount(c); h.keep(c==b.argmax()); print('head full',len(h.P),len(h.F))
def simplify(M,ntri,imp,poses): # طيّ أضلاع بمقياس الخطأ التربيعي فوق وضعيات عدة، إلى رأس موجود (الخامة محفوظة)
    key,inv=np.unique(np.round(M.P,4),axis=0,return_inverse=True); inv=inv.ravel(); nv=len(key); F=[list(f) for f in M.F]; vf=[set() for _ in range(len(M.P))]
    cnt=np.bincount(inv,minlength=nv); seam=cnt[inv]>1; ec={}
    for i,f in enumerate(F):
        for a in f: vf[a].add(i)
        for k in range(3): e=tuple(sorted((inv[f[k]],inv[f[(k+1)%3]]))); ec[e]=ec.get(e,0)+1
    lock=seam.copy(); 
    bd={x for e,n in ec.items() if n==1 for x in e}; lock|=np.isin(inv,list(bd))
    np_=len(poses); Q=np.zeros((np_,len(M.P),4,4))
    for p,X in enumerate(poses):
        a,b,c=X[M.F[:,0]],X[M.F[:,1]],X[M.F[:,2]]; n=np.cross(b-a,c-a); ar=np.linalg.norm(n,axis=1)+1e-12; n/=ar[:,None]; pl=np.concatenate([n,-(n*a).sum(1)[:,None]],1); K=pl[:,:,None]*pl[:,None,:]*ar[:,None,None]
        for k in range(3): np.add.at(Q[p],M.F[:,k],K)
    H=np.stack([np.concatenate([X,np.ones((len(X),1))],1) for X in poses]); alive=np.ones(len(M.P),bool); ver=np.zeros(len(M.P),int); fa=np.ones(len(F),bool); X0=M.P
    def cost(a,b):
        q=Q[:,a]+Q[:,b]; x=H[:,b]; e=np.einsum('pi,pij,pj->p',x,q,x).sum(); L=((X0[a]-X0[b])**2).sum(); return (e+1e-5*L*L+2e-6*L)*imp[a]
    hp=[]
    def push(a):
        if lock[a] or not alive[a]: return
        nb={x for i in vf[a] for x in F[i]}-{a}
        for b in nb: heapq.heappush(hp,(cost(a,b),a,b,ver[a],ver[b]))
    for a in range(len(M.P)): push(a)
    n=len(F)
    while n>ntri and hp:
        c,a,b,va,vb=heapq.heappop(hp)
        if not alive[a] or not alive[b] or ver[a]!=va or ver[b]!=vb: continue
        na={x for i in vf[a] for x in F[i]}-{a}; nb={x for i in vf[b] for x in F[i]}-{b}
        if len(na&nb)!=2: continue
        ok=True
        for i in vf[a]:
            if b in F[i]: continue
            f=F[i]; g=[b if x==a else x for x in f]
            for X in poses:
                n0=np.cross(X[f[1]]-X[f[0]],X[f[2]]-X[f[0]]); n1=np.cross(X[g[1]]-X[g[0]],X[g[2]]-X[g[0]]); d=n0@n1; l=np.linalg.norm(n0)*np.linalg.norm(n1)
                if d<.25*l: ok=False;break
            if not ok: break
        if not ok: continue
        for i in list(vf[a]):
            if b in F[i]:
                for x in F[i]: vf[x].discard(i)
                fa[i]=False; n-=1
            else: F[i]=[b if x==a else x for x in F[i]]; vf[b].add(i)
        vf[a]=set(); alive[a]=False; Q[:,b]+=Q[:,a]; ver[b]+=1; push(b)
        for x in {x for i in vf[b] for x in F[i]}-{b}: ver[x]+=0; push(x)
    M.F=np.array([f for i,f in enumerate(F) if fa[i]]); return M.clean()
D=h.col.reshape(len(h.P),-1,3); eyeC=np.array([fit('proxies/eyes_low-poly.pack',v)[1][:,[0,1,2]][k].mean(0) for k in (fit('proxies/eyes_low-poly.pack',v)[1][:,0]>0,fit('proxies/eyes_low-poly.pack',v)[1][:,0]<0)])
mo=D[:,EXPN.index('shout')]; lipc=np.array([0,h.P[np.linalg.norm(mo,axis=1).argsort()[-60:],1].mean(),0]); 
de=np.minimum(*[np.linalg.norm((h.P-e)*[1,1.5,.7],axis=1) for e in eyeC]); front=sm(-.2,.7,h.P[:,2]); mw=np.linalg.norm(D[:,:5],axis=2).max(1)
imp=.12+.5*front+7*np.exp(-(de/.24)**2)+5*np.clip(mw/.12,0,1)*front
poses=[h.P]+[h.P+D[:,EXPN.index(e)] for e in('blink','smile','shout','effort')]
fn=nrm(h.P,h.F); fP=h.P.copy(); NT=2500; h=simplify(h,NT,imp,poses); print('head',len(h.P),len(h.F))
h.D=h.col.reshape(len(h.P),-1,3).copy(); h.col=np.ones((len(h.P),3)); h.part=np.zeros(len(h.P)); import scipy.spatial as _ss; h.N=fn[_ss.cKDTree(fP).query(h.P)[1]]; head=h
# الأسنان: لون من الصورة ثم تبسيط
tp,tl=fits('teeth_teeth_base'); m2,P2,T2,uv2,r2,w2,_=fit('proxies/teeth_teeth_base.pack',v); wt=np.clip((W[r2]*w2[...,None]).sum(1),0,None); wt/=wt.sum(1,keepdims=True)
t=Mesh(P2,T2,uv2,wt,10); tx=np.asarray(Image.open(A+'textures/teeth_teeth_base.png').convert('RGB').resize((512,512)),float)/255; px=tx[np.clip(((1-t.uv[:,1])*511).astype(int),0,511),np.clip((t.uv[:,0]*511).astype(int),0,511)]
white=np.clip((px[:,1]/np.maximum(px[:,0],.05)-.62)/.22,0,1); Dt=np.stack([q-P2 for q in tl],1)[t.src]; t.col=np.concatenate([white[:,None],Dt.reshape(len(t.P),-1)],1)
keep=t.P[:,2]>np.percentile(t.P[:,2],38); t.keep(keep); t.P=t.P; 
# دمج رؤوس الدرزات حتى ينجح التبسيط
u,inv=np.unique(np.round(t.P,4),axis=0,return_inverse=True); inv=inv.ravel(); first=np.zeros(len(u),int); first[inv[::-1]]=np.arange(len(inv))[::-1]; t.F=first[inv][t.F]; t.F=t.F[(t.F[:,0]!=t.F[:,1])&(t.F[:,1]!=t.F[:,2])&(t.F[:,0]!=t.F[:,2])]; t.clean()
q=t.col[:,1:].reshape(len(t.P),-1,3); t=simplify(t,260,np.ones(len(t.P)),[t.P]); print('teeth',len(t.P),len(t.F))
t.D=t.col[:,1:].reshape(len(t.P),-1,3).copy(); t.col=np.repeat(t.col[:,:1],3,1); teeth=t; morphs=None
