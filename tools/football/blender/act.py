# حركات على الأرض من الأداة نفسها: تسديد وتمرير ونهوض الحارس. الوجه إلى -y، اليسار +x. الكرة في الأصل عند الزمن 0 للركلات (بالقدم اليمنى)
import sys,os,json,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import dive as d
from saves import frame,NM
c,R,I,H,P0=d.curve,d.R,d.I,d.H,None;rx,ry,rz,nz,fr=d.rx,d.ry,d.rz,d.nz,d.fr
sm=lambda a,b:d.step(a,b)
def pose(S,t):
    Q=[R.identity()]*len(d.N);P=np.zeros((len(d.N),3));le,ya,pi=S['hip'](t);root=np.array(S['root'](t))+[0,0,S['up_'](t) if 'up_' in S else 0];hq=rz(ya)*ry(le)*rx(pi) if S.get('up') else ry(le)*rz(ya)*rx(pi);Q[0]=hq;P[0]=root;ov=[]
    def at(n,par,q):
        i,j=I[n],I[par];P[i]=P[j]+Q[j].apply(H[i]-H[j]);Q[i]=q
    b,tw,p=S['sp'](t);k=ry(b*.45)*rz(tw*.4)*rx(p*.45);k2=ry(b*.55)*rz(tw*.6)*rx(p*.55);at('spine','hips',hq*k);cq=hq*k*k2;at('chest','spine',cq);C=P[I['chest']]
    nk=C+cq.apply(H[I['head']]-H[I['chest']]);v=cq.inv().apply(nz(np.array(S['look'](t))-nk));az=55*np.tanh(np.degrees(np.arctan2(v[0],-v[1]))/55);el=40*np.tanh(np.degrees(np.arcsin(np.clip(v[2],-1,1)))/40);at('neck','chest',cq*rz(az*.4)*rx(-el*.4));at('head','neck',cq*rz(az)*rx(-el))
    for s,sg in(('L',1),('R',-1)):
        at('clav'+s,'chest',cq);at('arm'+s,'clav'+s,cq);A=P[I['arm'+s]];T=C+cq.apply(np.array(S['w'+s](t)))
        if 'g'+s in S:w=min(1.,max(0.,float(S['c'+s](t))));T=T*(1-w)+np.array(S['g'+s](t))*w
        if S.get('gnd'):T[2]=max(T[2],.04)
        l1,l2=d.LEN['a'+s];pl=cq.apply(nz(np.array(S.get('el',(.55,.7,-.6)))*[sg,1,1]));E,W,pp,o=d.ik(A,T,l1,l2,pl);ov.append(o)
        ia,ib,ic=I['arm'+s],I['fore'+s],I['hand'+s];rp=H[ib]-(H[ia]+H[ic])/2;f1,f2=d.limb_rest(ia,ib,ic,rp);Q[ia]=R.from_matrix(fr(E-A,pp)@f1.T);Q[ib]=R.from_matrix(fr(W-E,pp)@f2.T);Q[ic]=Q[ib];P[ib]=E;P[ic]=W
    for s,sg in(('L',1),('R',-1)):
        ia,ib,ic,it=[I[x+s] for x in('thigh','shin','foot','toe')];P[ia]=root+hq.apply(H[ia]-H[0]);w=min(1.,max(0.,float(S['f'+s](t)))) if 'f'+s in S else 0. # 1 زوايا، 0 قدم مثبتة
        if w>0:
            fx,ab,ro,kn,pf=S['j'+s](t)+(S['fix'](t) if s=='R' and 'fix' in S else 0);qa=hq*ry(-sg*ab)*rx(-fx)*rz(sg*ro);qb=qa*rx(kn);K1=P[ia]+qa.apply(H[ib]-H[ia]);A1=K1+qb.apply(H[ic]-H[ib]);qf=qb*rx(pf);kp1=K1-(P[ia]+A1)/2;kp1=nz(kp1) if np.linalg.norm(kp1)>.01 else qa.apply([0,-1,0])
        if w<1:
            x,y,z,yw,hl=S['p'+s](t);fq=rz(yw)*rx(hl);piv=np.array([H[it][0],H[it][1],0]);A0=np.array([x,y,z])+fq.apply(H[ic]-piv);kp0=nz(rz(yw).apply([0,-1,0])+hq.apply([sg*S.get('kn',.12),-.5,0]))
            if 'k'+s in S:kp0=nz(np.array(S['k'+s](t)))
        if w==0:T,kp,qf_=A0,kp0,fq
        elif w==1:T,kp,qf_=A1,kp1,qf
        else:T,kp=A0*(1-w)+A1*w,nz(kp0*(1-w)+kp1*w);from scipy.spatial.transform import Slerp;qf_=Slerp([0,1],R.concatenate([fq,qf]))(w)
        l1,l2=d.LEN['l'+s];K,An,pp,o=d.ik(P[ia],T,l1,l2,kp);ov.append(o);f1,f2=d.limb_rest(ia,ib,ic,np.array([0,-1.,0]));Q[ia]=R.from_matrix(fr(K-P[ia],pp)@f1.T);Q[ib]=R.from_matrix(fr(An-K,pp)@f2.T);P[ib]=K;P[ic]=An;Q[ic]=qf_;P[it]=An+qf_.apply(H[it]-H[ic]);Q[it]=qf_*rx(-max(0,S['p'+s](t)[4])*.7*(1-w)) if w<1 else qf_
    return Q,P,ov
import kicks,touches
SPEC=lambda n:(touches if n in touches.NAMES else kicks).SPEC(n)
from scipy.optimize import least_squares
def make(n):
    S=SPEC(n);TT=np.arange(S['t0'],S['t1']+1e-6,1/60)
    if 'ball' in S: # عند الزمن 0: وسط القدم خلف الكرة تماماً. التصحيح يدخل ويخرج بنعومة
        B=np.array(S['ball'],float);tg=B+np.array(S.get('off',(0,.13,.02)));W=lambda t:float(sm(-.15,-.01)(t)*(1-sm(.03,.26)(t)))
        def F(x):
            S['fix']=lambda t:np.array([x[0],x[1],0,x[2],0])*W(t);Q,P,_=pose(S,0.);return np.r_[((P[I['footR']]+P[I['toeR']])/2-tg)*20,x*np.array([.03,.03,.03])]
        x=least_squares(F,[0,0,0]).x;F(x);print(n,'تصحيح',x.round(1))
    lo=np.zeros(len(TT)) # لا تدخل القدم الأرض
    for _ in range(3):
        S['up_']=lambda t:float(np.interp(t,TT,lo));L=np.array([-min(0,d.low(*pose(S,t)[:2]).min()+.012) for t in TT]);lo=np.convolve(np.pad(lo+L,3,'edge'),np.ones(7)/7,'valid') if L.max()>.01 else lo
    T=np.arange(S['t0'],S['t1']+1e-6,1/60);return S,T,[pose(S,t) for t in T]
if __name__=='__main__':
    for n in sys.argv[1:]:
        S,T,F=make(n);ov=np.array([f[2] for f in F]);lo=np.array([d.low(f[0],f[1]).min() for f in F])*100;PP=np.array([f[1] for f in F])
        print(n,'مدى زائد سم (ذراع ي/يم، ساق ي/يم)',(ov.max(0)*100).round(),'عند',T[ov.argmax(0)].round(2),'أخفض',lo.min().round(),'عند',T[lo.argmin()].round(2))
        if 'ball' in S:k=int(np.abs(T).argmin());A,B=PP[k][I['footR']],PP[k][I['toeR']];v=np.gradient(PP[:,I['footR']],T,axis=0);print('  القدم عند الكرة',A.round(2),B.round(2),'كرة',S['ball'],'سرعتها',v[k].round(1),'أقصى',np.linalg.norm(v,axis=1).max().round(1))
        np.savez(d.D+n+'.npz',T=T,Q=np.array([[q.as_quat() for q in f[0]] for f in F]),P=PP,B=np.array(S.get('ball',(0,-9,.11))),ball=np.array([S['bp'](t) if 'bp' in S else (0,-30,.11) for t in T]),land=0)
        I0=[R.identity()]*len(d.N);O=os.environ.get('OUT',d.D);json.dump({'src':'blender / '+n,'fps':60,'names':[a for a,_ in NM],'rest':frame(I0,H),'frames':[frame(f[0],f[1]) for f in F],'zero':float(-S['t0'])},open(O+'/b_'+n+'.json','w'),separators=(',',':'))
