from pose import *
import numpy as np
K=np.array([(5,429,343,170,0),(12,560-0,340,170,0),(13,427,350,170,0),(16,427,340,180,20)],float)
# مواضع من صورة القص: x/.75+300 , y/.75+150
C={5:(97,145,0),8:(998-900,145,0),12:(2197-2100,148,0),13:(97,385-230,0),15:(695-600,385-230,10),16:(985-900,385-230,25),18:(1580-1500,390-230,45),20:(2170-2100,390-230,60),22:(375-300,628-460,70),24:(985-900,635-460,75),26:(1580-1500,640-460,75),28:(2185-2100,645-460,75)}
k=sorted(C);fr=np.arange(5,29);cx=np.interp(fr,k,[C[a][0] for a in k])/.75+300;cy=np.interp(fr,k,[C[a][1] for a in k])/.75+150;ro=np.interp(fr,k,[C[a][2] for a in k])
out=[];sh=Image.new('RGB',(2400,900))
for j,f in enumerate(fr):
    im=np.asarray(Image.open(f'ff/{f:03d}.png').convert('RGB')).astype(np.float32);b=None
    for dr in(-30,0,30):
        for sz in(125,155,185):
            q=run(im,cx[j],cy[j],sz,np.radians(-ro[j]+dr));s=q[2]+q[0][11:33,3].mean()
            if b is None or s>b[0]:b=(s,q)
    out.append(b[1]);sh.paste(draw(f'ff/{f:03d}.png',b[1][0],b[1][2],(cx[j],cy[j],150)),(j%8*300,j//8*300))
sh.save('live_pose.png');np.savez('live_pose.npz',f=fr,P=np.array([q[0] for q in out]),W=np.array([q[1] for q in out]))
