# كاتب GLB صغير: شبكات بجلد وتعابير وخامات
import numpy as np,json,struct,io
class GLB:
    def __init__(s): s.b=b''; s.j=dict(asset=dict(version='2.0',generator='safara tools'),scene=0,scenes=[dict(nodes=[])],nodes=[],meshes=[],accessors=[],bufferViews=[],materials=[],textures=[],images=[],samplers=[dict(magFilter=9729,minFilter=9987)],skins=[])
    def view(s,d,t=None):
        s.b+=b'\0'*(-len(s.b)%4); v=dict(buffer=0,byteOffset=len(s.b),byteLength=len(d)); s.b+=d
        if t: v['target']=t
        s.j['bufferViews'].append(v); return len(s.j['bufferViews'])-1
    def acc(s,a,ct,ty,tg=None,mm=False,norm=False):
        a=np.ascontiguousarray(a); r=dict(bufferView=s.view(a.tobytes(),tg),componentType=ct,count=len(a) if ty!='SCALAR' else a.size,type=ty)
        if mm: r['min']=[float(x) for x in a.reshape(len(a),-1).min(0)]; r['max']=[float(x) for x in a.reshape(len(a),-1).max(0)]
        if norm: r['normalized']=True
        s.j['accessors'].append(r); return len(s.j['accessors'])-1
    def tex(s,im,q=86):
        f=io.BytesIO(); png=im.mode=='RGBA'; im.save(f,'PNG' if png else 'JPEG',**({} if png else dict(quality=q,subsampling=0 if q>88 else 2)))
        s.j['images'].append(dict(bufferView=s.view(f.getvalue()),mimeType='image/png' if png else 'image/jpeg')); s.j['textures'].append(dict(source=len(s.j['images'])-1,sampler=0)); return dict(index=len(s.j['textures'])-1)
    def mat(s,name,color=None,normal=None,rough=None,rgb=(1,1,1),r=.8,cut=False,occ=None):
        p=dict(baseColorFactor=[*rgb,1],metallicFactor=0,roughnessFactor=r if rough is None else 1)
        if color is not None: p['baseColorTexture']=color
        if rough is not None: p['metallicRoughnessTexture']=rough
        m=dict(name=name,pbrMetallicRoughness=p)
        if normal is not None: m['normalTexture']=normal
        if occ is not None: m['occlusionTexture']=occ
        if cut: m.update(alphaMode='MASK',alphaCutoff=.4,doubleSided=True)
        s.j['materials'].append(m); return len(s.j['materials'])-1
    def skin(s,bones):
        """bones: [(اسم، أب، موضع)] بلا دوران في وضعية الربط"""
        o=len(s.j['nodes']); ix={b[0]:i for i,b in enumerate(bones)}; roots=[]
        for n,p,v in bones: s.j['nodes'].append(dict(name=n,translation=[float(x) for x in (v-(bones[ix[p]][2] if p in ix else 0))]))
        for i,(n,p,v) in enumerate(bones):
            if p in ix: s.j['nodes'][o+ix[p]].setdefault('children',[]).append(o+i)
            else: roots.append(o+i)
        M=np.tile(np.eye(4,dtype='<f4').T,(len(bones),1,1)); M[:,3,:3]=-np.array([b[2] for b in bones]); s.j['skins'].append(dict(joints=[o+i for i in range(len(bones))],inverseBindMatrices=s.acc(M.reshape(-1,16),5126,'MAT4'),skeleton=roots[0])); s.j['scenes'][0]['nodes']+=roots; return len(s.j['skins'])-1
    def mesh(s,name,P,N,uv,prims,si=None,sw=None,X=None,names=(),skin=None,uv1=None):
        A=dict(POSITION=s.acc(P.astype('<f4'),5126,'VEC3',34962,True),NORMAL=s.acc(N.astype('<f4'),5126,'VEC3',34962),TEXCOORD_0=s.acc(uv.astype('<f4'),5126,'VEC2',34962))
        if uv1 is not None: A['TEXCOORD_1']=s.acc(uv1.astype('<f4'),5126,'VEC2',34962)
        if si is not None: A['JOINTS_0']=s.acc(si.astype('u1'),5121,'VEC4',34962); A['WEIGHTS_0']=s.acc(sw.astype('<f4'),5126,'VEC4',34962)
        tg=[dict(POSITION=s.acc(X[:,e].astype('<f4'),5126,'VEC3',34962,True)) for e in range(len(names))]
        ps=[]
        for m,F in prims:
            p=dict(attributes=A,indices=s.acc(F.ravel().astype('<u2'),5123,'SCALAR',34963),material=m)
            if tg: p['targets']=tg
            ps.append(p)
        M=dict(name=name,primitives=ps)
        if tg: M.update(weights=[0]*len(names),extras=dict(targetNames=list(names)))
        s.j['meshes'].append(M); n=dict(name=name,mesh=len(s.j['meshes'])-1)
        if skin is not None: n['skin']=skin
        s.j['nodes'].append(n); s.j['scenes'][0]['nodes'].append(len(s.j['nodes'])-1)
    def save(s,f):
        j={k:v for k,v in s.j.items() if v not in ([],None)}; j['buffers']=[dict(byteLength=len(s.b))]; t=json.dumps(j,separators=(',',':')).encode(); t+=b' '*(-len(t)%4); b=s.b+b'\0'*(-len(s.b)%4)
        open(f,'wb').write(struct.pack('<4sII',b'glTF',2,28+len(t)+len(b))+struct.pack('<I4s',len(t),b'JSON')+t+struct.pack('<I4s',len(b),b'BIN\0')+b); return 28+len(t)+len(b)
