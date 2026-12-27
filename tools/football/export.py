# raw.npz -> human.bin + skin.jpg + hair.png/webp
import numpy as np,json,struct,sys
from PIL import Image,ImageFilter
import fast_simplification as fs, scipy.spatial as ss
from mh import A
OUT=sys.argv[1]; Z=np.load('raw/raw.npz'); P,uv,W,part,C,F,N,AO=[Z[k] for k in('P','uv','W','part','C','F','N','AO')]; jt,BR,fl=Z['jt'],Z['BR'],float(Z['floor']); rig=json.load(open('raw/rig.json')); ix={n:i for i,n in enumerate(rig['bones'])}
rng=np.random.default_rng(0)
# حذف باطن الفم المخفي
bad=(part==0)&(AO<.03)&(P[:,2]>.2)&(P[:,1]>6.6); AO=np.where(bad,.1,AO)
# قناع فروة الرأس من شعر short02
h=ss.cKDTree(Z['h1P']); d,_=h.query(P); scalp=np.where(part==0,np.clip(1.5-d/.13,0,1)*np.where((P[:,2]>.95)&(P[:,1]<8.0),0,1),0)
aux=np.zeros((len(P),2)); aux[:,0]=np.where(part==0,scalp,np.where(part==7,C[:,0],0))
U=uv.copy()
hd=(part==0)&(uv[:,0]>.62); # صور البشرة
hu0,hu1,hv0,hv1=uv[hd,0].min()-.004,uv[hd,0].max()+.004,uv[hd,1].min()-.004,uv[hd,1].max()+.004; print('head uv',hu0,hu1,hv0,hv1)
bd=((part>=1)&(part<=3))|((part==0)&~hd)
HW,HH=600,1024; BWd,BH=424,880
def put(m,a,r): # r: x0,y0,w,h بالبكسل من الأعلى داخل بلاطة 1024
    u0,u1,v0,v1=a; x,y,w,h=r; U[m,0]=(x+(uv[m,0]-u0)/(u1-u0)*w)/1024; U[m,1]=(y+(1-(uv[m,1]-v0)/(v1-v0))*h)/1024
put(hd,(hu0,hu1,hv0,hv1),(0,0,HW,HH)); bu0,bu1,bv0,bv1=uv[bd,0].min()-.004,uv[bd,0].max()+.004,uv[bd,1].min()-.004,uv[bd,1].max()+.004; put(bd,(bu0,bu1,bv0,bv1),(HW,0,BWd,BH)); e=part==8; print('eye uv',uv[e].min(0),uv[e].max(0)); put(e,(0,1,0,1),(HW+4,BH+4,136,136))
at=Image.new('RGB',(2048,2048)); eyes=['eyes_brown.png','eyes_blue.png','eyes_darkbrown.png','eyes_blackbrown.png']
for i,f in enumerate(['skin_young_caucasian_male.jpg','skin_young_caucasian_male2.jpg','skin_young_asian_male.jpg','skin_young_african_male.jpg']):
    im=Image.open(A+'textures/'+f).convert('RGB'); s=im.size[0]; t=Image.new('RGB',(1024,1024)); cr=lambda u0,u1,v0,v1,w,h:im.crop((int(u0*s),int((1-v1)*s),int(u1*s),int((1-v0)*s))).resize((w,h),Image.LANCZOS)
    t.paste(cr(hu0,hu1,hv0,hv1,HW,HH),(0,0)); t.paste(cr(bu0,bu1,bv0,bv1,BWd,BH),(HW,0)); ey=Image.open(A+'textures/'+eyes[i]).convert('RGBA').resize((136,136),Image.LANCZOS); bg=Image.new('RGB',(136,136),(235,230,228)); bg.paste(ey,(0,0),ey); t.paste(bg,(HW+4,BH+4)); at.paste(t,(i%2*1024,i//2*1024))
at.save(OUT+'/skin.jpg',quality=82)
s=(part==4); U[s,1]=(1-uv[s,1])/.4  # القميص: 0..1 داخل بلاطته
sh=part==5; U[sh,1]=np.clip((1-uv[sh,1]-.4)/.4,0,1)
sk=part==6; U[sk,1]=np.clip((-3.6-P[sk,1])/3.9,0,1); U[sk,0]=.5
def verts(P,N,U,W,part,aux,ao):
    ordr=np.argsort(-W,1)[:,:4]; w=np.take_along_axis(W,ordr,1); w/=w.sum(1,keepdims=True); wi=np.round(w*255).astype(int); wi[:,0]+=255-wi.sum(1)
    p=(P-np.array([0,fl,0]))/10; q=np.round(p/1.2*16383*1).astype('<i2'); n=np.round(N*127).astype('i1')
    b=np.zeros(len(P),dtype=[('p','<i2',3),('part','<u2'),('n','i1',3),('ao','u1'),('uv','<u2',2),('i','u1',4),('w','u1',4),('x','u1',4)])
    b['p']=q; b['part']=part; b['n']=n; b['ao']=np.round(np.clip(ao,0,1)*255); b['uv']=np.round(np.clip(U,0,1)*65535); b['i']=ordr; b['w']=wi; b['x'][:,:2]=np.round(aux*255); return b
def pack(P,N,U,W,part,aux,ao,F):
    u=np.unique(F); m=np.full(len(P),-1); m[u]=np.arange(len(u)); return verts(P[u],N[u],U[u],W[u],part[u],aux[u],ao[u]).tobytes(),m[F].astype('<u2').tobytes(),len(u),F.size
meshes=[('body',pack(P,N,U,W,part,aux,.25+.75*AO,F))]
# نسخة خفيفة للظل
u,inv=np.unique(np.round(P,3),axis=0,return_inverse=True); inv=inv.ravel(); G=inv[F]; G=G[(G[:,0]!=G[:,1])&(G[:,1]!=G[:,2])&(G[:,0]!=G[:,2])]
LP,LF=fs.simplify(u.astype(np.float32),G.astype(np.int32),target_reduction=.84,agg=9); _,i=ss.cKDTree(P).query(LP); meshes.append(('low',pack(LP.astype(float),N[i],U[i]*0,W[i],part[i],aux[i],AO[i],LF.astype(int))))
# الشعر: أطلس 2x2 + حاجب
ht=Image.new('RGBA',(1024,1024)); names=['hair_short04','hair_short02','hair_short03','hair_afro01']; nh=int(Z['nh'])
def lum(f,w,h):
    im=Image.open(A+'textures/'+f).convert('RGBA').resize((w,h),Image.LANCZOS); a=np.asarray(im).astype(float); L=a[...,:3].mean(2); m=a[...,3]>128; md=np.percentile(L[m],80) if m.any() else 1; L=np.clip(L/max(md,1)*190,20,255)
    L[~(a[...,3]>8)]=120; return Image.fromarray(np.stack([L,L,L,a[...,3]],2).astype(np.uint8),'RGBA')
for k,n in enumerate(names): ht.paste(lum(n+'.png',512,480 if k>1 else 512),(k%2*512,k//2*512))
ht.paste(lum('eyebrows_eyebrow001.png',1024,32),(0,992))
bp=[Z[f'h{nh-1}{k}'] for k in('P','uv','W','F','N')]; bu=bp[1].copy(); print('brow uv',bu.min(0),bu.max(0)); bu[:,1]=(992+(1-bu[:,1])*32)/1024; bp[1]=bu
meshes.append(('hair0',pack(bp[0],bp[4],bp[1],bp[2],np.full(len(bp[0]),10),np.zeros((len(bp[0]),2)),np.ones(len(bp[0])),bp[3])))
for k in range(nh-1):
    p,q,w,f,n=[Z[f'h{k}{x}'] for x in('P','uv','W','F','N')]; q=q.copy(); H=480 if k>1 else 512; q[:,0]=(k%2*512+np.clip(q[:,0],0,1)*512)/1024; q[:,1]=(k//2*512+(1-np.clip(q[:,1],0,1))*H)/1024
    c=np.array([0,7.7,.6]); n=p-c; n/=np.linalg.norm(n,axis=1,keepdims=True); 
    PP=np.concatenate([p,bp[0]]);QQ=np.concatenate([q,bp[1]]);WW=np.concatenate([w,bp[2]]);NN=np.concatenate([n,bp[4]]);FF=np.concatenate([f,bp[3]+len(p)]); z=len(PP)
    y=PP[:,1]; aoh=np.clip(.45+.55*(np.linalg.norm(PP-c,axis=1)-.7)/.6,.3,1); aoh[len(p):]=1
    meshes.append((f'hair{k+1}',pack(PP,NN,QQ,WW,np.full(z,10),np.zeros((z,2)),aoh,FF)))
ht.save(OUT+'/hair.webp',quality=80,method=6)
hdr=dict(rig=rig,scale=1.2,bind=[[*map(float,np.round(BR[i].ravel(),6)),*map(float,np.round((jt[i]-np.array([0,fl,0]))/10,5))] for i in range(len(jt))],meshes=[]); blob=b''
for n,(vb,ib,nv,ni) in meshes:
    pad=lambda b:b+b'\0'*(-len(b)%4); hdr['meshes'].append(dict(n=n,v=len(blob),nv=nv,i=len(blob)+len(vb),ni=ni)); blob+=vb+pad(ib); print(n,nv,ni//3)
j=json.dumps(hdr,separators=(',',':')).encode(); j+=b' '*(-len(j)%4); open(OUT+'/human.bin','wb').write(struct.pack('<I',len(j))+j+blob)
