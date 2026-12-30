#!/usr/bin/env python3
"""يتحقق من كل مقطع بالتعرف على الكلام (Whisper) ويكتب درجة تطابقه مع نصه.   python3 check.py <مجلد العمل> <جزء> <أجزاء>"""
import sys, json, numpy as np, scipy.signal as ss, difflib
W, a, n = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]); sys.argv = sys.argv[:2]
from make import norm
from faster_whisper import WhisperModel
m = WhisperModel('small', device='cpu', compute_type='int8', cpu_threads=1); C = np.load(W + '/clips.npy', allow_pickle=True)[0]; out = {}
try: old = json.load(open(f'{W}/score{a}.json'))
except Exception: old = {}
for k in sorted(C)[a::n]:
    i, t, x = C[k]; sig = f'{len(x)}'
    if k in old and old[k][3] == sig: out[k] = old[k]; continue
    s, _ = m.transcribe(np.pad(ss.resample_poly(x, 2, 3).astype('float32'), 6000), language='ar', beam_size=2, condition_on_previous_text=False); h = ' '.join(q.text for q in s); out[k] = [round(difflib.SequenceMatcher(None, norm(t), norm(h)).ratio(), 2), t, h, sig, i, round(len(x) / 24000, 2)]
json.dump(out, open(f'{W}/score{a}.json', 'w'), ensure_ascii=False)
