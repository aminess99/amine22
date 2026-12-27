# يفتح ملف GLB في Blender ويعيد تصديره، للتأكد أنه قابل للتعديل:  python3 blender_check.py <ملف.glb> <خرج.glb> [صورة.png]     (pip install bpy)
import sys, bpy
src, out = sys.argv[1:3]; bpy.ops.wm.read_factory_settings(use_empty=True); bpy.ops.import_scene.gltf(filepath=src); O = [o for o in bpy.data.objects if o.type == 'MESH']; tri = sum(len(p.vertices) - 2 for o in O for p in o.data.polygons)
print('Blender', bpy.app.version_string, '| عقد', len(O), '| مثلثات', tri, '| خامات', len(bpy.data.materials), '| صور', len(bpy.data.images), '| _LIGHT', sum('_LIGHT' in o.data.attributes for o in O), '| أضلاع المقاعد', sum(len(o.data.edges) for o in O if o.name == 'crowd'))
bpy.ops.export_scene.gltf(filepath=out, export_format='GLB', use_mesh_edges=True, export_attributes=True, export_extras=True, export_normals=False, export_apply=True)
