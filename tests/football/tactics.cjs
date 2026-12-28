// المرحلة 4: هل تغيّر التعليمات التكتيكية سلوك الفريق فعلاً؟   node tests/football/tactics.cjs [مباريات]
const { Match, TEAMS } = require('./load.cjs'), N = +process.argv[2] || 40; /* 16 مباراة لا تكفي: التذبذب بين تشغيلين أكبر من الفارق المطلوب */
function play(tac) { // الفريق 0 بالتعليمات، والفريق 1 متوازن، ونفس القوة
  const r = { line: 0, ln: 0, press: 0, pn: 0, wide: 0, wn: 0, fwd: 0, pass: 0, passF: 0, long: 0, poss: 0, rec: 0, rn: 0, gd: 0, stam: 0, fwx: 0 };
  for (let g = 0; g < N; g++) {
    let end = 0, was = -1; const T = TEAMS[13], m = new Match({ teams: [T, T], human: -1, diff: 2, half: 100, coach: false, tac: [tac, null], on: (e, d) => { if (e === 'end') end = 1; if (e === 'kick' && d.p.team === 0 && (d.kind === 'pass' || d.kind === 'lob') && m.state === 'play') { r.pass++; r.passF += m.ball.vx * m.dir[0]; if (Math.hypot(m.ball.vx, m.ball.vz) > 17) r.long++; } } });
    for (let i = 0; !end && i < 60 * 400; i++) { m.step(1 / 60); if (m.state === 'half') m.secondHalf(); if (m.state === 'goaldone') m.afterGoal();
      if (m.state !== 'play' || i % 6) continue; const s = m.dir[0], b = m.ball;
      if (m.has === 1 && b.owner) { const d = m.act(0).filter(p => p.ln === 'df'); r.line += d.reduce((a, p) => a + p.x * s, 0) / d.length; r.ln++; if (b.x * s > 6) { r.press += Math.min(...m.act(0).slice(1).map(p => Math.hypot(p.x - b.x, p.z - b.z))); r.pn++; } r.fwx += Math.max(...m.act(0).map(p => p.x * s)) - b.x * s; }
      if (m.has === 0 && b.owner) { r.wide += Math.abs(b.z); r.wn++; } if (b.owner) { if (b.owner.team === 0 && was === 1) { r.rec += b.x * s; r.rn++; } was = b.owner.team; } }
    const [a, b] = m.stats; r.poss += a.poss / (a.poss + b.poss); r.gd += m.score[0] - m.score[1]; r.stam += m.act(0).reduce((q, p) => q + p.fit, 0) / m.act(0).length;
  }
  const f = (a, b) => +(a / b).toFixed(2); return { 'خط الدفاع': f(r.line, r.ln), 'بُعد الضاغط': f(r.press, r.pn), 'مكان الافتكاك': f(r.rec, r.rn), 'عرض الكرة': f(r.wide, r.wn), 'تمريرات': f(r.pass, N), 'تقدم التمريرة': f(r.passF, r.pass), 'استحواذ': f(r.poss * 100, N), 'أمام الكرة': f(r.fwx, r.ln), 'اللياقة': f(r.stam, N), 'فارق الأهداف': f(r.gd, N) };
}
const which = process.argv[3], C = { base: {}, high: { press: 2, line: 2 }, deep: { press: 0, line: 0 }, keep: { style: 'keep' }, counter: { style: 'counter' }, wings: { style: 'wings' } };
if (which) { console.log(JSON.stringify([which, play(C[which])])); process.exit(); }
const { execFile } = require('child_process'), names = Object.keys(C), R = {}; let next = 0;
const go = () => new Promise(ok => { const k = names[next++]; if (!k) return ok(); execFile('node', [__filename, N, k], (e, o) => { if (e) { console.log(e.message); process.exit(1); } R[k] = JSON.parse(o)[1]; ok(go()); }); });
Promise.all([go(), go(), go(), go()]).then(() => {
  console.table(R); const b = R.base, T = [['الخط المتقدم يصعد', R.high['خط الدفاع'] > b['خط الدفاع'] + 2], ['الخط المتأخر ينزل', R.deep['خط الدفاع'] < b['خط الدفاع'] - 2], ['الضغط العالي أقرب للكرة من الهادئ', R.high['بُعد الضاغط'] < R.deep['بُعد الضاغط']], ['الضغط العالي يتعب أكثر', R.high['اللياقة'] < R.deep['اللياقة']], ['الضغط العالي يفتك أعلى من الهادئ', R.high['مكان الافتكاك'] > R.deep['مكان الافتكاك'] + 2],
    ['الاستحواذ: تمريرات أكثر', R.keep['تمريرات'] > b['تمريرات'] * 1.1], ['الاستحواذ: تمرير أقل مباشرة', R.keep['تقدم التمريرة'] < b['تقدم التمريرة']], ['المرتدات: تمرير أكثر مباشرة', R.counter['تقدم التمريرة'] > R.keep['تقدم التمريرة'] + .5], ['المرتدات: مهاجم ينتظر أمام الكرة', R.counter['أمام الكرة'] > b['أمام الكرة'] + 1], ['الأطراف: لعب أعرض', R.wings['عرض الكرة'] > b['عرض الكرة'] + .8], ['لا خطة خارقة أو ميتة', Object.values(R).every(r => Math.abs(r['فارق الأهداف']) < 1.6)]];
  for (const [n, ok] of T) console.log(ok ? '✓' : '✗', n); const bad = T.filter(t => !t[1]).length; console.log(bad ? `فشل ${bad}` : `نجحت كل الفحوص: ${T.length}`); process.exit(bad ? 1 : 0);
});
