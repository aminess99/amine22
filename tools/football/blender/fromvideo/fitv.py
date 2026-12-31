import sys,numpy as np,scipy.sparse as sp
sys.argv=[sys.argv[0]]+sys.argv[1:]
import fit3 as F
from fit3 import KP,NJ,n,BL,TOR,R,gf,spsolve
from ann import curves
from ann2 import A as AN_
def load(c):
    q=np.load(c+'_pose.npz');f=q['f'];P=q['P'][:,KP].copy();W=q['W'][:,KP].copy();w=np.clip(P[...,3],.15,1);wz=np.ones(len(f))
    if c in AN_:
        win,D,f0,mode=AN_[c];C=curves(D,win);k1=max(D)
        for i,x in enumerate(f):
            if x<f0 or x>k1:continue
            js=list(C) if mode=='all' else [25,27,31]
            if mode=='all':w[i]=0;wz[i]=.0
            else:w[i,n[31]]=0
            for j in js:
                if j in C and C[j][1] is not None and C[j][0][0]<=x<=C[j][0][-1]:P[i,n[j],:2]=C[j][1](x);w[i,n[j]]=1
    if c=='vb': # الذراع اليسرى تحت الجسم بعد السقوط، واليمنى مختفية
        m=(f>=57);w[np.ix_(m,[n[14],n[16],n[20]])]*=.05
        m=(f<=36);w[np.ix_(m,[n[13],n[15],n[19]])]*=.4
    return f,P,w,W,wz
def solve(c,pitch=0,it=45,zw=3.):
    f,P,w,W,wz=load(c);nT=len(f);pt=R.from_euler('x',pitch,degrees=True).as_matrix();Rv=pt
    W0=(W-W[:,[n[23]]]*.5-W[:,[n[24]]]*.5);X=W0@Rv;ix=lambda t,j,k:(t*NJ+j)*3+k;tt,jj=np.meshgrid(range(nT),range(NJ),indexing='ij')
    for q in range(it):
        Y=X@Rv[:2].T;ww=w[...,None];my=(Y*ww).sum(1)/ww.sum(1);mp=(P[...,:2]*ww).sum(1)/ww.sum(1);a=Y-my[:,None];b=P[...,:2]-mp[:,None];s=np.maximum(gf((a*b*ww).sum((1,2)),5)/gf((a*a*ww).sum((1,2)),5),30)
        # طول الأطراف المرئي لا يتجاوز الحقيقي: مقياس أدنى
        for A,Bb,l in BL[2:8]+BL[:2]:
            d=np.linalg.norm(P[:,n[A],:2]-P[:,n[Bb],:2],axis=1)/l;m=(w[:,n[A]]>.7)&(w[:,n[Bb]]>.7);s=np.where(m,np.maximum(s,gf(d,3)*.93),s)
        s=gf(s,3)
        I_,J_,D_,r_=[],[],[],[];m=0
        def add(i,j,d,rr):
            nonlocal m;I_.append(i+m);J_.append(j);D_.append(d);r_.append(rr);m+=len(rr)
        B=P[...,:2]/s[:,None,None];mu=((B-Y)*ww).sum(1,keepdims=True)/ww.sum(1,keepdims=True);e=Y+mu-B;dd=np.linalg.norm(e,axis=2);rb=1/np.sqrt(1+(dd/.08)**2);W_=np.sqrt(w*rb)*10;err=(dd*w).sum()/w.sum()
        for k in(0,1):add(np.concatenate([(tt*NJ+jj).ravel()]*3),np.concatenate([ix(tt,jj,z).ravel() for z in range(3)]),np.concatenate([(W_*Rv[k,z]).ravel() for z in range(3)]),((B-mu)[...,k]*W_).ravel())
        t=np.arange(nT)
        for A,Bb,l in BL:
            i,j=n[A],n[Bb];d=X[:,j]-X[:,i];u=d/np.maximum(np.linalg.norm(d,axis=1,keepdims=True),1e-6)
            for k in range(3):add(np.concatenate([t]*2),np.concatenate([ix(t,j,k),ix(t,i,k)]),np.concatenate([np.full(nT,14.),np.full(nT,-14.)]),14.*l*u[:,k])
        c4=[(n[11],.5),(n[12],.5),(n[23],-.5),(n[24],-.5)];d=sum(X[:,j]*k for j,k in c4);u=d/np.linalg.norm(d,axis=1,keepdims=True)
        for k in range(3):add(np.concatenate([t]*4),np.concatenate([ix(t,j,k) for j,_ in c4]),np.concatenate([np.full(nT,14.*v) for _,v in c4]),14*TOR*u[:,k])
        for j in range(NJ):
            wt=10. if j in(4,5,10,11,12,13,15,16) else 16.
            for k in range(3):
                h=np.arange(1,nT-1);add(np.concatenate([h-1]*3),np.concatenate([ix(h-1,j,k),ix(h,j,k),ix(h+1,j,k)]),np.concatenate([np.full(len(h),wt),np.full(len(h),-2*wt),np.full(len(h),wt)]),np.zeros(len(h)))
        # العمق: من تقدير النموذج في إطار الكاميرا
        wd=(zw*(1 if q<20 else .6)*wz[:,None]*np.clip(w,0,1));zc=W0[...,2]
        add(np.concatenate([(tt*NJ+jj).ravel()]*3),np.concatenate([ix(tt,jj,z).ravel() for z in range(3)]),np.concatenate([(wd*Rv[2,z]).ravel() for z in range(3)]),(zc*wd).ravel())
        for k in range(3):add(np.concatenate([t]*2),np.concatenate([ix(t,n[23],k),ix(t,n[24],k)]),np.full(2*nT,10.),np.zeros(nT))
        M=sp.csr_matrix((np.concatenate(D_),(np.concatenate(I_),np.concatenate(J_))),shape=(m,nT*NJ*3));rh=np.concatenate(r_);X=X+(spsolve((M.T@M+1e-3*sp.eye(M.shape[1])).tocsc(),M.T@rh+1e-3*X.ravel()).reshape(X.shape)-X)*.8
    np.savez(c+'_fit.npz',X=X,R=Rv,f=f,s=s,off=mp-my*s[:,None]);print(c,'خطأ سم',round(err*100,1),'مقياس',s[[0,nT//2,-1]].round());return X,Rv,f
if __name__=='__main__':
    for c,p in(('va',-3),('vb',-3),('vc',2),('vd',-3),('ve',-2)):solve(c,p)
    q=np.load('vc_fit.npz');P=np.load('vc_pose.npz')['P'];f=q['f'];y=-(P[:,23,1]+P[:,24,1])/2/q['s'].mean();m=(f>=77)&(f<=103);c=np.polyfit(f[m],y[m],2);print('vc سرعة الإبطاء من الجاذبية',np.sqrt(9.81/2/-c[0])/30 if c[0]<0 else c)
