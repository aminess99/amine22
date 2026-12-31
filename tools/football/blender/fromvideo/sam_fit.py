import sys,os,numpy as np
from scipy.ndimage import gaussian_filter1d as gf,median_filter
from scipy.spatial.transform import Rotation as R
I=[5,6,7,8,62,41,9,10,11,12,13,14,15,18,0,49,28];G='/tmp/work/gkv/'
def get(c,drop=()):
    D=[np.load(f'{c}_{p}.npz') for p in(0,1,2) if os.path.exists(f'{c}_{p}.npz')];f=np.concatenate([d['f'] for d in D]);o=np.argsort(f);f=f[o];X=np.concatenate([d['p3'] for d in D])[o][:,I];ct=np.concatenate([d['ct'] for d in D])[o];X=X-(X[:,[6]]+X[:,[7]])/2
    for i in range(len(f)):
        v=ct[i]/np.linalg.norm(ct[i]);a=np.cross(v,[0,0,1.]);n=np.linalg.norm(a)
        if n>1e-6:X[i]=R.from_rotvec(a/n*np.arcsin(n)).apply(X[i])
    k=~np.isin(f,drop);return f[k],X[k]
def smooth(X,s):return gf(median_filter(X,size=(3,1,1),mode='nearest'),s,axis=0,mode='nearest')
DROP={'ve':(47,)}
if __name__=='__main__':
  for c in sys.argv[1:]:
    if c=='parry': # زاويتان: كل واحدة موثوقة في مستوى صورتها، وضعيفة في العمق
        q=np.load(G+'parry_X.npz');Y0=q['X'];Y0=Y0-(Y0[:,[6]]+Y0[:,[7]])/2;T=np.arange(1,59);o=[]
        for n in('fg','ff'):
            f,X=get(n);X=smooth(X,.7);t=f.astype(float) if n=='fg' else 20.5+(f-62.5)/np.where(f<62.5,1.,1.2);w=((T>=t[0]-.6)&(T<=t[-1]+.6)).astype(float)[:,None]*np.ones(17);LEG=[8,9,10,11,12,13]
            if n=='fg':w[np.ix_(T<20,LEG)]=.0;w[np.ix_((T>=20)&(T<24),LEG)]=.3
            else:w[np.ix_(T>37,[9,11,13])]=.05;w[np.ix_((T<25)&(T>14),[2,4,15])]=.3
            o.append((np.stack([[np.interp(T,t,X[:,j,k]) for k in range(3)] for j in range(17)]).transpose(2,0,1),w))
        def al(A,B,w):
            u=np.ones(w.size)
            for _ in range(12):r,_e=R.align_vectors(B.reshape(-1,3),A.reshape(-1,3),weights=w.ravel()*u+1e-9);e=np.linalg.norm(r.apply(A.reshape(-1,3))-B.reshape(-1,3),axis=1);u=1/(1+(e/.12)**2)
            return r,np.median(e[w.ravel()>.5])
        r0,e0=al(o[0][0],Y0,o[0][1]);rs=[r0];F=r0.apply(o[0][0].reshape(-1,3)).reshape(-1,17,3)
        for it in range(6): # الكاميرا الخلفية تدور مع اللاعب: دوران ناعم مع الزمن
            RV=[]
            for x in range(58):
                m=np.clip(np.arange(x-9,x+10),0,46);r,e=al(o[1][0][m],F[m],np.minimum(o[1][1][m],1)*(1 if it else o[0][1][m]+.02));RV.append(r)
            q_=R.concatenate(RV).as_quat();q_*=np.sign((q_@q_[20])[:,None]);q_=gf(q_,4,axis=0);RV=R.from_quat(q_);M=[np.repeat(r0.as_matrix()[None],58,0),RV.as_matrix()];Z=[np.einsum('tab,tjb->tja',m,v[0]) for m,v in zip(M,o)]
            A=np.zeros((58,17,3,3));b=np.zeros((58,17,3))
            for m,z,v in zip(M,Z,o):
                d=m[:,:,2];C=(np.eye(3)[None]-np.einsum('ta,tb->tab',d,d))+.12*np.einsum('ta,tb->tab',d,d);C=C[:,None]*v[1][...,None,None];A+=C;b+=np.einsum('tjab,tjb->tja',C,z)
            A+=1e-3*np.eye(3);F=np.linalg.solve(A,b[...,None])[...,0]
        print('فرق عن القديم سم',round(e0*100,1),'اختلاف الزاويتين سم',[int(np.median(np.linalg.norm(Z[0]-Z[1],axis=2)[k][(o[0][1]*o[1][1])[k]>.2])*100) for k in range(20,47,4)]);F=gf(F,1.2,axis=0,mode='nearest');np.savez('parry_X.npz',X=F,f=T)
    else:
        f,X=get(c,DROP.get(c,()));st=np.median(np.diff(f));Y=smooth(X,1.3/st);j=np.linalg.norm(np.diff(X,2,axis=0),axis=2).mean(1);np.savez(f'{c}_fit.npz',X=Y,f=f);print(c,len(f),'قفزات',[(int(f[i+1]),round(float(v)*100)) for i,v in enumerate(j) if v>.12])
