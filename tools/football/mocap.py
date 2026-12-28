"""ينزّل حركات CMU و100STYLE وQuaternius المختارة في football-assets/clips.json ويفحصها ويكتب التوثيق.
   python3 tools/football/mocap.py        (يحتاج numpy)
   الملفات الأصلية لا تُحفظ في git: هذا السكربت يعيد تنزيل النسخة نفسها بالضبط (rev ثابت)."""
import io, json, struct, os, csv, zipfile, hashlib, urllib.request, concurrent.futures as cf, numpy as np
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../football-assets'); C = json.load(open(ROOT + '/clips.json')); HF = 'https://huggingface.co/datasets/'
def get(u, tries=6):
    import time
    for i in range(tries):
        try: return urllib.request.urlopen(u, timeout=60).read()
        except Exception as e:
            if i == tries - 1: raise
            time.sleep(3 * (i + 1))
def glb(b):
    n = struct.unpack('<I', b[12:16])[0]; return json.loads(b[20:20 + n]), b[28 + n:]
def acc(j, B, i):
    a = j['accessors'][i]; v = j['bufferViews'][a['bufferView']]; T = {5126: '<f4', 5122: '<i2', 5120: 'i1', 5123: '<u2', 5121: 'u1'}[a['componentType']]; k = {'SCALAR': 1, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}[a['type']]
    x = np.frombuffer(B, T, a['count'] * k, v.get('byteOffset', 0) + a.get('byteOffset', 0)).reshape(a['count'], k).astype(float)
    return x / {'<i2': 32767, 'i1': 127, '<u2': 65535, 'u1': 255}[T] if a.get('normalized') else x
def qm(a, b):
    ax, ay, az, aw = a.T; bx, by, bz, bw = b.T; return np.stack([aw*bx+ax*bw+ay*bz-az*by, aw*by-ax*bz+ay*bw+az*bx, aw*bz+ax*by-ay*bx+az*bw, aw*bw-ax*bx-ay*by-az*bz], 1)
def qr(q, v): t = 2 * np.cross(q[:, :3], v); return v + q[:, 3:] * t + np.cross(q[:, :3], t)
def fk(b, fps=60):
    """مواضع كل المفاصل في العالم عند 60 إطاراً/ث"""
    j, B = glb(b); N = j['nodes']; A = j['animations'][0]; end = max(j['accessors'][s['input']]['max'][0] for s in A['samplers']); t = np.arange(0, end + 1e-6, 1 / fps); n = len(t); tr = {}
    for c in A['channels']:
        s = A['samplers'][c['sampler']]; k, v = acc(j, B, s['input'])[:, 0], acc(j, B, s['output'])
        if c['target']['path'] == 'rotation':
            for i in range(1, len(v)):
                if v[i] @ v[i - 1] < 0: v[i] = -v[i]
        x = np.stack([np.interp(t, k, v[:, m]) for m in range(v.shape[1])], 1); tr[c['target']['node'], c['target']['path']] = x / np.linalg.norm(x, axis=1, keepdims=True) if c['target']['path'] == 'rotation' else x
    P, Q, out = {}, {}, {}; par = {c: i for i, x in enumerate(N) for c in x.get('children', [])}
    def go(i):
        if i in P: return
        x = N[i]; T = tr.get((i, 'translation'), np.tile(np.array(x.get('translation', [0, 0, 0]), float), (n, 1))); R = tr.get((i, 'rotation'), np.tile(np.array(x.get('rotation', [0, 0, 0, 1]), float), (n, 1)))
        if i in par: go(par[i]); p = par[i]; P[i] = P[p] + qr(Q[p], T); Q[i] = qm(Q[p], R)
        else: P[i], Q[i] = T, R
        out[x.get('name', str(i))] = P[i]
    for i in range(len(N)): go(i)
    return t, out, j
def pick(o, *names):
    for n in names:
        for k in o:
            if k.lower() == n.lower(): return o[k]
    raise KeyError(names, list(o))
def spd(x, w=3): v = np.linalg.norm(np.gradient(x, 1 / 60, axis=0), axis=1); return np.convolve(np.pad(v, w // 2, mode='edge'), np.ones(w) / w, 'valid')
def look(b, group):
    t, o, j = fk(b); hip = pick(o, 'hips', 'root', 'hip', 'pelvis') if 'DEF-hips' not in o else o['DEF-hips']; L, R = pick(o, 'ltoes', 'lefttoebase', 'LeftToe', 'ltoe', 'LeftToeBase', 'DEF-toe.L'), pick(o, 'rtoes', 'righttoebase', 'RightToe', 'rtoe', 'RightToeBase', 'DEF-toe.R'); g = hip.copy(); g[:, 1] = 0
    s = spd(g, 9); d = {'seconds': round(float(t[-1]), 2), 'fps': 60, 'frames': len(t), 'joints': len(o), 'travel_m': round(float(np.linalg.norm(g[-1] - g[0])), 2), 'path_m': round(float(np.linalg.norm(np.diff(g, axis=0), axis=1).sum()), 2), 'speed_avg': round(float(s.mean()), 2), 'speed_top': round(float(np.percentile(s, 98)), 2)}
    a = np.unwrap(np.arctan2(*np.gradient(g, axis=0)[:, [0, 2]].T)); m = s > 1
    if m.sum() > 20: k = np.where(m)[0]; d['turn_deg'] = round(float(np.degrees(np.median(a[k[-8:]]) - np.median(a[k[:8]]))))
    if group == 'shooting':
        fl, fr = spd(L - hip * [1, 0, 1]), spd(R - hip * [1, 0, 1]); foot, v = ('left', fl) if fl.max() > fr.max() else ('right', fr); k = int(v.argmax()); d.update(foot=foot, contact_frame=k, foot_speed=round(float(v[k]), 1), contact_height_m=round(float((L if foot == 'left' else R)[k, 1] - min(L[:, 1].min(), R[:, 1].min())), 2))
    if group in ('heading', 'falling', 'celebrations', 'goalkeeper'): d['hip_low_m'], d['hip_high_m'] = round(float(hip[:, 1].min()), 2), round(float(hip[:, 1].max()), 2)
    if group == 'heading': d['contact_frame'] = int(hip[:, 1].argmax())
    return d
LIB = {}
def library(s, name):
    """حركة واحدة من مكتبة مضغوطة، في GLB صغير بلا مجسم. البصمة ثابتة: لو تغيّر الملف نتوقف."""
    L = C['library'][s]
    if s not in LIB:
        z = get(L['zip']); assert hashlib.sha256(z).hexdigest() == L['sha256'], 'تغيّر ملف المكتبة'; LIB[s] = glb(zipfile.ZipFile(io.BytesIO(z)).read(L['file']))
    j, B = LIB[s]; A = next(a for a in j['animations'] if a['name'] == name); out, views, accs, new = b'', [], [], {}
    def put(i):
        nonlocal out
        if i not in new:
            x = acc(j, B, i).astype('<f4'); a = j['accessors'][i]; b = x.tobytes(); views.append({'buffer': 0, 'byteOffset': len(out), 'byteLength': len(b)}); accs.append({'bufferView': len(views) - 1, 'componentType': 5126, 'count': a['count'], 'type': a['type'], 'min': x.min(0).tolist(), 'max': x.max(0).tolist()}); out += b; new[i] = len(accs) - 1
        return new[i]
    S = [{'input': put(s['input']), 'output': put(s['output']), 'interpolation': 'LINEAR'} for s in A['samplers']]
    J = {'asset': {'version': '2.0'}, 'scene': 0, 'scenes': j['scenes'][:1], 'nodes': [{k: v for k, v in x.items() if k not in ('mesh', 'skin')} for x in j['nodes']], 'animations': [{'name': name, 'channels': A['channels'], 'samplers': S}], 'accessors': accs, 'bufferViews': views, 'buffers': [{'byteLength': len(out)}]}
    x = json.dumps(J).encode(); x += b' ' * (-len(x) % 4); return b'glTF' + struct.pack('<III', 2, 28 + len(x) + len(out), len(x)) + b'JSON' + x + struct.pack('<I', len(out)) + b'BIN\0' + out
def main():
    meta = {k: {'title': k.split(':')[1]} for x in C['clips'].values() for k in x.values() if k.split(':')[0] in C['library']}
    for s, d in C['sources'].items():
        for l in get(f"{HF}{d['repo']}/resolve/{d['rev']}/metadata.jsonl").decode().splitlines():
            r = json.loads(l); meta[s + ':' + ('%02d_%02d' % (r['subject'], r['trial']) if s == 'cmu' else r['id'])] = r
    jobs = [(g, n, k) for g, x in C['clips'].items() for n, k in x.items()]
    def one(a):
        g, n, k = a; s = k.split(':')[0]; r = meta.get(k)
        if not r: return a, None, 'غير موجود في المصدر', None
        lib = s in C['library']; u = C['library'][s]['zip'] if lib else f"{HF}{C['sources'][s]['repo']}/resolve/{C['sources'][s]['rev']}/{r['files']['skeleton']}"; f = f'{ROOT}/animations/{g}/{n}.glb'
        try:
            b = open(f, 'rb').read() if os.path.exists(f) else library(s, k.split(':')[1]) if lib else get(u); assert b[:4] == b'glTF'; os.makedirs(os.path.dirname(f), exist_ok=True); open(f, 'wb').write(b); d = look(b, g)
            if s == 'cmu' and '%02d' % r['subject'] in C['half_speed']: d = {x: round(v * 2, 2) if x == 'seconds' else round(v / 2, 2) if 'speed' in x and isinstance(v, (int, float)) else v for x, v in d.items()} | {'time_scale': 2}  # سُجّلت 60 لقطة/ث وحُفظت كأنها 120
            return a, dict(url=u, title=r['title'], bytes=len(b), sha256=hashlib.sha256(b).hexdigest(), **d), None, r
        except Exception as e: return a, None, repr(e)[:300], r
    with cf.ThreadPoolExecutor(5) as ex: res = list(ex.map(one, jobs))
    M, K, rows = {}, {}, []
    LIC = {'cmu': ('CMU Graphics Lab', 'https://mocap.cs.cmu.edu/', 'CMU terms (free for all uses)', 'مطلوب للنشر العلمي؛ نذكره دائماً', 'لا يجوز بيع بيانات الحركة وحدها، ولو بعد تحويلها'), '100style': ('Ian Mason (100STYLE)', 'https://www.ianxmason.com/100style/', 'CC BY 4.0', 'نعم', 'لا، بشرط ذكر المصدر'), 'ual': ('Quaternius (Universal Animation Library)', 'https://opengameart.org/content/universal-animation-library', 'CC0 1.0', 'لا، ونذكره تقديراً', 'لا')}
    for (g, n, k), d, e, r in res:
        if not d: print('✗', g, n, k, e); continue
        s, c = k.split(':'); M[f'{g}/{n}'] = dict(source=s, clip=c, **{x: d[x] for x in d if x not in ('url',)}, root_motion=d['path_m'] > .3)
        if 'contact_frame' in d: K[f'{g}/{n}'] = {'frame': d['contact_frame'], 'foot': d.get('foot'), 'method': 'أقصى سرعة للقدم (تقدير آلي)' if g == 'shooting' else 'أعلى نقطة في القفز (تقدير آلي)'}
        L = LIC[s]; rows.append([f'animations/{g}/{n}.glb', L[0], L[1], d['url'], 'GLB', '', f"{d['frames']} @ 60", f"{ {'cmu': 'CMU', 'ual': 'Rigify'}.get(s, 'XSens') } {d['joints']} عقدة", 'نعم' if d['path_m'] > .3 else 'ثابتة في المكان', L[2], 'نعم', 'نعم', 'نعم', L[3], L[4]])
    O = ROOT + '/documentation/'; json.dump(M, open(O + 'animation_manifest.json', 'w'), ensure_ascii=False, indent=1); json.dump(K, open(O + 'contact_frames.json', 'w'), ensure_ascii=False, indent=1)
    old = [r for r in csv.reader(open(O + 'asset_licenses.csv', encoding='utf-8-sig'))][1:] if os.path.exists(O + 'asset_licenses.csv') else []; rows = rows + [r for r in old if r and not r[0].startswith('animations/')]
    with open(O + 'asset_licenses.csv', 'w', newline='', encoding='utf-8-sig') as f: w = csv.writer(f); w.writerow(['اسم الملف', 'صاحبه', 'رابط المصدر الأصلي', 'رابط التحميل', 'النوع', 'المثلثات', 'الإطارات وFPS', 'الهيكل العظمي', 'Root Motion', 'الترخيص', 'تجاري', 'تعديل', 'دمج في لعبة تجارية', 'ذكر المصدر', 'قيود إعادة التوزيع']); w.writerows(rows)
    for g, n, src in (('locomotion', 'run_start', 'cmu'), ('locomotion', 'run', '100style')):  # الهيكل في وضعيته المرجعية، بلا حركة
        j, B = glb(open(f'{ROOT}/animations/{g}/{n}.glb', 'rb').read()); j.pop('animations'); x = json.dumps(j).encode(); x += b' ' * (-len(x) % 4); B += b'\0' * (-len(B) % 4); os.makedirs(ROOT + '/animations/skeleton', exist_ok=True)
        open(f'{ROOT}/animations/skeleton/{src}_rest.glb', 'wb').write(b'glTF' + struct.pack('<III', 2, 28 + len(x) + len(B), len(x)) + b'JSON' + x + struct.pack('<I', len(B)) + b'BIN\0' + B)
    print(len(rows), 'من', len(jobs), round(sum(d['bytes'] for _, d, _, _ in res if d) / 1e6, 1), 'MB')
if __name__ == '__main__': main()
