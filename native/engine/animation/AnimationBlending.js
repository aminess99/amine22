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
/* قامة اللاعب وهو يتحرك (بالدرجات): base في الجري العادي، acc مع الانطلاق، jock في المواجهة، ball مع الكرة، k كم يُصحَّح من الزائد */
/* من خارج المباراة: حكما الراية والمصورون */ const EXTRA = 10;
const UPR = { base: 8, acc: 13, brake: 3, jock: 3, ball: 1, k: .95 };
const CLIPN = { [AN.kick]: ['pass', 'shot', 'loft', 'heel', 'outside', 'drive', 'volley', 'groll', 'gthrow', 'punt', 'toe', 'trivela', 'rabona', 'bheel', 'offshot', 'clearb'], [AN.slide]: ['slide', 'slideb', 'slides'], [AN.dive]: ['dive', 'savehi', 'savelo', 'legsave', 'star', 'tip', 'smother', 'gkup', 'tipback'], [AN.head]: ['head', 'nod', 'dhead', 'clearh', 'bike', 'duel'], [AN.party]: ['party0', 'party1', 'party2', 'party3', 'party4', 'party5', 'party6', 'party7', 'party8', 'party9', 'party10', 'party11', 'party12', 'line0', 'line1', 'line2', 'line3', 'line4', 'line5', 'line6', 'line7', 'photo'], [AN.throwin]: 'throwin', [AN.hold]: ['hold', 'scoop', 'claim', 'cradle', 'groll', 'gthrow', 'punt', 'gather'], [AN.poke]: ['poke', 'block', 'stretch'], [AN.fall]: ['fall', 'roll', 'slip', 'fallq', 'falls', 'hurt'], [AN.spin]: ['spin', 'step', 'feint', 'drag', 'double', 'spin', 'rainbow', 'fake', 'sole', 'nut', 'elast', 'cruyff', 'sombrero', 'dscis', 'stopgo'], [AN.sad]: ['sad', 'hands', 'protest', 'clap', 'hips', 'puff', 'point', 'sorry', 'socks', 'wall', 'gkwall'], [AN.cut]: 'cut', [AN.hop]: ['hop', 'walljump'], [AN.bump]: ['bump', 'chest', 'thigh', 'cushion', 'trap', 'stumble'], [AN.knee]: ['knee', 'belly'], [AN.punch]: 'punch', [AN.card]: ['card', 'card2'], [AN.sig]: ['sigfoul', 'sigpen', 'sigadv', 'siggoal', 'sigcorner', 'sigind'] };
/* الحركة الواحدة لها أشكال: نختار ما يناسب السرعة والموقف، ثم ندور بينها فلا يتكرر الشكل نفسه مرتين. الاختيار للعرض فقط: لا يغيّر المحرك ولا الشبكة */
const VARY = {
  pass: (s, S, own) => s.sp > 4.2 ? ['passb', 'pass'] : s.sp < 1.7 ? ['passc', 'pass', 'passd'] : ['pass', 'passb', 'passd'], loft: s => s.sp > 2.6 ? ['loftb', 'loft'] : ['loft'], trap: s => s.sp > 1.2 ? ['trapo', 'trapt', 'trap'] : ['trap', 'traps', 'trapt'],
  cut: (s, S, own) => { const v = Math.hypot(S.vx, S.vz), c = v > .5 && s.ws ? (S.vx * s.wx + S.vz * s.wz) / v : 0; return c < -.72 ? ['cutb'] : own ? ['cutc', 'cut'] : ['cut', 'cutd']; }, bump: () => ['bump', 'bumpb', 'bumpc'], fall: () => ['fall', 'fallb'], roll: () => ['roll', 'trip'],
}, vary = (name, i, s, S, own) => { if (!VARY[name]) { S.vb = ''; return name; } if (S.vb !== name || s.at < S.va - .02) { const L = VARY[name](s, S, own); S.vc = S.vc === undefined ? i : S.vc + 1; S.vn = L[S.vc % L.length]; S.vb = name; } S.va = s.at; return S.vn; };
/* حركات تُعكس حسب الجهة، وركلات، وسرعة التلاشي، وحركات تنتهي بخطوة على القدم الضاربة */
const MIRR = { slideb: 1, slides: 1, duel: 1, fallq: 1, falls: 1, hurt: 1, elast: 1, cruyff: 1, sombrero: 1, dscis: 1, stopgo: 1, trapo: 1, traps: 1, trapt: 1, cutb: 1, cutc: 1, cutd: 1, bumpb: 1, bumpc: 1, fallb: 1, trip: 1, block: 1, stretch: 1, bike: 1, sole: 1, nut: 1, stumble: 1, double: 1, rainbow: 1, fake: 1, thigh: 1, trap: 1, roll: 1, spin: 1, step: 1, feint: 1, drag: 1, cut: 1, bump: 1 }, SHOTS = ['shot', 'shotb', 'shotc', 'shotd', 'shote', 'shotf'], DIVES = { dive: 1, savehi: 1, savelo: 1, legsave: 1, star: 1, tip: 1, cradle: 1, smother: 1, gkup: 1, tipback: 1, gather: 1 }, KICKS = { toe: 1, trivela: 1, rabona: 1, bheel: 1, offshot: 1, clearb: 1, passb: 1, passc: 1, passd: 1, loftb: 1, volley: 1, groll: 1, gthrow: 1, punt: 1, pass: 1, heel: 1, outside: 1, drive: 1, shot: 1, shotb: 1, shotc: 1, shotd: 1, shote: 1, shotf: 1, loft: 1 }, FAST = { toe: 34, trivela: 27, rabona: 26, bheel: 30, offshot: 26, clearb: 28, elast: 26, cruyff: 26, sombrero: 28, dscis: 24, stopgo: 26, slideb: 22, slides: 22, duel: 20, hurt: 14, smother: 26, gather: 22, gkup: 24, tipback: 24, gkwall: 9, party10: 9, party11: 14, party12: 9, passb: 34, passc: 34, passd: 34, loftb: 28, trapo: 20, traps: 20, trapt: 20, cutb: 24, cutc: 24, cutd: 24, block: 30, stretch: 28, bike: 24, walljump: 26, hips: 8, puff: 8, point: 10, sorry: 9, socks: 8, wall: 8, sigfoul: 12, sigpen: 12, sigadv: 10, siggoal: 10, sigcorner: 10, sigind: 12, volley: 26, dhead: 22, nod: 18, clearh: 20, groll: 15, gthrow: 15, punt: 15, hands: 9, protest: 9, clap: 9, pass: 34, heel: 30, outside: 34, drive: 30, shot: 27, shotb: 27, shotc: 27, shotd: 27, shote: 27, shotf: 27, loft: 28, savehi: 22, savelo: 24, legsave: 30, star: 30, tip: 26, cradle: 20, pokeb: 28, poke: 28, cut: 24, feint: 22, head: 20, dive: 26 }, LAND = { toe: 1, trivela: 1, rabona: 1, bheel: 1, clearb: 1, elast: 1, cruyff: 1, sombrero: 1, dscis: 1, stopgo: 1, passb: 1, passc: 1, passd: 1, loftb: 1, cutb: 1, cutc: 1, cutd: 1, block: 1, stretch: 1, pass: 1, heel: 1, outside: 1, drive: 1, shot: 1, shotb: 1, shotc: 1, shotd: 1, shote: 1, shotf: 1, loft: 1, poke: 1, pokeb: 1, cut: 1, step: 1, feint: 1, hop: 1 };
const GKLOW = { fL: 86, kL: 112, nL: 24, bL: 16, fR: 60, kR: 118, nR: 34, bR: 22, hx: 30, sx: 34, nx: -34, aFL: 52, aFR: 52, aBL: 6, aBR: 6, eL: 12, eR: 12 }, GKUP = { fL: 5, kL: 6, nL: -26, fR: 5, kR: 8, nR: -26, hx: -2, sx: -6, nx: -26, aFL: 168, aFR: 168, aBL: 8, aBR: 8, eL: 12, eR: 12 };
const RETR = 2, PUSHCAP = [32, 45, 16], KICKCAP = [58, 66, 42], TRAPS = { trap: 1, trapo: 1, traps: 1, trapt: 1, bump: 1, bumpb: 1, bumpc: 1 }, RETZ = [0, .92, 1.6], GMAX = GAITS.length - 2, LAYD = ['sx', 'sy', 'sz', 'nx', 'ny', 'aFL', 'aFR', 'aBL', 'aBR', 'aTL', 'aTR', 'eL', 'eR'].map(k => DI[k]), GRDD = ['sx', 'nx', 'aFL', 'aFR', 'eL', 'eR'].map(k => DI[k]);
class Animator {
  constructor(h) {
    this.sk = new Skeleton(h); const mv = this.mv = h.moves || null; this.g = bakeGaits(48, mv); this.act = buildActs(mv); const n = 48, buf = new Array(ND);
    this.g.forEach((c, i) => { const g = GAITS[i], m = mv && i < 3 && mv[MVG[i]]; this.plant(c, m ? { ...g, len: m.len, con: m.con } : g, n); });
    /* فروق الجسم المقيسة من التسجيلات: الكبح والانطلاق والانعطاف (يساراً ويميناً) والمواجهة */
    this.bg = this.burst(mv, n); this.bq = 0; this.lay = mv && { brake: mv.brake.T[0], start: mv.start.T[0], turnL: mv.turn.T[0], turnR: mirrorPose(mv.turn.T[0]), guard: mv.guard.T[0], drib: mv.drib && mv.drib.T[0] };
    this.st = Array.from({ length: N + EXTRA }, () => ({ t: -9, ph: 0, sp: 0, vx: 0, vz: 0, ax: 0, az: 0, yaw: 0, key: '', off: new Float64Array(ND), y: .9, fy: 0, look: 0, src: new Float64Array(ND), sv: new Float64Array(ND), ov: new Float64Array(ND), ld: new Float64Array(ND), lq: 0, fc: new Float32Array(8), cl: new Float64Array(6), ex: 0, exo: 0, exv: 0, dr: 0, ask: 0, w: 1, yr: 0, mir: 0, x: 0, z: 0 })); this.a = new Float64Array(ND); this.b = buf; this.ball = null; this.own = -1;
    /* Motion matching: hot = من يستعمله الآن (الأقرب إلى الكرة والكاميرا)، lock = تثبيت القدم */
    this.mm = h.motion || null; this.lock = true; this.hot = new Uint8Array(N + EXTRA).fill(1); this.q = new Float64Array(MMF); this.tv = [0, 0]; this.st.forEach(S => Object.assign(S, { mf: -1, mm: 0, mt: 0, mc: 0, tf: new Float64Array(6), tv: new Float64Array(6), tl: new Float64Array(6), lk: [{ on: 0, x: 0, z: 0, ox: 0, oz: 0 }, { on: 0, x: 0, z: 0, ox: 0, oz: 0 }] }));
    const feet = (p, y) => { const lo = this.sk.solve(p, 0), I = this.sk.ix, P = this.sk.P; return ['toeL', 'toeR'].flatMap(k => [P[I[k]][0], P[I[k]][1] + (y ?? -lo), P[I[k]][2]]); }; this.gf = this.g.map(c => c.map((p, i) => feet(p, c.y[i]))); this.idf = feet(this.act.idle.at(0, buf));
  }
  /* كلفة البقاء على دورة الجري المستقيمة، وأنسب طور لها */
  gaitCost(S, q, v, leg, back, own) {
    const c0 = (a, b, d) => { const e = (a - b) * MMW[d]; return e * e; }; let c = leg * leg * 7 * Math.min(1, v) + (back ? 5 : 0), n = this.g[0].length, x = S.vl, z = S.vf; for (let k = 0; k < 3; k++) c += c0(x * MMT[k], q[14 + k * 2], 14 + k * 2) + c0(z * MMT[k], q[15 + k * 2], 15 + k * 2) + c0(0, q[20 + k * 2], 20 + k * 2) + c0(1, q[21 + k * 2], 21 + k * 2);
    if (v < .35) { let f = 0; for (let d = 0; d < 6; d++) f += c0(this.idf[d], q[d], d); for (let d = 6; d < 12; d++) f += c0(0, q[d], d); this.gph = S.ph; return c + f * .6; }
    let i = 0; while (i < GMAX && GAITS[i + 1].v < v) i++; const u = Math.max(0, Math.min(1, (v - GAITS[i].v) / (GAITS[i + 1].v - GAITS[i].v))), A = this.gf[i], B = this.gf[i + 1], fr = v / (this.g[i].len * (1 - u) + this.g[i + 1].len * u) * n / 2; let best = 1e9, at = 0;
    const one = j => { const a = (j + 1) % n, b = (j + n - 1) % n; let f = 0; for (let d = 0; d < 6 && f < best; d++) { const p = A[j][d] + (B[j][d] - A[j][d]) * u, w = (A[a][d] + (B[a][d] - A[a][d]) * u - A[b][d] - (B[b][d] - A[b][d]) * u) * fr + (d % 3 === 2 ? v : 0); f += c0(p, q[d], d) + c0(w, q[6 + d], 6 + d); } if (f < best) { best = f; at = j; } };
    if (own) one(Math.round((((S.ph % 1) + 1) % 1) * n) % n); else for (let j = 0; j < n; j += 2) one(j); this.gph = own ? S.ph : Math.floor(S.ph) + at / n; return c + best;
  }
  /* يختار بين دورة الجري واللقطات المسجلة، ويتقدم في اللقطة الحالية بسرعة تناسب سرعة اللاعب */
  match(i, s, S, dt, sp, leg, back, own, jump) {
    const M = this.mm, q = this.q; if (jump || S.cold) { S.mf = -1; S.mt = i % 7 * .02; return; } mmWish(S, s, this.ball, q); const fast = Math.max(sp, S.want), on = S.mf >= 0; let must = 0;
    if (on) { M.vel(S.mf, S.mm, this.tv); const v = Math.hypot(this.tv[0], this.tv[1]); S.mf += dt * M.fps * (v > .6 && sp > .3 ? Math.max(.75, Math.min(1.45, sp / v)) : 1); if (S.mf >= M.end[Math.floor(S.mf)] - 1 || S.mf >= S.me) { S.mf = Math.min(S.mf, S.me); must = 1; } }
    if (fast > (on ? 5.7 : 5)) { if (on) { this.toeq(S, q); this.gaitCost(S, q, sp, 0, 0, own); S.mf = -1; S.ph = this.gph; S.mc++; } S.mt = .05; return; }
    if ((S.mt -= dt) > 0 && !must) return; S.mt = .11 + i % 5 * .01; this.toeq(S, q); const g = this.gaitCost(S, q, sp, leg, back, own) * (own && !back && sp > 1.5 && Math.hypot(S.ax, S.az) < 4 ? .3 : 1), gp = this.gph; /* حامل الكرة في جري منتظم: دورة الجري، لأن خطوتها مربوطة بلمسة الكرة */ for (let d = 0; d < MMF; d++) q[d] *= MMW[d];
    const cj = on ? Math.round(S.mf) + (S.mm ? M.n : 0) : -99, cur = must ? 1e9 : on ? M.dist(cj, q) : g, j = M.find(q, cj, Math.min(cur * .72 - .25, on ? g * .8 : 1e9)); this.scan = (this.scan || 0) + 1;
    if (j >= 0) { S.mm = j >= M.n ? 1 : 0; S.mf = j % M.n; S.me = M.end[S.mf] - 1; S.mc++; } else if (on && (g < cur * 1.1 || must)) { S.mf = -1; S.ph = gp; S.mc++; }
  }
  toeq(S, q) { for (let d = 0; d < 6; d++) { q[d] = S.tf[d]; q[6 + d] = S.tv[d]; } }
  /* مكان المشطين وسرعتهما في إطار اللاعب، ثم تثبيت القدم التي تحمل الوزن */
  feet(S, s, y, scale, dt, jump, cL, cR) {
    const K = this.sk, I = K.ix, t = [I.toeL, I.toeR];
    if (this.lock) for (let k = 0; k < 2; k++) {
      const P = K.P[t[k]], L = S.lk[k], x = s.x + P[0] * scale, z = s.z + P[2] * scale; if (jump) { L.on = 0; L.ox = L.oz = 0; continue; }
      if (k ? cR : cL) { if (!L.on) { L.on = 1; L.x = x + L.ox; L.z = z + L.oz; } let a = L.x - x, b = L.z - z; const m = Math.hypot(a, b), X = .3; if (m > X) { a *= X / m; b *= X / m; L.x = x + a; L.z = z + b; } L.ox = a; L.oz = b; } else { L.on = 0; const e = Math.exp(-13 * dt); L.ox *= e; L.oz *= e; if (Math.abs(L.ox) + Math.abs(L.oz) < 5e-4) L.ox = L.oz = 0; }
      if (Math.abs(L.ox) + Math.abs(L.oz) > .003) legIK(K, k, L.ox / scale, 0, L.oz / scale);
    }
    const c = Math.cos(S.yaw), n = Math.sin(S.yaw); for (let k = 0; k < 2; k++) { const P = K.P[t[k]], o = k * 3, wx = s.x + P[0] * scale, wz = s.z + P[2] * scale, wy = P[1] + y; S.tf[o] = P[0] * c - P[2] * n; S.tf[o + 1] = wy; S.tf[o + 2] = P[0] * n + P[2] * c; if (!jump && dt > 0) { const a = (wx - S.tl[o]) / dt, b = (wz - S.tl[o + 2]) / dt; S.tv[o] += (a * c - b * n - S.tv[o]) * .6; S.tv[o + 1] += ((wy - S.tl[o + 1]) / dt - S.tv[o + 1]) * .6; S.tv[o + 2] += (a * n + b * c - S.tv[o + 2]) * .6; } else S.tv.fill(0); S.tl[o] = wx; S.tl[o + 1] = wy; S.tl[o + 2] = wz; }
  }
  /* يثبّت القدم على العشب طوال الارتكاز: يحل الفخذ والركبة ليتحرك المشط للخلف بسرعة الجري نفسها */
  /* الاندفاع: الركض الأقصى المسجّل بانحنائه، بأطوال خطوات الجري نفسها حتى يمتزج بها دون انزلاق */
  burst(mv, n) { const B = mv && mv.burst && bakeGaits(n, mv, GAITS.map(() => 'burst')); if (B) for (let i = 2; i < GAITS.length; i++) this.plant(B[i], GAITS[i], n); return B || null; }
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
      for (let i = 0; i <= m + RETR; i++) { const u = i <= m ? i : m - i; /* قبل اللمس بلقطتين تبدأ القدم بالرجوع، فتهبط بسرعة قريبة من سرعة الأرض */
        const j = ((u - Math.round(o * n)) % n + n) % n, p = src[j].slice(), pitch = p[DI.hx] - p[F] + p[Q] - p[A], step = g.len / n; let ty, tz = zc + step * (mid - u);
        if (u < 0) { const q = d[u === -1 ? 0 : d.length - 1], z0 = zc + step * mid; p[F] += q[0]; p[Q] = Math.max(2, p[Q] + q[1]); p[A] += q[2]; K.solve(p, 0); ty = Math.max(.036 - .006 * u - Y[j], K.P[toe][1]); tz = Math.max(z0 + step * RETZ[-u], Math.min(z0 - step * 1.05 * u, K.P[toe][2])); }
        else { K.solve(p, 0); ty = .036 + Math.max(0, u < m * .3 ? Math.min(.045, K.P[toe][1] + Y[j] - .036) * (1 - u / m / .3) : 0) - Y[j]; }
        const f0 = src[j][F], k0 = src[j][Q], a0 = src[j][A], ev = () => { p[A] = p[DI.hx] - p[F] + p[Q] - pitch; K.solve(p, 0); return [K.P[toe][1] - ty, K.P[toe][2] - tz]; };
        for (let it = 0; it < 14; it++) { const e = ev(); if (Math.hypot(...e) < 4e-4) break; p[F] += .5; const a = ev(); p[F] -= .5; p[Q] += .5; const b = ev(); p[Q] -= .5; const a1 = (a[0] - e[0]) * 2, a2 = (a[1] - e[1]) * 2, b1 = (b[0] - e[0]) * 2, b2 = (b[1] - e[1]) * 2, l = 2e-7, A1 = a1 * a1 + b1 * b1 + l, A2 = a1 * a2 + b1 * b2, A3 = a2 * a2 + b2 * b2 + l, q = A1 * A3 - A2 * A2, x = (-e[0] * A3 + e[1] * A2) / q, y = (-e[1] * A1 + e[0] * A2) / q; p[F] += cl(a1 * x + a2 * y, -10, 10); p[Q] = cl(p[Q] + cl(b1 * x + b2 * y, -10, 10), 4, 95); } ev(); d.push([p[F] - f0, p[Q] - k0, p[A] - a0]);
      }
      D.push([F, Q, A, o, m, d]);
    }
    const W = Math.round(fade * n), S = x => x * x * (3 - 2 * x);
    for (const [F, Q, A, o, m, d] of D) for (let j = 0; j < n; j++) { const u = (j + Math.round(o * n)) % n; let q = [0, 0, 0]; if (u <= m) q = d[u]; else if (n - u <= RETR) q = d[m + n - u]; else if (u - m < W) { const w = S(1 - (u - m) / W); q = d[m].map(v => v * w); } else if (n - u - RETR < W) { const w = S(1 - (n - u - RETR) / W); q = d[m + RETR].map(v => v * w); } c[j][F] = src[j][F] + q[0]; c[j][Q] = Math.max(2, src[j][Q] + q[1]); c[j][A] = src[j][A] + q[2]; }
    c.len = g.len; c.con = g.con; c.y = Y;
  }
  gait(sp, ph, o) {
    const G = this.g; let i = 0; while (i < GMAX && GAITS[i + 1].v < sp) i++; const u = Math.max(0, Math.min(1, (sp - GAITS[i].v) / (GAITS[i + 1].v - GAITS[i].v))), n = 48, f = ((ph % 1) + 1) % 1 * n, a = Math.floor(f), w = f - a, A = G[i], B = G[i + 1], a1 = (a + 1) % n;
    for (let d = 0; d < ND; d++) o[d] = (A[a][d] * (1 - w) + A[a1][d] * w) * (1 - u) + (B[a][d] * (1 - w) + B[a1][d] * w) * u; const air = A.air * (1 - u) + B.air * u, X = this.bg, bq = X && i > 0 ? this.bq : 0; if (bq > .01) { const P = X[Math.max(2, i)], Q = X[i + 1], q = bq * (i === 1 ? u : 1), v = i === 1 ? 1 : u; for (let d = 0; d < ND; d++) o[d] += ((P[a][d] * (1 - w) + P[a1][d] * w) * (1 - v) + (Q[a][d] * (1 - w) + Q[a1][d] * w) * v - o[d]) * q; } o[DI.lift] = air * Math.max(0, Math.cos(12.566 * (ph - .43))); this.gy = (A.y[a] * (1 - w) + A.y[a1] * w) * (1 - u) + (B.y[a] * (1 - w) + B.y[a1] * w) * u; if (bq > .01) { const P = X[Math.max(2, i)], Q = X[i + 1], q = bq * (i === 1 ? u : 1), v = i === 1 ? 1 : u; this.gy += ((P.y[a] * (1 - w) + P.y[a1] * w) * (1 - v) + (Q.y[a] * (1 - w) + Q.y[a1] * w) * v - this.gy) * q; } return A.len * (1 - u) + B.len * u;
  }
  /* لمسة المراوغة: القدم الأقرب إلى الكرة تصل إلى ظهرها لحظة الدفع، ولا تدخل فيها */
  push(S, s, o, yaw, scale) {
    const b = this.ball, K = this.sk, sn = Math.sin(yaw), cs = Math.cos(yaw), rx = (b.x - s.x) / scale, rz = (b.z - s.z) / scale, fz = rx * sn + rz * cs, fx = rx * cs - rz * sn; if (b.y > .3 || fz < .1 || fz > 1.15 || Math.abs(fx) > .5) return;
    const gap = .11 / scale + .05, X = rx - sn * gap, Z = rz - cs * gap, past = k => { const P = K.P[k], a = P[0] - X, c = P[2] - Z, f = a * sn + c * cs; return P[1] + S.y < .3 && f < .3 && Math.abs(a * cs - c * sn) < .16 ? f : 0; };
    let L = s.tf ? s.tf < 0 : fx > 0, e = (s.ph !== undefined ? s.ph / 6.2832 : S.ph) - (L ? .92 : .42), q = 0; e -= Math.round(e); const R = s.roll; if (R) { /* لمسة لمسة: القدم تمتد قبيل اللمسة القادمة وبعد لمستها بلحظة، لا في كل خطوة */ const a = R.n - R.t, c = R.t; if (c < .09) { L = R.f < 0; q = 1 - c / .09; } else if (a < .12) q = a > -.05 ? 1 - Math.max(0, a) / .12 : 0; q *= q * (3 - 2 * q); } else if (e > -.13 && e < .11) { q = e < 0 ? 1 + e / .13 : 1 - e / .11; q *= q * (3 - 2 * q); }
    const pl = past(K.ix.toeL), pr = past(K.ix.toeR); if (q < .3 && Math.max(pl, pr) > .005) { L = pl > pr; q = 0; } q = Math.max(q, Math.min(1, (L ? pl : pr) / .04)); if (S.rc > .3) q = 0; /* لا تدخل القدم في الكرة. وتصل وتعود بنعومة، كل قدم وحدها */
    const w = 1 - Math.exp(-55 / 60 * Math.min(2, (S.dt || 1 / 60) * 60)); S.pL = (S.pL || 0) + ((L ? q : 0) - (S.pL || 0)) * w; S.pR = (S.pR || 0) + ((L ? 0 : q) - (S.pR || 0)) * w; for (const h of ['L', 'R']) if (S['p' + h] > .02) this.reach(S, o, yaw, h, X, .075 - S.y, Z, S['p' + h], PUSHCAP);
  }
  /* تصل القدم h إلى النقطة (X, Y, Z) حول اللاعب بمقدار q، وضمن مدى طبيعي للمفاصل */
  reach(S, o, yaw, h, X, Y, Z, q, cap) {
    const K = this.sk, D = [DI['f' + h], DI['k' + h], DI['b' + h]], toe = K.ix['toe' + h], p0 = D.map(d => o[d]), pt = o[DI.hx] - o[D[0]] + o[D[1]], A = DI['n' + h], a0 = o[A], err = () => { K.solve(o, yaw); const P = K.P[toe]; return [P[0] - X, P[1] - Y, P[2] - Z]; };
    for (let it = 0; it < (cap === KICKCAP ? 9 : 5); it++) {
      const r = err(); if (Math.hypot(...r) < .012) break; const J = D.map(d => { o[d] += 1; const t = err(); o[d] -= 1; return t.map((v, i) => v - r[i]); }), M = J.map((a, i) => [...J.map((c, j) => a[0] * c[0] + a[1] * c[1] + a[2] * c[2] + (i === j ? 2e-5 : 0)), -(a[0] * r[0] + a[1] * r[1] + a[2] * r[2])]);
      for (let i = 0; i < 3; i++) for (let j = 0; j < 3; j++) if (j !== i) { const f = M[j][i] / M[i][i]; for (let k = i; k < 4; k++) M[j][k] -= f * M[i][k]; } D.forEach((d, i) => { o[d] = Math.max(p0[i] - cap[i], Math.min(p0[i] + cap[i], o[d] + Math.max(-20, Math.min(20, M[i][3] / M[i][i])))); });
    }
    D.forEach((d, i) => { o[d] = p0[i] + (o[d] - p0[i]) * q; }); o[D[1]] = Math.max(2, o[D[1]]); o[A] = a0 + (o[DI.hx] - o[D[0]] + o[D[1]] - pt) * .8; K.solve(o, yaw);
  }
  /* يدا الحارس تلاقيان الكرة: يبدأ قبل وصولها، وتصل اليد لحظة التصدي. كرة أمامه باليدين معاً، وبعيدة باليد الأقرب. وحين يمسكها تبقى يداه عليها */
  gloves(S, s, o, yaw, scale, dt, name) {
    const b = this.ball, held = b && b.owner && b.owner.id === s.id && s.an === AN.hold; let q = 0, two = true, X = 0, Y = 0, Z = 0; if (!b) return; const u = held && s.mv > 3 ? s.at / HIT[s.mv + 3] : 0; const dx = b.x - s.x, dz = b.z - s.z;
    if (held) { q = s.mv === 6 ? 1 - Math.max(0, Math.min(1, (u - .5) / .12)) : 1; two = s.mv === 6 || u < .34; X = dx; Y = b.y; Z = dz; }
    else if (!b.owner && s.an !== AN.punch && (s.an === AN.dive || !name)) {
      const vx = b.vx - s.vx, vz = b.vz - s.vz, v2 = vx * vx + vz * vz, ap = -(dx * vx + dz * vz), sn = Math.sin(yaw), cs = Math.cos(yaw), vf = vx * sn + vz * cs; let t = vf < -4 ? Math.max(0, (dx * sn + dz * cs - .34) / -vf) : -1; /* تلاقيها اليدان أمام الجسم بشبر */
      if (t >= 0 && t < .3 && v2 > 40 && ap > 0) { X = dx + vx * t; Z = dz + vz * t; Y = Math.max(.12, b.y + b.vy * t - 4.9 * t * t); const l = Math.abs(X * cs - Z * sn); if (l < 1.7 && Y < 2.75) { q = 1 - t / .3; q = q * q * (3 - 2 * q); two = l < .8 || s.an === AN.dive && l < 1.1 && !(s.mv > 2); S.gx = X; S.gy2 = Y; S.gz = Z; S.g2 = two; S.gh = .09; S.gm = 1; } }
      else if (S.gm && (S.gh -= dt) > 0) { X = S.gx; Y = S.gy2; Z = S.gz; two = S.g2; q = S.gh / .09; } else S.gm = 0;
    }
    S.gq = (S.gq || 0) + (q - (S.gq || 0)) * (1 - Math.exp(-dt * (q > (S.gq || 0) ? held ? 12 : 60 : 14))); if (S.gq < .02) { S.gc = 0; return; } if (q) { S.gX = X; S.gY = Y; S.gZ = Z; S.gT = two; }
    const cs = Math.cos(yaw), sn = Math.sin(yaw), K = this.sk, l = (S.gX * cs - S.gZ * sn) / scale, f = Math.max(.12, (S.gX * sn + S.gZ * cs) / scale), y = S.gY / scale - S.y;
    const one = l > 0 ? 'L' : 'R'; for (const h of S.gT ? ['L', 'R'] : [one]) { const g = h === 'L' ? 1 : -1, a = l + (S.gT ? g * .115 : 0), F = f - .05; this.armTo(o, yaw, h, a * cs + F * sn, y - (S.gY > 1.5 ? .07 : S.gY < .5 ? -.05 : .02), -a * sn + F * cs, S.gq); }
  }
  /* رمية التماس: الكفّان على جانبي الكرة طوال الرفع والرمي */
  grip(s, o, yaw, py, scale) { const b = this.ball, cs = Math.cos(yaw), sn = Math.sin(yaw), dx = (b.x - s.x) / scale, dz = (b.z - s.z) / scale, y = b.y / scale - py; if (Math.hypot(dx, dz) > .8) return; for (const h of ['L', 'R']) { const g = h === 'L' ? .115 : -.115; this.armTo(o, yaw, h, dx + g * cs - .03 * sn, y - .03, dz - g * sn - .03 * cs, 1); } }
  /* تصل اليد h إلى النقطة (X, Y, Z) حول الحوض بمقدار q */
  armTo(o, yaw, h, X, Y, Z, q) {
    const K = this.sk, D = [DI['aF' + h], DI['aB' + h], DI['e' + h]], lo = [-45, -25, 3], hi = [185, 135, 140], w = K.ix['hand' + h], p0 = D.map(d => o[d]), err = () => { K.solve(o, yaw); const P = K.P[w]; return [P[0] - X, P[1] - Y, P[2] - Z]; }; let best = 9, bp = p0;
    for (let it = 0; it < 7; it++) {
      const r = err(), e = Math.hypot(...r); if (e < best) { best = e; bp = D.map(d => o[d]); } if (e < .02) break; const J = D.map(d => { o[d] += 1; const t = err(); o[d] -= 1; return t.map((v, i) => v - r[i]); }), M = J.map((a, i) => [...J.map((c, j) => a[0] * c[0] + a[1] * c[1] + a[2] * c[2] + (i === j ? 6e-6 : 0)), -(a[0] * r[0] + a[1] * r[1] + a[2] * r[2])]);
      for (let i = 0; i < 3; i++) for (let j = 0; j < 3; j++) if (j !== i) { const f = M[j][i] / M[i][i]; for (let k = i; k < 4; k++) M[j][k] -= f * M[i][k]; } D.forEach((d, i) => { o[d] = Math.max(lo[i], Math.min(hi[i], o[d] + Math.max(-40, Math.min(40, M[i][3] / M[i][i])))); });
    }
    const r = err(); if (Math.hypot(...r) < best) bp = D.map(d => o[d]); D.forEach((d, i) => { o[d] = p0[i] + (bp[i] - p0[i]) * q; }); K.solve(o, yaw);
  }
  /* الركلة والاستلام: القدم تلاقي الكرة نفسها. في الركلة لحظة خروجها، وفي الاستلام عند نقطة اللقاء المتوقعة قبل وصولها */
  meet(S, s, o, yaw, scale, dt, name, own) {
    const b = this.ball, K = this.sk; S.rh = ''; if (!b) return; const k = r => 1 - Math.exp(-dt * r), dx = b.x - s.x, dz = b.z - s.z, d = Math.hypot(dx, dz);
    if (s.an === AN.kick && name && s.i !== undefined) { if (S.kn !== name || s.at < (S.kl || 0) - .02) S.ks = s.at - .02; S.kn = name; S.kl = s.at; let e = s.at - HIT[s.mv | 0]; if (e < -.001 || own) S.kr = Math.max(0, e); e = own ? Math.min(0, e) : e - (S.kr || 0); if (e < -.001 || own) { if (d < 1.5 && b.y < (s.mv === 6 ? 1.45 : 1.2)) { S.kx = dx; S.ky = b.y; S.kz = dz; S.kt = 1; } else if (e < -.001) S.kt = 0; } if (S.kt && e > -.14 && e < .12) { /* تتجه إلى الكرة بعد أن تبلغ أقصى رجوعها، ولا تبدأ فجأة */ let q = e < -.02 ? 1 + (e + .02) / .085 : e < .045 ? 1 : 1 - (e - .045) / .075; q = s01(q) * s01((s.at - (S.ks || 0)) / .05); const h = s.side < 0 ? 'L' : 'R', g = s.mv === 3 || s.mv === 13 ? -.13 : .16; S.rh = q > .2 ? h : ''; S.rc = 0; this.reach(S, o, yaw, h, S.kx / scale - Math.sin(yaw) * g, Math.max(.05, S.ky - .03) - S.y, S.kz / scale - Math.cos(yaw) * g, q, KICKCAP); } return; } S.kt = 0; S.kn = '';
    /* الاستلام: أين ستكون الكرة عند أقرب نقطة مني خلال ربع ثانية؟ */
    let q = 0, X = dx, Z = dz; if (!b.owner && !(s.cd > 0) && !s.dive && !(s.stun > 0) && b.y < .85 && (!name || TRAPS[name]) && d < 5) { const vx = b.vx - s.vx, vz = b.vz - s.vz, v2 = vx * vx + vz * vz, ap = -(dx * vx + dz * vz); if (ap > 0 && v2 > .5) { const t0 = ap / v2, m = Math.hypot(dx + vx * t0, dz + vz * t0), t = Math.max(0, t0 - Math.sqrt(Math.max(0, .3 - m * m) / v2)); if (t < .26 && m < .95) { X = dx + vx * t; Z = dz + vz * t; q = 1 - t / .26; } } if (v2 < 16 && d < .95 && dx * Math.sin(yaw) + dz * Math.cos(yaw) > -.2) { const u = Math.min(1, (.95 - d) / .22); if (u > q) { q = u; X = dx; Z = dz; } } }
    else if (own && S.rc > .05 && S.rt < .16 && d < 1.2) q = 1;
    S.rt = own ? (S.rt || 0) + dt : 0; S.rc = (S.rc || 0) + (q - (S.rc || 0)) * k(q > (S.rc || 0) ? 26 : 9); if (S.rc < .02) { S.rf = 0; return; } if (q) { S.rx = X; S.rz = Z; S.ry = b.y; }
    if (!S.rf) { const l = Math.cos(yaw) * X - Math.sin(yaw) * Z; S.rf = Math.abs(l) > .12 ? (l > 0 ? -1 : 1) : s.foot || 1; } const h = S.rf < 0 ? 'L' : 'R', l = Math.hypot(S.rx, S.rz) || 1, g = .15; S.rh = S.rc > .25 ? h : ''; this.reach(S, o, yaw, h, S.rx / scale - S.rx / l * g, Math.max(.06, Math.min(.6, S.ry - .03)) - S.y, S.rz / scale - S.rz / l * g, S.rc, KICKCAP);
  }
  /* يعيد {y ارتفاع الحوض} ويملأ sk */
  pose(i, s, time, scale) {
    const S = this.st[i], dt = Math.max(0, time - S.t), dx = s.x - S.x, dz = s.z - S.z, o = this.a, jump = dt <= 0 || dt > .2 || dx * dx + dz * dz > 6; if (dt > 0) S.dt = dt; const k = r => jump ? 1 : 1 - Math.exp(-dt * r);
    if (dt === 0 && time === S.t) { /* نفس اللحظة */ } else {
      const vx = jump ? Math.sin(s.rot) * s.sp : dx / dt, vz = jump ? Math.cos(s.rot) * s.sp : dz / dt, ox = S.vx, oz = S.vz; S.vx += (vx - S.vx) * k(12); S.vz += (vz - S.vz) * k(12);
      if (!jump) { S.ax += ((S.vx - ox) / dt - S.ax) * k(7); S.az += ((S.vz - oz) / dt - S.az) * k(7); } else S.ax = S.az = 0;
      let dy = s.rot - S.yaw; dy = Math.atan2(Math.sin(dy), Math.cos(dy)); if (jump) { S.yaw = s.rot; S.yr = 0; } else { /* دوران الجسم نابض مخمّد: يبدأ وينتهي بنعومة */ const w = s.an === AN.kick ? 27 : 17, x0 = -dy, j = S.yr + x0 * w, e = Math.exp(-w * dt), y1 = e * (x0 + j * dt); S.yr = e * (S.yr - j * w * dt); S.yaw += y1 - x0; }
    }
    const c = Math.cos(S.yaw), n = Math.sin(S.yaw), vf = S.vx * n + S.vz * c, vl = S.vx * c - S.vz * n, af = S.ax * n + S.az * c, al = S.ax * c - S.az * n, sp = Math.hypot(vf, vl), back = S.back = jump ? vf < -.3 : S.back ? vf < -.12 * Math.abs(vl) - .05 && sp > .2 : vf < -.62 * Math.abs(vl) - .3; S.bk = jump ? +back : (S.bk || 0) + (back - (S.bk || 0)) * k(7); S.vf = vf; S.vl = vl;
    /* الأرجل تتجه مع الحركة والجذع يبقى باتجاه النظر */
    let leg = sp > .35 ? Math.atan2(back ? -vl : vl, Math.abs(vf)) : 0; leg = Math.max(-1.15, Math.min(1.15, leg)) * Math.min(1, sp / 1.2); const use = this.mm && this.hot[i]; if (!use) { if (S.mf >= 0) { S.mf = -1; S.mc++; } S.cold = 1; } const leg0 = leg; if (use && S.mf >= 0 && !s.an) { this.mm.vel(S.mf, S.mm, this.tv); const v = Math.hypot(this.tv[0], this.tv[1]); let a = v > .5 && sp > .5 ? Math.atan2(vl, vf) - Math.atan2(this.tv[0], this.tv[1]) : 0; a = Math.atan2(Math.sin(a), Math.cos(a)); leg = Math.max(-.7, Math.min(.7, Math.abs(a) > 1.6 ? 0 : a)); } S.fy += (leg - S.fy) * k(Math.abs(leg - S.fy) > 1 ? 5 : 9);
    const { an, at } = s, mv = s.mv | 0; let name = CLIPN[an] || '', extra = 0;
    if (Array.isArray(name)) name = name[mv] || name[0]; if (name === 'shot') name = SHOTS[(i * 5 + (i > 10)) % 6]; if (name === 'poke' && i % 2) name = 'pokeb'; name = vary(name, i, s, S, this.own === i); if (an === AN.throwin && at > 89) name = at < 97.9 ? 'throwup' : 'throwgo'; if (an === AN.party && !mv && sp > 1.5) name = 'party' + (1 + i % 2);
    if (!name && LAND[S.key] && !jump) S.ph = Math.floor(S.ph) + (S.mir ? 0 : .5) + .02;
    if (use && name) { S.mf = -1; S.mt = 0; }
    /* من يقف ويلتف يحرّك قدميه؛ وحامل الكرة تتطابق خطوته مع لمسة الكرة */
    const own = this.own === i && s.an !== AN.hold; if (use && !name && dt > 0) this.match(i, s, S, dt, sp, leg0, back, own, jump); const rec = use && !name && S.mf >= 0, bu = S.bu = jump || back || name ? 0 : (S.bu || 0) + (Math.max(0, Math.min(1, (af - 1.4) / 3)) - (S.bu || 0)) * k(7), stepIn = Math.min(1.1, Math.abs(S.yr) * .3) * Math.max(0, Math.min(1, 1.6 - sp * 1.25)), gs = Math.max(sp, stepIn), len = (this.bq = rec ? 0 : bu, this.gait(Math.max(gs, .9), S.ph, o)) * scale; if (!jump) S.ph += (back ? -1 : 1) * gs * dt / len / Math.max(.55, Math.min(1, (gs - .25) / .9));
    if (own && s.ph !== undefined && !back) { let e = s.ph / 6.2832 - S.ph; e -= Math.round(e); S.ph += e * (jump ? 1 : k(6)); }
    const jk = s.look && sp < 5 ? 1 : 0; S.jk = (S.jk || 0) + (jk - (S.jk || 0)) * k(6);
    const idle = this.act[i === 0 || i === 11 ? 'gk' : 'idle'], w0 = 1 - Math.max(0, Math.min(1, (gs - .25) / .9)), w = S.w = jump ? w0 : S.w + (w0 - S.w) * k(w0 > S.w ? 7 : 12); if (w > .002) { idle.at(time * .9 + i * 1.7, this.b); const q = w * w * (3 - 2 * w), bl = this.ball, rd = this.act.ready && bl && i !== 0 && i !== 11 && i < 22 && !name && Math.hypot(bl.x - s.x, bl.z - s.z) < 20 ? 1 : 0; S.rd = jump ? rd : (S.rd || 0) + (rd - (S.rd || 0)) * k(2.2);
      for (let d = 0; d < ND; d++) o[d] += (this.b[d] - o[d]) * q; if (S.rd > .01) { this.act.ready.at(time + i * 1.3, this.b); const r = q * S.rd * (.45 + .4 * (i * 7 % 5) / 4); for (let d = 0; d < ND; d++) o[d] += (this.b[d] - o[d]) * r; }
      if (this.lay && this.act.def && S.jk > .01) { this.act.def.at(time + i * .9, this.b); const r = q * S.jk; for (let d = 0; d < ND; d++) o[d] += (this.b[d] - o[d]) * r; } }
    if (rec) this.mm.pose(S.mf, S.mm, o);
    /* الميل مع التسارع والانعطاف */
    const cl = (v, m) => Math.max(-m, Math.min(m, v)), u01 = v => Math.max(0, Math.min(1, v)), mg = rec ? 0 : 1 - w, Y = this.lay; o[DI.hz] -= rec ? cl(al * .7, 6) : cl(al * 2.1, 15) * mg;
    if (Y) { const add = (l, q) => { if (q > .004) for (const d of LAYD) o[d] += l[d] * q; }, fw = mg * (1 - S.bk), st = u01((af - 1) / 6) * fw * (this.bg ? 1 - bu * u01((sp - 3.6) / 1.3) : 1), bk = u01((-af - 1.5) / 6) * fw, tn = u01((Math.abs(al) - 1) / 6) * fw, h = Y.start[DI.hx] * st + Y.brake[DI.hx] * bk; add(Y.start, st); add(Y.brake, bk); add(al > 0 ? Y.turnL : Y.turnR, tn * .8); o[DI.hx] += h; o[DI.fL] += h; o[DI.fR] += h; }
    else { o[DI.hx] += cl(af * 1.5, 11) * mg * (1 - .5 * S.bk); o[DI.fL] += cl(af * 1.5, 11) * mg; o[DI.fR] += cl(af * 1.5, 11) * mg; o[DI.sz] += cl(al * .7, 5) * mg; } o[DI.hx] -= 7 * mg * S.bk;
    /* الكبح: الجسم للخلف والركبتان أعمق. المدافع المواجه: وقفة منخفضة وذراعان مفتوحتان */
    const br = Math.max(0, Math.min(1, (-af - 5) / 9)) * mg; const j = S.jk * (1 - br) * (Y && this.act.def ? mg : 1) * (rec ? .2 : 1);
    o[DI.kL] += 14 * br + 13 * j; o[DI.kR] += 14 * br + 13 * j; o[DI.fL] += 9 * br + 11 * j; o[DI.fR] += 9 * br + 11 * j; o[DI.hx] += 6 * j; o[DI.sx] += 5 * j; o[DI.aBL] += 16 * j + 14 * br; o[DI.aBR] += 16 * j + 14 * br; if (Y && j > .01) for (const d of GRDD) o[d] += Y.guard[d] * .5 * j;
    /* المراوغة: ينحني قليلاً فوق الكرة، ذراعاه للتوازن، واليمنى تدفعها عند كل خطوة */
    S.dr += ((own && !name ? 1 : 0) - S.dr) * k(7); if (S.dr > .01) { const q = S.dr * (rec ? .6 : mg), u = (((S.ph - .3) % 1) + 1) % 1, t = Y ? 0 : u < .24 ? Math.sin(u / .24 * Math.PI) : 0; if (Y && Y.drib) { for (const d of LAYD) o[d] += Y.drib[d] * q * .8; } else { o[DI.sx] += 6 * q; o[DI.hx] += 3 * q; o[DI.nx] += 9 * q; o[DI.aBL] += 13 * q; o[DI.aBR] += 13 * q; } o[DI.fR] += 9 * t * q; o[DI.kR] -= 10 * t * q; o[DI.nR] -= 14 * t * q; o[DI.tR] -= 8 * t * q; if (!Y) o[DI.kL] += 5 * q; }
    /* جري سريع بالكرة: الجذع يرتفع والرأس يصعد ثم ينزل إلى الكرة، والذراعان أوسع وأقوى، والقدم التي تدفع تلتف إلى الداخل */
    S.sd = (S.sd || 0) + ((own && !name && !back ? u01((sp - 5.4) / 1.6) : 0) - (S.sd || 0)) * k(6); if (S.sd > .01) { const q = S.sd, c = Math.sin(S.ph * 6.2832), g = Math.sin(time * 2.3 + i); o[DI.hx] += 3 * q; o[DI.sx] -= 7 * q; o[DI.nx] += (g > 0 ? -10 : 4) * Math.min(1, Math.abs(g) * 3) * q; o[DI.sy] += 5 * c * q; o[DI.aBL] += 9 * q; o[DI.aBR] += 9 * q; o[DI.aFL] += 9 * c * q; o[DI.aFR] -= 9 * c * q; const F = s.tf === undefined ? 0 : s.tf < 0 ? -1 : 1, t = F ? Math.max(0, Math.sin((S.ph - (F < 0 ? .8 : .3)) * 6.2832)) : 0; if (t) { const h = F < 0 ? 'L' : 'R'; o[DI['t' + h]] -= 16 * t * q; o[DI['n' + h]] -= 8 * t * q; } }
    /* كتف بكتف: الجذع يميل نحو الخصم والذراع القريبة مرفوعة تزاحمه */
    S.ln = (S.ln || 0) + ((name ? 0 : s.lean || 0) - (S.ln || 0)) * k(9); if (Math.abs(S.ln) > .02) { const q = Math.abs(S.ln), h = S.ln > 0 ? 'L' : 'R', g = S.ln > 0 ? 1 : -1; const wb = Math.sin(time * 11 + i) * 2.5, x = S.ln > 0 ? 'R' : 'L'; o[DI.hz] += g * (10 + wb) * q; o[DI.sz] += g * (10 + wb) * q; o[DI.sx] += 3 * q; o[DI['b' + x]] += 13 * q; o[DI['k' + x]] += 6 * q; o[DI['k' + h]] += 8 * q; o[DI['f' + h]] += 5 * q; for (const [d, v] of i % 2 ? [['aB' + h, 66], ['aF' + h, 34], ['e' + h, 16]] : [['aB' + h, 48], ['aF' + h, 14], ['e' + h, 72]]) o[DI[d]] += (v - o[DI[d]]) * q * .8; } /* نصفهم بالساعد ونصفهم يدفع بيده */
    /* يحمي الكرة بظهره: وقفة أوسع وأخفض، وذراعه تتحسس الخصم خلفه */
    S.pul = (S.pul || 0) + ((name || own ? 0 : s.gd || 0) - (S.pul || 0)) * k(13); if (Math.abs(S.pul) > .02) { /* يشد قميص من أمامه: ذراعه ممدودة وجذعه إلى الخلف */ const q = Math.abs(S.pul), h = S.pul > 0 ? 'L' : 'R'; o[DI.hx] -= 5 * q; o[DI.sx] -= 6 * q; o[DI.sy] += (h === 'L' ? -16 : 16) * q; for (const [d, v] of [['aF' + h, 78], ['aB' + h, 12], ['aT' + h, 0], ['e' + h, 14]]) o[DI[d]] += (v - o[DI[d]]) * q; }
    S.shd = (S.shd || 0) + ((name || !own ? 0 : s.gd || 0) - (S.shd || 0)) * k(8); if (Math.abs(S.shd) > .02) { const q = Math.abs(S.shd), h = S.shd > 0 ? 'L' : 'R', f = h === 'L' ? 'R' : 'L'; const g = S.shd > 0 ? 1 : -1, lo = 1 - u01((sp - 1.5) / 2.5), ps = Math.sin(time * 7 + i) * 2.5 * lo; o[DI.hx] += 9 * q * lo; o[DI.sx] += 10 * q * lo; o[DI.hz] += g * (7 * lo + ps) * q; o[DI.sz] += g * (4 + ps) * q; o[DI.sy] += g * 16 * q; o[DI.ny] += g * 20 * q * lo; for (const e of ['L', 'R']) { o[DI['k' + e]] += (10 + 18 * lo) * q; o[DI['f' + e]] += (7 + 13 * lo) * q; o[DI['b' + e]] += (4 + 10 * lo) * q; } for (const [d, v] of [['aB' + h, 80], ['aF' + h, -46], ['e' + h, 22], ['aB' + f, 46], ['aF' + f, 12], ['e' + f, 60]]) o[DI[d]] += (v - o[DI[d]]) * q; }
    /* الحارس قبل التسديدة: يتجمع على قدميه ويفتح ذراعيه */
    if (s.i === 0) { let inc = 0; { const b = this.ball; if (b && !b.owner && !name) { const sn = Math.sin(S.yaw), cs = Math.cos(S.yaw), v = b.vx * sn + b.vz * cs, d = (b.x - s.x) * sn + (b.z - s.z) * cs; if (v < -9 && d > 0 && d < -v * .9) inc = 1; } } S.gs = (S.gs || 0) + ((s.call > 0 && !name || inc ? 1 : 0) - (S.gs || 0)) * k(16); if (S.gs > .01) { const q = S.gs; o[DI.hx] += 9 * q; for (const e of ['L', 'R']) { o[DI['k' + e]] += 36 * q; o[DI['f' + e]] += 25 * q; o[DI['n' + e]] += 8 * q; o[DI['b' + e]] += 6 * q; for (const [d, v] of [['aB' + e, 46], ['aF' + e, 26], ['e' + e, 42]]) o[DI[d]] += (v - o[DI[d]]) * q; } } }
    /* العرج: وقفة قصيرة على الساق المصابة والجذع يميل عنها، وفي الوقوف ينحني ويده على فخذه */
    S.lm = (S.lm || 0) + (((s.hurt && !name ? s.hurt > 1 ? 1 : .45 : 0)) - (S.lm || 0)) * k(4); if (S.lm > .01) {
      const L = i % 2, h = L ? 'L' : 'R', g = L ? 1 : -1, q = S.lm, mv = u01(sp / 1.2), c = .5 + .5 * Math.cos((S.ph - (L ? .16 : .66)) * 6.2832), z = q * mv, r = q * (1 - mv) * (s.hurt > 1 ? 1 : 0);
      o[DI.sz] += g * 9 * c * z; o[DI['k' + h]] += 7 * z * c; o[DI['f' + h]] *= 1 - .22 * z; o[DI.hx] += 5 * z; o[DI.sx] += 4 * z; o[DI['aB' + h]] += 10 * z;
      if (r > .01) { o[DI.sx] += 24 * r; o[DI.hx] += 14 * r; o[DI.fL] += 14 * r; o[DI.fR] += 14 * r; o[DI.nx] += 12 * r; o[DI['k' + h]] += 12 * r; o[DI['f' + h]] += 8 * r; for (const [d, v] of [['aF' + h, 46], ['aB' + h, 6], ['e' + h, 22], ['aF' + (L ? 'R' : 'L'), 40], ['e' + (L ? 'R' : 'L'), 26]]) o[DI[d]] += (v - o[DI[d]]) * r; }
    }
    /* يرفع ذراعه طالباً الكرة */
    S.ask += ((s.call > 0 && s.i !== 0 && !name ? 1 : 0) - S.ask) * k(8); if (S.ask > .01) { const q = S.ask, R = i % 2 ? 'R' : 'L', wv = Math.sin(time * 9 + i) * 9; for (const [d, v] of [['aF' + R, 122 + wv], ['aB' + R, 26], ['e' + R, 16], ['aT' + R, 0]]) o[DI[d]] += (v - o[DI[d]]) * q; }
    let mir = 0, ty = 0;
    if (name) {
      const A = this.act[name], tt = name === 'throwin' ? time : name === 'throwup' ? at - 90 : name === 'throwgo' ? at - 98 : A.cap && an === AN.party && !A.loop ? at * (.88 + i * 7 % 5 * .05) : A.loop ? at + i * .13 : at; A.at(tt, this.b); let q = this.b; mir = MIRR[name] ? s.side < 0 : DIVES[name] ? s.side > 0 : KICKS[name] ? s.side < 0 : name === 'slide' ? i % 3 === 1 : 0; if (mir) q = mirrorPose(q); if (name === 'dive') { const y = s.dy || 1; q[DI.lift] *= Math.max(.12, Math.min(1.35, y / 1.15)); /* كرة عالية: الجسم مائل إلى أعلى، ثم يستلقي عند الهبوط */ const up = Math.max(0, Math.min(1, (y - 1) / 1.05)) * Math.max(0, Math.min(1, (.72 - at) / .24)); if (up) { q[DI.hz] *= 1 - .5 * up; q[DI.sz] *= 1 - up; q[DI.aBL] += (6 - q[DI.aBL]) * up; q[DI.aBR] += (6 - q[DI.aBR]) * up; } } S.mir = mir;
      if (A.used) { for (const d of A.used) o[d] = q[d]; } else for (let d = 0; d < ND; d++) o[d] = q[d];
      const turn = name === 'spin' ? [0, .5] : name === 'party4' ? [.28, .56] : null; if (turn) { const u = Math.max(0, Math.min(1, (at - turn[0]) / turn[1])); extra = (name === 'spin' ? s.side : i % 2 ? 1 : -1) * u * u * (3 - 2 * u) * 6.2832; } if (name === 'party11') q[DI.lift] *= 1 + .5 * (i % 3); if (DIVES[name] || name.startsWith('slide') || name === 'fall' || name === 'knee') S.fy *= .8;
    }
    /* حارس واقف والتسديدة قادمة إليه: ينزل للأرضية، ويمتد للعالية، ويميل إلى جهتها */
    if (s.i === 0) { const b = this.ball; let lo = 0, up = 0, sd = 0; if (b && !name && !b.owner && use) { const sn = Math.sin(S.yaw), cs = Math.cos(S.yaw), dx = b.x - s.x, dz = b.z - s.z, vf = b.vx * sn + b.vz * cs, t = vf < -5 ? (dx * sn + dz * cs - .3) / -vf : 9; if (t > -.03 && t < .34) { const Y = Math.max(.1, b.y + b.vy * t - 4.9 * t * t), l = (dx + b.vx * t) * cs - (dz + b.vz * t) * sn, q = Math.min(1, (.34 - Math.max(0, t)) / .2); if (Math.abs(l) < 1.2) { lo = q * Math.max(0, Math.min(1, (1 - Y) / .75)); up = q * Math.max(0, Math.min(1, (Y - 1.75) / .35)); sd = q * Math.max(-1, Math.min(1, l / .7)); S.gw = .16; } } } if ((S.gw = (S.gw || 0) - dt) > 0 && !lo && !up && !sd) { lo = S.glo; up = S.gup; sd = S.gsd; }
      const r = k(30); S.glo = (S.glo || 0) + (lo - (S.glo || 0)) * (lo ? r : k(8)); S.gup = (S.gup || 0) + (up - (S.gup || 0)) * (up ? r : k(8)); S.gsd = (S.gsd || 0) + (sd - (S.gsd || 0)) * (sd ? r : k(8));
      if (S.glo > .01) for (const d in GKLOW) o[DI[d]] += (GKLOW[d] - o[DI[d]]) * S.glo; if (S.gup > .01) for (const d in GKUP) o[DI[d]] += (GKUP[d] - o[DI[d]]) * S.gup; if (Math.abs(S.gsd) > .01) { o[DI.hz] += S.gsd * 14; o[DI.sz] += S.gsd * 10; o[DI[S.gsd > 0 ? 'bL' : 'bR']] += Math.abs(S.gsd) * 16; } }
    /* لا أحد يقف كالتمثال: التنفس ونقل الوزن وحركات صغيرة */
    { const bl = this.ball, sd = an === AN.sad && mv !== 9 && mv !== 10, tg = sd ? 1 : name || s.i === 0 && (S.gs || 0) > .1 ? 0 : w * w * (3 - 2 * w) * (1 - .6 * S.jk); S.al = jump ? tg : (S.al || 0) + (tg - (S.al || 0)) * k(5); if (S.al > .02) alive(o, time, i, S.al, bl && i < 22 && !sd && Math.hypot(bl.x - s.x, bl.z - s.z) < 13 ? 1 : 0, sd ? 1 : 0); }
    /* النظر إلى الكرة */
    const free = !name || name === 'hold' || an === AN.sad; if (this.ball && free) { let a = Math.atan2(this.ball.x - s.x, this.ball.z - s.z) - S.yaw; a = Math.atan2(Math.sin(a), Math.cos(a)); ty = Math.abs(a) > 2.3 ? 0 : cl(a / RAD, 62); } S.look += (ty - S.look) * k(6); o[DI.ny] += S.look * .72; o[DI.sy] += S.look * .28;
    /* قامة الجري: مجموع ميل الحوض والجذع إلى الأمام له حد طبيعي، يزيد مع التسارع والكبح فقط. الزائد يُرفع من الصدر أولاً ثم من الحوض، والساقان في مكانهما، والرأس يبقى إلى الأمام */
    if (!name) { const lim = UPR.base + UPR.acc * u01((af - 1) / 6) * (1 - .6 * S.dr) + UPR.brake * u01((-af - 2) / 6) + UPR.jock * S.jk + UPR.ball * S.dr + (Math.abs(S.shd) * (1 - u01((sp - 1.5) / 2.5)) + S.lm) * 24 + (S.gs || 0) * 14, tot = o[DI.hx] + o[DI.sx], over = tot - lim; if (over > 0) { const cut = over * UPR.k, a = Math.min(cut, Math.max(0, o[DI.sx] - 1) * .75), h = cut - a; o[DI.sx] -= a; o[DI.hx] -= h; o[DI.fL] -= h; o[DI.fR] -= h; o[DI.nx] += cut * .55; } }
    /* انتقال ناعم: عند تغيّر الحركة نحفظ فرق الوضعية وفرق السرعة معاً، ثم يتلاشيان كنابض مخمّد؛ فلا قفزة ولا انكسار حتى لو تتابعت الحركات */
    const key = name || 'move' + S.mc, SP = 700; let snap = false; if (!jump && key === S.key && key === S.k2) { const lim = 34 * Math.max(1, dt * 60); for (let d = 0; d < ND; d++) if (d !== DI.lift && Math.abs(o[d] - S.src[d] - S.sv[d] * dt) > lim) snap = true; } if (jump) { S.off.fill(0); S.ov.fill(0); S.exo = S.exv = 0; }
    else if (key !== S.key || snap || name && at < S.at - .05) {
      for (let d = 0; d < ND; d++) { S.off[d] += S.src[d] + S.sv[d] * dt - o[d]; S.ov[d] = Math.max(-SP, Math.min(SP, S.ov[d] + S.sv[d])); }
      S.exo += Math.atan2(Math.sin(S.ex - extra), Math.cos(S.ex - extra));
    } S.key = key; S.at = at;
    if (!jump) { for (let d = 0; d < ND; d++) { S.sv[d] = key === S.k2 && !snap ? (o[d] - S.src[d]) / dt : 0; S.src[d] = o[d]; } } else { S.sv.fill(0); for (let d = 0; d < ND; d++) S.src[d] = o[d]; } S.k2 = key; S.ex = extra;
    const y0 = FAST[name] || (name ? 17 : 11), dc = jump ? 0 : Math.exp(-y0 * dt); for (let d = 0; d < ND; d++) { const x0 = S.off[d]; if (!x0 && !S.ov[d]) continue; const j = S.ov[d] + x0 * y0; S.off[d] = dc * (x0 + j * dt); S.ov[d] = dc * (S.ov[d] - j * y0 * dt); if (Math.abs(S.off[d]) < .02 && Math.abs(S.ov[d]) < .5) S.off[d] = S.ov[d] = 0; o[d] += S.off[d]; }
    /* الركلة: الساق ترجع كاملة قبل الكرة وتكمل بعدها. فوق المزج مباشرة فلا تتأخر، وإن قُطعت الحركة تتلاشى */
    if (an === AN.kick && name && HIT[mv] && !jump) { const e = at - HIT[mv]; if (S.k0k !== name || at < S.k0t - .02) S.k0 = Math.max(0, -e); S.k0k = name; S.k0t = at; for (let d = 0; d < ND; d++) S.ld[d] = o[d]; swing(o, mv, s.side || 1, e, S.k0 || 0); for (let d = 0; d < ND; d++) S.ld[d] = o[d] - S.ld[d]; S.lq = 1; }
    else if (an === AN.dive && name && mv < 6 && mv !== 5 && !jump) { if (S.k0k !== name || at < S.k0t - .02) { S.k0 = at; S.kd = 0; } S.kd = (S.kd || 0) + dt; S.k0k = name; S.k0t = at; for (let d = 0; d < ND; d++) S.ld[d] = o[d]; loadUp(o, S.kd || 0, S.k0 || 0, mir ? -1 : 1); for (let d = 0; d < ND; d++) S.ld[d] = o[d] - S.ld[d]; S.lq = 1; }
    else { S.k0k = ''; if (S.lq > .02 && !jump) { S.lq *= Math.exp(-16 * dt); for (let d = 0; d < ND; d++) o[d] += S.ld[d] * S.lq; } else S.lq = 0; }
    o[DI.kL] = Math.max(1, o[DI.kL]); o[DI.kR] = Math.max(1, o[DI.kR]); o[DI.eL] = Math.max(2, o[DI.eL]); o[DI.eR] = Math.max(2, o[DI.eR]); o[DI.lift] = Math.max(0, o[DI.lift]); S.exo *= Math.exp(-10 * dt); extra += S.exo;
    o[DI.hy] += S.fy / RAD; o[DI.sy] -= S.fy / RAD * .85; o[DI.ny] -= S.fy / RAD * .15;
    const lo = this.sk.solve(o, S.yaw + extra), full = rec || name && !this.act[name].used, iq = w * w * (3 - 2 * w); let y = full ? o[DI.lift] - lo : Math.max(this.gy * (1 - iq) - lo * iq - .05 * (br + j) * mg, -lo - .012);
    /* ينهض من العشب وساقاه ما زالتا مثنيتين: ارتفاعه من قدميه، لا من ارتفاع الجري */
    if (full && !jump && y < .7) S.gd = 1; else { S.gd = (S.gd || 0) * Math.exp(-5 * dt); if (jump) S.gd = 0; if (S.gd > .01) y -= Math.max(0, y + lo) * Math.min(1, S.gd * 2); } const yk = S.mc; if (jump) S.yo = 0; else if (yk !== S.yk) S.yo = (S.yo || 0) + S.yl - y; S.yk = yk; S.yl = y; S.yo = (S.yo || 0) * Math.exp(-11 * dt); y += S.yo; S.y += (y - S.y) * (jump ? 1 : k(38)); if (S.y < y - .03) S.y = y - .03;
    if (!jump && use) this.meet(S, s, o, S.yaw + extra, scale, dt, name, own); else S.rh = '';
    if (an === AN.throwin && at < 98 + CFG.rules.throw.whip && this.ball) { this.grip(s, o, S.yaw + extra, S.y, scale); S.tw = 1; } else S.tw = 0;
    if (!jump && use && s.i === 0) this.gloves(S, s, o, S.yaw + extra, scale, dt, name);
    if (!own && (S.pL || S.pR)) S.pL = S.pR = 0;
    if (own && !name && !back && !jump && sp > 1.2) this.push(S, s, o, S.yaw + extra, scale);
    if (use) { let cL = 0, cR = 0; if (rec) { cL = this.mm.con(S.mf, S.mm, 0); cR = this.mm.con(S.mf, S.mm, 1); } else if (name) { const c = this.act[name].con; if (c) { const [a, b] = mir ? [c[1], c[0]] : c, on = L => L && L.some(x => at >= x[0] && at < x[1]); cL = on(a); cR = on(b); } } else if (w > .6 && gs < .25) cL = cR = 1; else if (sp > .5) { let g = 0; while (g < GMAX && GAITS[g + 1].v < gs) g++; const u = Math.max(0, Math.min(1, (gs - GAITS[g].v) / (GAITS[g + 1].v - GAITS[g].v))), con = (this.g[g].con ?? GAITS[g].con) * (1 - u) + (this.g[g + 1].con ?? GAITS[g + 1].con) * u, p = ((S.ph % 1) + 1) % 1, r = (p + .5) % 1; cL = p > .03 && p < con - .02; cR = r > .03 && r < con - .02; } if (S.rh === 'L') cL = 0; if (S.rh === 'R') cR = 0; this.feet(S, s, S.y, scale, dt, jump || S.cold, cL, cR); S.cold = 0; }
    else if (S.lk[0].ox || S.lk[0].oz || S.lk[0].on || S.lk[1].ox || S.lk[1].oz || S.lk[1].on) this.feet(S, s, S.y, scale, dt, jump, 0, 0); /* خرج من اللقطات المسجلة: القدم المثبتة تُفلت بنعومة */
    S.t = time; S.x = s.x; S.z = s.z; return S.y * scale;
  }
}
