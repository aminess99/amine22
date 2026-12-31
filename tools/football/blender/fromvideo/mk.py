import sys,os,numpy as np
sys.path.insert(0,'/home/user/amine22/tools/football/blender');os.environ['BL']='/tmp/work/bl'
import retarget as rt,dive as d
from dive import curve,nz,R
q=np.load('fit3.npz');X=q['X'];X=np.stack([-X[...,2],X[...,0],-X[...,1]],-1);f=np.arange(1,59);k=81.;t=(f-20.5)/k;K=rt.K
A=np.array([[0,0,-1.],[1,0,0],[0,-1,0]]);RG,RF,RL=[q[a]@A.T for a in('Rg','Rf','Rl')]
# الاتجاه الرأسي: قوائم المرمى عمودية في الصور
M=np.array([RG[0],RL[0],.4*RF[0]]);w_,U=np.linalg.eigh(M.T@M+.02*(np.eye(3)-np.outer([0,0,1.],[0,0,1.])));up=U[:,0]*np.sign(U[2,0]);print('الرأسي',up.round(3));ax=np.cross(up,[0,0,1.]);UPR=R.from_rotvec(ax/np.linalg.norm(ax)*np.arcsin(np.linalg.norm(ax)));X=UPR.apply(X.reshape(-1,3)).reshape(X.shape);RG,RF,RL=[a@UPR.as_matrix().T for a in(RG,RF,RL)]
sx=(X[:6,K[11]]-X[:6,K[12]]+X[:6,K[23]]-X[:6,K[24]]).mean(0);yw=np.degrees(np.arctan2(sx[1],sx[0]));print('اتجاه البداية',yw.round(1));DY=float(sys.argv[1]) if len(sys.argv)>1 else 0;X=R.from_euler('z',-yw+DY,degrees=True).apply(X.reshape(-1,3)).reshape(X.shape)
fx=R.from_euler('z',-yw+DY,degrees=True)
np.savez('cams.npz',**{a:b@fx.as_matrix().T for a,b in zip('gfl',(RG,RF,RL))});print([a[:,2].round(2).tolist() for a in(RG,RF,RL)])
np.savez('parry_X.npz',X=X,f=f)
if len(sys.argv)>2:sys.exit()
# وضع الاستعداد قبل اللقطة، ونزول الرجل بعدها (من اللقطة المباشرة)
S0=X[:3].mean(0);pre=[];tp=[]
for a,c in((-1.6,0),(-.9,0),(-.6,.0),(-.42,.0),(-.30,.0)):pre.append(S0);tp.append(a)
E=X[-3:].mean(0).copy();E2=E.copy()
def setd(Y,a,b,v):Y[K[b]]=Y[K[a]]+nz(np.array(v))*.4
post=[];tq=[]
hx=nz(E[K[23]]-E[K[24]]);sp=nz((E[K[11]]+E[K[12]]-E[K[23]]-E[K[24]])/2)
for a,u in((.53,.15),(.62,.6),(.74,1.),(1.6,1.)):
    Y=E.copy()
    for h,kn,an in((23,25,27),(24,26,28)):
        o1=nz(E[K[kn]]-E[K[h]]);o2=nz(E[K[an]]-E[K[kn]]);z=.10 if h==23 else -.02;g1=nz(-sp*[1,1,0]*1.+[0,-.25,z]);g2=nz(-sp*[1,1,0]+[0,.05,z*.3]);Y[K[kn]]=Y[K[h]]+nz(o1*(1-u)+g1*u)*.42;Y[K[an]]=Y[K[kn]]+nz(o2*(1-u)+g2*u)*.42
        Y[K[an+4]]=Y[K[an]]+(E[K[an+4]]-E[K[an]])
    post.append(Y);tq.append(a)
X=np.concatenate([pre,X,post]);t=np.concatenate([tp,t,tq])
B=[np.array([-1.5,-1.,1.5])];VI=np.array([-2.,24.,2.2]);VO=np.array([-.8,-4.,8.2])
def ball(x):
    if x<=0:
        y=max(x,-.34);p=B[0]+VI*(1-.25*y)*y;p[2]=max(B[0][2]+VI[2]*y-4.9*y*y,.11);return p
    p=B[0]+VO*x;p[2]=max(B[0][2]+VO[2]*x-4.9*x*x,.11);return p
far=np.array([-6.,-9.,2.6]);lk=lambda x:ball(x)*(1-rt.step(.05,.2)(x))+far*rt.step(.05,.2)(x)
opt=dict(flat=('thR','shR'),look=lk,vel=np.array([-2.3,-.25]),hand={'L':(40-20.5)/k,'R':(37-20.5)/k},prop=((-2,.15,.26,.45,.7,2),(.25,.25,.28,.22,.12,.1)),ball0=B[0],land=(38-20.5)/k,off={'L':(27.5-20.5)/k,'R':(23.5-20.5)/k},slide=.13,smooth=1.2,bend=curve((-1.6,16),(-.2,16),(0,-4),(.1,-6),(.2,8),(.4,16),(1.6,18)),
 yaw={'L':curve((-1.6,14),(-.1,16),(.05,30)),'R':curve((-1.6,-14),(-.15,-18),(-.05,-34))},heel={'L':curve((-1.6,2),(-.12,4),(-.03,22),(.05,48),(.09,60)),'R':curve((-1.6,2),(-.16,3),(-.06,12),(.0,34),(.04,52))},pt={'L':curve((-1,30),(.08,42),(.2,38),(.42,16),(.7,30)),'R':curve((-1,30),(.08,45),(.42,28),(.7,30))})
for it in range(3):
    opt['ball0']=B[0];opt['grip']=dict(L=0,R=0) if it==0 else dict(L=.8,R=.8)
    tt,o,r=rt.build(X,t,opt,-1.6,1.4);i=int(np.argmin(abs(tt)));P=o[i][1];hl,hr=P[d.I['handL']],P[d.I['handR']];cq=o[i][0][d.I['chest']];
    if it<2:B[0]=(hl+hr)/2+.05*nz(cq.apply([0,-.6,1.]))+.09*cq.apply([0,-1,0])
print('الكرة',B[0].round(2),'الحوض أول/لمس/هبوط/آخر',[r[int(np.argmin(abs(tt-x)))].round(2).tolist() for x in(-.3,0,.19,1.)])
OF=np.array([-1.4,-1.35,0]);PP=np.array([p for _,p in o]);QQ=np.array([[a.as_quat() for a in w] for w,_ in o]);np.savez(os.environ['BL']+'/parry.npz',T=tt,Q=QQ,P=PP+OF,B=B[0]+OF,ball=np.array([ball(x) for x in tt])+OF,land=opt['land'])
v=np.linalg.norm(np.gradient(PP,tt,axis=0),axis=2)
for n in('hips','head','handL','handR','footL','footR'):print(n,'أقصى سرعة %.1f عند %.2f'%(v[:,d.I[n]].max(),tt[v[:,d.I[n]].argmax()]))
