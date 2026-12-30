/* رقع ملفات العرض (الحركات، الكاميرا، اللقطات): نفس المنطق بأسماء وأشكال يقبلها C++ */
const all = (a, b) => [a, b, 1];
const DOF = 'hx hy hz px pz lift sx sy sz nx ny aFL aFR aBL aBR aTL aTR eL eR wL wR fL fR bL bR tL tR kL kR nL nR oL oR'.split(' ');
module.exports = {
  'animation/MotionController.js': [
    ["const DI = {}; DOF.forEach((d, i) => { DI[d] = DI[d] ?? i; }); DI.nL = DOF.indexOf('nL'); DI.nR = DOF.indexOf('nR'); const ND = DOF.length;", `const DI = { ${DOF.map((d, i) => `${d}: ${i}`).join(', ')} }; const ND = ${DOF.length};`],
    all(' at(t, o) {', ' smp(t, o) {'),
    ["const MVG = ['walk', 'run', 'fast', ['fast', 'top'], 'top'];", "const MVG = [['walk'], ['run'], ['fast'], ['fast', 'top'], ['top']];"], ['[names[q]].flat().map(k => mv[k])', 'names[q].map(k => mv[k])'],
    ['own && own.every(Boolean)', 'own && own.every(x => !!x)'],
    all('fr.air = g.air; fr.len = g.len; return fr;', 'return { fr, air: g.air, len: g.len, con: undefined, y: null };'),
    ['function readMoves(b) {\n  const n = new DataView(b).getUint32(0, true), h = JSON.parse(new TextDecoder().decode(new Uint8Array(b, 4, n))), v = new Int16Array(b, 4 + n), out = {};', 'function readMoves(js, v) {\n  const h = JSON.parse(js), out = {};'],
    ['out[n] ||= out[f]; out.roll ||= out.slip ||= out.fall; return out;', 'if (!out[n]) out[n] = out[f]; if (!out.slip) out.slip = out.fall; if (!out.roll) out.roll = out.slip; return out;'],
    ['const { keys, loop, upper } = ACT[n], T = [], K = [];', 'const { keys, loop, upper } = ACT[n], T = [], K = [], used = new Set();'], ['const used = new Set(); if (upper)', 'if (upper)'],
  ],
  'animation/MotionMatching.js': [
    ['find(q, skip, max = 1e9)', 'pick(q, skip, max = 1e9)'],
    ['constructor(b) {\n    const h0 = new DataView(b).getUint32(0, true), H = JSON.parse(new TextDecoder().decode(new Uint8Array(b, 4, h0)));', 'constructor(js, v0) {\n    const H = JSON.parse(js);'], ['const v = this.v = new Int16Array(b, 4 + h0), W', 'const v = this.v = v0, W'],
    ['const q = mirrorPose(p); const k = q.findIndex(v => v);', 'const q = mirrorPose(p); const k = q.findIndex(v => v !== 0);'],
  ],
  'animation/AnimationBlending.js': [
    ["[AN.throwin]: 'throwin'", "[AN.throwin]: ['throwin']"], ["[AN.cut]: 'cut'", "[AN.cut]: ['cut']"], ["[AN.punch]: 'punch'", "[AN.punch]: ['punch']"],
    ["let name = CLIPN[an] || '', extra = 0;\n    if (Array.isArray(name)) name = name[mv] || name[0];", "const cn = CLIPN[an]; let name = cn ? cn[mv] || cn[0] : '', extra = 0;"],
    ['this.act.idle.at(0', 'this.act.idle.smp(0'], ['M.find(', 'M.pick('], ['{ idle.at(', '{ idle.smp('], ['A.at(HIT[mv], this.c0)', 'A.smp(HIT[mv], this.c0)'], all('this.act.ready.at(', 'this.act.ready.smp('), all('this.act.gkc.at(', 'this.act.gkc.smp('), all('this.act.idleo.at(', 'this.act.idleo.smp('), ['this.act.def.at(', 'this.act.def.smp('], ['A.at(tt', 'A.smp(tt'],
    ['mv && i < 3 && mv[MVG[i]]', 'mv && i < 3 ? mv[MVG[i][0]] : null'], ["GAITS.map(() => 'burst')", "GAITS.map(() => ['burst'])"],
    ["for (const h of ['L', 'R']) if (S['p' + h] > .02) this.reach(S, o, yaw, h, X, .075 - S.y, Z, S['p' + h], PUSHCAP);", "for (const h of ['L', 'R']) { const ph = h === 'L' ? S.pL : S.pR; if (ph > .02) this.reach(S, o, yaw, h, X, .075 - S.y, Z, ph, PUSHCAP); }"],
    ['{ ...g, len: m.len, con: m.con }', '{ ...g, len: m.len, con: m.cg }'],
    ['this.g.map(c => c.map((p, i) => feet(p, c.y[i])))', 'this.g.map(c => c.fr.map((p, i) => feet(p, c.y[i])))'], ['n = this.g[0].length', 'n = this.g[0].fr.length'],
    ['let Y = c.map((p, i)', 'let Y = c.fr.map((p, i)'], ['const p = c[u], pitch', 'const p = c.fr[u], pitch'], ['src = c.map(p => p.slice())', 'src = c.fr.map(p => p.slice())'], ['c[j][F] = ', 'c.fr[j][F] = '], ['c[j][Q] = ', 'c.fr[j][Q] = '], ['c[j][A] = ', 'c.fr[j][A] = '],
    ['o[d] = (A[a][d] * (1 - w) + A[a1][d] * w) * (1 - u) + (B[a][d] * (1 - w) + B[a1][d] * w) * u;', 'o[d] = (A.fr[a][d] * (1 - w) + A.fr[a1][d] * w) * (1 - u) + (B.fr[a][d] * (1 - w) + B.fr[a1][d] * w) * u;'],
    ['((P[a][d] * (1 - w) + P[a1][d] * w) * (1 - v) + (Q[a][d] * (1 - w) + Q[a1][d] * w) * v - o[d])', '((P.fr[a][d] * (1 - w) + P.fr[a1][d] * w) * (1 - v) + (Q.fr[a][d] * (1 - w) + Q.fr[a1][d] * w) * v - o[d])'],
  ],
  'sim.js': [
    ["const SVF = ['x', 'z', 'ph', 'sp'];", ''], ['for (const f of SVF) v[f] = a[f] + (p[f] - a[f]) * k;', 'v.x = a.x + (p.x - a.x) * k; v.z = a.z + (p.z - a.z) * k; v.ph = a.ph + (p.ph - a.ph) * k; v.sp = a.sp + (p.sp - a.sp) * k;'], ['Object.assign(v, b); if (k < 1', 'copyRec(v, b); if (k < 1'],
  ],
};
