#!/usr/bin/env python3
"""سماوات حقيقية (HDRI) من polyhaven.com برخصة CC0 ← art/sky_*.webp. النصف العلوي فقط، والشمس في جهة ضوء اللعبة.
يحتاج ملفات ‎*_puresky_2k.hdr في مجلد باسم الصورة:  python3 -I tools/sky.py <مجلد>      المدى M يطابق SKYM في src/render/stadium.cpp"""
import math, os, sys
import numpy as np
from PIL import Image
D = sys.argv[1]; A = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../art')
def hdr(f):
    a = np.frombuffer(open(f, 'rb').read(), np.uint8); d = a.tobytes(); i = d.index(b'\n\n') + 2; j = d.index(b'\n', i); p = d[i:j].split(); h, w = int(p[1]), int(p[3]); o = j + 1; im = np.zeros((h, w, 4), np.uint8)
    for y in range(h):
        o += 4
        for c in range(4):
            x = 0
            while x < w:
                n = int(a[o])
                if n > 128: im[y, x:x + n - 128, c] = a[o + 1]; o += 2; x += n - 128
                else: im[y, x:x + n, c] = a[o + 1:o + 1 + n]; o += 1 + n; x += n
    e = im[..., 3].astype(np.float32); return im[..., :3].astype(np.float32) * np.where(e > 0, 2. ** (e - 136), 0)[..., None]
Y = np.array([.2126, .7152, .0722], np.float32)
# اسم: ملف، سطوع الوسط، المدى، جهة الضوء (x,z)، تشبع، لون
T = {'sky_day': ('kloofendal_48d_partly_cloudy', .30, 2, (-24, 25), 1.0, (1, 1, 1)), 'sky_day_r': ('kloofendal_overcast', .30, 1, (-24, 25), .8, (1, 1, 1)), 'sky_dusk': ('belfast_sunset', .15, 2, (-14, 26), 1.25, (1, 1, 1)),
     'sky_dusk_r': ('kloofendal_overcast', .075, 1, (-14, 26), .8, (1.08, .95, 1.1)), 'sky_night': ('kloppenheim_02', .0032, .12, (-10, 20), 1.2, (.8, .95, 1.3)), 'sky_night_r': ('kloppenheim_07', .0075, .12, (-10, 20), .9, (.9, 1, 1.12))}
for n, (f, mid, M, (sx, sz), sat, tint) in T.items():
    c = hdr(f'{D}/{f}.hdr')[:512]; l = c @ Y; x = np.unravel_index(l.argmax(), l.shape)[1]; c = np.roll(c, int(round((math.atan2(sz, sx) / 2 / math.pi + .5) * 2048)) - x, 1) * (mid / np.median(l)); l = (c @ Y)[..., None]; c = np.maximum(l + (c - l) * sat, 0) * np.array(tint, np.float32)
    c = np.clip(c / M, 0, 1); s = np.where(c <= .0031308, c * 12.92, 1.055 * np.maximum(c, 1e-6) ** (1 / 2.4) - .055); Image.fromarray((s * 255 + .5).astype(np.uint8)).save(f'{A}/{n}.webp', quality=92, method=6); print(n, os.path.getsize(f'{A}/{n}.webp') // 1024, 'KB')
