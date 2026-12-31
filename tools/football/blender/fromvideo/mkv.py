# mkv.py va|vb|vc|vd|ve|parry : من نقاط الفيديو إلى هيكل الحارس، ثم ملف الحركة بصيغة اللعبة. كلها إلى يساره
import sys,os,json,numpy as np
sys.path.insert(0,'/home/user/amine22/tools/football/blender');os.environ.setdefault('BL','/tmp/work/bl')
import retarget as rt,dive as d,saves as sv
from dive import curve,nz,R
K=rt.K;c=sys.argv[1];OUTN=dict(va='fly',vb='slide',vc='claw',vd='kick',ve='palm',parry='parry')[c]+os.environ.get('SF','')
# k صور الإعادة في الثانية الحقيقية، c0 صورة اللمس، off ترك القدمين للأرض، land هبوط الجسم، hand لمس اليدين للعشب (كلها أرقام صور، بعد العكس)
CF=dict(va=dict(k=90,c0=75,cam='f',off=dict(L=64,R=82),last='R',land=109,hand=dict(L=106,R=121),grip=dict(L=.8,R=.8),vel=(2.7,-.35),slide=.14,yaw=0,lie=(.60,.78),T1=1.3),
 vb=dict(lead=.24,k=80,c0=52.5,cam='b',off=dict(L=36,R=41),last='R',land=46,hand=dict(L=57,R=66),grip=dict(L=.8,R=0),vel=(2.5,-.25),slide=.22,yaw=0,lie=(.58,.76),T1=1.4),
 vc=dict(k=128,c0=75,cam='b',off=dict(R=52,L=73),last='L',land=75+128*.46,hand=dict(L=75+128*.44,R=75+128*.56),grip=dict(L=0,R=.85),vel=(2.4,-.2),slide=.13,yaw=0,lie=(.66,.82),T1=1.4),
 vd=dict(k=74,c0=42,cam='b',off=dict(R=35,L=39.5),last='L',land=67,hand=dict(L=69,R=78),grip=dict(L=0,R=.8),vel=(2.6,-.3),slide=.13,yaw=0,lie=(.62,.8),T1=1.4),
 ve=dict(k=80,c0=56.5,cam='f',mir=1,off=dict(L=999,R=998),last='L',land=9999,hand=dict(L=9999,R=9999),grip=dict(L=.85,R=0),vel=(0,0),slide=.1,yaw=0,lie=None,T1=1.3),
 parry=dict(k=81,c0=20.5,off=dict(L=23.5,R=27.5),last='R',land=38,hand=dict(L=37,R=40),grip=dict(L=.8,R=.8),vel=(2.3,-.25),slide=.13,yaw=0,lie=(.60,.80),T1=1.4,prop=((-2,.15,.26,.45,.7,2),(.25,.25,.28,.22,.12,.0))))
SW=[1,0,3,2,5,4,7,6,9,8,11,10,13,12,14,16,15]
def cam2rig(X,cam):return np.stack([X[...,0],X[...,2],-X[...,1]],-1) if cam=='f' else np.stack([-X[...,0],-X[...,2],-X[...,1]],-1)
def mirror(X):return (X*[-1,1,1])[:,SW]
def load(c):
    if c=='parry':q=np.load(os.environ.get('FD','')+'parry_X.npz');return mirror(q['X']),q['f'].astype(float)
    q=np.load(os.environ.get('FD','')+c+'_fit.npz');X=cam2rig(q['X'],CF[c]['cam'])
    if CF[c]['cam']=='b' or CF[c].get('mir'):X=mirror(X)
    return X,q['f'].astype(float)
def pts(P,Q=None):
    ix=lambda n:P[d.I[n]];o=[ix(a+s) for a in('arm','fore','hand','thigh','shin','foot','toe') for s in 'LR'];o=[*o,ix('head'),ix('handL'),ix('handR')];return np.array(o)
def rig(n,t):
    z=np.load(d.D+n+'.npz');i=int(np.abs(z['T']-t).argmin());return pts(z['P'][i])
def export(n,tt,o,B,T1):
    I0=[d.R.identity()]*len(d.N);rest=sv.frame(I0,d.H);O=os.environ.get('OUT',d.D)
    json.dump({'src':'blender / '+n,'fps':60,'names':[a for a,_ in sv.NM],'rest':rest,'frames':[sv.frame(q,p) for q,p in o[::2]],'zero':float(-tt[0])},open(O+'/b_'+n+'.json','w'),separators=(',',':'))
H0=lambda X:X-(X[:,[K[23]]]+X[:,[K[24]]])/2
if __name__=='__main__':
    C=CF[c];X,f=load(c);X=H0(X);k=C['k'];sec=lambda x:(x-C['c0'])/k;t=sec(f);RD=H0(rig('mid2',-1.4)[None])[0];LY=H0(rig('mid2',.9)[None])[0]
    if C['yaw']:X=R.from_euler('z',C['yaw'],degrees=True).apply(X.reshape(-1,3)).reshape(X.shape)
    # الاستعداد قبل اللقطة
    lead=C.get('lead',.2);t0=t[0];a=[-1.6,-1.1,min(t0-lead-.12,-.45),min(t0-lead,-.36)];pre=[RD]*4
    if t0>-.1:a[-1]=t0-.16
    m=t<9
    if c=='vb':m=t<=.34
    X,t=X[m],t[m];post=[];tq=[]
    if c=='vc': # الهبوط غير ظاهر في اللقطة: من هبوط اللقطة الرابعة
        Y,g=load('vd');Y=H0(Y)
        for tm,fr in((.40,61),(.46,66),(.52,71)):post.append(Y[int(fr-g[0])]);tq.append(tm)
    if C['lie']:
        post+=[LY,LY,LY];tq+=[C['lie'][1],C['lie'][1]+.12,1.7]
    else: # على ركبتيه ثم ينهض
        E=X[-1];post+=[E,RD*.55+E*.45,RD,RD];tq+=[t[-1]+.10,.68,.98,1.7]
    X=np.concatenate([pre,X,post]);t=np.concatenate([a,t,tq]);print('أزمنة',t.round(2)[[0,1,2,3,4,-4,-3,-2,-1]])
    off={s:sec(v) for s,v in C['off'].items()};land=sec(C['land']) if C['land']<9000 else 99.;hand={s:sec(v) if v<9000 else 99. for s,v in C['hand'].items()}
    ft={s:X[:,K[31 if s=='L' else 32]]-X[:,K[27 if s=='L' else 28]] for s in 'LR'};yaw={};heel={};pt={}
    for s,sg in(('L',1),('R',-1)):
        e=min(off[s],.4);w=(t>-.42)&(t<=e+.001);v=ft[s][w].mean(0) if w.any() else np.array([sg*.25,-1,0]);y=np.clip(np.degrees(np.arctan2(v[0],-v[1])),-75,75);y0=sg*14;yaw[s]=curve((-1.6,y0),(min(-.5,e-.3),y0),(min(-.2,e-.08),y),(1.7,y))
        heel[s]=curve((-1.6,2),(e-.24,3),(e-.1,14),(e,44),(e+.05,56)) if off[s]<5 else curve((-1.6,2),(-.2,4),(0,16),(.3,38),(.5,30),(.95,2));pt[s]=curve((-1,30),(e+.08,42),(max(.45,e+.2),32),(1.2,30))
    B=[np.array([.9,-.8,1.2])];VI=np.array([1.5,24.,1.4]);VO=dict(va=(4,-5,1),vb=(5,-3,1.5),vc=(4.5,5,3),vd=(3.5,-5,2.5),ve=(.6,6,5.5),parry=(.8,-4,8.2))[c]
    def ball(x):
        if x<=0:p=B[0]+VI*max(x,-.4);p[2]=max(p[2]-4.9*x*x,.11);return p
        p=B[0]+np.array(VO)*x;p[2]=max(p[2]-4.9*x*x,.11);return p
    bz=lambda x:curve((-1.6,16),(-.2,16),(0,-6),(.12,-5),(.3,10),(1.6,18))(x)
    far=np.array([6.,-9.,1.6]);lk=lambda x:ball(x)*(1-rt.step(.08,.25)(x))+far*rt.step(.08,.25)(x)
    opt=dict(look=lk,vel=np.array(C['vel']),hand=hand,ball0=B[0],land=land,off=off,last=C['last'],slide=C['slide'],smooth=1.0,bend=bz,yaw=yaw,heel=heel,pt=pt,ready=0,flat=(),**({'prop':C['prop']} if 'prop' in C else {}))
    both=C['grip']['L']>0 and C['grip']['R']>0
    for it in range(3):
        opt['ball0']=B[0];opt['grip']=dict(L=0,R=0) if it==0 else C['grip'];tt,o,r=rt.build(X,t,opt,-1.6,C['T1']);i=int(np.argmin(abs(tt)));Q,P=o[i];hl,hr=P[d.I['handL']],P[d.I['handR']];cq=Q[d.I['chest']]
        if it<2:
            if both:B[0]=(hl+hr)/2+.05*nz(cq.apply([0,-.6,1.]))+.09*cq.apply([0,-1,0])
            else:s='L' if C['grip']['L'] else 'R';W=P[d.I['hand'+s]];B[0]=W+.175*nz(nz(W-P[d.I['fore'+s]])*.75+np.array([0,-.65,.25]))
            B[0][2]=max(B[0][2],.115)
    PP=np.array([p for _,p in o]);QQ=np.array([[a.as_quat() for a in w] for w,_ in o])
    print(c,OUTN,'كرة',B[0].round(2),'حوض',[r[int(np.argmin(abs(tt-x)))].round(2).tolist() for x in(-.3,0,.3,.9)],'أخفض',round(min(d.low(q,p).min() for q,p in o[::12])*100),'سم')
    np.savez(d.D+OUTN+'.npz',T=tt,Q=QQ,P=PP,B=B[0],ball=np.array([ball(x) for x in tt]),land=min(land,1));export(OUTN,tt,o,B[0],C['T1'])
