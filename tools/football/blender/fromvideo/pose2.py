import sys,numpy as np;from pose import *
K={'fg':[(1,567,433,900,0),(10,560,467,880,0),(16,500,433,850,-15),(22,500,417,800,-25),(28,483,417,760,-30),(34,500,483,660,-35),(40,617,500,580,-45),(46,700,500,560,-70),(52,717,500,560,-75),(58,750,517,540,-75)],
 'ff':[(41,367,340,290,0),(46,353,340,290,0),(51,350,327,290,0),(56,353,327,290,8),(61,373,310,300,18),(66,410,277,320,22),(71,440,293,310,30),(76,483,307,280,45),(81,487,357,260,65),(86,523,400,240,75),(91,533,400,220,70),(96,547,400,210,60)]}
n=sys.argv[1];k=np.array(K[n],float);fr=np.arange(int(k[0,0]),int(k[-1,0])+1);bx=np.stack([np.interp(fr,k[:,0],k[:,i]) for i in range(1,5)],1);C=[]
for f,(cx,cy,sz,r) in zip(fr,bx):
    im=np.asarray(Image.open(f'{n}/{f:03d}.png').convert('RGB')).astype(np.float32);L=[]
    for dr in(-30,0,30):
        for sc in(1,1.2):L.append(run(im,cx,cy,sz*sc,np.radians(r+dr)))
    C.append(L)
# مسار بأقل قفز بين الصور
sco=[[q[2]+.6*q[0][11:33,3].mean() for q in L] for L in C];X=[[q[0][11:33,:2] for q in L] for L in C];m=len(C[0]);D=[np.array(sco[0])];B=[]
for i in range(1,len(C)):
    T=np.array([[np.linalg.norm(X[i][a]-X[i-1][b],axis=1).mean()/bx[i,2]*4 for b in range(m)] for a in range(m)]);v=D[-1][None]-T;B.append(v.argmax(1));D.append(v.max(1)+sco[i])
j=int(D[-1].argmax());ix=[j]
for b in B[::-1]:j=int(b[j]);ix.append(j)
o=[C[i][a] for i,a in enumerate(ix[::-1])];np.savez(n+'_pose.npz',f=fr,P=np.array([q[0] for q in o]),W=np.array([q[1] for q in o]),p=np.array([q[2] for q in o]))
S=np.linspace(0,len(fr)-1,24).round().astype(int);sh=Image.new('RGB',(2400,900))
for j,i in enumerate(S):sh.paste(draw(f'{n}/{fr[i]:03d}.png',o[i][0],o[i][2],bx[i]),(j%8*300,j//8*300))
sh.save(n+'_pose.png');print(n,np.round([q[2] for q in o],1))
