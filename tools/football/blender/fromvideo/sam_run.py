import sys,time,numpy as np,onnxruntime as ort
from PIL import Image
G='/tmp/work/gkv/'
c,st,ph=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]) if len(sys.argv)>3 else 0
so=ort.SessionOptions();so.intra_op_num_threads=int(sys.argv[4]) if len(sys.argv)>4 else 4;t=time.time();s=ort.InferenceSession('/tmp/work/sam/dl/m.onnx',so,providers=['CPUExecutionProvider']);print('load',round(time.time()-t,1),flush=True)
q=np.load(G+c+'_pose.npz');d=G+(c+'2' if c in('va','vc') else c);R={}
if 'bx' in q.files:bx=q['bx']
else:
    src=open(G+'pose2.py').read();K_=eval(src[src.index('K={')+2:src.index('n=sys.argv')]);k_=np.array(K_[c],float);bx=np.stack([np.interp(q['f'],k_[:,0],k_[:,i]) for i in range(1,5)],1)
for f,(cx,cy,sz,_) in list(zip(q['f'],bx))[ph::st]:
    im=Image.open(f'{d}/{f:03d}.png').convert('RGB');W,H=im.size;z=sz*1.12;k=512/z
    a=np.array([[k,0,256-k*cx],[0,k,256-k*cy]],np.float32);x=np.asarray(im.transform((512,512),Image.AFFINE,(1/k,0,cx-256/k,0,1/k,cy-256/k),Image.BILINEAR)).astype(np.float32).transpose(2,0,1)[None]/255
    F=np.hypot(W,H);K=np.array([[F,0,W/2],[0,F,H/2],[0,0,1]],np.float32);t=time.time()
    o=dict(zip([o.name for o in s.get_outputs()],s.run(None,{'image':x,'bbox_center':np.array([[cx,cy]],np.float32),'bbox_scale':np.array([[z,z]],np.float32),'affine':a[None],'image_size':np.array([[W,H]],np.float32),'camera':K if len(s.get_inputs()[5].shape)==2 else K[None]})))
    R[int(f)]=[o['keypoints_2d'][0],o['keypoints_3d'][0],o['cam_t'][0],o['joint_rotations'][0],o['joint_coords'][0]];print(f,round(time.time()-t,1),flush=True)
np.savez(f'{c}_{ph}.npz',f=np.array(list(R)),**{n:np.array([v[i] for v in R.values()]) for i,n in enumerate(('p2','p3','ct','jr','jc'))})
