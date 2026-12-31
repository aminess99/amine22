import numpy as np,sys,scipy.sparse as sp
from scipy.sparse.linalg import spsolve
from scipy.spatial.transform import Rotation as R
from scipy.ndimage import gaussian_filter1d as gf
KP=[11,12,13,14,15,16,23,24,25,26,27,28,31,32,0,19,20];NJ=len(KP);n={k:i for i,k in enumerate(KP)}
z=np.load('../bl/rig.npz');N=[str(x) for x in z['names']];H=z['head'];L=lambda a,b:np.linalg.norm(H[N.index(a)]-H[N.index(b)])
BL=[(11,13,L('armL','foreL')),(12,14,L('armL','foreL')),(13,15,L('foreL','handL')),(14,16,L('foreL','handL')),(23,25,L('thighL','shinL')),(24,26,L('thighL','shinL')),(25,27,L('shinL','footL')),(26,28,L('shinL','footL')),(27,31,L('footL','toeL')*1.25),(28,32,L('footL','toeL')*1.25),(11,12,L('armL','armR')),(23,24,L('thighL','thighR')*1.1),(15,19,.10),(16,20,.10)]
TOR=np.linalg.norm((H[N.index('armL')]+H[N.index('armR')])/2-(H[N.index('thighL')]+H[N.index('thighR')])/2)
g=np.load('fg_pose.npz');b=np.load('ff_pose.npz');T=np.arange(1,59);nT=len(T)
Pg=g['P'][:,KP].copy();wg=np.full((nT,NJ),1.)*np.clip(Pg[...,3],.15,1);vis=lambda u:u
from ann import *
def merge(P,w,fr,D,wd,f0):
    C=curves(D,wd)
    for i,f in enumerate(fr):
        if f<f0:continue
        w[i]=0
        for j,(k,c) in C.items():
            if j in n and c is not None and k[0]<=f<=k[-1]+1 and np.abs(k-f).min()<=4:P[i,n[j],:2]=c(min(f,k[-1]));w[i,n[j]]=1
merge(Pg,wg,T,FG,500,28)
Pb=b['P'][:,KP].copy();wb=np.clip(Pb[...,3],.15,1);merge(Pb,wb,np.arange(41,97),FF,240,70)
# الذراعان خلف الجسم بعد السقوط
def fitcam(X,P,w):
    # إسقاط ضعيف المنظور: أفضل دوران ومقياس
    return None
def proj(Rv,X):return X@Rv[:2].T
def load_ff(a,c=62.5):
    a1,a2=a[:2];t=np.where(T<20.5,c+a1*(T-20.5),c+a2*(T-20.5));ok=(t>=41)&(t<=96);i=np.clip(t-41,0,54.999);i0=i.astype(int);u=(i-i0)[:,None,None];return Pb[i0]*(1-u)+Pb[i0+1]*u,np.minimum(wb[i0],wb[i0+1])*ok[:,None]
lv=np.load('live_pose.npz');Pl=lv['P'][:,KP].copy();wl=np.clip(Pl[...,3],.15,1)*1.
SW=[1,0,3,2,5,4,7,6,9,8,11,10,13,12,14,16,15]
for f in(15,16,21,23,24,26,27,28):Pl[f-5]=Pl[f-5][SW];wl[f-5]=wl[f-5][SW]
for f in(14,15,16,22,25):wl[f-5]=0
wl[:,n[0]]=0
def load_live(k,c=17.7):
    t=c+(T-20.5)/k;ok=(t>=8)&(t<=28);i=np.clip(t-5,0,22.999);i0=i.astype(int);u=(i-i0)[:,None,None];w0,w1=wl[i0],wl[i0+1];return Pl[i0]*(1-u)+Pl[i0+1]*u,np.where((u[:,:,0]<.02),w0,np.minimum(w0,w1))*ok[:,None]*.8
def solve(a,it=40,verb=False):
    Pf,wf=load_ff(a);V=[(Pg,wg),(Pf,wf),load_live(a[2],a[3])]
    pt=R.from_euler('x',-4,degrees=True).as_matrix();Rv=[np.diag([1.,1,1])@pt,None]  # إطار: x يمين الصورة، y أسفل، z عمق
    X=np.zeros((nT,NJ,3));W=g['W'][:,KP];X[:]=(W-W[:,[n[23]]]*.5-W[:,[n[24]]]*.5)@Rv[0]
    r,_=R.align_vectors((b['W'][5:22][:,KP][:,:14]-b['W'][5:22][:,KP][:,:14].mean(1,keepdims=True)).reshape(-1,3),(lambda q:(q-q.mean(1,keepdims=True)).reshape(-1,3))(X[np.clip(np.round((np.arange(46,63)-62.5)/a[0]+19.5).astype(int),0,57)][:,:14]));Rv[1]=r.as_matrix()
    ex=np.array([[-1.,0,0]])  # الكاميرا المباشرة أمامه
    r3,_=R.align_vectors((lambda q:(q-q.mean(1,keepdims=True)).reshape(-1,3))(lv['W'][3:8][:,KP][:,:14]),(lambda q:(q-q.mean(1,keepdims=True)).reshape(-1,3))(X[[0,1,2,4,6]][:,:14]));Rv.append(r3.as_matrix())
    s=[None]*3
    for v,(P,w) in enumerate(V):
        d=np.linalg.norm(P[:,n[11],:2]+P[:,n[12],:2]-P[:,n[23],:2]-P[:,n[24],:2],axis=1)/2;s[v]=gf(np.clip(d/TOR,50 if v==0 else 40 if v==1 else 20,400),8)
    ix=lambda t,j,k:(t*NJ+j)*3+k
    for q in range(it):
        # المقياس والدوران
        for v,(P,w) in enumerate(V):
            Y=proj(Rv[v],X);ww=w[...,None]*1.
            my=(Y*ww).sum(1)/np.maximum(ww.sum(1),1e-6);mp=(P[...,:2]*ww).sum(1)/np.maximum(ww.sum(1),1e-6)
            A=(Y-my[:,None]);B=(P[...,:2]-mp[:,None]);num=(A*B*ww).sum((1,2));den=(A*A*ww).sum((1,2));k=np.where(den>1e-6,num,0);k2=den;s[v]=gf(k,6)/np.maximum(gf(k2,6),1e-9);s[v]=np.maximum(s[v],20)
        if q>6:
            from scipy.optimize import least_squares
            for vv in(1,2):
             Pf_,wf_=V[vv]
             def f(e):
                M=R.from_rotvec(e[:3]).as_matrix()@Rv[vv];Y=proj(M,X);w=wf_[...,None];A=Y-(Y*w).sum(1,keepdims=True)/np.maximum(w.sum(1,keepdims=True),1e-6);B=Pf_[...,:2]/s[vv][:,None,None];B=B-(B*w).sum(1,keepdims=True)/np.maximum(w.sum(1,keepdims=True),1e-6);return ((A-B)*np.sqrt(w)).ravel()
             e=least_squares(f,np.zeros(3),loss='soft_l1',f_scale=.05,max_nfev=8).x;Rv[vv]=R.from_rotvec(e).as_matrix()@Rv[vv]
        I_,J_,D_,r_=[],[],[],[];m=0
        def add(i,j,d,rr):
            nonlocal m;I_.append(i+m);J_.append(j);D_.append(d);r_.append(rr);m+=len(rr)
        err=[]
        for v,(P,w) in enumerate(V):
            Y=proj(Rv[v],X);B=P[...,:2]/s[v][:,None,None];ww=w[...,None];mu=((B-Y)*ww).sum(1,keepdims=True)/np.maximum(ww.sum(1,keepdims=True),1e-6);e=Y+mu-B;d=np.linalg.norm(e,axis=2);err.append((d*(w>0)).sum()/(w>0).sum());rb=1/np.sqrt(1+(d/.07)**2);W_=np.sqrt(w*rb)*(1 if v==0 else .9)*10
            tt,jj=np.meshgrid(range(nT),range(NJ),indexing='ij')
            for c in(0,1):
                row=(tt*NJ+jj).ravel();
                add(np.concatenate([row]*3),np.concatenate([ix(tt,jj,k).ravel() for k in range(3)]),np.concatenate([(W_*Rv[v][c,k]).ravel() for k in range(3)]),((B-mu)[...,c]*W_).ravel())
        for A,Bb,l in BL:
            i,j=n[A],n[Bb];d=X[:,j]-X[:,i];ln=np.linalg.norm(d,axis=1,keepdims=True);u=d/np.maximum(ln,1e-6);wt=14.
            for c in range(3):add(np.concatenate([np.arange(nT)]*2),np.concatenate([ix(np.arange(nT),j,c),ix(np.arange(nT),i,c)]),np.concatenate([np.full(nT,wt),np.full(nT,-wt)]),wt*l*u[:,c])
        # طول الجذع
        c4=[(n[11],.5),(n[12],.5),(n[23],-.5),(n[24],-.5)];d=sum(X[:,j]*k for j,k in c4);u=d/np.linalg.norm(d,axis=1,keepdims=True)
        for c in range(3):add(np.concatenate([np.arange(nT)]*4),np.concatenate([ix(np.arange(nT),j,c) for j,_ in c4]),np.concatenate([np.full(nT,14.*k) for _,k in c4]),14*TOR*u[:,c])
        # سلاسة
        for j in range(NJ):
            wt=9. if j in(4,5,10,11,12,13,15,16) else 14.
            for c in range(3):
                t=np.arange(1,nT-1);add(np.concatenate([t-1]*3),np.concatenate([ix(t-1,j,c),ix(t,j,c),ix(t+1,j,c)]),np.concatenate([np.full(len(t),wt),np.full(len(t),-2*wt),np.full(len(t),wt)]),np.zeros(len(t)))
        # العمق من النموذج (ضعيف) ومنتصف الحوض عند الصفر
        W0=((W-W[:,[n[23]]]*.5-W[:,[n[24]]]*.5)@Rv[0]);wt=1.2*np.where(np.arange(nT)<27,1,.0)[:,None]*np.ones(NJ)
        for c in(2,):add((tt*NJ+jj).ravel(),ix(tt,jj,c).ravel(),wt.ravel(),(W0[...,c]*wt).ravel())
        for c in range(3):add(np.concatenate([np.arange(nT)]*2),np.concatenate([ix(np.arange(nT),n[23],c),ix(np.arange(nT),n[24],c)]),np.full(2*nT,10.),np.zeros(nT))
        A=sp.csr_matrix((np.concatenate(D_),(np.concatenate(I_),np.concatenate(J_))),shape=(m,nT*NJ*3));rh=np.concatenate(r_);X1=spsolve((A.T@A+1e-3*sp.eye(A.shape[1])).tocsc(),A.T@rh+1e-3*X.ravel()).reshape(X.shape);X=X+(X1-X)*.8
    return X,Rv,s,err
if __name__=='__main__':
    best=None
    for a in[(1.,1.2,k,c) for k in(2.7,3.,3.3,3.6) for c in(17.4,17.8,18.2)]:
        o=solve(a,18);print(a,'خطأ سم',np.round(np.array(o[3])*100,1),flush=True)
        if best is None or sum(o[3])<sum(best[1][3]):best=(a,o)
    a,o=best;o=solve(a,50);print('best',a,np.round(np.array(o[3])*100,1));np.savez('fit3.npz',X=o[0],Rg=o[1][0],Rf=o[1][1],Rl=o[1][2],a=np.array(a))
