# raw.npz -> human.bin + skin.jpg + hair.png/webp
import numpy as np,json,struct,sys
from PIL import Image,ImageFilter
import fast_simplification as fs, scipy.spatial as ss
from mh import A
OUT=sys.argv[1]; Z=np.load('raw/raw.npz'); P,uv,W,part,C,F,N,AO=[Z[k] for k in('P','uv','W','part','C','F','N','AO')]; jt,BR,fl=Z['jt'],Z['BR'],float(Z['floor']); rig=json.load(open('raw/rig.json')); ix={n:i for i,n in enumerate(rig['bones'])}
rng=np.random.default_rng(0)
# رأس أكبر قليلاً: يُقرأ الوجه من بعيد
HB=.06; Z={k:Z[k] for k in Z.files}
def big(P,W): w=W[:,ix['head']]+W[:,ix['neck']]*.4; return P+(P-jt[ix['head']])*(HB*w)[:,None]
P=big(P,W); P[part==10,2]-=.045
for i_ in range(int(Z['nh'])): Z[f'h{i_}P']=big(Z[f'h{i_}P'],Z[f'h{i_}W'])
# اتجاهات أنعم على الجبهة والخدين: نمزجها مع شكل بيضاوي، ونُبقي الأنف والشفاه والعينين كما هي
c_=np.array([0,7.62,.72]); pr=(P-c_)/np.array([.62,1.0,.80])**2; pr/=np.linalg.norm(pr,axis=1,keepdims=True); ax_=np.abs(P[:,0]); y_=P[:,1]
sv=lambda a,b,x:np.clip((x-a)/(b-a),0,1); keep=np.maximum.reduce([(1-sv(.1,.24,ax_))*(1-sv(7.72,7.86,y_))*sv(6.4,6.6,y_),(1-sv(.0,.5,np.hypot((ax_-.29)/.2,(y_-7.68)/.09)-1)),(1-sv(0,.5,np.hypot(ax_/.27,(y_-6.97)/.13)-1))]); k_=np.where((part==0)&(P[:,2]>.55)&(ax_<.72)&(y_>6.5),.72*(1-keep)*sv(.55,.85,P[:,2]),0)[:,None]
N=N*(1-k_)+pr*k_; N/=np.linalg.norm(N,axis=1,keepdims=True)
# حذف باطن الفم المخفي
bad=(part==0)&(AO<.03)&(P[:,2]>.2)&(P[:,1]>6.6); AO=np.where(bad,.1,AO)
# قناع فروة الرأس من شعر short02، وقناعا اللحية الكاملة والشارب مع الذقن
sm=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
h=ss.cKDTree(Z['h1P']); d,_=h.query(P); hd0=part==0; scalp=np.where(hd0,np.clip(1.5-d/.13,0,1)*np.where((P[:,2]>.95)&(P[:,1]<8.0),0,1),0)
TY=np.average(P[part==10,1],weights=C[part==10,0]**2); print('bite',TY); X,Yy,Zz=np.abs(P[:,0]),P[:,1],P[:,2]; lip=1-np.clip((np.hypot(X/.235,(Yy-6.965)/.085)-.95)/.25,0,1); up=np.interp(X,[0,.2,.4,.55,.68],[7.17,7.02,6.98,7.25,7.75])
skinout=hd0&(AO>.12); full=np.where(skinout,sm(.0,.07,up-Yy)*sm(6.42,6.56,Yy)*sm(.25,.45,Zz)*(1-lip),0); goat=np.where(skinout,sm(.0,.05,7.15-Yy)*sm(6.5,6.58,Yy)*sm(.9,1.1,Zz)*(1-lip)*(1-sm(.2,.29,X)),0)
cloth=np.zeros(len(P)); at=np.clip(1.6-X,0,None)
aux=np.zeros((len(P),3)); aux[:,0]=np.where(hd0,scalp,np.where((part==7)|(part==10),C[:,0],0)); aux[part==10,0]=np.clip(.5+(P[part==10,1]-TY)*2.2,0,1); aux[:,1]=full; aux[:,2]=goat
# وزن القماش: أسفل القميص، والكمّان، وطرفا الشورت
def near(a,b,p): a,b=jt[ix[a]],jt[ix[b]]; return ((p-a)@(b-a))/((b-a)@(b-a))
m=part==4; slv=uv[:,0]>.72; hipY=jt[ix['hips']][1]; cloth=np.where(m&~slv,1-sm(P[m&~slv,1].min(),P[m&~slv,1].min()+3.2,P[:,1]),cloth)
ta=np.where(P[:,0]>0,near('armL','foreL',P),near('armR','foreR',P)); cloth=np.where(m&slv,sm(.05,.48,ta),cloth)
tl=np.where(P[:,0]>0,near('thighL','shinL',P),near('thighR','shinR',P)); cloth=np.where(part==5,sm(.2,.8,tl),cloth)
aux=np.concatenate([aux,cloth[:,None]],1)
# --- أطلس 2048: ثماني بشرات، كل بلاطة 512x1024 فيها الرأس والأطراف فقط
import scipy.sparse as sp,scipy.sparse.csgraph as cg
E=np.concatenate([F[:,[0,1]],F[:,[1,2]]]); comp=cg.connected_components(sp.coo_matrix((np.ones(len(E)),(E[:,0],E[:,1])),(len(P),len(P))),directed=False)[1]
U=uv.copy(); TWd,TH=512,1024; G=.004
RECT=[]  # (قناع، صندوق المصدر، مستطيل الهدف)
def isl(mask,mir=None): return mask
hx=lambda c:(uv[comp==c].min(0),uv[comp==c].max(0),P[comp==c].mean(0))
for c in np.unique(comp[(part<=3)]):
    q=comp==c; q&=part<=3
    if not q.any(): continue
    p0=part[q][0]; a,b,ce=uv[q].min(0),uv[q].max(0),P[q].mean(0); pp=set(part[q]); u=uv[q].copy()
    if 0 in pp:
        if a[1]>.8: k='neck'
        elif b[0]-a[0]>.3: k='head'
        elif b[1]<.2: k='mouth'
        else: k='sockA' if ce[0]>0 else 'sockB'
    elif 1 in pp: k='arm'; u[:,0]=.763-u[:,0] if a[0]>.4 else u[:,0]
    elif 2 in pp: k='hand'; u[:,0]=1.1245-u[:,0] if a[0]>.565 else u[:,0]
    else: k='leg'; u[:,0]=.763-u[:,0] if a[0]>.4 else u[:,0]
    RECT.append((k,np.where(q)[0],u))
DST=dict(head=(0,0,512,720),hand=(0,724,150,148),arm=(154,724,132,148),leg=(290,724,122,90),neck=(0,876,230,146),mouth=(234,876,110,146),sockA=(348,876,60,70),sockB=(412,876,60,70)); BOX={}
for k in DST: a=np.concatenate([u for n,_,u in RECT if n==k]); BOX[k]=(*(a.min(0)-G),*(a.max(0)+G))
for k,i_,u in RECT: (u0,v0,u1,v1),(x,y,w,hh)=BOX[k],DST[k]; U[i_,0]=(x+(u[:,0]-u0)/(u1-u0)*w)/TWd; U[i_,1]=(y+(1-(u[:,1]-v0)/(v1-v0))*hh)/TH
e=part==8; EY=(416,724,92,92); U[e,0]=(EY[0]+uv[e,0]*EY[2])/TWd; U[e,1]=(EY[1]+(1-uv[e,1])*EY[3])/TH
at=Image.new('RGB',(2048,2048)); eyes=['brown','blue','darkbrown','blackbrown','green','grey','brownlight','deepblue']
# الحاجبان يُرسمان في خامة البشرة: لا يطفوان، ويتحركان مع التعبير
from scipy.interpolate import LinearNDInterpolator as LI
fm=np.where((part==0)&(P[:,2]>.9)&(P[:,1]>7.4)&(P[:,1]<8.3)&(np.abs(P[:,0])<.75)&(AO>.12))[0]; gx,gy=np.meshgrid(np.arange(TWd)+.5,np.arange(720)+.5)
xy=LI(U[fm]*[TWd,TH],P[fm][:,:2])(np.stack([gx.ravel(),gy.ravel()],1)); hb=int(Z['nh'])-1; ba=np.asarray(Image.open(A+'textures/eyebrows_eyebrow001.png').convert('RGBA'))[...,3].astype(float)/255; bi_=LI(Z[f'h{hb}P'][:,:2],Z[f'h{hb}uv'])
def brow(dy,thick):
    q=xy-[0,dy]; q=q.copy(); ym=Z[f'h{hb}P'][:,1].mean(); q[:,1]=ym+(q[:,1]-ym)/thick; b=bi_(q); ok=~np.isnan(b[:,0]); o=np.zeros(len(b)); hh_,ww_=ba.shape
    o[ok]=ba[np.clip((1-b[ok,1])*hh_,0,hh_-1).astype(int),np.clip(b[ok,0]*ww_,0,ww_-1).astype(int)]; o=o.reshape(720,TWd); return np.asarray(Image.fromarray((o*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(.6))).astype(float)/255
SK=[('young_caucasian_male',None),('young_caucasian_male2',None),('middleage_caucasian_male',None),('young_asian_male',None),('young_caucasian_male',('young_african_male',.42)),('young_african_male',None),('middleage_african_male',None),('old_african_male',('young_african_male',.45))]
for i,(f,mx) in enumerate(SK):
    im=Image.open(A+f'textures/skin_{f}.jpg').convert('RGB')
    if mx: im=Image.blend(im,Image.open(A+f'textures/skin_{mx[0]}.jpg').convert('RGB').resize(im.size),mx[1])
    s=im.size[0]; bgc=im.getpixel((int(.05*s),int(.02*s))); t=Image.new('RGB',(TWd,TH),bgc)
    for k,(x,y,w,hh) in DST.items(): u0,v0,u1,v1=BOX[k]; t.paste(im.crop((int(u0*s),int((1-v1)*s),int(u1*s),int((1-v0)*s))).resize((w,hh),Image.LANCZOS),(x,y))
    ey=Image.open(A+f'textures/eyes_{eyes[i]}.png').convert('RGBA').resize(EY[2:],Image.LANCZOS); bg=Image.new('RGB',EY[2:],(235,230,228)); bg.paste(ey,(0,0),ey); t.paste(bg,EY[:2]); t.paste(im.getpixel((int(.05*s),int(.02*s))),(474,600,512,722)); a_=np.asarray(t).astype(float).copy(); bm=np.clip(brow([.05,.035,.03,.055,.04,.05,.03,.045][i],[1.25,1.05,1.5,1.1,1.4,1.2,1.45,1.3][i])*1.25,0,.9)[...,None]; print('brow px',int((bm>.3).sum())); a_[:720]=a_[:720]*(1-bm)+np.array([38,26,20])*bm; t=Image.fromarray(a_.astype(np.uint8)); at.paste(t,(i%4*512,i//4*1024))
at.save(OUT+'/skin.jpg',quality=80)
s=(part==4); U[s,1]=(1-uv[s,1])/.4  # القميص: 0..1 داخل بلاطته
sh=part==5; U[sh,1]=np.clip((1-uv[sh,1]-.4)/.4,0,1)
sk=part==6; U[sk,1]=np.clip((-3.6-P[sk,1])/3.9,0,1); U[sk,0]=.5
def verts(P,N,U,W,part,aux,ao,mid):
    ordr=np.argsort(-W,1)[:,:4]; w=np.take_along_axis(W,ordr,1); w/=w.sum(1,keepdims=True); wi=np.round(w*255).astype(int); wi[:,0]+=255-wi.sum(1)
    p=(P-np.array([0,fl,0]))/10; q=np.round(p/1.2*16383*1).astype('<i2'); n=np.round(N*127).astype('i1')
    if aux.shape[1]<4: aux=np.concatenate([aux,np.zeros((len(P),4-aux.shape[1]))],1)
    b=np.zeros(len(P),dtype=[('p','<i2',3),('part','<u2'),('n','i1',3),('ao','u1'),('uv','<u2',2),('i','u1',4),('w','u1',4),('x','u1',4),('m','<u2'),('z','<u2')])
    b['p']=q; b['part']=part; b['n']=n; b['ao']=np.round(np.clip(ao,0,1)*255); b['uv']=np.round(np.clip(U,0,1)*65535); b['i']=ordr; b['w']=wi; b['x']=np.round(np.clip(aux,0,1)*255); b['m']=mid; return b
def pack(P,N,U,W,part,aux,ao,F,mid=None):
    if mid is None: mid=np.zeros(len(P),int)
    u=np.unique(F); m=np.full(len(P),-1); m[u]=np.arange(len(u)); return verts(P[u],N[u],U[u],W[u],part[u],aux[u],ao[u],mid[u]).tobytes(),m[F].astype('<u2').tobytes(),len(u),F.size
# الملامح والتعابير: إزاحات 8 بت للرأس والعينين والأسنان
MD=Z['MD']; NMn=Z['EXPN'].tolist()+Z['AXN'].tolist(); mv=np.where((part==0)|(part==8)|(part==10))[0]; mid=np.zeros(len(P),int); mid[mv]=np.arange(len(mv))+1; Dm=MD[mv]/10; sc=np.abs(Dm).max((0,2)); mdat=np.round(Dm/sc[None,:,None]*127).astype('i1')
mf=F[(mid[F]>0).all(1)]; mf=mid[mf]-1; out_=mv[(part[mv]==0)&(AO[mv]>.15)]; tk=ss.cKDTree(P[out_]); near_=lambda p:mid[out_[tk.query(p)[1]]]
part=np.where(part==10,9,part); pao=np.where(part==9,.75,.25+.75*AO)
meshes=[('body',pack(P,N,U,W,part,aux,pao,F,mid))]
# نسخة خفيفة للظل
u,inv=np.unique(np.round(P,3),axis=0,return_inverse=True); inv=inv.ravel(); G=inv[F]; G=G[(G[:,0]!=G[:,1])&(G[:,1]!=G[:,2])&(G[:,0]!=G[:,2])]
LP,LF=fs.simplify(u.astype(np.float32),G.astype(np.int32),target_reduction=.84,agg=9); _,i=ss.cKDTree(P).query(LP); meshes.append(('low',pack(LP.astype(float)-N[i]*np.where(part[i]==0,.22,.1)[:,None],N[i],U[i]*0,W[i],part[i],aux[i],AO[i],LF.astype(int))))
# الشعر: أطلس 2x2 + حاجب
ht=Image.new('RGBA',(1536,1024)); names=['hair_short04','hair_short02','hair_short03','hair_afro01','hair_short01','hair_rehmanpolanski_hair_bun_brown']; nh=int(Z['nh'])
def lum(f,w,h):
    im=Image.open(A+'textures/'+f).convert('RGBA').resize((w,h),Image.LANCZOS); a=np.asarray(im).astype(float); L=a[...,:3].mean(2); m=a[...,3]>128; md=np.percentile(L[m],80) if m.any() else 1; L=np.clip(L/max(md,1)*190,20,255)
    L[~(a[...,3]>8)]=120; return Image.fromarray(np.stack([L,L,L,a[...,3]],2).astype(np.uint8),'RGBA')
for k,n in enumerate(names): ht.paste(lum(n+'.png',512,480 if k>2 else 512),(k%3*512,k//3*512))
for k in range(nh-1):
    p,q,w,f,n=[Z[f'h{k}{x}'] for x in('P','uv','W','F','N')]; q=q.copy(); H=480 if k>2 else 512; q[:,0]=(k%3*512+np.clip(q[:,0],0,1)*512)/1536; q[:,1]=(k//3*512+(1-np.clip(q[:,1],0,1))*H)/1024
    c=np.array([0,7.7,.6]); n=p-c; n/=np.linalg.norm(n,axis=1,keepdims=True); aoh=np.clip(.45+.55*(np.linalg.norm(p-c,axis=1)-.7)/.6,.3,1)
    meshes.append((f'hair{k+1}',pack(p,n,q,w,np.full(len(p),10),np.zeros((len(p),2)),aoh,f,near_(p))))
ht.save(OUT+'/hair.webp',quality=80,method=6)
hdr=dict(rig=rig,scale=1.2,bind=[[*map(float,np.round(BR[i].ravel(),6)),*map(float,np.round((jt[i]-np.array([0,fl,0]))/10,5))] for i in range(len(jt))],meshes=[]); blob=b''
for n,(vb,ib,nv,ni) in meshes:
    pad=lambda b:b+b'\0'*(-len(b)%4); hdr['meshes'].append(dict(n=n,v=len(blob),nv=nv,i=len(blob)+len(vb),ni=ni)); blob+=vb+pad(ib); print(n,nv,ni//3)
hdr['morph']=dict(n=len(mv),v=len(blob),t=NMn,s=[float(x) for x in sc.round(6)],f=len(blob)+mdat.size+(-mdat.size%4),nf=int(mf.size)); blob+=pad(mdat.tobytes())+pad(mf.astype('<u2').tobytes()); print('morph',len(mv),mdat.size,len(blob))
j=json.dumps(hdr,separators=(',',':')).encode(); j+=b' '*(-len(j)%4); open(OUT+'/human.bin','wb').write(struct.pack('<I',len(j))+j+blob)
