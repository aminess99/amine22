// إحساس اللعب (2.19): هل تتباطأ الكرة عند الاستلام بدل أن تقف؟ هل تقفز إلى يد الحارس؟ هل يصطدم الزملاء؟ وهل للجسم أثر في التمرير والتسديد؟   node tests/football/feel.cjs
let sd = 4242; Math.random = () => { sd = sd + 0x6D2B79F5 | 0; let t = Math.imul(sd ^ sd >>> 15, 1 | sd); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };
const { Match, TEAMS, AN } = require('./load.cjs'), H = 1 / 60, hyp = Math.hypot; let bad = 0, n = 0; const ok = (k, v, d = '') => { n++; if (!v) bad++; console.log(v ? '✓' : '✗', k, d); }, mid = (a, p = .5) => a.sort((x, y) => x - y)[Math.min(a.length - 1, a.length * p | 0)];
/* مباريات كاملة */
const drop = [], leap = []; let mates = 0, tele = 0, on = 0, shots = 0, saves = 0, goals = 0, fouls = 0; const N = 8;
for (let g = 0; g < N; g++) {
  let half = 0, gain = 0; const touch = new Set(), m = new Match({ teams: [TEAMS[g * 3 % 16], TEAMS[(g * 3 + 5) % 16]], human: -1, diff: 2, half: 150, coach: true, on: e => { if (e === 'half') half = 1; } });
  for (let i = 0; m.state !== 'end' && i < 60000; i++) {
    const b = m.ball, B = { x: b.x, y: b.y, z: b.z, v: hyp(b.vx, b.vz), o: b.owner }, V = m.pl.map(p => [p.vx, p.vz]), st = m.state; m.step(H); if (half || m.state === 'half') { half = 0; m.secondHalf(); continue; } if (m.state === 'goaldone') { m.afterGoal(); continue; } if (st !== 'play' || m.state !== 'play') { gain = 0; continue; }
    if (b.owner && !B.o && b.owner.i && B.v > 8 && !b.owner.wind) gain = B.v; else if (gain) { if (b.owner && !b.owner.wind) drop.push(hyp(b.vx, b.vz) / gain); gain = 0; }
    if (b.owner) { const j = hyp(b.x - B.x, b.y - B.y, b.z - B.z) * 60; if (b.owner.an === AN.hold && j > 30) tele++; }
    for (let a = 0; a < 22; a++) for (let c = a + 1; c < (a < 11 ? 11 : 22); c++) { const p = m.pl[a], q = m.pl[c]; if (p.off || q.off) continue; const d = hyp(p.x - q.x, p.z - q.z), k = a * 22 + c; if (d < .75) { if (!touch.has(k)) { touch.add(k); if (-((V[c][0] - V[a][0]) * (q.x - p.x) + (V[c][1] - V[a][1]) * (q.z - p.z)) / (d || 1) > 2) mates++; } } else if (d > 1) touch.delete(k); }
  } for (const s of m.stats) { on += s.on; shots += s.shots; saves += s.save; fouls += s.foul; } goals += m.score[0] + m.score[1];
}
ok('الكرة تتباطأ عند الاستلام ولا تقف في إطار واحد', mid(drop) > .6 && mid(drop) < 1, `يبقى من سرعتها ${(mid(drop) * 100).toFixed(0)}% بعد أول إطار`);
ok('الكرة لا تقفز إلى يد الحارس', tele / N <= 1, `${(tele / N).toFixed(1)} في المباراة`); ok('الزملاء يتفادون بعضهم', mates / N < 32, `${(mates / N).toFixed(0)} اصطدام في المباراة`);
ok('ليست كل تسديدة على المرمى', on / shots > .35 && on / shots < .66, `${(100 * on / shots).toFixed(0)}%`); ok('الحارس يصد ولا يصد كل شيء', saves / (saves + goals) > .55 && saves / (saves + goals) < .85, `${(100 * saves / (saves + goals)).toFixed(0)}%`);
/* التمرير واتجاه الجسم: نقيس الخطأ والقوة لحظة الركل */
const scene = () => { const m = new Match({ teams: [TEAMS[0], TEAMS[5]], human: -1, half: 600, diff: 2 }), p = m.pl[6], q = m.pl[7]; m.setState('play'); m.sp = null; m.dir = [1, -1]; for (const o of m.pl) if (o !== p && o !== q) m.place(o, -45, 30 - o.id); return [m, p, q]; };
const pass = rot => { const e = [], v = []; for (let i = 0; i < 400; i++) { const [m, p, q] = scene(); m.place(p, 0, 0, rot); m.place(q, 14, 0, 0); m.own(p, 'loose'); Object.assign(m.ball, { x: .3, z: 0 }); m.passTo(p, q, 'pass', 1, 0); e.push(Math.abs(Math.atan2(m.ball.vz, m.ball.vx))); v.push(hyp(m.ball.vx, m.ball.vz)); } return [mid(e, .8), mid(v)]; }, fw = pass(Math.PI / 2), bk = pass(-Math.PI / 2);
ok('التمرير إلى الخلف أقل دقة وأضعف', bk[0] > fw[0] * 1.6 && bk[1] < fw[1] * .95, `الخطأ ${(fw[0] * 57.3).toFixed(1)}° ثم ${(bk[0] * 57.3).toFixed(1)}°، السرعة ${fw[1].toFixed(1)} ثم ${bk[1].toFixed(1)} م/ث`);
const wait = rot => { const [m, p] = scene(); m.place(p, 0, 0, rot); m.own(p, 'loose'); m.strike(p, 0, Math.PI / 2, () => { }); return p.wind.t; }; ok('يدير جسمه قبل التمرير خلفه، والتمرير أمامه فوري', wait(Math.PI / 2) < .08 && wait(-Math.PI / 2) > .1 && wait(-Math.PI / 2) <= .21, `${wait(Math.PI / 2).toFixed(2)} ثم ${wait(-Math.PI / 2).toFixed(2)} ث`);
/* التسديد والتوازن */
{ const [m, p] = scene(), at = (sway, jolt, bal) => { p.sway = sway; p.jolt = jolt ? m.t : -9; p.bal = bal; return m.offBal(p); }; const calm = at(0, 0, .8), hit = at(1, 1, .8), firm = at(1, 1, .95); ok('التسديد بعد دفعة أو دوران حاد أقل دقة، وصفة التوازن تخفف ذلك', calm < .01 && hit > .5 && firm < hit * .9, `زيادة الخطأ ${(hit * 100).toFixed(0)}% ثم ${(firm * 100).toFixed(0)}%`); }
console.log(bad ? `فشل ${bad} من ${n}` : `نجحت كل الفحوص: ${n}`); process.exit(bad ? 1 : 0);
