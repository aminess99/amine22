/* حلقة اللعب والجودة والتشغيل */
/* قياس السلاسة: المتوسط، وأسوأ 1% من الإطارات */
const perf = { a: [], t: 0, reset() { this.a = []; this.t = 0; }, add(d) { if (d <= 0 || d > 1) return; this.a.push(d); if (this.a.length > 1800) this.a.shift(); this.t += d; if (this.t > .5) { this.t = 0; if (!$('perf').hidden) this.show(); } },
  stat() { const s = [...this.a].sort((x, y) => x - y), n = s.length; return n < 60 ? null : { avg: Math.round(n / s.reduce((x, y) => x + y, 0)), low: Math.round(1 / s[Math.min(n - 1, n * .99 | 0)]) }; },
  show() { const r = this.stat(), p = m && m.ctl; $('perf').innerHTML = r ? `<div><b>${r.avg}</b> إطار/ث</div><span>أبطأ لحظة ${r.low}</span><span>السرعة ${p ? (p.sp * 3.6).toFixed(0) : 0} كم/س</span><span>الأهداف ${m ? m.score[0] : 0}</span>` : 'جارٍ القياس…'; } };
let last = 0, fps = 0, fn = 0; const quality = () => { if (!W) return; const q = Q(); W.shadows(q.sh); squad.real(q.sh > 0); W.ratio(Math.min(devicePixelRatio || 1, q.pr)); };
function frame(t) {
  requestAnimationFrame(frame); if (!gate.ok(t, opt.fps)) return;
  if (!m || !W || mode === 'idle' || mode === 'load') { last = t; return; } const raw = (t - last) / 1000, h = Math.min(.05, raw || .016); last = t; time += h;
  if (mode === 'play' && !paused && !document.hidden) perf.add(raw); fps += raw; if (++fn === 90) { const a = fps / 90; const x = opt.fps === 30 ? .0175 : 0; if (a > .024 + x && a < .3 && mode === 'play' && !document.hidden) { if (W.pr > 1.05) W.ratio(Math.max(1, W.pr - .3)); else if (a > .034 + x) { W.shadows(false); squad.real(false); } } fps = fn = 0; }
  if (mode === 'play' && !rep && !paused) { pads(); input(h); }
  if (m.online) { net.frame(h); if (!m) return; if (!rep) record(h); } else if (!paused && !rep) { const n = Math.ceil(h / .0168); for (let i = 0; i < n; i++) { m.step(h / n); if (mode === 'play') record(h / n); if (paused) break; } if (mode === 'demo') { if (m.state === 'half') m.secondHalf(); if (m.state === 'goaldone') { m.afterGoal(); } if (m.state === 'end' && m.st > 2) demo(); } }
  let b = m.ball; if (rep) { const i = Math.floor(rep.t), f = frames[i], g = frames[Math.min(i + 1, frames.length - 1)]; if (!f || i >= frames.length - 1) endReplay(); else { b = drawSnap(f, g, rep.t - i); rep.t += h * 30 * (frames.length - rep.t < 85 ? .5 : .95); } }
  if (!rep) { b = m.ball; squad.an.own = b.owner ? b.owner.id : -1; for (let i = 0; i < 23; i++) { const p = m.pl[i] || m.ref; if (p.off || p.ref && (m.pens || m.cfg.solo)) { squad.hide(i); continue; } p.dy = p.dive ? p.dive.y : 1; p.mood = m.online ? p.netMood : moodOf(m, p, time); squad.pose(i, p, time); } squad.flush(); }
  W.setBall(b, h); squad.ballBlob(b); marks(); camera(h, b); squad.sort(W.cam, innerHeight * W.pr, Q().lod); squad.u.fx.value = cam.p.distanceTo(cam.l) * Math.tan(W.cam.fov * .00873) < 6.5 ? 1 : 0; joy = Math.max(0, joy - h * .16); W.u.joy.value = Math.max(joy, m.excite * .22); Sound.crowd(paused ? 0 : Math.max(m.excite, joy), mode === 'play' ? paused ? .4 : 1 : .25); if (mode === 'play' && !paused && !rep) commentTick(h); W.draw(h, clamp(b.x, -44, 44), clamp(b.z, -28, 28)); tags();
  if (mode === 'play' && fn % 3 === 0) { radar(); const mi = m.pens ? 90 : m.min, cap = m.cap, x = Math.min(mi, cap), s = `${String(x | 0).padStart(2, '0')}:${String((x % 1) * 60 | 0).padStart(2, '0')}`; $('ck').textContent = m.pens ? 'ترجيح' : mi > cap ? `${cap}+${Math.ceil(mi - cap)}` : s; const p = m.ctl; if (p) { $('wn').textContent = p.name; $('ws').style.width = p.stam * 100 + '%'; } const pn = m.state === 'pen' || !!m.pens; hud.className = m.state.startsWith('goal') || m.state === 'end' ? 'calm' : ''; rd.hidden = pn; hud.hidden = !!view && view !== 'pad' || !!rep; }
}
const size = () => { if (!W) return; W.size(innerWidth, innerHeight); camSnap = true; };
const fail = t => { running(false); mode = 'idle'; m = null; hud.hidden = true; ui.innerHTML = `<section class="home">${ART}<div class="side"><h1>صافرة</h1><p>${t}</p><button class="go" data-a="reload">إعادة التشغيل</button></div></section>`; };
A.reload = () => location.reload(); const noAssets = () => fail('تعذر تحميل ملفات اللاعبين. تحقق من الاتصال، ثم أعد التشغيل.');
function world() {
  if (W) return true;
  try {
    running(true); W = new World($('gl'), Q().lvl); squad = new Squad(W.s, W.lvl); quality(); size();
    $('gl').addEventListener('webglcontextlost', e => { e.preventDefault(); safe.low = true; opt.q = 'low'; save('opt', opt); save('safe', safe); fail('أوقف الهاتف الرسوم لأن الذاكرة ممتلئة. أغلق بعض التبويبات، ثم أعد التشغيل. ستعمل اللعبة بأخف وضع.'); });
    return true;
  } catch (e) { console.error(e); W = null; fail('تعذر تشغيل الرسوم ثلاثية الأبعاد. حدّث المتصفح، ثم أعد التشغيل.'); return false; }
}
/* زر الرجوع في تطبيق أندرويد: يعيد false حين يكون الخروج هو المطلوب */
const back = () => {
  if (rep) endReplay(); else if (view === 'home' || mode === 'idle' && !view) return false; else if (mode === 'play' && !view) doPause(); else if (view === 'pause') A.resume(); else if (PANELS.includes(view)) A.back();
  return true;
};
addEventListener('resize', size); window.SAF = { get m() { return m; }, get W() { return W; }, get mode() { return mode; }, get rep() { return rep; }, perf, opt, A, safe, back }; requestAnimationFrame(frame);
if (phone) { mode = 'idle'; $('gl').hidden = true; show('home'); }
else HUMAN.load().then(() => { if (!world()) return; running(false); demo(); show('home'); document.fonts?.load('40px Lalezar', 'صافرة').then(() => W.reboard()).catch(() => { }); }, noAssets);
