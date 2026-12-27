from build import *
import trimesh, struct, os
from trimesh.ray.ray_pyembree import RayMeshIntersector
OUT=sys.argv[1]; os.makedirs(OUT,exist_ok=True)
sm=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
P_=dict(head=0,arm=1,hand=2,leg=3,shirt=4,shorts=5,sock=6,boot=7,eye=8,glove=9)
O=prox('proxies/outfit_male_casualsuit04.pack',4); top=O.uv[:,1]>.59
import copy
shirt=copy.deepcopy(O).keep(top); jeans=copy.deepcopy(O).keep(~top)
# القميص: أطول وأوسع قليلاً عند الخصر
sl=shirt.uv[:,0]>.72; at=by(armt,shirt.P); hem=np.percentile(at[sl],96); print('sleeve hem',hem,at[sl].max())
y=shirt.P[:,1].copy(); k=sm(Y(3.2),Y(.6),y)*(~sl); shirt.P[:,1]-=k*.95; c=np.array([0,0,.2]); shirt.P[:,[0,2]]=c[[0,2]]+(shirt.P[:,[0,2]]-c[[0,2]])*(1+.01*k)[:,None]
# أسفل القميص يتدلى مستقيماً فوق الوركين بدل أن يلتصق بالجسم
def drape(M,y0,y1,pad,mask,under):
    P=M.P; c0=np.array([0,.25]); q=P[:,[0,2]]-c0; th=np.arctan2(q[:,1],q[:,0]); r=np.linalg.norm(q,axis=1); uq=under[:,[0,2]]-c0; ut=np.arctan2(uq[:,1],uq[:,0]); ur=np.linalg.norm(uq,axis=1); idx=np.where(mask)[0]; R=r.copy()
    for i in idx:
        d=np.abs(np.angle(np.exp(1j*(th[idx]-th[i])))); near=(d<.5)&(P[idx,1]-P[i,1]>-1.1)&(P[idx,1]-P[i,1]<1.5); w=np.exp(-(d[near]/.28)**2)
        R[i]=max(r[i],.96*(np.sort(r[idx][near]*np.cos(d[near]))[-6:].mean()))
        du=np.abs(np.angle(np.exp(1j*(ut-th[i])))); nu=(du<.35)&(np.abs(under[:,1]-P[i,1])<.75)
        if nu.any(): R[i]=max(R[i],(ur[nu]*np.cos(du[nu])).max()+.07)
    k=sm(y0,y1,P[:,1])*mask; P[:,[0,2]]=c0+q*(1+((R+pad)/np.maximum(r,.1)-1)*k)[:,None]
drape(shirt,Y(3.9),Y(1.6),.02,~sl,jeans.P)
ad=axisdist(shirt.P,'arm','fore'); shirt.P+=ad*(.16*sm(.2,hem,at)*sl)[:,None]
# الشورت
t=by(leg,jeans.P); jeans.cut(.80-t); t=by(leg,jeans.P); a=axisdist(jeans.P,'thigh','shin'); r=np.linalg.norm(a,axis=1)
f=sm(.12,.8,t); jeans.P+=a/np.maximum(r,.1)[:,None]*(f*.26)[:,None]; jeans.P[:,2]+=f*.03; shorts=jeans
# الجلد
def bodyM(): return prox('proxies/body_male1591.pack',0)
Bd=bodyM(); isarm=lambda m:np.maximum(m.W[:,[ix['armL'],ix['armR']]].sum(1),0)+m.W[:,[ix[n+s] for n in('fore','hand') for s in 'LR']].sum(1)
hw=lambda m:m.W[:,[ix['handL'],ix['handR']]].sum(1)
from head import head,teeth,morphs,D_eye,D_hair,EXPN,AXN
arm=bodyM(); arm.keep(np.abs(arm.P[:,0])>1.6); arm.keep(isarm(arm)>.5); arm.cut(by(armt,arm.P)-(hem-.12)); arm.part=np.where(hw(arm)>.5,2,1)
legm=bodyM(); legm.keep(legm.P[:,1]<Y(1)); legm.cut(by(leg,legm.P)-.66); legm.cut(.16-by(shin,legm.P)); legm.part[:]=3
sock=bodyM(); sock.keep(sock.P[:,1]<Y(-2)); sock.cut(by(shin,sock.P)-.13); sock.cut(1.03-by(shin,sock.P)); sock.part[:]=6
st=by(shin,sock.P); n=nrm(sock.P,sock.F); sock.P+=n*(.055+.05*sm(.2,.13,st)+.075*sm(.7,.88,st)*(1-1.2*sm(.92,1.0,st)))[:,None]
# الحذاء: تبسيط + لون من الصورة
shoe=prox('proxies/shoes_shoes05.pack',7); tex=np.asarray(Image.open(A+'textures/outfit_shoes05.jpg').convert('L'),float)/255
import scipy.spatial as ss
col=tex[np.clip(((1-shoe.uv[:,1])*1023).astype(int),0,1023),np.clip((shoe.uv[:,0]*1023).astype(int),0,1023)]
u,inv=np.unique(np.round(shoe.P,4),axis=0,return_inverse=True); inv=inv.ravel(); 
SP,SF=fs.simplify(u.astype(np.float32),inv[shoe.F].astype(np.int32),target_reduction=.74); tr=ss.cKDTree(shoe.P); d,i=tr.query(SP,k=4)
boot=copy.deepcopy(shoe); boot.P=SP.astype(float); boot.F=SF.astype(int); boot.W=shoe.W[i].mean(1); boot.uv=np.zeros((len(SP),2)); boot.part=np.full(len(SP),7); boot.col=np.repeat(col[i].mean(1)[:,None],3,1); boot.src=np.zeros(len(SP),int)
boot.cut(Y(-7.02)-boot.P[:,1]); boot.W/=boot.W.sum(1,keepdims=True)
eye=prox('proxies/eyes_low-poly.pack',8)
parts=[head,arm,legm,shirt,shorts,sock,boot,eye,teeth]; print({n:len(p.F) for n,p in zip('head arm leg shirt shorts sock boot eye teeth'.split(),parts)})
P=np.concatenate([p.P for p in parts]); uv=np.concatenate([p.uv for p in parts]); Wt=np.concatenate([p.W for p in parts]); part=np.concatenate([p.part for p in parts]); C=np.concatenate([p.col for p in parts]); MD=np.zeros((len(P),len(EXPN)+len(AXN),3),np.float32); _k=np.cumsum([0]+[len(p.P) for p in parts]); MD[_k[0]:_k[1]]=head.D; MD[_k[7]:_k[8]]=D_eye(); MD[_k[8]:_k[9]]=teeth.D; of=np.cumsum([0]+[len(p.P) for p in parts]); F=np.concatenate([p.F+o for p,o in zip(parts,of)]); N=np.concatenate([getattr(p,'N',None) if getattr(p,'N',None) is not None else nrm(p.P,p.F) for p in parts])
# شعر وحواجب
HS=[('buzz',[]),('short04',['hair_short04']),('short02',['hair_short02']),('short03',['hair_short03']),('afro01',['hair_afro01']),('short01',['hair_short01']),('bun',['hair_rehmanpolanski_hair_bun_brown'])]
H=[]; 
for i,(n,l) in enumerate(HS[1:]): 
    q=prox(f'proxies/{l[0]}.pack',10+i); H.append(q)
brow=prox('proxies/eyebrows_eyebrow001.pack',20); H.append(brow); print('hair',{n[0]:len(h.F) for n,h in zip(HS[1:]+[('brow',)],H)})
floor=boot.P[:,1].min(); print('floor',floor,'tris',len(F),'verts',len(P),'height m',(v[:13380,1].max()-floor)/10)
# --- اتجاهات الربط
def rot(a,b):
    a=a/np.linalg.norm(a);b=b/np.linalg.norm(b);c=np.cross(a,b);d=a@b;K=np.array([[0,-c[2],c[1]],[c[2],0,-c[0]],[-c[1],c[0],0]]);return np.eye(3)+K+K@K/(1+d)
BR=[np.eye(3) for _ in B]; dn=np.array([0,-1.,0])
for s in 'LR':
    for a,b in(('arm','fore'),('fore','hand'),('thigh','shin'),('shin','foot')): BR[ix[a+s]]=rot(dn,jt[ix[b+s]]-jt[ix[a+s]])
    fv=v[J[f'finger3-1.{s}____head']].mean(0); BR[ix['hand'+s]]=rot(dn,fv-jt[ix['hand'+s]])
    d=jt[ix['toe'+s]]-jt[ix['foot'+s]]; g=np.arctan2(d[0],d[2]); R=np.array([[np.cos(g),0,np.sin(g)],[0,1,0],[-np.sin(g),0,np.cos(g)]]); BR[ix['foot'+s]]=R; BR[ix['toe'+s]]=R
off=[(BR[p].T@(jt[i]-jt[p]))/10 if p>=0 else np.array([0,0,0]) for i,p in enumerate(par)]
# إظلال محيطي
al=[(P,F)]+[(h.P,h.F) for h in H[:0]]; tm=trimesh.Trimesh(P,F,process=False); R=RayMeshIntersector(tm); rng=np.random.default_rng(1); q=rng.normal(size=(96,3)); q/=np.linalg.norm(q,axis=1,keepdims=True)
def ao(P,N):
    D=np.where((N@q.T)[...,None]>0,q[None],-q[None]); Or=P[:,None]+N[:,None]*.06; w=np.abs(N@q.T); hit=R.intersects_any(Or.repeat(96,1).reshape(-1,3) if 0 else np.broadcast_to(Or,D.shape).reshape(-1,3),D.reshape(-1,3)).reshape(w.shape); return 1-(hit*w).sum(1)/w.sum(1)
AO=ao(P,N); print('ao',np.percentile(AO,[0,10,50,90]))
json.dump(dict(bones=bn,parent=par,off=[list(map(float,np.round(o,5))) for o in off],hip=float((jt[0][1]-floor)/10)),open(OUT+'/rig.json','w'))
np.savez(OUT+'/raw.npz',P=P,uv=uv,W=Wt,part=part,C=C,F=F,N=N,AO=AO,jt=jt,BR=np.array(BR),floor=floor,**{f'h{i}{k}':x for i,h in enumerate(H) for k,x in(('P',h.P),('uv',h.uv),('W',h.W),('F',h.F),('N',nrm(h.P,h.F)))},nh=len(H),MD=MD,**{f'hD{i}':D_hair(n) for i,n in enumerate(['hair_short04','hair_short02','hair_short03','hair_afro01','hair_short01','hair_rehmanpolanski_hair_bun_brown','eyebrows_eyebrow001'])},EXPN=EXPN,AXN=AXN)
