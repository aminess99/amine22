# المكتبة المستقلة: ملفات GLB لكل جزء بثلاثة مستويات.   LIB_PKL=… KITS=<kits.png> python3 library.py <football-assets/players>
import os,sys,pickle,json; import numpy as np; from PIL import Image; from glb import GLB
OUT=sys.argv[1]; D=pickle.load(open(os.environ['LIB_PKL'],'rb')); A=os.environ['GAME_A']; R=json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'rig.json')))
BN,PA=R['rig']['bones'],R['rig']['parent']; J=[(n,BN[PA[i]] if PA[i]>=0 else None,np.array(R['bind'][i][9:],float)) for i,n in enumerate(BN)]
lin=lambda c:np.where(c<=.04045,c/12.92,((c+.055)/1.055)**2.4); srgb=lambda c:np.where(c<=.0031308,c*12.92,1.055*np.clip(c,0,None)**(1/2.4)-.055); hx=lambda h:lin(np.array([int(h[i:i+2],16) for i in(1,3,5)])/255); I=lambda a:Image.fromarray(np.clip(a,0,255).round().astype('u1'))
def nrs(n):
    """خريطة اللعبة (س، ع، لمعان) إلى بروز كامل وخشونة"""
    x,y=n[...,0]/127.5-1,n[...,1]/127.5-1; z=np.sqrt(np.clip(1-x*x-y*y,.02,1)); return I((np.stack([x,y,z],2)+1)*127.5),rough(n[...,2])
def rough(s): r=np.clip(.95-s/255*1.1,.35,.95)*255; return I(np.stack([r*0+255,r,r*0],2))
det=np.asarray(Image.open(A+'/body.webp').convert('RGB').resize((1024,1024))).astype(float)/255; BNM,BRG=nrs(np.asarray(Image.open(A+'/body_n.webp').convert('RGB').resize((1024,1024))).astype(float)); lab=np.asarray(D['lab']); KT=Image.open(os.environ['KITS']).convert('RGB')
def bodytex(skin,boot,glove=None,sleeve=None):
    c=np.ones((1024,1024,3))*skin; c[lab==7]=boot
    if glove is not None: c[lab==1]=sleeve; c[lab==2]=glove
    return I(srgb(c*(det*2)**1.6)*255)
occ=I(np.clip(det*2,0,1)*255)
part,uv,K=D['part'],D['uv'],D['K']; KU=K.copy(); q=part==4; KU[q]=np.c_[K[q][:,0],K[q][:,1]*.8]; q=part==5; KU[q]=np.c_[K[q][:,0],.82+K[q][:,1]*.08]; q=part==6; KU[q]=np.c_[K[q][:,0]*0+.5,.92+K[q][:,1]*.07]
def top4(W): o=np.argsort(-W,1)[:,:4]; w=np.take_along_axis(W,o,1); return o,w/w.sum(1,keepdims=True)
def put(g,name,sk,P,N,U,prims,W,X=None,uv1=None):
    prims=[(m,F) for m,F in prims if len(F)]; u=np.unique(np.concatenate([F.ravel() for _,F in prims])); r=np.full(len(P),-1); r[u]=np.arange(len(u)); si,sw=top4(W[u]); g.mesh(name,P[u],N[u],U[u],[(m,r[F]) for m,F in prims],si,sw,None if X is None else X[u],D['EN'] if X is not None else (),sk,None if uv1 is None else uv1[u]); return sum(len(F) for _,F in prims)
SZ=[(1024,1024),(512,512),(256,256)]; BF=[D['F'],*D['LO'][0]]; HF=lambda h,l:D['HM'][h]['F'] if l==0 else D['LO'][h+1][l-1]
fit=lambda im,l:im if im.size[0]<=SZ[l][0] else im.resize((SZ[l][0],im.size[1]*SZ[l][0]//im.size[0]),Image.LANCZOS); MAN=[]
def kitmat(g,k,l,name='kit'): t1=lambda d:{**d,'texCoord':1}; return g.mat(name,g.tex(KT.crop((0,k*512,1024,k*512+512)),88),t1(g.tex(fit(BNM,l),88)),t1(g.tex(fit(BRG,l),80)),occ=t1(g.tex(fit(occ,l),80)))
def head(g,sk,h,l,sz=None):
    m=D['HM'][h]; c,n,s,o=m['img']; f=lambda i:fit(i,l) if sz is None else i.resize((sz,sz),Image.LANCZOS); F=HF(h,l); k=m['kind'][F[:,0]]; pr=[(g.mat('head',g.tex(f(c),86),g.tex(f(n),88),g.tex(f(rough(np.asarray(s).astype(float))),80)),F[k!=2])]
    if (k==2).any(): pr.append((g.mat('hair',g.tex(fit(o.resize((512,512),Image.LANCZOS),l)),r=.75,cut=True),F[k==2]))
    return put(g,'head',sk,m['P'],m['N'],m['uv'],pr,m['W'],m['X'] if l<2 else None)
def save(g,rel,tri,**e): f=os.path.join(OUT,rel); os.makedirs(os.path.dirname(f),exist_ok=True); g.save(f); MAN.append(dict(file=rel,triangles=int(tri),kb=os.path.getsize(f)//1024,**e))
skin=lambda h:lin(np.array(D['heads'][h]['skin'])/255); BOOT=dict(white='#f4f4f4',red='#e5322d',black='#1b1b22',yellow='#f3c71c',blue='#2fb6d9',green='#7be04a')
PL=[('player_01',7,0,'white',0),('player_02',12,1,'black',0),('player_03',21,2,'yellow',0),('player_04',18,3,'red',0),('goalkeeper_01',4,7,'green',1)]
for l in range(3):
    for n,h,k,b,gk in PL:
        g=GLB(); sk=g.skin(J); F=BF[l]; p=part[F[:,0]]; col=hx('#e8e8e4') if gk else None
        bm=g.mat('body',g.tex(fit(bodytex(skin(h),hx(BOOT[b]),col,hx('#f3c71c') if gk else None),l),86),g.tex(fit(BNM,l),88),g.tex(fit(BRG,l),80)); km=kitmat(g,k,l); sel=np.isin(p,(4,5,6))
        t=put(g,'body',sk,D['P'],D['N'],uv,[(bm,F[~sel])],D['W'])+put(g,'kit',sk,D['P'],D['N'],KU,[(km,F[sel])],D['W'],None,uv)+head(g,sk,h,l); save(g,f'lod{l}/{n}.glb',t,lod=l,head=h,kit=k,bones=21,morphs=8 if l<2 else 0,texture=SZ[l][0])
for h,i in enumerate(D['heads']): g=GLB(); sk=g.skin(J); t=head(g,sk,h,0,1024 if h in(7,12,18,21) else 512); save(g,f'heads/head_{h:02d}.glb',t,source=i['n'],region=i['reg'],bones=21,morphs=8)
seen=set()
for h,i in enumerate(D['heads']):
    m=D['HM'][h]; F=m['F'][m['kind'][m['F'][:,0]]==2]; n=i['n'].split('+')[0]
    if len(F) and n not in seen: seen.add(n); g=GLB(); sk=g.skin(J); t=put(g,'hair',sk,m['P'],m['N'],m['uv'],[(g.mat('hair',g.tex(m['img'][3].resize((512,512),Image.LANCZOS)),r=.75,cut=True),F)],m['W']); save(g,f'hair/hair_{len(seen):02d}.glb',t,source=n,fits=f'head_{h:02d}',bones=21)
F=D['F']; p=part[F[:,0]]
def crop(im,sel):
    """جزء الخامة الذي يحتاجه الجزء وحده"""
    u=uv[np.unique(F[sel])]; a,b=np.maximum(u.min(0)-.006,0),np.minimum(u.max(0)+.006,1); return a,b,lambda im:im.crop(tuple(int(v*1024) for v in(*a,*b)))
s=p==7; a,b,cr=crop(None,s)
for c,v in BOOT.items(): g=GLB(); sk=g.skin(J); t=put(g,'boots',sk,D['P'],D['N'],(uv-a)/(b-a),[(g.mat('boots',g.tex(cr(bodytex(np.ones(3)*.3,hx(v))),90),g.tex(cr(BNM),90),g.tex(cr(BRG),84)),F[s])],D['W']); save(g,f'boots/boots_{c}.glb',t,bones=21)
s=np.isin(p,(4,5,6))
for k in range(KT.size[1]//512): KT.crop((0,k*512,1024,k*512+512)).save(os.path.join(OUT,'uniforms',f'kit_{k+1:02d}.png'),optimize=True) if os.path.isdir(os.path.join(OUT,'uniforms')) else (os.makedirs(os.path.join(OUT,'uniforms'),exist_ok=True),KT.crop((0,k*512,1024,k*512+512)).save(os.path.join(OUT,'uniforms',f'kit_{k+1:02d}.png'),optimize=True))
g=GLB(); sk=g.skin(J); t=put(g,'uniform',sk,D['P'],D['N'],KU,[(kitmat(g,0,0),F[s])],D['W'],None,uv); save(g,'uniforms/uniform.glb',t,bones=21,note='swap baseColor with kit_XX.png')
# القفاز: اليد نفسها بعد تكبيرها 3 مم على العمودي، مع سوار فوق المعصم
s=p==2; a,b,cr=crop(None,s); w=np.zeros(len(D['P'])); w[np.unique(F[s])]=.003; g=GLB(); sk=g.skin(J); t=put(g,'gloves',sk,D['P']+D['N']*w[:,None],D['N'],(uv-a)/(b-a),[(g.mat('gloves',g.tex(cr(bodytex(np.ones(3)*.8,np.ones(3)*.8,hx('#e8e8e4'),hx('#e8e8e4'))),90),g.tex(cr(BNM),90),r=.9),F[s])],D['W']); save(g,'uniforms/goalkeeper_gloves.glb',t,bones=21)
json.dump(dict(license='MIT License, Copyright (c) 2020 Microsoft (Microsoft Rocketbox). See LICENSE-Rocketbox.txt',expressions=D['EN'],bones=BN,units='metres, +Y up, +Z forward',files=MAN),open(OUT+'/manifest.json','w'),ensure_ascii=False,indent=1); print(len(MAN),'files',sum(m['kb'] for m in MAN)//1024,'MB'); print([(m['file'],m['triangles'],m['kb']) for m in MAN if 'lod' in m['file']])
