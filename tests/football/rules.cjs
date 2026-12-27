// المرحلة 5: مباراة كاملة بكل القوانين: وقت إضافي، ترجيح، تبديلات، بطاقات.   node tests/football/rules.cjs [مباريات]
const { Match, TEAMS } = require('./load.cjs'), N = +process.argv[2] || 24;
const ev = {}, bad = [], S = { et: 0, etGoal: 0, pens: 0, subs: 0, maxSubs: 0, fit0: 0, n: 0, min: 0, late: 0 }; const err = (g, s) => bad.push(`مباراة ${g}: ${s}`);
for (let g = 0; g < N; g++) {
  let end = 0, sent = 0; const human = g % 3 ? -1 : 0, halves = [], m = new Match({ teams: [TEAMS[g % 16], TEAMS[(g + 7) % 16]], human, diff: g % 4, half: 60, cup: true, lazy: true, on: (e, d) => { const k = e === 'dead' ? 'dead:' + d.type + (d.info?.offside ? ':offside' : '') : e; ev[k] = (ev[k] || 0) + 1; if (d?.info?.card === 'red') sent++; if (e === 'end') end = 1; if (e === 'half') halves.push(d); if (e === 'pensNext') { S.pens++; m.startShootout(); } if (e === 'sub') { if (m.state === 'play') err(g, 'تبديل واللعب جارٍ'); if (d.out.team !== d.on.team || d.on.i !== d.out.i) err(g, 'تبديل في مكان خاطئ'); } } });
  m.begin(); if (g % 4 === 0) m.score = [1, 1];
  let i = 0, last = -1; for (; !end && i < 60 * 600; i++) {
    if (!human && i % 45 === 0) { Object.assign(m.inp, { x: Math.sin(i), z: Math.cos(i), sx: Math.sin(i), sy: Math.cos(i), mag: 1, sprint: i % 2 === 0 }); m.cmd(['pass', 'shoot', 'lob', 'through', 'skill', 'slide', 'switch'][i / 45 % 7], .5); }
    if (!human && i === 60 * 65) { if (!m.sub(0, 9, 5)) err(g, 'رُفض تبديل صحيح'); if (m.sub(0, 0, 5)) err(g, 'قُبل لاعب ميدان مكان الحارس'); if (m.sub(0, 9, 5) !== true) err(g, 'رُفض تعديل التبديل'); m.setForm(0, '3-5-2'); m.setTac(0, { style: 'wings', press: 2 }); }
    m.step(1 / 60); if (m.state === 'half') { m.secondHalf(); if (m.dir[0] !== (m.half % 2 ? 1 : -1)) err(g, 'اتجاه خاطئ'); last = -1; } if (m.state === 'goaldone') m.afterGoal();
    if (m.min < last - 1e-9 && !m.pens) err(g, 'الوقت رجع للخلف'); last = m.min; if (m.pl.length !== 22 || m.pl.some((p, k) => p.id !== k || !isFinite(p.x + p.z + p.rot))) { err(g, 'لاعب تالف'); break; }
    if (m.ctl && !m.pl.includes(m.ctl)) { err(g, 'التحكم بلاعب خرج'); break; }
  }
  if (!end) err(g, 'لم تنته ' + m.state); if (m.winner < 0) err(g, 'كأس بلا فائز'); if (Math.max(...m.used) > 5) err(g, 'أكثر من 5 تبديلات'); if (halves.includes(2)) { S.et++; if (!halves.includes(3)) err(g, 'وقت إضافي بلا شوط ثانٍ'); if (m.goals.some(x => x.min > 90)) S.etGoal++; }
  if (new Set(m.pl.filter(p => p.team === 0).map(p => p.who)).size !== 11) err(g, 'لاعب مكرر'); S.subs += m.used[0] + m.used[1]; S.maxSubs = Math.max(S.maxSubs, ...m.used); const old = m.pl.filter(p => p.i && p.who < 11 && !p.off); S.fit0 += old.reduce((a, p) => a + p.fit, 0) / old.length; S.n++;
}
const need = ['goal', 'half', 'end', 'sub', 'dead:throw', 'dead:corner', 'dead:goalkick', 'dead:freekick', 'dead:freekick:offside', 'save', 'post', 'pen'];
for (const k of need) if (!ev[k]) bad.push('لم تحدث: ' + k); if (!S.et || !S.pens) bad.push('لا وقت إضافي أو لا ترجيح');
console.log({ مباريات: N, 'وصلت للوقت الإضافي': S.et, 'هدف فيه': S.etGoal, ترجيح: S.pens, 'تبديلات للمباراة': +(S.subs / N).toFixed(1), 'أكثر فريق بدّل': S.maxSubs, 'لياقة الأساسيين في النهاية': +(S.fit0 / S.n).toFixed(2) }); console.log(bad.length ? bad.slice(0, 12).join('\n') + `\nفشل ${bad.length}` : 'نجحت كل الفحوص'); process.exit(bad.length ? 1 : 0);
