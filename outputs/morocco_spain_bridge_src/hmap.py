import numpy as np, math, json
from PIL import Image
def load(Z):
    Z,xa,xb,ya,yb=map(int,open(f'tiles/range{Z}.txt').read().split())
    mos=np.zeros(((yb-ya)*256,(xb-xa)*256),np.float32)
    for x in range(xa,xb):
        for y in range(ya,yb):
            a=np.asarray(Image.open(f'tiles/{Z}_{x}_{y}.png').convert('RGB')).astype(np.float32)
            mos[(y-ya)*256:(y-ya+1)*256,(x-xa)*256:(x-xa+1)*256]=a[...,0]*256+a[...,1]+a[...,2]/256-32768
    return Z,xa,ya,mos
lon0,lat0=-5.6,35.95; kx=math.cos(math.radians(lat0))*111.32; kz=110.57
DX=0.25; X=np.arange(-98,98+1e-6,DX); ZZ=np.arange(-64,64+1e-6,DX)
gx,gz=np.meshgrid(X,ZZ)
lon=lon0+gx/kx; lat=lat0-gz/kz
def grid(Zl):
    global mos
    Z,xa,ya,mos=load(Zl); n=2**Z
    px=((lon+180)/360*n-xa)*256; py=((1-np.arcsinh(np.tan(np.radians(lat)))/math.pi)/2*n-ya)*256
    return samp(px,py)
def samp(px,py):
    x0=np.floor(px).astype(int); y0=np.floor(py).astype(int); fx=px-x0; fy=py-y0
    g=lambda yy,xx: mos[np.clip(yy,0,mos.shape[0]-1),np.clip(xx,0,mos.shape[1]-1)]
    return (g(y0,x0)*(1-fx)*(1-fy)+g(y0,x0+1)*fx*(1-fy)+g(y0+1,x0)*(1-fx)*fy+g(y0+1,x0+1)*fx*fy)
land=grid(11); sea=grid(9)
H=np.where(land>1.0, land, np.minimum(sea, -3.0)).astype(np.float32)
H.tofile('height.bin'); json.dump({'nx':len(X),'nz':len(ZZ),'x0':float(X[0]),'z0':float(ZZ[0]),'dx':DX},open('height.json','w'))
print(H.shape,H.min(),H.max())
def prof(a,b,N=300):
    s=np.linspace(0,1,N); x=a[0]+(b[0]-a[0])*s; z=a[1]+(b[1]-a[1])*s
    i=(x-X[0])/DX; j=(z-ZZ[0])/DX
    i0=np.floor(i).astype(int); j0=np.floor(j).astype(int); fi=i-i0; fj=j-j0
    return (H[j0,i0]*(1-fi)*(1-fj)+H[j0,i0+1]*fi*(1-fj)+H[j0+1,i0]*(1-fi)*fj+H[j0+1,i0+1]*fi*fj)
pn=prof((12.017,-11.056),(13.639,3.507)); ps=prof((-13.964,14.896),(-14.044,-12.176))
print('narrow min',pn.min(),'sill min',ps.min())
json.dump({'narrow':[round(float(v),1) for v in pn],'sill':[round(float(v),1) for v in ps]},open('profiles.json','w'))
