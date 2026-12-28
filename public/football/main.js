/* حلقة اللعب والجودة والتشغيل */
/* قياس السلاسة: المتوسط، وأسوأ 1% من الإطارات */
const perf = { a: [], t: 0, reset() { this.a = []; this.t = 0; }, add(d) { if (d <= 0 || d > 1) return; this.a.push(d); if (this.a.length > 1800) this.a.shift(); this.t += d; if (this.t > .5) { this.t = 0; if (!$('perf').hidden) this.show(); } },
  stat() { const s = [...this.a].sort((x, y) => x - y), n = s.length; return n < 60 ? null : { avg: Math.round(n / s.reduce((x, y) => x + y, 0)), low: Math.round(1 / s[Math.min(n - 1, n * .99 | 0)]) }; },
  show() { const r = this.stat(), p = m && m.ctl; $('perf').innerHTML = r ? `<div><b>${r.avg}</b> إطار/ث</div><span>أبطأ لحظة ${r.low}</span><span>السرعة ${p ? (p.sp * 3.6).toFixed(0) : 0} كم/س</span><span>الأهداف ${m ? m.score[0] : 0}</span>` : 'جارٍ القياس…'; } };
let last = 0, fps = 0, fn = 0; const quality = () => { if (!W) return; const q = Q(); W.post.on = true; W.shadows(q.sh); squad.real(q.sh > 0); W.ratio(Math.min(devicePixelRatio || 1, q.pr)); };
function frame(t) {
  requestAnimationFrame(frame); if (!gate.ok(t, opt.fps)) return;
  if (!m || !W || mode === 'idle' || mode === 'load') { last = t; return; } const raw = (t - last) / 1000, h = Math.min(.05, raw || .016); last = t; time += h;
  if (mode === 'play' && !paused && !document.hidden) perf.add(raw); fps += raw; if (++fn === 90) { const a = fps / 90; const x = opt.fps === 30 ? .0175 : 0; if (a > .024 + x && a < .3 && mode === 'play' && !document.hidden) { if (W.post.on && W.g > 1) W.post.on = false; else if (W.pr > 1.05) W.ratio(Math.max(1, W.pr - .3)); else if (a > .034 + x) { W.shadows(false); squad.real(false); } } fps = fn = 0; }
  if (mode === 'play' && !rep && !paused && cine.k !== 'intro') { pads(); input(h); } if (cine.k) cineStep(h);
  if (m.online) { net.frame(h); if (!m) return; if (!rep) record(h); } else if (!paused && !rep && cine.k !== 'intro') { sim.run(h, S => { if (mode === 'play') record(S); return !paused; }); if (mode === 'demo') { if (m.state === 'half') m.secondHalf(); if (m.state === 'goaldone') { m.afterGoal(); } if (m.state === 'end' && m.st > 2) demo(); } }
  let b; if (rep) { const i = Math.floor(rep.t), f = frames[i], g = frames[Math.min(i + 1, frames.length - 1)]; if (!f || i >= frames.length - 1) { b = f ? drawSnap(f, f, 0, i, rep.c ?? time) : null; repNext(); } else { rep.c = (rep.c ?? time) + h * rep.sp; b = drawSnap(f, g, rep.t - i, i, rep.c); rep.t += h * 30 * rep.sp; } }
  if (!rep || !b) { b = sim.view(m.online || !!rep); if (cine.k) cineView(); squad.an.own = b.owner ? b.owner.id : -1; for (let i = 0; i < 23; i++) { const p = m.pl[i] || m.ref, v = sim.vw[i]; if (v.off || p.ref && (m.pens || m.cfg.solo)) { squad.hide(i); continue; } v.mood = cine.k === 'intro' ? 0 : m.online ? p.netMood : moodOf(m, p, time); squad.pose(i, v, time); } squad.flush(); }
  squad.focus(b, m.ctl ? m.ctl.id : -1, !opt.mm ? 0 : rep || cine.k ? N : Q().mm, time); W.setBall(b, h); squad.ballBlob(b); marks(); camera(h, b); squad.sort(W.cam, innerHeight * W.pr, Q().lod); squad.u.fx.value = cam.p.distanceTo(cam.l) * Math.tan(W.cam.fov * .00873) < 6.5 ? 1 : 0; joy = Math.max(0, joy - h * .16); W.u.joy.value = Math.max(joy, m.excite * .22); Sound.crowd(paused ? 0 : Math.max(m.excite, joy), mode === 'play' ? paused ? .4 : 1 : .25); if (mode === 'play' && !paused && !rep) commentTick(h); W.focus = rep || cine.k === 'end' ? cam.p.distanceTo(cam.l) : 0; W.draw(h, clamp(b.x, -44, 44), clamp(b.z, -28, 28)); tags();
  if (mode === 'play' && fn % 3 === 0) { radar(); if (fn % 30 === 0 || W.glow?.screen && !W.glow.screen.map) W.board(m.teams[0].n, m.teams[1].n, m.score.join(' - '), $('ck').textContent, m.kits[0].a, m.kits[1].a); const mi = m.pens ? 90 : m.min, cap = m.cap, x = Math.min(mi, cap), s = `${String(x | 0).padStart(2, '0')}:${String((x % 1) * 60 | 0).padStart(2, '0')}`; $('ck').textContent = m.pens ? 'ترجيح' : mi > cap ? `${cap}+${Math.ceil(mi - cap)}` : s; const p = m.ctl; if (p) { $('wn').textContent = p.name; $('ws').style.width = p.stam * 100 + '%'; } const pn = m.state === 'pen' || !!m.pens; hud.className = cine.k === 'intro' ? 'off' : m.state.startsWith('goal') || m.state === 'end' ? 'calm' : ''; rd.hidden = pn; hud.hidden = !!view && view !== 'pad' || !!rep; }
}
const size = () => { if (!W) return; W.size(innerWidth, innerHeight); camSnap = true; };
const fail = t => { running(false); mode = 'idle'; m = null; hud.hidden = true; ui.innerHTML = `<section class="home">${ART}<div class="side"><h1>صافرة</h1><p>${t}</p><button class="go" data-a="reload">إعادة التشغيل</button></div></section>`; };
A.reload = () => location.reload(); const noAssets = () => fail('تعذر تحميل ملفات اللاعبين. تحقق من الاتصال، ثم أعد التشغيل.');
/* تبديل الجودة أثناء اللعب: عالم جديد بالمباراة نفسها، بلا إعادة تشغيل. القديم يبقى معروضاً حتى تجهز الملفات */
let making = null;
function remake() {
  if (!W) return Promise.resolve(); const q = Q(); if (W.lvl === q.lvl && W.g === q.g) { quality(); return Promise.resolve(); } if (making) return making;
  HUMAN.ready = null; return making = Promise.all([HUMAN.load(), GFX.load()]).then(() => {
    making = null; const run = safe.run, old = W, e = $('gl'), n = e.cloneNode(false); W = null; old.end(); e.replaceWith(n); if (!world()) return; running(run);
    if (m) { W.env(m.env); const d = W.dir; squad.u.sd.value.set(d[0] / d[1], 1, d[2] / d[1]); W.setStadium(STAD.now); squad.dress(m); W.paint([m.kits[0].a, m.kits[0].b], [m.kits[1].a, m.kits[1].b]); } last = performance.now(); fps = fn = 0; if (Q().lvl !== W.lvl || Q().g !== W.g) return remake();
  }, () => { making = null; noAssets(); });
}
function world() {
  if (W) return true;
  try {
    running(true); W = new World($('gl'), Q().lvl, Q().g); squad = new Squad(W.s, W.lvl); quality(); size();
    const own = W; GFX.free(); $('gl').addEventListener('webglcontextlost', e => { if (W !== own) return; e.preventDefault(); safe.low = true; opt.q = 'low'; save('opt', opt); save('safe', safe); fail('أوقف الهاتف الرسوم لأن الذاكرة ممتلئة. أغلق بعض التبويبات، ثم أعد التشغيل. ستعمل اللعبة بأخف وضع.'); });
    return true;
  } catch (e) { console.error(e); W = null; fail('تعذر تشغيل الرسوم ثلاثية الأبعاد. حدّث المتصفح، ثم أعد التشغيل.'); return false; }
}
/* زر الرجوع في تطبيق أندرويد: يعيد false حين يكون الخروج هو المطلوب */
const back = () => {
  if (skipNow()) { } else if (view === 'home' || mode === 'idle' && !view) return false; else if (mode === 'play' && !view) doPause(); else if (view === 'pause') A.resume(); else if (PANELS.includes(view)) A.back();
  return true;
};
addEventListener('resize', size); window.SAF = { sim, cam, rig, cine, play, input: () => m && m.inp, get m() { return m; }, get W() { return W; }, get mode() { return mode; }, get rep() { return rep; }, perf, opt, A, safe, back }; requestAnimationFrame(frame);
if (phone) { mode = 'idle'; $('gl').hidden = true; show('home'); }
else Promise.all([HUMAN.load(), GFX.load(), STAD.load(STAD.pick(TEAMS[opt.a]))]).then(() => { if (!world()) return; running(false); demo(); show('home'); document.fonts?.load('40px Lalezar', 'صافرة').then(() => W.reboard()).catch(() => { }); }, noAssets);
