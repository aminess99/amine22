"""يقص تسجيلات Freesound المجانية ويجهزها: مكتبة football-assets/audio (OGG) وحزمة اللعبة public/football/a/sfx.bin (MP3).
  pip install numpy scipy soundfile ; ffmpeg
  python3 sound.py <مجلد الأصول الخام: رقم.wav أو رقم.flac> ../../football-assets/audio ../../public/football/a <مجلد مؤقت>
كل صوت في الجدول SND: مصدره برقمه في Freesound، ومن أين يُقص، وكيف عولج. الرخص في SRC، ولا يُقبل إلا CC0 وCC BY.
الحزمة: طول الفهرس (uint32) + JSON {مفتاح: [بداية, طول, بداية التكرار, نهاية التكرار]} + مقاطع MP3."""
import sys, os, json, struct, subprocess, glob, numpy as np, soundfile as sf
from math import gcd
from scipy.signal import resample_poly, butter, sosfiltfilt
SR = 48000; rng = np.random.default_rng(7)
Z, B3, B4 = 'CC0 1.0', 'CC BY 3.0', 'CC BY 4.0'
SRC = {  # رقم: (العنوان، صاحبه، الرخصة، من أين نزل)
 354057: ('Crowd5.wav', 'eeease', Z, 'fsd'), 410866: ('crowd_warmup.wav', 'djnicke', Z, 'fsd'), 201203: ('Syracuse Dome Cheering.wav', 'jjhouse4', B3, 'fsd'),
 237678: ("Football Crowd - Goal- Cheer - Southampton Vs Hull at Saint Mary's Stadium.wav", 'Quistard', B3, 'laion'), 237676: ("Football Crowd - Minute Silence then whistle blow", 'Quistard', B3, 'laion'),
 237675: ('Football Crowd - 3 Near miss 2', 'Quistard', B3, 'fsd'), 237682: ('Football Crowd - Near miss Ooh 3', 'Quistard', B3, 'fsd'), 237683: ('Football Crowd - Near Miss ooh', 'Quistard', B3, 'fsd'),
 557189: ('JM_AMB_INT_Crowd Sport 01 - Booing.wav', 'Julien Matthey', Z, 'laion'), 336997: ('boo 01.wav', 'Corsica_S (tim.kahn)', B3, 'fsd'),
 1922: ('rbh Applause 02 big.WAV', 'RHumphries', B3, 'laion'), 415821: ('AMBIENCE MANIFESTATION SANT CELONI APPLAUSE', 'marsal.oido', B3, 'fsd'), 256013: ('Group of people chanting oooh', 'Jagadamba', B3, 'fsd'),
 420163: ('08 Football - Kicks.wav', '14GPanskaValaChristoffer', B4, 'laion'), 261267: ('Soccer Kick.wav', 'musita182', Z, 'laion'), 446639: ('Ball Kick', 'Nicolas4677', Z, 'laion'),
 497972: ('17_Football kick-1.wav', '16HPanskaResatko_Matej', Z, 'laion'), 433722: ('Soccer Kicking a football', 'dersuperanton', B3, 'laion'), 37156: ('soccer kick 01.wav', 'volivieri', B4, 'laion'),
 521825: ('SoccerBallKick.wav', 'purchasing102', Z, 'laion'), 420164: ('07 Football - Goalpost.wav', '14GPanskaValaChristoffer', B4, 'laion'), 343446: ('Ball rolls and hits net 5.WAV', 'luminadii', B3, 'laion'), 343441: ('Ball rolls and hits net 4.WAV', 'luminadii', B3, 'laion'),
 495365: ('coach_whistle_33_short.wav', 'kirkpatrick.live', B3, 'laion'), 495355: ('coach_whistle_11_long.wav', 'kirkpatrick.live', B3, 'laion'), 495335: ('coach_whistle_01_hard.wav', 'kirkpatrick.live', B3, 'laion'), 495334: ('coach_whistle_02_hard_stop.wav', 'kirkpatrick.live', B3, 'laion')}
# اسم: (المجلد، دالة، المصادر، المستوى RMS بالديسيبل أو الذروة، وصف المعالجة)
raw = {}
def load(i):
    if i not in raw:
        x, sr = sf.read(glob.glob(f'{RAW}/{i}.*')[0], always_2d=True); g = gcd(SR, sr); raw[i] = resample_poly(x.mean(1), SR // g, sr // g)
    return raw[i]
def cut(i, a, b, fi=.01, fo=.05): x = load(i)[int(a * SR):int(b * SR)].copy(); return fade(x, fi, fo)
def fade(x, fi, fo):
    n, k = int(fi * SR), int(fo * SR)
    if n: x[:n] *= np.sin(np.linspace(0, np.pi / 2, n)) ** 2
    if k: x[-k:] *= np.cos(np.linspace(0, np.pi / 2, k)) ** 2
    return x
def flt(x, lo=None, hi=None, o=2):
    if lo: x = sosfiltfilt(butter(o, lo, 'high', fs=SR, output='sos'), x)
    if hi: x = sosfiltfilt(butter(o, hi, 'low', fs=SR, output='sos'), x)
    return x
def level(x, w=1.2):  # يسوّي ارتفاع الصوت وانخفاضه حتى لا يُسمع التكرار
    n = int(w * SR); k = np.hanning(n); k /= k.sum(); e = np.sqrt(np.convolve(np.pad(x ** 2, n, mode='reflect'), k, 'same')[n:-n]); return x / (e + e.mean() * .15)
def loop(x, f=1.6):  # تكرار بلا فاصل: ذيل المقطع يذوب في بدايته
    n = int(f * SR); a, b = x[:n], x[-n:]; k = np.sin(np.linspace(0, np.pi / 2, n)); y = x[:-n].copy(); y[:n] = a * k + b * np.sqrt(1 - k ** 2); return y
def join(a, b, f=1.2):  # وصل مقطعين بتداخل
    n = int(f * SR); k = np.sin(np.linspace(0, np.pi / 2, n)); return np.concatenate([a[:-n], a[-n:] * np.sqrt(1 - k ** 2) + b[:n] * k, b[n:]])
def mix(*p): n = max(len(x) + int(t * SR) for x, t, g in p); y = np.zeros(n); [y.__setitem__(slice(int(t * SR), int(t * SR) + len(x)), y[int(t * SR):int(t * SR) + len(x)] + x * g) for x, t, g in p]; return y
norm = lambda x: x / (np.sqrt((x ** 2).mean()) + 1e-9); peak = lambda x: x / (abs(x).max() + 1e-9)
def thump(f0, f1, n): t = np.arange(int(n * SR)) / SR; return np.sin(2 * np.pi * (f1 * t + (f0 - f1) * .03 * (1 - np.exp(-t / .03)))) * np.exp(-t / (n * .28))
def steel(q): t = np.arange(int(.9 * SR)) / SR; return fade(sum(g * np.sin(2 * np.pi * f * q * t + j) * np.exp(-t / d) for j, (f, g, d) in enumerate(((412, .5, .1), (1131, 1, .2), (2210, .8, .16), (3640, .45, .09), (5420, .25, .05)))), .001, .2) * .5
def kick(i, a, body, lo=None): x = peak(flt(cut(i, a - .004, a + .24, .002, .16), lo)); return mix((x, 0, 1), (thump(150 + 50 * body, 52, .2), .002, body))
def ooh(f, n):  # نغمة جماعية من تسجيل حقيقي عند 130.6 هرتز
    s = load(256013); y = 0
    for m, g in ((1, 1), (.988, .8), (1.013, .8), (2.006, .34), (1.985, .25)):
        r = f * m / 130.6; k = int((n + .12) * r * SR); a = int(rng.uniform(.8, 7.9 - k / SR) * SR) if k / SR < 6.5 else int(.6 * SR); y = y + np.interp(np.arange(int((n + .1) * SR)) * r, np.arange(k), s[a:a + k]) * g
    return fade(y, .06, .12)
def chant(k):  # ألحان أصلية من «صافرة»: [بداية، طول، نغمة] بالنبضة
    b = .42; T = ([(0, 1, 0), (1, 1, 0), (2, 2, 3), (4, 1, 5), (5, 1, 3), (6, 2, 0)], [(0, 1.5, 7), (1.5, .5, 5), (2, 1, 3), (3, 1, 5), (4, 3, 0)], [(0, 1, 0), (1, 1, 0), (2, 1, 0), (3, 2, 5)])[k]; C = (0, 2, 4, 6, 7) if k < 2 else (5, 5.5, 6, 6.75, 7.25)
    air = flt(cut(201203, 2, 12), 900, 5200); y = np.zeros(int((16 * b + .5) * SR)); w = lambda x, t: y.__setitem__(slice(int(t * SR), int(t * SR) + len(x)), y[int(t * SR):int(t * SR) + len(x)] + x)
    clap = lambda: sum(np.pad(flt(rng.normal(0, 1, int(.07 * SR)), 900, 3800) * np.exp(-np.arange(int(.07 * SR)) / SR / .012), (q := int(rng.uniform(0, .045) * SR), int(.05 * SR) - q)) for _ in range(14))
    for r in range(2):
        for a, n, s in T: x = norm(ooh(146.8 * 2 ** (s / 12), n * b * .95)); o = int(rng.uniform(0, 4) * SR); w((x + .5 * norm(air[o:o + len(x)]) * np.hanning(len(x)) ** .3) * .8, (r * 8 + a) * b)
        for c in C: w(clap() * .28, (r * 8 + c) * b)
    return fade(y + .22 * norm(level(flt(cut(237678, 14 + 2 * k, 14.1 + 2 * k + len(y) / SR, 0, 0), 150)))[:len(y)], .15, .45)
def wh(*p): return mix(*[(peak(cut(i, a, b, .003, .03)), t, 1) for i, a, b, t in p])
SND = {
 'calm': ('crowd', lambda: loop(level(mix((norm(flt(cut(354057, .6, 10.4, 0, 0), 90, 5200)), 0, 1), (norm(flt(cut(410866, 5.6, 15.4, 0, 0), 90, 4200)), 0, .8)))), (354057, 410866), -24, 'طبقتان، تسوية المستوى، تكرار بلا فاصل', 1),
 'excited': ('crowd', lambda: loop(level(flt(join(cut(201203, 7.9, 14.4, 0, 0), cut(201203, .1, 5.2, 0, 0)), 110, 9000))), (201203,), -20, 'تسوية المستوى، تكرار بلا فاصل', 1),
 'kickoff': ('crowd', lambda: flt(cut(237676, 62.55, 71.6, .5, 3), 90), (237676,), -20, 'قص وتلاشٍ'),
 'miss1': ('crowd', lambda: flt(cut(237675, 2.9, 7.4, .5, 1.8), 90), (237675,), -21, 'قص وتلاشٍ'), 'miss2': ('crowd', lambda: flt(cut(237682, 5.2, 10, .5, 2), 90), (237682,), -21, 'قص وتلاشٍ'), 'miss3': ('crowd', lambda: flt(cut(237683, 3.6, 8.4, .4, 2), 90), (237683,), -21, 'قص وتلاشٍ'),
 'boo1': ('crowd', lambda: flt(cut(557189, 2.6, 9.6, .6, 2.4), 100), (557189,), -22, 'قص وتلاشٍ'), 'boo2': ('crowd', lambda: cut(336997, .1, 5.4, .3, 1.6), (336997,), -22, 'قص وتلاشٍ'),
 'clap1': ('crowd', lambda: flt(cut(1922, .5, 9.5, .3, 3.5), 120), (1922,), -23, 'قص وتلاشٍ'), 'clap2': ('crowd', lambda: flt(cut(415821, 1, 8, .3, 3), 120), (415821,), -23, 'قص وتلاشٍ'),
 'chant1': ('crowd', lambda: chant(0), (256013, 201203, 237678), -21, 'لحن أصلي معزوف بأصوات جماعية مسجلة، مع تصفيق مولّد'), 'chant2': ('crowd', lambda: chant(1), (256013, 201203, 237678), -21, 'لحن أصلي معزوف بأصوات جماعية مسجلة، مع تصفيق مولّد'), 'chant3': ('crowd', lambda: chant(2), (256013, 201203, 237678), -21, 'لحن أصلي معزوف بأصوات جماعية مسجلة، مع تصفيق مولّد'),
 'goal1': ('goals', lambda: flt(cut(237678, 3.4, 15.4, .08, 4.5), 80), (237678,), -17, 'قص وتلاشٍ'), 'goal2': ('goals', lambda: mix((norm(flt(cut(201203, .1, 9.1, .12, 4), 100)), 0, .75), (norm(cut(237678, 4, 13, .1, 4.5)), 0, .8)), (201203, 237678), -17, 'مزج هتافين'),
 **{f'light{n}': ('ball', (lambda i=i, a=a: kick(i, a, .35)), (i,), 0, 'قص، مع نبضة منخفضة مولّدة') for n, i, a in ((1, 420163, 2.985), (2, 261267, .06), (3, 446639, .07))},
 **{f'strong{n}': ('ball', (lambda i=i, a=a: kick(i, a, .8)), (i,), 0, 'قص، مع نبضة منخفضة مولّدة') for n, i, a in ((1, 497972, 2.06), (2, 433722, .39), (3, 37156, .22))},
 **{f'bounce{n}': ('ball', (lambda a=a: peak(flt(cut(521825, a - .003, a + .2, .002, .12), None, 1500))), (521825,), 0, 'تنعيم الحدة ليشبه العشب (الأصل على خشب)') for n, a in ((1, 1.955), (2, 4.97), (3, 9.035))},
 **{f'post{n}': ('ball', (lambda a=a, l=l, q=q: mix((peak(cut(420164, a - .004, a + l, .002, l * .5)), 0, 1), (steel(q), .001, .5))), (420164,), 0, 'قص، مع رنين معدني مولّد') for n, a, l, q in ((1, 4.645, .3, 1), (2, 6.06, .2, .94), (3, 19.18, .4, 1.05))},
 'net1': ('ball', lambda: peak(flt(cut(343446, 3.655, 4.75, .003, .7), 160)), (343446,), 0, 'قص (كرة جرس تصيب الشبكة)'), 'net2': ('ball', lambda: peak(flt(cut(343441, 6.6, 7.6, .003, .6), 160)), (343441,), 0, 'قص (كرة جرس تصيب الشبكة)'),
 'short': ('referee', lambda: wh((495365, 0, .33, 0)), (495365,), 0, 'قص'), 'foul': ('referee', lambda: wh((495334, .05, 1.2, 0)), (495334,), 0, 'قص'), 'start': ('referee', lambda: wh((495335, .02, 1.55, 0)), (495335,), 0, 'قص'),
 'half': ('referee', lambda: wh((495365, 0, .33, 0), (495355, 0, 2.6, .42)), (495365, 495355), 0, 'تركيب: قصيرة ثم طويلة'), 'full': ('referee', lambda: wh((495365, 0, .33, 0), (495365, 0, .33, .42), (495355, 0, 2.8, .86)), (495365, 495355), 0, 'تركيب: قصيرتان ثم طويلة')}
def ff(src, out, *a): subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', src, '-map_metadata', '-1', '-fflags', '+bitexact', '-flags:a', '+bitexact', *a, out], check=True)
def main(lib, game, tmp):
    os.makedirs(tmp, exist_ok=True); idx, blob, man = {}, b'', {}
    for k, v in SND.items():
        d, fn, ids, lv, how = v[:5]; lp = len(v) > 5; x = np.asarray(fn()); assert all(SRC[i][2] in (Z, B3, B4) for i in ids)
        if lv: x = norm(x) * 10 ** (lv / 20); c = .93; x = np.where(abs(x) > c * .7, np.sign(x) * (c * .7 + c * .3 * np.tanh((abs(x) - c * .7) / (c * .3))), x)  # كبح ناعم للذرى
        else: x = x / abs(x).max() * .89
        os.makedirs(f'{lib}/{d}', exist_ok=True); w = f'{tmp}/{k}.wav'; sf.write(w, x, SR, subtype='PCM_16'); ff(w, f'{lib}/{d}/{k}.ogg', '-c:a', 'libvorbis', '-q:a', '5')
        pre = 0.
        if lp: pre = .5; n = int(pre * SR); sf.write(w, np.concatenate([x[-n:], x, x[:n]]), SR, subtype='PCM_16')
        big = d in ('crowd', 'goals'); ff(w, f'{tmp}/{k}.mp3', '-c:a', 'libmp3lame', '-ar', '24000' if big else '44100', '-b:a', '56k' if big else '96k', '-write_xing', '0'); m = open(f'{tmp}/{k}.mp3', 'rb').read(); idx[k] = [len(blob), len(m)] + ([pre, round(pre + len(x) / SR, 5)] if lp else []); blob += m
        man[f'{d}/{k}.ogg'] = dict(seconds=round(len(x) / SR, 2), rate=SR, channels=1, loop=lp, rms_db=round(20 * np.log10(np.sqrt((x ** 2).mean())), 1), peak_db=round(20 * np.log10(abs(x).max()), 1), edit=how, sources=[dict(id=i, title=SRC[i][0], author=SRC[i][1], license=SRC[i][2], url=f'https://freesound.org/s/{i}/') for i in ids])
    j = json.dumps(idx, separators=(',', ':')).encode(); open(f'{game}/sfx.bin', 'wb').write(struct.pack('<I', len(j)) + j + blob); json.dump(man, open(f'{lib}/manifest.json', 'w'), ensure_ascii=False, indent=1); print(len(man), 'صوتاً', round(sum(v['seconds'] for v in man.values())), 'ثانية، حزمة اللعبة', os.path.getsize(f'{game}/sfx.bin') // 1024, 'ك.ب')
if __name__ == '__main__': RAW = sys.argv[1]; main(*sys.argv[2:5])
