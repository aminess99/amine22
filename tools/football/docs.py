"""يكمل ملفات التوثيق من الملفات الموجودة فعلاً: animation_manifest.json وcontact_frames.json وasset_licenses.csv وfile_index.json وCREDITS.md
  python3 docs.py          يعاد تشغيله بعد أي إضافة. لا يكتب صفاً لملف غير موجود."""
import json, csv, os, re, glob
H = os.path.dirname(os.path.abspath(__file__)); A = os.path.abspath(H + '/../../football-assets'); D = A + '/documentation/'; J = lambda f: json.load(open(f, encoding='utf8'))
def W(f, x): json.dump(x, open(f, 'w', encoding='utf8'), ensure_ascii=False, indent=1); open(f, 'a').write('\n')
# ---- الحركات
M = J(D + 'animation_manifest.json'); C = J(D + 'contact_frames.json'); src = open(H + '/moves-list.cjs', encoding='utf8').read(); mm = open(H + '/motion.cjs', encoding='utf8').read(); inmm = lambda k: bool(re.search(r"['/ ]" + re.escape(k.split('/')[1]) + r"[' ]", mm)); used = lambda k: bool(re.search(r"['/]" + re.escape(k.split('/')[1]) + r"'", src))
if os.path.exists(A + '/animations/soccer/manifest.json'): M |= J(A + '/animations/soccer/manifest.json')
CORE = 'dribbling passing shooting goalkeeper tackling'.split(); LIC = {'cmu': 'CMU: مجاني لكل استعمال، ويُمنع بيع بيانات الحركة وحدها', '100style': 'CC BY 4.0', 'ual2': 'CC0 1.0', 'rohr': 'مجاني تجارياً، ويُمنع إعادة توزيع الملفات منفصلة'}
for k, v in M.items():
    c = k.split('/')[0]; v['category'] = c; v['license'] = LIC[v['source']]; v['in_game'] = v['source'] != '100style' and used(k) or v['source'] != 'rohr' and inmm(k); v['tpose_reference'] = {'cmu': 'animations/skeleton/cmu_rest.glb', '100style': 'animations/skeleton/100style_rest.glb', 'rohr': 'العقد في وضع الراحة داخل الملف نفسه', 'ual2': 'العقد في وضع الراحة داخل الملف نفسه'}[v['source']]
    v['quality'] = {'rohr': 'عالية: مسجلة لكرة القدم', '100style': 'عالية: تسجيل نظيف', 'ual2': 'عالية: رسمها محرّك، وليست تسجيلاً', 'cmu': 'متوسطة: تسجيل قديم عام، يحتاج تنعيماً'}[v['source']]; v['importance'] = 'أساسية' if v['in_game'] else 'مهمة' if c in CORE or k in ('locomotion/walk', 'locomotion/run', 'locomotion/idle') else 'إضافية'
    if v['source'] == 'rohr' and v.get('contact_frame'): C[k] = dict(frame=v['contact_frame'], foot=v['foot'], method='أقصى سرعة للقدم (تقدير آلي)' + ('؛ الأقوى من عدة لمسات' if c == 'dribbling' else ''))
    v.setdefault('foot', C.get(k, {}).get('foot')); v.setdefault('contact_frame', C.get(k, {}).get('frame'))
W(D + 'animation_manifest.json', M); W(D + 'contact_frames.json', C)
# ---- الرخص: صف لكل ملف
P = D + 'asset_licenses.csv'; R = list(csv.reader(open(P, encoding='utf-8-sig'))); head, rows = R[0], {r[0]: r for r in R[1:] if not r[0].startswith(('audio/', 'animations/soccer/', 'documentation/')) or False}
yes = lambda credit, limit, lic: [lic, 'نعم', 'نعم', 'نعم', credit, limit]; HF = {'fsd': 'https://huggingface.co/datasets/Fhrozen/FSD50k', 'laion': 'https://huggingface.co/datasets/benjamin-paine/freesound-laion-640k'}
import sys; sys.path.insert(0, H)
SRC = eval('{' + open(H + '/sound.py', encoding='utf8').read().split('SRC = {')[1].split('\n}\n')[0].split("\n# اسم:")[0].rsplit('}', 1)[0] + '}', dict(Z='CC0 1.0', B3='CC BY 3.0', B4='CC BY 4.0')); S = J(A + '/audio/manifest.json')
for f, v in S.items():
    ids = [s['id'] for s in v['sources']]; ls = sorted({s['license'] for s in v['sources']}); by = [l for l in ls if l != 'CC0 1.0']
    rows['audio/' + f] = ['audio/' + f, ' + '.join(s['author'] for s in v['sources']), ' '.join(s['url'] for s in v['sources']), ' '.join(sorted({HF[SRC[i][3]] for i in ids})), 'OGG Vorbis 48k', '', f"{v['seconds']} ث", '', ''] + yes('نعم' if by else 'لا', 'لا، بشرط ذكر المصدر' if by else 'لا قيود', ' + '.join(ls))
I = J(A + '/audio/commentary/index.json')
for f, v in I['files'].items():
    ar = f[:2] == 'ar'; n = 'audio/commentary/' + f; rows[n] = [n, 'مولّد بأداة Piper لهذه اللعبة' + (' (صوت مدرَّب على ClArTTS)' if ar else ''), 'https://huggingface.co/rhasspy/piper-voices/tree/main/' + ('ar/ar_JO/clartts/medium' if ar else 'en/en_US/joe/medium'), 'https://github.com/aminess99/amine22/tree/claude/friendly-heisenberg-dwakig/tools/football/voice.py', 'OGG Vorbis', '', '', '', ''] + yes('نعم' if ar else 'لا', 'لا، بشرط ذكر المصدر' if ar else 'لا قيود', 'CC BY 4.0' if ar else 'CC0 1.0')
for k, v in M.items():
    if v['source'] == 'rohr': n = f'animations/{k}.glb'; rows[n] = [n, 'Anderson Rohr', 'https://andersonrohr.gumroad.com/l/mocap_pack5', 'https://andersonrohr.gumroad.com/l/mocap_pack5', 'GLB', '', f"{v['frames']} @ {v['fps']}", 'Mixamo، 19 عقدة', 'نعم' if v['root_motion'] else 'ثابتة في المكان'] + yes('لا (اختياري)', 'نعم: يُمنع نشر الملفات منفصلة. تبقى محلية', 'مجاني تجارياً بشروط صاحبها')
for n, o, u, l, x in (('cmu_rest', 'CMU Graphics Lab', 'https://mocap.cs.cmu.edu/', LIC['cmu'], 'يُمنع بيع بيانات الحركة وحدها'), ('100style_rest', 'Ian Mason (100STYLE)', 'https://www.ianxmason.com/100style/', 'CC BY 4.0', 'لا، بشرط ذكر المصدر')): f = f'animations/skeleton/{n}.glb'; rows[f] = [f, o, u, u, 'GLB', '', 'وضع الراحة', n.split('_')[0], ''] + yes('نعم', x, l)
order = sorted(rows.values(), key=lambda r: r[0]); assert all(len(r) == 15 for r in order), [r for r in order if len(r) != 15][:2]
with open(P, 'w', encoding='utf-8-sig', newline='') as h: csv.writer(h, lineterminator='\n').writerows([head] + order)
# ---- فهرس كل الملفات: النوع والجودة والأهمية
def cls(f):
    t = f.split('/')
    if t[0] == 'animations': v = M.get('/'.join(t[1:])[:-4]); return (v['quality'], v['importance']) if v else ('مرجع', 'أساسية')
    if t[0] == 'audio': return ('مولّد بالحاسوب، نطقه مفحوص آلياً', 'أساسية' if '/name_' not in f else 'إضافية') if t[1] == 'commentary' else ('تسجيل حقيقي', 'أساسية')
    if t[0] == 'stadiums': return ('أصلي، منخفض المضلعات', 'أساسية')
    return ('عالية' if 'lod0' in f or t[1] in ('heads', 'uniforms') else 'متوسطة للهاتف' if 'lod1' in f else 'للبعيد' if 'lod2' in f else 'جيدة', 'أساسية' if t[1] in ('lod0', 'lod1', 'lod2', 'uniforms') else 'مهمة')
X = {}
for r in order: q = cls(r[0]); p = f'{A}/{r[0]}'; X[r[0]] = dict(kind=r[0].split('/')[0], quality=q[0], importance=q[1], license=r[9], kb=round(os.path.getsize(p) / 1024, 1) if os.path.exists(p) else None, in_repo=not r[0].startswith('animations/'), web='web/' + r[0] if r[0].endswith('.glb') else None)
W(D + 'file_index.json', X)
# ---- ذكر المصادر
used_ids = sorted({s['id'] for v in S.values() for s in v['sources']}); by = [i for i in used_ids if SRC[i][2] != 'CC0 1.0']; z = [i for i in used_ids if SRC[i][2] == 'CC0 1.0']
line = lambda i: f'- "{SRC[i][0]}" by {SRC[i][1]}, https://freesound.org/s/{i}/, {SRC[i][2]}'
snd = 'Sounds from Freesound (cut, faded, filtered and mixed for this game). CC BY licences: https://creativecommons.org/licenses/by/3.0/ and /by/4.0/\n' + '\n'.join(map(line, by)) + '\n\nPublic domain (CC0) sounds, credited with thanks:\n' + '\n'.join(map(line, z))
open(D + 'CREDITS.md', 'w', encoding='utf8').write(f'''# Credits — «صافرة»

انسخ هذا النص في صفحة «عن اللعبة» أو وصف المتجر. الأسطر التي تحمل CC BY أو MIT **إلزامية**.

## Players
Characters adapted from Microsoft Rocketbox Avatar Library, Copyright (c) 2020 Microsoft, MIT License (full text: players/LICENSE-Rocketbox.txt). Crowd and skeleton built from MakeHuman data, CC0.

## Motion
- The 100STYLE Dataset — Ian Mason, CC BY 4.0, https://www.ianxmason.com/100style/ (مقاطع قصيرة معدّلة في `a/motion.bin`)
- The data used in this project was obtained from mocap.cs.cmu.edu. The database was created with funding from NSF EIA-0196217.
- Sprint: averages of 58 maximal sprints from "Joint angles during early sprint acceleration" (K. M. Trounson et al.), CC0 1.0 (attribution optional), https://doi.org/10.5061/dryad.p2ngf1vxf
- Slide tackle: "Slide_Start" and "Slide_Exit" from Universal Animation Library 2 by Quaternius, CC0 1.0 (attribution optional), https://opengameart.org/content/universal-animation-library-2
- "Free mocap pack 05: Soccer" by Anderson Rohr (attribution optional).

## Commentary
Synthesized with Piper. Arabic voice trained on ClArTTS (Kulkarni et al., INTERSPEECH 2023), CC BY 4.0. English voice "joe", CC0. No real commentator was recorded or imitated.

## Sound
{snd}

## Stadiums, grass, interface, chant melodies
Original work made for this game.
''')
G = H + '/../../public/football/a/LICENSE.txt'; t = open(G, encoding='utf8').read().split('\nsfx.bin — ')[0].rstrip('\n'); open(G, 'w', encoding='utf8').write(t + '\n\nsfx.bin — stadium, ball and whistle sounds.\n  ' + snd.replace('\n', '\n  ').replace('\n  \n', '\n\n') + '\n  Chant melodies are original; sung by a pitched recording of a crowd.\n')
miss = [r[0] for r in order if not os.path.exists(f'{A}/{r[0]}')]; have = {os.path.relpath(f, A) for f in glob.glob(A + '/**/*', recursive=True) if os.path.isfile(f)}; extra = [f for f in have if f not in rows and f.split('/')[0] in ('animations', 'players', 'stadiums', 'audio') and not f.endswith(('.json', '.txt'))]
print(len(order), 'صف رخصة،', len(M), 'حركة،', len(C), 'إطار لمس | صفوف بلا ملف:', miss[:5], '| ملفات بلا صف:', extra[:5])
