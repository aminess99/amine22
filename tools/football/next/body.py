# يبني جسم لاعب من بيانات MakeHuman (CC0): جسم + قميص + شورت + جوارب + حذاء + شعر
from mh import *
mb,base=pack('base.pack'); mt,tg=pack('targets.pack')
V0=base['positions'].reshape(-1,3).astype(np.float64)
_t={}
def target(n): # الفهارس والإزاحات مخزنة كفروق تراكمية (16 بت)
    if n not in _t:
        o,c,s=mt['targets'][n]; cu=lambda a:np.cumsum(a.astype(np.int64)).astype(np.uint16); i=cu(tg['idx'][o:o+c]).astype(int)
        f=lambda a:cu(tg[a+'lo'][o:o+c].astype(np.uint16)|(tg[a+'hi'][o:o+c].astype(np.uint16)<<8)).astype(np.int16)*s
        _t[n]=i,np.stack([f('x'),f('y'),f('z')],1)
    return _t[n]
def shape(mix):
    v=V0.copy()
    for n,w in mix.items():
        if n not in mt['targets']: print('missing',n); continue
        i,d=target(n); np.add.at(v,i,d*w)
    return v
def fit(p,v):
    m,a=pack(p); r=a['refs'].reshape(-1,3).astype(int); w=a['weights'].reshape(-1,3); o=a['offsets'].reshape(-1,3)
    s=np.array([abs(v[x[0]][k]-v[x[1]][k])/x[2] for k,x in enumerate(m['scale'])]) if m.get('scale') else 1
    P=(v[r]*w[...,None]).sum(1)+o*s
    fs=a['faceSizes']; fv=a['faceVerts']; fu=a['faceUVs']; uv=a['uvs'].reshape(-1,2); T=[];k=0
    for n in map(int,fs):
        q=[(fv[k+j],fu[k+j]) for j in range(n)]; k+=n
        for j in range(1,n-1): T.append([q[0],q[j],q[j+1]])
    return m,P,np.array(T),uv,r,w,a['deleteVerts']
