# من مجسم Rocketbox إلى هيكل اللعبة: تحويل وضعية الربط والأوزان، وتقسيم الأجزاء، وخريطة الطقم
import numpy as np,json,os
import scipy.sparse as sp,scipy.sparse.csgraph as cg
from raw import *
H=json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'rig.json'))); BN=H['rig']['bones']; GX={n:i for i,n in enumerate(BN)}; GJ={n:np.array(H['bind'][i][9:]) for i,n in enumerate(BN)}
MAP=dict(Pelvis='hips',Spine='spine',Spine1='chest',Spine2='chest',Neck='neck',Clavicle='clav',UpperArm='arm',Forearm='fore',Hand='hand',Thigh='thigh',Calf='shin',Foot='foot',Toe0='toe')
def bone_to(n):
    s=n.replace('Bip01_','').split('_'); side=s[0] if s[0] in('L','R') and len(s)>1 else ''; k=s[-1]
    if k.startswith('Finger'): return 'hand'+side
    return MAP[k]+side if k in MAP else 'hips' if n=='Bip01' else 'head'
def weights(Z,si,sw):
    m=np.array([GX[bone_to(b[0])] for b in Z['bones']]); W=np.zeros((len(si),len(BN)))
    for k in range(4): np.add.at(W,(np.arange(len(si)),m[si[:,k]]),sw[:,k])
    return W/W.sum(1,keepdims=True)
def rot(a,b):
    a,b=a/np.linalg.norm(a),b/np.linalg.norm(b); v=np.cross(a,b); c=a@b; K=np.array([[0,-v[2],v[1]],[v[2],0,-v[0]],[-v[1],v[0],0]]); return np.eye(3)+K+K@K/(1+c)
def axang(u,t): u=u/np.linalg.norm(u); K=np.array([[0,-u[2],u[1]],[u[2],0,-u[0]],[-u[1],u[0],0]]); return np.eye(3)+np.sin(t)*K+(1-np.cos(t))*K@K
def curl(Z,P,N,si,sw,deg=(16,24,20)):
    """أصابع مرتخية بدل اليد المفرودة"""
    J={b[0]:b[2] for b in Z['bones']}; ix={b[0]:i for i,b in enumerate(Z['bones'])}; Q,M=np.zeros_like(P),np.zeros_like(N); T=[(np.eye(3),np.zeros(3))]*len(ix)
    for s in 'LR':
        f=lambda k:J[f'Bip01_{s}_Finger{k}']; d=f(2)-J[f'Bip01_{s}_Hand']; ax=np.cross(np.cross(f(1)-f(4),d),d); ax=(f(4)-f(1)); ax-=d*(ax@d)/(d@d); pal=np.cross(ax,d); sg=1 if (axang(ax,.3)@d-d)@np.array([-1 if s=='L' else 1,0,0])>0 else -1
        for k in range(5):
            R,t=np.eye(3),np.zeros(3)
            for j,n in enumerate((f'{k}',f'{k}1',f'{k}2')):
                p=f(n); a=axang(ax,sg*np.radians(deg[j]*(.45 if k==0 else .8+.12*k))); p2=R@p+t; R=a@R; t=p2-R@p; T[ix[f'Bip01_{s}_Finger{n}']]=(R,t)
    for b,(R,t) in enumerate(T):
        w=((si==b)*sw).sum(1)[:,None]; Q+=w*(P@R.T+t); M+=w*(N@R.T)
    return Q,M/np.maximum(np.linalg.norm(M,axis=1,keepdims=True),1e-6)
HS,HY,HZ=.985,1.533,.030  # حجم الرأس وموضعه
def rebind(Z,P,N,W,X=None):
    J={}
    for n,_,v in Z['bones']: J.setdefault(bone_to(n),v)
    for s in 'LR': J['hand'+s]=next(v for n,_,v in Z['bones'] if n==f'Bip01_{s}_Hand')
    J['head']=next(v for n,_,v in Z['bones'] if n=='Bip01_Head'); hy=J['head'][1]
    ys=[.0,.895,1.015,1.168,1.428,1.521,hy,hy+1]; yt=[.045,.94,1.035,1.160,1.385,1.468,HY,HY+HS]; zo=[0,-.002,-.004,.004,.034,.033,HZ,HZ]
    def torso(p):
        y=p[:,1]; hd=np.clip((y-1.46)/.1,0,1); return np.stack([p[:,0]*(.97*(1-hd)+HS*hd),np.interp(y,ys,yt),p[:,2]*(.98*(1-hd)+HS*hd)+np.interp(y,ys,zo)],1)
    head=lambda p:(p-[0,hy,0])*HS+[0,HY,HZ]; Q,M=np.zeros_like(P),np.zeros_like(N); fl=-.0164
    child=dict(arm='fore',fore='hand',thigh='shin',shin='foot')
    for b,n in enumerate(BN):
        w=W[:,b][:,None]
        if not w.any(): continue
        k,s=(n[:-1],n[-1]) if n[-1] in 'LR' else (n,'')
        if k in child:
            a,c=J[n],J[child[k]+s]; g,h=GJ[n],GJ[child[k]+s]; d=c-a; L=np.linalg.norm(d); u=d/L; r=np.linalg.norm(h-g)/L; S=.97*np.eye(3)+(r-.97)*np.outer(u,u); R=rot(d,h-g)
            if k=='arm': R0=R
            p=(P-a)@(R@S).T+g; q=N@(R@(np.eye(3)/.97+(1/r-1/.97)*np.outer(u,u))).T
        elif k=='hand':
            f=next(v for m,_,v in Z['bones'] if m==f'Bip01_{s}_Finger2'); g=GJ[n]-GJ['fore'+s]; R=rot(f-J[n],g/np.linalg.norm(g)+np.array([0,-.12,0])); p=(P-J[n])@R.T*.98+GJ[n]; q=N@R.T
        elif k in('foot','toe'):
            a=J['foot'+s]; d=J['toe'+s]-a; g=GJ['toe'+s]-GJ['foot'+s]; t=np.arctan2(g[0],g[2])-np.arctan2(d[0],d[2]); R=np.array([[np.cos(t),0,np.sin(t)],[0,1,0],[-np.sin(t),0,np.cos(t)]]); o=GJ['foot'+s]
            p=(P-[a[0],fl,a[2]])@R.T*[.95,.9,.95]+[o[0],0,o[2]]; q=N@R.T
        elif k in('neck','head'): p,q=(torso(P) if k=='neck' else head(P)),N
        else: p,q=torso(P),N
        Q+=w*p; M+=w*q
    l=np.linalg.norm(M,axis=1,keepdims=True); M=np.where(l>1e-6,M/np.maximum(l,1e-6),[0,1,0])
    return (Q,M) if X is None else (Q,M,X*HS)
def comps(F,n):
    E=np.r_[F[:,:2],F[:,1:]]; return cg.connected_components(sp.coo_matrix((np.ones(len(E)),E.T),(n,n)),directed=False)[1]
# الطقم: صورة المصدر (816) إلى بلاطة الطقم: ظهر [0,.36]، صدر [.36,.72]، كمّان [.73,.96]
PX=816
BACK=lambda x,y:((540-x)/255*.34+.01,(388-y)/348); FRONT=lambda x,y:((x-268)/279*.33+.385,(y-388)/330)
SLEEVE=lambda x,y:(.735+(np.clip(y,250,495)-250)/245*.22,np.clip((330-np.where(x>407.5,815-x,x))/112,0,1))
