// ينقل الحركات المسجلة (football-assets) إلى زوايا مفاصل لاعبي اللعبة ويكتب public/football/a/moves.bin
//   python3 tools/football/mocap.py && node tools/football/moves.cjs
const fs = require('fs'), path = require('path'), vm = require('vm'), ROOT = path.join(__dirname, '../..'), G = ROOT + '/public/football/', A = ROOT + '/football-assets/animations/';
const c = vm.createContext({ console, Math, Float64Array, Float32Array, Array, Object, Set, THREE: {}, AN: {} }); vm.runInContext(fs.readFileSync(G + 'physics/BallPhysics.js', 'utf8').match(/const AN = .*/)[0] + fs.readFileSync(G + 'animation/MotionController.js', 'utf8') + '\n' + fs.readFileSync(G + 'human.js', 'utf8').split('/* ---------- الرسم')[0] + '\n' + fs.readFileSync(G + 'animation/AnimationBlending.js', 'utf8').split('/* ---------- الحركة:')[0] + ';this.X={Skeleton,DI,ND,DOF,mirrorPose}', c); const { Skeleton, DI, ND, DOF, mirrorPose } = c.X;
const hb = fs.readFileSync(G + 'a/human.bin'), H = JSON.parse(hb.subarray(4, 4 + hb.readUInt32LE(0))), SK = new Skeleton(H), I = SK.ix, RAD = Math.PI / 180;
/* ---- قراءة GLB وحساب مواضع ودورانات المفاصل ---- */
const qm = (a, b) => [a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1], a[3] * b[1] - a[0] * b[2] + a[1] * b[3] + a[2] * b[0], a[3] * b[2] + a[0] * b[1] - a[1] * b[0] + a[2] * b[3], a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2]];
const qr = (q, v) => { const [x, y, z, w] = q, a = 2 * (y * v[2] - z * v[1]), b = 2 * (z * v[0] - x * v[2]), d = 2 * (x * v[1] - y * v[0]); return [v[0] + w * a + y * d - z * b, v[1] + w * b + z * a - x * d, v[2] + w * d + x * b - y * a]; }, qi = q => [-q[0], -q[1], -q[2], q[3]];
const sub = (a, b) => a.map((v, i) => v - b[i]), nrm = a => { const l = Math.hypot(...a) || 1; return a.map(v => v / l); };
/* تسجيلات حوّلها fbx.mjs: مواضع ودورانات جاهزة لكل لقطة */
function clipJ(f) {
  const j = JSON.parse(fs.readFileSync(A + f + '.json')), un = F => { const o = { P: {}, Q: {} }; j.names.forEach((n, i) => { o.P[n] = F.slice(i * 7, i * 7 + 3); o.Q[n] = F.slice(i * 7 + 3, i * 7 + 7); }); o.P.lfingers_end = o.P.LeftHandMiddle4; o.P.rfingers_end = o.P.RightHandMiddle4; return o; };
  const n = j.frames.length, solve = t => { if (t === null) return un(j.rest); const x = Math.max(0, Math.min(n - 1, t * j.fps)), a = Math.floor(x), w = x - a; if (w < 1e-3) return un(j.frames[a]); const F = j.frames[a], G = j.frames[Math.min(n - 1, a + 1)], o = F.map((v, i) => v * (1 - w) + G[i] * w); for (let i = 3; i < o.length; i += 7) { let d = 0; for (let k = 0; k < 4; k++) d += F[i + k] * G[i + k]; let l = 0; for (let k = 0; k < 4; k++) { o[i + k] = F[i + k] * (1 - w) + G[i + k] * w * (d < 0 ? -1 : 1); l += o[i + k] ** 2; } l = Math.sqrt(l); for (let k = 0; k < 4; k++) o[i + k] /= l; } return un(o); };
  const L = s => [s + 'UpLeg', s + 'Leg', s + 'Foot', s + 'ToeBase'], R = s => [s + 'Arm', s + 'ForeArm', s + 'Hand']; return { solve, dur: (n - 1) / j.fps, M: { hips: 'Hips', chest: 'Spine2', head: 'Head', aL: R('Left'), aR: R('Right'), lL: L('Left'), lR: L('Right') } };
}
/* تسجيلات CMU لبعض الأشخاص محفوظة بضعف سرعتها (خطوة مشيهم 0.55 ثانية بدل 1.1): نعيدها إلى زمنها الحقيقي */
const CL = JSON.parse(fs.readFileSync(ROOT + '/football-assets/clips.json')), slow = f => { const [g, n] = f.split('/'), k = (CL.clips[g] || {})[n] || ''; return k.startsWith('cmu:') && CL.half_speed.includes(k.slice(4).split('_')[0]) ? 2 : 1; };
function clip(f) { const C = clip0(f), k = slow(f); return k === 1 ? C : { ...C, dur: C.dur * k, solve: t => C.solve(t === null ? null : t / k), pos: (t, n) => C.pos(t / k, n) }; }
function clip0(f) {
  if (fs.existsSync(A + f + '.json')) { const { solve, dur, M } = clipJ(f); return wrap(f, dur, M, solve); }
  const b = fs.readFileSync(A + f + '.glb'), n = b.readUInt32LE(12), j = JSON.parse(b.subarray(20, 20 + n)), B = b.subarray(28 + n), N = j.nodes, par = {}; N.forEach((x, i) => (x.children || []).forEach(k => { par[k] = i; }));
  const acc = i => { const a = j.accessors[i], v = j.bufferViews[a.bufferView], k = { SCALAR: 1, VEC3: 3, VEC4: 4 }[a.type], o = (v.byteOffset || 0) + (a.byteOffset || 0), s = { 5126: 4, 5122: 2 }[a.componentType], R = []; for (let q = 0; q < a.count; q++) { const r = []; for (let m = 0; m < k; m++) r.push(s === 4 ? B.readFloatLE(o + (q * k + m) * 4) : B.readInt16LE(o + (q * k + m) * 2) / 32767); R.push(k === 1 ? r[0] : r); } return R; };
  const T = {}; for (const ch of j.animations[0].channels) { const s = j.animations[0].samplers[ch.sampler]; (T[ch.target.node] ||= {})[ch.target.path] = [acc(s.input), acc(s.output)]; }
  const at = (tr, t, d) => { if (!tr) return d; const [K, V] = tr; let i = 0; while (i < K.length - 2 && K[i + 1] < t) i++; const u = Math.max(0, Math.min(1, (t - K[i]) / (K[i + 1] - K[i] || 1))); let a = V[i], b2 = V[Math.min(i + 1, V.length - 1)]; if (a.length === 4) { const s = a.reduce((x, v, q) => x + v * b2[q], 0) < 0 ? -1 : 1; return nrm(a.map((v, q) => v * (1 - u) + s * b2[q] * u)); } return a.map((v, q) => v * (1 - u) + b2[q] * u); };
  const order = []; const go = i => { if (order.includes(i)) return; if (i in par) go(par[i]); order.push(i); }; N.forEach((_, i) => go(i));
  const solve = t => { const P = {}, Q = {}, o = { P: {}, Q: {} }; for (const i of order) { const x = N[i], tr = t === null ? {} : T[i] || {}, p = at(tr.translation, t, x.translation || [0, 0, 0]), q = at(tr.rotation, t, x.rotation || [0, 0, 0, 1]); if (i in par) { const k = par[i], v = qr(Q[k], p); P[i] = P[k].map((e, m) => e + v[m]); Q[i] = qm(Q[k], q); } else { P[i] = p; Q[i] = q; } o.P[x.name] = P[i]; o.Q[x.name] = Q[i]; } return o; };
  const dur = Math.max(...Object.values(T).flatMap(x => Object.values(x).map(y => y[0].at(-1)))), cmu = N.some(x => x.name === 'lfemur');
  const D = s => ['thigh', 'shin', 'foot', 'toe'].map(k => `DEF-${k}.${s}`), E = s => ['upper_arm', 'forearm', 'hand'].map(k => `DEF-${k}.${s}`), M = N.some(x => x.name === 'DEF-hips') ? { hips: 'DEF-hips', chest: 'DEF-spine.003', head: 'DEF-head', aL: E('L'), aR: E('R'), lL: D('L'), lR: D('R') } : cmu ? { hips: 'root', chest: 'thorax', head: 'head', aL: ['lhumerus', 'lradius', 'lwrist'], aR: ['rhumerus', 'rradius', 'rwrist'], lL: ['lfemur', 'ltibia', 'lfoot', 'ltoes'], lR: ['rfemur', 'rtibia', 'rfoot', 'rtoes'] } : { hips: 'Hips', chest: 'Chest4', head: 'Head', aL: ['LeftShoulder', 'LeftElbow', 'LeftWrist'], aR: ['RightShoulder', 'RightElbow', 'RightWrist'], lL: ['LeftHip', 'LeftKnee', 'LeftAnkle', 'LeftToe'], lR: ['RightHip', 'RightKnee', 'RightAnkle', 'RightToe'] };
  return wrap(f, dur, M, solve);
}
function wrap(f, dur, M, solve) {
  const r = solve(null); /* المرجع: يواجه +z؛ يساره +x كما في لعبتنا */ const side = r.P[M.lL[0]][0] - r.P[M.lR[0]][0]; if (side < 0) throw new Error('جهة ' + f);
  const tg = (o, yaw) => { const cs = Math.cos(yaw), sn = Math.sin(yaw), rot = v => [v[0] * cs + v[2] * sn, v[1], -v[0] * sn + v[2] * cs], ax = (b2, v) => rot(qr(qm(o.Q[b2], qi(r.Q[b2])), v)), d = (a, b2) => rot(nrm(sub(o.P[b2], o.P[a]))); const R = { hips: [ax(M.hips, [0, 1, 0]), ax(M.hips, [0, 0, 1])], chest: [ax(M.chest, [0, 1, 0]), ax(M.chest, [0, 0, 1])], head: [ax(M.head, [0, 1, 0]), ax(M.head, [0, 0, 1])] }; for (const s of ['L', 'R']) { const a = M['a' + s], l = M['l' + s]; R['a' + s] = [d(a[0], a[1]), d(a[1], a[2])]; R['l' + s] = [d(l[0], l[1]), d(l[1], l[2]), d(l[2], l[3])]; R['k' + s] = ax(l[1], [1, 0, 0]); } return R; };
  return { f, dur, M, solve, tg, rest: r, pos: (t, n2) => solve(t).P[n2] };
}
/* ---- مطابقة الزوايا: أقل خطأ بين اتجاهات العظام ---- */
const FREE = DOF.map((d, i) => i).filter(i => !['px', 'pz', 'lift', 'wL', 'wR', 'oL', 'oR'].includes(DOF[i]) && !(DOF[i] === 'nL' && i !== DI.nL) && !(DOF[i] === 'nR' && i !== DI.nR)), LIM = {}; for (const s of 'LR') Object.assign(LIM, { ['k' + s]: [1, 155], ['e' + s]: [2, 150], ['b' + s]: [-30, 70], ['t' + s]: [-45, 60], ['n' + s]: [-50, 40], ['aT' + s]: [-80, 90], ['aB' + s]: [-40, 175] }); Object.assign(LIM, { hx: [-100, 170], sx: [-45, 75], sy: [-60, 60], sz: [-45, 45], nx: [-60, 60], ny: [-75, 75] });
function resid(p, T, prev, o) {
  SK.solve(p, 0); const { R, P } = SK; let n = 0; const v = (a, b, w) => { for (let k = 0; k < 3; k++) o[n++] = (a[k] - b[k]) * w; }, y = i => [R[i][1], R[i][4], R[i][7]], z = i => [R[i][2], R[i][5], R[i][8]], d = (a, b) => nrm([P[b][0] - P[a][0], P[b][1] - P[a][1], P[b][2] - P[a][2]]);
  v(y(I.hips), T.hips[0], .9); v(z(I.hips), T.hips[1], .9); v(y(I.chest), T.chest[0], .9); v(z(I.chest), T.chest[1], .9); v(y(I.head), T.head[0], .5); v(z(I.head), T.head[1], .5);
  for (const s of ['L', 'R']) { v(d(I['arm' + s], I['fore' + s]), T['a' + s][0], 1); v(d(I['fore' + s], I['hand' + s]), T['a' + s][1], 1); v(d(I['thigh' + s], I['shin' + s]), T['l' + s][0], 1.5); v(d(I['shin' + s], I['foot' + s]), T['l' + s][1], 1.5); v(d(I['foot' + s], I['toe' + s]), T['l' + s][2], .7); const m = R[I['shin' + s]]; v([m[0], m[3], m[6]], T['k' + s], .25); }
  for (const i of FREE) o[n++] = (p[i] - prev[i]) * .0016; o.length = n; return o;
}
function fit(T, p0, iters = 14) {
  let p = p0.slice(), r = resid(p, T, p0, []), e = r.reduce((a, b) => a + b * b, 0), lam = 1e-3; const m = FREE.length;
  for (let it = 0; it < iters; it++) {
    const J = FREE.map(i => { const q = p.slice(); q[i] += .2; return resid(q, T, p0, []).map((v, k) => (v - r[k]) / .2); }), M = J.map((a, i) => J.map((b, k) => a.reduce((s, v, x) => s + v * b[x], 0))), g = J.map(a => -a.reduce((s, v, x) => s + v * r[x], 0)); let ok = false;
    for (let tr = 0; tr < 6 && !ok; tr++) {
      const X = M.map((row, i) => [...row.map((v, k) => v + (i === k ? lam * v + 1e-9 : 0)), g[i]]); for (let i = 0; i < m; i++) { let b = i; for (let k = i + 1; k < m; k++) if (Math.abs(X[k][i]) > Math.abs(X[b][i])) b = k;[X[i], X[b]] = [X[b], X[i]]; for (let k = i + 1; k < m; k++) { const f = X[k][i] / X[i][i]; if (f) for (let l = i; l <= m; l++) X[k][l] -= f * X[i][l]; } } const d = new Array(m); for (let i = m - 1; i >= 0; i--) { let s = X[i][m]; for (let k = i + 1; k < m; k++) s -= X[i][k] * d[k]; d[i] = s / X[i][i]; }
      const q = p.slice(); FREE.forEach((i, k) => { q[i] += Math.max(-25, Math.min(25, d[k])); const L = LIM[DOF[i]] || LIM[i === DI.nL ? 'nL' : i === DI.nR ? 'nR' : '']; if (L) q[i] = Math.max(L[0], Math.min(L[1], q[i])); }); const rq = resid(q, T, p0, []), eq = rq.reduce((a, b) => a + b * b, 0); if (eq < e) { const gain = e - eq; p = q; r = rq; e = eq; lam = Math.max(1e-6, lam * .3); ok = true; if (gain < 1e-7) it = 99; } else lam *= 8;
    } if (!ok) break;
  } return p;
}
const START = new Array(ND).fill(0); Object.entries({ kL: 15, kR: 15, fL: 9, fR: 9, aBL: 12, aBR: 12, eL: 25, eR: 25, aTL: 12, aTR: 12, wL: 6, wR: 6 }).forEach(([k, v]) => { START[DI[k]] = v; });
/* خطأ النقل بالدرجات لكل طرف */
const ang = (a, b) => Math.acos(Math.max(-1, Math.min(1, a[0] * b[0] + a[1] * b[1] + a[2] * b[2]))) / RAD, ERR = {}, CON = {};
function track(C, times, yaw, name) {
  C.cal ||= (() => { const T = C.tg(C.rest, 0), p = fit(T, START, 40), k = {}; for (const d of ['sx', 'nx', 'nL', 'nR']) k[d] = p[DI[d]]; return k; })();
  const M = C.M, low = t => { const o = C.solve(t).P, r = C.rest.P, a = []; for (const s of ['lL', 'lR']) a.push(o[M[s][3]][1] - .03, o[M[s][2]][1] - .09, o[M[s][1]][1] - .055); for (const s of ['aL', 'aR']) a.push(o[M[s][2]][1] - .04, o[M[s][0]][1] - .09, (o[(s === 'aL' ? 'l' : 'r') + 'fingers_end'] || [0, 9])[1] - .02); a.push(o[M.hips][1] - .12, o[M.head][1] - .1); return Math.min(...a); };
  const all = []; for (let t = 0; t < C.dur; t += .1) all.push(low(t)); all.sort((a, b) => a - b); const floor = all[all.length * .1 | 0]; let p = START, e = [];
  const out = times.map((t, i) => { const T = C.tg(C.solve(t), typeof yaw === 'function' ? yaw(t) : yaw); p = fit(T, p, i ? 10 : 40); SK.solve(p, 0); const P = SK.P, d = (a, b) => nrm([0, 1, 2].map(k => P[b][k] - P[a][k])); for (const s of ['L', 'R']) e.push(ang(d(I['thigh' + s], I['shin' + s]), T['l' + s][0]), ang(d(I['shin' + s], I['foot' + s]), T['l' + s][1]), ang(d(I['arm' + s], I['fore' + s]), T['a' + s][0]), ang(d(I['fore' + s], I['hand' + s]), T['a' + s][1])); const q = p.slice(); for (const k in C.cal) q[DI[k]] -= C.cal[k] * (k[0] === 'n' && k !== 'nx' ? 1 : .85); for (const s of ['L', 'R']) { const a = q[DI['n' + s]]; q[DI['o' + s]] = a < -8 ? Math.min(28, (-8 - a) * 1.6) : 0; q[DI['w' + s]] = 8; } q[DI.lift] = Math.max(0, low(t) - floor - .06); return q; });
  /* متى تحمل كل قدم وزن الجسم؟ [يسار، يمين]: فترات بزمن اللعبة (60 لقطة في الثانية) */
  if (times.length > 8) { const q = times.map(t => C.solve(t).P), fl = ['lL', 'lR'].flatMap(s => q.map(o => o[M[s][3]][1])).sort((a, b) => a - b)[times.length * .12 | 0]; CON[name] = ['lL', 'lR'].map(s => { const v = q.map((o, i) => { const j = Math.max(0, i - 1), k = Math.min(q.length - 1, i + 1), A = q[j][M[s][3]], B = q[k][M[s][3]]; return o[M[s][3]][1] < fl + .06 && Math.hypot(B[0] - A[0], B[2] - A[2]) * 60 / (k - j) < 1.3; }), R = []; let a = -1; v.push(false); v.forEach((x, i) => { if (x && a < 0) a = i; else if (!x && a >= 0) { if (i - a > 3) R.push([+(a / 60).toFixed(3), +(i / 60).toFixed(3)]); a = -1; } }); return R; }); }
  e.sort((a, b) => a - b); ERR[name] = [e[e.length >> 1].toFixed(1), e[e.length * .95 | 0].toFixed(1)]; return out;
}
const smooth = (T, k = 1) => { for (; k--;) T = T.map((p, i) => p.map((v, d) => (T[Math.max(0, i - 1)][d] + 2 * v + T[Math.min(T.length - 1, i + 1)][d]) / 4)); return T; };
/* يجعل المقطع يتكرر بلا قفزة: يذوب آخره في أوله */
const loopify = (T, n) => { const L = T.length - n; return T.slice(0, L).map((p, i) => i < n ? p.map((v, d) => { const u = i / n, w = u * u * (3 - 2 * u); return T[L + i][d] * (1 - w) + v * w; }) : p); };
const heading = (C, a, b) => { const p = C.pos(a, C.M.hips), q = C.pos(b, C.M.hips); return -Math.atan2(q[0] - p[0], q[2] - p[2]); }, face = (C, t) => { const o = C.solve(t), v = qr(qm(o.Q[C.M.hips], qi(C.rest.Q[C.M.hips])), [0, 0, 1]); return -Math.atan2(v[0], v[2]); };
module.exports = { clip, track, qm, qi, qr, smooth, loopify, heading, face, SK, I, DI, ND, DOF, mirrorPose, ERR, CON, H, nrm, sub };
if (require.main !== module) return;
require('./moves-list.cjs');
