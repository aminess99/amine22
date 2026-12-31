# cmp.py g|f|l|s من إلى [عينات] : نفس زاوية كاميرا الفيديو الأصلي (من CAMS) لمقارنة التصدي جنباً إلى جنب
import sys;sys.path.insert(0,__file__.rsplit('/',1)[0])
from scene import *
from scipy.ndimage import gaussian_filter1d as gf
C=np.load(os.environ['CAMS']);k,a,b=sys.argv[1],int(sys.argv[2]),int(sys.argv[3])
sc,arm,cam,T,P,ball=build(os.environ.get('MO','parry.npz'),k!='f');sc.cycles.samples=int(sys.argv[4]) if len(sys.argv)>4 else 14
RS=int(os.environ.get('RES','100'));sc.render.resolution_percentage=RS;sc.cycles.max_bounces=1;sc.cycles.diffuse_bounces=1;sc.cycles.glossy_bounces=0;sc.render.threads_mode='FIXED';sc.render.threads=int(os.environ.get('TH','1'))
sc.render.resolution_x,sc.render.resolution_y=(960,540) if k=='s' else (640,640);sc.cycles.denoising_quality='FAST';sc.cycles.adaptive_threshold=.06;sc.view_settings.exposure=.25;sc.render.use_motion_blur=k in 'ls' and not os.environ.get('NB');sc.render.motion_blur_shutter={'g':.5,'f':.5}.get(k,1.6)
sc.render.image_settings.file_format='JPEG';sc.render.image_settings.quality=95
tm={'g':lambda f:(f-20.5)/81,'f':lambda f:(f-62.5)/(81*(1.2 if f>62 else 1.)),'l':lambda f:(f-17.4)/30,'s':lambda f:-.7+f/30}[k];sg={'g':10,'f':12,'l':16,'s':22}[k]
mid=(P[:,0]+P[:,[b_.name for b_ in arm.data.bones].index('chest')])/2;S=gf(mid,sg,axis=0,mode='nearest')
for f in range(a,b):
    t=tm(f);x=(t-T[0])*120;i=int(x);sc.frame_set(i,subframe=x-i);c=np.array([np.interp(x,range(len(T)),S[:,j]) for j in range(3)]);sc.render.motion_blur_shutter=1.6 if k in 'ls' else .5
    if k=='s':aim(cam,(-3.9,-6.6,1.35),(c[0]*.8-.4,-1.4,c[2]*.55+.42),40,float(np.hypot(c[0]+3.9,5.3)),2.8)
    else:
        r=C[k][2];D_,L_,up={'g':(4.7,68,.0),'f':(6.2,92,.0),'l':(8.5,118,.0)}[k];p=c-r*D_;p[2]=max(p[2],.35);aim(cam,p,(c[0],c[1],c[2]+up),L_,D_,2.8)
    sc.render.filepath=D+'f/p%s%04d.jpg'%(k,f);t0_=time.time();bpy.ops.render.render(write_still=True);print('زمن',f,round(time.time()-t0_,1),flush=True)
