"""ركض أقصى حقيقي: متوسط 58 ركضة لخمسة لاعبي كرة قدم أسترالية (الخطوتان 3 و4 من ركضة 20 م، بلا أوزان).
   python3 tools/football/sprint.py        يكتب football-assets/sprint.json (زوايا المفاصل في 101 نقطة من الخطوة)
   المصدر: Trounson, K. Dryad/Zenodo، doi:10.5061/dryad.p2ngf1vxf، CC0 1.0"""
import csv, io, json, os, sys, hashlib, urllib.request, collections
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../football-assets/'); L = json.load(open(R + 'clips.json'))['library']['afl']
def get(u):
    f = sys.argv[1] if len(sys.argv) > 1 else None; b = open(f, 'rb').read() if f else urllib.request.urlopen(u, timeout=300).read(); assert hashlib.sha256(b).hexdigest() == L['sha256'], 'تغيّر ملف البيانات'; return b
A = collections.defaultdict(lambda: [[] for _ in range(101)]); T = set()
for r in csv.DictReader(io.StringIO(get(L['csv']).decode('utf-8-sig'))):
    if r['Loading'] != 'None' or r['Angle'] in ('NA', ''): continue
    A[r['Joint'] + '_' + r['Plane']][int(r['Frame']) - 1].append(float(r['Angle'])); T.add((r['Participant'], r['Session'], r['Sprint']))
# من ملف الأزمنة: 5.59 م/ث، طول الخطوتين 2.76 م، الملامسة 0.151 ث من 0.487 ث
out = dict(source=L['page'], license='CC0 1.0', trials=len(T), speed=5.59, stride=2.76, contact=.31, touch={'Stance': .19, 'Swing': .69}, note='الزوايا بالدرجات. Stance هي الساق اليمنى وSwing اليسرى. الصفر لحظة ارتفاع القدم اليسرى', angles={k: [round(sum(x) / len(x), 2) for x in v] for k, v in sorted(A.items())})
json.dump(out, open(R + 'sprint.json', 'w'), ensure_ascii=False, separators=(',', ':')); print(len(T), 'ركضة', len(out['angles']), 'زاوية', os.path.getsize(R + 'sprint.json') // 1024, 'KB')
