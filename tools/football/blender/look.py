# ورقة معاينة سريعة: نقاط الجسم من الجانب ومن الأمام
import sys,numpy as np
from PIL import Image,ImageDraw
import dive as d
W=170;H0=190;n=sys.argv[1];z=np.load(d.D+n+'.npz');T,Q,P=z['T'],z['Q'],z['P'];tt=[float(x) for x in sys.argv[2].split(',')]
o=np.argmax(d.W0,1);NN=d.N;col=np.array([(230,190,60) if x in('chest','spine','clavL','clavR') else (60,120,230) if x[-1]=='L' and x!='hips' else (225,70,60) if x[-1]=='R' else (70,70,80) if x=='hips' else (210,170,140) for x in NN])[o]
im=Image.new('RGB',(W*len(tt),H0*2),(40,90,50))
for a,t in enumerate(tt):
    k=int(np.abs(T-t).argmin());q=[d.R.from_quat(x) for x in Q[k]];V=d.skin(q,P[k]);nr=0;c=P[k][0]
    B=z['ball'][k];u=np.random.default_rng(0).normal(size=(900,3));BV=B+u/np.linalg.norm(u,axis=1)[:,None]*.11
    for r in(0,1):
        X=np.concatenate([V,BV]);C=np.concatenate([col,np.full((900,3),245)])
        if r==0:sx,dep,cx=-X[:,1],X[:,0],-c[1]  # من يمينه: الأمام إلى اليمين
        else:sx,dep,cx=X[:,0],X[:,1],c[0]    # من أمامه
        s=88;px=((sx-cx)*s+W/2).astype(int);py=(H0-14-X[:,2]*s).astype(int);sh=np.clip(1-(dep-dep.min())*.45,.45,1);im0=np.asarray(im).copy();sub=im0[r*H0:(r+1)*H0,a*W:(a+1)*W];od=np.argsort(-dep)
        for dx in(0,1):
            for dy in(0,1):
                x,y=px[od]+dx,py[od]+dy;g=(x>=0)&(x<W-1)&(y>=0)&(y<H0);sub[y[g],x[g]]=(C[od]*sh[od,None])[g]
        sub[H0-14:H0-13,:]=(200,230,200);im=Image.fromarray(im0)
    ImageDraw.Draw(im).text((a*W+4,2),'%.2f'%t,fill=(255,255,255))
im.save(d.D+'L_'+n+'.png')
