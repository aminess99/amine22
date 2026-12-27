/* اللقطات السينمائية: مقدمة المباراة، البداية، ونهايتها. كلها عرض فقط، ولا تغيّر حالة المباراة */
const cine = { k: '', t: 0, kick: false, kt: 0, L: null, then: null };
const lineX = i => i < 11 ? -11.6 + i * .97 : i === 22 ? 0 : 11.6 - (i - 11) * .97;
function cineIntro(then) { cine.k = 'intro'; cine.t = 0; cine.then = then; cine.side = -1; camSnap = true; $('skip').textContent = 'تخطي المقدمة'; $('skip').hidden = false; hud.classList.add('off'); }
function cineStop() {
  if (cine.k !== 'intro') return; const f = cine.then; cine.then = null; $('skip').hidden = true; $('tv').hidden = true; wipe();
  setTimeout(() => { cine.k = ''; hud.classList.remove('off'); camSnap = true; cine.kick = true; cine.kt = 0; f?.(); }, 270);
}
/* بعد صافرة النهاية: الفائزون يحتفلون معاً، والكاميرا تدور حولهم */
function cineEnd() { const w = m.winner, g = m.goals.filter(g => g.team === w && !g.og && !g.p.off).pop(); cine.k = 'end'; cine.t = 0; cine.w = w; cine.cap = w < 0 ? -1 : g ? g.p.id : w * 11 + 9; camSnap = true; }
function cineReset() { cine.k = ''; cine.kick = false; cine.kt = 0; cine.then = null; $('tv').hidden = true; hud.classList.remove('off'); }
const kickCam = h => { if (!cine.kick || m.state !== 'set' || m.sp?.type !== 'kickoff') { if (m.state === 'play') cine.kick = false; return false; } cine.kt += h; if (cine.kt > TUNE.cine.kick) { cine.kick = false; return false; } return true; };
const kickNow = () => cine.kick && cine.kt > 0 && cine.kt < TUNE.cine.kick;
function cineStep(h) {
  cine.t += h; if (cine.k !== 'intro') return; const a = 2.7, D = TUNE.cine.intro - a, s = cine.t < a - .5 ? -1 : cine.t < a + D * .5 ? 0 : 1;
  if (s !== cine.side) { cine.side = s; const T = m.teams[s], e = $('tv'); e.hidden = s < 0; if (s >= 0) { e.innerHTML = `${shirt(m.kits[s])}<div><b class="d">${T.n}</b><span>التشكيلة <bdi dir="ltr">${m.cfg.forms[s]}</bdi></span></div>`; e.classList.remove('in'); void e.offsetWidth; e.classList.add('in'); } }
  if (cine.t > TUNE.cine.intro && cine.then) cineStop();
}
/* أماكن اللاعبين على الشاشة فقط */
function cineView() {
  for (let i = 0; i < 23; i++) {
    const p = m.pl[i] || m.ref, v = sim.vw[i]; if (cine.k === 'intro') { Object.assign(v, { off: false, x: lineX(i), z: 4 + (i === 22 ? .1 : 0), rot: Math.sin(i * 7.3) * .05, ph: 0, sp: 0, an: 0, at: 0, mv: 0, call: 0, look: false, dy: 1 }); continue; }
    if (v.off || p.ref) { if (p.ref) { v.x = -9; v.z = -8; } continue; } const t = cine.t, w = cine.w; v.sp = 0; v.call = 0; v.look = false; v.dy = 1; v.mv = 0;
    if (w < 0 || p.team !== w || !p.i) { v.an = w < 0 || p.team === w ? 0 : AN.sad; v.at = 1 + t; continue; }
    const c = p.id === cine.cap, k = (p.i * 7) % 10, a = k * .628 + .3, r = c ? 0 : 1.5 + (k % 3) * .62; v.x = Math.sin(a) * r; v.z = 6 + Math.cos(a) * r; v.rot = c ? .3 : a + Math.PI * (k % 2) + .4; v.an = AN.party; v.mv = c ? 4 : [0, 5, 2, 3][k % 4]; v.at = t + k * .17;
  }
}
function cineShot(b, por) {
  const t = cine.t; if (cine.k === 'end') { const w = cine.w, a = .35 + t * .13, r = (w < 0 ? 15 : por ? 9 : 7.4) + Math.min(3, t * .22), z = w < 0 ? 0 : 6; return { key: 'end', P: v3(Math.sin(a) * r, 1.9 + t * .1 + (w < 0 ? 3 : 0), z + Math.cos(a) * r), L: v3(0, 1.25, z), fov: por ? 56 : 36, k: 6 }; }
  /* تحليق فوق الملعب، ثم مرور واحد متصل أمام الفريقين */
  const D = TUNE.cine.intro, e = ease(t / 3.1), x = -14.5 + (t - 2.2) / (D - 2.2) * 27, A = v3(-43 + t * 3.2, 25 - t * .9, 39 - t * 1.5), AL = v3(-6 + t * 2, 0, -4), B = v3(x, 1.62, por ? 11.4 : 9.6), BL = v3(x + 2.6, 1.28, 4), P = A.lerp(B, e), L = AL.lerp(BL, e); return { key: 'intro', P, L, fov: (por ? 60 : 42) + ((por ? 44 : 31) - (por ? 60 : 42)) * e, k: 0 };
}
