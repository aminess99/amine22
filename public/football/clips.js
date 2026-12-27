/* حركات اللاعبين: منحنيات زوايا المفاصل (بالدرجات) + تثبيت القدم على الأرض.
   لا يعتمد على الرسم. كل وضعية مصفوفة أرقام مرتبة حسب DOF. */
const DOF = 'hx hy hz px pz lift sx sy sz nx ny aFL aFR aBL aBR aTL aTR eL eR wL wR fL fR bL bR tL tR kL kR nL nR oL oR'.split(' ');
/* h حوض، s جذع، n رقبة، aF/aB/aT كتف (أمام/جانب/لفّ)، e مرفق، w معصم، f/b/t فخذ (ثني/إبعاد/لفّ)، k ركبة، n كاحل، o أصابع */
const DI = {}; DOF.forEach((d, i) => { DI[d] = DI[d] ?? i; }); DI.nL = DOF.indexOf('nL'); DI.nR = DOF.indexOf('nR'); const ND = DOF.length;
const mirrorPose = p => { const o = p.slice(), sw = (a, b) => { o[DI[a]] = p[DI[b]]; o[DI[b]] = p[DI[a]]; }; for (const k of ['hy', 'hz', 'px', 'sy', 'sz', 'ny']) o[DI[k]] = -p[DI[k]]; for (const k of ['aF', 'aB', 'aT', 'e', 'w', 'f', 'b', 't', 'k', 'n', 'o']) sw(k + 'L', k + 'R'); return o; };
/* منحنى دوري ناعم (Catmull-Rom غير منتظم) من نقاط [طور%, قيمة] */
function loopCurve(pts) {
  const n = pts.length; return t => {
    t = ((t % 1) + 1) % 1 * 100; let i = 0; while (i < n && pts[i][0] <= t) i++; const g = k => { const w = Math.floor(k / n), q = pts[k - w * n]; return [q[0] + 100 * w, q[1]]; };
    const a = g(i - 2), b = g(i - 1), c = g(i), d = g(i + 1), h = c[0] - b[0], u = (t - b[0]) / h, m0 = (c[1] - a[1]) / (c[0] - a[0]) * h, m1 = (d[1] - b[1]) / (d[0] - b[0]) * h, u2 = u * u, u3 = u2 * u;
    return (2 * u3 - 3 * u2 + 1) * b[1] + (u3 - 2 * u2 + u) * m0 + (-2 * u3 + 3 * u2) * c[1] + (u3 - u2) * m1;
  };
}
/* دورة الجري عند أربع سرعات؛ الطور 0 = ملامسة القدم اليسرى للأرض. المصدر: منحنيات الركض المعروفة في الميكانيكا الحيوية */
const GAITS = [
  { v: 1.5, len: 1.34, con: .55, mid: .1, air: 0, f: [[0, 27], [12, 23], [30, 5], [50, -11], [60, -4], [75, 24], [87, 32]], k: [[0, 5], [13, 19], [38, 6], [50, 13], [62, 44], [72, 62], [85, 28], [95, 4]], n: [[0, 0], [7, -7], [30, 7], [47, 11], [60, -18], [72, 0], [88, 3]], a: 20, e: 18, e2: 10, lean: 3, sl: 3, hy: 5, sy: 7, hz: 3, ab: 9, bob: 0 },
  { v: 3.6, len: 2.5, con: .32, mid: .06, air: .035, f: [[0, 33], [14, 25], [36, -6], [46, -9], [60, 17], [78, 42], [90, 42]], k: [[0, 14], [15, 41], [32, 24], [40, 24], [52, 65], [64, 91], [76, 76], [90, 24], [96, 12]], n: [[0, 4], [18, 24], [36, -20], [48, -14], [70, 4], [90, 6]], a: 34, e: 84, e2: 16, lean: 6, sl: 5, hy: 6, sy: 13, hz: 4, ab: 12, bob: 0 },
  { v: 5.8, len: 3.5, con: .23, mid: .03, air: .055, f: [[0, 37], [13, 24], [29, -9], [39, -14], [55, 17], [75, 60], [89, 53]], k: [[0, 16], [12, 38], [27, 20], [36, 33], [48, 84], [60, 110], [73, 86], [88, 28], [96, 12]], n: [[0, 2], [14, 22], [29, -26], [42, -20], [66, 6], [90, 4]], a: 46, e: 92, e2: 24, lean: 9, sl: 7, hy: 8, sy: 18, hz: 5, ab: 14, bob: 0 },
  { v: 8.2, len: 4.4, con: .185, mid: 0, air: .07, f: [[0, 36], [11, 20], [23, -14], [34, -20], [52, 26], [70, 78], [86, 64]], k: [[0, 18], [10, 36], [22, 18], [31, 40], [44, 108], [55, 128], [69, 98], [85, 30], [95, 14]], n: [[0, -4], [12, 18], [23, -30], [37, -22], [62, 8], [88, 2]], a: 60, e: 88, e2: 34, lean: 13, sl: 9, hy: 10, sy: 22, hz: 5, ab: 13, bob: 0 }
];
function bakeGaits(n = 40) {
  return GAITS.map(g => {
    const f = loopCurve(g.f), k = loopCurve(g.k), a = loopCurve(g.n), fr = [];
    for (let i = 0; i < n; i++) {
      const t = i / n, p = new Array(ND).fill(0), S = (q, v) => { p[DI[q]] = v; }, c = Math.cos((t + .06) * 6.2832);
      for (const [s, o] of [['L', 0], ['R', .5]]) { const u = t + o, w = Math.cos((u + .06) * 6.2832); S('f' + s, f(u) + g.lean); S('k' + s, Math.max(2, k(u))); S('n' + s, a(u)); const an = a(u); S('o' + s, an < -8 ? Math.min(28, (-8 - an) * 1.6) : 0); S('b' + s, 1.5 - (g.v > 3 ? 2.5 : 0)); S('t' + s, 4); S('aF' + s, -w * g.a - (g.v > 3 ? 8 : 0)); S('aB' + s, g.ab + 3 * w); S('aT' + s, g.v > 3 ? 20 - 12 * w : 6); S('e' + s, g.e - w * g.e2); S('w' + s, 6); }
      S('hx', g.lean); S('hy', -c * g.hy); S('hz', Math.sin((t + .04) * 6.2832) * g.hz); S('sx', g.sl); S('sy', c * (g.hy + g.sy)); S('sz', -Math.sin((t + .04) * 6.2832) * g.hz * .9); S('nx', -g.lean - g.sl * .6); S('ny', -c * g.sy);
      fr.push(p);
    }
    fr.air = g.air; fr.len = g.len; return fr;
  });
}
/* وضعيات الأفعال: [زمن بالثواني, {زوايا}] ؛ القيم غير المذكورة تبقى من المفتاح السابق */
const STAND = { fL: 9, fR: 7, kL: 15, kR: 13, nL: 6, nR: 6, bL: 7, bR: 8, tL: 9, tR: 11, hx: 3, sx: 5, nx: -3, aFL: 6, aFR: 3, aBL: 12, aBR: 13, eL: 24, eR: 28, aTL: 12, aTR: 14, wL: 6, wR: 6 };
const READY = { fL: 34, fR: 34, kL: 52, kR: 52, nL: 14, nR: 14, bL: 16, bR: 16, tL: 14, tR: 14, hx: 16, sx: 12, nx: -18, aFL: 22, aFR: 22, aBL: 26, aBR: 26, eL: 62, eR: 62, aTL: 10, aTR: 10 };
const ACT = {
  /* تسديدة باليمنى: اليسرى ارتكاز، تراجع، ضرب عند 0.12، متابعة */
  kick: { keep: .1, keys: [
    [0, { hx: 2, hy: -20, hz: -5, sx: 2, sy: 24, sz: -6, nx: 12, fL: 28, kL: 26, nL: 8, bL: -4, fR: -26, bR: 10, tR: 14, kR: 88, nR: -26, aFL: 34, aBL: 62, eL: 26, aFR: -44, aBR: 26, eR: 34 }],
    [.12, { hx: -8, hy: 14, sx: 12, sy: -8, sz: -8, nx: 20, fL: 12, kL: 24, nL: 10, fR: 34, kR: 30, nR: -34, bR: 8, aFL: -6, aBL: 58, aFR: 6, aBR: 34 }],
    [.24, { hx: -14, hy: 26, sx: 20, sy: -24, nx: 8, fL: 2, kL: 12, nL: 2, fR: 88, kR: 8, nR: -30, bR: -6, aFL: -40, aBL: 42, aFR: 42, aBR: 30, lift: .02 }],
    [.36, { hx: -4, hy: 16, sx: 14, sy: -14, fL: 6, kL: 16, fR: 66, kR: 34, nR: -14, aFL: -24, aBL: 32, aFR: 26, lift: 0 }],
    [.52, { ...STAND, hy: 4, sy: 0, sz: 0, hz: 0, fR: 26, kR: 30, bR: 4, tR: 6 }]] },
  poke: { keys: [
    [0, { ...STAND }],
    [.14, { hx: 6, hy: 18, hz: -4, sx: 14, sy: -14, nx: 8, fL: 34, kL: 58, nL: 20, fR: 64, kR: 22, nR: -4, bR: 2, tR: 34, aFL: 26, aBL: 48, eL: 40, aFR: -20, aBR: 46, eR: 40 }],
    [.24, { fR: 58, kR: 12, nR: -8 }], [.4, { ...STAND, hy: 0, hz: 0, sy: 0 }]] },
  slide: { keys: [
    [0, { ...READY }],
    [.12, { hx: -24, hy: 24, hz: 10, sx: 26, sy: -18, nx: 6, fL: 48, kL: 104, nL: -18, bL: 20, tL: 34, fR: 44, kR: 22, nR: 0, bR: 0, tR: 6, aFL: -30, aBL: 46, eL: 34, aFR: 14, aBR: 58, eR: 40 }],
    [.24, { hx: -62, hy: 20, hz: 14, sx: 40, sy: -16, nx: 16, fL: 26, kL: 118, nL: -30, bL: 40, tL: 46, fR: 27, kR: 8, nR: 2, aFL: -58, aBL: 40, eL: 20, aFR: 24, aBR: 66, eR: 34 }],
    [.62, { hx: -58, sx: 44, fR: 32, kR: 12, aFR: 36 }],
    [.82, { hx: -14, hy: 10, hz: 4, sx: 34, sy: 0, nx: -8, fL: 88, kL: 116, nL: 4, bL: 12, tL: 14, fR: 74, kR: 86, nR: 16, bR: 8, aFL: 24, aBL: 26, eL: 40, aFR: 40, aBR: 24 }],
    [1.05, { ...STAND, hz: 0, hy: 0 }]] },
  head: { keys: [
    [0, { ...READY, aFL: -34, aFR: -34, aBL: 20, aBR: 20, eL: 40, eR: 40, lift: 0 }],
    [.14, { hx: -10, sx: -16, nx: -16, fL: -4, fR: 6, kL: 24, kR: 14, nL: -30, nR: -34, bL: 4, bR: 4, aFL: 50, aFR: 40, aBL: 52, aBR: 54, eL: 62, eR: 62, lift: .22 }],
    [.27, { hx: -8, sx: -22, nx: -24, fL: -16, fR: -8, kL: 74, kR: 60, lift: .46 }],
    [.38, { hx: 8, sx: 34, nx: 22, fL: 22, fR: 16, kL: 38, kR: 30, aFL: -28, aFR: -26, aBL: 58, aBR: 58, lift: .4 }],
    [.54, { hx: 8, sx: 14, nx: 0, fL: 16, fR: 14, kL: 20, kR: 20, nL: -18, nR: -18, aFL: 6, aFR: 6, aBL: 36, aBR: 36, lift: .06 }],
    [.62, { fL: 34, fR: 32, kL: 56, kR: 54, nL: 18, nR: 18, lift: 0 }], [.8, { ...STAND }]] },
  /* ارتماء الحارس نحو يساره (تُعكس لليمين) */
  dive: { keys: [
    [0, { ...READY }],
    [.12, { hz: -20, hx: 12, sz: -10, sx: 10, sy: 0, fL: 44, kL: 62, bL: 30, nL: 10, fR: 24, kR: 26, bR: 26, nR: 2, aFL: 70, aFR: 64, aBL: 52, aBR: 10, eL: 46, eR: 50, nx: -8, lift: 0 }],
    [.28, { hz: -58, hx: 4, sz: -16, fL: 20, kL: 34, bL: 8, nL: -30, fR: 34, kR: 58, bR: 22, nR: -20, aFL: 158, aFR: 150, aBL: 24, aBR: -14, eL: 14, eR: 18, lift: .5 }],
    [.45, { hz: -84, hx: 0, sz: -8, fL: 4, kL: 22, bL: 0, fR: 48, kR: 72, bR: 20, aFL: 172, aFR: 164, eL: 6, eR: 8, lift: .52 }],
    [.64, { hz: -90, sz: 0, fL: 16, kL: 40, fR: 56, kR: 78, bR: 14, aFL: 160, aFR: 150, eL: 20, eR: 26, lift: 0 }],
    [.95, { hz: -88, sz: 4, sx: 20, fL: 44, kL: 74, fR: 62, kR: 88, aFL: 110, aFR: 100, eL: 60, eR: 64 }],
    [1.3, { hz: -24, hx: 24, sx: 24, fL: 78, kL: 112, bL: 10, nL: 10, fR: 84, kR: 98, nR: 18, aFL: 30, aFR: 40, aBL: 30, aBR: 20, eL: 30, eR: 40 }],
    [1.6, { ...STAND, hz: 0, sz: 0 }]] },
  fall: { keys: [
    [0, { ...STAND, hx: 14 }],
    [.16, { hx: 40, sx: 14, nx: -24, fL: 40, kL: 66, nL: -20, fR: 10, kR: 58, nR: -24, aFL: 82, aFR: 74, aBL: 24, aBR: 28, eL: 40, eR: 46, lift: .02 }],
    [.34, { hx: 82, sx: 0, nx: -34, fL: 12, kL: 44, fR: 6, kR: 30, bL: 10, bR: 12, nL: -34, nR: -34, aFL: 146, aFR: 138, aBL: 34, aBR: 36, eL: 54, eR: 60, lift: 0 }],
    [.72, { hx: 84, fL: 8, kL: 30, fR: 4, kR: 12, aFL: 130, aFR: 124, eL: 80, eR: 84 }],
    [.95, { hx: 52, sx: 26, nx: -20, fL: 96, kL: 118, nL: 4, fR: 52, kR: 98, aFL: 72, aFR: 70, aBL: 16, aBR: 16, eL: 24, eR: 24 }],
    [1.2, { ...STAND }]] },
  hold: { loop: 1, keys: [[0, { ...STAND, aFL: 40, aFR: 40, aBL: -4, aBR: -4, aTL: 30, aTR: 30, eL: 78, eR: 78, sx: 6 }], [1, {}]] },
  throwin: { loop: 1, keys: [[0, { ...STAND, hx: -4, sx: -10, nx: 6, aFL: 172, aFR: 172, aBL: 2, aBR: 2, eL: 84, eR: 84, fL: 24, kL: 18, fR: -10, kR: 16, nR: -14, tL: 0, tR: 0 }], [1, {}]] },
  throwgo: { keys: [[0, { ...STAND, hx: -8, sx: -18, nx: 8, aFL: 176, aFR: 176, aBL: 2, aBR: 2, eL: 92, eR: 92, fL: 26, kL: 20, fR: -14, kR: 18, nR: -16 }], [.16, { hx: 8, sx: 20, nx: -4, aFL: 112, aFR: 112, eL: 14, eR: 14, fL: 34, kL: 34 }], [.45, { ...STAND }]] },
  sad: { loop: 1, keys: [[0, { ...STAND, hx: 10, sx: 26, nx: 28, aFL: 34, aFR: 34, aBL: 34, aBR: 34, aTL: 46, aTR: 46, eL: 92, eR: 92, fL: 14, fR: 14, kL: 10, kR: 10 }], [1, { sx: 29 }], [2, { sx: 26 }]] },
  party0: { loop: 1, keys: [
    [0, { ...READY, aFL: 150, aFR: 150, aBL: 30, aBR: 30, eL: 44, eR: 44, nx: -20, lift: 0 }],
    [.2, { hx: -4, sx: -10, nx: -20, fL: 4, fR: -4, kL: 34, kR: 44, nL: -30, nR: -30, aFL: 176, aFR: 172, eL: 14, eR: 14, lift: .26 }],
    [.4, { ...READY, aFL: 150, aFR: 150, aBL: 30, aBR: 30, eL: 44, eR: 44, nx: -20, lift: 0 }], [.6, { fL: 16, fR: 16, kL: 26, kR: 26, hx: 4 }], [.8, { ...READY, aFL: 150, aFR: 150, aBL: 30, aBR: 30, eL: 44, eR: 44, nx: -20 }]] },
  party1: { loop: 1, upper: 1, keys: [[0, { sx: -2, nx: -10, aFL: 20, aFR: 14, aBL: 84, aBR: 88, aTL: 0, aTR: 0, eL: 12, eR: 10 }], [.7, { sx: -4, sz: 8, aBL: 96, aBR: 78 }], [1.4, { sx: -2, sz: 0, aBL: 84, aBR: 88 }], [2.1, { sz: -8, aBL: 78, aBR: 98 }], [2.8, { sz: 0, aBL: 84, aBR: 88 }]] },
  party2: { loop: 1, upper: 1, keys: [[0, { sx: -4, nx: -14, aFR: 168, aBR: 14, eR: 18, aFL: -6, eL: 70 }], [.3, { aFR: 140, eR: 70 }], [.6, { aFR: 168, eR: 18 }]] },
  spin: { keys: [[0, { ...READY, aBL: 62, aBR: 62, eL: 34, eR: 34 }], [.16, { fL: 20, kL: 34, fR: 46, kR: 60, hx: 8, sx: 10, sy: 24 }], [.34, { fL: 46, kL: 60, fR: 20, kR: 34, sy: 10 }], [.52, { ...STAND, sy: 0 }]] },
  gk: { loop: 1, keys: [[0, { ...READY }], [.5, { kL: 46, kR: 46, fL: 30, fR: 30, aFL: 26, aFR: 26 }], [1, { ...READY }]] },
  idle: { loop: 1, keys: [[0, { ...STAND, hz: 2, sz: -2, kR: 20, fR: 12 }], [1.1, { sx: 7, aFL: 9, aFR: 0 }], [2.3, { hz: -2, sz: 2, kR: 11, fR: 6, kL: 21, fL: 13, sx: 5, ny: 6 }], [3.5, { sx: 7, aFR: 6, aFL: 3 }], [4.6, { hz: 2, sz: -2, kR: 20, fR: 12, kL: 15, fL: 9, sx: 5, ny: 0, aFL: 6, aFR: 3 }]] }
};
/* تحويل المفاتيح إلى منحنيات هرمت (ميل مسطح عند القمم: لا تجاوز) */
function buildActs() {
  const out = {}; for (const n in ACT) {
    const { keys, loop, upper } = ACT[n], T = [], K = []; let cur = {}; for (const [t, v] of keys) { cur = { ...cur, ...v }; T.push(t); K.push(DOF.map((d, i) => cur[i === DI.nL ? 'nL' : i === DI.nR ? 'nR' : d] || 0)); }
    const used = new Set(); if (upper) for (const [, v] of keys) for (const k in v) used.add(DI[k]); const m = K.length, M = K.map((k, i) => k.map((v, d) => { const a = K[i - 1]?.[d], b = K[i + 1]?.[d]; if (a === undefined || b === undefined) return 0; const l = (v - a) / (T[i] - T[i - 1]), r = (b - v) / (T[i + 1] - T[i]); return l * r <= 0 ? 0 : 2 * l * r / (l + r); }));
    out[n] = { len: T[m - 1], loop, used: upper ? used : null, at(t, o) { const L = T[m - 1]; t = loop ? ((t % L) + L) % L : Math.max(0, Math.min(L, t)); let i = 0; while (i < m - 2 && T[i + 1] <= t) i++; const h = T[i + 1] - T[i], u = (t - T[i]) / h, a = u * u, b = a * u; for (let d = 0; d < ND; d++) o[d] = (2 * b - 3 * a + 1) * K[i][d] + (b - 2 * a + u) * h * M[i][d] + (3 * a - 2 * b) * K[i + 1][d] + (b - a) * h * M[i + 1][d]; return o; } };
  } return out;
}
if (typeof module !== 'undefined') module.exports = { DOF, DI, ND, bakeGaits, buildActs, mirrorPose };
