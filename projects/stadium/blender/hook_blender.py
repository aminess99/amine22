"""Blender port of the 3D layer of stadium/3d/hook.html (Grand Stade Hassan II intro, 27 s @ 30 fps).

Builds the stylized stadium from the same equations as stadium/3d/stadium.js, loads the exact random
layout + per-frame camera/state exported by blender/export.mjs, and renders the requested frames with Cycles.
The 2D layer (Arabic text, photos, flashes) is NOT rendered here: it comes from hook.html?hud=1 and is
overlaid afterwards with ffmpeg.

    blender -b --factory-startup -P hook_blender.py -- --frames 0-80,300 --out /tmp/frames \
            [--samples 64] [--pct 100] [--device OPTIX|CUDA|CPU] [--save scene.blend]

Coordinates: three.js (x, y-up, z) -> Blender (x, -z, y).
"""
import json
import math
import os
import shutil
import sys
import time

import bmesh
import bpy
from mathutils import Matrix, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
ARGS = {"frames": "0-809", "out": "/tmp/frames", "samples": "64", "pct": "100", "device": "OPTIX", "save": ""}
for i in range(0, len(argv) - 1, 2):
    ARGS[argv[i].lstrip("-")] = argv[i + 1]

STATES = json.load(open(os.path.join(HERE, "data", "states.json")))
SCN = json.load(open(os.path.join(HERE, "data", "scene.json")))
TEX = os.path.join(HERE, "tex")


def B(x, y, z):  # three -> blender
    return Vector((x, -z, y))


def srgb(h, mul=1.0):
    def c(v):
        v /= 255.0
        return v / 12.92 if v <= 0.04045 else ((v + 0.055) / 1.055) ** 2.4
    return (c((h >> 16) & 255) * mul, c((h >> 8) & 255) * mul, c(h & 255) * mul, 1.0)


# ------------------------------------------------------------------ geometry helpers (same maths as stadium.js)
RX0, RZ0, SE, NTH = 64, 48, 2.6, 288


def bowl_pt(th, d):
    c, s = math.cos(th), math.sin(th)
    A, Bv = RX0 + d, RZ0 + d * 0.98
    return (A * math.copysign(abs(c) ** (2 / SE), c), Bv * math.copysign(abs(s) ** (2 / SE), s))


NPK, DI, DP, DG, HB, AMP = 10, 10, 84, 126, 61, 48


def pk(th):
    f = ((NPK * th / (2 * math.pi)) % 1 + 1) % 1
    f = abs(f - 0.5) * 2
    return f ** 1.25 * (0.75 + 0.25 * f)


def roof_y(th, d):
    if d <= DP:
        v = (d - DI) / (DP - DI)
        return 64 + (HB - 64) * math.sin(v * 1.5708) + AMP * v ** 1.4 * pk(th)
    u = (d - DP) / (DG - DP)
    return HB * (1 - u ** 1.5) + AMP * (1 - u) ** 1.35 * pk(th)


def ring_mesh(name, profile, yfn=None, n=NTH):
    verts, uvs = [], []
    np_ = len(profile)
    ul, prev = 0.0, bowl_pt(0, profile[0][0])
    for i in range(n + 1):
        th = i / n * 2 * math.pi
        cur = bowl_pt(th, profile[0][0])
        ul += math.hypot(cur[0] - prev[0], cur[1] - prev[1])
        prev = cur
        v = 0.0
        for j, (d, y0) in enumerate(profile):
            x, z = bowl_pt(th, d)
            y = yfn(th, d, y0) if yfn else y0
            if j:
                d1, y1 = profile[j - 1]
                v += math.hypot(d - d1, y0 - y1)
            verts.append(B(x, y, z))
            uvs.append((ul, v))
    faces = []
    for i in range(n):
        for j in range(np_ - 1):
            a, b = i * np_ + j, (i + 1) * np_ + j
            faces.append((a, b, b + 1, a + 1))
    me = bpy.data.meshes.new(name)
    me.from_pydata([tuple(v) for v in verts], [], faces)
    uvl = me.uv_layers.new(name="UVMap")
    for poly in me.polygons:
        for li in poly.loop_indices:
            uvl.data[li].uv = uvs[me.loops[li].vertex_index]
    for p in me.polygons:
        p.use_smooth = True
    return me


def obj(name, me, mat=None, coll=None):
    o = bpy.data.objects.new(name, me)
    (coll or bpy.context.scene.collection).objects.link(o)
    if mat:
        o.data.materials.append(mat)
    return o


# ------------------------------------------------------------------ materials
def principled(name, color=(0.8, 0.8, 0.8, 1), rough=0.8, metal=0.0, img=None, scale=(1, 1), emis=None, emis_img=False):
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nt = m.node_tree
    bsdf = nt.nodes["Principled BSDF"]
    bsdf.inputs["Base Color"].default_value = color
    bsdf.inputs["Roughness"].default_value = rough
    bsdf.inputs["Metallic"].default_value = metal
    tex = None
    if img:
        tex = nt.nodes.new("ShaderNodeTexImage")
        tex.image = bpy.data.images.load(os.path.join(TEX, img), check_existing=True)
        uv = nt.nodes.new("ShaderNodeTexCoord")
        mp = nt.nodes.new("ShaderNodeMapping")
        mp.inputs["Scale"].default_value = (scale[0], scale[1], 1)
        nt.links.new(uv.outputs["UV"], mp.inputs["Vector"])
        nt.links.new(mp.outputs["Vector"], tex.inputs["Vector"])
        if color[:3] != (0.8, 0.8, 0.8):
            mul = nt.nodes.new("ShaderNodeMix")
            mul.data_type = "RGBA"
            mul.blend_type = "MULTIPLY"
            mul.inputs["Factor"].default_value = 1.0
            nt.links.new(tex.outputs["Color"], mul.inputs[6])
            mul.inputs[7].default_value = color
            nt.links.new(mul.outputs[2], bsdf.inputs["Base Color"])
        else:
            nt.links.new(tex.outputs["Color"], bsdf.inputs["Base Color"])
    if emis is not None:
        bsdf.inputs["Emission Color"].default_value = emis
        if emis_img and tex:
            nt.links.new(tex.outputs["Color"], bsdf.inputs["Emission Color"])
        bsdf.inputs["Emission Strength"].default_value = 0.0
    return m


def emissive(name, color, strength):
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nt = m.node_tree
    nt.nodes.remove(nt.nodes["Principled BSDF"])
    e = nt.nodes.new("ShaderNodeEmission")
    e.inputs["Color"].default_value = color
    e.inputs["Strength"].default_value = strength
    nt.links.new(e.outputs[0], nt.nodes["Material Output"].inputs["Surface"])
    return m


def set_emit(m, v):
    n = m.node_tree.nodes
    if "Emission" in n:
        n["Emission"].inputs["Strength"].default_value = v
    else:
        n["Principled BSDF"].inputs["Emission Strength"].default_value = v


# ------------------------------------------------------------------ scene
def reset():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    s = bpy.context.scene
    s.render.engine = "CYCLES"
    s.render.resolution_x, s.render.resolution_y = 1920, 1080
    s.render.resolution_percentage = int(ARGS["pct"])
    s.render.fps = 30
    c = s.cycles
    c.samples = int(ARGS["samples"])
    c.use_adaptive_sampling = True
    c.adaptive_threshold = 0.02
    c.use_denoising = True
    c.max_bounces, c.diffuse_bounces, c.glossy_bounces, c.transmission_bounces = 6, 3, 3, 2
    c.sample_clamp_indirect = 8.0
    c.blur_glossy = 1.0
    s.render.use_persistent_data = True
    dev = ARGS["device"]
    if dev != "CPU":
        prefs = bpy.context.preferences.addons["cycles"].preferences
        prefs.compute_device_type = dev
        prefs.get_devices()
        for d in prefs.devices:
            d.use = d.type == dev
        c.device = "GPU"
        try:
            c.denoiser = "OPENIMAGEDENOISE"
        except Exception:
            pass
    vs = s.view_settings
    try:
        vs.view_transform = "AgX"
        vs.look = "AgX - Medium High Contrast"
    except Exception:
        vs.view_transform = "Filmic"
    vs.exposure = 0.0
    s.render.image_settings.file_format = "JPEG"
    s.render.image_settings.quality = 95
    return s


S = reset()
G = {"stadium": [], "bars": [], "money": [], "trophy": [], "spots": [], "pls": []}
COL_ST = bpy.data.collections.new("stadium")
S.collection.children.link(COL_ST)


def add(o, group="stadium"):
    G[group].append(o)
    return o


# ---- world: night sky (navy gradient, warm city glow to the SW, sparse stars)
w = bpy.data.worlds.new("night")
S.world = w
w.use_nodes = True
nt = w.node_tree
nt.nodes.clear()
tc = nt.nodes.new("ShaderNodeTexCoord")
sep = nt.nodes.new("ShaderNodeSeparateXYZ")
nt.links.new(tc.outputs["Generated"], sep.inputs[0])
# elevation ramp
ramp = nt.nodes.new("ShaderNodeValToRGB")
ramp.color_ramp.elements[0].position, ramp.color_ramp.elements[0].color = 0.0, (0.075, 0.13, 0.25, 1)
ramp.color_ramp.elements[1].position, ramp.color_ramp.elements[1].color = 0.45, (0.016, 0.035, 0.085, 1)
nt.links.new(sep.outputs["Z"], ramp.inputs[0])
# glow towards (-0.8, -0.6) in blender xy, fading with elevation
dotn = nt.nodes.new("ShaderNodeVectorMath")
dotn.operation = "DOT_PRODUCT"
dotn.inputs[1].default_value = (-0.8, -0.6, 0)
nt.links.new(tc.outputs["Generated"], dotn.inputs[0])
pw = nt.nodes.new("ShaderNodeMath"); pw.operation = "POWER"; pw.inputs[1].default_value = 6
mx = nt.nodes.new("ShaderNodeMath"); mx.operation = "MAXIMUM"; mx.inputs[1].default_value = 0
nt.links.new(dotn.outputs["Value"], mx.inputs[0]); nt.links.new(mx.outputs[0], pw.inputs[0])
ez = nt.nodes.new("ShaderNodeMath"); ez.operation = "MULTIPLY"; ez.inputs[1].default_value = -14
nt.links.new(sep.outputs["Z"], ez.inputs[0])
ex = nt.nodes.new("ShaderNodeMath"); ex.operation = "EXPONENT"; nt.links.new(ez.outputs[0], ex.inputs[0])
gl = nt.nodes.new("ShaderNodeMath"); gl.operation = "MULTIPLY"
nt.links.new(pw.outputs[0], gl.inputs[0]); nt.links.new(ex.outputs[0], gl.inputs[1])
glc = nt.nodes.new("ShaderNodeMix"); glc.data_type = "RGBA"; glc.blend_type = "ADD"
nt.links.new(gl.outputs[0], glc.inputs["Factor"]); nt.links.new(ramp.outputs["Color"], glc.inputs[6])
glc.inputs[7].default_value = (0.35, 0.2, 0.08, 1)
# stars
vor = nt.nodes.new("ShaderNodeTexVoronoi"); vor.inputs["Scale"].default_value = 420
vor.feature = "F1"
nt.links.new(tc.outputs["Generated"], vor.inputs["Vector"])
st = nt.nodes.new("ShaderNodeMath"); st.operation = "LESS_THAN"; st.inputs[1].default_value = 0.035
nt.links.new(vor.outputs["Distance"], st.inputs[0])
stz = nt.nodes.new("ShaderNodeMapRange")
stz.inputs["From Min"].default_value, stz.inputs["From Max"].default_value = 0.08, 0.3
nt.links.new(sep.outputs["Z"], stz.inputs["Value"])
stm = nt.nodes.new("ShaderNodeMath"); stm.operation = "MULTIPLY"
nt.links.new(st.outputs[0], stm.inputs[0]); nt.links.new(stz.outputs[0], stm.inputs[1])
sadd = nt.nodes.new("ShaderNodeMix"); sadd.data_type = "RGBA"; sadd.blend_type = "ADD"
nt.links.new(stm.outputs[0], sadd.inputs["Factor"]); nt.links.new(glc.outputs[2], sadd.inputs[6])
sadd.inputs[7].default_value = (0.6, 0.6, 0.65, 1)
bg = nt.nodes.new("ShaderNodeBackground"); bg.inputs["Strength"].default_value = 1.6
nt.links.new(sadd.outputs[2], bg.inputs["Color"])
# light the scene only faintly with the sky (camera sees full sky)
lp = nt.nodes.new("ShaderNodeLightPath")
bg2 = nt.nodes.new("ShaderNodeBackground"); bg2.inputs["Color"].default_value = (0.05, 0.08, 0.17, 1); bg2.inputs["Strength"].default_value = 1.2
mixs = nt.nodes.new("ShaderNodeMixShader")
nt.links.new(lp.outputs["Is Camera Ray"], mixs.inputs[0])
nt.links.new(bg2.outputs[0], mixs.inputs[1]); nt.links.new(bg.outputs[0], mixs.inputs[2])
wo = nt.nodes.new("ShaderNodeOutputWorld"); nt.links.new(mixs.outputs[0], wo.inputs["Surface"])
w.mist_settings.start, w.mist_settings.depth, w.mist_settings.falloff = 900, 2900, "LINEAR"

# ---- lights
moon = bpy.data.lights.new("moon", "SUN"); moon.energy = 1.6; moon.color = srgb(0x9fb4e0)[:3]; moon.angle = math.radians(1.5)
mo = obj("moon", moon); mo.rotation_euler = (B(300, 500, -200)).to_track_quat("Z", "Y").to_euler()

# ---- ground, plaza, roads, parking
gk = 0.7 - 0.38
M_ground = principled("ground", color=(gk * 0.72, gk * 0.92, gk * 0.6, 1), rough=1, img="ground.png", scale=(6, 6))
bpy.ops.mesh.primitive_plane_add(size=6000, location=(0, 0, -0.05))
o = bpy.context.object; o.data.materials.append(M_ground); add(o)
M_plaza = principled("plaza", srgb(0xb3a68d), 0.95)
M_road = principled("road", srgb(0x4a4f57), 0.9)
add(obj("plaza", ring_mesh("plaza", [[60, 0.02], [190, 0.02]], n=160), M_plaza, COL_ST))
add(obj("road", ring_mesh("road", [[190, 0.04], [206, 0.04]], n=160), M_road, COL_ST))
for i, r in enumerate(SCN["roads"]):
    bpy.ops.mesh.primitive_plane_add(size=1, location=B(*r["pos"]))
    o = bpy.context.object; o.scale = (r["L"], r["w"], 1); o.rotation_euler = (0, 0, r["rotZ"]); o.data.materials.append(M_road); add(o)
M_park = principled("park", srgb(0x8a8f96), 0.95)
for m in SCN["park"]:
    bpy.ops.mesh.primitive_plane_add(size=1, location=B(m[12], m[13], m[14]))
    o = bpy.context.object; o.scale = (36, 60, 1); o.data.materials.append(M_park); add(o)

# ---- trees: one merged mesh (cone crown + trunk), exact layout from the page
bm = bmesh.new()
for m in SCN["trees"]:
    s, p = m[0], B(m[12], m[13], m[14])
    r1 = bmesh.ops.create_cone(bm, cap_ends=True, segments=7, radius1=3.2 * s, radius2=0, depth=9 * s,
                               matrix=Matrix.Translation(p + Vector((0, 0, 7 * s))))
    r2 = bmesh.ops.create_cone(bm, cap_ends=True, segments=5, radius1=0.5 * s, radius2=0.4 * s, depth=3 * s,
                               matrix=Matrix.Translation(p + Vector((0, 0, 1.5 * s))))
me = bpy.data.meshes.new("trees"); bm.to_mesh(me); bm.free()
add(obj("trees", me, principled("tree", srgb(0x3f6a30), 0.9), COL_ST))

# ---- pitch + surround
M_pitch = principled("pitch", rough=0.9, img="pitch.png", emis=(1, 1, 1, 1), emis_img=True)
bpy.ops.mesh.primitive_plane_add(size=1, location=(0, 0, 0.06))
o = bpy.context.object; o.scale = (125, 90, 1); o.data.materials.append(M_pitch); add(o)
pts = [bowl_pt(i / 96 * 2 * math.pi, 0) for i in range(96)]
me = bpy.data.meshes.new("surround"); me.from_pydata([tuple(B(x, 0.03, z)) for x, z in pts], [], [list(range(96))])
add(obj("surround", me, principled("surround", srgb(0x2b6b35), 1), COL_ST))

# ---- stands: seats swap between empty and crowd textures via a mix factor
M_seat = principled("seats", rough=0.85, img="seatEmpty.png", scale=(1 / 24, 1 / 30), emis=(1, 1, 1, 1))
nt = M_seat.node_tree
t_empty = [n for n in nt.nodes if n.type == "TEX_IMAGE"][0]
t_crowd = nt.nodes.new("ShaderNodeTexImage"); t_crowd.image = bpy.data.images.load(os.path.join(TEX, "seatCrowd.png"))
nt.links.new([n for n in nt.nodes if n.type == "MAPPING"][0].outputs[0], t_crowd.inputs["Vector"])
cmix = nt.nodes.new("ShaderNodeMix"); cmix.data_type = "RGBA"; cmix.name = "crowdmix"
nt.links.new(t_empty.outputs["Color"], cmix.inputs[6]); nt.links.new(t_crowd.outputs["Color"], cmix.inputs[7])
nt.links.new(cmix.outputs[2], nt.nodes["Principled BSDF"].inputs["Base Color"])
nt.links.new(t_crowd.outputs["Color"], nt.nodes["Principled BSDF"].inputs["Emission Color"])
M_wall = principled("wall", srgb(0xe9e4da), 0.7)
M_conc = principled("conc", srgb(0xb9b2a5), 0.95)
for name, prof, front in [("tier1", [[0, 1.4], [26, 13]], [[0, 0], [0, 1.4]]),
                          ("tier2", [[30, 18], [52, 33]], [[29, 13], [30, 13], [30, 18]]),
                          ("tier3", [[56, 39], [82, 58]], [[53, 33.5], [56, 34.5], [56, 39]])]:
    add(obj(name, ring_mesh(name, prof), M_seat, COL_ST))
    add(obj(name + "f", ring_mesh(name + "f", front), M_wall, COL_ST))
for i, p in enumerate([[[26, 13], [30, 13]], [[52, 33], [53, 33.5]], [[82, 58], [84, 58], [84, 0]], [[26, 13], [27, 0]], [[52, 33], [53, 0]]]):
    add(obj(f"slab{i}", ring_mesh(f"slab{i}", p, n=144), M_conc, COL_ST))
M_led = emissive("led", (1.0, 0.68, 0.08, 1), 0)
for i, p in enumerate([[[29.9, 15.6], [29.9, 16.6]], [[55.9, 37], [55.9, 38]]]):
    add(obj(f"led{i}", ring_mesh(f"led{i}", p, n=200), M_led, COL_ST))

# ---- roof / facade tent: one white membrane with ~10 peaks, slight thickness
tprof = [[DI + (DG - DI) * i / 60, 0] for i in range(61)]
M_roof = principled("roof", rough=0.5, img="lines.png", scale=(1 / 40, 1 / 8), emis=srgb(0xffd9a0))
M_roof.node_tree.nodes["Principled BSDF"].inputs["Subsurface Weight"].default_value = 0.0
roof = add(obj("roof", ring_mesh("roof", tprof, lambda th, d, y0: roof_y(th, d), n=480), M_roof, COL_ST))
sol = roof.modifiers.new("solid", "SOLIDIFY"); sol.thickness = 0.35; sol.offset = 0
# gold rim around the opening
cu = bpy.data.curves.new("rim", "CURVE"); cu.dimensions = "3D"; cu.bevel_depth = 0.35; cu.bevel_resolution = 2
spl = cu.splines.new("POLY"); spl.points.add(479); spl.use_cyclic_u = True
for i in range(480):
    th = i / 480 * 2 * math.pi; x, z = bowl_pt(th, DI)
    spl.points[i].co = (*B(x, roof_y(th, DI) + 0.2, z), 1)
add(obj("rim", cu, emissive("gold", srgb(0xF5B800), 2.5), COL_ST))
M_flood = emissive("flood", (1, 1, 0.9, 1), 0)
add(obj("flood", ring_mesh("flood", [[DI, 0], [DI + 2, 0]], lambda th, d, y0: roof_y(th, d) - 0.8, n=288), M_flood, COL_ST))
# real floodlights: spots along the inner rim aimed at the pitch
for i in range(24):
    th = (i + 0.5) / 24 * 2 * math.pi; x, z = bowl_pt(th, DI + 1)
    L = bpy.data.lights.new(f"spot{i}", "SPOT"); L.spot_size = math.radians(70); L.spot_blend = 0.6
    L.color = (1.0, 0.95, 0.86); L.shadow_soft_size = 1.5
    o = obj(f"spot{i}", L, coll=COL_ST); o.location = B(x, roof_y(th, DI) - 2, z)
    o.rotation_euler = (Vector((0, 0, 0)) - o.location).to_track_quat("-Z", "Y").to_euler()
    G["spots"].append(o); G["stadium"].append(o)
for x, z in [[0, 0], [60, 0], [-60, 0]]:
    L = bpy.data.lights.new("pl", "POINT"); L.color = (1, 0.95, 0.85); L.shadow_soft_size = 4
    o = obj("pl", L, coll=COL_ST); o.location = B(x, 55, z); G["pls"].append(o); G["stadium"].append(o)

# ---- crowd phone lights: point cloud, flicker = amp * (0.55 + 0.45 sin(time*2.3 + phase*6.28))
pos = SCN["phones"]["pos"]; ph = SCN["phones"]["phase"]
me = bpy.data.meshes.new("phones")
me.from_pydata([tuple(B(pos[i], pos[i + 1], pos[i + 2])) for i in range(0, len(pos), 3)], [], [])
at = me.attributes.new("phase", "FLOAT", "POINT")
at.data.foreach_set("value", ph)
phones = add(obj("phones", me, coll=COL_ST))
gn = phones.modifiers.new("pts", "NODES")
ng = bpy.data.node_groups.new("pts", "GeometryNodeTree")
ng.interface.new_socket("Geometry", in_out="INPUT", socket_type="NodeSocketGeometry")
ng.interface.new_socket("Geometry", in_out="OUTPUT", socket_type="NodeSocketGeometry")
gi = ng.nodes.new("NodeGroupInput"); go = ng.nodes.new("NodeGroupOutput")
m2p = ng.nodes.new("GeometryNodeMeshToPoints"); m2p.inputs["Radius"].default_value = 0.07
sm = ng.nodes.new("GeometryNodeSetMaterial")
ng.links.new(gi.outputs[0], m2p.inputs["Mesh"]); ng.links.new(m2p.outputs[0], sm.inputs["Geometry"]); ng.links.new(sm.outputs[0], go.inputs[0])
gn.node_group = ng
M_phone = bpy.data.materials.new("phone"); M_phone.use_nodes = True
nt = M_phone.node_tree; nt.nodes.remove(nt.nodes["Principled BSDF"])
attr = nt.nodes.new("ShaderNodeAttribute"); attr.attribute_name = "phase"
vt = nt.nodes.new("ShaderNodeValue"); vt.name = "time"
va = nt.nodes.new("ShaderNodeValue"); va.name = "amp"
m1 = nt.nodes.new("ShaderNodeMath"); m1.operation = "MULTIPLY"; m1.inputs[1].default_value = 6.28
nt.links.new(attr.outputs["Fac"], m1.inputs[0])
m2 = nt.nodes.new("ShaderNodeMath"); m2.operation = "MULTIPLY"; m2.inputs[1].default_value = 2.3
nt.links.new(vt.outputs[0], m2.inputs[0])
m3 = nt.nodes.new("ShaderNodeMath"); m3.operation = "ADD"; nt.links.new(m1.outputs[0], m3.inputs[0]); nt.links.new(m2.outputs[0], m3.inputs[1])
m4 = nt.nodes.new("ShaderNodeMath"); m4.operation = "SINE"; nt.links.new(m3.outputs[0], m4.inputs[0])
m5 = nt.nodes.new("ShaderNodeMath"); m5.operation = "MULTIPLY_ADD"; m5.inputs[1].default_value = 0.45; m5.inputs[2].default_value = 0.55
nt.links.new(m4.outputs[0], m5.inputs[0])
m6 = nt.nodes.new("ShaderNodeMath"); m6.operation = "MULTIPLY"; nt.links.new(m5.outputs[0], m6.inputs[0]); nt.links.new(va.outputs[0], m6.inputs[1])
m7 = nt.nodes.new("ShaderNodeMath"); m7.operation = "MULTIPLY"; m7.inputs[1].default_value = 6; nt.links.new(m6.outputs[0], m7.inputs[0])
em = nt.nodes.new("ShaderNodeEmission"); em.inputs["Color"].default_value = (1, 0.94, 0.78, 1)
nt.links.new(m7.outputs[0], em.inputs["Strength"])
nt.links.new(em.outputs[0], nt.nodes["Material Output"].inputs["Surface"])
sm.inputs["Material"].default_value = M_phone
phones.data.materials.append(M_phone)

# ---- money: 6 stacks x 60 banknotes
M_bill = principled("bill", rough=0.6, img="bill.png")
bill_me = bpy.data.meshes.new("bill")
bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0, calc_uvs=True); bm.to_mesh(bill_me); bm.free()
bill_me.materials.append(M_bill)
STACK = [[0, 0], [27, 3], [-26, 4], [3, 15], [29, 18], [-23, 19]]
BILLS = []
for s_ in range(6):
    for i in range(60):
        o = obj(f"bill{s_}_{i}", bill_me); o.scale = (24, 11.4, 0.8); BILLS.append((s_, i, o)); G["money"].append(o)
MONEY0 = B(240, 0, 40)

# ---- trophy (generic golden cup, not a real trophy design)
prof = [[0, 0], [3.2, 0], [3.2, 0.8], [2.2, 1.2], [2.4, 2.6], [1.1, 3.2], [0.8, 5.8], [1.8, 7.0], [3.6, 9.2], [4.0, 11.6], [3.4, 12.0], [0, 12.0]]
SEG = 64
verts = [(r * math.cos(a), r * math.sin(a), y + 1.6) for a in [k / SEG * 2 * math.pi for k in range(SEG)] for r, y in prof]
np_ = len(prof)
faces = [(k * np_ + j, ((k + 1) % SEG) * np_ + j, ((k + 1) % SEG) * np_ + j + 1, k * np_ + j + 1) for k in range(SEG) for j in range(np_ - 1)]
me = bpy.data.meshes.new("cup"); me.from_pydata(verts, [], faces)
for p in me.polygons:
    p.use_smooth = True
TR = bpy.data.objects.new("trophy", None); S.collection.objects.link(TR); TR.location = B(0, 0.6, 0); G["trophy"].append(TR)
cup = obj("cup", me, principled("goldcup", srgb(0xffc83a), 0.35, 0.55)); cup.parent = TR; G["trophy"].append(cup)
bpy.ops.mesh.primitive_cylinder_add(vertices=48, radius=3.2, depth=1.6, location=(0, 0, 0.8))
o = bpy.context.object; o.data.materials.append(principled("base", srgb(0x0f5a32), 0.4, 0.3)); o.parent = TR; G["trophy"].append(o)
bpy.ops.mesh.primitive_cylinder_add(vertices=64, radius=6.25, depth=1.2, location=(0, 0, -0.4))
o = bpy.context.object; o.data.materials.append(principled("ped", srgb(0xf4f0e6), 0.5)); o.parent = TR; G["trophy"].append(o)
L = bpy.data.lights.new("tspot", "SPOT"); L.spot_size = math.radians(40); L.spot_blend = 0.6; L.color = (1, 0.94, 0.82)
TSPOT = obj("tspot", L); TSPOT.location = B(0, 60, 0); TSPOT.rotation_euler = (0, 0, 0); G["trophy"].append(TSPOT)

# ---- comparison bars (separate stage at x = 4000)
BARX = 4000
BARS = []
for i, (col, metal) in enumerate([(0xe9e4da, 0.1), (0xe9e4da, 0.1), (0xe9e4da, 0.1), (0xF5B800, 0.6), (0x55223a, 0.1)]):
    me = bpy.data.meshes.new(f"bar{i}")
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0, matrix=Matrix.Translation((0, 0, 0.5))); bm.to_mesh(me); bm.free()
    m = principled(f"bar{i}", srgb(col), 0.5, metal, emis=(1, 0.19, 0.19, 1) if i == 4 else None)
    o = obj(f"bar{i}", me, m); o.location = B(BARX + (i - 2) * 30, 0, 0); o.scale = (17, 17, 0.01)
    BARS.append(o); G["bars"].append(o)
bpy.ops.mesh.primitive_circle_add(vertices=64, radius=1800, fill_type="NGON", location=B(BARX, 0, 0))
o = bpy.context.object; o.data.materials.append(principled("barfloor", srgb(0x13254a), 0.8)); G["bars"].append(o)
L = bpy.data.lights.new("barsun", "SUN"); L.energy = 4.0
BSUN = obj("barsun", L); BSUN.rotation_euler = (B(60, 120, 90)).to_track_quat("Z", "Y").to_euler(); G["bars"].append(BSUN)

# ---- camera
cd = bpy.data.cameras.new("cam"); cd.sensor_fit = "VERTICAL"; cd.clip_start = 0.5; cd.clip_end = 9000
CAM = obj("cam", cd); S.camera = CAM

# ---- compositor: mist fog -> bloom -> saturation -> whip blur -> vignette
S.view_layers[0].use_pass_mist = True
S.use_nodes = True
ct = S.node_tree; ct.nodes.clear()
rl = ct.nodes.new("CompositorNodeRLayers")
fog = ct.nodes.new("CompositorNodeMixRGB"); fog.inputs[2].default_value = srgb(0x0A1830)
ct.links.new(rl.outputs["Mist"], fog.inputs[0]); ct.links.new(rl.outputs["Image"], fog.inputs[1])
glare = ct.nodes.new("CompositorNodeGlare")
try:
    glare.glare_type = "BLOOM"
except Exception:
    glare.glare_type = "FOG_GLOW"
glare.threshold = 1.0; glare.size = 8; glare.mix = -0.55
ct.links.new(fog.outputs[0], glare.inputs[0])
hs = ct.nodes.new("CompositorNodeHueSat"); hs.name = "sat"
ct.links.new(glare.outputs[0], hs.inputs["Image"])
bl = ct.nodes.new("CompositorNodeBlur"); bl.name = "whip"; bl.filter_type = "FLAT"; bl.size_x = 0; bl.size_y = 0
ct.links.new(hs.outputs[0], bl.inputs[0])
el = ct.nodes.new("CompositorNodeEllipseMask"); el.width, el.height = 1.25, 1.25
elb = ct.nodes.new("CompositorNodeBlur"); elb.filter_type = "FAST_GAUSS"; elb.size_x = elb.size_y = 400
ct.links.new(el.outputs[0], elb.inputs[0])
vig = ct.nodes.new("CompositorNodeMapRange"); vig.inputs[3].default_value = 0.72; vig.inputs[4].default_value = 1.0
ct.links.new(elb.outputs[0], vig.inputs[0])
vm = ct.nodes.new("CompositorNodeMixRGB"); vm.blend_type = "MULTIPLY"; vm.inputs[0].default_value = 1
ct.links.new(bl.outputs[0], vm.inputs[1]); ct.links.new(vig.outputs[0], vm.inputs[2])
comp = ct.nodes.new("CompositorNodeComposite"); ct.links.new(vm.outputs[0], comp.inputs[0])


# ------------------------------------------------------------------ per-frame state
def lerp(a, b, f):
    return a + (b - a) * f


def eo(x):
    return 1 - (1 - x) ** 3


def apply_state(st):
    t = st["t"]
    bars = st["bars"]
    for o in G["stadium"]:
        o.hide_render = bars
    for o in G["bars"]:
        o.hide_render = not bars
    fl = st["flood"]
    set_emit(M_flood, 6.0 * fl)
    set_emit(M_led, 5.0 * fl)
    set_emit(M_pitch, 0.10 * fl)
    set_emit(M_roof, 0.12)
    for o in G["spots"]:
        o.data.energy = 5000 * fl
    for o in G["pls"]:
        o.data.energy = 25000 * fl
    cr = st["crowd"]
    M_seat.node_tree.nodes["crowdmix"].inputs["Factor"].default_value = cr
    set_emit(M_seat, cr * (0.02 + 0.05 * fl))
    nt = M_phone.node_tree.nodes
    nt["time"].outputs[0].default_value = t
    nt["amp"].outputs[0].default_value = st["phones"]
    phones.hide_render = bars or st["phones"] <= 0.001
    # money
    p = st["money"]
    for s_, i, o in BILLS:
        target = (i + 0.5) * 0.85
        drop = min(1, max(0, (p * 75 - s_ * 4 - i * 0.9) / 6))
        if p <= 0 or drop <= 0:
            o.hide_render = True
            continue
        o.hide_render = False
        y = target if drop >= 1 else target + (1 - eo(drop)) * 60
        o.location = MONEY0 + B(STACK[s_][0] + math.sin(i * 7.7 + s_) * 0.3, y, STACK[s_][1] + math.cos(i * 5.3) * 0.3)
        o.rotation_euler = (0, 0, math.sin(s_ * 9.1 + i * 3.7) * 0.12)
    # trophy
    for o in G["trophy"]:
        o.hide_render = not st["trophy"]
    TR.rotation_euler = (0, 0, st["trophyRot"])
    TSPOT.data.energy = 60000 if st["trophy"] else 0
    # bars
    for i, o in enumerate(BARS):
        o.scale = (17, 17, max(0.01, st["barY"][i]))
    set_emit(BARS[4].active_material, st["myst"] * 3)
    # camera
    pos, tgt = B(*st["cam"]), B(*st["tgt"])
    CAM.location = pos
    CAM.rotation_euler = (tgt - pos).to_track_quat("-Z", "Y").to_euler()
    cd.angle_y = math.radians(st["fov"])
    cd.dof.use_dof = st["dof"] > 0
    if st["dof"] > 0:
        cd.dof.focus_distance = st["dof"]; cd.dof.aperture_fstop = 2.0
    # post
    ct.nodes["sat"].inputs["Saturation"].default_value = st["sat"]
    bw = int(round(6 * st["blur"] * 1920 * S.render.resolution_percentage / 100))
    ct.nodes["whip"].size_x = bw


def key(st):
    return json.dumps({k: v for k, v in st.items() if k not in ("f", "tr", "inImage", "isFrozen")}, sort_keys=True)


def parse_frames(spec):
    out = []
    for part in spec.split(","):
        if "-" in part:
            a, b = part.split("-"); out += list(range(int(a), int(b) + 1))
        elif part:
            out.append(int(part))
    return out


if ARGS["save"]:
    apply_state(STATES[300])
    bpy.ops.wm.save_as_mainfile(filepath=ARGS["save"])

os.makedirs(ARGS["out"], exist_ok=True)
last_key, last_path = None, None
T0 = time.time()
for f in parse_frames(ARGS["frames"]):
    st = STATES[f]
    path = os.path.join(ARGS["out"], f"{f:04d}.jpg")
    if st["photo"]:          # full-frame photo segment: HUD layer covers it
        continue
    k = key(st)
    if k == last_key:        # freeze-frame: identical image
        shutil.copy(last_path, path)
        print(f"frame {f}: copy", flush=True)
        continue
    t1 = time.time()
    apply_state(st)
    S.render.filepath = path
    bpy.ops.render.render(write_still=True)
    last_key, last_path = k, path
    print(f"frame {f}: {time.time() - t1:.1f}s", flush=True)
print(f"total {time.time() - T0:.1f}s", flush=True)
