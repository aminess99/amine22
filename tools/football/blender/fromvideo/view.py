# مقارنة: هيكلنا بعد التلبيس من زوايا الكاميرات الثلاث
import sys,os,numpy as np
sys.path.insert(0,'/home/user/amine22/tools/football/blender');os.environ['BL']='/tmp/work/bl'
import dive as d
from PIL import Image,ImageDraw
z=np.load(d.D+'parry.npz');C=np.load('cams.npz');T,Q,P=z['T'],z['Q'],z['P'];o=np.argmax(d.W0,1);col=np.array([(230,190,60) if x in('chest','spine','clavL','clavR') else (60,120,230) if x[-1]=='L' else (225,70,60) if x[-1]=='R' else (70,70,80) if x=='hips' else (210,170,140) for x in d.N])[o]
fr=[int(x) for x in sys.argv[1].split(',')];W=300;im=Image.new('RGB',(W*len(fr),W*6))
CF=[(5,429,343),(13,427,350),(15,427,356),(18,440,363),(22,450,374),(26,515,390),(28,547,397)]
for a,f in enumerate(fr):
    t=(f-20.5)/81;k=int(np.abs(T-t).argmin());V=d.skin([d.R.from_quat(q) for q in Q[k]],P[k]);c=(P[k][0]+P[k][d.I['chest']])/2;u=np.random.default_rng(0).normal(size=(900,3));BV=z['ball'][k]+u/np.linalg.norm(u,axis=1)[:,None]*.11;X=np.concatenate([V,BV])-c;Cl=np.concatenate([col,np.full((900,3),245)])
    for r,v in enumerate('gfl'):
        n=[f,int(round(62.5+(1.2 if f>20 else 1)*(f-20.5))),int(round(17.4+(f-20.5)/2.7))][r];p=('fg' if r==0 else 'ff')+f'/{n:03d}.png'
        if (r==1 and not 41<=n<=96) or (r==2 and n<5):continue
        if r<2:b=np.load(('fg','ff')[r]+'_pose.npz');i=n-(1 if r==0 else 41);q=b['P'][i][11:29,:2];ctr=(q.min(0)+q.max(0))/2;w=(620,270)[r]
        else:cc=np.array(CF,float);ctr=np.array([np.interp(n,cc[:,0],cc[:,1]),np.interp(n,cc[:,0],cc[:,2])]);w=190
        g=Image.open(p).convert('RGB').crop((int(ctr[0]-w/2),int(ctr[1]-w/2),int(ctr[0]+w/2),int(ctr[1]+w/2))).resize((W,W));ImageDraw.Draw(g).text((4,4),p,fill=(255,255,0));im.paste(g,(a*W,2*r*W))
        Y=X@C[v].T;s=130;px=(Y[:,0]*s+W/2).astype(int);py=(Y[:,1]*s+W/2).astype(int);sh=np.clip(1-(Y[:,2]-Y[:,2].min())*.35,.4,1);od=np.argsort(-Y[:,2]);sub=np.full((W,W,3),(50,95,55),np.uint8)
        for dx in(0,1,2):
            for dy in(0,1,2):
                x,y=px[od]+dx,py[od]+dy;m=(x>=0)&(x<W)&(y>=0)&(y<W);sub[y[m],x[m]]=(Cl[od]*sh[od,None])[m]
        im.paste(Image.fromarray(sub),(a*W,(2*r+1)*W))
im.save('view.png')
