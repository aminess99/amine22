/* اللاعبون: مجسم بشري واحد بعظام يُرسم لكل اللاعبين دفعة واحدة.
   مصفوفات العظام وألوان كل لاعب في صورة أرقام صغيرة تقرؤها بطاقة الرسوم. */
const N = 23, NB = 21, TW = NB * 3 + 9, NEX = 6, RAD = Math.PI / 180;
const HUMAN = { ready: null, load(base = 'a/') {
  const img = f => new Promise((ok, no) => { const i = new Image(); i.onload = () => ok(i); i.onerror = () => no(new Error(f)); i.src = base + f; });
  return this.ready ||= Promise.all([fetch(base + 'human.bin').then(r => { if (!r.ok) throw new Error('human.bin'); return r.arrayBuffer(); }), img('skin.jpg'), img('hair.webp'), img('shirt.webp'), img('crowd.webp'), fetch(base + 'moves.bin').then(r => r.ok ? r.arrayBuffer() : null).catch(() => null)]).then(([b, skin, hair, shirt, crowd, mv]) => {
    const n = new DataView(b).getUint32(0, true), h = JSON.parse(new TextDecoder().decode(new Uint8Array(b, 4, n))); h.moves = mv && readMoves(mv); Object.assign(this, { h, b: b.slice(4 + n), skin, hair, shirt, crowd }); return this;
  }).catch(e => { this.ready = null; throw e; });
} };
function canvasTex(w, h, draw, srgb = true) { const c = document.createElement('canvas'); c.width = w; c.height = h; draw(c.getContext('2d'), w, h); const t = new THREE.CanvasTexture(c); if (srgb) t.colorSpace = THREE.SRGBColorSpace; t.anisotropy = 4; return t; }
/* يحرر نسخة الصورة من الذاكرة بعد رفعها إلى بطاقة الرسوم */
const freeAfter = t => { t.onUpdate = () => { t.onUpdate = null; const c = t.image; setTimeout(() => { c.width = c.height = 1; }, 0); }; return t; };
/* ---------- رياضيات مصفوفات 3x3 مضغوطة ---------- */
const mul3 = (o, a, b) => { for (let r = 0; r < 3; r++) { const x = a[r * 3], y = a[r * 3 + 1], z = a[r * 3 + 2]; o[r * 3] = x * b[0] + y * b[3] + z * b[6]; o[r * 3 + 1] = x * b[1] + y * b[4] + z * b[7]; o[r * 3 + 2] = x * b[2] + y * b[5] + z * b[8]; } return o; };
const _x = new Float64Array(9), _y = new Float64Array(9), _z = new Float64Array(9), _t = new Float64Array(9), _l = new Float64Array(9);
const RX = a => { const c = Math.cos(a), s = Math.sin(a); _x[0] = 1; _x[1] = _x[2] = _x[3] = _x[6] = 0; _x[4] = c; _x[5] = -s; _x[7] = s; _x[8] = c; return _x; };
const RY = a => { const c = Math.cos(a), s = Math.sin(a); _y[4] = 1; _y[1] = _y[3] = _y[5] = _y[7] = 0; _y[0] = c; _y[2] = s; _y[6] = -s; _y[8] = c; return _y; };
const RZ = a => { const c = Math.cos(a), s = Math.sin(a); _z[8] = 1; _z[2] = _z[5] = _z[6] = _z[7] = 0; _z[0] = c; _z[1] = -s; _z[3] = s; _z[4] = c; return _z; };
/* ---------- الهيكل ---------- */
class Skeleton {
  constructor(h) {
    this.par = h.rig.parent; this.off = h.rig.off; this.names = h.rig.bones; this.ix = {}; this.names.forEach((n, i) => { this.ix[n] = i; });
    this.R = Array.from({ length: NB }, () => new Float64Array(9)); this.P = Array.from({ length: NB }, () => new Float64Array(3));
    this.bR = h.bind.map(b => { const q = b.slice(0, 9); return [q[0], q[3], q[6], q[1], q[4], q[7], q[2], q[5], q[8]]; }); this.bP = h.bind.map(b => b.slice(9));
    const I = this.ix; /* نقاط التلامس مع الأرض: [عظم، إزاحة، نصف قطر] */
    this.cp = []; for (const s of ['L', 'R']) this.cp.push([I['foot' + s], [0, -.088, -.05], 0], [I['toe' + s], [0, -.034, 0], 0], [I['toe' + s], [0, -.03, .075], 0], [I['shin' + s], [0, 0, .01], .055], [I['hand' + s], [0, -.09, 0], .03], [I['fore' + s], [0, 0, 0], .045], [I['clav' + s], [s === 'L' ? .15 : -.15, 0, 0], .085]);
    this.cp.push([I.hips, [.09, -.06, -.05], .1], [I.hips, [-.09, -.06, -.05], .1], [I.head, [0, .11, .02], .11], [I.chest, [0, .12, -.03], .1], [I.chest, [0, .12, .08], .08]);
  }
  /* يحسب كل العظام من زوايا المفاصل؛ يعيد أدنى نقطة قبل تثبيت الارتفاع */
  solve(p, yaw, scale = 1) {
    const { R, P, off, par } = this, D = DI, set = (i, m) => { const q = par[i]; mul3(R[i], R[q], m); const o = off[i], a = R[q]; P[i][0] = P[q][0] + a[0] * o[0] + a[1] * o[1] + a[2] * o[2]; P[i][1] = P[q][1] + a[3] * o[0] + a[4] * o[1] + a[5] * o[2]; P[i][2] = P[q][2] + a[6] * o[0] + a[7] * o[1] + a[8] * o[2]; };
    const g = k => p[D[k]] * RAD, eu = (x, y, z) => mul3(_l, mul3(_t, RY(y), RZ(z)), RX(x));
    P[0].fill(0); R[0].set(eu(g('hx'), yaw + g('hy'), g('hz')));
    const sx = g('sx'), sy = g('sy'), sz = g('sz'), nx = g('nx'), ny = g('ny'); set(1, eu(sx * .45, sy * .4, sz * .45)); set(2, eu(sx * .55, sy * .6, sz * .55)); set(3, eu(nx * .45, ny * .4, 0)); set(4, eu(nx * .55, ny * .6, -sz * .4));
    for (let k = 0; k < 2; k++) {
      const s = k ? 'R' : 'L', m = k ? -1 : 1, a = 5 + k * 4, l = 13 + k * 4, F = p[D['aF' + s]], B = p[D['aB' + s]], el = Math.max(0, Math.max(B, Math.abs(F) * .9) - 50) * .24;
      set(a, eu(0, 0, m * el * RAD)); const cB = Math.max(-10, B - (B > 50 ? el * .8 : 0)); mul3(_t, RX(-F * RAD), RZ(m * cB * RAD)); set(a + 1, mul3(_l, _t, RY(-m * g('aT' + s)))); set(a + 2, RX(-g('e' + s))); set(a + 3, RX(-g('w' + s)));
      mul3(_t, RX(-g('f' + s)), RZ(m * g('b' + s))); set(l, mul3(_l, _t, RY(m * g('t' + s)))); set(l + 1, RX(g('k' + s))); set(l + 2, RX(-g('n' + s))); set(l + 3, RX(-g('o' + s)));
    }
    let lo = 9; for (const [i, o, r] of this.cp) { const a = R[i], y = P[i][1] + a[3] * o[0] + a[4] * o[1] + a[5] * o[2] - r; if (y < lo) lo = y; } return lo;
  }
}
/* ---------- الحركة: سرعة + فعل + قصور ذاتي بين الحركات ---------- */
const CLIPN = { [AN.kick]: ['pass', 'shot', 'loft'], [AN.slide]: 'slide', [AN.dive]: ['dive', 'savehi', 'savelo'], [AN.head]: 'head', [AN.party]: ['party0', 'party1', 'party2', 'party3', 'party4', 'party5'], [AN.throwin]: 'throwin', [AN.hold]: ['hold', 'scoop', 'claim'], [AN.poke]: 'poke', [AN.fall]: ['fall', 'roll', 'slip'], [AN.spin]: ['spin', 'step', 'feint', 'drag'], [AN.sad]: 'sad', [AN.cut]: 'cut', [AN.hop]: 'hop', [AN.bump]: ['bump', 'chest'], [AN.knee]: 'knee', [AN.punch]: 'punch', [AN.card]: ['card', 'card2'] };
/* حركات تُعكس حسب الجهة، وركلات، وسرعة التلاشي، وحركات تنتهي بخطوة على القدم الضاربة */
const MIRR = { roll: 1, spin: 1, step: 1, feint: 1, drag: 1, cut: 1, bump: 1 }, SHOTS = ['shot', 'shotb', 'shotc', 'shotd', 'shote', 'shotf'], DIVES = { dive: 1, savehi: 1, savelo: 1 }, KICKS = { pass: 1, shot: 1, shotb: 1, shotc: 1, shotd: 1, shote: 1, shotf: 1, loft: 1 }, FAST = { pass: 34, shot: 27, shotb: 27, shotc: 27, shotd: 27, shote: 27, shotf: 27, loft: 28, savehi: 22, savelo: 24, pokeb: 28, poke: 28, cut: 24, feint: 22, head: 20, dive: 26 }, LAND = { pass: 1, shot: 1, shotb: 1, shotc: 1, shotd: 1, shote: 1, shotf: 1, loft: 1, poke: 1, pokeb: 1, cut: 1, step: 1, feint: 1, hop: 1 };
const LAYD = ['sx', 'sy', 'sz', 'nx', 'ny', 'aFL', 'aFR', 'aBL', 'aBR', 'aTL', 'aTR', 'eL', 'eR'].map(k => DI[k]), GRDD = ['sx', 'nx', 'aFL', 'aFR', 'eL', 'eR'].map(k => DI[k]);
class Animator {
  constructor(h) {
    this.sk = new Skeleton(h); const mv = this.mv = h.moves || null; this.g = bakeGaits(48, mv); this.act = buildActs(mv); const n = 48, buf = new Array(ND);
    this.g.forEach((c, i) => { const g = GAITS[i], m = mv && i < 2 && mv[i ? 'run' : 'walk']; this.plant(c, m ? { ...g, len: m.len, con: m.con } : g, n); });
    /* فروق الجسم المقيسة من التسجيلات: الكبح والانطلاق والانعطاف (يساراً ويميناً) والمواجهة */
    this.lay = mv && { brake: mv.brake.T[0], start: mv.start.T[0], turnL: mv.turn.T[0], turnR: mirrorPose(mv.turn.T[0]), guard: mv.guard.T[0], drib: mv.drib && mv.drib.T[0] };
    this.st = Array.from({ length: N }, () => ({ t: -9, ph: 0, sp: 0, vx: 0, vz: 0, ax: 0, az: 0, yaw: 0, key: '', off: new Float64Array(ND), y: .9, fy: 0, look: 0, src: new Float64Array(ND), sv: new Float64Array(ND), ov: new Float64Array(ND), fc: new Float32Array(8), cl: new Float64Array(6), ex: 0, exo: 0, exv: 0, dr: 0, ask: 0, w: 1, yr: 0, mir: 0, x: 0, z: 0 })); this.a = new Float64Array(ND); this.b = buf; this.ball = null; this.own = -1;
  }
  /* يثبّت القدم على العشب طوال الارتكاز: يحل الفخذ والركبة ليتحرك المشط للخلف بسرعة الجري نفسها */
  plant(c, g, n) {
    const K = this.sk, I = K.ix, C = g.con, fade = .13, cl = (v, a, b) => Math.max(a, Math.min(b, v)), air = t => g.air * Math.max(0, Math.cos(12.566 * (t - .43)));
    /* ارتفاع الحوض: متوسط ناعم */
    let Y = c.map((p, i) => air(i / n) - K.solve(p, 0)); for (let k = 0; k < 3; k++) Y = Y.map((_, i) => (Y[(i + n - 2) % n] + 2 * Y[(i + n - 1) % n] + 3 * Y[i] + 2 * Y[(i + 1) % n] + Y[(i + 2) % n]) / 9); const y0 = Math.min(...Y), ym = Y.reduce((a, b) => a + b) / n; Y = Y.map(v => ym + (v - ym) * .7 - .006);
    /* لا يرتفع الحوض أكثر مما تصل إليه الساق الممدودة */
    const LL = (() => { const z = new Array(ND).fill(0); K.solve(z, 0); return Math.hypot(...[0, 1, 2].map(k => K.P[I.thighL][k] - K.P[I.footL][k])); })() * .992, TO = Math.hypot(K.off[I.toeL][1], K.off[I.toeL][2]), TA = Math.atan2(K.off[I.toeL][2], -K.off[I.toeL][1]), sm = a => a.map((_, i) => (a[(i + n - 1) % n] + 2 * a[i] + a[(i + 1) % n]) / 4), m0 = Math.round(C * n); let zmid = 0;
    { zmid = g.mid; const cap = new Array(n).fill(9); for (let u = 0; u <= m0; u++) { const p = c[u], pitch = (p[DI.hx] - p[DI.fL] + p[DI.kL] - p[DI.nL]) * RAD; K.solve(p, 0); const h = K.P[I.thighL], a = TA - pitch, az = zmid + g.len * (m0 / 2 - u) / n - Math.sin(a) * TO, ay = .036 + Math.cos(a) * TO, v = ay + Math.sqrt(Math.max(.01, LL * LL - (az - h[2]) ** 2)) - h[1]; cap[u] = Math.min(cap[u], v); const w = (u + n / 2) % n; cap[w] = Math.min(cap[w], v); } for (let k = 0; k < 10; k++) Y = sm(Y.map((v, i) => Math.min(v, cap[i]))); const over = Math.max(...Y.map((v, i) => v - cap[i])); if (over > 0) Y = Y.map(v => v - over * .8); }
    const src = c.map(p => p.slice()), D = [];
    for (const [s, o] of [['L', 0], ['R', .5]]) {
      const F = DI['f' + s], Q = DI['k' + s], A = DI['n' + s], toe = I['toe' + s], d = [], m = Math.round(C * n), mid = Math.round(C * n * .5), zc = zmid;
      for (let u = 0; u <= m; u++) {
        const j = ((u - Math.round(o * n)) % n + n) % n, p = src[j].slice(), pitch = p[DI.hx] - p[F] + p[Q] - p[A]; K.solve(p, 0); const ty = .036 + Math.max(0, u < m * .3 ? Math.min(.045, K.P[toe][1] + Y[j] - .036) * (1 - u / m / .3) : 0) - Y[j], tz = zc + g.len * (mid - u) / n, f0 = p[F], k0 = p[Q], a0 = p[A], ev = () => { p[A] = p[DI.hx] - p[F] + p[Q] - pitch; K.solve(p, 0); return [K.P[toe][1] - ty, K.P[toe][2] - tz]; };
        for (let it = 0; it < 14; it++) { const e = ev(); if (Math.hypot(...e) < 4e-4) break; p[F] += .5; const a = ev(); p[F] -= .5; p[Q] += .5; const b = ev(); p[Q] -= .5; const a1 = (a[0] - e[0]) * 2, a2 = (a[1] - e[1]) * 2, b1 = (b[0] - e[0]) * 2, b2 = (b[1] - e[1]) * 2, l = 2e-7, A1 = a1 * a1 + b1 * b1 + l, A2 = a1 * a2 + b1 * b2, A3 = a2 * a2 + b2 * b2 + l, q = A1 * A3 - A2 * A2, x = (-e[0] * A3 + e[1] * A2) / q, y = (-e[1] * A1 + e[0] * A2) / q; p[F] += cl(a1 * x + a2 * y, -10, 10); p[Q] = cl(p[Q] + cl(b1 * x + b2 * y, -10, 10), 4, 95); } ev(); d.push([p[F] - f0, p[Q] - k0, p[A] - a0]);
      }
      D.push([F, Q, A, o, m, d]);
    }
    const W = Math.round(fade * n), S = x => x * x * (3 - 2 * x);
    for (const [F, Q, A, o, m, d] of D) for (let j = 0; j < n; j++) { const u = (j + Math.round(o * n)) % n; let q = [0, 0, 0]; if (u <= m) q = d[u]; else if (u - m < W) { const w = S(1 - (u - m) / W); q = d[m].map(v => v * w); } else if (n - u < W) { const w = S(1 - (n - u) / W); q = d[0].map(v => v * w); } c[j][F] = src[j][F] + q[0]; c[j][Q] = Math.max(2, src[j][Q] + q[1]); c[j][A] = src[j][A] + q[2]; }
    c.len = g.len; c.y = Y;
  }
  gait(sp, ph, o) {
    const G = this.g; let i = 0; while (i < 2 && GAITS[i + 1].v < sp) i++; const u = Math.max(0, Math.min(1, (sp - GAITS[i].v) / (GAITS[i + 1].v - GAITS[i].v))), n = 48, f = ((ph % 1) + 1) % 1 * n, a = Math.floor(f), w = f - a, A = G[i], B = G[i + 1], a1 = (a + 1) % n;
    for (let d = 0; d < ND; d++) o[d] = (A[a][d] * (1 - w) + A[a1][d] * w) * (1 - u) + (B[a][d] * (1 - w) + B[a1][d] * w) * u; const air = A.air * (1 - u) + B.air * u; o[DI.lift] = air * Math.max(0, Math.cos(12.566 * (ph - .43))); this.gy = (A.y[a] * (1 - w) + A.y[a1] * w) * (1 - u) + (B.y[a] * (1 - w) + B.y[a1] * w) * u; return A.len * (1 - u) + B.len * u;
  }
  /* يعيد {y ارتفاع الحوض} ويملأ sk */
  pose(i, s, time, scale) {
    const S = this.st[i], dt = time - S.t, dx = s.x - S.x, dz = s.z - S.z, o = this.a, jump = dt <= 0 || dt > .2 || dx * dx + dz * dz > 6; const k = r => jump ? 1 : 1 - Math.exp(-dt * r);
    if (dt === 0 && S.t > 0) { /* نفس اللحظة */ } else {
      const vx = jump ? Math.sin(s.rot) * s.sp : dx / dt, vz = jump ? Math.cos(s.rot) * s.sp : dz / dt, ox = S.vx, oz = S.vz; S.vx += (vx - S.vx) * k(12); S.vz += (vz - S.vz) * k(12);
      if (!jump) { S.ax += ((S.vx - ox) / dt - S.ax) * k(7); S.az += ((S.vz - oz) / dt - S.az) * k(7); } else S.ax = S.az = 0;
      let dy = s.rot - S.yaw; dy = Math.atan2(Math.sin(dy), Math.cos(dy)); if (jump) { S.yaw = s.rot; S.yr = 0; } else { /* دوران الجسم نابض مخمّد: يبدأ وينتهي بنعومة */ const w = 17, x0 = -dy, j = S.yr + x0 * w, e = Math.exp(-w * dt), y1 = e * (x0 + j * dt); S.yr = e * (S.yr - j * w * dt); S.yaw += y1 - x0; }
    }
    const c = Math.cos(S.yaw), n = Math.sin(S.yaw), vf = S.vx * n + S.vz * c, vl = S.vx * c - S.vz * n, af = S.ax * n + S.az * c, al = S.ax * c - S.az * n, sp = Math.hypot(vf, vl), back = S.back = jump ? vf < -.3 : S.back ? vf < -.12 * Math.abs(vl) - .05 && sp > .2 : vf < -.62 * Math.abs(vl) - .3; S.bk = jump ? +back : (S.bk || 0) + (back - (S.bk || 0)) * k(7);
    /* الأرجل تتجه مع الحركة والجذع يبقى باتجاه النظر */
    let leg = sp > .35 ? Math.atan2(back ? -vl : vl, Math.abs(vf)) : 0; leg = Math.max(-1.15, Math.min(1.15, leg)) * Math.min(1, sp / 1.2); S.fy += (leg - S.fy) * k(Math.abs(leg - S.fy) > 1 ? 5 : 9);
    const { an, at } = s, mv = s.mv | 0; let name = CLIPN[an] || '', extra = 0;
    if (Array.isArray(name)) name = name[mv] || name[0]; if (name === 'shot') name = SHOTS[(i * 5 + (i > 10)) % 6]; if (name === 'poke' && i % 2) name = 'pokeb'; if (an === AN.throwin && at > 98) name = 'throwgo'; if (an === AN.party && !mv && sp > 1.5) name = 'party' + (1 + i % 2);
    if (!name && LAND[S.key] && !jump) S.ph = Math.floor(S.ph) + (S.mir ? 0 : .5) + .02;
    /* من يقف ويلتف يحرّك قدميه؛ وحامل الكرة تتطابق خطوته مع لمسة الكرة */
    const own = this.own === i && s.an !== AN.hold, stepIn = Math.min(1.1, Math.abs(S.yr) * .3) * Math.max(0, Math.min(1, 1.6 - sp * 1.25)), gs = Math.max(sp, stepIn), len = this.gait(Math.max(gs, .9), S.ph, o) * scale; if (!jump) S.ph += (back ? -1 : 1) * gs * dt / len / Math.max(.55, Math.min(1, (gs - .25) / .9));
    if (own && s.ph !== undefined && !back) { let e = s.ph / 6.2832 - S.ph; e -= Math.round(e); S.ph += e * (jump ? 1 : k(6)); }
    const jk = s.look && sp < 5 ? 1 : 0; S.jk = (S.jk || 0) + (jk - (S.jk || 0)) * k(6);
    const idle = this.act[i === 0 || i === 11 ? 'gk' : 'idle'], w0 = 1 - Math.max(0, Math.min(1, (gs - .25) / .9)), w = S.w = jump ? w0 : S.w + (w0 - S.w) * k(w0 > S.w ? 7 : 12); if (w > .002) { idle.at(time * .9 + i * 1.7, this.b); const q = w * w * (3 - 2 * w), bl = this.ball, rd = this.act.ready && bl && i !== 0 && i !== 11 && i < 22 && !name && Math.hypot(bl.x - s.x, bl.z - s.z) < 20 ? 1 : 0; S.rd = jump ? rd : (S.rd || 0) + (rd - (S.rd || 0)) * k(2.2);
      for (let d = 0; d < ND; d++) o[d] += (this.b[d] - o[d]) * q; if (S.rd > .01) { this.act.ready.at(time + i * 1.3, this.b); const r = q * S.rd * (.45 + .4 * (i * 7 % 5) / 4); for (let d = 0; d < ND; d++) o[d] += (this.b[d] - o[d]) * r; }
      if (this.lay && this.act.def && S.jk > .01) { this.act.def.at(time + i * .9, this.b); const r = q * S.jk; for (let d = 0; d < ND; d++) o[d] += (this.b[d] - o[d]) * r; } }
    /* الميل مع التسارع والانعطاف */
    const cl = (v, m) => Math.max(-m, Math.min(m, v)), mg = 1 - w, Y = this.lay; o[DI.hz] -= cl(al * 2.1, 15) * mg;
    if (Y) { const add = (l, q) => { if (q > .004) for (const d of LAYD) o[d] += l[d] * q; }, u01 = v => Math.max(0, Math.min(1, v)), fw = mg * (1 - S.bk), st = u01((af - 1) / 6) * fw, bk = u01((-af - 1.5) / 6) * fw, tn = u01((Math.abs(al) - 1) / 6) * fw, h = Y.start[DI.hx] * st + Y.brake[DI.hx] * bk; add(Y.start, st); add(Y.brake, bk); add(al > 0 ? Y.turnL : Y.turnR, tn * .8); o[DI.hx] += h; o[DI.fL] += h; o[DI.fR] += h; }
    else { o[DI.hx] += cl(af * 1.5, 11) * mg * (1 - .5 * S.bk); o[DI.fL] += cl(af * 1.5, 11) * mg; o[DI.fR] += cl(af * 1.5, 11) * mg; o[DI.sz] += cl(al * .7, 5) * mg; } o[DI.hx] -= 7 * mg * S.bk;
    /* الكبح: الجسم للخلف والركبتان أعمق. المدافع المواجه: وقفة منخفضة وذراعان مفتوحتان */
    const br = Math.max(0, Math.min(1, (-af - 5) / 9)) * mg; const j = S.jk * (1 - br) * (Y && this.act.def ? mg : 1);
    o[DI.kL] += 14 * br + 13 * j; o[DI.kR] += 14 * br + 13 * j; o[DI.fL] += 9 * br + 11 * j; o[DI.fR] += 9 * br + 11 * j; o[DI.hx] += 6 * j; o[DI.sx] += 5 * j; o[DI.aBL] += 16 * j + 14 * br; o[DI.aBR] += 16 * j + 14 * br; if (Y && j > .01) for (const d of GRDD) o[d] += Y.guard[d] * .5 * j;
    /* المراوغة: ينحني قليلاً فوق الكرة، ذراعاه للتوازن، واليمنى تدفعها عند كل خطوة */
    S.dr += ((own && !name ? 1 : 0) - S.dr) * k(7); if (S.dr > .01) { const q = S.dr * mg, u = (((S.ph - .3) % 1) + 1) % 1, t = u < .24 ? Math.sin(u / .24 * Math.PI) : 0; if (Y && Y.drib) { for (const d of LAYD) o[d] += Y.drib[d] * q * .8; } else { o[DI.sx] += 6 * q; o[DI.hx] += 3 * q; o[DI.nx] += 9 * q; o[DI.aBL] += 13 * q; o[DI.aBR] += 13 * q; } o[DI.fR] += 9 * t * q; o[DI.kR] -= 10 * t * q; o[DI.nR] -= 14 * t * q; o[DI.tR] -= 8 * t * q; o[DI.kL] += 5 * q; }
    /* يرفع ذراعه طالباً الكرة */
    S.ask += ((s.call > 0 && !name ? 1 : 0) - S.ask) * k(8); if (S.ask > .01) { const q = S.ask, R = i % 2 ? 'R' : 'L', wv = Math.sin(time * 9 + i) * 9; for (const [d, v] of [['aF' + R, 122 + wv], ['aB' + R, 26], ['e' + R, 16], ['aT' + R, 0]]) o[DI[d]] += (v - o[DI[d]]) * q; }
    let mir = 0, ty = 0;
    if (name) {
      const A = this.act[name], tt = name === 'throwin' ? time : name === 'throwgo' ? at - 98.6 : A.cap && an === AN.party && !A.loop ? at * (.88 + i * 7 % 5 * .05) : A.loop ? at + i * .13 : at; A.at(tt, this.b); let q = this.b; mir = MIRR[name] ? s.side < 0 : DIVES[name] ? s.side > 0 : KICKS[name] ? i % 5 === 2 : name === 'slide' ? i % 3 === 1 : 0; if (mir) q = mirrorPose(q); if (name === 'dive') q[DI.lift] *= Math.max(.12, Math.min(1.5, (s.dy || 1) / 1.15)); S.mir = mir;
      if (A.used) { for (const d of A.used) o[d] = q[d]; } else for (let d = 0; d < ND; d++) o[d] = q[d];
      const turn = name === 'spin' ? [0, .5] : name === 'party4' ? [.28, .56] : null; if (turn) { const u = Math.max(0, Math.min(1, (at - turn[0]) / turn[1])); extra = (name === 'spin' ? s.side : i % 2 ? 1 : -1) * u * u * (3 - 2 * u) * 6.2832; } if (DIVES[name] || name === 'slide' || name === 'fall' || name === 'knee') S.fy *= .8;
    }
    /* النظر إلى الكرة */
    const free = !name || name === 'hold' || an === AN.sad; if (this.ball && free) { let a = Math.atan2(this.ball.x - s.x, this.ball.z - s.z) - S.yaw; a = Math.atan2(Math.sin(a), Math.cos(a)); ty = Math.abs(a) > 2.3 ? 0 : cl(a / RAD, 62); } S.look += (ty - S.look) * k(6); o[DI.ny] += S.look * .72; o[DI.sy] += S.look * .28;
    /* انتقال ناعم: عند تغيّر الحركة نحفظ فرق الوضعية وفرق السرعة معاً، ثم يتلاشيان كنابض مخمّد؛ فلا قفزة ولا انكسار حتى لو تتابعت الحركات */
    const key = name || 'move', SP = 700; if (jump) { S.off.fill(0); S.ov.fill(0); S.exo = S.exv = 0; }
    else if (key !== S.key || name && at < S.at - .05) {
      for (let d = 0; d < ND; d++) { S.off[d] += S.src[d] + S.sv[d] * dt - o[d]; S.ov[d] = Math.max(-SP, Math.min(SP, S.ov[d] + S.sv[d])); }
      S.exo += Math.atan2(Math.sin(S.ex - extra), Math.cos(S.ex - extra));
    } S.key = key; S.at = at;
    if (!jump) { for (let d = 0; d < ND; d++) { S.sv[d] = key === S.k2 ? (o[d] - S.src[d]) / dt : 0; S.src[d] = o[d]; } } else { S.sv.fill(0); for (let d = 0; d < ND; d++) S.src[d] = o[d]; } S.k2 = key; S.ex = extra;
    const y0 = FAST[name] || (name ? 17 : 11), dc = jump ? 0 : Math.exp(-y0 * dt); for (let d = 0; d < ND; d++) { const x0 = S.off[d]; if (!x0 && !S.ov[d]) continue; const j = S.ov[d] + x0 * y0; S.off[d] = dc * (x0 + j * dt); S.ov[d] = dc * (S.ov[d] - j * y0 * dt); if (Math.abs(S.off[d]) < .02 && Math.abs(S.ov[d]) < .5) S.off[d] = S.ov[d] = 0; o[d] += S.off[d]; }
    o[DI.kL] = Math.max(1, o[DI.kL]); o[DI.kR] = Math.max(1, o[DI.kR]); o[DI.eL] = Math.max(2, o[DI.eL]); o[DI.eR] = Math.max(2, o[DI.eR]); o[DI.lift] = Math.max(0, o[DI.lift]); S.exo *= Math.exp(-10 * dt); extra += S.exo;
    o[DI.hy] += S.fy / RAD; o[DI.sy] -= S.fy / RAD * .85; o[DI.ny] -= S.fy / RAD * .15;
    const lo = this.sk.solve(o, S.yaw + extra), full = name && !this.act[name].used, iq = w * w * (3 - 2 * w), y = full ? o[DI.lift] - lo : Math.max(this.gy * (1 - iq) - lo * iq - .05 * (br + j) * mg, -lo - .012); S.y += (y - S.y) * (jump ? 1 : k(38)); if (S.y < y - .03) S.y = y - .03; S.t = time; S.x = s.x; S.z = s.z; return S.y * scale;
  }
}
/* ---------- الرسم ---------- */
const SKV = `
attribute vec4 skI,skW,aux;attribute float part,ao,pid;uniform highp sampler2D bt;
#define T(i) texelFetch(bt,ivec2(i,int(pid)),0)
mat4 bone(float b){int i=int(b+.5)*3;vec4 a=T(i),c=T(i+1),d=T(i+2);return mat4(a.x,c.x,d.x,0.,a.y,c.y,d.y,0.,a.z,c.z,d.z,0.,a.w,c.w,d.w,1.);}
`, SKM = 'mat4 SM=bone(skI.x)*skW.x+bone(skI.y)*skW.y+bone(skI.z)*skW.z+bone(skI.w)*skW.w;';
/* ملامح ثابتة لكل لاعب (الصفوف الأولى) ثم ستة تعابير بأوزان؛ التعابير تُحسب فقط حين تكون الكاميرا قريبة */
const MORPH = `vec3 mp=position,mn=normal;if(mid>.5){int q=int(mid+.5)-1,p=int(pid+.5);mp+=texelFetch(mt,ivec2(q,p),0).xyz;if(part<.5)mn=texelFetch(mt,ivec2(q,p+${N}),0).xyz;if(fx>.5){vec4 w0=T(${NB * 3 + 6}),w1=T(${NB * 3 + 7});for(int i=0;i<4;i++)mp+=texelFetch(mt,ivec2(q,${N * 2}+i),0).xyz*w0[i];mp+=texelFetch(mt,ivec2(q,${N * 2 + 4}),0).xyz*w1.x+texelFetch(mt,ivec2(q,${N * 2 + 5}),0).xyz*w1.y;}}if(part>.5&&part<6.5&&abs(part-2.)>.5)mp+=normal*T(${NB * 3 + 8}).w;`;
/* القماش: يتأخر عن حركة الجسم ويرفرف مع السرعة، ولا يدخل في الجسم من الجهة الأمامية */
const CLOTH = `vec3 cw=vec3(0.);if(part>3.5&&part<5.5&&aux.w>.01){vec4 c=T(${NB * 3 + 5});vec3 sw=vec3(c.x,0.,c.y)*aux.w*aux.w;float d=dot(sw,objectNormal);if(d<0.)sw-=objectNormal*d*.85;float f=c.w+position.y*31.+position.x*17.+position.z*13.;cw=sw+objectNormal*(aux.w*c.z*(.55+.45*sin(f)));cw.y+=length(sw)*.22;objectNormal=normalize(objectNormal-vec3(.35,1.,.3)*(aux.w*c.z*16.*cos(f)));}`;
class Squad {
  constructor(scene, lvl = 2) {
    this.lvl = lvl; const g = this.g = new THREE.Group(); scene.add(g); const H = HUMAN, h = H.h; this.an = new Animator(h); this.sk = this.an.sk;
    this.data = new Float32Array(TW * N * 4); this.bt = new THREE.DataTexture(this.data, TW, N, THREE.RGBAFormat, THREE.FloatType); this.bt.needsUpdate = true;
    this.morph(h);
    const px = lvl > 1 ? 2048 : lvl ? 1024 : 512, tx = (im, w, hh) => { const t = freeAfter(canvasTex(w, hh, x => x.drawImage(im, 0, 0, w, hh))); t.flipY = false; return t; }; const skin = tx(H.skin, px, px), hair = tx(H.hair, lvl > 1 ? 1536 : 768, lvl > 1 ? 1024 : 512);
    this.kw = lvl > 1 ? 1024 : 512; this.kc = document.createElement('canvas'); this.kc.width = this.kw; this.kc.height = this.kw / 2 * 5; this.kit = new THREE.CanvasTexture(this.kc); this.kit.colorSpace = THREE.SRGBColorSpace; this.kit.flipY = false; this.kit.anisotropy = 4;
    this.dig = canvasTex(1024, 128, (x, w, hh) => { x.fillStyle = '#000'; x.fillRect(0, 0, w, hh); x.fillStyle = '#fff'; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = '900 124px "Arial Black",Impact,"Roboto Condensed",sans-serif'; for (let i = 0; i < 10; i++) { x.save(); x.translate((i + .5) * w / 10, 70); x.scale(.98 * 90 / Math.max(90, x.measureText(i).width), 1); x.fillText(i, 0, 0); x.restore(); } }, false); this.dig.flipY = false;
    this.u = { bt: { value: this.bt }, skin: { value: skin }, kit: { value: this.kit }, dig: { value: this.dig }, hairT: { value: hair }, gy: { value: 0 }, sd: { value: new THREE.Vector3(.3, 1, -.5) }, mt: { value: this.mt }, fx: { value: 1 } };
    const Mat = lvl > 1 ? THREE.MeshStandardMaterial : THREE.MeshLambertMaterial, opt = lvl > 1 ? { roughness: .72, metalness: 0 } : {};
    const vs = (s, extra = '') => { Object.assign(s.uniforms, this.u); s.vertexShader = SKV + 'uniform highp sampler2D mt;uniform float fx;attribute float mid;varying vec4 vC;varying vec2 vU,vL;varying vec3 vNum;varying vec3 vNc;\n' + s.vertexShader.replace('#include <beginnormal_vertex>', SKM + MORPH + 'vec3 objectNormal=mat3(SM)*mn;' + (extra.includes('P==5') ? CLOTH : '')).replace('#include <begin_vertex>', 'vec3 transformed=(SM*vec4(mp,1.)).xyz;' + (extra.includes('P==5') ? 'transformed+=cw;' : '') + extra); };
    const body = new Mat(opt); body.onBeforeCompile = s => { vs(s, `
      vec4 e0=T(${NB * 3}),e1=T(${NB * 3 + 1}),e2=T(${NB * 3 + 2}),e3=T(${NB * 3 + 3}),e4=T(${NB * 3 + 4});int P=int(part+.5);float A=mix(.62,1.,ao);vC=vec4(e1.rgb*A,1.);vL=vec2(-1.);vNum=vec3(e0.w,0.,0.);vNc=e4.rgb;
      vec4 e7=T(${NB * 3 + 7}),e8=T(${NB * 3 + 8});float tl=P==8?e8.x:e0.x;vec2 tile=vec2(mod(tl,4.),floor(tl*.25));vec2 uw=uv;if(P==8)uw=clamp(uv-e7.zw*vec2(.018,.009),vec2(.816,.709),vec2(.988,.795));vU=(tile+uw)*vec2(.25,.5);
      if(P==0)vC.rgb=mix(vC.rgb,vC.rgb*e2.rgb,max(aux.x*e0.y,max(aux.y*e8.y,aux.z*e8.z)));
      if(P==8)vC=vec4(vec3(A),1.);
      if(P==9){vec4 e6=T(${NB * 3 + 6});vC=vec4(aux.x,ao*mix(.22,1.,clamp((e6.y+e6.z+e6.w-.1)*2.,0.,1.)),0.,3.);}if(P==0)vC.rgb*=1.+.28*fx;if(P==8)vC.rgb*=1.5;
      if(e1.w>.5&&(P==1||P==2)){vC=vec4((P==1?e4.rgb:vec3(.93))*A,0.);}
      if(P==4){vC=vec4(vec3(A),2.);vL=uv;vU=vec2(uv.x,(e0.z+uv.y*.8)*.2);}
      if(P==5){vC=vec4(vec3(A),2.);vU=vec2(uv.x,(e0.z+.82+uv.y*.08)*.2);}
      if(P==6){vC=vec4(vec3(A),2.);vU=vec2(.5,(e0.z+.92+uv.y*.07)*.2);}
      if(P==7)vC=vec4(e3.rgb*(.35+.95*aux.x)*A,0.);`);
      s.fragmentShader = 'uniform sampler2D skin,kit,dig;varying vec4 vC;varying vec2 vU,vL;varying vec3 vNum,vNc;\nfloat dg(vec2 q,float n){float two=step(9.5,n);q.x=two>.5?q.x*2.:q.x*2.-.5;if(q.x<0.||q.x>=(two>.5?2.:1.)||q.y<0.||q.y>1.)return 0.;float d=two>.5?(q.x<1.?floor(n/10.):mod(n,10.)):n;return textureLod(dig,vec2((d+.04+fract(q.x)*.92)*.1,q.y),0.).r;}\n' + s.fragmentShader.replace('#include <map_fragment>', `
      vec3 k1=texture2D(skin,vU).rgb,k2=texture2D(kit,vU).rgb;vec3 cc=vC.a<.4?vec3(1.):vC.a<1.5?k1:k2;if(vC.a>2.5){cc=mix(vec3(.82,.8,.74),vec3(.33,.09,.08),smoothstep(.2,.24,abs(vC.x-.5)))*vC.y;}else cc*=vC.rgb;
      if(vL.x>=0.&&vNum.x>.5){float n=dg((vL-vec2(.108,.30))/vec2(.142,.36),vNum.x);n=max(n,dg((vL-vec2(.60,.34))/vec2(.04,.1),vNum.x));cc=mix(cc,texture2D(kit,vec2(.985,vU.y)).rgb*vC.rgb,smoothstep(.35,.65,n));}
      diffuseColor.rgb*=cc;`); };
    const hm = new Mat({ ...opt, side: THREE.DoubleSide, alphaTest: .42 }); hm.onBeforeCompile = s => { vs(s, `vec4 e2=T(${NB * 3 + 2});vC=vec4(e2.rgb*mix(.5,1.25,ao),1.);vU=uv;`); s.fragmentShader = 'uniform sampler2D hairT;varying vec4 vC;varying vec2 vU;\n' + s.fragmentShader.replace('#include <map_fragment>', 'vec4 hh=texture2D(hairT,vU);diffuseColor=vec4(vC.rgb*hh.rgb*1.5,hh.a);'); };
    const dep = new THREE.MeshDepthMaterial({ depthPacking: THREE.RGBADepthPacking }); dep.onBeforeCompile = s => { s.uniforms.bt = this.u.bt; s.vertexShader = SKV + s.vertexShader.replace('#include <begin_vertex>', SKM + 'vec3 transformed=(SM*vec4(position,1.)).xyz;'); };
    /* ظل مُسقط على العشب للهواتف: رخيص وبلا خريطة ظلال */
    const flat = new THREE.MeshBasicMaterial({ color: '#04140a', transparent: true, opacity: .42, depthWrite: false, stencilWrite: true, stencilFunc: THREE.NotEqualStencilFunc, stencilRef: 1, stencilZPass: THREE.ReplaceStencilOp, polygonOffset: true, polygonOffsetFactor: -2, polygonOffsetUnits: -2 }); flat.onBeforeCompile = s => { Object.assign(s.uniforms, this.u); s.vertexShader = 'uniform vec3 sd;' + SKV + s.vertexShader.replace('#include <begin_vertex>', SKM + 'vec3 transformed=(SM*vec4(position,1.)).xyz;transformed.xz-=sd.xz/sd.y*transformed.y;transformed.y=.012;'); };
    const geo = (m, ids) => { const G = new THREE.InstancedBufferGeometry(), B = H.b; const S = 32, raw = new Uint8Array(B, m.v, m.nv * S), dv = new DataView(B, m.v, m.nv * S), F = (n, w, fn) => { const a = new Float32Array(m.nv * w); for (let i = 0; i < m.nv; i++) fn(a, i * w, i * S); G.setAttribute(n, new THREE.BufferAttribute(a, w)); };
      const U = (n, w, o, norm, T = Uint8Array) => { const a = new T(m.nv * w); for (let i = 0; i < m.nv; i++) for (let k = 0; k < w; k++) a[i * w + k] = raw[i * S + o + k]; G.setAttribute(n, new THREE.BufferAttribute(a, w, norm)); };
      F('position', 3, (a, i, o) => { for (let k = 0; k < 3; k++) a[i + k] = dv.getInt16(o + k * 2, true) / 16383 * h.scale; }); F('uv', 2, (a, i, o) => { a[i] = dv.getUint16(o + 12, true) / 65535; a[i + 1] = dv.getUint16(o + 14, true) / 65535; }); F('part', 1, (a, i, o) => { a[i] = dv.getUint16(o + 6, true); });
      F('normal', 3, (a, i, o) => { for (let k = 0; k < 3; k++) a[i + k] = dv.getInt8(o + 8 + k) / 127; }); U('ao', 1, 11, true); U('skI', 4, 16, false); U('skW', 4, 20, true); U('aux', 4, 24, true);
      F('mid', 1, (a, i, o) => { a[i] = dv.getUint16(o + 28, true); }); G.setIndex(new THREE.BufferAttribute(new Uint16Array(B.slice(m.i, m.i + m.ni * 2)), 1)); const pid = new THREE.InstancedBufferAttribute(new Float32Array(N), 1); for (let i = 0; i < N; i++) pid.array[i] = i; G.setAttribute('pid', pid); G.instanceCount = ids ?? N; return G; };
    const M = {}; for (const m of h.meshes) M[m.n] = m; const mesh = (G, m) => { const x = new THREE.Mesh(G, m); x.frustumCulled = false; g.add(x); return x; };
    this.body = mesh(geo(M.body), body); this.body.receiveShadow = lvl > 1; this.hairM = [0, 1, 2, 3, 4, 5, 6].map(k => k ? mesh(geo(M['hair' + k], 0), hm) : null); const lowG = geo(M.low); this.flat = mesh(lowG, flat); this.flat.renderOrder = 1; this.cast = mesh(lowG, new THREE.MeshBasicMaterial({ colorWrite: false, depthWrite: false })); this.cast.castShadow = true; this.cast.customDepthMaterial = dep;
    const bg = new THREE.PlaneGeometry(1.3, 1.3); bg.rotateX(-Math.PI / 2); this.blob = new THREE.InstancedMesh(bg, new THREE.MeshBasicMaterial({ transparent: true, depthWrite: false, opacity: .75, map: canvasTex(32, 32, x => { const q = x.createRadialGradient(16, 16, 1, 16, 16, 16); q.addColorStop(0, 'rgba(0,16,0,.7)'); q.addColorStop(.5, 'rgba(0,16,0,.25)'); q.addColorStop(1, 'rgba(0,16,0,0)'); x.fillStyle = q; x.fillRect(0, 0, 32, 32); }) }), N + 1); this.blob.frustumCulled = false; g.add(this.blob); this.bm = new THREE.Matrix4(); this.c = new THREE.Color(); this.sc = new Float32Array(N).fill(1); this.wx = new Float32Array(N); this.wz = new Float32Array(N); this.hid = new Uint8Array(N);
    /* بعيداً عن الكاميرا: نفس الرؤوس بمثلثات أقل. الرؤوس المتقاربة من القطعة نفسها تُدمج في رأس واحد */
    this.near = this.body.geometry; const G = this.near, P = G.attributes.position.array, Q = G.attributes.part.array, UV = G.attributes.uv.array, I = G.index.array, key = new Map(), rp = new Uint16Array(P.length / 3); for (let v = 0; v < rp.length; v++) { const c = P[v * 3 + 1] > 1.46 ? .02 : .036, s = [Q[v], ...[0, 1, 2].map(k => Math.round(P[v * 3 + k] / c)), Math.round(UV[v * 2] * 7)].join(); if (!key.has(s)) key.set(s, v); rp[v] = key.get(s); }
    const J = []; for (let f = 0; f < I.length; f += 3) { const a = rp[I[f]], b = rp[I[f + 1]], c = rp[I[f + 2]]; if (a !== b && b !== c && a !== c) J.push(a, b, c); } const Z = new THREE.InstancedBufferGeometry(); for (const k in G.attributes) if (k !== 'pid') Z.setAttribute(k, G.attributes[k]); Z.setAttribute('pid', new THREE.InstancedBufferAttribute(new Float32Array(N), 1)); Z.setIndex(new THREE.BufferAttribute(new Uint16Array(J), 1)); Z.instanceCount = 0; this.wide = mesh(Z, body); this.wide.receiveShadow = lvl > 1; this.lodT = [I.length / 3, J.length / 3]; this.by = null; this.v4 = new THREE.Vector4();
    this.real(lvl > 1); H.skin = H.hair = H.crowd = H.b = null; /* الصور في بطاقة الرسوم الآن */
  }
  /* ظلال حقيقية أو مُسقطة */
  real(on) { this.cast.visible = on; this.flat.visible = !on; }
  drawKit(row, k) {
    const w = this.kw, h = w / 2, x = this.kc.getContext('2d', { willReadFrequently: true }), y0 = row * h, sh = Math.round(h * .8), X = v => v * w, body = (fn) => { for (const [a, b] of [[.0, .36], [.40, .715]]) { x.save(); x.beginPath(); x.rect(X(a), y0, X(b - a), sh); x.clip(); x.translate(X((a + b) / 2), y0); fn(X(.33)); x.restore(); } };
    x.fillStyle = k.a; x.fillRect(0, y0, w, h); x.fillStyle = k.b; const sl = () => x.fillRect(X(.715), y0, X(.285), sh);
    if (k.pat === 'stripes') { body(W => { for (let i = -4; i < 5; i += 2) x.fillRect((i - .5) * W / 9, 0, W / 9, sh); }); for (let i = 0; i < 6; i += 2) x.fillRect(X(.73 + i * .04), y0, X(.026), sh); }
    if (k.pat === 'hoops') { body(W => { for (let i = 0; i < 4; i++) x.fillRect(-W, sh * (.2 + i * .22), 2 * W, sh * .11); }); }
    if (k.pat === 'half') sl(); if (k.pat === 'side') { sl(); body(W => { x.fillRect(-W * .56, 0, W * .14, sh); x.fillRect(W * .42, 0, W * .14, sh); }); }
    if (k.pat === 'chest') body(W => x.fillRect(-W, sh * .42, 2 * W, sh * .15)); if (k.pat === 'sash') body(W => { x.beginPath(); x.moveTo(-W * .42, sh * .08); x.lineTo(-W * .18, sh * .08); x.lineTo(W * .46, sh * .9); x.lineTo(W * .2, sh * .9); x.fill(); });
    const im = x.getImageData(0, y0, w, sh), d = im.data, S = (this.sm ||= (() => { const c = document.createElement('canvas'); c.width = w; c.height = sh; const q = c.getContext('2d', { willReadFrequently: true }); q.drawImage(HUMAN.shirt, 0, 0, w, sh); return q.getImageData(0, 0, w, sh).data; })()), B = this.c.set(k.b), br = [B.r, B.g, B.b].map(v => Math.pow(v, 1 / 2.2) * 255);
    for (let i = 0; i < d.length; i += 4) { const l = S[i] / 219, t = Math.min(1, (S[i + 1] + S[i + 2]) / 255); for (let c = 0; c < 3; c++) d[i + c] = Math.min(255, (d[i + c] * (1 - t) + br[c] * t) * l); } x.putImageData(im, 0, y0);
    const strip = (a, b, c, trim, at) => { x.fillStyle = c; x.fillRect(0, y0 + h * a, w, h * (b - a) + 1); if (trim) { x.fillStyle = trim; x.fillRect(0, y0 + h * at[0], w, h * (at[1] - at[0])); } }; strip(.805, .912, k.sh, k.sh === k.b ? k.a : k.b, [.893, .912]); strip(.912, 1, k.so, k.so === k.b ? k.a : k.b, [.926, .933]); x.fillStyle = k.num; x.fillRect(X(.972), y0, X(.028), sh);
  }
  /* soft: تبديل لاعب، والقمصان مرسومة أصلاً */
  dress(match, soft) {
    const kits = [match.kits[0], match.gkKits[0], match.kits[1], match.gkKits[1], { a: '#1c1c22', b: '#e8e14a', pat: 'side', sh: '#18181c', so: '#18181c', num: '#fff' }]; if (!soft) { kits.forEach((k, i) => this.drawKit(i, k)); this.kit.needsUpdate = true; } const by = [[], [], [], [], [], [], []], D = this.data, lin = (o, c, m = 1) => { this.c.set(c); D[o] = this.c.r * m; D[o + 1] = this.c.g * m; D[o + 2] = this.c.b * m; };
    for (let i = 0; i < N; i++) {
      const p = match.pl[i], L = p ? p.look3 : REFEREE, o = (i * TW + NB * 3) * 4, gk = p && !p.i, kit = p ? p.team * 2 + (p.i ? 0 : 1) : 4, st = L.style;
      if (st) by[st].push(i); D[o] = L.tile; D[o + 1] = st ? .6 : L.tile > 4 ? .3 : .7; D[o + 2] = kit; D[o + 3] = p ? p.num : 0;
      const t = L.tone * (L.tile > 4 ? 1.5 : 1); D[o + 4] = t; D[o + 5] = t * .985; D[o + 6] = t * .97; D[o + 7] = gk ? 1 : 0; lin(o + 8, L.hair, 1.3); D[o + 11] = 0; lin(o + 12, L.boot); lin(o + 16, kits[kit].a);
      D[o + 32] = L.eye; D[o + 33] = L.beard[0]; D[o + 34] = L.beard[1]; D[o + 35] = L.build * .009; this.sc[i] = L.h / 171.7; this.identity(i, L.id);
    }
    this.mt.needsUpdate = true;
    this.by = by; by.forEach((l, k) => { if (!k) return; const G = this.hairM[k].geometry, a = G.attributes.pid; l.forEach((v, j) => { a.array[j] = v; }); a.needsUpdate = true; G.instanceCount = l.length; this.hairM[k].visible = l.length > 0; }); this.an.st.forEach(s => { s.t = -9; });
  }
  /* بيانات الملامح: إزاحة كل رأس من رؤوس المجسم لكل محور */
  morph(h) {
    const Q = h.morph, n = this.nm = Q.n, d = new Int8Array(HUMAN.b, Q.v, n * Q.t.length * 3); this.md = d.slice(); this.ms = Q.s; this.mf = new Uint16Array(HUMAN.b.slice(Q.f, Q.f + Q.nf * 2)); this.md0 = new Float32Array(n * 3);
    const b = h.meshes.find(m => m.n === 'body'), dv = new DataView(HUMAN.b, b.v, b.nv * 32); for (let i = 0; i < b.nv; i++) { const q = dv.getUint16(i * 32 + 28, true); if (q) for (let k = 0; k < 3; k++) this.md0[(q - 1) * 3 + k] = dv.getInt16(i * 32 + k * 2, true) / 16383 * h.scale; if (q) for (let k = 0; k < 3; k++) (this.hn ||= new Float32Array(n * 3))[(q - 1) * 3 + k] = dv.getInt8(i * 32 + 8 + k) / 127; }
    /* رؤوس درزات الخامة متطابقة المكان: تُجمع لتبقى الإضاءة ناعمة */
    const key = new Map(); this.mw = new Uint16Array(n); for (let i = 0; i < n; i++) { const s = [0, 1, 2].map(k => Math.round(this.md0[i * 3 + k] * 8000)).join(); if (!key.has(s)) key.set(s, i); this.mw[i] = key.get(s); }
    this.mdata = new Float32Array(n * (N * 2 + NEX) * 4); this.mt = new THREE.DataTexture(this.mdata, n, N * 2 + NEX, THREE.RGBAFormat, THREE.FloatType);
    for (let e = 0; e < NEX; e++) for (let i = 0; i < n; i++) for (let k = 0; k < 3; k++) this.mdata[((N * 2 + e) * n + i) * 4 + k] = d[(i * Q.t.length + e) * 3 + k] / 127 * Q.s[e];
  }
  identity(i, id, base) {
    if (!base && !this.an0) this.identity(0, new Array(AXES).fill(0), true);
    const n = this.nm, T = this.ms.length, d = this.md, M = this.mdata, P = this.mp ||= new Float32Array(n * 3), A = this.mn ||= new Float32Array(n * 3), F = this.mf, W = this.mw, w = id.map((v, a) => v * this.ms[NEX + a] / 127); A.fill(0);
    for (let v = 0; v < n; v++) for (let k = 0; k < 3; k++) { let x = 0; for (let a = 0; a < w.length; a++) x += d[(v * T + NEX + a) * 3 + k] * w[a]; M[(i * n + v) * 4 + k] = x; P[v * 3 + k] = this.md0[v * 3 + k] + x; }
    for (let f = 0; f < F.length; f += 3) { const a = F[f] * 3, b = F[f + 1] * 3, c = F[f + 2] * 3, ux = P[b] - P[a], uy = P[b + 1] - P[a + 1], uz = P[b + 2] - P[a + 2], vx = P[c] - P[a], vy = P[c + 1] - P[a + 1], vz = P[c + 2] - P[a + 2], x = uy * vz - uz * vy, y = uz * vx - ux * vz, z = ux * vy - uy * vx; for (const q of [F[f], F[f + 1], F[f + 2]]) { const o = W[q] * 3; A[o] += x; A[o + 1] += y; A[o + 2] += z; } }
    /* نضيف فرق الاتجاه عن الوجه الأصلي إلى اتجاهات محسوبة من مجسم أدق، فتبقى البشرة ناعمة */
    for (let v = 0; v < n; v++) { const o = W[v] * 3, l = Math.hypot(A[o], A[o + 1], A[o + 2]) || 1; if (W[v] === v) { A[o] /= l; A[o + 1] /= l; A[o + 2] /= l; } }
    if (base) { this.an0 = A.slice(); return; }
    for (let v = 0; v < n; v++) { const o = W[v] * 3, q = ((N + i) * n + v) * 4, H = this.hn; for (let k = 0; k < 3; k++) M[q + k] = H[v * 3 + k] + (A[o + k] - this.an0[o + k]) * .5; }
  }
  /* نوابض القماش وأوزان الوجه */
  extras(i, s, time) {
    const S = this.an.st[i], D = this.data, o = (i * TW + NB * 3 + 5) * 4, dt = Math.min(.05, Math.max(0, time - (S.t2 ?? time))), C = S.cl; S.t2 = time;
    const px = this.sk.P[0], hx = s.x + px[0], hz = s.z + px[2]; let vx = dt ? (hx - (S.hx ?? hx)) / dt : 0, vz = dt ? (hz - (S.hz ?? hz)) / dt : 0; S.hx = hx; S.hz = hz; if (vx * vx + vz * vz > 200) { vx = vz = 0; C.fill(0); }
    /* الهدف: خلف الحركة بقدر السرعة؛ والنابض يتأرجح عند التوقف */
    const tx = -vx * .0062, tz = -vz * .0062; for (const [k, t] of [[0, tx], [2, tz]]) { C[k + 1] += ((t - C[k]) * 150 - C[k + 1] * 9) * dt; C[k] = Math.max(-.075, Math.min(.075, C[k] + C[k + 1] * dt)); }
    const sp = Math.hypot(vx, vz), am = Math.min(1, sp / 8); C[4] += ((.004 + am * .013) - C[4]) * Math.min(1, dt * 6); C[5] = (C[5] + dt * (4 + sp * 3.2)) % 6.2832; D[o] = C[0]; D[o + 1] = C[2]; D[o + 2] = C[4]; D[o + 3] = C[5];
    const w = MOODW[s.mood | 0], f = S.fc, kk = 1 - Math.exp(-dt * 9), bt = (time * .27 + i * .377) % 1, bl = bt < .028 ? Math.sin(bt / .028 * Math.PI) : 0; for (let e = 0; e < NEX; e++) f[e] += (w[e] - f[e]) * kk; for (let e = 0; e < NEX; e++) D[o + 4 + e] = e ? f[e] : Math.max(f[0], bl);
    D[o + 10] = Math.max(-1, Math.min(1, S.look / 60)); D[o + 11] = 0;
  }
  pose(i, s, time) {
    const k = this.sc[i], y = this.an.pose(i, s, time, k), sk = this.sk, D = this.data; let o = i * TW * 4;
    for (let b = 0; b < NB; b++) { const R = mul3(_t, sk.R[b], sk.bR[b]), P = sk.P[b], j = sk.bP[b]; for (let r = 0; r < 3; r++, o += 4) { const a = R[r * 3], c = R[r * 3 + 1], d = R[r * 3 + 2]; D[o] = a * k; D[o + 1] = c * k; D[o + 2] = d * k; D[o + 3] = (P[r] - a * j[0] - c * j[1] - d * j[2]) * k + (r === 0 ? s.x : r === 1 ? y : s.z); } }
    if (i === 22 && (s.an || this.card)) this.showCard(s, y); this.hid[i] = 0; this.wx[i] = s.x; this.wz[i] = s.z; this.extras(i, s, time); this.bm.makeScale(1, 1, 1).setPosition(s.x + sk.P[2][0] * .5, .022, s.z + sk.P[2][2] * .5); this.blob.setMatrixAt(i, this.bm);
  }
  /* بطاقة الحكم في يده اليسرى */
  showCard(s, y) {
    let c = this.card; if (!c) { c = this.card = new THREE.Mesh(new THREE.PlaneGeometry(.085, .12), new THREE.MeshBasicMaterial({ side: THREE.DoubleSide })); this.g.add(c); }
    const t = s.at, two = s.mv | 0, red = two && t > 1.6; if (c.visible = s.an === AN.card && (two ? t > .4 && t < 1.2 || t > 1.7 && t < 2.95 : t > .32 && t < 2.2)) { const I = this.sk.ix, P = this.sk.P[I.handL], E = this.sk.P[I.foreL], d = [0, 1, 2].map(k => P[k] - E[k]), l = Math.hypot(...d) || 1; c.material.color.set(red ? '#d81e1e' : '#f7d417'); c.position.set(s.x + P[0] + d[0] / l * .17, y + P[1] + d[1] / l * .17 + .03, s.z + P[2] + d[2] / l * .17); c.rotation.set(0, s.rot, 0); }
  }
  hide(i) { if (i === 22 && this.card) this.card.visible = false; this.hid[i] = 1; const o = i * TW * 4; for (let b = 0; b < NB * 12; b++) this.data[o + b] = b % 12 === 7 ? -50 : 0; this.bm.makeScale(0, 0, 0); this.blob.setMatrixAt(i, this.bm); }
  ballBlob(b) { this.an.ball = b; const k = Math.max(.12, .3 - b.y * .03); this.bm.makeScale(k, 1, k).setPosition(b.x, .027, b.z); this.blob.setMatrixAt(N, this.bm); this.blob.instanceMatrix.needsUpdate = true; }
  flush() { this.bt.needsUpdate = true; }
  /* يوزع اللاعبين بعد ضبط الكاميرا: خارج الشاشة لا يُرسم، والبعيد بمجسم أخف */
  sort(cam, hpx, px) {
    const A = this.near.attributes.pid, B = this.wide.geometry.attributes.pid, v = this.v4, on = this.vis ||= new Uint8Array(N), f = Math.tan(cam.fov * .00873); let a = 0, b = 0; cam.updateMatrixWorld(); this.pm ||= new THREE.Matrix4(); this.pm.multiplyMatrices(cam.projectionMatrix, cam.matrixWorldInverse);
    for (let i = 0; i < N; i++) { const wx = this.wx[i], wz = this.wz[i]; v.set(wx, 1, wz, 1).applyMatrix4(this.pm); const w = v.w, m = 1.5 / (Math.max(.1, w) * f); on[i] = this.hid[i] ? 0 : w > -1.5 && Math.abs(v.x) < w + m * w / Math.min(1, cam.aspect) && Math.abs(v.y) < w + m * w ? 1 : 0; if (!on[i]) continue; if (.9 / (Math.max(.1, w) * f) * hpx > px) A.array[a++] = i; else B.array[b++] = i; }
    A.needsUpdate = B.needsUpdate = true; this.near.instanceCount = a; this.wide.geometry.instanceCount = b; this.wide.visible = b > 0; this.body.visible = a > 0;
    if (this.by) this.by.forEach((l, k) => { if (!k || !l.length) return; const G = this.hairM[k].geometry, q = G.attributes.pid; let n = 0; for (const i of l) if (on[i]) q.array[n++] = i; q.needsUpdate = true; G.instanceCount = n; this.hairM[k].visible = n > 0; });
  }
}
