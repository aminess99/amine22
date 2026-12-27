"""يستخرج جمل التعليق من حزمتي اللعبة إلى ملفات OGG مستقلة مع نصوصها: football-assets/audio/commentary/{ar,en}/ وindex.json
  python3 commentary.py      (يحتاج ffmpeg)
الصوت مولّد بأداة Piper المجانية، وليس تسجيلاً لأي معلّق حقيقي. لإنتاج جمل جديدة: أضفها في voice.py وشغّله ثم شغّل هذا."""
import json, struct, subprocess, os, re, sys
from concurrent.futures import ThreadPoolExecutor
H = os.path.dirname(os.path.abspath(__file__)); G = H + '/../../public/football/'; O = H + '/../../football-assets/audio/commentary'
sys.path.insert(0, H); import voice
src = open(G + 'data.js', encoding='utf8').read(); names = {k: re.findall(r"'([^']+)'", v) for k, v in re.findall(r"^  (\w\w): \[(.*?)\],$", src.split('const NAMES')[1].split('};')[0], re.M)}; teams = re.findall(r"\{ id: '(\w+)', n: '([^']+)'", src)
ent = [y for x in voice.ENT.split(',') for y in ([x] if x == 'Saudi Arabia' else x.split())]; idx, jobs = {}, []
for lang, L in (('ar', voice.AR), ('en', voice.EN)):
    b = open(f'{G}a/voice-{lang}.bin', 'rb').read(); n = struct.unpack('<I', b[:4])[0]; J = json.loads(b[4:4 + n]); os.makedirs(f'{O}/{lang}', exist_ok=True)
    T = {f'{k}{i}': (f'{k}_{i + 1}', t) for k, l in L.items() for i, t in enumerate(l)}
    for k, l in names.items(): T |= {'n:' + a: (f'name_{e.lower()}', a if lang == 'ar' else e) for a, e in zip(l, voice.ENN[k].split())}
    T |= {'t:' + i: (f'team_{i}', a if lang == 'ar' else ent[j]) for j, (i, a) in enumerate(teams)}
    for k, (o, l) in J.items(): f, t = T[k]; f = f'{lang}/{f}.ogg'; assert f not in idx, f; idx[f] = dict(key=k, text=t); jobs.append((f, b[4 + n + o:4 + n + o + l]))
def enc(j): subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 'mp3', '-i', '-', '-map_metadata', '-1', '-fflags', '+bitexact', '-flags:a', '+bitexact', '-c:a', 'libvorbis', '-q:a', '4', f'{O}/{j[0]}'], input=j[1], check=True)
list(ThreadPoolExecutor(4).map(enc, jobs)); json.dump(dict(voices=dict(ar='Piper ar_JO-clartts-medium (ClArTTS, CC BY 4.0)', en='Piper en_US-joe-medium (CC0)'), files=idx), open(O + '/index.json', 'w'), ensure_ascii=False, indent=1); print(len(idx), 'جملة')
