# حركة من نقاط جسم ثلاثية الأبعاد (مستخرجة من فيديو) إلى هيكل الحارس
# الدخل npz: X (صور، 17 نقطة، 3) في إطار الهيكل (X يساره، -Y أمامه، Z أعلى) و t ثواني حقيقية، الصفر لمس الكرة
import sys,os,json,numpy as np
from scipy.interpolate import PchipInterpolator,CubicSpline
from scipy.ndimage import gaussian_filter1d as gf
from scipy.spatial.transform import Rotation as R,Slerp
import dive as d
from dive import nz,fr,H,I,N,LEN,limb_rest,step,rx,ry,rz
K={k:i for i,k in enumerate([11,12,13,14,15,16,23,24,25,26,27,28,31,32,0,19,20])}
def dirs(X):
    m=lambda a,b:(X[:,K[a]]+X[:,K[b]])/2;o={};o['sp']=m(11,12)-m(23,24);o['hx']=X[:,K[23]]-X[:,K[24]];o['cx']=X[:,K[11]]-X[:,K[12]]
    for s,a in(('L',0),('R',1)):
        q=lambda k:X[:,K[k+a]];o['ua'+s]=q(13)-q(11);o['fa'+s]=q(15)-q(13);o['th'+s]=q(25)-q(23);o['sh'+s]=q(27)-q(25);o['ft'+s]=q(31)-q(27)
    return {k:v/np.linalg.norm(v,axis=1,keepdims=True) for k,v in o.items()}
def body(o,opt,t,root=None):
    # أوضاع كل المفاصل نسبة إلى الحوض
    Q=[R.identity()]*len(N);P=np.zeros((len(N),3));fwd=lambda x,u:nz(np.cross(u,x))*-1.
    def fq(x,u):
        u=nz(u);x=nz(x-u*(x@u));y=np.cross(u,x);return R.from_matrix(np.stack([x,y,u],1))
    up=o['sp'];hq=fq(o['hx'],up);cq=fq(o['cx'],up);tw=(hq.inv()*cq).as_rotvec();a=np.linalg.norm(tw)
    if a>np.radians(50):cq=hq*R.from_rotvec(tw/a*np.radians(50))
    b=opt['bend'](t);hq=hq*rx(-b*.5);cq=cq*rx(b*.5);Q[0]=hq
    def at(n,par,q):
        i,j=I[n],I[par];P[i]=P[j]+Q[j].apply(H[i]-H[j]);Q[i]=q
    at('spine','hips',Slerp([0,1],R.concatenate([hq,cq]))(.45));at('chest','spine',cq);C=P[I['chest']]
    nk=C+cq.apply(H[I['head']]-H[I['chest']]);l=cq.inv().apply(nz(opt['look'](t)-opt['root'](t)-nk));az=np.degrees(np.arctan2(l[0],-l[1]));el=np.degrees(np.arcsin(np.clip(l[2],-1,1)));az=65*np.tanh(az/65);m_=42+22*float(step(.12,.3)(t));el=m_*np.tanh(el/m_)
    at('neck','chest',cq*rz(az*.4)*rx(-el*.4));at('head','neck',cq*rz(az)*rx(-el))
    for s,sg in(('L',1),('R',-1)):
        ua=o['ua'+s];el_=cq.inv().apply(ua);lift=np.degrees(np.arcsin(np.clip(el_[2],-1,1)));at('clav'+s,'chest',cq*ry(-sg*np.clip((lift+15)*.35,-4,26)));at('arm'+s,'clav'+s,Q[0]);A=P[I['arm'+s]];l1,l2=LEN['a'+s];E=A+ua*l1;W=E+o['fa'+s]*l2
        if root is not None:
            # اليدان على الكرة لحظة اللمس، وعلى العشب بعد السقوط
            T=W+root;c=float(step(-.13,-.01)(t)*(1-step(.012,.09)(t)))*opt['grip'][s];Bc=opt['ball0'];v_=nz(T-Bc);T=T*(1-c)+(Bc+v_*.175)*c
            g=float(step(opt['hand'][s]-.03,opt['hand'][s]+.02)(t));T[2]=max(T[2]*(1-g)+.05*g,.05);pl0=nz(E-A-(W-A)*((E-A)@(W-A))/((W-A)@(W-A))+cq.apply([sg*.02,.015,-.01]));E,W,pp0,_=d.ik(A,T-root,l1,l2,pl0);u0=nz(W-A);k=0
            while E[2]+root[2]<.055 and k<36:
                k+=1;E,W,_,_=max([d.ik(A,T-root,l1,l2,R.from_rotvec(u0*np.radians(a_)).apply(pp0)) for a_ in(k*5,-k*5)],key=lambda q:q[0][2])
        fad=nz(W-E)
        pd=cq.apply(nz(np.array([sg*.75,.55,-.55])));u=nz(W-A);h=E-A-u*((E-A)@u);k=np.clip(np.linalg.norm(h)/.06,0,1);pp=nz(h*k+nz(pd-u*(pd@u))*.05*(1.05-k))
        g=float(step(opt['land']-.05,opt['land']+.03)(t));F=fad;Pn=cq.apply([-sg*.25,-1,0]);w0=float(step(-.12,-.03)(t)*(1-step(.05,.13)(t)));F=nz(F+w0*.45*cq.apply([0,0.35,1.]))
        if t<-.12 and opt.get('ready',1):Pn=cq.apply([-sg*.7,-.7,-.2])
        Pn=Pn*(1-g)+np.array([0,0,-1.6])*g;
        if g>0:F=nz(F*(1-g)+g*nz(F*[1,1,.12]))
        ia,ib,ic=I['arm'+s],I['fore'+s],I['hand'+s];rp=H[ib]-(H[ia]+H[ic])/2;f1,f2=limb_rest(ia,ib,ic,rp);Q[ia]=R.from_matrix(fr(E-A,pp)@f1.T);fq_=R.from_matrix(fr(W-E,pp)@f2.T);hd=R.from_matrix(fr(F,Pn)@fr(d.FNG,d.PLM).T)
        ax=nz(W-E);rel=(hd*fq_.inv()).as_quat();tws=2*np.arctan2(rel[:3]@ax,rel[3]);tws=(tws+np.pi)%(2*np.pi)-np.pi;Q[ib]=R.from_rotvec(ax*tws*.6)*fq_;Q[ic]=hd;P[ib]=E;P[ic]=W
        ia,ib,ic,it=[I[x+s] for x in('thigh','shin','foot','toe')];P[ia]=hq.apply(H[ia]-H[0]);l1,l2=LEN['l'+s];Kn=P[ia]+o['th'+s]*l1;An=Kn+o['sh'+s]*l2;u=nz(An-P[ia]);h=Kn-P[ia]-u*((Kn-P[ia])@u);k=np.clip(np.linalg.norm(h)/.07,0,1);pd=hq.apply(nz(np.array([sg*.25,-1,.05])));pp=nz(h*k+nz(pd-u*(pd@u))*.05*(1.05-k))
        f1,f2=limb_rest(ia,ib,ic,np.array([0,-1.,0]));Q[ia]=R.from_matrix(fr(Kn-P[ia],pp)@f1.T);Q[ib]=R.from_matrix(fr(An-Kn,pp)@f2.T);P[ib]=Kn;P[ic]=An
        # القدم: على الأرض مسطحة مع رفع الكعب، وفي الهواء مشط ممدود
        gr=float(1-step(opt['off'][s]-.01,opt['off'][s]+.05)(t));yw=opt['yaw'][s](t);hl=opt['heel'][s](t);Fg=rz(yw)*rx(hl);Fa=Q[ib]*rx(opt['pt'][s](t));Q[ic]=Slerp([0,1],R.concatenate([Fa,Fg]))(gr);P[it]=An+Q[ic].apply(H[it]-H[ic]);Q[it]=Q[ic]*rx(-hl*.7*gr)
    return Q,P
def build(X,t,opt,t0,t1,dt=1/120):
    o=dirs(X)
    for k in o:o[k]=gf(o[k],opt.get('smooth',1.3),axis=0)
    L=opt['land'];u=step(L-.06,L+.06)(t)[:,None]
    # بعد السقوط: الجذع مرفوع على الذراع، والرجل السفلى على العشب
    if 'prop' in opt:o['sp']=o['sp']+u*np.array([0,0,1.])*np.interp(t,opt['prop'][0],opt['prop'][1])[:,None]
    for k in opt.get('flat',()):o[k]=o[k]*(1-u*np.array([0,0,1.])*.75)+u*np.array([0,0,-.05])
    f={k:PchipInterpolator(t,v,axis=0) for k,v in o.items()}
    at=lambda x:{k:nz(v(x)) for k,v in f.items()}
    tt=np.arange(t0,t1+1e-9,dt);opt['root']=lambda x:np.array([0,0,1.])
    rel=[body(at(x),opt,x) for x in tt]
    # الجذر: تثبيت القدمين ثم طيران ثم انزلاق
    toe={s:np.array([p[I['toe'+s]] for _,p in rel]) for s in 'LR'};lo=np.array([-np.partition(d.low(q,p),6)[6] for q,p in rel]);r=np.zeros((len(tt),3));A_=opt.get('last','L');B_='R' if A_=='L' else 'L';T0=opt['off'][A_];L=opt['land'];v=np.zeros(2)
    r[0,:2]=-(toe['L'][0,:2]+toe['R'][0,:2])/2
    for i in range(1,len(tt)):
        x=tt[i]
        V_=opt['vel'];h_=float(step(min(opt['off'][B_]-.02,T0-.1),T0)(x))
        if x<=T0:
            w=.5*(1-float(step(opt['off'][B_]-.10,opt['off'][B_]-.02)(x)));w=max(w,0);dl=-(toe[A_][i]-toe[A_][i-1])[:2];dr=-(toe[B_][i]-toe[B_][i-1])[:2];v_=(dl*(1-w)+dr*w)/dt;r[i,:2]=r[i-1,:2]+(v_*(1-h_)+V_*h_)*dt
        else:
            v=V_
            r[i,:2]=r[i-1,:2]+v*dt*(1 if x<L else np.exp(-(x-L)/opt['slide']))
    z=lo.copy();a=tt>T0;b=(tt>T0)&(tt<L);i0=np.where(a)[0][0]-1 if a.any() else -1;i1=np.where(tt>=L)[0][0] if (tt>=L).any() else -1
    # في الهواء: مركز الثقل على قطع مكافئ بين المغادرة والهبوط
    cm=np.array([d.comof(q,p)[2] for q,p in rel])
    if b.any():h0=z[i0]+cm[i0];h1=z[i1]+cm[i1];Tm=tt[i1]-tt[i0];u=tt[b]-tt[i0];vz=(h1-h0)/Tm+.5*d.G*Tm;z[b]=h0+vz*u-.5*d.G*u*u-cm[b];z[b]=np.maximum(z[b],lo[b]);print('سرعة رأسية',round(vz,2),'ارتفاع',round(h0,2),round(h1,2))
    q=gf(z,2.2);z=np.maximum(q,lo-.012);z[tt>L]-=.012;r[:,2]=z;r[:,:2]=gf(r[:,:2],3,axis=0,mode='nearest');rf=CubicSpline(tt,r);opt['root']=lambda x:rf(x)
    out=[]
    for x,rr in zip(tt,r):
        q,p=body(at(x),opt,x,rr);out.append((q,p+rr))
    return tt,out,r
