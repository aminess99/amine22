from build import *
import base64
def rot(a,b):
    a=a/np.linalg.norm(a);b=b/np.linalg.norm(b);c=np.cross(a,b);d=a@b;K=np.array([[0,-c[2],c[1]],[c[2],0,-c[0]],[-c[1],c[0],0]]);return np.eye(3)+K+K@K/(1+d)
dn=np.array([0,-1.,0]); BR=[np.eye(3) for _ in B]
for s in 'LR':
    for a,b in(('arm','fore'),('fore','hand'),('thigh','shin'),('shin','foot')): BR[ix[a+s]]=rot(dn,jt[ix[b+s]]-jt[ix[a+s]])
    BR[ix['hand'+s]]=BR[ix['fore'+s]]
off=[(BR[p].T@(jt[i]-jt[p])) if p>=0 else np.zeros(3) for i,p in enumerate(par)]
r=np.radians
def Rx(a):c,s=np.cos(r(a)),np.sin(r(a));return np.array([[1,0,0],[0,c,-s],[0,s,c]])
def Ry(a):c,s=np.cos(r(a)),np.sin(r(a));return np.array([[c,0,s],[0,1,0],[-s,0,c]])
def Rz(a):c,s=np.cos(r(a)),np.sin(r(a));return np.array([[c,-s,0],[s,c,0],[0,0,1]])
def fk(p):
    g=lambda k:p.get(k,0); L=[np.eye(3) for _ in B]; L[0]=Ry(g('hy'))@Rx(g('hx')); L[1]=Rx(g('sx')*.5)@Rz(g('sz')*.5); L[2]=Rx(g('sx')*.5)@Rz(g('sz')*.5)@Ry(g('sy')); L[4]=Rx(g('nx'))@Ry(g('ny'))
    for s,m in(('L',1),('R',-1)):
        el=max(0,max(g('aB'+s),abs(g('aF'+s))*.9)-50)*.24; L[ix['clav'+s]]=Rz(m*el); L[ix['arm'+s]]=Rx(-g('aF'+s))@Rz(m*(g('aB'+s)))@Ry(-m*g('aT'+s)); L[ix['fore'+s]]=Rx(-g('e'+s)); L[ix['thigh'+s]]=Rx(-g('f'))@Rz(m*g('b')); L[ix['shin'+s]]=Rx(g('k'))
    R=[];T=[]
    for i,q in enumerate(par):
        if q<0:R.append(L[0]);T.append(jt[0])
        else:R.append(R[q]@L[i]);T.append(T[q]+R[q]@off[i])
    return [(R[i]@BR[i].T,T[i]-R[i]@BR[i].T@jt[i]) for i in range(len(B))]
def pose(m,X):
    P=np.zeros_like(m.P)
    for i,(R,t) in enumerate(X): P+=m.W[:,i,None]*(m.P@R.T+t)
    return P
S=dict(aBL=10,aBR=10,eL=18,eR=18,b=4)
PO=[(S,dict(aFL=165,aFR=160,aBL=25,aBR=28,eL=25,eR=20,nx=-12,sx=-6,b=4)),
 (dict(aFL=46,aFR=46,aBL=4,aBR=4,aTL=34,aTR=34,eL=88,eR=88,b=3),dict(aFL=70,aFR=70,aBL=24,aBR=24,aTL=0,aTR=0,eL=92,eR=92,b=4,nx=-6)),
 (dict(S,sy=14,ny=-10),dict(aFR=172,aBR=14,eR=12,aBL=14,eL=70,sy=10,nx=-12,b=5)),
 (dict(aFL=20,aFR=20,aTL=64,aTR=64,eL=98,eR=98,aBL=8,aBR=8,b=4),dict(aFL=120,aFR=120,aBL=40,aBR=40,eL=80,eR=80,nx=-8,b=6)),
 (dict(S,f=78,k=84,sx=14,aFL=36,aFR=36,eL=46,eR=46,b=8),dict(aFL=168,aFR=60,aBL=20,aBR=30,eL=14,eR=80,sz=6,b=5)),
 (dict(S,sz=-4,ny=16),dict(aFL=150,aFR=150,aBL=44,aBR=44,eL=14,eR=14,sx=-8,nx=-16,b=7)),
 (dict(S,f=80,k=86,sx=18,aFL=40,aFR=40,eL=70,eR=70,aTL=20,aTR=20,b=9),dict(aFL=130,aFR=140,aBL=8,aBR=8,eL=110,eR=112,aTL=20,aTR=20,nx=-4,b=5)),
 (dict(aFL=30,aFR=6,aBL=14,aBR=12,eL=110,eR=20,b=4,sy=-10),dict(aFL=172,aFR=172,aBL=8,aBR=8,eL=52,eR=52,nx=-10,b=4))]
WHO=[('male_casualsuit04','short04','skin_young_caucasian_male','dye'),('male_casualsuit02','long01','skin_young_caucasian_female','dye'),('male_casualsuit02','short02','skin_young_african_male','dye'),('male_casualsuit06','afro01','skin_young_african_male','dye'),('male_casualsuit03','short02','skin_middleage_caucasian_male',''),('male_casualsuit04','ponytail01','skin_young_asian_female','dye'),('male_casualsuit05','short04','skin_old_caucasian_male',''),('male_casualsuit06','bob01','skin_young_african_female','dye')]
out=[]
b64=lambda a:base64.b64encode(a.tobytes()).decode()
for w,(of_,ha,sk,mode) in enumerate(WHO):
    P0=[]
    for f in(0,1):
        X=fk(PO[w][f]); parts=[]
        for file,part,tex,rgba in((f'outfit_{of_}',4,f'outfit_{of_}'+('_dye' if mode else '')+'.jpg',0),('body_male1591',0,sk+'.jpg',0),(f'hair_{ha}',9,f'hair_{ha}.png',1)):
            m=prox('proxies/'+file+'.pack',part)
            if part==0: m.keep((m.P[:,1]>5.1)&(np.abs(m.P[:,0])<1.2)|(m.W[:,[ix[n+s] for n in('fore','hand') for s in 'LR']].sum(1)>.5)|(m.W[:,[ix['armL'],ix['armR']]].sum(1)>.5)&(by(armt,m.P)>.42))
            P=pose(m,X); lo=-8.3 if PO[w][f].get('f',0)<40 else -5.6
            parts.append(dict(c=b64((np.where((m.P[:,1:2]<1.0)&(part==4)&bool(mode),np.array([[.16,.2,.3]]),1.)*np.ones((len(m.P),3))).astype('<f4')),p=b64(((P-[0,lo,0])/10).astype('<f4')),n=b64(nrm(P,m.F).astype('<f4')),u=b64(m.uv.astype('<f4')),i=b64(m.F.astype('<u4')),t=tex,a=rgba,h=ha in('short04',) and 0))
        out.append(parts)
json.dump(out,open('crowd.json','w'))
