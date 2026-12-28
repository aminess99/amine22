/* بدء المباراة وأحداثها ورسائلها */
/* أسلوب الخصم حسب نقاط قوته وقوة فريقك */
const rivalPlan = (me, t) => { const d = ovr(t) - ovr(me); if (d < -5) return { style: Math.random() < .5 ? 'counter' : 'deep', press: 0, line: 0, mark: 0 }; const o = [[t.mid - t.att + 2, 'keep'], [t.att - t.mid + 1, 'wings'], [t.def - t.mid + 1, 'counter'], [t.att - t.def, 'high'], [t.def - t.att, 'long'], [2, 'balanced']].map(([v, s]) => [v + Math.random() * 4, s]).sort((x, y) => y[0] - x[0])[0][1]; return { style: o, press: d > 4 ? 2 : 1, line: d > 4 ? 2 : 1, mark: Math.random() * 3 | 0 }; };
/* المنتخب برقمه، والنادي بكائنه */
const teamOf = t => typeof t === 'object' ? t : TEAMS[t];
function begin(a, b, extra = {}, then) {
  const sid = STAD.pick(teamOf(a)), ready = W && STAD.now?.id === sid; Sound.start(); if (!ready) { mode = 'load'; ui.innerHTML = `<section class="home">${ART}<div class="side"><h1>صافرة</h1><p class="wait">جارٍ تجهيز الملعب…</p></div></section>`; }
  if (matchMedia('(pointer:coarse)').matches) { const d = document.documentElement; d.requestFullscreen?.().then(() => screen.orientation?.lock?.('landscape').catch(() => { })).catch(() => { }); }
  if (!ready) { const go = () => setTimeout(() => { if (world()) begin2(a, b, extra, then); }, 60); Promise.all([HUMAN.load(), STAD.load(sid), Promise.race([document.fonts?.load('40px Lalezar', 'صافرة') || 0, new Promise(r => setTimeout(r, 1500))]).catch(() => { })]).then(go, noAssets); return; }
  begin2(a, b, extra, then);
}
function begin2(a, b, extra = {}, then) {
  Voice.load(); Music.set(false); Sound.chN = 0; running(true); if (typeof a !== 'object') career = ''; $('gl').hidden = false; mode = 'play'; paused = false; frames = []; rep = null; $('big').hidden = true; $('pens').hidden = true; const ff = Object.keys(FORMS);
  const TA = teamOf(a), TB = teamOf(b); m = build(TA, TB, { human: 0, two: false, diff: opt.diff, half: opt.half, forms: [opt.form, pick(ff)], assist: opt.assist, asw: opt.asw, tac: [{ style: opt.style, press: opt.press, line: opt.line, mark: opt.mark }, rivalPlan(TA, TB)], hand: opt.hand && !extra.online, ...extra }); const film = m.film = opt.intro && !extra.solo && !extra.shoot && !m.online; cineReset(); m.begin();
  $('na').textContent = m.teams[0].n; $('nb').textContent = m.teams[1].n; $('ka').style.background = m.kits[0].a; $('kb').style.background = m.kits[1].a; show(''); wipe(); score(); if (film) cineIntro(() => { m.film = false; Sound.whistle(1, true); Sound.open(); }); else { if (extra.solo || extra.shoot) Sound.whistle(1); cine.kick = !extra.solo; }
  $('perf').hidden = !extra.solo; $('board').hidden = !!extra.solo; perf.reset(); if (!film) toast(extra.solo ? 'تدريب حر: تحرّك وسدّد' : extra.shoot ? 'ركلات الترجيح' : `${m.teams[0].n} ضد ${m.teams[1].n}`, 2200); if (!extra.solo) setTimeout(() => mode === 'play' && comment('begin'), 700); then?.();
}
function menu() { cineReset(); Voice.stop(); mode = 'demo'; paused = false; rep = null; $('big').hidden = true; $('pens').hidden = true; $('skip').hidden = true; running(false); crashed = false; if (phone) { mode = 'idle'; m = null; Sound.crowd(0, 0); $('gl').hidden = true; hud.hidden = true; } else demo(); show('home'); }
function demo() { let a = Math.random() * 16 | 0, b; do b = Math.random() * 16 | 0; while (b === a); m = build(TEAMS[a], TEAMS[b], { human: -1, half: 300, diff: 2, forms: ['4-3-3', '4-4-2'], env: { light: 'dusk', rain: 0 } }); m.begin(); }
const score = () => { $('sc').textContent = m.score[0] + ' - ' + m.score[1]; };
let tt; function toast(s, ms = 1500, c = '') { if (mode !== 'play') return; const t = $('toast'); t.textContent = s; t.className = 'on ' + c; clearTimeout(tt); tt = setTimeout(() => t.className = c, ms); }
function wipe() { const w = $('wipe'); w.classList.remove('go'); void w.offsetWidth; w.classList.add('go'); }
const buzz = n => { try { navigator.vibrate?.(n); } catch { } };
const TX = { throw: 'رمية تماس', corner: 'ركنية', goalkick: 'ركلة مرمى', freekick: 'ركلة حرة', pen: 'ركلة جزاء!' };
function onEvent(e, d) {
  if (mode !== 'play') return; /* العرض الخلفي صامت */
  if (!m.cfg.solo) comment(e, d);
  if (e === 'kick') { Sound.kick(d.pow); if (d.p.team === 0) buzz(d.kind === 'shot' ? 25 : 8); if (d.kind === 'shot') Sound.cheer(.12, .8); }
  else if (e === 'bounce') Sound.bounce(d); else if (e === 'post') { Sound.post(); Sound.miss(1); toast('في القائم!'); }
  else if (e === 'whistle') Sound.whistle(d); else if (e === 'tackle') { Sound.tone(110, 50, .1, .3); } else if (e === 'bump') Sound.tone(76, 42, .09, Math.min(.3, d * .04));
  else if (e === 'save') { feel(m.ball.last === d ? m.lastShooter : m.ball.last, 5, 1.6); Sound.glove(); Sound.cheer(.38, 1.2); d.team === 0 ? Sound.clap(.7) : Sound.miss(.7); toast('تصدٍّ رائع!'); } else if (e === 'net') { Sound.net(); W.hitNet(d); }
  else if (e === 'catch') Sound.glove(); else if (e === 'punch') { Sound.glove(); Sound.cheer(.2, .8); toast('أبعدها الحارس بقبضته'); } else if (e === 'spill') { Sound.glove(); Sound.cheer(.45, 1.2); toast('أفلتت من الحارس!'); } else if (e === 'rush') { Sound.cheer(.25, .9); toast('خروج موفق من الحارس'); }
  else if (e === 'added') { toast(`الوقت بدل الضائع: ${d} ${d === 1 ? 'دقيقة' : d === 2 ? 'دقيقتان' : 'دقائق'}`, 2200); }
  else if (e === 'adv') { Sound.cheer(.15, .7); toast('إتاحة فرصة', 1100); }
  else if (e === 'dead') { m.dq = { ...d, sent: false }; const i = d.info; if (i?.late) { Sound.whistle(1); toast(`بطاقة ${i.card === 'red' ? 'حمراء' : 'صفراء'} على الخطأ السابق: ${i.p.name}`, 1900, i.card); } else if (i?.offside) { Sound.whistle(1); toast('تسلل'); } else if (i?.foul) { if (i.p) feel(i.p, i.card ? 6 : 4, i.card ? 5 : 2); if (i.v) feel(i.v, 6, 2.2); Sound.whistle(1); i.p ? Sound.boo(i.card ? 1 : i.p.team ? .6 : .3) : Sound.cheer(.2, .9); buzz(40); toast(i.card === 'red' ? `بطاقة حمراء: ${i.p.name}` : i.card ? `بطاقة صفراء: ${i.p.name}` : (i.hand ? 'لمسة يد' + (d.type === 'pen' ? ': ركلة جزاء!' : '') : d.type === 'pen' ? 'ركلة جزاء!' : 'خطأ'), 1900, i.card === 'red' ? 'red' : i.card || ''); } else { if (d.type === 'goalkick' && time - (Voice.sh ?? -9) < 4) Sound.miss(.85); toast(`${TX[d.type]} لـ${m.teams[d.team].n}`, 1200); } }
  else if (e === 'second') cine.kick = true, cine.kt = 0; else if (e === 'cut') wipe(); else if (e === 'sub') { Sound.clap(d.team ? .25 : .55); squad.dress(m, true); toast(`تبديل ${m.teams[d.team].n}: دخل ${d.on.name} بدل ${d.out.name}`, 2400); } else if (e === 'set') { m.dq = null; if (d.type === 'kickoff') { if (m.online) { if (rep) endReplay(); if (['half', 'squad'].includes(view)) show(''); } frames = []; if (m.st === 0 && !m.film) { Sound.whistle(1, true); if (m.t < 1) Sound.open(); } } if (!d.quick) camSnap = true; }
  else if (e === 'goal') { recStop = 1.5; Sound.whistle(1); if (d.team === 0) Sound.cheer(1.1, 4.5); else { Sound.cheer(.5, 4.5); Sound.miss(.6); } buzz([60, 40, 120]); joy = d.team === 0 ? 1 : .5; score(); const b = $('big'); b.innerHTML = `<span class="d">${d.og ? 'هدف عكسي' : 'هدف!'}</span><p><b>${d.p.name}</b>الدقيقة ${d.min}${d.plus ? '+' + d.plus : ''}${d.assist ? `، صناعة ${d.assist.name}` : ''}</p>`; b.hidden = false; }
  else if (e === 'soloEnd') { if (d) { Sound.whistle(1); Sound.cheer(.5, 2); toast('هدف!'); } } else if (e === 'goalDone') { $('big').hidden = true; if (frames.length > 60) startReplay(); else endReplay(); }
  else if (e === 'half') { paused = true; if (m.online) paused = false; setTimeout(() => mode === 'play' && m.state === 'half' && show('half'), 900); }
  else if (e === 'pensNext') { toast('تعادل: إلى ركلات الترجيح', 2500); const M = m; setTimeout(() => { if (m === M && mode === 'play') { wipe(); setTimeout(() => m === M && M.startShootout(), 300); } }, 1800); }
  else if (e === 'pen') { camSnap = true; Sound.whistle(1); if (d.so) { pensUI(); if (m.pens.n[0] + m.pens.n[1] > 0) wipe(); } toast(d.human ? 'وجّه بالعصا، ثم اضغط تسديد' : d.keep ? 'اختر جهة القفز بالأزرار أو بالعصا' : '', 2600); }
  else if (e === 'penRes') { pensUI(); const g = d.out === 'goal'; if (d.out !== 'save') toast(g ? 'هدف!' : 'ضاعت!'); g ? Sound.cheer(.7, 1.6) : Sound.miss(.9); buzz(50); joy = g ? .7 : .2; }
  else if (e === 'end') { const w = m.winner; Sound.cheer(w === 0 ? 1 : .4, 4); if (w === 1) Sound.boo(.7); joy = w === 0 ? 1 : 0; const M = m, L = m.online ? 1500 : TUNE.cine.end * 1000; if (!m.online) setTimeout(() => { if (m === M && mode === 'play' && !rep) { wipe(); setTimeout(() => m === M && mode === 'play' && cineEnd(), 270); } }, 900); setTimeout(() => { if (m === M && mode === 'play') { paused = true; $('pens').hidden = true; view === 'pause' && show(''); clubDone(); show('end'); } }, L); }
}
function pensUI() { const P = m.pens, q = $('pens'), n = Math.max(5, P.r[0].length, P.r[1].length); q.hidden = false; q.innerHTML = [0, 1].map(t => `<div><b>${m.teams[t].n}</b>${Array.from({ length: n }, (_, i) => `<i class="${P.r[t][i] === undefined ? '' : P.r[t][i] ? 'g' : 'm'}"></i>`).join('')}</div>`).join(''); }
