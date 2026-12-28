/* الهيكل العظمي ومزج الحركات: الجري تحت، والأفعال فوقه، وتثبيت القدم ونظر العينين */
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
const CLIPN = { [AN.kick]: ['pass', 'shot', 'loft'], [AN.slide]: 'slide', [AN.dive]: ['dive', 'savehi', 'savelo'], [AN.head]: 'head', [AN.party]: ['party0', 'party1', 'party2', 'party3', 'party4', 'party5'], [AN.throwin]: 'throwin', [AN.hold]: ['hold', 'scoop', 'claim'], [AN.poke]: 'poke', [AN.fall]: ['fall', 'roll', 'slip'], [AN.spin]: ['spin', 'step', 'feint', 'drag', 'double', 'spin', 'rainbow', 'fake'], [AN.sad]: 'sad', [AN.cut]: 'cut', [AN.hop]: 'hop', [AN.bump]: ['bump', 'chest', 'thigh', 'cushion', 'trap'], [AN.knee]: 'knee', [AN.punch]: 'punch', [AN.card]: ['card', 'card2'] };
/* حركات تُعكس حسب الجهة، وركلات، وسرعة التلاشي، وحركات تنتهي بخطوة على القدم الضاربة */
const MIRR = { double: 1, rainbow: 1, fake: 1, thigh: 1, trap: 1, roll: 1, spin: 1, step: 1, feint: 1, drag: 1, cut: 1, bump: 1 }, SHOTS = ['shot', 'shotb', 'shotc', 'shotd', 'shote', 'shotf'], DIVES = { dive: 1, savehi: 1, savelo: 1 }, KICKS = { pass: 1, shot: 1, shotb: 1, shotc: 1, shotd: 1, shote: 1, shotf: 1, loft: 1 }, FAST = { pass: 34, shot: 27, shotb: 27, shotc: 27, shotd: 27, shote: 27, shotf: 27, loft: 28, savehi: 22, savelo: 24, pokeb: 28, poke: 28, cut: 24, feint: 22, head: 20, dive: 26 }, LAND = { pass: 1, shot: 1, shotb: 1, shotc: 1, shotd: 1, shote: 1, shotf: 1, loft: 1, poke: 1, pokeb: 1, cut: 1, step: 1, feint: 1, hop: 1 };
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
      const A = this.act[name], tt = name === 'throwin' ? time : name === 'throwgo' ? at - 98.6 : A.cap && an === AN.party && !A.loop ? at * (.88 + i * 7 % 5 * .05) : A.loop ? at + i * .13 : at; A.at(tt, this.b); let q = this.b; mir = MIRR[name] ? s.side < 0 : DIVES[name] ? s.side > 0 : KICKS[name] ? s.side < 0 : name === 'slide' ? i % 3 === 1 : 0; if (mir) q = mirrorPose(q); if (name === 'dive') q[DI.lift] *= Math.max(.12, Math.min(1.5, (s.dy || 1) / 1.15)); S.mir = mir;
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
