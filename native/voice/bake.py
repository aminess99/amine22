#!/usr/bin/env python3
"""يوحد شدة المقاطع حسب نبرتها ويكتب ar.bin.   python3 bake.py <مجلد العمل>"""
import sys, os, json, struct, subprocess, numpy as np
from concurrent.futures import ThreadPoolExecutor
W = sys.argv[1]; H = os.path.dirname(os.path.abspath(__file__)); from make import B, R
C = np.load(W + '/clips.npy', allow_pickle=True)[0]; mood = {k: m for m, L in B for k, _ in L}; DB = {'calm': -19.5, 'news': -19, 'hot': -17.5, 'shout': -16, 'goal': -15, 'amazed': -18, 'call': -18}
def enc(k):
    x = C[k][2].astype('float64'); n = R // 20; e = np.sqrt([(x[i:i + n] ** 2).mean() for i in range(0, len(x), n)]); loud = np.sqrt((e[e > e.max() * .25] ** 2).mean()); x *= 10 ** (DB[mood[k]] / 20) / loud; x = np.where(np.abs(x) > .7, np.sign(x) * (.7 + .28 * np.tanh((np.abs(x) - .7) / .28)), x); f = R // 125; x[:f] *= np.linspace(0, 1, f); g = min(len(x), R // 14); x[-g:] *= np.linspace(1, 0, g)
    return subprocess.run(['ffmpeg', '-v', 'error', '-f', 'f32le', '-ac', '1', '-ar', str(R), '-i', '-', '-c:a', 'libmp3lame', '-b:a', '56k', '-write_xing', '0', '-id3v2_version', '0', '-f', 'mp3', '-'], input=x.astype('<f4').tobytes(), capture_output=True, check=True).stdout
DROP = {'shot0', 'g:تشيدي'}  # لم يُفهم نطقها في الفحص. تُعاد أرقام أخواتها لأن اللعبة تعدها بالتتابع
K, name, cnt = [], {}, {}
for k in (k for _, L in B for k, _ in L if k in C and k not in DROP):
    q = k if ':' in k else k.rstrip('0123456789'); K.append(k); name[k] = k if ':' in k else q + str(cnt.get(q, 0)); cnt[q] = cnt.get(q, 0) + 1
idx, blob = {}, b''
with ThreadPoolExecutor(3) as p:
    for k, d in zip(K, p.map(enc, K)): idx[name[k]] = [len(blob), len(d)]; blob += d
j = json.dumps(idx, ensure_ascii=False, separators=(',', ':')).encode(); open(H + '/ar.bin', 'wb').write(struct.pack('<I', len(j)) + j + blob); print(len(idx), 'مقطعاً', f'{len(blob) / 1e6:.1f} م.ب')
