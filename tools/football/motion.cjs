// قاعدة Motion matching: يكتب public/football/a/motion.bin من تسجيلات المشي والجري والتوقف والالتفاف.
//   python3 tools/football/mocap.py && node tools/football/motion.cjs
// كل لقطة (30 في الثانية): زوايا المفاصل، سرعة الجسم ودورانه في إطار اللاعب، مكان المشطين، وأي قدم ثابتة على الأرض.
const fs = require('fs'), path = require('path'), K = require('./moves.cjs'), { clip, track, smooth, qm, qi, qr, SK, I, ND, ERR } = K, OUT = path.join(__dirname, '../../public/football/a/motion.bin'), FPS = 30;
/* [ملف، من ثانية، إلى ثانية]. CMU: الانطلاق والتوقف والالتفاف. 100STYLE: المشي والحركة الجانبية وإلى الخلف وتغيير السرعة */
const L = 'locomotion/', LIST = [
  ...'run_start run_start_2 jog_start run_stop run_stop_2 jog_stop run_quick_stop run_sudden_stop run_sudden_stop_2 run_stop_run run_stop_run_2 run_127 run_16 run_16_2 run_long run_fast run_fast_2 run_fast_3 run_fast_4 run_fast_5 jog sprint sprint_2 sprint_3 veer_right run_left run_right turn90_left turn90_left_2 turn90_right turn90_right_2 jog_turn90_left jog_turn90_right run_turn_right run_turn_left jog_turn90_left_2 jog_turn90_right_2 jog_veer_left jog_veer_right veer_left run_circle tight_right wide_right circles figure8 walk_plain walk_plain_2'.split(' ').map(f => [L + f]),
  ['tackling/guard_zigzag'], ['tackling/guard_forward'], ['goalkeeper/guard_stop'], ['goalkeeper/side_left'], ['goalkeeper/side_right'],
  [L + 'walk', 4, 22], [L + 'walk_back', 4, 20], [L + 'walk_side', 4, 24], [L + 'run_side', 3, 27], [L + 'run_back', 3, 25], [L + 'walk_run_changes', 6, 50], [L + 'run', 4, 18], [L + 'hurried_run', 3, 32],
];
const gs = (a, s) => { const r = Math.ceil(s * 3), w = Array.from({ length: 2 * r + 1 }, (_, i) => Math.exp(-((i - r) ** 2) / 2 / s / s)); return a.map((_, i) => { let v = 0, t = 0; for (let k = -r; k <= r; k++) { const j = i + k; if (j < 0 || j >= a.length) continue; v += a[j] * w[k + r]; t += w[k + r]; } return v / t; }); };
/* تنعيم يحفظ الميل عند الطرفين: يمدّ المنحنى بخط مستقيم */
const gsl = (a, s) => { const r = Math.ceil(s * 3), n = a.length, d0 = a[1] - a[0], d1 = a[n - 1] - a[n - 2], x = [...Array.from({ length: r }, (_, i) => a[0] - d0 * (r - i)), ...a, ...Array.from({ length: r }, (_, i) => a[n - 1] + d1 * (i + 1))]; return gs(x, s).slice(r, r + n); };
const R = [], H = []; let off = 0; const t0 = Date.now(), slip = [];
for (const [f, a = 0, b] of LIST) {
  const C = clip(f), M = C.M, end = Math.min(b ?? C.dur, C.dur), n = Math.floor((end - a) * FPS), ts = Array.from({ length: n }, (_, i) => a + i / FPS), P = ts.map(t => C.solve(t));
  const dir = (o, b2) => { const v = qr(qm(o.Q[b2], qi(C.rest.Q[b2])), [0, 0, 1]); return Math.atan2(v[0], v[2]); }; let prev = 0; /* الاتجاه: بين الحوض والصدر، مفكوك الدوران ومنعّم */
  const fa = gsl(P.map((o, i) => { const h = dir(o, M.hips), c = dir(o, M.chest), v = h + Math.atan2(Math.sin(c - h), Math.cos(c - h)) * .4; prev = i ? prev + Math.atan2(Math.sin(v - prev), Math.cos(v - prev)) : v; return prev; }), 3.5);
  const X = gsl(P.map(o => o.P[M.hips][0]), 1.2), Z = gsl(P.map(o => o.P[M.hips][2]), 1.2), d = (A, i) => (A[Math.min(n - 1, i + 1)] - A[Math.max(0, i - 1)]) * FPS / (Math.min(n - 1, i + 1) - Math.max(0, i - 1));
  let T = track(C, ts, t => -fa[Math.max(0, Math.min(n - 1, Math.round((t - a) * FPS)))], f); T = smooth(T, 1);
  /* القدم ثابتة: المشط قريب من أدنى ارتفاع وبطيء */
  const toe = s => P.map(o => o.P[M[s][3]]), FT = [toe('lL'), toe('lR')], floor = FT.flat().map(p => p[1]).sort((x, y) => x - y)[n * 2 * .08 | 0], con = FT.map(q => q.map((p, i) => { const A = q[Math.max(0, i - 1)], B = q[Math.min(n - 1, i + 1)], v = Math.hypot(B[0] - A[0], B[2] - A[2]) * FPS / 2; return p[1] < floor + .055 && v < .75; }).map((v, i, u) => v || u[i - 1] && u[i + 1]));
  for (let i = 0; i < n; i++) {
    const s = Math.sin(fa[i]), c = Math.cos(fa[i]), vx = d(X, i), vz = d(Z, i); SK.solve(T[i], 0); const tl = SK.P[I.toeL], tr = SK.P[I.toeR], ph = SK.solve(T[i], 0);
    const row = [...T[i].map((v, k) => Math.round(v * (k === K.DI.lift ? 1000 : 10))), Math.round((vx * c - vz * s) * 1000), Math.round((vx * s + vz * c) * 1000), Math.round(d(fa, i) * 1000), ...[tl, tr].flatMap(p => [p[0], p[1] - ph, p[2]].map(v => Math.round(v * 1000))), (con[0][i] ? 1 : 0) | (con[1][i] ? 2 : 0)]; for (const v of row) R.push(Math.max(-32767, Math.min(32767, v)));
  }
  H.push({ f: f.replace('locomotion/', ''), n, off }); off += n;
}
const W = ND + 10; let js = JSON.stringify({ nd: ND, w: W, fps: FPS, c: H }); js += ' '.repeat((4 - Buffer.byteLength(js) % 4) % 4); const h = Buffer.alloc(4); h.writeUInt32LE(Buffer.byteLength(js)); fs.writeFileSync(OUT, Buffer.concat([h, Buffer.from(js), Buffer.from(Int16Array.from(R).buffer)]));
const e = Object.values(ERR); console.log('motion.bin', (fs.statSync(OUT).size / 1024).toFixed(0), 'KB', off, 'لقطة', (off / FPS).toFixed(0), 'ث', H.length, 'مقطعاً، في', ((Date.now() - t0) / 1000).toFixed(0), 'ث'); console.log('خطأ النقل بالدرجات: أسوأ وسيط', Math.max(...e.map(x => +x[0])), 'أسوأ 95%', Math.max(...e.map(x => +x[1])));
