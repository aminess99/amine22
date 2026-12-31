import bpy,os,numpy as np
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.gltf(filepath=__file__.rsplit('/',1)[0]+'/../../../football-assets/players/lod0/goalkeeper_01.glb')
arm=[o for o in bpy.data.objects if o.type=='ARMATURE'][0]
print(arm.matrix_world, arm.pose.bones[0].rotation_mode)
N=[b.name for b in arm.data.bones]
V=[];W=[]
for n in ('body','kit','head'):
    o=bpy.data.objects[n];g={x.index:N.index(x.name) for x in o.vertex_groups if x.name in N}
    for v in o.data.vertices:
        w=np.zeros(len(N))
        for x in v.groups:
            if x.group in g:w[g[x.group]]+=x.weight
        V.append((o.matrix_world@v.co)[:]);W.append(w/max(w.sum(),1e-6))
np.savez(os.environ.get('BL','/tmp/bl')+'/rig.npz',V=np.array(V),W=np.array(W),names=np.array(N),parent=np.array([N.index(b.parent.name) if b.parent else -1 for b in arm.data.bones]),head=np.array([b.head_local[:] for b in arm.data.bones]))
