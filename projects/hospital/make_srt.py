"""SRT subtitles from the script text, timed with Whisper word timings (vo/words.json) + section offsets (plan.json)."""
import json, re
P = json.load(open('plan.json')); W = json.load(open('vo/words.json')); S = dict(json.load(open('vo/sections.json', encoding='utf-8')))
def ts(x):
    h, r = divmod(x, 3600); m, s = divmod(r, 60); return f"{int(h):02d}:{int(m):02d}:{s:06.3f}".replace('.', ',')
out, n = [], 0
for k, off in P['SEC'].items():
    txt = S[k]; ws = W[k]
    parts = [p.strip() for p in re.split(r'(?<=[.؟!…])\s+|\n', txt) if p.strip()]
    total = sum(len(p.split()) for p in parts); acc = 0
    for p in parts:
        nw = len(p.split())
        i0 = min(len(ws) - 1, round(acc / total * len(ws))); i1 = min(len(ws) - 1, max(i0, round((acc + nw) / total * len(ws)) - 1))
        a, b = ws[i0][0], ws[i1][1]; acc += nw
        # long lines -> two cues
        chunks = [p] if nw <= 12 else [' '.join(p.split()[:nw // 2]), ' '.join(p.split()[nw // 2:])]
        for c, ch in enumerate(chunks):
            ca = a + (b - a) * c / len(chunks); cb = a + (b - a) * (c + 1) / len(chunks)
            n += 1; out.append(f"{n}\n{ts(off + ca)} --> {ts(off + cb - 0.05)}\n{ch}\n")
open('hospital_subtitles_ar.srt', 'w', encoding='utf-8').write('\n'.join(out))
print(n, 'cues')
