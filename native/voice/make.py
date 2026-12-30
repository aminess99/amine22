#!/usr/bin/env python3
"""يسجل تعليق نسخة C++ بـ Gemini TTS عبر OpenRouter ثم يقطعه جملة جملة ويتحقق منه بالتعرف على الكلام.
  python3 make.py <مجلد العمل> [رقم دفعة...]      يحتاج: ffmpeg، faster-whisper، ومفتاح OpenRouter في OPENROUTER_KEY
الناتج ar.bin: طول الفهرس (uint32) + فهرس JSON {مفتاح: [بداية, طول]} + مقاطع MP3. الدفعة المسجلة لا تُسجل مرتين."""
import sys, os, re, json, subprocess, struct, difflib
from concurrent.futures import ThreadPoolExecutor
import numpy as np
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H); sys.path.insert(0, H + '/../../tools/football')
from lines_ar import WHO, MOOD, G, N
VOICE = 'Fenrir'; W = sys.argv[1]; only = set(map(int, sys.argv[2:])); os.makedirs(W, exist_ok=True); R = 24000
vow = dict(re.findall(r"'([^']+)': '([^']+)'", re.search(r'^VOW = (\{.*?\})$', open(H + '/../../tools/football/voice.py', encoding='utf8').read(), re.M)[1]))
src = open(H + '/../../public/football/data.js', encoding='utf8').read(); names = [n for _, v in re.findall(r"^  (\w\w): \[(.*?)\],$", src.split('const NAMES')[1].split('};')[0], re.M) for n in re.findall(r"'([^']+)'", v)]
B = []  # دفعات: (نبرة، [(مفتاح، نص)])
for mood, d in G:
    L = [(f'{k}{i}', t) for k, l in d.items() for i, t in enumerate(l)]; n = -(-len(L) // 16)
    for i in range(n): B.append((mood, L[i * len(L) // n:(i + 1) * len(L) // n]))
for k, (mood, t) in N.items():
    c = 10 if k == 'g' else 19
    for i in range(0, len(names), c): B.append((mood, [(f'{k}:{x}', t.format(vow.get(x, x).rstrip('ْ'))) for x in names[i:i + c]]))
def wavf(i): return f'{W}/{i:02d}.wav'
def tts(i):
    if os.path.exists(wavf(i)): return
    mood, L = B[i]; b = json.dumps({'model': 'google/gemini-3.8-flash-tts', 'voice': VOICE, 'input': '\n\n'.join(t for _, t in L), 'instructions': WHO + MOOD[mood], 'response_format': 'wav'}, ensure_ascii=False)
    for _ in range(3):
        r = subprocess.run(['curl', '-s', '-m', '280', '-o', wavf(i) + '.t', '-w', '%{http_code}', 'https://openrouter.ai/api/v1/audio/speech', '-H', 'Authorization: Bearer ' + os.environ.get('OPENROUTER_KEY', 'x'), '-H', 'Content-Type: application/json', '--data-binary', '@-'], input=b.encode(), capture_output=True)
        if r.stdout == b'200' and open(wavf(i) + '.t', 'rb').read(4) == b'RIFF': os.rename(wavf(i) + '.t', wavf(i)); return
        print(i, r.stdout, open(wavf(i) + '.t', 'rb').read(200) if os.path.exists(wavf(i) + '.t') else '')
def pcm(f, r=R): return np.frombuffer(subprocess.run(['ffmpeg', '-v', 'error', '-i', f, '-ac', '1', '-ar', str(r), '-f', 'f32le', '-'], capture_output=True).stdout, '<f4').copy()
norm = lambda t: re.sub(r'(.)\1{2,}', r'\1', re.sub(r'[^\w ]', '', re.sub('[\u064b-\u0652]', '', t).translate(str.maketrans('أإآىةؤئ', 'اااايوي')).replace('جو', 'غو'))).strip()
def islands(x):
    """مواضع الكلام: كل ما بينه صمت"""
    h = R // 100; e = np.sqrt(np.convolve(x ** 2, np.ones(h * 2) / h / 2, 'same')[::h]); on = e > max(.004, np.percentile(e, 95) * .035); a = np.flatnonzero(np.diff(np.r_[0, on, 0])); s = a[::2]; t = a[1::2]; o = []
    for p, q in zip(s, t):
        if o and p - o[-1][1] < 12: o[-1][1] = q
        else: o.append([p, q])
    return [(p * h, q * h) for p, q in o if q - p >= 9]
if __name__ == '__main__':
    todo = [i for i in range(len(B)) if not only or i in only]; print(len(B), 'دفعة،', sum(len(l) for _, l in B), 'جملة'); list(ThreadPoolExecutor(6).map(tts, todo))
    for i in todo: x = pcm(wavf(i)); print(i, B[i][0], len(B[i][1]), 'جمل', len(islands(x)), 'جزر', f'{len(x) / R:.0f} ث')
    # ---- التقطيع: أطول فترات الصمت هي ما بين الجمل ----
    clips, weak = {}, []
    for i in todo:
        x = pcm(wavf(i)); I = islands(x); L = B[i][1]; gap = sorted(range(1, len(I)), key=lambda k: I[k - 1][1] - I[k][0])[:len(L) - 1]; cut = [0] + sorted(gap) + [len(I)]; inner = [I[k][0] - I[k - 1][1] for k in range(1, len(I)) if k not in gap]; outer = [I[k][0] - I[k - 1][1] for k in gap]
        if len(I) < len(L) or (inner and min(outer) < max(inner) * 1.25): weak.append(i); print('حدود غير واضحة', i, B[i][0], f'{min(outer) / R:.2f} < {max(inner, default=0) / R:.2f}', len(I), len(L))
        if len(I) < len(L): continue
        for (k, t), a, b in zip(L, cut, cut[1:]): clips[k] = (i, t, x[max(0, I[a][0] - R // 50):I[b - 1][1] + R // 12])
    json.dump(weak, open(W + '/weak.json', 'w')); np.save(W + '/clips.npy', np.array([clips], dtype=object), allow_pickle=True); print(len(clips), 'مقطعاً', f'{sum(len(c[2]) for c in clips.values()) / R / 60:.1f} دقيقة')
