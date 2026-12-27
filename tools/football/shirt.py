import numpy as np,sys
from PIL import Image,ImageFilter
from mh import A
im=Image.open(A+'textures/outfit_male_casualsuit04_dye.jpg').convert('L'); s=im.size[0]; im=im.crop((0,0,s,int(s*.4))).resize((1024,410),Image.LANCZOS); L=np.asarray(im,float)/255
yy,xx=np.mgrid[0:410,0:1024]; logo=((xx-571)**2+(yy-170)**2)<66**2
trim=np.clip((L-.90)/.07,0,1)*(~logo); col=np.clip((.74-L)/.08,0,1)*(yy<120)
rng=np.random.default_rng(4)
def noise(w,h,sx,sy):
    n=Image.fromarray((rng.random((max(2,int(h/sy)),max(2,int(w/sx))))*255).astype('uint8')).resize((w,h),Image.BICUBIC); return np.asarray(n,float)/255
f=np.zeros_like(L)
for sx,sy,a in((46,190,.5),(26,120,.3),(90,60,.35),(14,46,.12)):
    n=noise(1400,410,sx,sy); sh=(yy*.18).astype(int); n=n[yy,(xx+sh)%1400]; f+=a*(1-np.abs(2*n-1)*1.6)
f=(f-f.mean())/f.std(); y=yy/410; fold=1+np.clip(f,-2.2,2.2)*.055*(.45+.75*y); fab=1+(noise(1024,410,2,2)-.5)*.05
R=np.clip(.86*fold*fab,0,1)
Image.fromarray((np.stack([R,trim,col],2)*255).astype('uint8')).save(sys.argv[1]+'/shirt.webp',quality=86,method=6)
