# قراءة الملف الخام الذي يكتبه dump.mjs، وتحويله إلى محاور العالم (متر، y للأعلى، z للأمام)
import numpy as np,json,struct
T=dict(Float32Array='<f4',Uint16Array='<u2'); W=lambda a:np.stack([a[...,0],a[...,2],-a[...,1]],-1)
EXP=dict(blink=dict(AK_09_EyeBlinkLeft=1,AK_10_EyeBlinkRight=1),smile=dict(HB_07_MouthSmile=1,AU_06_CheekRaiser=.7),
 shout=dict(AK_25_JawOpen=.95,AU_10_UpperLipRaiser=.4,AU_20_LipStretcher=.35,AU_04_BrowLowerer=.4,AU_07_LidTightener=.3),effort=dict(AU_04_BrowLowerer=.7,AU_20_LipStretcher=.8,AU_25_LipsPart=1,AU_10_UpperLipRaiser=.5,AU_44_Squint=.6,AU_06_CheekRaiser=.4),
 sad=dict(AU_01_InnerBrowRaiser=1,AU_15_LipCornerDepressor=1,AU_17_ChinRaiser=.6,AU_41_LidDroop=.3),wow=dict(AU_01_InnerBrowRaiser=.8,AU_02_OuterBrowRaiser=.9,AU_05_UpperLidRaiser=.8,AK_25_JawOpen=.45),
 angry=dict(AU_04_BrowLowerer=1.1,AU_07_LidTightener=.7,AU_09_NoseWrinkler=.6,AU_24_LipPressor=.7,AU_15_LipCornerDepressor=.35),tired=dict(AU_41_LidDroop=1,AU_01_InnerBrowRaiser=.35,AK_25_JawOpen=.28,AU_15_LipCornerDepressor=.4))
def load(p):
    b=np.memmap(p,np.uint8,'r'); n=struct.unpack('<I',bytes(b[:4]))[0]; J=json.loads(bytes(b[4:4+n])); o=4+n; R={}
    for k,t,l in J['arr']:
        d=np.dtype(T[t]); R[k]=np.frombuffer(b[o:o+l*d.itemsize],d).reshape({'P':(-1,3),'N':(-1,3),'uv':(-1,2),'si':(-1,4),'sw':(-1,4),'M':(-1,J['n'],3)}[k]); o+=l*d.itemsize
    mt=np.zeros(J['n'],int)
    for m,s,c in J['groups']: mt[s:s+c]=m
    nm=[m.split('.')[-1] for m in J['morphs']]; X=np.zeros((J['n'],len(EXP),3))
    for e,(k,v) in enumerate(EXP.items()):
        for a,w in v.items(): X[:,e]+=W(np.asarray(R['M'][nm.index(a)]))*w
    kind=np.array([next((i for i,t in enumerate(('body','head','opacity')) if t in m),3) for m in J['mats']])[mt]
    return dict(name=J['name'],P=W(R['P'])/100,N=W(R['N']),uv=np.array(R['uv']),si=R['si'],sw=R['sw'],X=X/100,mat=mt,kind=kind,mats=J['mats'],bones=[(a,p,np.array(v)/100) for a,p,v in J['bones']])
def index(*cols,q=1e5):
    """رؤوس فريدة من أعمدة مكررة: يرجع (أول رأس لكل فريد، الفهرس)"""
    k=np.concatenate([np.round(np.asarray(c).reshape(len(c),-1)*s).astype(np.int64) for c,s in cols],1); _,f,i=np.unique(k,axis=0,return_index=True,return_inverse=True); return f,i.ravel().reshape(-1,3)
