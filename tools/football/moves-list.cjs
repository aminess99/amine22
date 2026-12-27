// ما نأخذه من كل تسجيل، ومتى يبدأ وينتهي. يشغّله moves.cjs
const fs = require('fs'), path = require('path'), K = require('./moves.cjs'), { clip, track, smooth, loopify, heading, face, DI, ND, DOF, mirrorPose, ERR } = K, OUT = path.join(__dirname, '../../public/football/a/moves.bin'), M = {};
const seq = (a, b, n) => Array.from({ length: n }, (_, i) => a + (b - a) * i / (n - 1)), put = (name, src, fps, T, x = {}) => { M[name] = { src, fps, n: T.length, ...x, T }; };
/* دورتا المشي والجري: 48 لقطة، الطور 0 = ملامسة القدم اليسرى، ثم متوسط الدورة ومعكوسها ليتساوى الجانبان */
const cycle = (name, f, a, b, len, con) => { const C = clip('locomotion/' + f), n = 48, q = 4, yaw = heading(C, a / 60, b / 60); let T = track(C, seq(a / 60, b / 60, n + 1), yaw, name).slice(0, n); const next = Math.min(C.dur, (b + (b - a) * q / n) / 60), X = track(C, seq(b / 60, next, q + 1), yaw, name + '~'); T = T.map((p, i) => i < q && next > b / 60 + .01 ? p.map((v, d) => { const w = .5 + i / q / 2; return v * w + X[i][d] * (1 - w); }) : p);
  T = T.map((p, i) => { const m = mirrorPose(T[(i + n / 2) % n]); return p.map((v, d) => (v + m[d]) / 2); }); for (let k = 0; k < 2; k++) T = T.map((p, i) => p.map((v, d) => (T[(i + n - 1) % n][d] + 2 * v + T[(i + 1) % n][d]) / 4)); T.forEach(p => { p[DI.lift] = 0; }); put(name, f, 0, T, { len, con }); return T; };
const walk = cycle('walk', 'walk_plain_2', 32, 97, 1.48, .57), run = cycle('run', 'sprint', 1, 42, 2.49, .3);
/* التسديدات: لحظة لمس الكرة = .2 من بداية الحركة (HIT)، والاتجاه = اتجاه القدم عند اللمس */
const JK = JSON.parse(fs.readFileSync(path.join(__dirname, '../../football-assets/documentation/contact_frames.json')));
const kick = (name, f, hit, len, pre, post) => { const C = clip('shooting/' + f), t0 = JK['shooting/' + f].frame / 60, toe = C.M.lR[3], a = C.pos(t0 - .034, toe), b = C.pos(t0 + .017, toe), yaw = -Math.atan2(b[0] - a[0], b[2] - a[2]), ts = []; for (let i = 0; i <= Math.round(len * 60); i++) { const t = i / 60 - hit; ts.push(t0 + (t < 0 ? t * pre : t * post)); } put(name, f, 60, track(C, ts, yaw, name)); };
kick('shot', 'kick_2', .2, .64, 1.5, 1.2); kick('shotb', 'kick_5', .2, .64, 1.5, 1.2); kick('shotc', 'kick_3', .2, .64, 1.5, 1.2); kick('loft', 'kick_6', .18, .58, 1.5, 1.2);
/* السقوط: تعثر وتدحرج ونهوض، وسقوط على الظهر */
const fall = (name, f, a, b, len, turnAt) => { const C = clip('falling/' + f), n = Math.round(len * 60) + 1; put(name, f, 60, smooth(track(C, seq(a, b, n), turnAt === undefined ? heading(C, a, b) : face(C, turnAt), name))); };
fall('roll', 'dive_roll_2', .5, 2.1, 1.1); fall('slip', 'slip', 2.62, 3.72, .62, 2.2);
/* وقوف مسترخٍ، ووقوف متأهب. (تسجيلات الفرح والحزن والسقوط على اليدين جُرّبت ولم تصلح) */
const loop = (name, g, a, b, fps, mix, k = 1) => { const C = clip(g), n = Math.round((b - a) * fps / k); put(name, g, fps, smooth(loopify(track(C, seq(a, b, n), face(C, (a + b) / 2), name), mix)), { loop: 1 }); };
loop('idle', 'locomotion/idle_3', 1, 14, 15, 20); loop('ready', 'locomotion/idle_2', .5, 9.8, 15, 20);
/* ما يغيره الجسم عند الانطلاق والكبح والانعطاف والمواجهة: متوسط الفرق عن دورة الجري */
const mean = T => T[0].map((_, d) => T.reduce((s, p) => s + p[d], 0) / T.length), layer = (name, files, want) => {
  const W = []; for (const f of files) { const C = clip(f), n = Math.floor(C.dur * 30), P = seq(0, C.dur, n).map(t => C.pos(t, C.M.hips)), dt = C.dur / (n - 1), w = 3, V = P.map((_, i) => { const a = Math.max(0, i - w), b = Math.min(n - 1, i + w); return [(P[b][0] - P[a][0]) / (b - a) / dt, (P[b][2] - P[a][2]) / (b - a) / dt]; });
    for (let i = w; i < n - w; i++) { const v = Math.hypot(...V[i]); if (v < .9) continue; const ax = (V[i + 2][0] - V[i - 2][0]) / 4 / dt, az = (V[i + 2][1] - V[i - 2][1]) / 4 / dt, u = [V[i][0] / v, V[i][1] / v], af = ax * u[0] + az * u[1], al = ax * u[1] - az * u[0], s = want(af, al, v); if (!s) continue; const p = track(C, [i * dt], -Math.atan2(u[0], u[1]), name)[0], m = Math.max(0, Math.min(1, (v - 1.4) / 2.2)), g = mean(walk).map((x, d) => x * (1 - m) + mean(run)[d] * m), q = s < 0 ? mirrorPose(p) : p; W.push(q.map((x, d) => x - g[d])); } }
  const D = mean(W); D[DI.lift] = 0; put(name, files.length + ' clips', 0, [D], { frames: W.length }); };
const L = 'locomotion/', GK = 'goalkeeper/', TK = 'tackling/';
layer('brake', ['run_stop', 'run_stop_2', 'jog_stop', 'run_quick_stop', 'run_sudden_stop', 'run_sudden_stop_2'].map(f => L + f), af => af < -3); layer('start', ['run_start', 'run_start_2', 'jog_start', 'run_stop_run_2'].map(f => L + f), af => af > 2.5);
layer('turn', ['turn90_left', 'turn90_left_2', 'turn90_right', 'turn90_right_2', 'jog_turn90_left', 'jog_turn90_right', 'wide_right', 'tight_right', 'circles', 'figure8'].map(f => L + f), (af, al, v) => v > 2 && Math.abs(al) > 3.5 ? Math.sign(al) : 0); layer('guard', [TK + 'guard_zigzag', TK + 'guard_forward', GK + 'guard_stop'], (af, al, v) => v > 1 && Math.abs(af) < 4);
/* الكتابة: وصف JSON ثم الزوايا بعُشر درجة (الارتفاع بالمليمتر) */
const ix = {}, buf = []; let off = 0; for (const n in M) { const { T, ...r } = M[n]; ix[n] = { ...r, off }; for (const p of T) for (let d = 0; d < ND; d++) buf.push(Math.max(-32767, Math.min(32767, Math.round(p[d] * (d === DI.lift ? 1000 : 10))))); off += T.length; }
let js = JSON.stringify({ nd: ND, m: ix }); js += ' '.repeat((4 - Buffer.byteLength(js) % 4) % 4); const h = Buffer.alloc(4); h.writeUInt32LE(Buffer.byteLength(js)); fs.writeFileSync(OUT, Buffer.concat([h, Buffer.from(js), Buffer.from(Int16Array.from(buf).buffer)]));
console.log('moves.bin', (fs.statSync(OUT).size / 1024).toFixed(0), 'KB', off, 'لقطة'); console.log('خطأ النقل بالدرجات [وسيط، 95%]', JSON.stringify(ERR));
for (const n of ['brake', 'start', 'turn', 'guard']) console.log(n, M[n].frames, DOF.map((d, i) => [d, M[n].T[0][i]]).filter(([d, v]) => Math.abs(v) > 3).map(([d, v]) => d + v.toFixed(0)).join(' '));
