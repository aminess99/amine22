#!/usr/bin/env python3
"""صور اللعبة ← ASTC بكل مستوياتها المصغّرة، ثم كل الملفات في build/game.pak واحد. تقرؤها بطاقة الرسوم كما هي: تحميل فوري وذاكرة أقل."""
import json, os, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__)); B = os.path.join(HERE, '../build'); A = os.path.join(HERE, '../../public/football/a'); PAK = B + '/pak'
G = lambda n: f'{A}/{n}.webp'
I = lambda n: f'{B}/img/{n}.png'
# اسم: ملف، sRGB، كتلة، أكبر عرض
L = {'heads': (G('heads'), 1, 5, 4096), 'heads_n': (G('heads_n'), 0, 5, 2048), 'body': (G('body'), 0, 5, 1024), 'body_n': (G('body_n'), 0, 5, 1024), 'turf': (G('turf'), 0, 6, 2048), 'turf_n': (G('turf_n'), 0, 6, 2048), 'ball': (G('ball'), 1, 5, 1024), 'ball_n': (G('ball_n'), 0, 5, 1024), 'conc_n': (G('conc_n'), 0, 6, 1024), 'metal_n': (G('metal_n'), 0, 6, 1024), 'crowd': (G('crowd'), 1, 5, 1024), 'faces': (G('faces'), 1, 5, 1280),
     'dig': (f'{HERE}/../art/dig.png', 0, 4, 2048), 'led': (I('led'), 1, 4, 4096), 'net': (I('net'), 1, 5, 512), 'sky_day': (I('sky_day'), 1, 4, 512), 'sky_dusk': (I('sky_dusk'), 1, 4, 512), 'sky_night': (I('sky_night'), 1, 4, 512), **{f'sky_{l}_r': (I(f'sky_{l}_r'), 1, 4, 512) for l in ('day', 'dusk', 'night')}, **{f'plight{i}': (I(f'plight{i}'), 0, 4, 1024) for i in range(1, 5) if os.path.exists(I(f'plight{i}'))}}
for n, f, b, mx in (('hero', 'hero.webp', 5, 2560), ('bg', 'bg.webp', 6, 2560), ('load', 'load.webp', 6, 2560), ('tiles', 'tiles.webp', 5, 1536), ('cards', 'cards.webp', 4, 1024), ('icons', 'icons.png', 4, 512)): L['art_' + n] = (f'{HERE}/../art/{f}', 1, b, mx)
for n in json.load(open(B + '/texs.json')): L[n] = (I(n), 1, 6, 2048)
def one(n):
    f, srgb, bl, mx = L[n]; out = f'{PAK}/{n}.tex'
    if os.path.exists(out) and os.path.getmtime(out) > max(os.path.getmtime(f), os.path.getmtime(__file__)): return n, os.path.getsize(out)
    im = Image.open(f); im = im.convert('RGBA' if 'A' in im.getbands() or im.mode == 'P' and 'transparency' in im.info else 'RGB')
    if im.width > mx: im = im.resize((mx, im.height * mx // im.width), Image.LANCZOS)
    w, h = im.size; lv = []; d = b''
    with tempfile.TemporaryDirectory() as t:
        while True:
            im.save(t + '/a.png'); subprocess.run(['astcenc', '-cs' if srgb else '-cl', t + '/a.png', t + '/a.astc', f'{bl}x{bl}', '-medium', '-silent', '-j', '1'], check=True); q = open(t + '/a.astc', 'rb').read()[16:]; assert len(q) == ((im.width + bl - 1) // bl) * ((im.height + bl - 1) // bl) * 16; lv.append(q)
            if max(im.size) == 1: break
            im = im.resize((max(1, im.width // 2), max(1, im.height // 2)), Image.BOX)
    open(out, 'wb').write(struct.pack('<8i', w, h, len(lv), bl, srgb, 0, 0, 0) + b''.join(lv)); return n, os.path.getsize(out)
if len(sys.argv) > 1: L = {k: v for k, v in L.items() if k in sys.argv[1:]}
with ThreadPoolExecutor(4) as p: r = list(p.map(one, sorted(L, key=lambda k: -os.path.getsize(L[k][0]))))
print(f'{len(r)} صورة، {sum(x[1] for x in r) / 1e6:.1f} م.ب')
fs = sorted(os.listdir(PAK)); rd = lambda f: open(PAK + '/' + f, 'rb').read(); D = [rd(f) for f in fs]; o = 8 + 40 * len(fs); o = (o + 63) & ~63; H = struct.pack('<4si', b'SFPK', len(fs)); body = b''; at = o
parts = []
for f, d in zip(fs, D): H += struct.pack('<32sii', f.encode(), at, len(d)); d += b'\0' * (-len(d) % 64); parts.append(d); at += len(d)
os.makedirs(B + '/assets', exist_ok=True); open(B + '/assets/game.pak', 'wb').write(H.ljust(o, b'\0') + b''.join(parts)); print(f'game.pak {at / 1e6:.1f} م.ب، {len(fs)} ملف')
