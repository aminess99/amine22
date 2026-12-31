import sys,os;sys.path.insert(0,'/tmp/work/gkv/lt')
import numpy as np
from PIL import Image,ImageDraw
from scipy.ndimage import map_coordinates
from ai_edge_litert.interpreter import Interpreter
I=Interpreter('tf/pose_landmark_full.tflite',num_threads=4);I.allocate_tensors();IN=I.get_input_details()[0]['index'];OD=I.get_output_details()
def run(im,cx,cy,sz,rot):
    u=(np.arange(256)+.5)/256-.5;X,Y=np.meshgrid(u,u);c,s=np.cos(rot),np.sin(rot);px=cx+(X*c-Y*s)*sz;py=cy+(X*s+Y*c)*sz
    a=np.stack([map_coordinates(im[...,k],[py,px],order=1,cval=0) for k in range(3)],-1).astype(np.float32)/255
    I.set_tensor(IN,a[None]);I.invoke();o={tuple(d['shape']):I.get_tensor(d['index']) for d in OD}
    L=o[(1,195)][0].reshape(39,5);W=o[(1,117)][0].reshape(39,3);p=float(o[(1,1)].ravel()[0]);x=(L[:,0]/256-.5)*sz;y=(L[:,1]/256-.5)*sz
    P=np.stack([cx+x*c-y*s,cy+x*s+y*c,L[:,2]/256*sz,1/(1+np.exp(-np.clip(L[:,3],-30,30)))],1);w=W.copy();w[:,0]=W[:,0]*c-W[:,1]*s;w[:,1]=W[:,0]*s+W[:,1]*c;return P,w,p
def track(files,init,smin=0):
    r=init;out=[]
    for f in files:
        im=np.asarray(Image.open(f).convert('RGB')).astype(np.float32);best=None
        for dr in(0,-.35,.35):
            q=run(im,r[0],r[1],r[2],r[3]+dr)
            for _ in range(2):
                P=q[0];h=(P[23,:2]+P[24,:2])/2;sh=(P[11,:2]+P[12,:2])/2;v=h-sh;rot=np.arctan2(-v[0],v[1]);ext=np.abs(P[:33,:2]-h).max()*2*1.2;rr=(h[0],h[1],max(ext,smin),rot);q2=run(im,*rr)
                if q2[2]>q[2]-.02:q=q2
                else:break
            if best is None or q[2]+q[0][11:33,3].mean()>best[0]:best=(q[2]+q[0][11:33,3].mean(),q,rr)
        out.append(best[1]);r=best[2]
    return out
BN=[(11,12),(11,13),(13,15),(12,14),(14,16),(11,23),(12,24),(23,24),(23,25),(25,27),(24,26),(26,28),(27,31),(28,32),(15,19),(16,20),(0,11),(0,12)]
def draw(f,P,p,box):
    im=Image.open(f).convert('RGB');d=ImageDraw.Draw(im)
    for a,b in BN:
        col=(60,160,255) if a%2 and b%2 else (255,70,60) if a%2==0 and b%2==0 else (255,230,60);d.line([tuple(P[a,:2]),tuple(P[b,:2])],fill=col,width=max(2,int(box[2]/130)))
    im=im.crop((int(box[0]-box[2]/2),int(box[1]-box[2]/2),int(box[0]+box[2]/2),int(box[1]+box[2]/2))).resize((300,300));ImageDraw.Draw(im).text((4,4),'%s %.2f'%(f[-7:-4],p),fill=(255,255,0));return im
if __name__=='__main__':
    n=sys.argv[1];init=tuple(float(x) for x in sys.argv[2].split(','));a,b=int(sys.argv[3]),int(sys.argv[4]);F=[f'{n}/{k:03d}.png' for k in range(a,b+1)]
    o=track(F,init);np.savez(n+'_pose.npz',P=np.array([q[0] for q in o]),W=np.array([q[1] for q in o]),p=np.array([q[2] for q in o]),a=a)
    st=max(1,len(F)//24);S=[i for i in range(0,len(F),st)][:24];sh=Image.new('RGB',(8*300,3*300))
    for j,i in enumerate(S):
        P=o[i][0];c=(P[11:33,:2].min(0)+P[11:33,:2].max(0))/2;sz=np.ptp(P[11:33,:2],axis=0).max()*1.35;sh.paste(draw(F[i],P,o[i][2],(c[0],c[1],sz)),(j%8*300,j//8*300))
    sh.save(n+'_pose.png');print(np.round([q[2] for q in o],2))
