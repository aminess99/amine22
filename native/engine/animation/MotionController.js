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
  { v: 4.9, len: 3.1, con: .27, mid: .03, air: .055, f: [[0, 37], [13, 24], [29, -9], [39, -14], [55, 17], [75, 60], [89, 53]], k: [[0, 16], [12, 38], [27, 20], [36, 33], [48, 84], [60, 110], [73, 86], [88, 28], [96, 12]], n: [[0, 2], [14, 22], [29, -26], [42, -20], [66, 6], [90, 4]], a: 46, e: 92, e2: 24, lean: 9, sl: 7, hy: 8, sy: 18, hz: 5, ab: 14, bob: 0 },
  { v: 6.4, len: 3.72, con: .215, mid: .03, air: .055, f: [[0, 37], [13, 24], [29, -9], [39, -14], [55, 17], [75, 60], [89, 53]], k: [[0, 16], [12, 38], [27, 20], [36, 33], [48, 84], [60, 110], [73, 86], [88, 28], [96, 12]], n: [[0, 2], [14, 22], [29, -26], [42, -20], [66, 6], [90, 4]], a: 46, e: 92, e2: 24, lean: 9, sl: 7, hy: 8, sy: 18, hz: 5, ab: 14, bob: 0 },
  { v: 8.2, len: 4.4, con: .185, mid: -.05, air: .07, f: [[0, 36], [11, 20], [23, -14], [34, -20], [52, 26], [70, 78], [86, 64]], k: [[0, 18], [10, 36], [22, 18], [31, 40], [44, 108], [55, 128], [69, 98], [85, 30], [95, 14]], n: [[0, -4], [12, 18], [23, -30], [37, -22], [62, 8], [88, 2]], a: 60, e: 88, e2: 34, lean: 13, sl: 9, hy: 10, sy: 22, hz: 5, ab: 13, bob: 0 }
];
/* لكل سرعة تسجيلها؛ و6.4 نصف من الجري ونصف من أقصى سرعة */
const MVG = ['walk', 'run', 'fast', ['fast', 'top'], 'top'];
function bakeGaits(n = 40, mv, names = MVG) {
  return GAITS.map((g, q) => {
    const own = mv && [names[q]].flat().map(k => mv[k]);
    if (own && own.every(Boolean)) { const at = (T, i) => { const x = i / n * T.length, a = Math.floor(x), w = x - a, b = T[(a + 1) % T.length]; return T[a].map((v, d) => v * (1 - w) + b[d] * w); }, fr = Array.from({ length: n }, (_, i) => { const P = own.map(m => at(m.T, i)); return P[0].map((_, d) => P.reduce((s, p) => s + p[d], 0) / P.length); }); fr.air = g.air; fr.len = g.len; return fr; }
    /* بلا ملف الحركات: الساقان من المنحنيات، والجذع والذراعان من تسجيل الجري إن وُجد */
    const cap = mv && mv.run.T;
    const f = loopCurve(g.f), k = loopCurve(g.k), a = loopCurve(g.n), fr = [];
    for (let i = 0; i < n; i++) {
      const t = i / n, p = new Array(ND).fill(0), S = (q, v) => { p[DI[q]] = v; }, c = Math.cos((t + .06) * 6.2832);
      for (const [s, o] of [['L', 0], ['R', .5]]) { const u = t + o, w = Math.cos((u + .06) * 6.2832); S('f' + s, f(u) + g.lean); S('k' + s, Math.max(2, k(u))); S('n' + s, a(u)); const an = a(u); S('o' + s, an < -8 ? Math.min(28, (-8 - an) * 1.6) : 0); S('b' + s, 1.5 - (g.v > 3 ? 2.5 : 0)); S('t' + s, 4); S('aF' + s, -w * g.a - (g.v > 3 ? 8 : 0)); S('aB' + s, g.ab + 3 * w); S('aT' + s, g.v > 3 ? 20 - 12 * w : 6); S('e' + s, g.e - w * g.e2); S('w' + s, 6); }
      S('hx', g.lean); S('hy', -c * g.hy); S('hz', Math.sin((t + .04) * 6.2832) * g.hz); S('sx', g.sl); S('sy', c * (g.hy + g.sy)); S('sz', -Math.sin((t + .04) * 6.2832) * g.hz * .9); S('nx', -g.lean - g.sl * .6); S('ny', -c * g.sy);
      if (cap) { const x = i / n * cap.length, a = Math.floor(x), w = x - a, b = cap[(a + 1) % cap.length], z = q === 2 ? .75 : .6, amp = q === 2 ? 1.2 : 1.35; for (const k of UPPER) { const d = DI[k], v = cap[a][d] * (1 - w) + b[d] * w, me = mv.run.mean[d]; p[d] += ((v - me) * amp + me - p[d]) * z; } }
      fr.push(p);
    }
    fr.air = g.air; fr.len = g.len; return fr;
  });
}
/* وضعيات الأفعال: [زمن بالثواني, {زوايا}] ؛ القيم غير المذكورة تبقى من المفتاح السابق */
const TALL = { fL: 2, fR: 2, kL: 4, kR: 4, nL: 0, nR: 0, bL: 5, bR: 5, tL: 8, tR: 8, hx: 0, sx: -1, nx: 0, aFL: 1, aFR: 2, aBL: 7, aBR: 7, eL: 12, eR: 12, aTL: 8, aTR: 8, wL: 4, wR: 4 };
const STAND = { fL: 9, fR: 7, kL: 15, kR: 13, nL: 6, nR: 6, bL: 7, bR: 8, tL: 9, tR: 11, hx: 3, sx: 5, nx: -3, aFL: 6, aFR: 3, aBL: 12, aBR: 13, eL: 24, eR: 28, aTL: 12, aTR: 14, wL: 6, wR: 6 };
const READY = { fL: 34, fR: 34, kL: 52, kR: 52, nL: 14, nR: 14, bL: 16, bR: 16, tL: 14, tR: 14, hx: 16, sx: 12, nx: -18, aFL: 22, aFR: 22, aBL: 26, aBR: 26, eL: 62, eR: 62, aTL: 10, aTR: 10 };
const ACT = {
  /* باليمنى، واليسرى ارتكاز. لحظة ضرب الكرة: تمريرة 0.13، تسديدة 0.20، مرفوعة 0.18 (HIT في sim.js) */
  pass: { keys: [
    [0, { ...STAND, hx: 6, hy: -10, sx: 6, sy: 12, nx: 14, fL: 26, kL: 28, nL: 10, fR: -14, kR: 48, nR: 4, tR: 34, bR: 8, aFL: 22, aBL: 34, eL: 34, aFR: -24, aBR: 28, eR: 36 }],
    [.13, { hy: 10, sx: 10, sy: -6, nx: 18, fL: 14, kL: 24, nL: 10, fR: 26, kR: 24, nR: 8, tR: 52, bR: 6, aFL: 4, aBL: 40, aFR: 2, aBR: 34 }],
    [.25, { hy: 18, sy: -14, nx: 8, fL: 6, kL: 16, fR: 48, kR: 16, nR: 6, tR: 44, bR: 0, aFL: -20, aBL: 32, aFR: 24 }],
    [.44, { ...STAND, hy: 2, sy: 0, fR: 22, kR: 24, tR: 12, bR: 4 }]] },
  /* كعب: يخطو فوق الكرة ثم يعيدها خلفه. خارج القدم: المشط إلى الداخل ومتابعة قصيرة. قوية: مقدمة القدم ومرجحة أطول */
  heel: { keys: [
    [0, { ...STAND, hx: 6, sx: 10, nx: 16, fL: 20, kL: 26, nL: 10, fR: 34, kR: 34, nR: -6, tR: 6, bR: 6, aFL: -8, aBL: 40, eL: 34, aFR: 20, aBR: 40, eR: 30 }],
    [.07, { fR: 30, kR: 16, nR: 6, sy: 6, nx: 20 }],
    [.13, { hx: 12, sx: 16, sy: 14, ny: 18, fR: 4, kR: 44, nR: 16, fL: 18, kL: 30 }],
    [.24, { hx: 16, sx: 18, fR: -16, kR: 78, nR: 8, aFL: 18, aFR: -20, aBR: 46 }],
    [.46, { ...STAND, sy: 0, ny: 0, fR: 14, kR: 30 }]] },
  outside: { keys: [
    [0, { ...STAND, hx: 8, hy: 6, sx: 8, sy: -6, nx: 14, fL: 24, kL: 30, nL: 10, fR: -4, kR: 58, nR: -16, tR: -18, bR: 0, aFL: 14, aBL: 36, eL: 40, aFR: -16, aBR: 32, eR: 40 }],
    [.12, { hy: -6, sy: 6, fL: 14, kL: 26, fR: 24, kR: 22, nR: -26, tR: -34, bR: 4, aFR: 4, aBR: 42 }],
    [.22, { hy: -14, sy: 12, fR: 40, kR: 26, nR: -22, tR: -26, bR: 24, aBR: 48 }],
    [.42, { ...STAND, hy: 0, sy: 0, fR: 20, kR: 26, tR: 4, bR: 6 }]] },
  drive: { keys: [
    [0, { ...STAND, hx: 2, hy: -14, hz: -4, sx: 4, sy: 16, sz: -4, nx: 16, fL: 32, kL: 28, nL: 8, fR: -24, kR: 78, nR: -26, tR: 14, bR: 8, aFL: 28, aBL: 54, eL: 28, aFR: -30, aBR: 30, eR: 36 }],
    [.15, { hx: 2, hy: 8, sx: 14, sy: -6, nx: 20, fL: 10, kL: 24, nL: 10, fR: 32, kR: 24, nR: -34, tR: 12, bR: 6, aFL: 0, aBL: 52, aFR: 2, aBR: 36 }],
    [.27, { hy: 20, sx: 18, sy: -18, fL: 4, kL: 14, fR: 62, kR: 12, nR: -28, bR: -2, aFL: -26, aBL: 40, aFR: 32 }],
    [.52, { ...STAND, hy: 2, hz: 0, sy: 0, sz: 0, fR: 24, kR: 28, tR: 8, bR: 4 }]] },
  shot: { keys: [
    [0, { hx: 4, hy: -14, hz: -3, sx: 4, sy: 18, sz: -4, nx: 14, fL: 40, kL: 30, nL: 2, bL: 0, fR: -18, bR: 10, tR: 12, kR: 62, nR: -24, aFL: 30, aBL: 54, eL: 26, aFR: -36, aBR: 28, eR: 38 }],
    [.1, { hx: -2, hy: -28, hz: -7, sx: 0, sy: 32, sz: -9, nx: 18, fL: 27, kL: 32, nL: 12, bL: -5, fR: -34, bR: 14, tR: 16, kR: 104, nR: -34, aFL: 42, aBL: 78, eL: 18, aFR: -54, aBR: 34, eR: 30 }],
    [.2, { hx: -9, hy: 10, sx: 14, sy: -4, sz: -9, nx: 22, fL: 10, kL: 26, nL: 12, fR: 36, kR: 30, nR: -38, bR: 9, aFL: -4, aBL: 66, aFR: 4, aBR: 38 }],
    [.32, { hx: -15, hy: 28, sx: 26, sy: -28, nx: 6, fL: 0, kL: 10, nL: -16, fR: 96, kR: 6, nR: -34, bR: -8, aFL: -46, aBL: 46, aFR: 50, aBR: 34, lift: .07 }],
    [.46, { hx: -4, hy: 18, hz: -2, sx: 18, sy: -16, sz: -3, fL: 14, kL: 26, nL: 2, fR: 66, kR: 36, nR: -12, aFL: -26, aBL: 34, aFR: 28, lift: .02 }],
    [.64, { ...STAND, hy: 4, sy: 0, sz: 0, hz: 0, fR: 26, kR: 30, bR: 4, tR: 6, lift: 0 }]] },
  loft: { keys: [
    [0, { hx: 0, hy: -18, hz: -5, sx: -2, sy: 22, sz: -8, nx: 16, fL: 34, kL: 26, nL: 6, bL: -4, fR: -26, bR: 14, tR: 24, kR: 80, nR: -20, aFL: 30, aBL: 66, eL: 22, aFR: -40, aBR: 32, eR: 34 }],
    [.18, { hx: -16, hy: 10, sx: -4, sy: -4, sz: -13, nx: 24, fL: 4, kL: 18, nL: 8, fR: 32, kR: 28, nR: -26, bR: 14, aFL: 6, aBL: 74, aFR: -4, aBR: 40 }],
    [.32, { hx: -18, hy: 24, sx: 4, sy: -20, nx: 2, fL: -4, kL: 8, fR: 84, kR: 10, nR: -22, bR: -2, aFL: -30, aBL: 56, aFR: 36, aBR: 34 }],
    [.58, { ...STAND, hy: 4, sy: 0, sz: 0, hz: 0, fR: 24, kR: 28, bR: 4, tR: 6 }]] },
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
  /* نطحة من الوقوف: الجذع قوس إلى الخلف ثم يندفع، والقدمان على الأرض */
  nod: { keys: [
    [0, { ...STAND, hx: 6, sx: 6, fL: 22, kL: 30, nL: 8, fR: -6, kR: 24, nR: -6, aBL: 26, aBR: 26, eL: 40, eR: 40 }],
    [.16, { hx: -8, sx: -16, nx: -18, fL: 24, kL: 34, nL: 4, fR: -10, kR: 34, nR: -14, aFL: 34, aFR: 28, aBL: 44, aBR: 44, eL: 56, eR: 56 }],
    [.3, { hx: 10, sx: 20, nx: 10, fL: 30, kL: 40, nL: 12, fR: -4, kR: 18, nR: -22, aFL: -26, aFR: -24, aBL: 40, aBR: 40 }],
    [.44, { hx: 12, sx: 24, nx: 16, fL: 32, kL: 40, nL: 12, aFL: -18, aFR: -14, aBL: 30, aBR: 30 }], [.7, { ...STAND }]] },
  /* إبعاد دفاعي: قفزة أعلى والذقن مرفوع، والكرة تصعد */
  clearh: { keys: [
    [0, { ...READY, aFL: -40, aFR: -40, aBL: 24, aBR: 24, eL: 34, eR: 34, lift: 0 }],
    [.14, { hx: -8, sx: -14, nx: -26, fL: 40, fR: -6, kL: 70, kR: 18, nL: -10, nR: -34, aFL: 80, aFR: 70, aBL: 54, aBR: 60, eL: 70, eR: 70, lift: .3 }],
    [.27, { hx: -14, sx: -26, nx: -34, fL: 10, fR: -18, kL: 82, kR: 62, aFL: 44, aFR: 36, aBL: 72, aBR: 74, lift: .54 }],
    [.36, { hx: 0, sx: 16, nx: -14, fL: 14, fR: 6, kL: 50, kR: 36, aFL: -20, aFR: -24, aBL: 62, aBR: 62, eL: 50, eR: 50, lift: .48 }],
    [.54, { hx: 6, sx: 10, nx: -4, fL: 20, fR: 10, kL: 24, kR: 20, nL: -16, nR: -18, aFL: 4, aFR: 4, aBL: 40, aBR: 40, lift: .08 }],
    [.62, { fL: 38, fR: 28, kL: 58, kR: 50, nL: 18, nR: 18, lift: 0 }], [.8, { ...STAND }]] },
  /* ارتماء بالرأس: الجسم يطير مستقيماً، ثم تهبط اليدان والصدر، ثم ينهض */
  dhead: { keys: [
    [0, { ...READY, hx: 26, sx: 14, aFL: -30, aFR: -30, aBL: 22, aBR: 22, lift: 0 }],
    [.13, { hx: 50, sx: -6, nx: -30, fL: 26, kL: 44, nL: -14, fR: -20, kR: 26, nR: -30, aFL: 20, aFR: 14, aBL: 48, aBR: 50, eL: 44, eR: 44, lift: .34 }],
    [.3, { hx: 74, sx: -8, nx: -44, fL: -6, kL: 26, bL: 8, nL: -34, fR: -12, kR: 44, bR: 10, nR: -34, aFL: 38, aFR: 32, aBL: 74, aBR: 76, eL: 34, eR: 34, lift: .66 }],
    [.42, { hx: 82, sx: 4, nx: -22, fL: -4, kL: 34, fR: -10, kR: 56, aFL: 104, aFR: 98, aBL: 46, aBR: 48, eL: 38, eR: 38, lift: .42 }],
    [.56, { hx: 86, sx: 0, nx: -34, fL: 6, kL: 30, fR: 2, kR: 40, aFL: 142, aFR: 136, aBL: 34, aBR: 36, eL: 58, eR: 62, lift: 0 }],
    [1, { hx: 85, sx: 0, nx: -36, fL: 8, kL: 18, fR: 4, kR: 10, aFL: 128, aFR: 122, eL: 84, eR: 86 }],
    [1.3, { hx: 52, sx: 26, nx: -20, fL: 96, kL: 118, nL: 4, fR: 52, kR: 98, aFL: 72, aFR: 70, aBL: 16, aBR: 16, eL: 24, eR: 24 }], [1.65, { ...STAND }]] },
  /* طائرة: الجذع يميل إلى جهة الارتكاز والساق ترتفع من الجانب وتقطع الكرة في الهواء */
  volley: { keys: [
    [0, { ...STAND, hx: 0, hy: -22, hz: -8, sx: 4, sy: 20, sz: -8, nx: 12, fL: 20, kL: 30, nL: 8, fR: 6, bR: 40, kR: 92, nR: -28, aFL: 34, aBL: 72, eL: 24, aFR: -34, aBR: 54, eR: 30 }],
    [.09, { hx: -6, hy: -14, hz: -18, sz: -12, fL: 10, kL: 24, fR: 38, bR: 46, kR: 84, nR: -34, aBL: 84 }],
    [.16, { hx: -10, hy: 12, hz: -22, sx: 12, sy: -8, sz: -12, nx: 14, fL: 6, kL: 18, fR: 72, bR: 32, kR: 30, nR: -36, aFL: 2, aBL: 80, aFR: 0, aBR: 60 }],
    [.28, { hx: -8, hy: 34, hz: -16, sx: 18, sy: -28, fL: 2, kL: 14, fR: 86, bR: 4, kR: 18, nR: -26, aFL: -36, aBL: 58, aFR: 44, aBR: 46 }],
    [.44, { hx: 0, hy: 24, hz: -6, sx: 16, sy: -14, sz: -4, fL: 14, kL: 28, fR: 54, bR: 0, kR: 40, nR: -4, aBL: 40, aFR: 24 }], [.62, { ...STAND, hy: 6, sy: 0, sz: 0, hz: 0, fR: 26, kR: 30 }]] },
  /* توزيع الحارس من يديه: دحرجة منخفضة، ورمية من فوق الكتف، وركلة من اليد. لحظة خروج الكرة في HIT */
  groll: { keys: [
    [0, { ...STAND, aFL: 40, aFR: 40, aBL: -4, aBR: -4, aTL: 30, aTR: 30, eL: 78, eR: 78, sx: 6 }],
    [.2, { hx: 14, hy: -20, sx: 12, sy: -18, nx: -8, fL: 40, kL: 40, nL: 0, fR: 2, kR: 22, nR: -10, aFR: -54, aBR: 14, aTR: 0, eR: 8, aFL: 38, aBL: 20, eL: 30, aTL: 0 }],
    [.36, { hx: 34, hy: 6, sx: 26, sy: 14, nx: -34, fL: 82, kL: 84, nL: 4, fR: -6, kR: 62, nR: 6, aFR: 34, aBR: 8, eR: 6, aFL: -16, aBL: 34, eL: 24 }],
    [.52, { hx: 30, hy: 12, sx: 22, sy: 20, fL: 78, kL: 80, fR: 0, kR: 70, aFR: 96, aBR: 4, eR: 14, aFL: -28 }], [.85, { ...STAND, hy: 0, sy: 0 }]] },
  gthrow: { keys: [
    [0, { ...STAND, aFL: 40, aFR: 40, aBL: -4, aBR: -4, aTL: 30, aTR: 30, eL: 78, eR: 78, sx: 6 }],
    [.24, { hx: -8, hy: -34, sx: -8, sy: -26, nx: 4, ny: 40, fL: 34, kL: 26, nL: -4, fR: -4, kR: 34, nR: 6, bR: 8, aFR: 20, aBR: 104, aTR: 0, eR: 34, aFL: 78, aBL: 20, eL: 12, aTL: 0 }],
    [.4, { hx: 8, hy: 10, sx: 10, sy: 16, nx: 0, ny: -8, fL: 28, kL: 34, nL: 8, fR: -22, kR: 24, nR: -26, aFR: 158, aBR: 22, eR: 10, aFL: 16, aBL: 38, eL: 34 }],
    [.56, { hx: 18, hy: 26, sx: 24, sy: 26, ny: -20, fL: 34, kL: 40, fR: -10, kR: 52, nR: -10, aFR: 66, aBR: 2, eR: 14, aFL: -30, aBL: 36 }], [.9, { ...STAND, hy: 0, sy: 0, ny: 0 }]] },
  punt: { keys: [
    [0, { ...STAND, aFL: 40, aFR: 40, aBL: -4, aBR: -4, aTL: 30, aTR: 30, eL: 78, eR: 78, sx: 6 }],
    [.2, { hx: 6, sx: 10, nx: 12, fL: 30, kL: 26, nL: 2, fR: -8, kR: 30, nR: -10, aFL: 52, aFR: 52, eL: 40, eR: 40 }],
    [.33, { hx: -2, hy: -22, hz: -4, sx: 4, sy: 18, nx: 18, fL: 24, kL: 26, nL: 8, fR: -30, kR: 88, nR: -32, bR: 8, aFL: 40, aBL: 50, eL: 22, aFR: -10, aBR: 44, eR: 30, aTL: 0, aTR: 0 }],
    [.46, { hx: -14, hy: 8, hz: -6, sx: 6, sy: -6, nx: 18, fL: 6, kL: 18, nL: 4, fR: 58, kR: 16, nR: -36, bR: 4, aFL: 14, aBL: 72, aFR: 4, aBR: 46 }],
    [.6, { hx: -20, hy: 26, sx: 20, sy: -26, nx: -8, fL: -6, kL: 8, nL: -22, fR: 112, kR: 8, nR: -34, bR: -4, aFL: 50, aBL: 40, aFR: 22, aBR: 44, lift: .1 }],
    [.8, { hx: -2, hy: 14, hz: -2, sx: 14, sy: -10, nx: -6, fL: 18, kL: 28, nL: 4, fR: 60, kR: 40, nR: -10, bR: 4, aFL: 20, aFR: 14, lift: 0 }], [1.05, { ...STAND, hy: 0, sy: 0, hz: 0 }]] },
  /* ردود الفعل: الجزء العلوي فقط، والساقان تكملان المشي */
  hands: { upper: 1, keys: [
    [0, { sx: 6, nx: 4, aFL: 20, aFR: 20, aBL: 30, aBR: 30, aTL: 0, aTR: 0, eL: 60, eR: 60 }],
    [.32, { sx: -10, nx: -18, aFL: 72, aFR: 72, aBL: 92, aBR: 92, aTL: 0, aTR: 0, eL: 134, eR: 134 }],
    [1, { sx: -4, nx: -6, aFL: 78, aFR: 78 }], [1.45, { sx: 14, nx: 20, aFL: 80, aFR: 80 }], [1.9, { sx: 12, nx: 14, aFL: 20, aFR: 20, aBL: 20, aBR: 20, eL: 40, eR: 40 }]] },
  protest: { upper: 1, keys: [
    [0, { sx: 4, nx: -4, aFL: 16, aFR: 16, aBL: 20, aBR: 20, aTL: 0, aTR: 0, eL: 40, eR: 40 }],
    [.28, { sx: -2, nx: -12, aFL: 40, aFR: 40, aBL: 52, aBR: 52, aTL: -46, aTR: -46, eL: 56, eR: 56 }],
    [.55, { sx: 4, nx: -6, aFL: 34, aFR: 34, aBL: 44, aBR: 44, eL: 70, eR: 70 }], [.85, { sx: -4, nx: -14, aFL: 46, aFR: 46, aBL: 60, aBR: 60, eL: 44, eR: 44 }], [1.3, { sx: 0, nx: -8 }], [1.9, { sx: 6, nx: 4, aFL: 10, aFR: 10, aBL: 14, aBR: 14, aTL: 0, aTR: 0, eL: 30, eR: 30 }]] },
  clap: { upper: 1, keys: [[0, { sx: 4, nx: -4, aFL: 44, aFR: 44, aBL: 20, aBR: 20, aTL: 30, aTR: 30, eL: 70, eR: 70 }], ...Array.from({ length: 5 }, (_, k) => [[.2 + k * .3, { aBL: -7, aBR: -7, aFL: 62, aFR: 62, eL: 74, eR: 74 }], [.35 + k * .3, { aBL: 16, aBR: 16, aFL: 58, aFR: 58 }]]).flat(), [1.9, { aFL: 10, aFR: 10, aBL: 12, aBR: 12, aTL: 8, aTR: 8, eL: 30, eR: 30 }]] },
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
  /* تصديات الحارس: بالساق على كرة أرضية قريبة، ونجمة أمام مهاجم قريب، وقفزة إلى الخلف يحوّلها بأصابعه فوق العارضة، ومسك وهو على العشب */
  legsave: { keys: [
    [0, { ...READY }],
    [.12, { hz: -12, hx: 20, sx: 20, nx: -8, fL: 34, bL: 40, kL: 34, nL: 6, fR: 54, kR: 86, bR: 20, aFR: 24, aBR: 44, eR: 14, aFL: 40, aBL: 36, eL: 40, lift: 0 }],
    [.24, { hz: -17, hx: 24, sx: 24, fL: 30, bL: 62, kL: 6, nL: -8, tL: 24, fR: 74, kR: 122, nR: 20, aFR: 22, aBR: 52, eR: 6 }],
    [.42, { hz: -15, bL: 58, kL: 10 }], [.72, { ...READY, hz: 0, lift: 0 }], [1, { ...STAND, hz: 0 }]] },
  star: { keys: [
    [0, { ...READY }],
    [.11, { hx: 10, sx: 6, fL: 32, bL: 34, kL: 42, fR: 30, bR: 34, kR: 40, aBL: 76, aBR: 76, aFL: 16, aFR: 16, eL: 18, eR: 18, lift: 0 }],
    [.22, { hx: 0, sx: 6, nx: -8, fL: 26, bL: 50, kL: 18, fR: 18, bR: 52, kR: 30, aBL: 86, aBR: 86, eL: 8, eR: 8, lift: .1 }],
    [.46, { hx: 14, sx: 12, fL: 52, kL: 76, fR: 50, kR: 74, bL: 32, bR: 32, aBL: 60, aBR: 60, lift: 0 }], [.8, { ...STAND, lift: 0 }]] },
  tip: { keys: [
    [0, { ...READY }],
    [.1, { hx: 10, sx: 0, nx: -30, fL: 50, kL: 78, nL: 20, fR: 42, kR: 68, nR: 18, aFR: 80, aFL: 50, aBR: 14, aBL: 24, eR: 40, eL: 50, lift: 0 }],
    [.28, { hx: -14, hz: -12, sx: -10, sz: -8, nx: -26, fL: 8, kL: 24, nL: -30, fR: 30, kR: 56, nR: -22, aFR: 174, aBR: 8, eR: 4, aFL: 116, aBL: 34, eL: 42, lift: .42 }],
    [.46, { hx: -20, hz: -14, fL: 20, kL: 40, fR: 36, kR: 62, lift: .3 }],
    [.7, { hx: 4, hz: -4, sx: 14, nx: -10, fL: 54, kL: 80, nL: 14, fR: 50, kR: 76, nR: 14, aFR: 96, aFL: 60, lift: 0 }], [1.1, { ...STAND, hz: 0, sz: 0, lift: 0 }]] },
  cradle: { keys: [
    [0, { ...READY, hz: -88, hx: 4, sx: 14, fL: 16, kL: 40, fR: 50, kR: 76, bL: 4, bR: 14, aFL: 108, aFR: 98, aBL: 10, aBR: 4, eL: 50, eR: 56, lift: 0 }],
    [.22, { hz: -88, hx: 8, sx: 26, nx: 6, fL: 56, kL: 84, fR: 70, kR: 96, aFL: 74, aFR: 66, aBL: 2, aBR: 2, eL: 92, eR: 96 }],
    [.62, { hz: -84, hx: 12, sx: 28, fL: 64, kL: 92, fR: 78, kR: 104 }],
    [1.05, { hz: -22, hx: 26, sx: 24, nx: -6, fL: 82, kL: 116, bL: 12, nL: 12, fR: 86, kR: 100, bR: 14, nR: 18, aFL: 48, aFR: 48, eL: 88, eR: 88 }],
    [1.45, { ...STAND, hz: 0, aFL: 40, aFR: 40, aBL: -4, aBR: -4, aTL: 30, aTR: 30, eL: 78, eR: 78, sx: 6 }]] },
  fall: { keys: [
    [0, { ...STAND, hx: 14 }],
    [.16, { hx: 40, sx: 14, nx: -24, fL: 40, kL: 66, nL: -20, fR: 10, kR: 58, nR: -24, aFL: 82, aFR: 74, aBL: 24, aBR: 28, eL: 40, eR: 46, lift: .02 }],
    [.34, { hx: 82, sx: 0, nx: -34, fL: 12, kL: 44, fR: 6, kR: 30, bL: 10, bR: 12, nL: -34, nR: -34, aFL: 146, aFR: 138, aBL: 34, aBR: 36, eL: 54, eR: 60, lift: 0 }],
    [.72, { hx: 84, fL: 8, kL: 30, fR: 4, kR: 12, aFL: 130, aFR: 124, eL: 80, eR: 84 }],
    [.95, { hx: 52, sx: 26, nx: -20, fL: 96, kL: 118, nL: 4, fR: 52, kR: 98, aFL: 72, aFR: 70, aBL: 16, aBR: 16, eL: 24, eR: 24 }],
    [1.2, { ...STAND }]] },
  hold: { loop: 1, keys: [[0, { ...STAND, aFL: 40, aFR: 40, aBL: -4, aBR: -4, aTL: 30, aTR: 30, eL: 78, eR: 78, sx: 6 }], [1, {}]] },
  throwin: { loop: 1, keys: [[0, { ...STAND, hx: 2, sx: 4, nx: 4, aFL: 52, aFR: 52, aBL: 16, aBR: 16, eL: 82, eR: 82, fL: 16, kL: 18, fR: 2, kR: 14 }], [1, {}]] },
  /* يخطو إلى الخط ويرفعها خلف رأسه: الجذع والذراعان هنا، والساقان من المشي */
  throwup: { upper: 1, keys: [[0, { hx: 3, sx: 4, nx: 2, aFL: 52, aFR: 52, aBL: 14, aBR: 14, eL: 82, eR: 82 }], [.2, { sx: 0, aFL: 104, aFR: 104, eL: 74, eR: 74 }], [.4, { hx: -2, sx: -8, nx: 6, aFL: 158, aFR: 158, aBL: 8, aBR: 8, eL: 62, eR: 62 }], [.62, { hx: -9, sx: -22, nx: 12, aFL: 172, aFR: 172, eL: 96, eR: 96 }]] },
  /* الرمي: قدم أمام وقدم خلف، الظهر مقوّس، ثم الحوض فالجذع فالذراعان كالسوط، والقدم الخلفية تُسحب إلى الأمام. الكرة تفلت عند 0.17 */
  throwgo: { keys: [[0, { ...STAND, hx: -10, sx: -24, nx: 13, aFL: 172, aFR: 172, aBL: 8, aBR: 8, eL: 98, eR: 98, fL: 20, kL: 26, nL: 4, fR: -26, kR: 26, nR: 16, bL: 4, bR: 4 }], [.09, { hx: 2, sx: -8, nx: 6, aFL: 168, aFR: 168, eL: 66, eR: 66, fL: 24, kL: 24, fR: -24, kR: 22, nR: 20 }], [.17, { hx: 10, sx: 9, nx: -4, aFL: 142, aFR: 142, eL: 22, eR: 22, fL: 30, kL: 26, fR: -20, kR: 26, nR: 26 }], [.31, { hx: 17, sx: 26, nx: -12, aFL: 78, aFR: 78, aBL: 14, aBR: 14, eL: 16, eR: 16, fL: 36, kL: 34, nL: 14, fR: -4, kR: 52, nR: 22 }], [.5, { hx: 12, sx: 16, nx: -8, aFL: 26, aFR: 24, aBL: 18, aBR: 18, eL: 26, eR: 26, fL: 14, kL: 28, fR: 28, kR: 40, nR: 6 }], [.8, { ...STAND }]] },
  punch: { keys: [
    [0, { ...READY, aFL: 70, aFR: 70, aBL: 6, aBR: 6, aTL: 10, aTR: 10, eL: 112, eR: 112, nx: -26, lift: 0 }],
    [.13, { hx: 2, sx: 2, nx: -30, fL: 10, kL: 34, nL: -24, fR: 44, kR: 78, nR: -6, aFL: 128, aFR: 128, eL: 88, eR: 88, lift: .26 }],
    [.24, { hx: 4, sx: 8, nx: -24, fR: 52, kR: 88, aFL: 152, aFR: 152, eL: 14, eR: 14, wL: 0, wR: 0, lift: .46 }],
    [.42, { hx: 8, sx: 14, nx: -10, fL: 20, kL: 34, nL: -10, fR: 30, kR: 48, aFL: 118, aFR: 118, eL: 40, eR: 40, lift: .14 }],
    [.7, { ...STAND, lift: 0 }]] },
  sad: { loop: 1, keys: [[0, { ...STAND, hx: 10, sx: 26, nx: 28, aFL: 34, aFR: 34, aBL: 34, aBR: 34, aTL: 46, aTR: 46, eL: 92, eR: 92, fL: 14, fR: 14, kL: 10, kR: 10 }], [1, { sx: 29 }], [2, { sx: 26 }]] },
  party0: { loop: 1, keys: [
    [0, { ...READY, aFL: 150, aFR: 150, aBL: 30, aBR: 30, eL: 44, eR: 44, nx: -20, lift: 0 }],
    [.2, { hx: -4, sx: -10, nx: -20, fL: 4, fR: -4, kL: 34, kR: 44, nL: -30, nR: -30, aFL: 176, aFR: 172, eL: 14, eR: 14, lift: .26 }],
    [.4, { ...READY, aFL: 150, aFR: 150, aBL: 30, aBR: 30, eL: 44, eR: 44, nx: -20, lift: 0 }], [.6, { fL: 16, fR: 16, kL: 26, kR: 26, hx: 4 }], [.8, { ...READY, aFL: 150, aFR: 150, aBL: 30, aBR: 30, eL: 44, eR: 44, nx: -20 }]] },
  party1: { loop: 1, upper: 1, keys: [[0, { sx: -2, nx: -10, aFL: 20, aFR: 14, aBL: 84, aBR: 88, aTL: 0, aTR: 0, eL: 12, eR: 10 }], [.7, { sx: -4, sz: 8, aBL: 96, aBR: 78 }], [1.4, { sx: -2, sz: 0, aBL: 84, aBR: 88 }], [2.1, { sz: -8, aBL: 78, aBR: 98 }], [2.8, { sz: 0, aBL: 84, aBR: 88 }]] },
  party2: { loop: 1, upper: 1, keys: [[0, { sx: -4, nx: -14, aFR: 168, aBR: 14, eR: 18, aFL: -6, eL: 70 }], [.3, { aFR: 140, eR: 70 }], [.6, { aFR: 168, eR: 18 }]] },
  /* 3: ذراعان مفتوحتان للجمهور، 4: قفزة مع لفة ثم وقفة، 5: عناق */
  party3: { loop: 1, keys: [[0, { ...STAND, bL: 13, bR: 13, sx: -8, nx: -16, aFL: 8, aFR: 8, aBL: 82, aBR: 82, eL: 14, eR: 14, aTL: -20, aTR: -20 }], [.55, { sx: -12, aBL: 94, aBR: 94, nx: -20 }], [1.1, { sx: -8, aBL: 82, aBR: 82, nx: -16 }]] },
  party4: { keys: [
    [0, { ...READY }], [.2, { hx: 20, sx: 16, fL: 52, fR: 52, kL: 84, kR: 84, nL: 26, nR: 26, aFL: -44, aFR: -44, aBL: 20, aBR: 20, eL: 30, eR: 30, lift: 0 }],
    [.36, { hx: -4, sx: -6, nx: -10, fL: 4, fR: -2, kL: 16, kR: 22, nL: -32, nR: -32, aFL: 130, aFR: 130, aBL: 14, aBR: 14, lift: .3 }],
    [.55, { fL: 16, fR: 6, kL: 40, kR: 34, aFL: 168, aFR: 168, lift: .52 }], [.76, { fL: 12, fR: 10, kL: 18, kR: 18, nL: -16, nR: -16, aFL: 70, aFR: 70, aBL: 50, aBR: 50, lift: .16 }],
    [.86, { hx: 12, sx: 10, nx: -10, fL: 32, fR: 32, kL: 48, kR: 48, bL: 22, bR: 22, nL: 14, nR: 14, aFL: -10, aFR: -10, aBL: 42, aBR: 42, eL: 10, eR: 10, lift: 0 }],
    [1.1, { hx: -2, sx: -8, nx: -14, fL: 6, fR: 6, kL: 8, kR: 8, bL: 20, bR: 20, nL: 4, nR: 4, aFL: -24, aFR: -24, aBL: 38, aBR: 38, eL: 8, eR: 8 }]] },
  party5: { loop: 1, keys: [[0, { ...STAND, hx: 9, sx: 8, aFL: 74, aFR: 80, aBL: 26, aBR: 22, aTL: 20, aTR: 20, eL: 52, eR: 48, nx: 4 }], [.3, { kL: 30, kR: 28, fL: 18, fR: 16, sz: 4 }], [.6, { kL: 15, kR: 13, fL: 9, fR: 7, sz: -4 }], [.75, { sz: 0 }]] },
  knee: { keys: [
    [0, { ...READY, fL: 50, kL: 70, fR: 10, kR: 60, aFL: -20, aFR: 20 }],
    [.2, { hx: 6, sx: 6, nx: -10, fL: 26, fR: 18, kL: 100, kR: 104, nL: -20, nR: -24, bL: 9, bR: 9, aFL: 24, aFR: 24, aBL: 60, aBR: 60, eL: 24, eR: 24 }],
    [.42, { hx: -20, sx: -14, nx: -22, fL: 6, fR: 6, kL: 116, kR: 116, nL: -34, nR: -34, aFL: 30, aFR: 30, aBL: 96, aBR: 96, eL: 16, eR: 16 }],
    [1.3, { hx: -12, sx: -10, fL: 2, fR: 2, kL: 108, kR: 108, aFL: 120, aFR: 120, aBL: 44, aBR: 44, eL: 24, eR: 24 }],
    [1.8, { hx: -14, sx: -12, aFL: 134, aFR: 134 }]] },
  /* المراوغات */
  spin: { keys: [[0, { ...READY, aBL: 62, aBR: 62, eL: 34, eR: 34 }], [.16, { fL: 20, kL: 34, fR: 46, kR: 60, hx: 8, sx: 10, sy: 24 }], [.34, { fL: 46, kL: 60, fR: 20, kR: 34, sy: 10 }], [.52, { ...STAND, sy: 0 }]] },
  step: { keys: [
    [0, { hx: 12, sx: 14, nx: 6, fL: 22, kL: 36, nL: 12, bL: 6, fR: 26, kR: 52, nR: -4, bR: -4, aFL: 10, aBL: 46, eL: 40, aFR: -10, aBR: 50, eR: 40 }],
    [.12, { hy: 12, hz: 5, sx: 16, sy: -10, sz: 6, fL: 24, kL: 44, nL: 16, fR: 56, kR: 40, nR: -10, bR: -10, tR: -6 }],
    [.25, { hy: -8, hz: -8, sy: 12, sz: -12, fL: 20, kL: 46, nL: 18, bL: 10, fR: 44, kR: 30, nR: 0, bR: 34, tR: 20, aBL: 60, aBR: 40 }],
    [.38, { hy: 0, hz: 6, sz: 6, fL: 48, kL: 58, nL: 0, bL: 2, fR: 14, kR: 40, nR: 16, bR: 24, tR: 12 }],
    [.56, { ...STAND, hx: 10, sx: 10, sy: 0, sz: 0, hz: 0, fL: 30, kL: 34, fR: -4, kR: 34 }]] },
  /* خداع بالكتف ثم قطع إلى اليسار */
  feint: { keys: [
    [0, { hx: 12, sx: 12, nx: 4, fL: 24, kL: 40, nL: 10, fR: 24, kR: 40, nR: 12, bR: 16, aBL: 44, aBR: 44, eL: 44, eR: 44 }],
    [.13, { hz: 12, sz: 16, hy: -14, sy: -12, fR: 30, kR: 58, nR: 22, bR: 30, tR: 6, fL: 34, kL: 62, bL: -4, aFL: 26, aBL: 58, aFR: -22, aBR: 62 }],
    [.27, { hz: -15, sz: -10, hy: 18, sy: 10, hx: 16, fR: 0, kR: 16, nR: -18, bR: 30, fL: 46, kL: 48, nL: -6, bL: 24, tL: -8, aFL: -18, aBL: 50, aFR: 26, aBR: 44 }],
    [.46, { ...STAND, hx: 10, hz: -3, sz: 0, hy: 0, sy: 0, fL: 10, kL: 26, fR: 34, kR: 60 }]] },
  /* سحب الكرة بأسفل القدم والالتفاف */
  drag: { keys: [
    [0, { hx: 8, sx: 14, nx: 12, fL: 18, kL: 34, nL: 14, fR: 40, kR: 40, nR: 10, aFL: 6, aBL: 52, eL: 36, aFR: 2, aBR: 54, eR: 36 }],
    [.15, { hx: 4, sx: 18, fL: 16, kL: 40, nL: 20, fR: 52, kR: 34, nR: 18, bR: 2 }], [.3, { hy: 16, sx: 12, sy: 14, fL: 10, kL: 34, fR: 4, kR: 48, nR: 6, bR: 12, aFL: -14, aFR: 26 }],
    [.5, { ...STAND, hx: 8, hy: 0, sy: 0, fL: 28, kL: 40, fR: 0, kR: 24 }]] },
  /* تغيير الاتجاه إلى اليسار: غرس القدم اليمنى بعيداً، خفض الجسم، ثم الدفع */
  cut: { keys: [
    [0, { hx: 14, hz: 5, sx: 10, sz: -4, nx: -6, fL: 30, kL: 62, nL: 0, bL: 2, fR: 30, kR: 34, nR: 6, bR: 20, tR: 8, aFL: 14, aBL: 48, eL: 60, aFR: -14, aBR: 56, eR: 50 }],
    [.12, { hx: 20, hz: -11, sx: 12, sz: -8, hy: 10, sy: 6, fR: 36, kR: 66, nR: 24, bR: 34, fL: 40, kL: 78, nL: 0, bL: 8, aFL: -20, aFR: 30 }],
    [.24, { hx: 18, hz: -16, sz: -4, hy: 4, fR: 2, kR: 18, nR: -18, bR: 34, fL: 54, kL: 58, nL: 2, bL: 18, aFL: -34, aFR: 40, eL: 74, eR: 74 }],
    [.36, { hx: 14, hz: -7, sz: 0, hy: 0, sy: 0, fR: 8, kR: 58, bR: 8, tR: 4, fL: 22, kL: 34, nL: 10, bL: 6, aFL: 0, aFR: 14, aBL: 24, aBR: 24 }]] },
  hop: { keys: [
    [0, { hx: 8, sx: 10, nx: -6, fL: 28, kL: 40, nL: 10, fR: 34, kR: 70, aFL: -20, aFR: 26, aBL: 40, aBR: 40, eL: 60, eR: 60, lift: 0 }],
    [.14, { hx: 2, sx: 14, fL: 66, kL: 74, nL: -14, fR: 58, kR: 92, nR: -20, bL: 8, bR: 12, aFL: 46, aFR: 34, aBL: 66, aBR: 70, lift: .34 }],
    [.28, { fL: 60, kL: 52, fR: 44, kR: 86, lift: .38 }], [.42, { hx: 12, fL: 34, kL: 30, nL: 4, fR: 6, kR: 60, aFL: 10, aFR: 0, aBL: 50, aBR: 50, lift: .05 }], [.52, { fL: 24, kL: 44, nL: 14, lift: 0 }]] },
  bump: { keys: [
    [0, { ...READY }], [.12, { hz: -13, sz: -16, hx: 10, sx: 8, nx: 4, fL: 34, kL: 56, bL: 28, nL: 12, fR: 10, kR: 30, bR: 14, aFL: 30, aBL: 74, aFR: 44, aBR: 58, eL: 30, eR: 40 }],
    [.28, { hz: -5, sz: 8, hx: 14, fL: 16, kL: 44, bL: 14, fR: 36, kR: 52, bR: 4, aBL: 48, aBR: 66 }], [.46, { ...STAND, hz: 0, sz: 0 }]] },
  /* لمستان: تدفع قدم الكرة إلى الأخرى وتنطلق بها. الجسم يميل عكس الجهة ثم معها */
  double: { keys: [[0, { ...READY, aBL: 46, aBR: 40 }], [.1, { hx: 8, sx: 12, hz: -7, fR: 26, bR: 26, kR: 44, fL: 24, kL: 40, sy: 12, aBL: 58, aBR: 52, eL: 40, eR: 40 }], [.24, { hz: 9, sy: -14, fR: 40, bR: -4, kR: 48, fL: 8, bL: 20, kL: 26, sx: 14 }], [.42, { ...STAND, sx: 10 }]] },
  /* قوس قزح: الكرة بين القدمين تصعد خلف الظهر وفوق الرأس، والجسم ينحني إلى الأمام */
  rainbow: { keys: [[0, { ...READY }], [.1, { hx: 12, sx: 20, fL: 30, kL: 44, fR: 6, kR: 30, aBL: 40, aBR: 40 }], [.22, { hx: 22, sx: 30, nx: -8, fR: -26, kR: 98, nR: 20, fL: 22, kL: 26, aFL: -24, aFR: -24, aBL: 64, aBR: 64, eL: 30, eR: 30 }], [.34, { hx: 14, sx: 16, nx: -26, fR: 10, kR: 60, fL: 14, kL: 24 }], [.5, { ...STAND, nx: -14 }]] },
  /* تسديدة وهمية: ساق تتأرجح للخلف ثم تتوقف فوق الكرة */
  fake: { keys: [[0, { ...STAND, aBL: 30, aBR: 24 }], [.15, { hx: 4, sx: 8, sy: -18, fR: -26, kR: 74, nR: 24, fL: 14, kL: 26, aBL: 66, aFL: 24, aBR: 34, aFR: -20 }], [.27, { sy: 6, sx: 14, fR: 24, kR: 40, nR: 8, fL: 18, kL: 32 }], [.46, { ...STAND }]] },
  /* دحرجة الكرة بأسفل القدم اليمنى من اليمين إلى اليسار، والجسم فوقها */
  sole: { keys: [[0, { hx: 6, sx: 12, nx: 16, fL: 16, kL: 32, nL: 14, bL: 8, fR: 40, bR: 22, tR: 10, kR: 46, nR: 12, aFL: 8, aBL: 50, eL: 38, aFR: 0, aBR: 48, eR: 38 }], [.13, { hz: 5, sz: 7, fR: 44, bR: 10, kR: 48, nR: 16, kL: 38, aBL: 58 }], [.28, { hz: -7, sz: -8, hy: 8, fR: 42, bR: -14, kR: 46, nR: 12, fL: 12, kL: 34, bL: 16, aBR: 58 }], [.46, { ...STAND, hz: 0, sz: 0, hy: 0, fL: 28, kL: 40, fR: 2, kR: 30 }]] },
  /* بين القدمين: دفعة قصيرة بباطن القدم، ثم التفاف الكتف حول المدافع */
  nut: { keys: [[0, { hx: 12, sx: 14, nx: 10, fL: 20, kL: 34, nL: 12, fR: 4, kR: 50, tR: 30, aFL: 20, aBL: 44, eL: 44, aFR: -18, aBR: 40, eR: 44 }], [.1, { hy: 8, fL: 14, kL: 28, fR: 36, kR: 22, tR: 48, nR: 8, aFL: -4, aFR: 14 }], [.24, { hx: 16, hy: -14, hz: -9, sx: 14, sy: -18, sz: -8, fR: 46, kR: 44, tR: 14, fL: -12, kL: 40, aFL: -26, aFR: 30, aBL: 38, aBR: 58 }], [.44, { ...STAND, hx: 12, sx: 10, hy: 0, sy: 0, hz: 0, sz: 0, fL: 34, kL: 48, fR: -6, kR: 30 }]] },
  /* تعثر: دفعة من الجانب، ثم خطوتان واسعتان والجذع يسبق القدمين والذراعان تبحثان عن التوازن */
  stumble: { keys: [
    [0, { ...READY }], [.14, { hx: 26, hz: -14, sx: 24, sz: -14, nx: -22, fL: 58, kL: 62, bL: 26, nL: 0, fR: -8, kR: 44, bR: 10, nR: -14, aFL: 58, aBL: 70, eL: 30, aFR: -30, aBR: 78, eR: 24 }],
    [.34, { hx: 34, hz: 6, sx: 26, sz: 8, nx: -28, fL: 10, kL: 34, bL: 12, nL: -12, fR: 78, kR: 78, bR: 16, nR: 6, aFL: -28, aBL: 72, aFR: 64, aBR: 62 }],
    [.55, { hx: 22, hz: -4, sx: 18, sz: -3, nx: -16, fL: 60, kL: 64, bL: 14, nL: 6, fR: 4, kR: 36, bR: 10, nR: -8, aFL: 26, aBL: 52, aFR: -12, aBR: 50 }], [.8, { ...STAND, hx: 10, hz: 0, sx: 9, sz: 0 }]] },
  thigh: { keys: [[0, { ...STAND, aBL: 34, aBR: 34 }], [.1, { hx: -4, sx: 2, nx: 20, fR: 74, kR: 84, nR: 18, fL: 8, kL: 14, aBL: 52, aBR: 46, eL: 36, eR: 36 }], [.24, { hx: 2, sx: 10, nx: 20, fR: 46, kR: 62, fL: 12, kL: 20 }], [.44, { ...STAND }]] },
  cushion: { keys: [[0, { ...STAND, nx: -6, aBL: 34, aBR: 34, eL: 46, eR: 46 }], [.08, { hx: -6, sx: -12, nx: -16, kL: 30, kR: 30, fL: 18, fR: 14, aBL: 56, aBR: 56 }], [.22, { sx: 4, nx: 8, kL: 36, kR: 34, fL: 22, fR: 20 }], [.44, { ...STAND, nx: 16 }]] },
  trap: { keys: [[0, { ...STAND, aBL: 28, aBR: 24 }], [.09, { sx: 10, nx: 18, fR: 34, bR: 16, tR: 40, kR: 34, nR: -8, fL: 10, kL: 22, aBL: 46, aBR: 34 }], [.2, { sx: 12, nx: 18, fR: 18, bR: 12, tR: 34, kR: 32, fL: 12, kL: 24 }], [.4, { ...STAND, nx: 12 }]] },
  chest: { keys: [
    [0, { ...STAND, hx: 2, sx: -8, nx: 10, aBL: 40, aBR: 40, eL: 50, eR: 50 }], [.1, { hx: -8, sx: -20, nx: 22, fL: 24, fR: 18, kL: 38, kR: 34, nL: 6, nR: 8, aFL: -14, aFR: -14, aBL: 60, aBR: 60 }],
    [.26, { hx: 6, sx: 14, nx: 18, fL: 20, kL: 28, fR: 28, kR: 40, aFL: 4, aFR: 4, aBL: 40, aBR: 40 }], [.46, { ...STAND }]] },
  /* ---- أشكال أخرى للحركات الأكثر تكراراً: يختار المحرّك بينها حسب السرعة والموقف (VARY في AnimationBlending.js) ---- */
  /* تمريرة أثناء الجري: الخطوة لا تنقطع، والساق تتابع إلى الخطوة التالية */
  passb: { keys: [
    [0, { ...STAND, hx: 12, hy: -14, sx: 8, sy: 16, nx: 10, fL: 40, kL: 34, nL: 4, fR: -24, kR: 70, nR: -14, tR: 24, bR: 6, aFL: 40, aBL: 28, eL: 60, aFR: -38, aBR: 26, eR: 56 }],
    [.13, { hx: 10, hy: 8, sy: -8, nx: 14, fL: 8, kL: 22, nL: 10, fR: 30, kR: 26, nR: 2, tR: 46, bR: 4, aFL: -6, aBL: 34, aFR: 10 }],
    [.26, { hy: 20, sy: -16, nx: 4, fL: -18, kL: 20, nL: -8, fR: 58, kR: 34, nR: 0, tR: 24, aFL: -36, aFR: 34 }],
    [.44, { hx: 10, hy: 4, sx: 8, sy: -2, nx: 0, fL: -14, kL: 58, nL: -20, fR: 26, kR: 20, nR: 6, tR: 8, aFL: -22, aFR: 20, eL: 66, eR: 66 }]] },
  /* نقرة قصيرة من الوقوف */
  passc: { keys: [
    [0, { ...STAND, hx: 4, sx: 8, nx: 18, fL: 16, kL: 22, fR: -4, kR: 34, tR: 44, bR: 10, aBL: 24, aBR: 20 }], [.13, { sy: -2, fR: 22, kR: 18, nR: 6, tR: 56, bR: 8 }],
    [.22, { fR: 30, kR: 14, tR: 46, aFL: -6, aFR: 12 }], [.44, { ...STAND }]] },
  /* لمسة واحدة: الساق تلاقي الكرة من الجانب والجذع يميل عنها */
  passd: { keys: [
    [0, { ...STAND, hx: 4, hz: 4, sx: 10, sz: 5, nx: 16, fL: 18, kL: 30, fR: 6, kR: 44, bR: 26, tR: 40, aFL: 16, aBL: 46, eL: 36, aFR: -14, aBR: 42, eR: 34 }],
    [.13, { hy: 16, hz: 6, sy: -10, sz: 6, fR: 36, kR: 20, bR: 20, tR: 50, nR: 10 }], [.25, { hy: 26, hz: 2, sy: -22, sz: 0, fR: 42, kR: 26, bR: -8, tR: 30, aFL: -16, aFR: 22 }],
    [.44, { ...STAND, hy: 4, sy: 0, hz: 0, sz: 0, fR: 18, kR: 26, bR: 4 }]] },
  /* عرضية أثناء الجري: الجسم يلتف حول الكرة */
  loftb: { keys: [
    [0, { ...STAND, hx: -2, hy: -30, hz: -6, sx: 4, sy: 26, nx: 10, fL: 34, kL: 26, nL: -4, bL: 10, fR: -28, kR: 92, nR: -30, bR: 18, tR: 14, aFL: 30, aBL: 70, eL: 22, aFR: -36, aBR: 44, eR: 30 }],
    [.1, { hy: -12, sy: 10, fL: 22, kL: 30, nL: 8, fR: 2, kR: 84, bR: 20 }],
    [.18, { hx: -8, hy: 14, hz: -12, sx: 10, sy: -8, nx: 16, fL: 10, kL: 22, fR: 40, kR: 22, nR: -22, bR: 14, tR: 26, aFL: 0, aBL: 76 }],
    [.3, { hx: -4, hy: 36, hz: -6, sx: 16, sy: -28, fL: 0, kL: 14, nL: -8, fR: 82, kR: 14, bR: -8, tR: 10, aFL: -36, aBL: 48, aFR: 44, aBR: 36 }],
    [.44, { hy: 26, hz: 0, sy: -14, fL: 8, kL: 26, fR: 56, kR: 44, bR: -2, aBL: 30, aFR: 20 }], [.58, { ...STAND, hy: 4, sy: 0, fR: 22, kR: 28 }]] },
  /* الاستلام: خارج القدم أثناء الجري، وأسفلها، واستلام مفتوح يلتف معه الحوض */
  trapo: { keys: [[0, { ...STAND, hx: 8, aBL: 34, aBR: 34, eL: 50, eR: 50 }], [.09, { hz: -6, sx: 12, sz: -6, nx: 18, fR: 36, bR: 22, tR: -20, kR: 40, nR: -14, fL: 14, kL: 28, aBL: 50, aBR: 44 }], [.2, { fR: 30, bR: 28, tR: -10, kR: 30 }], [.4, { ...STAND, hz: 0, sz: 0, nx: 12 }]] },
  traps: { keys: [[0, { ...STAND, aBL: 26, aBR: 26 }], [.09, { hx: -2, sx: 8, nx: 22, fR: 44, kR: 52, nR: 26, bR: 6, tR: 8, fL: 8, kL: 18, aBL: 40, aBR: 40 }], [.22, { fR: 38, kR: 50, nR: 20 }], [.4, { ...STAND, nx: 12 }]] },
  trapt: { keys: [[0, { ...STAND, hy: 10, sy: 14, aBL: 30, aBR: 34 }], [.09, { hy: 24, sx: 10, sy: 20, nx: 16, fR: 22, bR: 30, tR: 50, kR: 30, fL: 14, kL: 30, aBL: 40, aBR: 52 }], [.22, { hy: 16, sy: 4, fR: 10, bR: 24 }], [.4, { ...STAND, hy: 0, sy: 0, nx: 10 }]] },
  /* تغيير الاتجاه: كبح وعودة، وبالكرة بخارج القدم، وخطوتان قصيرتان */
  cutb: { keys: [
    [0, { hx: -4, sx: 12, nx: -4, fL: 40, kL: 50, nL: 8, bL: 6, fR: 52, kR: 30, nR: -8, bR: 12, aFL: -10, aBL: 56, eL: 50, aFR: 26, aBR: 56, eR: 50 }],
    [.13, { hx: 6, hy: 16, hz: -8, sx: 18, sy: 14, fR: 56, kR: 72, nR: 12, bR: 20, fL: 62, kL: 96, nL: 10, bL: 14, aBL: 66, aBR: 66 }], [.25, { hx: 20, hy: 10, hz: -14, sy: 4, fR: 10, kR: 26, nR: -16, bR: 30, fL: 58, kL: 62, bL: 16, aFL: -30, aFR: 38 }],
    [.36, { hx: 14, hz: -7, sx: 12, sy: 0, hy: 0, fR: 8, kR: 58, bR: 8, tR: 4, fL: 22, kL: 34, nL: 10, bL: 6, aFL: 0, aFR: 14, aBL: 24, aBR: 24 }]] },
  cutc: { keys: [
    [0, { hx: 10, hz: 10, sx: 14, sz: 10, nx: 10, fL: 26, kL: 44, bL: 2, fR: 22, kR: 50, nR: 12, bR: 10, aFL: -8, aBL: 44, eL: 44, aFR: 14, aBR: 60, eR: 44 }],
    [.12, { hx: 14, hz: 4, sz: 12, fL: 44, bL: 26, kL: 48, nL: -4, tL: -16, fR: 20, kR: 62, nR: 22, bR: 22 }], [.24, { hx: 18, hz: -14, sz: -8, fL: 30, bL: 26, kL: 34, tL: 0, fR: -6, kR: 20, nR: -20, bR: 26, aFL: 26, aFR: -28 }],
    [.36, { hx: 14, hz: -7, sz: 0, nx: 0, fR: 8, kR: 58, bR: 8, fL: 22, kL: 34, nL: 10, bL: 6, aFL: 0, aFR: 14, aBL: 24, aBR: 24 }]] },
  cutd: { keys: [
    [0, { hx: 10, sx: 10, nx: -4, fL: 34, kL: 54, nL: 4, fR: 18, kR: 44, nR: 8, bR: 10, aFL: -16, aBL: 34, eL: 70, aFR: 20, aBR: 40, eR: 70 }], [.1, { hz: -6, fR: 34, kR: 50, bR: 22, nR: 16, fL: 20, kL: 60, bL: 4 }],
    [.2, { hz: -10, fL: 44, kL: 44, bL: 20, nL: 4, fR: 4, kR: 30, bR: 26, nR: -14, aFL: 24, aFR: -20 }], [.36, { hx: 12, hz: -5, fR: 8, kR: 56, bR: 8, fL: 22, kL: 34, nL: 10, bL: 6, aFL: 0, aFR: 10, aBL: 24, aBR: 24 }]] },
  /* الاحتكاك: يثبت بكتفه وساعده، ويترنح خطوة */
  bumpb: { keys: [[0, { ...READY }], [.1, { hx: 12, hz: -7, sx: 12, sz: 9, nx: -4, fL: 40, kL: 54, bL: 24, fR: 26, kR: 50, bR: 24, aFL: 20, aBL: 62, eL: 88, aFR: 10, aBR: 44, eR: 60 }], [.26, { hz: -3, sz: 4, fL: 26, kL: 40, fR: 40, kR: 56, aBL: 50 }], [.46, { ...STAND, hz: 0, sz: 0 }]] },
  bumpc: { keys: [[0, { ...READY }], [.12, { hx: 6, hz: -16, sx: 14, sz: -8, fR: 26, kR: 30, bR: -14, fL: 18, kL: 40, bL: 22, aFL: 10, aBL: 88, eL: 20, aFR: 20, aBR: 30, eR: 50 }], [.27, { hz: -6, sz: -4, fL: 44, kL: 52, bL: 26, fR: 4, kR: 26, bR: 10, aBL: 60, aBR: 50 }], [.46, { ...STAND, hz: 0, sz: 0 }]] },
  /* السقوط: على الجنب، وعلى اليدين والركبتين */
  fallb: { keys: [
    [0, { ...STAND, hx: 8 }], [.16, { hx: 10, hz: -24, sz: -14, fL: 44, kL: 60, fR: 20, kR: 40, bR: 20, aBL: 70, aBR: 60, eL: 30, eR: 30 }], [.34, { hx: 14, hz: -72, sz: -6, fL: 40, kL: 66, bL: 4, fR: 24, kR: 40, bR: 4, aFL: 70, aBL: 6, eL: 50, aFR: 86, aBR: -4, eR: 60 }],
    [.66, { hz: -78, fL: 52, kL: 84, fR: 30, kR: 60, bL: -4 }], [.92, { hx: 44, hz: -16, sx: 26, sz: 0, nx: -20, fL: 92, kL: 116, fR: 58, kR: 100, bR: 8, aFL: 64, aFR: 50, aBL: 24, aBR: 24, eL: 24, eR: 24 }], [1.2, { ...STAND, hz: 0 }]] },
  trip: { keys: [
    [0, { ...STAND, hx: 20, sx: 16, fL: 50, kL: 50, fR: -16, kR: 60, aFL: 50, aFR: -20, aBL: 40, aBR: 40 }], [.16, { hx: 44, sx: 10, nx: -30, fL: 30, kL: 60, nL: -20, fR: 4, kR: 70, nR: -30, aFL: 96, aFR: 90, aBL: 20, aBR: 20, eL: 30, eR: 30 }],
    [.32, { hx: 76, sx: 4, nx: -34, fL: 44, kL: 86, fR: 30, kR: 70, aFL: 112, aFR: 108, eL: 40, eR: 40 }], [.6, { hx: 70, fL: 66, kL: 104, fR: 48, kR: 92, aFL: 100, aFR: 98, eL: 22, eR: 22 }],
    [.84, { hx: 46, sx: 22, nx: -20, fL: 96, kL: 112, nL: 4, fR: 30, kR: 90, aFL: 66, aFR: 60 }], [1.1, { ...STAND }]] },
  /* ---- الدفاع: يسد التسديدة بجسمه ويداه خلف ظهره، ويمد ساقه ليقطع تمريرة ---- */
  block: { keys: [
    [0, { ...READY }], [.1, { hx: 6, hy: 14, hz: 4, sx: 10, sy: 10, nx: 4, fL: 30, kL: 54, nL: 16, bL: 12, fR: 34, kR: 20, nR: 4, bR: 30, tR: 20, aFL: -34, aBL: 14, eL: 62, aFR: -34, aBR: 14, eR: 62 }], [.26, { fR: 40, bR: 36, kR: 10 }], [.55, { ...STAND, hy: 0, hz: 0, sy: 0 }]] },
  stretch: { keys: [
    [0, { ...READY }], [.12, { hx: 14, hz: -4, sx: 18, nx: -8, fL: 44, kL: 74, nL: 24, fR: 74, kR: 16, nR: 8, bR: 12, tR: 10, aFL: 40, aBL: 60, eL: 30, aFR: -30, aBR: 56, eR: 30 }], [.24, { fR: 78, kR: 10 }], [.5, { ...STAND, hz: 0 }]] },
  /* الحائط: اليدان تحميان الجسم، ثم قفزة مستقيمة مع التسديدة */
  wall: { upper: 1, loop: 1, keys: [[0, { sx: 8, nx: -6, aFL: 24, aFR: 24, aBL: 6, aBR: 6, aTL: 44, aTR: 44, eL: 40, eR: 40 }], [1.2, { sx: 10 }], [2.4, { sx: 8 }]] },
  walljump: { keys: [
    [0, { ...READY, aFL: 24, aFR: 24, aBL: 6, aBR: 6, aTL: 44, aTR: 44, eL: 40, eR: 40, lift: 0 }], [.11, { hx: 18, fL: 46, fR: 46, kL: 74, kR: 74, nL: 22, nR: 22, bL: 6, bR: 6 }], [.24, { hx: 0, sx: 0, nx: -10, fL: 4, fR: 2, kL: 10, kR: 12, nL: -34, nR: -34, lift: .28 }],
    [.34, { lift: .36 }], [.48, { fL: 14, fR: 12, kL: 18, kR: 18, nL: -14, nR: -14, lift: .08 }], [.56, { hx: 12, sx: 8, fL: 34, fR: 34, kL: 52, kR: 52, nL: 14, nR: 14, lift: 0 }], [.72, { ...STAND }]] },
  /* المقصية: ظهره إلى المرمى، ينقلب في الهواء وساقاه تتبادلان، ثم يهبط على ظهره وينهض */
  bike: { keys: [
    [0, { ...READY, hx: 2, aFL: -20, aFR: -20, aBL: 40, aBR: 40, eL: 30, eR: 30, lift: 0 }], [.12, { hx: -30, sx: -4, nx: 10, fL: 74, kL: 66, nL: -10, fR: 4, kR: 50, nR: -20, bL: 6, bR: 6, aBL: 60, aBR: 60, lift: .3 }],
    [.22, { hx: -60, sx: 6, nx: 20, fL: 96, kL: 34, fR: 36, kR: 84, lift: .62 }], [.3, { hx: -78, sx: 14, nx: 26, fL: 46, kL: 40, fR: 116, kR: 12, nR: -30, aFL: -30, aFR: -30, aBL: 80, aBR: 80, lift: .8 }],
    [.42, { hx: -88, sx: 16, nx: 30, fL: 58, kL: 60, fR: 92, kR: 36, aFL: -52, aFR: -52, lift: .42 }], [.56, { hx: -86, sx: 14, nx: 34, fL: 50, kL: 84, fR: 44, kR: 72, aFL: -14, aFR: -14, aBL: 66, aBR: 66, lift: 0 }],
    [.86, { hx: -66, sx: 34, nx: 30, fL: 64, kL: 100, fR: 60, kR: 96, aFL: -44, aFR: -44, aBL: 34, aBR: 34, eL: 20, eR: 20 }], [1.16, { hx: 26, sx: 30, nx: -6, fL: 100, kL: 118, nL: 8, fR: 74, kR: 104, aFL: 46, aFR: 40, aBL: 16, aBR: 16 }], [1.5, { ...STAND }]] },
  /* ---- حين يتوقف اللعب ---- */
  hips: { upper: 1, keys: [[0, { sx: 4, nx: 0, aFL: 6, aFR: 6, aBL: 14, aBR: 14, aTL: 12, aTR: 12, eL: 26, eR: 26 }], [.45, { sx: 0, nx: 2, aFL: -22, aFR: -22, aBL: 50, aBR: 50, aTL: 66, aTR: 66, eL: 92, eR: 92 }], [1.4, { sx: 3, sz: 2 }], [2.4, { sx: 0, sz: -2 }], [3, { sz: 0 }], [3.4, { sx: 5, aFL: 6, aFR: 3, aBL: 12, aBR: 13, aTL: 12, aTR: 14, eL: 24, eR: 28 }]] },
  puff: { keys: [[0, { ...STAND }], [.5, { hx: 44, sx: 34, nx: -16, fL: 66, kL: 46, nL: 6, fR: 64, kR: 44, bL: 14, bR: 14, aFL: 56, aFR: 56, aBL: 14, aBR: 14, eL: 10, eR: 10 }], [1.1, { sx: 38 }], [1.7, { sx: 33 }], [2.3, { sx: 38, nx: -24 }], [2.9, { sx: 34 }], [3.6, { ...STAND }]] },
  point: { upper: 1, keys: [[0, { sx: 4, aFR: 6, aBR: 14, aTR: 12, eR: 26, aFL: 6, aBL: 14, eL: 26 }], [.24, { sx: 2, aFR: 88, aBR: 26, aTR: 0, eR: 6 }], [.55, { aFR: 78, aBR: 40, eR: 24 }], [.8, { aFR: 90, aBR: 46, eR: 4 }], [1.35, { aFR: 86 }], [1.8, { aFR: 6, aBR: 14, aTR: 12, eR: 28 }]] },
  sorry: { upper: 1, keys: [[0, { sx: 6, nx: 4, aFL: 6, aBL: 14, aTL: 0, eL: 26, aFR: 4, aBR: 14, eR: 26 }], [.28, { aFL: 132, aBL: 24, eL: 34 }], [1, { aFL: 126 }], [1.5, { sx: 5, aFL: 8, aBL: 12, aTL: 12, eL: 26 }]] },
  socks: { keys: [[0, { ...STAND }], [.5, { hx: 40, sx: 40, nx: -6, fL: 74, kL: 78, nL: 10, fR: 12, kR: 40, nR: 10, aFL: 78, aFR: 84, eL: 14, eR: 14 }], [.9, { sx: 34, aFL: 62, aFR: 68, eL: 34, eR: 34 }], [1.2, { sx: 40, aFL: 78, aFR: 84, eL: 14, eR: 14 }], [1.6, { sx: 34, aFL: 62, aFR: 66, eL: 36, eR: 36 }], [2.4, { ...STAND }]] },
  /* ---- إشارات الحكم: خطأ، ركلة جزاء، إتاحة فرصة، هدف، ركنية، غير مباشرة ---- */
  sigfoul: { upper: 1, keys: [[0, { sx: 4, aFL: 8, aBL: 12, eL: 30, aFR: 6, aBR: 12, eR: 28 }], [.14, { nx: 2, aFL: 58, aBL: 10, aTL: 40, eL: 128 }], [.5, {}], [.75, { sx: 0, nx: -4, aFL: 6, aBL: 14, aTL: 10, eL: 30, aFR: 90, aBR: 16, aTR: 0, eR: 4 }], [1.7, { aFR: 88 }], [2.1, { sx: 4, aFR: 6, aBR: 12, aTR: 12, eR: 28 }]] },
  sigpen: { upper: 1, keys: [[0, { sx: 4, aFL: 8, aBL: 12, eL: 30, aFR: 6, aBR: 12, eR: 28 }], [.14, { nx: 2, aFL: 58, aBL: 10, aTL: 40, eL: 128 }], [.5, {}], [.75, { sx: 12, nx: 10, aFL: 6, aBL: 14, aTL: 10, eL: 30, aFR: 56, aBR: 10, aTR: 0, eR: 3 }], [2, { aFR: 52 }], [2.4, { sx: 4, nx: 0, aFR: 6, aBR: 12, aTR: 12, eR: 28 }]] },
  sigadv: { upper: 1, keys: [[0, { sx: 6, aFL: 20, aFR: 20, aBL: 14, aBR: 14, aTL: 0, aTR: 0, eL: 50, eR: 50 }], [.22, { aFL: 74, aFR: 74, aBL: 22, aBR: 22, eL: 10, eR: 10 }], [.55, { aFL: 104, aFR: 104 }], [.85, { aFL: 78, aFR: 78 }], [1.15, { aFL: 104, aFR: 104 }], [1.5, { aFL: 10, aFR: 10, aBL: 12, aBR: 12, eL: 40, eR: 40 }]] },
  siggoal: { upper: 1, keys: [[0, { sx: 4, aFR: 6, aBR: 12, eR: 28 }], [.3, { sx: 0, aFR: 82, aBR: 12, aTR: 0, eR: 4 }], [1.8, { aFR: 80 }], [2.2, { sx: 4, aFR: 6, aTR: 12, eR: 28 }]] },
  sigcorner: { upper: 1, keys: [[0, { sx: 4, aFR: 6, aBR: 12, eR: 28 }], [.3, { sx: 0, nx: -8, aFR: 122, aBR: 22, aTR: 0, eR: 4 }], [1.3, { aFR: 118 }], [1.7, { sx: 4, nx: 0, aFR: 6, aBR: 12, aTR: 12, eR: 28 }]] },
  sigind: { upper: 1, keys: [[0, { sx: 4, aFL: 8, aBL: 12, eL: 30, aFR: 6, aBR: 12, eR: 28 }], [.14, { aFL: 58, aBL: 10, aTL: 40, eL: 128 }], [.5, {}], [.75, { sx: 0, aFL: 6, aBL: 14, aTL: 10, eL: 30, aFR: 172, aBR: 10, aTR: 0, eR: 6 }], [2.4, {}], [2.8, { sx: 4, aFR: 6, aBR: 12, aTR: 12, eR: 28 }]] },
  /* ---- احتفالات أخرى: قبضة أثناء الجري، ذراعان إلى السماء، يهز الطفل، يده عند أذنه، انزلاق على البطن ---- */
  party6: { loop: 1, upper: 1, keys: [[0, { sx: 4, nx: -6, aFR: 40, aBR: 20, aTR: 0, eR: 118, aFL: -8, aBL: 24, eL: 74 }], [.2, { sx: -4, aFR: 118, aBR: 26, eR: 66 }], [.42, { sx: 12, nx: 2, aFR: 34, eR: 122 }], [.8, { sx: 4, nx: -6, aFR: 40, eR: 118 }]] },
  party7: { loop: 1, keys: [[0, { ...STAND, sx: -8, nx: -28, aFL: 158, aFR: 158, aBL: 22, aBR: 22, aTL: 0, aTR: 0, eL: 12, eR: 12 }], [.8, { sx: -10, aFL: 166, aFR: 164, kL: 20, kR: 18 }], [1.6, { sx: -8, aFL: 158, aFR: 158, kL: 15, kR: 13 }]] },
  party8: { loop: 1, keys: [[0, { ...STAND, sx: 8, nx: 14, aFL: 52, aFR: 46, aBL: 14, aBR: 14, aTL: 44, aTR: 44, eL: 84, eR: 88 }], [.45, { sz: 11, hz: 4, sy: 10, kL: 22, kR: 10 }], [.9, { sz: 0, hz: 0, sy: 0, kL: 15, kR: 13 }], [1.35, { sz: -11, hz: -4, sy: -10, kL: 10, kR: 22 }], [1.8, { sz: 0, hz: 0, sy: 0, kL: 15, kR: 13 }]] },
  party9: { loop: 1, keys: [[0, { ...STAND, sx: 2, sz: -6, nx: 0, aFR: 58, aBR: 62, aTR: 0, eR: 138, aFL: -22, aBL: 46, aTL: 62, eL: 92 }], [.9, { sz: -10, hz: -3 }], [1.8, { sz: -6, hz: 0 }]] },
  belly: { keys: [
    [0, { ...READY, hx: 26, sx: 10, aFL: -30, aFR: -30, aBL: 22, aBR: 22, lift: 0 }], [.16, { hx: 56, sx: -6, nx: -30, fL: 10, kL: 40, nL: -20, fR: -16, kR: 40, nR: -30, aFL: 96, aFR: 92, aBL: 40, aBR: 40, eL: 20, eR: 20, lift: .3 }],
    [.36, { hx: 86, sx: -10, nx: -40, fL: -4, kL: 26, bL: 10, fR: -8, kR: 34, bR: 10, nL: -34, nR: -34, aFL: 120, aFR: 118, aBL: 64, aBR: 64, lift: 0 }], [.8, { aFL: 128, aFR: 126, aBL: 78, aBR: 78, eL: 10, eR: 10, kL: 40, kR: 14 }], [1.5, { nx: -46, kL: 14, kR: 44 }], [2.2, { kL: 40, kR: 14 }], [3, { kL: 20, kR: 20 }]] },
  /* ---- التسديد بأشكاله (2.23): برأس القدم، وبخارجها، ورابونا، وبالكعب، وهو يسقط، وإبعاد تحت الضغط. لحظة الضرب في HIT ---- */
  toe: { keys: [
    [0, { ...STAND, hx: 10, hy: -6, sx: 12, sy: 8, nx: 12, fL: 38, kL: 44, nL: 14, fR: -12, kR: 56, nR: 10, bR: 4, tR: 4, aFL: 26, aBL: 42, eL: 48, aFR: -26, aBR: 38, eR: 48 }],
    [.14, { hx: 6, hy: 10, sx: 16, sy: -6, nx: 12, fL: 24, kL: 40, nL: 16, fR: 44, kR: 12, nR: 14, tR: 2, bR: 2, aFL: -4, aBL: 50, aFR: 10 }],
    [.24, { hy: 14, sy: -10, fR: 54, kR: 24, nR: 10, fL: 20, kL: 38 }], [.36, { fR: 34, kR: 50, nR: 4, fL: 18, kL: 32 }], [.5, { ...STAND, hy: 0, sy: 0, fR: 18, kR: 28 }]] },
  trivela: { keys: [
    [0, { ...STAND, hx: 4, hy: 10, hz: -4, sx: 6, sy: -4, sz: -4, nx: 14, fL: 38, kL: 32, nL: 6, fR: -26, kR: 88, nR: -30, tR: -14, bR: 4, aFL: 26, aBL: 62, eL: 28, aFR: -34, aBR: 36, eR: 38 }],
    [.18, { hx: -4, hy: -4, hz: -8, sx: 12, sy: 6, sz: -8, nx: 20, fL: 8, kL: 24, nL: 10, fR: 34, kR: 24, nR: -38, tR: -36, bR: -4, aFL: 2, aBL: 72, aFR: 2, aBR: 48 }],
    [.3, { hx: -8, hy: -20, hz: -8, sx: 18, sy: 14, fL: 2, kL: 12, fR: 74, kR: 18, nR: -32, tR: -30, bR: 26, aFL: -18, aBL: 56, aFR: 34, aBR: 60 }],
    [.44, { hy: -14, hz: -3, sy: 8, sz: -3, fR: 52, kR: 44, bR: 22, tR: -12, fL: 12, kL: 24, aBL: 36, aBR: 40 }], [.6, { ...STAND, hy: 0, hz: 0, sy: 0, sz: 0, fR: 22, kR: 28 }]] },
  rabona: { keys: [
    [0, { ...STAND, hx: 6, hy: 14, hz: 6, sx: 8, sy: -10, nx: 16, fL: 34, kL: 34, nL: 8, bL: -2, fR: -30, kR: 84, nR: -20, bR: 6, tR: 10, aFL: 10, aBL: 74, eL: 22, aFR: -14, aBR: 70, eR: 24 }],
    [.1, { hx: 8, hy: 24, hz: 10, sz: 8, fL: 30, kL: 46, nL: 16, fR: -26, kR: 76, bR: -16, aBL: 86, aBR: 80 }],
    [.19, { hx: 10, hy: 30, hz: 12, sx: 14, sy: -26, sz: 12, nx: 22, fL: 34, kL: 52, nL: 20, bL: -2, fR: -2, kR: 40, nR: -26, bR: -34, tR: 16, aFL: 24, aBL: 84, aFR: -30, aBR: 76 }],
    [.32, { hx: 8, hy: 40, sy: -34, fR: 14, kR: 22, bR: -42, tR: 12, fL: 26, kL: 40, aFL: 36, aFR: -44 }],
    [.46, { hx: 8, hy: 20, hz: 4, sy: -14, sz: 4, fR: 30, kR: 56, bR: -14, fL: 14, kL: 28, aBL: 50, aBR: 50 }], [.66, { ...STAND, hy: 0, hz: 0, sy: 0, sz: 0, fR: 18, kR: 26 }]] },
  bheel: { keys: [
    [0, { ...STAND, hx: 14, sx: 14, nx: 18, fL: 30, kL: 40, nL: 14, fR: 46, kR: 34, nR: 4, tR: 4, aFL: -10, aBL: 48, eL: 34, aFR: 28, aBR: 48, eR: 30 }],
    [.07, { fR: 40, kR: 14, nR: 10, sy: 8, ny: 12 }], [.13, { hx: 20, sx: 20, sy: 20, ny: 34, fL: 24, kL: 40, fR: 8, kR: 42, nR: 18 }],
    [.22, { hx: 26, sx: 24, sy: 26, ny: 44, fR: -26, kR: 92, nR: 10, aFL: 26, aFR: -34, aBR: 58 }], [.36, { hx: 14, sy: 12, ny: 20, fR: -4, kR: 60 }], [.5, { ...STAND, sy: 0, ny: 0, fR: 14, kR: 28 }]] },
  offshot: { keys: [
    [0, { ...STAND, hx: 0, hy: -16, hz: -12, sx: 4, sy: 18, sz: -10, nx: 14, fL: 38, kL: 36, nL: 6, bL: 14, fR: -20, kR: 84, nR: -28, bR: 14, aFL: 34, aBL: 84, eL: 22, aFR: -32, aBR: 56, eR: 30 }],
    [.19, { hx: -16, hy: 8, hz: -28, sx: 10, sy: -4, sz: -14, nx: 20, fL: 16, kL: 38, bL: 14, fR: 48, kR: 22, nR: -36, bR: 22, aFL: 0, aBL: 92, eL: 12, aFR: 8, aBR: 70 }],
    [.34, { hx: -26, hy: 24, hz: -56, sx: 20, sy: -20, sz: -14, nx: 6, fL: 26, kL: 56, fR: 82, kR: 20, bR: 14, aFL: -26, aBL: 72, eL: 20, aFR: 40, aBR: 64, lift: .04 }],
    [.5, { hx: -22, hy: 20, hz: -76, sx: 26, sz: -4, nx: 10, fL: 44, kL: 78, fR: 62, kR: 44, bR: 8, aFL: 10, aBL: 40, eL: 40, aFR: 46, aBR: 30, lift: 0 }],
    [.74, { hz: -74, fL: 60, kL: 96, fR: 58, kR: 74, aFR: 60 }], [1, { hx: 40, hy: 0, hz: -16, sx: 26, sy: 0, sz: 0, nx: -18, fL: 92, kL: 116, fR: 60, kR: 98, aFL: 60, aFR: 50, aBL: 22, aBR: 22, eL: 24, eR: 24 }], [1.3, { ...STAND, hz: 0 }]] },
  clearb: { keys: [
    [0, { ...STAND, hx: 6, hy: -10, hz: -4, sx: 6, sy: 14, nx: 12, fL: 42, kL: 48, nL: 10, bL: 10, fR: -16, kR: 78, nR: -26, bR: 10, tR: 8, aFL: 34, aBL: 58, eL: 30, aFR: -30, aBR: 40, eR: 40 }],
    [.15, { hx: -10, hy: 8, hz: -12, sx: 8, sy: -6, sz: -8, nx: 14, fL: 14, kL: 32, nL: 10, fR: 44, kR: 26, nR: -30, bR: 14, aFL: 2, aBL: 78, aFR: 6, aBR: 52 }],
    [.27, { hx: -20, hy: 22, hz: -10, sx: 14, sy: -22, nx: -8, fL: -2, kL: 10, nL: -22, fR: 104, kR: 8, nR: -30, bR: 4, aFL: -38, aBL: 62, aFR: 52, aBR: 50, lift: .1 }],
    [.42, { hx: 2, hy: 16, hz: -4, sx: 16, sy: -10, sz: 0, fL: 30, kL: 44, nL: 10, bL: 14, fR: 62, kR: 48, nR: -6, aFL: -14, aBL: 50, aFR: 30, lift: 0 }], [.62, { ...STAND, hy: 2, hz: 0, sy: 0, fR: 24, kR: 32 }]] },
  /* ---- مهارات جديدة: إلاستيكو، دوران كرويف، سومبريرو، مقص مزدوج، توقف وانطلاق ---- */
  elast: { keys: [
    [0, { hx: 8, sx: 14, nx: 14, fL: 20, kL: 36, nL: 14, fR: 24, kR: 40, nR: 0, bR: 4, tR: -4, aFL: 10, aBL: 52, eL: 36, aFR: -4, aBR: 54, eR: 36 }],
    [.13, { hx: 8, hy: -10, hz: 9, sx: 16, sy: -14, sz: 12, fL: 22, kL: 46, nL: 18, bL: 14, fR: 38, kR: 34, nR: -16, bR: 34, tR: -30, aBL: 72, aBR: 44 }],
    [.21, { hy: -6, hz: 8, fR: 42, bR: 36, tR: -10, kR: 38 }],
    [.32, { hy: 14, hz: -12, sy: 18, sz: -12, fL: 14, kL: 38, bL: 20, fR: 42, bR: -14, tR: 44, kR: 42, nR: 8, aFL: -12, aBL: 50, aFR: 22, aBR: 74 }], [.5, { ...STAND, hx: 12, hy: 0, hz: 0, sx: 12, sy: 0, sz: 0, fL: 36, kL: 50, fR: -4, kR: 34 }]] },
  cruyff: { keys: [
    [0, { ...STAND, hx: 4, hy: -12, sx: 6, sy: 16, nx: 14, fL: 28, kL: 30, nL: 8, fR: -26, kR: 80, nR: -20, bR: 10, aFL: 26, aBL: 64, eL: 26, aFR: -34, aBR: 34, eR: 34 }],
    [.16, { hx: 10, hy: 8, sx: 14, sy: -2, nx: 18, fL: 24, kL: 48, nL: 20, fR: 46, kR: 34, nR: 6, bR: 4, tR: 34, aFL: 6, aBL: 60, aFR: 6, aBR: 50 }],
    [.3, { hx: 16, hy: 26, hz: 6, sx: 18, sy: 24, sz: 6, fL: 30, kL: 60, nL: 26, fR: 6, kR: 60, bR: -22, tR: 46, aFL: -24, aBL: 54, aFR: 36, aBR: 60 }],
    [.42, { hx: 18, hy: 10, hz: -8, sy: 8, sz: -4, fL: -6, kL: 40, nL: -12, fR: 40, kR: 54, bR: 6, tR: 10, aFL: 24, aFR: -20 }], [.56, { ...STAND, hx: 14, hy: 0, hz: 0, sx: 12, sy: 0, sz: 0, fL: 30, kL: 48, fR: 4, kR: 30 }]] },
  sombrero: { keys: [
    [0, { ...STAND, hx: 6, sx: 12, nx: 18, fL: 16, kL: 30, nL: 12, fR: 22, kR: 30, nR: 14, aBL: 48, aBR: 44, eL: 36, eR: 36 }], [.09, { hx: 0, sx: 6, fL: 12, kL: 34, nL: 14, fR: 56, kR: 34, nR: 24, aBL: 62, aBR: 58 }],
    [.2, { hx: -8, sx: -4, nx: -10, fL: 4, kL: 16, nL: -6, fR: 74, kR: 58, nR: 20, aBL: 70, aBR: 66 }], [.34, { hx: 8, sx: 6, nx: -30, fL: -14, kL: 30, nL: -24, fR: 46, kR: 40, aFL: 34, aFR: -20, aBL: 40, aBR: 40 }], [.54, { ...STAND, hx: 10, nx: -26, fL: 32, kL: 48, fR: -8, kR: 34 }]] },
  dscis: { keys: [
    [0, { hx: 8, sx: 14, nx: 14, fL: 22, kL: 38, nL: 14, fR: 26, kR: 44, bR: -6, aFL: 10, aBL: 48, eL: 40, aFR: -6, aBR: 50, eR: 40 }],
    [.12, { hy: -8, hz: 6, sy: -8, sz: 9, fR: 60, kR: 48, bR: 6, nR: 6, kL: 44, aBL: 62 }], [.24, { hy: 6, hz: 9, sz: 10, fR: 34, kR: 30, bR: 40, nR: 8, fL: 20, kL: 46, nL: 18, aBR: 44 }],
    [.36, { hy: 6, hz: 0, sy: 6, sz: -2, fR: 16, kR: 42, bR: 18, nR: 18, fL: 40, kL: 52, bL: -6, aBL: 50, aBR: 56 }], [.48, { hy: 8, hz: -7, sy: 8, sz: -9, fL: 60, kL: 46, bL: 8, nL: 6, aBR: 64 }],
    [.6, { hy: -6, hz: -9, sz: -10, fL: 34, kL: 30, bL: 40, fR: 20, kR: 46, bR: 8 }], [.78, { ...STAND, hx: 12, hy: 0, hz: 0, sx: 12, sy: 0, sz: 0, fL: 2, kL: 34, fR: 34, kR: 46 }]] },
  stopgo: { keys: [
    [0, { hx: 2, sx: 12, nx: 14, fL: 34, kL: 44, nL: 12, fR: 34, kR: 50, nR: 10, aFL: 14, aBL: 44, eL: 50, aFR: -10, aBR: 46, eR: 50 }],
    [.13, { hx: -8, sx: 16, nx: 18, fL: 42, kL: 62, nL: 18, bL: 8, fR: 58, kR: 50, nR: 20, aFL: 24, aFR: 20, aBL: 62, aBR: 62 }], [.27, { hx: -4, fL: 40, kL: 64, fR: 54, kR: 48 }],
    [.38, { hx: 22, sx: 14, nx: 2, fL: -10, kL: 26, nL: -24, bL: 4, fR: 52, kR: 64, nR: 4, aFL: 40, aFR: -40, aBL: 26, aBR: 26, eL: 84, eR: 84 }], [.54, { hx: 18, sx: 12, fL: 44, kL: 76, nL: 0, fR: -8, kR: 26, nR: -20, aFL: -34, aFR: 40 }]] },
  /* ---- الانزلاق: ينزلق أمام التسديدة وساقاه تغلقان الأرضية، ومن الجنب بساق تلتف على الكرة ---- */
  slideb: { keys: [
    [0, { ...READY }], [.12, { hx: -14, hy: 20, hz: -34, sx: 22, sy: -10, sz: 6, nx: 0, fL: 60, kL: 100, bL: 10, fR: 50, kR: 26, nR: 4, bR: 16, aFL: -10, aBL: 40, eL: 60, aFR: 20, aBR: 64, eR: 30 }],
    [.24, { hx: -30, hy: 24, hz: -72, sx: 26, sz: 20, nx: 2, fL: 50, kL: 104, nL: -30, bL: 2, fR: 58, kR: 6, nR: 10, bR: 20, aFL: 10, aBL: 22, eL: 92, aFR: 30, aBR: 60, eR: 30 }],
    [.56, { hz: -74, fR: 62, kR: 10, sx: 30 }], [.8, { hx: 20, hy: 6, hz: -26, sx: 30, sy: 0, sz: 0, nx: -10, fL: 92, kL: 118, nL: 0, bL: 6, fR: 62, kR: 78, nR: 14, bR: 10, aFL: 40, aBL: 26, eL: 24, aFR: 40, aBR: 40 }], [1.05, { ...STAND, hy: 0, hz: 0 }]] },
  slides: { keys: [
    [0, { ...READY }], [.12, { hx: -26, hy: 34, hz: -8, sx: 28, sy: -20, nx: 4, fL: 50, kL: 106, nL: -18, bL: 18, tL: 60, fR: 44, kR: 30, bR: 34, nR: 0, aFL: -34, aBL: 46, eL: 30, aFR: 24, aBR: 58, eR: 40 }],
    [.24, { hx: -60, hy: 34, hz: -6, sx: 42, sy: -24, sz: 6, nx: 14, fL: 30, kL: 112, nL: -34, bL: 26, tL: 92, fR: 30, kR: 8, nR: 2, bR: 36, tR: 14, aFL: -58, aBL: 42, eL: 18, aFR: 34, aBR: 70, eR: 32 }],
    [.42, { hy: 6, hz: 8, sy: -8, fR: 32, kR: 10, bR: -8, tR: 26, aFR: 20, aBR: 80 }], [.62, { hy: 0, sy: 0, fR: 34, kR: 18 }],
    [.82, { hx: -14, hy: 0, hz: 4, sx: 34, sy: 0, sz: 0, nx: -8, fL: 88, kL: 116, nL: 4, bL: 12, tL: 14, fR: 74, kR: 86, nR: 16, bR: 8, tR: 8, aFL: 24, aBL: 26, eL: 40, aFR: 40, aBR: 24 }], [1.05, { ...STAND, hz: 0 }]] },
  /* صراع في الهواء: يقفز وكتفه على خصمه (يمينه) وذراعه تزاحمه، ثم يهبط مختلاً */
  duel: { keys: [
    [0, { ...READY, aFL: -30, aFR: -20, aBL: 26, aBR: 40, eL: 44, eR: 70, lift: 0 }],
    [.14, { hx: -6, hz: 8, sx: -12, sz: 8, nx: -18, fL: 44, fR: 6, kL: 78, kR: 22, nL: -14, nR: -34, bL: 6, bR: 10, aFL: 60, aFR: 34, aBL: 62, aBR: 78, eL: 50, eR: 92, lift: .24 }],
    [.27, { hx: -8, hz: 12, sx: -20, sz: 14, nx: -24, fL: 24, fR: -10, kL: 88, kR: 62, aBL: 76, aFR: 26, aBR: 86, eR: 100, lift: .47 }],
    [.38, { hx: 6, hz: 10, sx: 26, sz: 10, nx: 18, fL: 22, fR: 14, kL: 50, kR: 34, aFL: -14, aFR: 10, aBR: 80, lift: .4 }],
    [.54, { hx: 8, hz: -6, sx: 14, sz: -8, nx: 0, fL: 26, bL: 22, fR: 8, kL: 28, kR: 24, nL: -14, nR: -16, aFL: 20, aFR: 20, aBL: 66, aBR: 56, eL: 30, eR: 40, lift: .06 }],
    [.64, { hz: -8, fL: 40, fR: 24, kL: 60, kR: 48, nL: 18, nR: 16, bL: 24, lift: 0 }], [.86, { ...STAND, hz: 0, sz: 0 }]] },
  /* ---- النهوض: يدفع بيديه ويقفز على قدميه، أو ينهض ببطء من ركبة واحدة، ومصاب يمسك ساقه ---- */
  fallq: { keys: [
    [0, { ...STAND, hx: 16 }], [.13, { hx: 44, sx: 12, nx: -26, fL: 36, kL: 60, nL: -20, fR: 6, kR: 54, nR: -24, aFL: 84, aFR: 78, aBL: 22, aBR: 24, eL: 30, eR: 34 }],
    [.27, { hx: 78, sx: 2, nx: -36, fL: 20, kL: 40, fR: 10, kR: 30, nL: -30, nR: -30, aFL: 110, aFR: 106, aBL: 18, aBR: 18, eL: 66, eR: 68, lift: 0 }], [.42, { hx: 66, sx: 6, fL: 74, kL: 88, nL: 0, fR: 20, kR: 34, aFL: 98, aFR: 96, eL: 12, eR: 12 }],
    [.6, { hx: 40, sx: 14, nx: -16, fL: 70, kL: 76, nL: 14, fR: -16, kR: 36, nR: -30, aFL: 10, aFR: 60, aBL: 26, aBR: 24, eL: 60, eR: 60 }], [.85, { ...STAND, hx: 14, sx: 10, fL: -6, kL: 30, fR: 34, kR: 48, aFL: 24, aFR: -20, eL: 60, eR: 60 }]] },
  falls: { keys: [
    [0, { ...STAND, hx: 12 }], [.16, { hx: 38, hz: -10, sx: 14, nx: -24, fL: 40, kL: 66, nL: -20, fR: 10, kR: 58, nR: -24, aFL: 80, aFR: 70, aBL: 30, aBR: 28, eL: 36, eR: 42 }], [.36, { hx: 70, hz: -30, sx: 4, nx: -30, fL: 26, kL: 50, fR: 10, kR: 34, nL: -34, nR: -34, aFL: 130, aFR: 116, eL: 60, eR: 60 }],
    [.75, { hx: 66, hz: -34, sx: 14, nx: -14, fL: 50, kL: 80, fR: 22, kR: 50, aFL: 104, aFR: 96, eL: 70, eR: 76 }], [1.1, { hx: 58, hz: -8, sx: 20, nx: -10, fL: 96, kL: 114, nL: -4, fR: 60, kR: 104, nR: -20, aFL: 78, aFR: 78, aBL: 16, aBR: 16, eL: 12, eR: 12 }],
    [1.5, { hx: 22, hz: 0, sx: 30, nx: 6, fL: 92, kL: 96, nL: 8, fR: 4, kR: 86, nR: -30, aFL: 58, aFR: 20, aBL: 6, aBR: 14, eL: 26, eR: 24 }], [1.78, { hx: 24, sx: 26, nx: 0, fL: 58, kL: 56, nL: 10, fR: 20, kR: 44, nR: -10, aFL: 40, aFR: 14 }], [2.1, { ...STAND, sx: 9, nx: 4 }]] },
  hurt: { keys: [
    [0, { ...STAND, hx: 10 }], [.18, { hx: 24, hz: -24, sx: 20, sz: -10, nx: 8, fL: 50, kL: 72, fR: 40, kR: 70, aFL: 50, aFR: 40, aBL: 34, aBR: 20, eL: 40, eR: 50 }],
    [.42, { hx: 0, hz: -78, sx: 34, sz: 0, nx: 22, fL: 58, kL: 84, bL: 0, fR: 96, kR: 108, bR: 8, nR: 10, aFL: 74, aBL: 8, eL: 64, aFR: 78, aBR: 2, eR: 44 }],
    [.9, { hx: -12, hz: -84, sx: 44, nx: 30, fL: 66, kL: 92, fR: 108, kR: 118, aFL: 84, aFR: 88, eL: 48, eR: 36 }], [1.35, { hx: 6, hz: -70, sx: 34, nx: -6, fL: 52, kL: 70, fR: 100, kR: 112 }], [1.8, { hx: -14, hz: -86, sx: 46, nx: 30, fL: 68, kL: 96, fR: 110, kR: 120 }],
    [2.3, { hx: 4, hz: -74, sx: 36, nx: 0, fL: 54, kL: 76, fR: 102, kR: 112 }], [2.8, { hx: -10, hz: -84, sx: 44, nx: 26, fL: 64, kL: 92, fR: 106, kR: 118 }], [3.2, { hz: -78, sx: 36, nx: 10 }],
    [3.6, { hx: 50, hz: -18, sx: 22, nx: -8, fL: 94, kL: 114, nL: -4, fR: 56, kR: 92, nR: -20, aFL: 76, aFR: 70, aBL: 16, aBR: 16, eL: 14, eR: 16 }], [4, { hx: 26, hz: -4, sx: 32, nx: 8, fL: 62, kL: 66, nL: 10, fR: 30, kR: 40, nR: 0, aFL: 40, aFR: 52, eL: 24, eR: 20 }], [4.4, { ...STAND, hz: 0, hx: 14, sx: 20, nx: 10, fR: 24, kR: 30, aFR: 40, aBR: 6, eR: 24 }]] },
  /* ---- الحارس: يرتمي عند قدمي المهاجم وصدره خلف الكرة، ينهض فوراً للتصدي الثاني، يقفز إلى الوراء، ويوجّه الحائط ---- */
  smother: { keys: [
    [0, { ...READY }], [.12, { hx: 40, hz: -10, sx: 20, nx: -26, fL: 58, kL: 84, nL: 10, fR: 26, kR: 60, nR: -14, aFL: 80, aFR: 76, aBL: 34, aBR: 40, eL: 20, eR: 20, lift: 0 }],
    [.25, { hx: 78, hz: -30, sx: 10, nx: -44, fL: 24, kL: 44, bL: 8, fR: 2, kR: 24, bR: 16, nR: -30, aFL: 124, aFR: 118, aBL: 16, aBR: 30, eL: 14, eR: 16 }], [.5, { hx: 78, hz: -34, fL: 36, kL: 66, fR: 10, kR: 40, aFL: 116, aFR: 110, eL: 30, eR: 34 }],
    [.85, { hx: 52, hz: -12, sx: 24, nx: -24, fL: 96, kL: 118, bL: 8, nL: 4, fR: 56, kR: 100, aFL: 74, aFR: 72, aBL: 18, aBR: 18, eL: 20, eR: 20 }], [1.2, { ...READY, hz: 0 }]] },
  gather: { keys: [
    [0, { ...READY, hx: 76, hz: -26, sx: 14, nx: -36, fL: 32, kL: 60, fR: 8, kR: 38, nR: -24, aFL: 112, aFR: 108, aBL: 8, aBR: 8, eL: 24, eR: 24, lift: 0 }], [.2, { hx: 76, hz: -28, sx: 24, nx: -14, fL: 48, kL: 82, fR: 18, kR: 56, aFL: 92, aFR: 88, aBL: -4, aBR: -4, eL: 70, eR: 72 }],
    [.6, { hx: 66, hz: -20, sx: 34, nx: 0, fL: 80, kL: 112, fR: 56, kR: 96, aFL: 70, aFR: 68, eL: 98, eR: 100 }], [1.05, { hx: 44, hz: -6, sx: 26, nx: -20, fL: 98, kL: 118, nL: 6, fR: 54, kR: 98, nR: -14, aFL: 48, aFR: 48, eL: 92, eR: 92 }],
    [1.45, { ...STAND, hz: 0, aFL: 40, aFR: 40, aBL: -4, aBR: -4, aTL: 30, aTR: 30, eL: 78, eR: 78, sx: 6 }]] },
  gkup: { keys: [
    [0, { hz: -84, hx: 6, sx: 12, fL: 40, kL: 66, fR: 58, kR: 80, aFL: 110, aFR: 96, aBL: 10, aBR: 10, eL: 40, eR: 40, lift: 0 }], [.16, { hz: -54, hx: 22, sx: 20, sz: 14, nx: -16, fL: 84, kL: 112, fR: 60, kR: 70, bR: 24, nR: 10, aFL: 60, aBL: 50, eL: 6, aFR: 50, aBR: 40 }],
    [.32, { hz: -16, hx: 34, sx: 24, sz: 4, nx: -30, fL: 84, kL: 106, bL: 14, nL: 14, fR: 66, kR: 84, bR: 26, nR: 18, aFL: 44, aFR: 44, aBL: 44, aBR: 44, eL: 24, eR: 24 }], [.5, { ...READY, hz: 0, sz: 0, aBL: 44, aBR: 44, eL: 40, eR: 40 }]] },
  tipback: { keys: [
    [0, { ...READY, hx: 4, nx: -30 }], [.1, { hx: 0, hy: 26, sx: -4, sy: -10, nx: -36, fL: 44, kL: 70, nL: 14, fR: 20, kR: 56, nR: 4, aFR: 90, aFL: 40, aBR: 10, aBL: 40, eR: 46, eL: 50, lift: 0 }],
    [.28, { hx: -34, hy: 34, hz: -8, sx: -14, sy: -12, nx: -30, fL: 26, kL: 50, nL: -24, fR: 4, kR: 40, nR: -28, aFR: 176, aBR: 4, eR: 4, aFL: 70, aBL: 66, eL: 34, lift: .44 }], [.46, { hx: -58, hy: 24, sx: 4, nx: 0, fL: 56, kL: 64, fR: 44, kR: 60, aFR: 150, aFL: 20, aBL: 70, lift: .22 }],
    [.64, { hx: -72, hy: 14, hz: -10, sx: 24, sy: 0, nx: 26, fL: 74, kL: 84, fR: 66, kR: 80, aFR: 60, aBR: 50, eR: 30, aFL: -20, aBL: 60, eL: 20, lift: 0 }], [.95, { hx: -20, hy: 0, hz: -20, sx: 34, nx: 0, fL: 96, kL: 116, bL: 10, fR: 78, kR: 100, aFR: 40, aFL: -10, aBL: 40 }], [1.4, { ...READY, hz: 0 }]] },
  gkwall: { upper: 1, keys: [
    [0, { sx: 8, nx: -8, aFL: 22, aFR: 22, aBL: 26, aBR: 26, aTL: 10, aTR: 10, eL: 62, eR: 62 }], [.25, { sy: 14, nx: -10, aFL: 86, aBL: 56, aTL: 0, eL: 6 }], [.45, { aFL: 78, aBL: 74, eL: 20 }], [.65, { aFL: 88, aBL: 58, eL: 6 }], [.85, { aFL: 78, aBL: 76, eL: 20 }],
    [1.15, { sy: 0, sx: 2, nx: -14, aFL: 34, aBL: 20, eL: 96, aFR: 34, aBR: 20, aTR: 0, eR: 96 }], [1.35, { sx: 10, aFL: 62, aFR: 62, aBL: 14, aBR: 14, eL: 40, eR: 40 }], [1.6, { sy: -14, sx: 6, aFL: 22, aBL: 26, eL: 62, aFR: 88, aBR: 60, eR: 6 }], [2, { aFR: 84, aBR: 66 }], [2.5, { sy: 0, sx: 8, nx: -8, aFR: 22, aBR: 26, aTL: 10, aTR: 10, eR: 62 }]] },
  /* ---- أجواء المباراة: عناق جماعي، كومة فوق الهدّاف، مصافحة ---- */
  party10: { loop: 1, keys: [[0, { ...STAND, hx: 12, sx: 12, nx: 8, fL: 22, kL: 30, nL: 8, fR: 4, kR: 18, aFL: 78, aBL: 34, aTL: 34, eL: 62, aFR: 66, aBR: 40, aTR: 30, eR: 74 }], [.32, { kL: 42, kR: 32, fL: 30, fR: 14, aFR: 80, eR: 56, sz: 4, lift: 0 }], [.56, { kL: 12, kR: 10, fL: 12, fR: 0, nL: -14, nR: -16, sz: 0, lift: .07 }], [.8, { kL: 34, kR: 24, fL: 24, fR: 8, nL: 8, nR: 6, sz: -4, aFR: 66, eR: 74, lift: 0 }], [1.1, { sz: 0, kL: 30, kR: 18, fL: 22, fR: 4 }]] },
  party11: { keys: [
    [0, { ...READY, hx: 24, aFL: 30, aFR: 30, lift: 0 }], [.2, { hx: 58, sx: -4, nx: -20, fL: 24, kL: 44, fR: -8, kR: 40, nL: -24, nR: -30, aFL: 104, aFR: 98, aBL: 50, aBR: 50, eL: 20, eR: 20, lift: .6 }],
    [.42, { hx: 80, sx: 6, nx: -24, fL: 6, kL: 30, bL: 14, fR: 0, kR: 44, bR: 16, aFL: 96, aFR: 100, aBL: 60, aBR: 56, eL: 60, eR: 50, lift: .34 }], [.9, { hx: 82, kL: 60, kR: 20, nx: -34, lift: .3 }], [1.4, { kL: 20, kR: 64, nx: -20, sz: 5, lift: .32 }], [1.9, { kL: 58, kR: 24, nx: -34, sz: -5, lift: .3 }], [2.4, { kL: 24, kR: 50, sz: 0 }]] },
  party12: { keys: [
    [0, { ...STAND }], [.45, { hx: 7, sx: 8, sy: 12, nx: 0, fL: 22, kL: 24, fR: -4, kR: 14, nR: -8, aFR: 50, aBR: 8, aTR: 4, eR: 30 }], [.62, { aFR: 58, eR: 20 }], [.76, { aFR: 46, eR: 32 }], [.9, { aFR: 58, eR: 20 }], [1.04, { aFR: 47, eR: 32 }], [1.18, { aFR: 56, eR: 22, aFL: 52, aBL: 26, eL: 40 }], [1.5, { aFL: 62, aBL: 20, eL: 30 }],
    [1.75, { aFL: 50 }], [2.1, { ...STAND, sy: 0 }]] },
  /* صف التقديم: وقفة مستقيمة (الظهر عمودي والرأس مرفوع)، ولكل لاعب عادته. TALL أساسها */
  line0: { loop: 1, keys: [[0, { ...TALL }], [1.7, { sx: -2, aFL: 3, aFR: 1, nx: -1 }], [3.1, { sx: -1, ny: 9 }], [4.4, { ny: 9 }], [5.6, { sx: -2, ny: 0 }], [7.2, { sx: -1, ny: 0, aFL: 1, aFR: 2, nx: 0 }]] },
  line1: { loop: 1, keys: [[0, { ...TALL, sx: -3, aFL: -20, aFR: -20, aBL: 12, aBR: 12, aTL: 62, aTR: 62, eL: 62, eR: 66 }], [1.9, { sx: -5, hz: 1.5, sz: -1.5, kR: 10, fR: 6 }], [3.6, { sx: -3, ny: -12 }], [5.2, { ny: -12, sx: -5 }], [6.8, { ny: 0, hz: 0, sz: 0, kR: 4, fR: 2, sx: -3 }]] },
  line2: { loop: 1, keys: [[0, { ...TALL, aFR: 44, aBR: 6, aTR: 62, eR: 112 }], [1.8, { sx: -3, nx: -4 }], [3.8, { sx: -1, nx: -2 }], [5.6, { sx: -3, nx: -5 }], [7.4, { sx: -1, nx: 0 }]] },
  line3: { loop: 1, keys: [[0, { ...TALL }], [1.2, { ny: -14, sx: -2 }], [2.2, { ny: 12 }], [3, { ny: 0 }], [3.6, { aBL: 12, aBR: 12, sx: -4, nx: -7 }], [4.3, { aBL: 7, aBR: 7, sx: -1, nx: 0 }], [6.6, { sx: -2 }], [8.1, { sx: -1 }]] },
  line4: { loop: 1, keys: [[0, { ...TALL }], [2.4, { sx: -2 }], [3, { aFR: 150, aBR: 22, aTR: 0, eR: 26, sx: -4, nx: -8 }], [3.35, { aBR: 34 }], [3.7, { aBR: 14 }], [4.05, { aBR: 34 }], [4.4, { aBR: 14 }], [5.2, { aFR: 2, aBR: 7, aTR: 8, eR: 12, sx: -1, nx: 0 }], [7.6, { sx: -2 }], [9, { sx: -1 }]] },
  line5: { loop: 1, keys: [[0, { ...TALL }], [.32, { fL: 13, kL: 24, nL: 12, kR: 3, hz: -1.2, sz: 1.2 }], [.64, { fL: 2, kL: 4, nL: 0, hz: 0, sz: 0 }], [.96, { fR: 13, kR: 24, nR: 12, hz: 1.2, sz: -1.2, kL: 3 }], [1.28, { fR: 2, kR: 4, nR: 0, hz: 0, sz: 0, kL: 4 }], [3.2, { sx: -2 }], [5.4, { sx: -1, ny: 8 }], [7, { ny: 0 }]] },
  line6: { loop: 1, keys: [[0, { ...TALL }], [1.6, { sx: -2 }], [2.1, { aFL: 58, aFR: 58, aBL: 10, aBR: 10, aTL: 36, aTR: 36, eL: 78, eR: 78 }], ...Array.from({ length: 5 }, (_, k) => [[2.3 + k * .34, { aBL: -8, aBR: -8 }], [2.47 + k * .34, { aBL: 14, aBR: 14 }]]).flat(), [4.5, { aFL: 1, aFR: 2, aBL: 7, aBR: 7, aTL: 8, aTR: 8, eL: 12, eR: 12 }], [6.8, { sx: -1 }]] },
  line7: { loop: 1, keys: [[0, { ...TALL, aFL: -2, aFR: -2 }], [1.5, { nx: 5 }], [2, { nx: -3 }], [3.8, { sx: -3 }], [5.6, { ny: -9, nx: 0, sx: -1 }], [7.1, { ny: 0 }]] },
  /* مصور على ركبة واحدة، عينه في العدسة، يميل قليلاً ويعدّلها */
  photo: { loop: 1, keys: [[0, { hx: 8, hy: 0, hz: 0, sx: 12, sy: 0, sz: 0, nx: 4, ny: 0, fR: 96, kR: 98, nR: 2, bR: 10, fL: 8, kL: 96, nL: -44, bL: 6, aFR: 66, aBR: 6, aTR: 24, eR: 112, aFL: 74, aBL: 4, aTL: 30, eL: 98, lift: 0 }], [1.4, { sx: 15, nx: 2, aFL: 78 }], [2.6, { sx: 11, sz: 3, sy: 3 }], [4.1, { sx: 14, sz: -2, sy: -2, aFL: 72 }], [5.4, { sx: 12, sz: 0, sy: 0, aFL: 74 }]] },
  gk: { loop: 1, keys: [[0, { ...READY }], [.5, { kL: 46, kR: 46, fL: 30, fR: 30, aFL: 26, aFR: 26 }], [1, { ...READY }]] },
  idle: { loop: 1, keys: [[0, { ...STAND, hz: 2, sz: -2, kR: 20, fR: 12 }], [1.1, { sx: 7, aFL: 9, aFR: 0 }], [2.3, { hz: -2, sz: 2, kR: 11, fR: 6, kL: 21, fL: 13, sx: 5, ny: 6 }], [3.5, { sx: 7, aFR: 6, aFL: 3 }], [4.6, { hz: 2, sz: -2, kR: 20, fR: 12, kL: 15, fL: 9, sx: 5, ny: 0, aFL: 6, aFR: 3 }]] }
};
/* تحويل المفاتيح إلى منحنيات هرمت (ميل مسطح عند القمم: لا تجاوز) */
const UPPER = ['sx', 'sy', 'sz', 'nx', 'ny', 'aFL', 'aFR', 'aBL', 'aBR', 'aTL', 'aTR', 'eL', 'eR', 'hz'];
/* الحركات المسجلة (a/moves.bin): وصف JSON ثم زوايا بعُشر درجة. تُبنى بأداة tools/football/moves.cjs */
function readMoves(b) {
  const n = new DataView(b).getUint32(0, true), h = JSON.parse(new TextDecoder().decode(new Uint8Array(b, 4, n))), v = new Int16Array(b, 4 + n), out = {}; if (h.nd !== ND) return null;
  for (const k in h.m) { const m = h.m[k], T = Array.from({ length: m.n }, (_, i) => Array.from(v.subarray((m.off + i) * ND, (m.off + i + 1) * ND), (x, d) => x / (d === DI.lift ? 1000 : 10))); out[k] = { ...m, T, mean: T[0].map((_, d) => T.reduce((s, p) => s + p[d], 0) / T.length) }; } return out;
}
/* مقطع مسجل بواجهة الحركات نفسها؛ tail: مفاتيح مكتوبة تكمل ما بعد التسجيل، up: الجذع والذراعان فقط والساقان للحركة التي تحتها */
const UPD = ['sx', 'sy', 'sz', 'nx', 'ny', 'aFL', 'aFR', 'aBL', 'aBR', 'aTL', 'aTR', 'eL', 'eR'];
function capAct(m, tail, up) {
  const { T, fps, loop, lf, con } = m, pre = m.pre || 0, N = T.length, L = loop ? N / fps : (N - 1) / fps - pre, K = tail && [[L, T[N - 1]], ...tail.map(([t, v]) => [t, DOF.map((d, i) => v[i === DI.nL ? 'nL' : i === DI.nR ? 'nR' : d] || 0)])];
  return { len: K ? K.at(-1)[0] : L, loop, con, yaw: m.yaw || null, cap: 1, full: m.full || 0, used: up ? new Set(UPD.map(d => DI[d])) : null, at(t, o) {
    if (K && t > L) { let i = 0; while (i < K.length - 2 && K[i + 1][0] <= t) i++; const u = Math.max(0, Math.min(1, (t - K[i][0]) / (K[i + 1][0] - K[i][0]))), w = u * u * (3 - 2 * u); for (let d = 0; d < ND; d++) o[d] = K[i][1][d] + (K[i + 1][1][d] - K[i][1][d]) * w; return o; }
    if (lf && t > L) t = lf + (t - lf) % (L - lf);
    t = loop ? ((t % L) + L) % L : Math.max(-pre, Math.min(L, t)); const x = (t + pre) * fps, a = Math.min(N - 1, Math.floor(x)), w = x - a, A = T[a], B = T[loop ? (a + 1) % N : Math.min(N - 1, a + 1)]; for (let d = 0; d < ND; d++) o[d] = A[d] + (B[d] - A[d]) * w; return o;
  } };
}
function buildActs(mv) {
  const out = {}; for (const n in ACT) {
    const { keys, loop, upper } = ACT[n], T = [], K = []; let cur = {}; for (const [t, v] of keys) { cur = { ...cur, ...v }; T.push(t); K.push(DOF.map((d, i) => cur[i === DI.nL ? 'nL' : i === DI.nR ? 'nR' : d] || 0)); }
    const used = new Set(); if (upper) for (const [, v] of keys) for (const k in v) used.add(DI[k]); const m = K.length, M = K.map((k, i) => k.map((v, d) => { const a = K[i - 1]?.[d], b = K[i + 1]?.[d]; if (a === undefined || b === undefined) return 0; const l = (v - a) / (T[i] - T[i - 1]), r = (b - v) / (T[i + 1] - T[i]); return l * r <= 0 ? 0 : 2 * l * r / (l + r); }));
    out[n] = { len: T[m - 1], loop, used: upper ? used : null, at(t, o) { const L = T[m - 1]; t = loop ? ((t % L) + L) % L : Math.max(0, Math.min(L, t)); let i = 0; while (i < m - 2 && T[i + 1] <= t) i++; const h = T[i + 1] - T[i], u = (t - T[i]) / h, a = u * u, b = a * u; for (let d = 0; d < ND; d++) o[d] = (2 * b - 3 * a + 1) * K[i][d] + (b - 2 * a + u) * h * M[i][d] + (3 * a - 2 * b) * K[i + 1][d] + (b - a) * h * M[i + 1][d]; return o; } };
  }
  if (mv) { for (const n of ['shot', 'shotb', 'shotc', 'shotd', 'shote', 'shotf', 'shotg', 'shoth', 'kpow', 'kcurl', 'klow', 'kvol', 'kpas', 'kthr', 'klong', 'loft', 'loftb', 'gkick', 'clearb', 'drive', 'pass', 'passb', 'passc', 'passd', 'poke', 'pokeb', 'feint', 'knee', 'party0', 'party3', 'gk', 'gkb', 'savehi', 'savehib', 'savelo', 'def', 'slide', 'card', 'card2', 'roll', 'idle', 'ready', 'trapr', 'traps', 'thigh', 'chest', 'cushion', 'nod', 'head', 'clearh', 'bike', 'falls', 'dive', 'diveb', 'divel', 'divem', 'dmid', 'dmidb', 'dhigh', 'dhighb', 'dlow', 'dlowb', 'dparry', 'dfly', 'dkick', 'dclaw', 'dslide', 'dpalm', 'lowa', 'lowb', 'starb', 'gkup', 'prelo', 'prelow', 'premid', 'prehi', 'gthrow', 'groll', 'punt', 'fallt', 'fallu', 'hurt', 'throwup', 'throwgo', 'trapk', 'trapj', 'thighb', 'gksl', 'gksr', 'gkc', 'idleo', 'cutr', 'stumbleb', 'loftc', 'fallv', 'wallj', 'limp', 'kone', 'kout', 'kheel', 'kdrv', 'klol', 'kswt', 'kcrs', 'tropn', 'trtrn', 'trout', 'trsol']) if (mv[n]) out[n] = capAct(mv[n]);
    /* الحارس يوجّه دفاعه */ for (const n of ['gkwallb', 'gkwallc', 'gkcalla', 'gkcallb', 'trchs' /* الصدر وهو يجري: الساقان تكملان الجري */]) if (mv[n]) out[n] = capAct(mv[n], null, 1);
    /* مسكات الحارس تنتهي والكرة على صدره، والقفزة تنتهي واقفاً */ for (const n of ['cradle', 'cradleb', 'cradlec', 'cradled', 'cradlem', 'cradleh', 'cradlel', 'scoopb', 'claimb', 'catchm', 'catchl']) if (mv[n]) out[n] = capAct(mv[n], [[mv[n].T.length / 60 + .35, ACT.hold.keys[0][1]]]); if (mv.tip) out.tip = capAct(mv.tip, [[1.1, READY]]); if (mv.slidec) out.slidec = capAct(mv.slidec, [[1.3, STAND]]);
    const HK = ACT.hold.keys[0][1]; if (mv.scoop) out.scoop = capAct(mv.scoop, [[1.4, HK]]); if (mv.claim) out.claim = capAct(mv.claim, [[mv.claim.T.length / 60 + .33, HK]]); if (mv.slip) out.slip = capAct(mv.slip, [[.9, { ...STAND, hx: 40, sx: 26, nx: -14, fL: 98, kL: 118, nL: 6, fR: 78, kR: 104, nR: 12, aFL: 40, aFR: 44, aBL: 24, aBR: 24 }], [1.2, STAND]]); }
  for (const [n, f] of [['kone', 'pass'], ['kout', 'outside'], ['kheel', 'heel'], ['kdrv', 'drive'], ['klol', 'drive'], ['kswt', 'loft'], ['kcrs', 'loft'], ['tropn', 'trapt'], ['trtrn', 'trapt'], ['trout', 'trapo'], ['trsol', 'traps'], ['trchs', 'chest'], ['kpow', 'shot'], ['kcurl', 'shot'], ['klow', 'shot'], ['kvol', 'volley'], ['kpas', 'pass'], ['kthr', 'pass'], ['klong', 'loft'], ['shotb', 'shot'], ['shotc', 'shot'], ['shotd', 'shot'], ['shote', 'shot'], ['shotf', 'shot'], ['pokeb', 'poke'], ['savehi', 'dive'], ['savelo', 'dive'], ['scoop', 'hold'], ['claim', 'hold'], ['card', 'idle'], ['card2', 'idle'], ['shotg', 'shot'], ['shoth', 'shot'], ['gkick', 'loft'], ['gkb', 'idle'], ['trapr', 'trap'], ['slidec', 'slide'], ['savehib', 'savehi'], ['diveb', 'dive'], ['divel', 'dive'], ['divem', 'dive'], ['dmid', 'dive'], ['dmidb', 'dive'], ['dhigh', 'diveb'], ['dhighb', 'diveb'], ['dparry', 'dive'], ['dfly', 'dive'], ['dkick', 'diveb'], ['dclaw', 'diveb'], ['dslide', 'divel'], ['dpalm', 'savehi'], ['dlow', 'divel'], ['dlowb', 'divem'], ['lowa', 'legsave'], ['lowb', 'legsave'], ['starb', 'star'], ['cradleb', 'cradle'], ['cradlec', 'cradle'], ['cradled', 'cradle'], ['cradlem', 'cradle'], ['cradleh', 'cradle'], ['cradlel', 'cradlec'], ['scoopb', 'scoop'], ['claimb', 'claim'], ['catchm', 'hold'], ['catchl', 'hold'], ['prelo', 'ready'], ['prelow', 'ready'], ['premid', 'ready'], ['prehi', 'ready'], ['fallt', 'falls'], ['fallu', 'falls'], ['fallv', 'falls'], ['cutr', 'cutb'], ['stumbleb', 'stumble'], ['loftc', 'loft'], ['wallj', 'walljump'], ['limp', 'idle'], ['trapk', 'trap'], ['trapj', 'trap'], ['thighb', 'thigh'], ['gksl', 'gk'], ['gksr', 'gk'], ['gkc', 'gk'], ['idleo', 'idle'], ['gkwallb', 'gkwall'], ['gkwallc', 'gkwall'], ['gkcalla', 'gkwall'], ['gkcallb', 'gkwall']]) out[n] ||= out[f]; out.roll ||= out.slip ||= out.fall; return out;
}
if (typeof module !== 'undefined') module.exports = { DOF, DI, ND, bakeGaits, buildActs, mirrorPose, readMoves };
