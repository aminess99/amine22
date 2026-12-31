# حركة تصدٍّ كاملة محسوبة: مفاتيح قليلة + فيزياء لمركز الثقل + تثبيت القدم واليد
import numpy as np
from scipy.interpolate import PchipInterpolator, CubicHermiteSpline, Akima1DInterpolator
from scipy.spatial.transform import Rotation as R
import os
D=os.environ.get('BL','/tmp/bl')+'/'
z=np.load(D+'rig.npz');N=[str(x) for x in z['names']];PAR=z['parent'];H=z['head'];V0=z['V'];W0=z['W'];I={n:i for i,n in enumerate(N)}
nz=lambda a:a/np.linalg.norm(a)
def rx(a):return R.from_euler('x',a,degrees=True)
def ry(a):return R.from_euler('y',a,degrees=True)
def rz(a):return R.from_euler('z',a,degrees=True)
def curve(*k):
    k=sorted(k,key=lambda q:q[0]);t=np.array([q[0] for q in k],float);v=np.array([np.atleast_1d(q[1]) for q in k],float);f=PchipInterpolator(t,v,axis=0)
    def g(x):
        r=f(np.clip(x,t[0],t[-1]));return r if r.size>1 else float(r[0])
    return g
def step(a,b):return lambda t:(lambda u:u*u*u*(u*(6*u-15)+10))(np.clip((t-a)/(b-a),0,1))
TO=-.13   # لحظة ترك الأرض
G=9.81
# مركز الثقل: موضع وسرعة
VX,VY,VZ=3.05,-.25,1.45
CK=[(-1.6,(-.2,-1.20,.90),(0,0,0)),(-1.05,(-.2,-1.20,.88),(0,0,0)),(-.93,(-.2,-1.20,.93),(0,0,.1)),(-.76,(-.18,-1.21,.80),(.15,0,-.1)),(-.58,(-.10,-1.22,.79),(.75,-.05,0)),(-.42,(.10,-1.24,.755),(1.75,-.12,-.15)),(-.28,(.42,-1.265,.755),(2.7,-.2,.45)),(TO,(.87,-1.30,.905),(VX,VY,VZ))]
ct=np.array([k[0] for k in CK]);com0=CubicHermiteSpline(ct,np.array([k[1] for k in CK]),np.array([k[2] for k in CK]),axis=0)
C0=np.array(CK[-1][1]);TL=[.36] # زمن الهبوط يُحسب
TAU=.15
def com(t):
    if t<=TO:return com0(max(t,-1.6))
    u=min(t,TL[0])-TO;p=C0+np.array([VX*u,VY*u,VZ*u-.5*G*u*u])
    if t>TL[0]:
        s=TAU*(1-np.exp(-(t-TL[0])/TAU));p=p+np.array([VX*s,VY*s,0])
    return p
# جسم: ميل جانبي، دوران حول الطول، انحناء للأمام
lean=curve((-1.1,0),(-.78,0),(-.58,3),(-.42,10),(-.28,24),(TO,46),(0,68),(.18,86),(.36,95),(.5,91),(.8,88),(1.2,80),(1.7,72))
yaw=curve((-1.1,0),(-.62,0),(-.42,14),(-.28,20),(TO,14),(0,4),(.2,6),(.36,14),(.55,24),(.9,26),(1.7,22))
pit=curve((-1.6,24),(-1.05,25),(-.93,18),(-.76,33),(-.58,33),(-.42,34),(-.28,30),(TO,8),(0,-8),(.2,-6),(.36,2),(.55,12),(1,16),(1.7,16))
sb=curve((-1.1,0),(-.76,0),(-.58,4),(-.42,12),(-.28,16),(TO,10),(0,0),(.2,-4),(.36,-9),(.5,-2),(.8,-8),(1.25,-30),(1.7,-36))
st=curve((-1.1,0),(-.62,0),(-.42,-8),(-.28,-14),(TO,-6),(0,8),(.2,4),(.36,0),(.6,8),(1.2,4),(1.7,0))
sp=curve((-1.6,20),(-1.05,20),(-.76,24),(-.42,22),(-.28,18),(TO,2),(0,-14),(.2,-10),(.36,2),(.55,12),(1.2,8),(1.7,4))
# القدمان: نقطة مقدمة القدم على الأرض + دوران + رفع الكعب
fL=curve((-1.03,(.06,-1.33,0)),(-.92,(.11,-1.33,.05)),(-.82,(.16,-1.33,0)),(-.60,(.16,-1.33,0)),(-.50,(.36,-1.37,.07)),(-.40,(.60,-1.42,0)),(2,(.60,-1.42,0)))
fR=curve((-1.03,(-.46,-1.33,0)),(-.91,(-.51,-1.33,.05)),(-.81,(-.57,-1.33,0)),(2,(-.57,-1.33,0)))
yL=curve((-1.03,14),(-.6,16),(-.40,58),(2,58));yR=curve((-1.03,-14),(-.81,-16),(-.45,-6),(-.3,0),(2,0))
hL=curve((-1.1,4),(-.92,24),(-.78,3),(-.60,8),(-.50,16),(-.40,2),(-.27,6),(-.18,34),(TO,62),(2,62))
hR=curve((-1.1,4),(-.91,24),(-.78,4),(-.58,6),(-.42,24),(-.32,55),(2,60))
airL=step(TO-.02,TO+.12);airR=step(-.33,-.16)
aL=curve((TO-.1,(.17,.06,-.845)),(TO,(.18,.08,-.845)),(0,(.15,.17,-.82)),(.16,(.15,.24,-.77)),(.36,(.19,.15,-.79)),(.55,(.17,.06,-.80)),(1,(.15,.00,-.74)),(1.7,(.14,-.05,-.70)))
aR=curve((-.36,(-.26,.16,-.76)),(-.22,(-.26,.06,-.68)),(TO,(-.22,-.16,-.56)),(0,(-.22,-.16,-.54)),(.16,(-.27,.02,-.66)),(.36,(-.30,.10,-.74)),(.52,(-.10,.00,-.76)),(.8,(-.02,-.20,-.68)),(1.2,(-.02,-.30,-.58)),(1.7,(.00,-.34,-.52)))
plL=curve((-1,40),(-.4,40),(TO,20),(1.7,5));plR=curve((-.36,50),(TO,30),(0,42),(.36,40),(1.7,30)) # مدّ مشط القدم
# اليدان في إطار الصدر (الرسغ)
wL=curve((-1.6,(.36,-.34,-.07)),(-1.05,(.36,-.33,-.05)),(-.92,(.40,-.30,.01)),(-.76,(.36,-.35,-.12)),(-.58,(.38,-.33,-.08)),(-.42,(.38,-.24,-.13)),(-.28,(.36,-.30,.02)),(TO,(.27,-.36,.50)),(0,(.11,-.12,.81)),(.16,(.15,-.06,.81)),(.40,(.20,-.10,.79)),(.6,(.24,-.22,.70)),(1,(.34,-.36,.50)),(1.7,(.42,-.36,.24)))
wR=curve((-1.6,(-.36,-.34,-.07)),(-1.05,(-.36,-.33,-.05)),(-.92,(-.40,-.30,.01)),(-.76,(-.36,-.35,-.12)),(-.58,(-.36,-.34,-.10)),(-.42,(-.36,-.20,-.20)),(-.28,(-.26,-.30,-.02)),(-.19,(-.27,-.38,.28)),(TO,(-.21,-.38,.47)),(0,(-.06,-.12,.81)),(.16,(-.13,-.10,.80)),(.36,(-.12,-.28,.70)),(.55,(-.04,-.44,.44)),(1,(-.02,-.46,.24)),(1.7,(-.16,-.42,.06)))
ball_w=lambda t:float(step(-.12,-.005)(t)*(1-step(.004,.055)(t)))
clv=curve((-1.1,0),(-.42,-3),(-.28,4),(TO,16),(0,27),(.2,28),(.36,24),(.6,14),(1.7,6))
# اتجاه الأصابع والكف في إطار الصدر
fF=curve((-1.6,(.15,-.75,.45)),(-.42,(.2,-.7,.2)),(-.28,(.1,-.6,.6)),(TO,(.0,-.35,.95)),(0,(-.05,-.10,1)),(.05,(-.05,.22,1)),(.16,(0,0,1)),(.4,(0,-.15,1)),(.8,(.05,-.5,.8)),(1.7,(.1,-.7,.6)))
fP=curve((-1.6,(-.45,-.75,-.5)),(-.42,(-.5,-.6,-.5)),(-.28,(-.4,-.9,-.1)),(TO,(-.2,-1,-.1)),(0,(-.06,-1,-.05)),(.1,(-.0,-1,0)),(.36,(.6,-.7,0)),(.55,(1,-.35,-.1)),(1.7,(1,-.2,-.2)))
RF={}; # محاور اليد في وضع الراحة
FNG=nz(np.array([.257,-.567,-.783]));PLM=np.array([-.733,.414,-.540]);PLM=nz(PLM-FNG*(PLM@FNG))
def fr(d,p):
    d=nz(d);p=nz(p-d*(p@d));return np.stack([d,p,np.cross(d,p)],1)
MS={'head':.08,'chest':.33,'hips':.17,'arm':.028,'fore':.023,'thigh':.105,'shin':.047,'foot':.015}
def ik(A,T,l1,l2,pole):
    d=T-A;L=np.linalg.norm(d);m=(l1+l2)*.99;ov=max(0,L-m);u=d/L;L=min(max(L,abs(l1-l2)+.02),m);p=nz(pole-u*(pole@u))
    c=(l1*l1+L*L-l2*l2)/(2*l1*L);return A+u*l1*c+p*l1*np.sqrt(max(0,1-c*c)),A+u*L,p,ov
LEN={}
for s in 'LR':
    LEN['a'+s]=(np.linalg.norm(H[I['fore'+s]]-H[I['arm'+s]]),np.linalg.norm(H[I['hand'+s]]-H[I['fore'+s]]));LEN['l'+s]=(np.linalg.norm(H[I['shin'+s]]-H[I['thigh'+s]]),np.linalg.norm(H[I['foot'+s]]-H[I['shin'+s]]))
def limb_rest(a,b,c,pole):
    A,B,C=H[a],H[b],H[c];return fr(B-A,pole),fr(C-B,pole)
BH={'L':1,'R':1};T1=1.7;BALL=[None];look=[lambda t:np.array([0,-20,.3])]
def pose(t,root,info=None):
    Q=[R.identity()]*len(N);P=np.zeros((len(N),3))
    hq=ry(lean(t))*rz(yaw(t))*rx(pit(t));Q[0]=hq;P[0]=root
    def at(n,par,q):
        i,j=I[n],I[par];P[i]=P[j]+Q[j].apply(H[i]-H[j]);Q[i]=q;return P[i]
    b,tw,p=sb(t),st(t),sp(t);k=ry(b*.45)*rz(tw*.4)*rx(p*.45);k2=ry(b*.55)*rz(tw*.6)*rx(p*.55)
    at('spine','hips',hq*k);cq=hq*k*k2;at('chest','spine',cq);C=P[I['chest']];cy=cq
    # الرأس يتبع الكرة بحد
    nk=C+cq.apply(H[I['head']]-H[I['chest']]);d=cq.inv().apply(nz(look[0](t)-nk));az=np.degrees(np.arctan2(d[0],-d[1]));el=np.degrees(np.arcsin(np.clip(d[2],-1,1)));az=62*np.tanh(az/62);el=24*np.tanh(el/24)
    at('neck','chest',cq*rz(az*.4)*rx(-el*.4));at('head','neck',cq*rz(az)*rx(-el))
    ov=[]
    bw=ball_w(t)
    for s,sg,w in(('L',1,wL),('R',-1,wR)):
        at('clav'+s,'chest',cq*ry(-sg*clv(t)));at('arm'+s,'clav'+s,Q[I['clav'+s]]);A=P[I['arm'+s]]
        F=np.array(fF(t))*[sg,1,1];Pn=np.array(fP(t))*[sg if t<.12 else 1 if 0 else sg,1,1]
        F=nz(cq.apply(F));Pn=cq.apply(Pn)
        T=C+cq.apply(np.array(w(t)))
        if BALL[0] is not None and bw>0 and BH[s]:
            B,Ff,side=BALL[0];Tb=B+side*sg*.085*(BH['L']+BH['R']-1)+np.array([0,.125,0])-Ff*.10
            T=T*(1-bw)+Tb*bw
        # بعد السقوط: اليد لا تدخل في الأرض
        g=float(step(max(.02,TL[0]-.27),TL[0])(t));fl=.055;dn=float(step(TL[0]+.03,TL[0]+.30)(t)*(1-(step(1.0,1.45)(t) if s=='R' else 0)))
        T=np.array(T,float);T[2]=T[2]*(1-dn)+min(T[2],.055)*dn
        if T[2]<fl:T=T.copy();T[2]=fl
        if g>0 and T[2]<.2:Pn=Pn*(1-g)+np.array([0,0,-1.])*g*1.5;F=F.copy();F[2]*=(1-g);F=nz(F)
        pl=cq.apply(nz(np.array([sg*.75,.55,-.55])));l1,l2=LEN['a'+s];E,Wr,pp,o=ik(A,T,l1,l2,pl);ov.append(o)
        if g>0:
            u=nz(Wr-A);k=0
            while E[2]<.055 and k<36:
                k+=1;c=[]
                for a in(k*5,-k*5):c.append(ik(A,T,l1,l2,R.from_rotvec(u*np.radians(a)).apply(pp))[0:3])
                E,Wr,pp=max(c,key=lambda q:q[0][2])
                if E[2]<.055:E,Wr,pp,_=ik(A,T,l1,l2,pl)
        ia,ib,ic=I['arm'+s],I['fore'+s],I['hand'+s];rp=H[ib]-(H[ia]+H[ic])/2;f1,f2=limb_rest(ia,ib,ic,rp)
        Q[ia]=R.from_matrix(fr(E-A,pp)@f1.T);fq=R.from_matrix(fr(Wr-E,pp)@f2.T);hd=R.from_matrix(fr(F,Pn)@fr(FNG,PLM).T)
        # نصف لفة الرسغ على الساعد
        ax=nz(Wr-E);rel=(hd*fq.inv()).as_quat();tws=2*np.arctan2(rel[:3]@ax,rel[3]);tws=(tws+np.pi)%(2*np.pi)-np.pi
        Q[ib]=R.from_rotvec(ax*tws*.6)*fq;Q[ic]=hd;P[ib]=E;P[ic]=Wr
    for s,sg,f,y,h,air,al,plf in(('L',1,fL,yL,hL,airL,aL,plL),('R',-1,fR,yR,hR,airR,aR,plR)):
        ia,ib,ic,it=[I[x+s] for x in('thigh','shin','foot','toe')];P[ia]=root+hq.apply(H[ia]-H[0]);w=float(air(t))
        fq=rz(y(t))*rx(h(t));piv=np.array([H[it][0],H[it][1],.0]);Tw=np.array(f(t))+[0,0,.0]+fq.apply(H[ic]-piv)
        Tl=root+hq.apply(np.array(al(t)));T=Tw*(1-w)+Tl*w
        if w>.5 and T[2]<.06:T[2]=.06
        kp=hq.apply(nz(np.array([sg*.22,-1,0.1])))*w+(1-w)*nz(rz(y(t)).apply([0,-1,0])+hq.apply(np.array([sg*.15,-.4,0])))
        l1,l2=LEN['l'+s];K,An,pp,o=ik(P[ia],T,l1,l2,kp);ov.append(o)
        f1,f2=limb_rest(ia,ib,ic,np.array([0,-1.,0]));Q[ia]=R.from_matrix(fr(K-P[ia],pp)@f1.T);Q[ib]=R.from_matrix(fr(An-K,pp)@f2.T);P[ib]=K;P[ic]=An
        fk=Q[ib]*rx(plf(t))
        qq=R.concatenate([fq,fk]);from scipy.spatial.transform import Slerp;Q[ic]=Slerp([0,1],qq)(w)
        P[it]=An+Q[ic].apply(H[it]-H[ic]);Q[it]=Q[ic]*rx(-h(t)*.75*(1-w)*(1 if P[it][2]<.1 else .4))
    if info is not None:info['ov']=ov
    return Q,P
def comof(Q,P):
    c=MS['head']*(P[I['head']]+Q[I['head']].apply([0,-.02,.1]))+MS['chest']*(P[I['chest']]+Q[I['chest']].apply([0,-.02,.13]))+MS['hips']*(P[0]+Q[0].apply([0,0,.03]));m=.58
    for s in 'LR':
        for a,b,k in(('arm','fore','arm'),('fore','hand','fore'),('thigh','shin','thigh'),('shin','foot','shin')):c=c+MS[k]*(P[I[a+s]]*.55+P[I[b+s]]*.45);m+=MS[k]
        c=c+MS['foot']*P[I['toe'+s]];m+=MS['foot']
    return c/m
ARMI=[I[a+b] for a in('arm','fore','hand') for b in 'LR'];MK=W0[:,ARMI].sum(1)<.25;VS,WS=V0[MK][::3],W0[MK][::3]
def low(Q,P,V=VS,W=WS):
    M=np.stack([q.as_matrix() for q in Q]);z=0
    for i in range(len(N)):z=z+W[:,i]*((V-H[i])@M[i][2]+P[i][2])
    return z
def skin(Q,P,V=V0,W=W0):
    out=0
    for i in range(len(N)):out=out+W[:,i:i+1]*(Q[i].apply(V-H[i])+P[i])
    return out
def solve(t,ground=False,r0=None,info=None):
    c=com(t);r=np.array([c[0],c[1],c[2]]) if r0 is None else r0.copy()
    for k in range(5):
        Q,P=pose(t,r,info);d=c-comof(Q,P)
        if ground:d[2]=-np.partition(low(Q,P),6)[6]-(.012*(1-np.exp(-(t-TL[0])/.04))+.03*((t-TL[0])/.035)*np.exp(1-(t-TL[0])/.035))
        r=r+d
        if np.abs(d).max()<5e-4:break
    return Q,P,r
def run(dt=1/120,t0=-1.6,t1=None):
    t1=t1 or T1
    # نقطة لقاء الكرة تُؤخذ من وضع الجسم نفسه
    BALL[0]=None;Q,P,r=solve(0.);cq=Q[I['chest']];hc=(P[I['handL']]*BH['L']+P[I['handR']]*BH['R'])/(BH['L']+BH['R']);F=nz(cq.apply([0,-.1,1]));side=-nz(np.cross(F,[0,1,0])*1.)
    if side@cq.apply([1,0,0])<0:side=-side
    B=hc+F*.10-np.array([0,.125,0]);BALL[0]=(B,F,side)
    # زمن الهبوط: أول لحظة تصل فيها أدنى نقطة إلى الأرض
    TL[0]=9;r=None
    for t in np.arange(.1,.9,.005):
        Q,P,r=solve(t,False,r)
        if np.partition(low(Q,P),6)[6]<0:TL[0]=t;break
    out=[];r=None
    for t in np.arange(t0,t1+1e-6,dt):
        inf={};Q,P,r=solve(t,t>TL[0],r,inf);out.append((t,Q,P,inf['ov']))
    return out,B
# الكرة
def ballpath(B,vin=np.array([3.1,22.,-.6])):
    def f(t):
        if t<=0:
            u=-t;v=vin*(1+.012*22*u/2);p=B-v*u;p[2]=B[2]-(vin[2]*u)-.5*G*u*u+0
            if t<-.92:p=f(-.92);
            p=p.copy();p[2]=max(p[2],.11);return p
        v=np.array([6.3,5.2,2.3]);p=B+v*t;tb=(v[2]+np.sqrt(v[2]**2+2*G*(B[2]-.11)))/G
        if t<tb:p[2]=B[2]+v[2]*t-.5*G*t*t
        else:
            u=t-tb;vz=(G*tb-v[2])*.6;T=2*vz/G
            while u>T and vz>.3:u-=T;vz*=.6;T=2*vz/G
            p[2]=.11+max(0,vz*u-.5*G*u*u);s=t-tb;p[:2]=B[:2]+v[:2]*tb+v[:2]*.8*(1-np.exp(-s*.5))/.5
        return p
    return f
def main():
    global look
    BALL[0]=None;Q,P,r=solve(0.);B0=P[I['handL']].copy()
    bp0=ballpath(B0);look[0]=lambda t:bp0(t) if t<.1 else bp0(.1+(t-.1)*step(.1,.5)(t))
    out,B=run();bp=ballpath(B);look[0]=lambda t:bp(t) if t<.1 else bp(.1+(t-.1)*step(.1,.5)(t));out,B=run();return out,B,bp
if __name__=='__main__':
    import time;a=time.time();out,B,bp=main();print('ball',B,'land',TL[0],time.time()-a)
    T=np.array([o[0] for o in out]);PP=np.array([o[2] for o in out]);ov=np.array([o[3] for o in out]);lo=np.array([low(o[1],o[2]).min() for o in out])
    print('reach over max (cm) armL armR legL legR',(ov.max(0)*100).round(1),'at',T[ov.argmax(0)].round(2));print('lowest cm min',lo.min()*100,T[lo.argmin()])
    v=np.gradient(PP,T,axis=0);ac=np.linalg.norm(np.gradient(v,T,axis=0),axis=2);
    for n in('hips','head','handL','handR','footL','footR'):
        i=I[n];sv=np.linalg.norm(v[:,i],axis=1);print(n,'vmax %.1f at %.2f amax %.0f at %.2f'%(sv.max(),T[sv.argmax()],ac[2:-2,i].max(),T[2:-2][ac[2:-2,i].argmax()]))
    np.savez(D+'mo.npz',T=T,Q=np.array([[q.as_quat() for q in o[1]] for o in out]),P=PP,B=B,ball=np.array([bp(t) for t in T]),land=TL[0])
