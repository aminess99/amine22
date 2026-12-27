# RAW=<مجلد dump.mjs> ROCKETBOX=<نسخة المكتبة> NODE_LIBS=<node_modules> python3 build.py <مجلد a/>
import os,sys,glob,json,struct,subprocess,tempfile; import numpy as np; from PIL import Image,ImageDraw,ImageFilter
import scipy.spatial as ss; from scipy.ndimage import map_coordinates,gaussian_filter
from raw import *; from body import *; from heads import *
OUT,RAW,LIB=sys.argv[1],os.environ['RAW'],os.environ['ROCKETBOX']+'/Assets/Avatars/'
sm=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
def tga(f,k,c,sz=None):
    q=[x for x in glob.glob(f'{LIB}{f}/Textures/*_{k}_{c}*.tga')]
    if not q: return None
    i=Image.open(q[0]).convert('RGBA' if k=='opacity' else 'RGB'); return i if sz is None else i.resize((sz,sz),Image.LANCZOS)
def mesh(Z,k):
    q=np.repeat(np.isin(Z['kind'][::3],k),3); kd=Z['kind'][q]; f,F=index((Z['P'][q],1e5),(Z['uv'][q],1e4),(Z['N'][q],40),(kd[:,None],1)); g=lambda a:np.asarray(a)[q][f]; uv=g(Z['uv']).copy(); uv[:,1]=1-uv[:,1]
    # درزات الاتجاه الحادة داخل القطعة نفسها تُدمج: خريطة البروز تكفي
    return dict(P=g(Z['P']),N=g(Z['N']),uv=uv,si=g(Z['si']),sw=g(Z['sw']),X=g(Z['X']),kind=kd[f],F=F)
# ---------- الجسم ----------
BF=P+'Sports_Male_03'; Z=load(f'{RAW}/Sports_Male_03.raw'); B=mesh(Z,[0]); c=comps(B['F'],len(B['P'])); px=B['uv']*PX
key=np.unique(np.round(np.c_[B['P'],B['uv']]*1e4).astype(int),axis=0,return_inverse=True)[1].ravel(); c=comps(key[B['F']],key.max()+1)[key]
part=np.zeros(len(px),int); drop=np.zeros(len(px),bool)
for i in np.unique(c):
    k=c==i; a,b=px[k].min(0),px[k].max(0); y0,y1=B['P'][k][:,1].min(),B['P'][k][:,1].max(); x=np.abs(B['P'][k][:,0]).max()
    if y1-y0>.35 and x>.6: t=1
    elif y0>.8: t=4
    elif y0>.55: t=5
    elif y0>.40: t=3
    elif y1>.4: t=6
    else: t=7; drop[k]=k.sum()<30 or y1<.03
    part[k]=t; 
    if t==5 and k.sum()<40 or t==4 and k.sum()<40: drop[k]=True
W0=weights(Z,B['si'],B['sw']); part[(part==1)&(W0[:,GX['handL']]+W0[:,GX['handR']]>.5)]=2
B['P'],B['N']=curl(Z,B['P'],B['N'],B['si'],B['sw'])
F=B['F']; ce=px[F].mean(1); tc=np.bincount(c[part==4]).argmax(); tors=c[F[:,0]]==tc
# الجذع: ظهر وصدر، والرؤوس على خط الكتف تتكرر
fr=tors&(ce[:,1]>388); u=np.unique(F[fr]); bk=np.unique(F[tors&~fr]); dup=np.intersect1d(u,bk); n0=len(px); mp=np.arange(n0); mp[dup]=n0+np.arange(len(dup)); F=F.copy(); F[fr]=mp[F[fr]]
ext=lambda a:np.r_[a,a[dup]]; B.update({k:ext(B[k]) for k in('P','N','uv','si','sw')}); part,drop,W0,px=ext(part),ext(drop),ext(W0),ext(px); front=np.zeros(len(px),bool); front[np.unique(F[fr])]=True; tv=np.zeros(len(px),bool); tv[np.unique(F[tors])]=True
x,y=px.T; K=np.zeros((len(px),2)); s=part==4; bu,bv=BACK(x,y); fu,fv=FRONT(x,y); K[s]=np.stack(SLEEVE(x,y),1)[s]; q=s&tv&~front; K[q]=np.stack([bu,bv],1)[q]; q=s&front; K[q]=np.stack([fu,fv],1)[q]
# خطوط القميص تلتقي عند درزة الجنب: ارتفاع الصدر يُضبط على ارتفاع الظهر
fi,bi=np.where(s&tv&front)[0],np.where(s&tv&~front)[0]; dd,j=ss.cKDTree(B['P'][bi]).query(B['P'][fi]); q=(dd<1e-4)&(np.abs(B['P'][fi][:,0])>.1)&(fv[fi]>.3); o=np.argsort(fv[fi][q]); SFV,SBV=fv[fi][q][o],bv[bi][j][q][o]; print('seam',np.c_[SFV,SBV].round(3).tolist()[::4]); a1,b1=np.polyfit(SFV,SBV,1); KF=np.array([0,.2,.38,1.02]); KV=np.array([0,.2,a1*.38+b1,a1*1.02+b1]); K[fi,1]=np.interp(fv[fi],KF,KV)
sh=part==5; K[sh]=np.stack([x/PX,(y-41)/126],1)[sh]; so=part==6; K[so]=np.stack([x/PX,(y-271)/167],1)[so]; q=(part==5)&drop; K[q]=[.1,.85]; q=(part==4)&drop; K[q]=[.8,.8]
hd=part==2; J={b[0]:b[2] for b in Z['bones']}
for sd in 'LR':
    a,b=J[f'Bip01_{sd}_Hand'],J[f'Bip01_{sd}_Finger2']; q=hd&((B['P'][:,0]>0)==(sd=='L')); K[q,0]=np.clip(((B['P'][q]-a)@(b-a))/((b-a)@(b-a))*.5,0,1); pn=np.cross(J[f'Bip01_{sd}_Finger4']-J[f'Bip01_{sd}_Finger1'],b-a); pn/=np.linalg.norm(pn); K[q,1]=np.clip(.5+.5*(B['N'][q]@pn)*(1 if sd=='R' else -1),0,1)
# القماش حسب المكان لا الخامة: حتى لا تنفتح درزة الجنب
cloth=np.zeros(len(px)); Y=B['P'][:,1]; q=s&tv; cloth[q]=1-sm(.84,1.12,Y[q]); AX=np.abs(B['P'][:,0]); q=s&~tv; ar=((B['P']-J['Bip01_L_UpperArm'])*[1,1,1])@(lambda v:v/np.linalg.norm(v))(J['Bip01_L_Forearm']-J['Bip01_L_UpperArm']); ar=np.where(B['P'][:,0]>0,ar,((B['P']-J['Bip01_R_UpperArm']))@(lambda v:v/np.linalg.norm(v))(J['Bip01_R_Forearm']-J['Bip01_R_UpperArm'])); cloth[q]=sm(.04,.2,ar[q])*.8; cloth[sh]=1-sm(.57,.82,Y[sh])
# خصر الشورت يدخل تحت القميص، وحافة القميص تبتعد عنه قليلاً
hn=B['N']*[1,0,1]; B['P']=B['P']-hn*(sh*.018*sm(.77,.83,Y))[:,None]+hn*((s&tv)*.009*(1-sm(.88,1.02,Y)))[:,None]
# الحافة تتبع الفخذ حين يرتفع
wt=(s&tv)*.62*(1-sm(.82,1.0,Y)); lx=sm(-.07,.07,B['P'][:,0]); add=np.zeros_like(W0); add[:,GX['thighL']]=lx; add[:,GX['thighR']]=1-lx; W0=W0*(1-wt)[:,None]+add*wt[:,None]
P1,N1=rebind(Z,B['P'],B['N'],W0); print('body',len(P1),len(F),'y',P1[:,1].min().round(3),P1[:,1].max().round(3),{int(t):int((part[F[:,0]]==t).sum()) for t in np.unique(part)})
# ---------- الرؤوس ----------
S=PX; HY1=600.
du=lambda t:1+1.5*np.exp(-((t-408)/200)**2); dv=lambda t:(.75+1.5*np.exp(-((t-255)/150)**2))*(1-.75*sm(430,500,t))
g=np.linspace(0,S,2049); cu=np.r_[0,np.cumsum((du(g)[1:]+du(g)[:-1])/2)]; cu/=cu[-1]; gv=np.linspace(0,HY1,2049); cv=np.r_[0,np.cumsum((dv(gv)[1:]+dv(gv)[:-1])/2)]; cv/=cv[-1]
HW,HH=TW,int(TH*.735); SY=HH+3; SHT=TH-SY   # الوجه فوق، والفم والعين والشعر تحت
RM=(2,SY,int(TW*.17),SHT-2); RE=(int(TW*.17)+6,SY,int(TW*.2),int(TW*.2)); RX=(RE[0]+RE[2]+4,SY,TW-RE[0]-RE[2]-6,SHT-2)
def remap(uv,kind,cc,extra=True):
    """إحداثيات البلاطة، وقائمة رقع الخامة (مصدر، مستطيل مصدر، مستطيل هدف)"""
    p=uv*S; O=np.zeros_like(p); pat=[]; ptype=np.zeros(len(p),int)
    big=np.bincount(cc).argmax()
    for i in np.unique(cc):
        k=cc==i; a,b=p[k].min(0),p[k].max(0); n=k.sum()
        if kind[k][0]==2: ptype[k]=10
        elif i==big: ptype[k]=0; O[k]=np.stack([np.interp(p[k][:,0],g,cu)*HW,np.interp(p[k][:,1],gv,cv)*HH],1)
        elif b[0]<162 and a[1]>505: ptype[k]=9
        elif 60<n<90 and 85<b[0]-a[0]<100 and 85<b[1]-a[1]<100: ptype[k]=8
        else: ptype[k]=11
    for t,(X0,Y0,w,h),src in((9,RM,None),(8,RE,None)):
        k=ptype==t; a,b=(np.array([0,508.]),np.array([162,816.])) if t==9 else (p[k].min(0)-1,p[k].max(0)+1); O[k]=(p[k]-a)/(b-a)*[w,h]+[X0,Y0]; pat.append((1,a,b,(X0,Y0,w,h)))
    k1,k2=ptype==11,ptype==10; X0,Y0,w,h=RX; k1=k1&extra; w1=w if not k2.any() else 0 if not k1.any() else int(w*.4)
    if k1.any() and extra: a,b=p[k1].min(0)-2,p[k1].max(0)+2; O[k1]=(p[k1]-a)/(b-a)*[w1-3,h]+[X0,Y0]; pat.append((1,a,b,(X0,Y0,w1-3,h)))
    if k2.any(): a,b=p[k2].min(0)-1,p[k2].max(0)+1; O[k2]=(p[k2]-a)/(b-a)*[w-w1,h]+[X0+w1,Y0]; pat.append((2,a,b,(X0+w1,Y0,w-w1,h)))
    return O/[TW,TH],pat,ptype
def bake(im,op,pat,tw=TW,fill=None):
    """يرسم بلاطة رأس من صورة 2048"""
    r=tw/TW; w,h=tw,int(TH*r); A_=np.asarray(im).astype(np.float32); n=A_.shape[0]; O=np.zeros((h,w,4),np.float32); O[...,3]=255; yy,xx=np.mgrid[0:h,0:w]+.5; yy/=r; xx/=r
    sx=np.interp(xx/HW,cu,g)/S*n; sy=np.minimum(np.interp(np.minimum(yy/HH,1),cv,gv),466)/S*n
    for ch in range(3): O[...,ch]=map_coordinates(gaussian_filter(A_[...,ch],.8 if tw==TW else 1.6),[sy-.5,sx-.5],order=1,mode='nearest')
    for src,a,b,(X0,Y0,pw,ph) in pat:
        s_=im if src==1 else op
        if s_ is None: raise SystemExit('خامة شفافية ناقصة')
        q=s_.crop(tuple(int(round(v/S*s_.size[0])) for v in(a[0],a[1],b[0],b[1]))).resize((max(1,int(round(pw*r))),max(1,int(round(ph*r)))),Image.LANCZOS); q=np.asarray(q.convert('RGBA')).astype(np.float32); y0,x0=int(round(Y0*r)),int(round(X0*r)); t=O[y0:y0+q.shape[0],x0:x0+q.shape[1]]; t[:]=q[:t.shape[0],:t.shape[1]]
    return O
def uvsample(M,uv,F,vals,q):
    """قيمة سطح المجسم عند إحداثي خامة: أقرب مثلث في مستوى الخامة"""
    T=uv[F]; ce=T.mean(1); _,I=ss.cKDTree(ce).query(q,k=12); best=np.full(len(q),9.); R=np.zeros((len(q),vals.shape[1]))
    for j in range(12):
        t=T[I[:,j]]; a,b,c_=t[:,0],t[:,1],t[:,2]; d=(b[:,0]-a[:,0])*(c_[:,1]-a[:,1])-(c_[:,0]-a[:,0])*(b[:,1]-a[:,1]); d=np.where(np.abs(d)<1e-12,1e-12,d); v=((q[:,0]-a[:,0])*(c_[:,1]-a[:,1])-(c_[:,0]-a[:,0])*(q[:,1]-a[:,1]))/d; w=((b[:,0]-a[:,0])*(q[:,1]-a[:,1])-(q[:,0]-a[:,0])*(b[:,1]-a[:,1]))/d; bc=np.stack([1-v-w,v,w],1); e=np.maximum(-bc.min(1),0); up=e<best-1e-6; bc=np.clip(bc,0,1); bc/=bc.sum(1,keepdims=True); r=(vals[F[I[:,j]]]*bc[...,None]).sum(1); R[up]=r[up]; best[up]=e[up]
    return R,best
face=lambda uv:1-np.clip((np.hypot((uv[:,0]*S-408)/215,(uv[:,1]*S-265)/200)-.75)/.35,0,1)
AT=np.zeros((NY*TH,NX*TW,4),np.float32); NT=np.zeros((NY*TH//2,NX*TW//2,3),np.float32); HM=[]; INFO=[]; LMK=None
nm=lambda f:f.split('/')[-1]; cache={}; BO={}
def get(f):
    if f not in cache: z=load(f'{RAW}/{nm(f)}.raw'); cache[f]=mesh(z,[1,2]); BO[f]=dict(bones=z['bones'])
    return cache[f]
for h,(f,reg,o) in enumerate(HEADS):
    M={k:v.copy() for k,v in get(f).items()}; key=np.unique(np.round(np.c_[M['P'],M['uv'],M['kind']]*1e4).astype(int),axis=0,return_inverse=True)[1].ravel(); cc=comps(key[M['F']],key.max()+1)[key]
    U,pat,pt=remap(M['uv'],M['kind'],cc,bool(o.get('extra'))); keep=(pt<10)|(pt==10)|((pt==11)&bool(o.get('extra')))
    im,no,sp_,op=tga(f,'head','color'),tga(f,'head','normal'),tga(f,'head','specular'),tga(f,'opacity','color')
    if 'mix' in o:
        f2,wg,wc=o['mix']; M2=get(f2); q=pt==0; k2=remap(M2['uv'],M2['kind'],comps(np.unique(np.round(np.c_[M2['P'],M2['uv'],M2['kind']]*1e4).astype(int),axis=0,return_inverse=True)[1].ravel()[M2['F']],len(M2['P'])*2)[np.unique(np.round(np.c_[M2['P'],M2['uv'],M2['kind']]*1e4).astype(int),axis=0,return_inverse=True)[1].ravel()])[2]==0
        F2=M2['F'][k2[M2['F']].all(1)]; V,e=uvsample(M2,M2['uv'],F2,M2['P'],M['uv']); w=(face(M['uv'])*wg*(e<.02))[:,None]*q[:,None]; d=(V-M['P'])*w; M['P']+=d
        # العينان والأسنان تتبع الوجه القريب منها
        i=np.where(q&(w[:,0]>.05))[0]; t=ss.cKDTree(get(f)['P'][i]); r=np.isin(pt,(8,9)); t2=ss.cKDTree(get(f)['P'][q]); r2=pt>=10; j2=t2.query(get(f)['P'][r2],k=12)[1]; M['P'][r2]+=d[q][j2].mean(1); dd,j=t.query(get(f)['P'][r],k=16); M['P'][r]+=d[i][j].mean(1)
        yy,xx=np.mgrid[0:2048,0:2048]/2048+1/4096; m_=face(np.stack([xx.ravel(),yy.ravel()],1)).reshape(2048,2048)[...,None]; i2=np.asarray(tga(f2,'head','color')).astype(float); i1=np.asarray(im).astype(float)
        fm=m_[...,0]>.9; i2=i2*(i1[fm].mean(0)/i2[fm].mean(0)); im=Image.fromarray(np.clip(i1*(1-m_*wc)+i2*m_*wc,0,255).astype('u1')); no=Image.fromarray(np.clip(np.asarray(no)*(1-m_*wg)+np.asarray(tga(f2,'head','normal'))*m_*wg,0,255).astype('u1'))
    ia=np.asarray(im)[...,:3].astype(float); s2=2048/PX; ck=np.r_[ia[int(255*s2):int(290*s2),int(320*s2):int(360*s2)].reshape(-1,3),ia[int(255*s2):int(290*s2),int(455*s2):int(495*s2)].reshape(-1,3)]; skin=np.median(ck,0); hr=np.median(ia[int(60*s2):int(130*s2),int(120*s2):int(200*s2)].reshape(-1,3),0)
    ox,oy=h%NX*TW,h//NX*TH; AT[oy:oy+TH,ox:ox+TW]=bake(im,op,pat); sp_=np.asarray(sp_.convert('L')); nn=np.asarray(no).copy(); nn[...,2]=sp_; NT[oy//2:oy//2+TH//2,ox//2:ox//2+TW//2]=bake(Image.fromarray(nn),None,[p for p in pat if p[0]==1],TW//2)[...,:3]
    q=pt==10
    if q.any(): hc=np.array([0,1.70,-.01]); v=M['P'][q]-hc; v/=np.linalg.norm(v,axis=1,keepdims=True); n_=M['N'][q]; n_=np.where((n_*v).sum(1,keepdims=True)<0,-n_,n_)*.25+v*.75; M['N'][q]=n_/np.linalg.norm(n_,axis=1,keepdims=True)   # إضاءة الشعر كالكرة
    Zh=BO[f]; Wh=weights(Zh,M['si'],M['sw']); PP,NN,XX=rebind(Zh,M['P'],M['N'],Wh,M['X'])
    # الرقبة تحت الياقة: تُسحب للداخل كي لا تخرج من القميص
    q=PP[:,1]<1.452; t=np.clip((1.452-PP[:,1])/.05,0,1); PP[:,0]*=1-.10*t; PP[:,2]=(PP[:,2]-.02)*(1-.10*t)+.02; PP[:,1]-=.006*t
    Fk=M['F'][keep[M['F']].all(1)]; Fk=Fk[(PP[Fk][:,:,1]>1.36).any(1)]; HM.append(dict(uv=M['uv'],kind=M['kind'],img=[i and i.resize((1024,1024),Image.LANCZOS) for i in (im,no.convert('RGB'),Image.fromarray(sp_),op)] if os.environ.get('LIB_PKL') else None,P=PP,N=NN,X=XX,U=U,pt=np.where(pt==11,10,pt),W=Wh,F=Fk)); INFO.append(dict(n=nm(f)+('+'+nm(o['mix'][0]) if 'mix' in o else ''),reg=reg,skin=skin.round().astype(int).tolist(),hair=hr.round().astype(int).tolist())); print(h,INFO[-1],len(np.unique(Fk)),len(Fk),'top',PP[np.unique(Fk),1].max().round(3))
im=Image.fromarray(np.clip(AT,0,255).astype('u1'),'RGBA'); im.save(OUT+'/heads.webp',quality=82,method=6,alpha_quality=80); Image.fromarray(np.clip(NT,0,255).astype('u1')).save(OUT+'/heads_n.webp',quality=86,method=6)
# ---------- خامات الجسم ----------
R=1024; k=R/PX; c3=np.asarray(tga(BF,'body','color',R)).astype(float); n3=np.asarray(tga(BF,'body','normal',R)).astype(float); s3=np.asarray(tga(BF,'body','specular',R).convert('L')).astype(float); S2=P+'Sports_Male_02'; c2=np.asarray(tga(S2,'body','color',R)).astype(float).mean(2); n2=np.asarray(tga(S2,'body','normal',R)).astype(float); s22=np.asarray(tga(S2,'body','specular',R).convert('L')).astype(float)
lab=Image.new('L',(R,R),0); dr=ImageDraw.Draw(lab)
for tri in F:
    t=int(part[tri[0]]); pts=[tuple(v) for v in (px[tri]*k)]; v=0 if drop[tri[0]] and t in(4,5) else t; dr.polygon(pts,fill=v,outline=v)
lab=np.asarray(lab.filter(ImageFilter.MaxFilter(9))); D=np.full((R,R,3),128.); sk=np.isin(lab,(1,2,3)); mean=np.median(c3[sk],0); blur=lambda a,s:gaussian_filter(a,(s,s,0)); sr=c3/mean; sr=sr*.35+sr.mean(2,keepdims=True)*.65; D[sk]=np.clip(sr*128,0,255)[sk]
gx=-(n3[...,0]-128)/np.maximum(n3[...,2]-128,40); gy=(n3[...,1]-128)/np.maximum(n3[...,2]-128,40); fx,fy=np.meshgrid(np.fft.fftfreq(R),np.fft.fftfreq(R)); dn=(2j*np.pi)*(fx**2+fy**2)*(2j*np.pi); dn[0,0]=1; HT=np.real(np.fft.ifft2((2j*np.pi)*(fx*np.fft.fft2(gx)+fy*np.fft.fft2(gy))/dn)); cav=HT-gaussian_filter(HT,14); cl=np.isin(lab,(4,5,6)); D[cl]=np.clip(128*(1+np.clip(cav*.035,-.32,.14)),0,255)[cl][:,None]
bt=lab==7; L2=c2.copy(); big=gaussian_filter(np.where(L2>150,L2,0),9)/np.maximum(gaussian_filter((L2>150).astype(float),9),.05); by,bx=np.mgrid[0:R,0:R]/k; fl_=lambda x0,x1,y0,y1:(np.minimum(bx,PX-bx)>x0)&(np.minimum(bx,PX-bx)<x1)&(by>y0)&(by<y1); mk=fl_(170,222,752,790)|fl_(252,285,750,792); L2=np.where(mk&(L2<170),big,L2); D[bt]=np.clip(L2*.62,0,255)[bt][:,None]
for ch in range(3): n3[...,ch]=np.where(bt,n2[...,ch],n3[...,ch])
sp3=np.where(bt,s22,s3); n3[...,2]=np.where(cl,np.minimum(sp3,26),sp3); Image.fromarray(D.astype('u1')).save(OUT+'/body.webp',quality=84,method=6); Image.fromarray(np.clip(n3,0,255).astype('u1')).save(OUT+'/body_n.webp',quality=86,method=6)
# قناع حواف القميص: الياقة والدرزات والكمّان، من الحواف البرتقالية في الأصل
o3=np.asarray(tga(BF,'body','color')).astype(float); tr=((o3[...,0]>90)&(o3[...,1]<o3[...,0]*.45)&(o3[...,2]<o3[...,0]*.35)).astype(float); mw,mh=1024,410; mx,my=(np.arange(mw)+.5)/mw,(np.arange(mh)+.5)/mh; mx,my=np.meshgrid(mx,my); sx=np.where(mx<.37,540-(mx-.01)/.34*255,np.where(mx<.725,268+(mx-.385)/.33*279,330-my*112)); sy=np.where(mx<.37,388-my*348,np.where(mx<.725,388+np.interp(my,KV,KF)*330,250+np.clip((mx-.735)/.22,0,1)*245)); T_=map_coordinates(gaussian_filter(tr,1.2),[sy/PX*2048,sx/PX*2048],order=1,mode='nearest'); T_=np.where(mx<.725,T_*(my<np.where(np.abs(mx-.55)<.12,.2,.62)),T_); T_=np.where(mx<.725,T_,np.where(my<.34,T_,my>.95)); T_=sm(.3,.6,T_)*255; Image.fromarray(np.stack([T_*0+219,T_,T_*0],2).astype('u1')).save(OUT+'/shirt.webp',lossless=True)
# ---------- إظلال ومستويات ----------
import trimesh
def ao(P,N,V,F,n=72,d=.35):
    m=trimesh.Trimesh(V,F,process=False); r=trimesh.ray.ray_pyembree.RayMeshIntersector(m); rg=np.random.default_rng(1); O=np.zeros(len(P)); s_=rg.normal(size=(n,3)); s_/=np.linalg.norm(s_,axis=1,keepdims=True)
    for q in s_: v=N+q*.98; v/=np.linalg.norm(v,axis=1,keepdims=True); O+=~r.intersects_any(P+N*.0025,v)
    return O/n
h7=HM[7]; AV=np.r_[P1,h7['P']]; AF=np.r_[F,h7['F']+len(P1)]; bao=ao(P1,N1,AV,AF)
def simp(L):
    J=[dict(p=np.round(P_,5).ravel().tolist(),i=F_.ravel().tolist(),t=t) for P_,F_,t in L]; d=tempfile.mkdtemp(); json.dump(J,open(d+'/i','w')); subprocess.run(['node',os.path.join(os.path.dirname(os.path.abspath(__file__)),'simplify.mjs'),d+'/i',d+'/o'],check=True); return [[np.array(x).reshape(-1,3) for x in m] for m in json.load(open(d+'/o'))]
bf=F[~drop[F[:,0]]]; hf=[m['F'][(m['pt'][m['F'][:,0]]!=9)] for m in HM]; LO=simp([(P1,bf,[2600,1250])]+[(m['P'],q,[1250,480]) for m,q in zip(HM,hf)])
print('LOD body',[len(F)]+[len(x) for x in LO[0]],'heads',[len(m['F']) for m in HM][:4],[[len(x) for x in l] for l in LO[1:5]])
# ---------- الكتابة ----------
SC=1.2
def verts(P,N,U,W,part,ao,U2=None,cl=None,mid=None):
    o=np.argsort(-W,1)[:,:4]; w=np.take_along_axis(W,o,1); w/=w.sum(1,keepdims=True); wi=np.round(w*255).astype(int); wi[:,0]+=255-wi.sum(1); n=len(P)
    b=np.zeros(n,dtype=[('p','<i2',3),('part','<u2'),('n','i1',3),('ao','u1'),('uv','<u2',2),('i','u1',4),('w','u1',4),('u2','<u2',2),('m','<u2'),('c','<u2')]); q=lambda a:np.round(np.clip(a,0,1)*65535)
    b['p']=np.round(np.clip(P/SC,-2,2)*16383); b['part']=part; b['n']=np.round(N*127); b['ao']=np.round(np.clip(ao,0,1)*255); b['uv']=q(U); b['i']=o; b['w']=wi; b['u2']=q(U2 if U2 is not None else U*0); b['c']=q(cl if cl is not None else np.zeros(n)); b['m']=mid if mid is not None else 0; return b
hdr=dict(rig=H['rig'],bind=H['bind'],scale=SC,meshes=[],heads=INFO,atlas=[NX,NY,TW,TH],eye=[RE[0]/TW,RE[1]/TH,RE[2]/TW,RE[3]/TH]); blob=[]; off=0
def put(b):
    global off; b=b+b'\0'*(-len(b)%4); blob.append(b); o=off; off+=len(b); return o
def add(n,V,Fs):
    u=np.unique(np.concatenate([f.ravel() for f in Fs])); m=np.full(len(V),-1); m[u]=np.arange(len(u)); hdr['meshes'].append(dict(n=n,v=put(V[u].tobytes()),nv=len(u),i=put(b''.join(m[f].astype('<u2').tobytes() for f in Fs)),ni=[int(f.size) for f in Fs])); return u
add('body',verts(P1,N1,K,W0,part,bao,B['uv'],cloth),[F,*LO[0]])
# مجسم الظل: جسم ورأس خفيفان معاً
SH=simp([(P1,bf,[760]),(h7['P'],hf[7],[300])]); lp=np.r_[P1-N1*.006,h7['P']-h7['N']*.012]; add('low',verts(lp,np.r_[N1,h7['N']],np.zeros((len(lp),2)),np.r_[W0,h7['W']],np.r_[part,h7['pt']],np.ones(len(lp))),[np.r_[SH[0][0],SH[1][0]+len(P1)]])
EN=list(EXP); allX=np.stack([np.abs(m['X']).max((0,2)) for m in HM]).max(0); MR=[]; mx_=0
for h,m in enumerate(HM):
    mv=np.where(np.abs(m['X']).max((1,2))>4e-4)[0]; k_=np.round(m['P'][mv]*1e4).astype(int); q=np.round(m['X'][mv]/allX[None,:,None]*127).astype('i1'); _,fi,iv=np.unique(np.c_[k_,q.reshape(len(q),-1)],axis=0,return_index=True,return_inverse=True); mid=np.zeros(len(m['P']),int); mid[mv]=iv.ravel()+1; MR.append(q[fi]); mx_=max(mx_,len(fi)); a=ao(m['P'],m['N'],np.r_[P1,m['P']],np.r_[F,m['F']+len(P1)],48,.3); a=np.where(np.isin(m['pt'],(8,)),np.maximum(a,.75),np.where(m['pt']==9,1,a)); m['ao']=a
    ox,oy=h%NX,h//NX; add(f'head{h}',verts(m['P'],m['N'],(m['U']+[ox,oy])/[NX,NY],m['W'],m['pt'],a,None,None,mid),[m['F'],*LO[h+1]])
hdr['morph']=dict(t=EN,s=[float(v) for v in allX.round(5)],w=mx_,n=[len(q) for q in MR],v=put(b''.join(q.tobytes() for q in MR))); print('morph',mx_,sum(len(q) for q in MR)*24)
j=json.dumps(hdr,separators=(',',':')).encode(); j+=b' '*(-len(j)%4); open(OUT+'/human.bin','wb').write(struct.pack('<I',len(j))+j+b''.join(blob))
for f in('human.bin','heads.webp','heads_n.webp','body.webp','body_n.webp','shirt.webp'): print(f,os.path.getsize(f'{OUT}/{f}')//1024,'KB')

# للمكتبة المستقلة (library.py): الأجزاء بعد التحويل، قبل الضغط
if os.environ.get('LIB_PKL'):
    import pickle; pickle.dump(dict(P=P1,N=N1,F=F,drop=drop,LO=LO,W=W0,K=K,uv=B['uv'],part=part,lab=lab,HM=[{k:m[k] for k in('P','N','X','U','uv','pt','kind','W','F','img')} for m in HM],heads=INFO,EN=EN),open(os.environ['LIB_PKL'],'wb'))
