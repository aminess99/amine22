import bpy,sys,time,math,json
import numpy as np
from mathutils import Vector as V,Quaternion as Qn,Matrix as M
import os
D=os.environ.get('BL','/tmp/bl')+'/'
def build(mo='mo.npz',goal=True):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=__file__.rsplit('/',1)[0]+'/../../../football-assets/players/lod0/goalkeeper_01.glb')
    sc=bpy.context.scene;arm=[o for o in bpy.data.objects if o.type=='ARMATURE'][0]
    for o in list(bpy.data.objects):
        if o.name.startswith('Icos'):bpy.data.objects.remove(o)
    for n in('body','head','kit'):
        for p in bpy.data.objects[n].data.polygons:p.use_smooth=True
    arm.animation_data_clear()
    z=np.load(D+mo);sc.render.fps=120;T,Q,P=z['T'],z['Q'],z['P']
    N=[b.name for b in arm.data.bones];rest=[b.matrix_local.copy() for b in arm.data.bones];par=[N.index(b.parent.name) if b.parent else -1 for b in arm.data.bones]
    act=bpy.data.actions.new('GK_Dive_Save');arm.animation_data_create();arm.animation_data.action=act
    prev=[None]*len(N)
    for f in range(len(T)):
        pm=[]
        for i,n in enumerate(N):
            q=Qn((Q[f,i,3],*Q[f,i,:3]));pm.append(M.Translation(V(P[f,i]))@(q.to_matrix()@rest[i].to_3x3()).to_4x4())
        for i,n in enumerate(N):
            b=arm.pose.bones[n];m=rest[i].inverted()@pm[i] if par[i]<0 else (rest[par[i]].inverted()@rest[i]).inverted()@(pm[par[i]].inverted()@pm[i])
            l,q,_=m.decompose()
            if prev[i] is not None and q.dot(prev[i])<0:q.negate()
            prev[i]=q.copy();b.rotation_quaternion=q;b.keyframe_insert('rotation_quaternion',frame=f)
            if i==0:b.location=l;b.keyframe_insert('location',frame=f)
    sc.frame_end=len(T)-1
    # الخامات
    def tex(m,file,scale=None,nc=False):
        t=m.node_tree.nodes.new('ShaderNodeTexImage');t.image=bpy.data.images.load(D+file,check_existing=True)
        if nc:t.image.colorspace_settings.name='Non-Color'
        return t
    def mat(n,col=(1,1,1,1),r=.6,em=0):
        m=bpy.data.materials.new(n);m.use_nodes=True;b=m.node_tree.nodes['Principled BSDF'];b.inputs['Base Color'].default_value=col;b.inputs['Roughness'].default_value=r
        if em:b.inputs['Emission Color'].default_value=col;b.inputs['Emission Strength'].default_value=em
        return m,b
    def mesh(n,v,f,m,uv=None):
        me=bpy.data.meshes.new(n);me.from_pydata(v,[],f);o=bpy.data.objects.new(n,me);sc.collection.objects.link(o);me.materials.append(m)
        if uv:
            u=me.uv_layers.new()
            for p in me.polygons:
                for li in p.loop_indices:u.data[li].uv=uv[me.loops[li].vertex_index]
        return o
    # عشب
    m,b=mat('turf',r=.9);nt=m.node_tree;co=nt.nodes.new('ShaderNodeTexCoord');L=nt.links.new
    def stripe(nt,vec):
        sx=nt.nodes.new('ShaderNodeSeparateXYZ');nt.links.new(vec,sx.inputs[0]);mt=nt.nodes.new('ShaderNodeMath');mt.operation='PINGPONG';mt.inputs[1].default_value=5.5;nt.links.new(sx.outputs[1],mt.inputs[0]);g=nt.nodes.new('ShaderNodeMath');g.operation='GREATER_THAN';g.inputs[1].default_value=2.75;nt.links.new(mt.outputs[0],g.inputs[0]);return g.outputs[0]
    n1=nt.nodes.new('ShaderNodeTexNoise');n1.inputs['Scale'].default_value=60;n1.inputs['Detail'].default_value=6;L(co.outputs['Object'],n1.inputs['Vector']);cr=nt.nodes.new('ShaderNodeValToRGB');cr.color_ramp.elements[0].position=.3;cr.color_ramp.elements[0].color=(.018,.055,.008,1);cr.color_ramp.elements[1].position=.72;cr.color_ramp.elements[1].color=(.085,.20,.028,1);L(n1.outputs[0],cr.inputs[0])
    mr=nt.nodes.new('ShaderNodeMapRange');mr.inputs['To Min'].default_value=.62;mr.inputs['To Max'].default_value=.93;L(stripe(nt,co.outputs['Object']),mr.inputs[0]);hs=nt.nodes.new('ShaderNodeHueSaturation');L(mr.outputs[0],hs.inputs['Value']);L(cr.outputs[0],hs.inputs['Color']);L(hs.outputs[0],b.inputs['Base Color'])
    # نصال عشب حقيقية قرب الحارس
    rg=np.random.default_rng(4);gm,b=mat('blade',r=.6);nt=gm.node_tree;ge=nt.nodes.new('ShaderNodeNewGeometry');cr=nt.nodes.new('ShaderNodeValToRGB');cr.color_ramp.elements[0].color=(.055,.15,.017,1);cr.color_ramp.elements[1].color=(.13,.27,.04,1);nt.links.new(ge.outputs['Random Per Island'],cr.inputs[0]);mr=nt.nodes.new('ShaderNodeMapRange');mr.inputs['To Min'].default_value=.8;mr.inputs['To Max'].default_value=1.2;nt.links.new(stripe(nt,ge.outputs['Position']),mr.inputs[0]);hs=nt.nodes.new('ShaderNodeHueSaturation');nt.links.new(mr.outputs[0],hs.inputs['Value']);nt.links.new(cr.outputs[0],hs.inputs['Color']);nt.links.new(hs.outputs[0],b.inputs['Base Color'])
    n=9000;xy=rg.random((n,2));a=rg.random(n)*6.283;h=.014+.014*rg.random(n);wd=.0022;ln=rg.normal(0,.007,(n,2));v=np.zeros((n*3,3));dx=np.stack([np.cos(a),np.sin(a)],1)*wd
    v[0::3,:2]=xy-dx;v[1::3,:2]=xy+dx;v[2::3,:2]=xy+ln;v[2::3,2]=h
    pt=mesh('gr',v.tolist(),[(3*k,3*k+1,3*k+2) for k in range(n)],gm)
    for gx_ in range(GX0,GX1):
        for gy in range(GY0,GY1):
            o=pt if (gx_,gy)==(GX0,GY0) else bpy.data.objects.new('g',pt.data)
            if o is not pt:sc.collection.objects.link(o)
            o.location=(gx_,gy,0)
    mesh('pitch',[(-60,-80,0),(60,-80,0),(60,30,0),(-60,30,0)],[(0,1,2,3)],m)
    wl,_=mat('line',(.75,.77,.75,1),.8)
    def line(x0,y0,x1,y1):mesh('ln',[(x0,y0,.012),(x1,y0,.012),(x1,y1,.012),(x0,y1,.012)],[(0,1,2,3)],wl)
    w=.06;line(-30,-w,30,w)
    for a,d in((9.16,5.5),(20.16,16.5)):line(-a-w,-d,-a+w,0);line(a-w,-d,a+w,0);line(-a,-d-w,a,-d+w)
    line(-.1,-11.1,.1,-10.9)
    # المرمى
    pm,_=mat('post',(.9,.9,.92,1),.3);R_=.06
    def tube(a,b_,r,mm,seg=12):
        a,b_=V(a),V(b_);d=b_-a;bpy.ops.mesh.primitive_cylinder_add(vertices=seg,radius=r,depth=d.length,location=(a+b_)/2,rotation=d.to_track_quat('Z','Y').to_euler());o=bpy.context.object;o.data.materials.append(mm);[setattr(p,'use_smooth',True) for p in o.data.polygons];return o
    gx=3.72
    if goal:
        tube((-gx,0,0),(-gx,0,2.5),R_,pm);tube((gx,0,0),(gx,0,2.5),R_,pm);tube((-gx,0,2.5),(gx,0,2.5),R_,pm)
        cu=bpy.data.curves.new('net','CURVE');cu.dimensions='3D';cu.bevel_depth=.0032;cu.bevel_resolution=0
        def pl(ps):
            s=cu.splines.new('POLY');s.points.add(len(ps)-1)
            for q,p in zip(s.points,ps):q.co=(*p,1)
        prof=lambda u:(( 0+.9*u/.25*1.0,2.5-.05*u/.25) if u<.25 else (.9+1.1*(u-.25)/.75,2.45*(1-(u-.25)/.75)))
        us=np.linspace(0,1,27);xs=np.linspace(-gx,gx,60)
        sag=lambda x,u:.05*math.sin(u*math.pi)*(1+.5*math.sin(x*3))
        for x in xs:pl([(x,prof(u)[0]+sag(x,u),prof(u)[1]) for u in us])
        for u in us:pl([(x,prof(u)[0]+sag(x,u),prof(u)[1]) for x in xs[::2]])
        for sx_ in(-gx,gx):
            for k in np.linspace(0,1,21):
                zz=2.45*(1-k);ymax=.9+1.1*k;pl([(sx_,0,zz),(sx_,ymax,zz)])
            for y in np.linspace(.12,1.95,16):
                top=2.45 if y<.9 else 2.45*(1-(y-.9)/1.1);pl([(sx_,y,0),(sx_,y,top)])
        nmz,_=mat('net',(.5,.5,.53,1),.8);cu.materials.append(nmz);sc.collection.objects.link(bpy.data.objects.new('net',cu))
    # لوحات ومدرج
    ad,_=mat('ads',(.012,.03,.085,1),.4);mesh('ad',[(-45,7,0),(45,7,0),(45,7.1,1),(-45,7.1,1)],[(0,1,2,3)],ad)
    tcol=[(.75,.75,.78,1),(.7,.08,.1,1),(.85,.55,.05,1)]
    for k in range(30):
        c,_=mat('adt%d'%k,tcol[k%3],.5,.25);x=-44+3*k;mesh('t',[(x,6.98,.3),(x+1.7,6.98,.3),(x+1.7,7.03,.7),(x,7.03,.7)],[(0,1,2,3)],c)
    cm,b=mat('crowd',r=.9);t=tex(cm,'crowd.png');nt=cm.node_tree;co=nt.nodes.new('ShaderNodeUVMap');nt.links.new(co.outputs[0],t.inputs[0])
    vm=nt.nodes.new('ShaderNodeVectorMath');vm.operation='MULTIPLY';vm.inputs[1].default_value=(8,2,1);nt.links.new(co.outputs[0],vm.inputs[0]);vf=nt.nodes.new('ShaderNodeVectorMath');vf.operation='FLOOR';nt.links.new(vm.outputs[0],vf.inputs[0]);wn=nt.nodes.new('ShaderNodeTexWhiteNoise');nt.links.new(vf.outputs[0],wn.inputs['Vector']);cr=nt.nodes.new('ShaderNodeValToRGB');cr.color_ramp.interpolation='CONSTANT';E_=cr.color_ramp.elements;E_[0].color=(.75,.05,.06,1);E_[1].position=.3;E_[1].color=(.9,.55,.05,1)
    for ps,c in((.45,(.05,.35,.12,1)),(.62,(.8,.8,.8,1)),(.8,(.08,.15,.5,1))):e=E_.new(ps);e.color=c
    nt.links.new(wn.outputs['Value'],cr.inputs[0]);mu=nt.nodes.new('ShaderNodeMix');mu.data_type='RGBA';mu.blend_type='MULTIPLY';mu.inputs[0].default_value=.85;nt.links.new(t.outputs[0],mu.inputs[6]);nt.links.new(cr.outputs[0],mu.inputs[7]);mi=nt.nodes.new('ShaderNodeMix');mi.data_type='RGBA';mi.inputs[6].default_value=(.02,.04,.13,1);nt.links.new(t.outputs[1],mi.inputs[0]);nt.links.new(mu.outputs[2],mi.inputs[7]);nt.links.new(mi.outputs[2],b.inputs['Base Color'])
    mesh('stand',[(-60,10,1.6),(60,10,1.6),(60,34,17),(-60,34,17)],[(0,1,2,3)],cm,[(0,0),(CR[0],0),(CR[0],CR[1]),(0,CR[1])])
    mesh('stand2',[(26,-60,1.6),(26,10,1.6),(50,10,17),(50,-60,17)],[(0,1,2,3)],cm,[(0,0),(CR[0]*.6,0),(CR[0]*.6,CR[1]),(0,CR[1])])
    cc,_=mat('conc',(.35,.36,.38,1),.9);mesh('w1',[(-60,9.9,0),(60,9.9,0),(60,10,1.6),(-60,10,1.6)],[(0,1,2,3)],cc);mesh('w2',[(25.9,-60,0),(25.9,10,0),(26,10,1.6),(26,-60,1.6)],[(0,1,2,3)],cc)
    # كرة
    bpy.ops.mesh.primitive_uv_sphere_add(segments=40,ring_count=24,radius=.11);ball=bpy.context.object;ball.name='ball';bm,b=mat('ball',r=.35);t=tex(bm,'ball.png');bm.node_tree.links.new(t.outputs[0],b.inputs['Base Color']);ball.data.materials.append(bm);[setattr(p,'use_smooth',True) for p in ball.data.polygons]
    ball.rotation_mode='QUATERNION';q=Qn();bp=z['ball']
    for f in range(len(T)):
        ball.location=bp[f];ball.keyframe_insert('location',frame=f)
        if f:
            d=V(bp[f]-bp[f-1]);ax=V((0,0,1)).cross(d)
            if ax.length>1e-5:q=Qn(ax.normalized(),ax.length/.11*(.35 if T[f]<=0 else .6))@q
        ball.rotation_quaternion=q;ball.keyframe_insert('rotation_quaternion',frame=f)
    # ضوء
    w=bpy.data.worlds.new('w');sc.world=w;w.use_nodes=True;bg=w.node_tree.nodes['Background'];bg.inputs[0].default_value=(.42,.58,.85,1);bg.inputs[1].default_value=.75
    s=bpy.data.lights.new('sun','SUN');s.energy=4.2;s.angle=.02;s.color=(1,.95,.86);so=bpy.data.objects.new('sun',s);so.rotation_euler=(math.radians(42),0,math.radians(-38));sc.collection.objects.link(so)
    sc.view_settings.view_transform='AgX';sc.view_settings.look='AgX - Medium High Contrast' if True else 'None'
    cam=bpy.data.objects.new('cam',bpy.data.cameras.new('cam'));sc.collection.objects.link(cam);sc.camera=cam
    sc.render.engine='CYCLES';sc.cycles.use_denoising=True;sc.cycles.max_bounces=3;sc.cycles.diffuse_bounces=2;sc.cycles.glossy_bounces=1;sc.cycles.transparent_max_bounces=6;sc.cycles.caustics_reflective=False;sc.render.use_persistent_data=True
    return sc,arm,cam,T,P,ball
CR=(16,9);GX0,GX1,GY0,GY1=-7,11,-9,7
def aim(cam,p,l,f,foc=None,fst=0):
    cam.location=p;cam.rotation_euler=(V(l)-V(p)).to_track_quat('-Z','Y').to_euler();cam.data.lens=f
    if fst:cam.data.dof.use_dof=True;cam.data.dof.focus_distance=foc;cam.data.dof.aperture_fstop=fst
    else:cam.data.dof.use_dof=False
