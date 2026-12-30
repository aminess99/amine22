#!/usr/bin/env python3
"""ملفات البيانات التي تدخل الرزمة كما هي: الأجسام والحركات والإعدادات والخطوط ونسيج القميص."""
import json, os, shutil, struct
from fontTools.ttLib import TTFont
from PIL import Image
H = os.path.dirname(os.path.abspath(__file__)); P = H + '/../build/pak'; A = H + '/../../public/football/a/'; os.makedirs(P, exist_ok=True)
for f in ('match.bin', 'moves.dat', 'players.dat', 'kit.tex', 'screen.tex', 'ui.tex', 'stadium.dat', 'plight.tex', *(f for f in (os.listdir(P)) if f.startswith('st_'))):
    if os.path.exists(f'{P}/{f}'): os.remove(f'{P}/{f}')
for f in ('human.bin', 'sfx.bin', 'voice-en.bin'): shutil.copyfile(A + f, f'{P}/{f}')
for f in ('moves.bin', 'motion.bin'): shutil.copyfile(f'{H}/../anim/{f}', f'{P}/{f}')  # حركات هذه النسخة: tools/moves.cjs وtools/motion.cjs
shutil.copyfile(H + '/../voice/ar.bin', f'{P}/voice-ar.bin')  # تعليق هذه النسخة وحدها: voice/make.py ثم bake.py
for f in os.listdir(H + '/../settings'):
    if f.endswith('.json'): shutil.copyfile(f'{H}/../settings/{f}', f'{P}/{f}')
b = open(A + 'human.bin', 'rb').read(); J = json.loads(b[4:4 + struct.unpack('<I', b[:4])[0]]); lin = lambda v: v / 12.92 if v <= .04045 else ((v + .055) / 1.055) ** 2.4
open(P + '/heads.dat', 'wb').write(struct.pack('<i', len(J['heads'])) + b''.join(struct.pack('<3f', *(lin(c / 255) for c in h['skin'][:3])) for h in J['heads']))
im = Image.open(A + 'shirt.webp').convert('RGB').resize((1024, 410), Image.BILINEAR); open(P + '/shirt.raw', 'wb').write(b''.join(bytes((r, min(255, g + q))) for r, g, q in im.getdata()))
for n, s, w in (('title', 'alexandria', 800), ('body', 'ibm-plex-sans-arabic', 400), ('bold', 'ibm-plex-sans-arabic', 700)):
    for k in ('arabic', 'latin'): f = TTFont(f'{H}/../fonts/{s}-{k}-{w}-normal.woff2'); f.flavor = None; f.save(f'{P}/{n}_{k[:2]}.ttf')
print(len(J['heads']), 'وجهاً')
