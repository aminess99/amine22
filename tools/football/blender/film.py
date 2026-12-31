# film.py لقطة من إلى : يصور جزءاً من لقطة
import sys;sys.path.insert(0,__file__.rsplit('/',1)[0])
from scene import *
from scipy.ndimage import gaussian_filter1d as gf
S_={'A':(-1.25,1.55,1.),'B':(-.40,.60,.3),'C':(-.22,.42,.3)}
k,a,b=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]);t0,t1,sp=S_[k];n=int((t1-t0)/sp*30)
sc,arm,cam,T,P,ball=build();sc.cycles.samples=int(sys.argv[4]) if len(sys.argv)>4 else 20;sc.render.resolution_x=960;sc.render.resolution_y=540;sc.cycles.denoising_quality='FAST';sc.cycles.adaptive_threshold=.05;sc.view_settings.exposure=.25
sc.render.use_motion_blur=True;sc.render.motion_blur_shutter=1.6 if k=='A' else .5
sc.render.image_settings.file_format='JPEG';sc.render.image_settings.quality=95
hx=gf(P[:,0,0],24 if k=='A' else 14,mode='nearest');hz=gf(P[:,0,2],30,mode='nearest')
a0=time.time()
for f in range(a,min(b,n)):
    print('t',f,round(time.time()-a0,1));
    t=t0+f/30*sp;x=(t-T[0])*120;i=int(x);sc.frame_set(i,subframe=x-i);h=np.interp(x,range(len(T)),hx);z=np.interp(x,range(len(T)),hz)
    if k=='A':aim(cam,(.6+h*.25,-9.6,2.3),(h*.62+.75,-1.0,1.0),50,9,2.8)
    elif k=='B':aim(cam,(h*.75+1.1,-5.4,.75),(h*.85+.65,-1.2,.72*z+.32),44,4.3,2.)
    else:aim(cam,(5.0,-3.9,1.15),(h*.85+.75,-1.3,.7*z+.38),52,float(np.hypot(5-h-.6,2.6)),2.)
    sc.render.filepath=D+'f/%s%04d.jpg'%(k,f);bpy.ops.render.render(write_still=True)
print('T',k,n,time.time()-a0)
