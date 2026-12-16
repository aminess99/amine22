"""Illustrative 3D model of the new Ibn Sina hospital (Rabat) for the video — NOT an official model.

Massing follows the published description: a 33-storey tower (~140 m), a 10-storey block, linked by a curved podium,
with a skin of vertical perforated metal fins. Five shots, rendered frame by frame with Cycles:

  hook   (180 f)  night city, tower grows floor by floor while the camera pulls back
  facade (150 f)  daylight close-up of the fins, sun moving across them
  stack  (150 f)  clean set: 33 floor slabs spread on the ground (a "wide" hospital) rise and stack into the tower
  floors (150 f)  clean set: static camera, floors coloured by function (illustrative), slow push-in
  outro  (180 f)  night, camera pulls far away from the lit tower

  blender -b --factory-startup -P tower.py -- --shot hook --frames 0-179 --out /tmp/f [--samples 32] [--pct 100]
Coordinates in metres, Z up. Tower centred at the origin, block to +X.
"""
import math
import os
import random
import sys
import time

import bmesh
import bpy
from mathutils import Vector

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
A = {"shot": "hook", "frames": "0-179", "out": "/tmp/f", "samples": "32", "pct": "100", "device": "OPTIX"}
for i in range(0, len(argv) - 1, 2):
    A[argv[i].lstrip("-")] = argv[i + 1]
SHOT = A["shot"]
NIGHT = SHOT in ("hook", "outro")
CLEAN = SHOT in ("stack", "floors")
random.seed(7)

FLOORS, FH = 33, 4.24          # 33 storeys, ~140 m
TW, TD = 32.0, 20.0            # tower footprint
BX, BW, BD, BH = 78.0, 66.0, 28.0, 40.0   # 10-storey block centre x, size, height


def srgb(h):
    def c(v):
        v /= 255.0
        return v / 12.92 if v <= 0.04045 else ((v + 0.055) / 1.055) ** 2.4
    return (c((h >> 16) & 255), c((h >> 8) & 255), c(h & 255), 1.0)


def ease(x):
    x = min(1.0, max(0.0, x))
    return x * x * (3 - 2 * x)


def lerp(a, b, f):
    return a + (b - a) * f


# ------------------------------------------------------------------ scene setup
bpy.ops.wm.read_factory_settings(use_empty=True)
S = bpy.context.scene
S.render.engine = "CYCLES"
S.render.resolution_x, S.render.resolution_y = 1920, 1080
S.render.resolution_percentage = int(A["pct"])
c = S.cycles
c.samples = int(A["samples"]); c.use_adaptive_sampling = True; c.adaptive_threshold = 0.02
c.use_denoising = True; c.denoiser = "OPENIMAGEDENOISE"
c.max_bounces, c.diffuse_bounces, c.glossy_bounces = 6, 3, 3
c.sample_clamp_indirect = 6.0
S.render.use_persistent_data = True
if A["device"] != "CPU":
    pr = bpy.context.preferences.addons["cycles"].preferences
    pr.compute_device_type = A["device"]; pr.get_devices()
    for d in pr.devices:
        d.use = d.type == A["device"]
    c.device = "GPU"
try:
    S.view_settings.view_transform = "AgX"; S.view_settings.look = "AgX - Medium High Contrast"
except Exception:
    S.view_settings.view_transform = "Filmic"
S.view_settings.exposure = -0.7 if SHOT == "facade" else 0.0
S.render.image_settings.file_format = "JPEG"; S.render.image_settings.quality = 95


def mat(name, color, rough=0.5, metal=0.0, emis=None, strength=0.0, alpha=1.0):
    m = bpy.data.materials.new(name); m.use_nodes = True
    b = m.node_tree.nodes["Principled BSDF"]
    b.inputs["Base Color"].default_value = color
    b.inputs["Roughness"].default_value = rough
    b.inputs["Metallic"].default_value = metal
    if emis:
        b.inputs["Emission Color"].default_value = emis
        b.inputs["Emission Strength"].default_value = strength
    if alpha < 1:
        b.inputs["Alpha"].default_value = alpha
    return m


def window_mat(name, base, lit, strength, density=0.55, scale=(1.0, 1.0)):
    """Dark glass with a grid of randomly lit windows (night) — brick texture as window grid, noise picks lit ones."""
    m = bpy.data.materials.new(name); m.use_nodes = True
    nt = m.node_tree; b = nt.nodes["Principled BSDF"]
    b.inputs["Base Color"].default_value = base; b.inputs["Roughness"].default_value = 0.15; b.inputs["Metallic"].default_value = 0.6
    tc = nt.nodes.new("ShaderNodeTexCoord")
    mp = nt.nodes.new("ShaderNodeMapping"); mp.inputs["Scale"].default_value = (scale[0], scale[1], 1 / FH)
    nt.links.new(tc.outputs["Object"], mp.inputs["Vector"])
    br = nt.nodes.new("ShaderNodeTexBrick"); br.inputs["Scale"].default_value = 1.0
    br.inputs["Mortar Size"].default_value = 0.08; br.inputs["Brick Width"].default_value = 0.8; br.inputs["Row Height"].default_value = 1.0
    br.offset = 0.0
    nt.links.new(mp.outputs[0], br.inputs["Vector"])
    nz = nt.nodes.new("ShaderNodeTexNoise"); nz.inputs["Scale"].default_value = 3.0
    nt.links.new(mp.outputs[0], nz.inputs["Vector"])
    gt = nt.nodes.new("ShaderNodeMath"); gt.operation = "GREATER_THAN"; gt.inputs[1].default_value = 1 - density
    nt.links.new(nz.outputs["Fac"], gt.inputs[0])
    mortar = nt.nodes.new("ShaderNodeMath"); mortar.operation = "SUBTRACT"; mortar.inputs[0].default_value = 1.0
    nt.links.new(br.outputs["Fac"], mortar.inputs[1])
    mul = nt.nodes.new("ShaderNodeMath"); mul.operation = "MULTIPLY"
    nt.links.new(gt.outputs[0], mul.inputs[0]); nt.links.new(br.outputs["Fac"], mul.inputs[1])
    st = nt.nodes.new("ShaderNodeMath"); st.operation = "MULTIPLY"; st.inputs[1].default_value = strength; st.name = "winstr"
    nt.links.new(mul.outputs[0], st.inputs[0])
    b.inputs["Emission Color"].default_value = lit
    nt.links.new(st.outputs[0], b.inputs["Emission Strength"])
    return m


def box(name, size, loc, material, parent=None, bevel=0.0):
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
    o = bpy.context.object; o.name = name; o.scale = size
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    if bevel:
        bv = o.modifiers.new("bv", "BEVEL"); bv.width = bevel; bv.segments = 3
    o.data.materials.append(material)
    if parent:
        o.parent = parent
    return o


# ------------------------------------------------------------------ world
w = bpy.data.worlds.new("w"); S.world = w; w.use_nodes = True; wn = w.node_tree
bg = wn.nodes["Background"]
if NIGHT:
    tc = wn.nodes.new("ShaderNodeTexCoord"); sep = wn.nodes.new("ShaderNodeSeparateXYZ")
    wn.links.new(tc.outputs["Generated"], sep.inputs[0])
    rp = wn.nodes.new("ShaderNodeValToRGB")
    rp.color_ramp.elements[0].color = (0.06, 0.10, 0.22, 1); rp.color_ramp.elements[1].position = 0.5
    rp.color_ramp.elements[1].color = (0.008, 0.015, 0.04, 1)
    wn.links.new(sep.outputs["Z"], rp.inputs[0]); wn.links.new(rp.outputs[0], bg.inputs["Color"])
    bg.inputs["Strength"].default_value = 1.0
    w.mist_settings.start, w.mist_settings.depth = 300, 1600
elif CLEAN:
    bg.inputs["Color"].default_value = (0.82, 0.86, 0.92, 1); bg.inputs["Strength"].default_value = 0.45
else:
    sky = wn.nodes.new("ShaderNodeTexSky")
    try:
        sky.sky_type = "NISHITA"; sky.sun_elevation = math.radians(28); sky.sun_rotation = math.radians(210)
    except Exception:
        pass
    wn.links.new(sky.outputs[0], bg.inputs["Color"]); bg.inputs["Strength"].default_value = 0.35

sun = bpy.data.lights.new("sun", "SUN")
sun.energy = 0.4 if NIGHT else (3.0 if CLEAN else 2.2)
sun.color = (0.62, 0.72, 1.0) if NIGHT else (1.0, 0.95, 0.88)
sun.angle = math.radians(2 if not CLEAN else 8)
SUN = bpy.data.objects.new("sun", sun); S.collection.objects.link(SUN)
SUN.rotation_euler = (math.radians(55), 0, math.radians(35))

# ------------------------------------------------------------------ hospital
M_fin = mat("fin", (0.86, 0.87, 0.89, 1), 0.5 if not NIGHT else 0.35, 0.2 if not NIGHT else 0.5, emis=(1.0, 0.92, 0.8, 1), strength=0.08 if NIGHT else 0.0)
M_core = window_mat("core", (0.04, 0.06, 0.09, 1), (1.0, 0.86, 0.62, 1), 2.5 if NIGHT else 0.0)
M_glass = mat("glass", (0.05, 0.08, 0.1, 1), 0.08, 0.8, emis=(1.0, 0.85, 0.6, 1), strength=0.5 if NIGHT else 0.0)
M_white = mat("white", (0.9, 0.9, 0.9, 1), 0.5)

H = bpy.data.objects.new("hospital", None); S.collection.objects.link(H)
TOWER = bpy.data.objects.new("tower", None); S.collection.objects.link(TOWER); TOWER.parent = H
TH = FLOORS * FH
core = box("core", (TW - 2, TD - 2, TH), (0, 0, TH / 2), M_core, TOWER, bevel=1.5)
# vertical fins around the perimeter, slightly taller than the core (crown)
step = 1.6
fbm = bmesh.new()
for k in range(int(TW / step) + 1):
    for sgn in (-1, 1):
        x = -TW / 2 + k * step; y = sgn * TD / 2
        h = TH + 5 + 3.5 * math.sin(k * 0.45)
        r = bmesh.ops.create_cube(fbm, size=1.0)
        bmesh.ops.scale(fbm, vec=(0.32, 1.3, h), verts=r["verts"])
        bmesh.ops.translate(fbm, vec=(x, y + sgn * 0.5, h / 2), verts=r["verts"])
for k in range(int(TD / step) + 1):
    for sgn in (-1, 1):
        y = -TD / 2 + k * step; x = sgn * TW / 2
        h = TH + 5 + 3.5 * math.sin(k * 0.6 + 1)
        r = bmesh.ops.create_cube(fbm, size=1.0)
        bmesh.ops.scale(fbm, vec=(1.3, 0.32, h), verts=r["verts"])
        bmesh.ops.translate(fbm, vec=(x + sgn * 0.5, y, h / 2), verts=r["verts"])
fme = bpy.data.meshes.new("fins"); fbm.to_mesh(fme); fbm.free()
FINS = bpy.data.objects.new("fins", fme); S.collection.objects.link(FINS); FINS.parent = TOWER; fme.materials.append(M_fin)

# 10-storey block with horizontal bands of fins
BLOCK = bpy.data.objects.new("block", None); S.collection.objects.link(BLOCK); BLOCK.parent = H
box("bcore", (BW - 2, BD - 2, BH), (BX, 0, BH / 2), M_core, BLOCK, bevel=1.0)
bbm = bmesh.new()
for k in range(int(BW / 2.2) + 1):
    for sgn in (-1, 1):
        x = BX - BW / 2 + k * 2.2
        r = bmesh.ops.create_cube(bbm, size=1.0)
        bmesh.ops.scale(bbm, vec=(0.5, 1.0, BH + 1), verts=r["verts"])
        bmesh.ops.translate(bbm, vec=(x, sgn * (BD / 2 + 0.4), (BH + 1) / 2), verts=r["verts"])
bme = bpy.data.meshes.new("bfins"); bbm.to_mesh(bme); bbm.free()
o = bpy.data.objects.new("bfins", bme); S.collection.objects.link(o); o.parent = BLOCK; bme.materials.append(M_fin)

# curved podium: a wave that rises from the tower foot to the top of the block
pbm = bmesh.new(); xs = [(-TW / 2 - 14) + i * 2.0 for i in range(int((BX - BW / 2 + 8 - (-TW / 2 - 14)) / 2.0) + 1)]
def ph(x):
    u = (x - (-TW / 2 - 14)) / (BX - BW / 2 + 8 - (-TW / 2 - 14))
    return 9 + (BH - 9) * ease((u - 0.35) / 0.65) ** 1.3
vs = []
for x in xs:
    h = ph(x); y0, y1 = -24.0, 24.0
    vs.append([pbm.verts.new((x, y0, 0)), pbm.verts.new((x, y0, h)), pbm.verts.new((x, y1, h)), pbm.verts.new((x, y1, 0))])
for a, b in zip(vs, vs[1:]):
    for j in range(3):
        pbm.faces.new((a[j], b[j], b[j + 1], a[j + 1]))
pbm.faces.new(vs[0][::-1]); pbm.faces.new(vs[-1])
pme = bpy.data.meshes.new("podium"); pbm.to_mesh(pme); pbm.free()
POD = bpy.data.objects.new("podium", pme); S.collection.objects.link(POD); POD.parent = H
pme.materials.append(M_fin)
box("lobby", (BX - BW / 2 + 4 + TW / 2 + 10, 44, 6), ((BX - BW / 2 - TW / 2) / 2, 0, 3), M_glass, H)

# ------------------------------------------------------------------ surroundings
if CLEAN:
    bpy.ops.mesh.primitive_plane_add(size=4000)
    bpy.context.object.data.materials.append(mat("floor", (0.42, 0.45, 0.5, 1), 0.7))
else:
    bpy.ops.mesh.primitive_plane_add(size=6000)
    bpy.context.object.data.materials.append(mat("ground", (0.06, 0.065, 0.07, 1) if NIGHT else (0.45, 0.42, 0.36, 1), 0.9))
    # river (stylised Bou Regreg) along +Y
    bpy.ops.mesh.primitive_plane_add(size=1, location=(0, 520, 0.05)); r = bpy.context.object; r.scale = (6000, 260, 1)
    r.data.materials.append(mat("water", (0.01, 0.02, 0.04, 1), 0.05, 0.0))
    # roads + street lights
    M_road = mat("road", (0.03, 0.03, 0.035, 1), 0.8)
    M_lamp = mat("lamp", (1, 0.8, 0.5, 1), 0.5, emis=(1, 0.75, 0.45, 1), strength=12 if NIGHT else 0)
    lbm = bmesh.new()
    for gx in range(-900, 901, 150):
        box("rx", (14, 3000, 0.1), (gx, -300, 0.06), M_road)
        for gy in range(-1800, 380, 45):
            rr = bmesh.ops.create_cube(lbm, size=1.0); bmesh.ops.scale(lbm, vec=(1.2, 1.2, 1.2), verts=rr["verts"])
            bmesh.ops.translate(lbm, vec=(gx + 9, gy, 8), verts=rr["verts"])
    for gy in range(-1800, 381, 150):
        box("ry", (3000, 14, 0.1), (0, gy, 0.06), M_road)
    lme = bpy.data.meshes.new("lamps"); lbm.to_mesh(lme); lbm.free()
    o = bpy.data.objects.new("lamps", lme); S.collection.objects.link(o); lme.materials.append(M_lamp)
    # city blocks: one merged mesh, lit windows via object-space window material
    M_city = window_mat("city", (0.07, 0.07, 0.075, 1) if NIGHT else (0.78, 0.74, 0.66, 1), (1.0, 0.82, 0.55, 1),
                        2.0 if NIGHT else 0.0, density=0.3, scale=(0.4, 0.4))
    cbm = bmesh.new()
    for i in range(1400):
        x = random.uniform(-1500, 1500); y = random.uniform(-2000, 370)
        if abs(x - 30) < 150 and abs(y) < 120:
            continue
        if (x % 150) < 20 or (y % 150) < 20:
            continue
        w_, d_ = random.uniform(14, 40), random.uniform(14, 40)
        h_ = random.choice([6, 9, 12, 12, 15, 18, 22, 28]) * (1.6 if random.random() < 0.05 else 1)
        rr = bmesh.ops.create_cube(cbm, size=1.0)
        bmesh.ops.scale(cbm, vec=(w_, d_, h_), verts=rr["verts"]); bmesh.ops.translate(cbm, vec=(x, y, h_ / 2), verts=rr["verts"])
    cme = bpy.data.meshes.new("city"); cbm.to_mesh(cme); cbm.free()
    o = bpy.data.objects.new("city", cme); S.collection.objects.link(o); cme.materials.append(M_city)
    # warm uplights on the tower at night
    if NIGHT:
        for x, y in [(-30, -30), (30, -30), (-30, 30), (30, 30)]:
            L = bpy.data.lights.new("up", "SPOT"); L.energy = 2.0e5; L.spot_size = math.radians(18); L.color = (1, 0.88, 0.7)
            ob = bpy.data.objects.new("up", L); S.collection.objects.link(ob); ob.location = (x, y, 1)
            ob.rotation_euler = (Vector((0, 0, TH * 0.75)) - ob.location).to_track_quat("-Z", "Y").to_euler()

# ------------------------------------------------------------------ stack / floors helpers (clean set)
SLABS = []
FLOOR_COL = []
if CLEAN:
    func = [(0, 3, 0xD94141), (4, 8, 0x2F80ED), (9, 29, 0x27AE60), (30, 32, 0x8E9AAF)]   # illustrative only
    for i in range(FLOORS):
        col = next(cc for a, b, cc in func if a <= i <= b)
        m = mat(f"slab{i}", srgb(0xF4F5F7) if SHOT == "stack" else srgb(col), 0.45)
        o = box(f"slab{i}", (TW, TD, FH * 0.86), (0, 0, i * FH + FH / 2), m, bevel=0.6)
        SLABS.append(o); FLOOR_COL.append(m)
    core.hide_render = True; FINS.hide_render = SHOT == "stack"
    if SHOT == "floors":
        FINS.hide_render = True
    def hide_tree(ob):
        ob.hide_render = True
        for ch in ob.children:
            hide_tree(ch)
    hide_tree(BLOCK); POD.hide_render = True
    for ob in H.children:
        if ob.name.startswith("lobby"):
            ob.hide_render = True
    # spread layout: a wide, low hospital made of the same 33 floors
    SPREAD = [(((i % 11) - 5) * (TW + 4) - 10, ((i // 11) - 1) * (TD + 6) - 60) for i in range(FLOORS)]

# ------------------------------------------------------------------ camera + compositor
cd = bpy.data.cameras.new("cam"); cd.sensor_fit = "VERTICAL"; cd.clip_start = 0.5; cd.clip_end = 12000
CAM = bpy.data.objects.new("cam", cd); S.collection.objects.link(CAM); S.camera = CAM

S.view_layers[0].use_pass_mist = NIGHT
S.use_nodes = True; ct = S.node_tree; ct.nodes.clear()
rl = ct.nodes.new("CompositorNodeRLayers"); last = rl.outputs["Image"]
if NIGHT:
    fog = ct.nodes.new("CompositorNodeMixRGB"); fog.inputs[2].default_value = srgb(0x0A1830)
    ct.links.new(rl.outputs["Mist"], fog.inputs[0]); ct.links.new(last, fog.inputs[1]); last = fog.outputs[0]
gl = ct.nodes.new("CompositorNodeGlare")
try:
    gl.glare_type = "BLOOM"
except Exception:
    gl.glare_type = "FOG_GLOW"
gl.threshold = 1.0; gl.mix = -0.6 if NIGHT else -0.85
ct.links.new(last, gl.inputs[0])
out = ct.nodes.new("CompositorNodeComposite"); ct.links.new(gl.outputs[0], out.inputs[0])


def look(pos, tgt, fov):
    CAM.location = pos
    CAM.rotation_euler = (Vector(tgt) - Vector(pos)).to_track_quat("-Z", "Y").to_euler()
    cd.angle_y = math.radians(fov)


def frame_state(f, n):
    t = f / max(1, n - 1)
    if SHOT == "hook":
        g = ease(t / 0.62)                                  # tower grows floor by floor
        TOWER.scale = (1, 1, max(0.002, math.floor(g * FLOORS + 0.999) / FLOORS if g < 1 else 1))
        BLOCK.scale = (1, 1, max(0.002, ease((t - 0.1) / 0.4))); POD.scale = (1, 1, max(0.002, ease((t - 0.25) / 0.4)))
        u = ease(t)
        look((lerp(90, 330, u), lerp(-150, -520, u), lerp(18, 190, u)), (25, 0, lerp(20, 62, ease(t / 0.7))), lerp(50, 40, u))
    elif SHOT == "outro":
        u = ease(t)
        look((lerp(170, 700, u), lerp(-260, -1250, u), lerp(95, 420, u)), (35, 0, lerp(70, 40, u)), 36)
    elif SHOT == "facade":
        u = t
        SUN.rotation_euler = (math.radians(lerp(62, 48, u)), 0, math.radians(lerp(10, 70, u)))
        look((lerp(-6, 10, u), -TD / 2 - 18, lerp(92, 100, u)), (lerp(-4, 8, u), 0, lerp(104, 110, u)), 34)
    elif SHOT == "stack":
        for i, o in enumerate(SLABS):
            k = ease((t * 1.25 - 0.1 - i * 0.012) / 0.35)
            sx, sy = SPREAD[i]
            o.location = (lerp(sx, 0, k), lerp(sy, 0, k), lerp(FH * 0.43, i * FH + FH / 2, k) + 18 * math.sin(math.pi * k))
        FINS.hide_render = t < 0.92
        u = ease(t)
        look((lerp(230, 180, u), lerp(-330, -260, u), lerp(150, 120, u)), (lerp(-10, 0, u), lerp(-55, 0, u), lerp(0, 62, u)), lerp(44, 40, u))
    elif SHOT == "floors":
        look((lerp(118, 104, t), -178, 62), (0, 0, 70), 42)


def frames(spec):
    o = []
    for p in spec.split(","):
        if "-" in p:
            a, b = p.split("-"); o += range(int(a), int(b) + 1)
        elif p:
            o.append(int(p))
    return o


N = {"hook": 180, "facade": 360, "stack": 150, "floors": 270, "outro": 360}[SHOT]
os.makedirs(A["out"], exist_ok=True)
T0 = time.time()
for f in frames(A["frames"]):
    t1 = time.time()
    frame_state(f, N)
    S.render.filepath = os.path.join(A["out"], f"{SHOT}_{f:04d}.jpg")
    bpy.ops.render.render(write_still=True)
    print(f"frame {f}: {time.time() - t1:.1f}s", flush=True)
print(f"total {time.time() - T0:.1f}s", flush=True)
