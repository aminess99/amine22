import os,subprocess,numpy as np
from PIL import Image,ImageDraw,ImageFont,features
from scipy.ndimage import gaussian_filter1d as gf
B='../bl/f/';W,Hh=1440,800;fp=[l for l in subprocess.run(['fc-list',':lang=ar','file'],capture_output=True,text=True).stdout.split('\n') if l]
F=next((x.split(':')[0] for x in fp if 'Bold' in x),fp[0].split(':')[0] if fp else None);print('raqm',features.check('raqm'),F);ft=ImageFont.truetype(F,38)
def txt(d,xy,s):d.text(xy,s,font=ft,fill=(255,255,255),anchor='mm',**({'direction':'rtl','language':'ar'} if features.check('raqm') else {}))
def ctr(n,off,s):
    P=np.load(n+'_pose.npz')['P'][:,11:29,:2];c=(P.min(1)+P.max(1))/2;return gf(c,s,axis=0,mode='nearest'),off
os.makedirs('out',exist_ok=True);[os.remove('out/'+x) for x in os.listdir('out')];k=0
def put(a,b,t,rep=1,h=720):
    global k
    im=Image.new('RGB',(W,Hh),(14,20,28));w2=W//2
    for i,x in enumerate((a,b)):
        x=x.resize((w2-4,int(x.height*(w2-4)/x.width)),Image.LANCZOS);im.paste(x,(i*w2+(4 if i else 0),80+(720-x.height)//2))
    d=ImageDraw.Draw(im);txt(d,(w2//2,40),'اللقطة الأصلية');txt(d,(w2+w2//2,40),'لاعبنا في Blender');txt(d,(w2,772),t) if h<720 else None
    for _ in range(rep):im.save(f'out/{k:04d}.jpg',quality=95);k+=1
def crop(p,c,w,h):
    g=Image.open(p).convert('RGB');x0=min(max(c[0]-w/2,0),1280-w);y0=min(max(c[1]-h/2,0),720-h);return g.crop((int(x0),int(y0),int(x0+w),int(y0+h)))
cg,_=ctr('fg',1,7);cf,_=ctr('ff',41,6)
for rep in(1,2):
    for f in range(1,59):put(crop(f'fg/{f:03d}.png',cg[f-1]+[60,0],660,660),Image.open(B+f'pg{f:04d}.jpg'),'',rep)
    if rep==1:put(crop('fg/058.png',cg[57]+[60,0],660,660),Image.open(B+'pg0058.jpg'),'',12)
for rep in(1,2):
    for f in range(41,97):put(crop(f'ff/{f:03d}.png',cf[f-41],270,270),Image.open(B+f'pf{f:04d}.jpg'),'',rep)
for rep in(1,1,3):
    for f in range(5,41):
        n=max(1,round(f-3.6));put(crop(f'ff/{n:03d}.png',(450+(n-5)*3,370),400,225),Image.open(B+f'ps{f:04d}.jpg'),'السرعة الحقيقية' if rep==1 else 'إبطاء',rep,405)
print(k/30,'ثانية')
subprocess.run('ffmpeg -loglevel error -y -framerate 30 -i out/%04d.jpg -c:v libx264 -pix_fmt yuv420p -crf 18 -movflags +faststart ../keeper-parry-compare.mp4',shell=True,check=True)
