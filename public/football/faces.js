/* تعابير الوجه: أي شعور يظهر على اللاعب، حسب ما يحدث في المباراة */
const MOOD = { none: 0, joy: 1, shout: 2, effort: 3, sad: 4, wow: 5, angry: 6, tired: 7 };
/* أوزان التعابير الثمانية: رمش، ابتسامة، صراخ، جهد، حزن، دهشة، غضب، تعب */
const MOODW = [[0, .06, 0, 0, 0, 0, 0, 0], [0, 1, .1, 0, 0, .1, 0, 0], [0, .3, 1, 0, 0, .2, 0, 0], [0, 0, .1, 1, 0, 0, 0, 0], [0, 0, 0, 0, 1, 0, 0, .25], [0, 0, .2, 0, .15, 1, 0, 0], [0, 0, .12, .1, 0, 0, 1, 0], [0, 0, .1, .1, 0, 0, 0, 1]];
function moodOf(m, p, time) {
  if (p.ref) return 0; const won = t => t === p.team, talk = Math.sin(time * 2.1 + p.id * 2.3);
  if (m.state === 'goal' || m.state === 'goaldone') { const g = m.gl; if (!won(g.team)) return m.st > .25 ? 4 : 5; return p === g.p ? (talk > -.45 ? 2 : 1) : talk > .1 ? 2 : 1; }
  if (m.state === 'end' && m.winner >= 0) return won(m.winner) ? (talk > .3 ? 2 : 1) : 4;
  if (p.emo && p.emo.t > time) return p.emo.v;
  if (p.an === AN.fall || p.an === AN.bump || p.an === AN.slide || p.an === AN.dive || p.an === AN.head || p.an === AN.kick && shotMv(p.mv)) return 3;
  if (p.call > 0) return 2; return p.stam < .5 && p.sp < 4 ? 7 : p.sp > 7.2 && talk > .2 || p.stam < .4 ? 3 : 0;
}
const feel = (p, v, s) => { if (p) p.emo = { v, t: time + s }; };
