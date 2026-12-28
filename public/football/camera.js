/* نظام الكاميرا: مخرج يختار اللقطة، وعدسة تنتقل بينها بنعومة.
   1. camCfg   أرقام نوع الكاميرا المختار (tune.js) أو أرقام اللاعب المخصصة
   2. playShot كاميرا اللعب: نقطة تركيز مخمّدة تتبع حامل الكرة، وتكبير حسب المرمى وانتشار اللعب
   3. shotOf   أي لقطة الآن: لعب، بداية، ركلة، احتفال، بطاقة، إعادة، نهاية
   4. camera   الانتقال: موضع بـ Vector3.lerp ودوران بـ Quaternion.slerp */
const v3 = (x, y, z) => new THREE.Vector3(x, y, z), ease = x => { x = clamp(x, 0, 1); return x * x * x * (x * (x * 6 - 15) + 10); };
const cam = { p: null, l: null }, rig = { key: '', t: 1, dur: 0, tp: v3(0, 0, 0), tl: v3(0, 0, 0), q: new THREE.Quaternion(), fov: 32, vp: v3(0, 0, 0), from: { p: v3(0, 0, 0), q: new THREE.Quaternion(), v: v3(0, 0, 0), fov: 32, d: 30 } };
const _m4 = new THREE.Matrix4(), _q = new THREE.Quaternion(), _up = v3(0, 1, 0), _last = v3(0, 0, 0), _ray = new THREE.Ray(), cA = v3(0, 0, 0), cB = v3(0, 0, 0);
let partyA = null, partyS = { x: 0, v: 0 }, camSnap = true, joy = 0, time = 0;
/* نابض حرج التخميد: يصل بلا اهتزاز ولا تجاوز */
const spring = (s, to, T, h) => { const w = 2 / Math.max(.02, T), x = w * h, e = 1 / (1 + x + .48 * x * x + .235 * x * x * x), d = s.x - to, t = (s.v + w * d) * h; s.v = (s.v - w * t) * e; s.x = to + (d + t) * e; return s.x; };
const S1 = (x = 0) => ({ x, v: 0 }), fo = { ax: 0, az: 0, x: S1(), z: S1(), s: S1(1), q: S1(), l: S1(), c: S1() };
const PRE = TUNE.cam.presets;
{ const old = { side: 'wide', near: 'zoom', dyn: 'zoom', far: 'stadium', tall: 'vertical', fix: 'wide' }; if (old[opt.cam]) opt.cam = old[opt.cam]; if (opt.cam !== 'custom' && !PRE[opt.cam]) opt.cam = 'wide'; }
/* أرقام مخصصة محفوظة، تُقص إلى حدود الأشرطة حتى لا تكسر قيمة تالفة الكاميرا */
const camClean = c => { const r = { ...PRE[PRE[c?.base] ? c.base : 'wide'], base: PRE[c?.base] ? c.base : 'wide' }; for (const k in TUNE.cam.sliders) { const [a, b] = TUNE.cam.sliders[k], v = Number(c?.[k]); if (c && c[k] !== undefined && Number.isFinite(v)) r[k] = clamp(v, a, b); } return r; };
let custom = camClean(opt.camc); const _por = {};
function camCfg() {
  const c = opt.cam === 'custom' ? custom : PRE[opt.cam]; if (!portrait()) return c;
  const v = c.view === 'goal' ? c : PRE.vertical, P = TUNE.cam.portrait; return Object.assign(_por, v, { h: v.h * P.h, d: v.d * P.d, fov: Math.min(64, v.fov * P.fov), track: Math.max(v.track, P.track) });
}
/* أبعد مكان تقف فيه الكاميرا بهذا الارتفاع دون أن تدخل المدرج، مع اقتراب ناعم من الحد */
const standR = y => y < 14.8 ? Math.max(0, (y - 3.4) / .76) : Math.min(26, 15 + (y - 14.8) / .78), soft = (x, m, k = 7) => x < m - k ? x : m - k * Math.exp(-(x - m + k) / k);
function clearOf(P, y = P.y) { const r = standR(y) - .4, z = Math.sign(P.z) || 1, x = Math.sign(P.x) || 1; const [hx, hz, R] = W.lim || [60, 41, 0], X = Math.abs(P.x) - hx + R, Z = Math.abs(P.z) - hz + R; if (R && X > 0 && Z > 0) { const l = Math.hypot(X, Z), k = soft(l, R + r) / l; P.x = x * (hx - R + X * k); P.z = z * (hz - R + Z * k); } else { P.z = z * soft(Math.abs(P.z), hz + r); P.x = x * soft(Math.abs(P.x), hx + r); } P.y = clamp(P.y, 1.2, 31); return P; }
/* هل يقف لاعب بين العدسة والكرة وهو قريب منها؟ شعاع ضد كبسولة كل لاعب */
function hidden(P, b) {
  _ray.origin.copy(P); _ray.direction.set(b.x - P.x, Math.max(.2, b.y) - P.y, b.z - P.z); const L = _ray.direction.length(); _ray.direction.divideScalar(L || 1);
  for (const p of sim.vw) { if (p.off || p.id === undefined || b.owner && b.owner.id === p.id) continue; const dx = p.x - P.x, dz = p.z - P.z; if (dx * dx + dz * dz > 256) continue; if (Math.hypot(p.x - b.x, p.z - b.z) < 1.2) continue; cA.set(p.x, .2, p.z); cB.set(p.x, 1.75, p.z); if (_ray.distanceSqToSegment(cA, cB) < .2 && Math.hypot(dx, dz) < L) return true; } return false;
}
const cP = v3(0, 0, 0), cL = v3(0, 0, 0), play = { P: cP, L: cL, fov: 32, S: 1, q: 0 };
function playShot(h, b, snap) {
  const C = camCfg(), U = TUNE.cam, o = m.ball.owner, goal = C.view === 'goal', d = m.dir[0] || 1; let tx, tz;
  if (o) { const p = sim.at(o), s = m.dir[o.team]; tx = p.x * .7 + b.x * .3 + (goal ? 0 : s * U.lead * Math.min(1, .45 + p.sp / 12)); tz = p.z * .7 + b.z * .3; }
  else { tx = b.x + clamp((b.vx || 0) * U.ballLead, -7, 7); tz = b.z + clamp((b.vz || 0) * U.ballLead * .5, -3, 3);
    /* تمريرة في الطريق: تميل الكاميرا نحو من سيستلمها، حتى تراه قبل أن تصله */
    const T = m.ball.target || (m.ctl && m.ball.lastTeam === 0 ? m.ctl : null); if (T && !T.off && m.state === 'play') { const p = sim.at(T); tx += clamp((p.x - b.x) * U.toward, -9, 9); tz += clamp((p.z - b.z) * U.toward, -10, 10); } }
  tx = clamp(tx, -47, 47); tz = clamp(tz, -33, 33);
  /* انتشار اللعب: هل يظهر حامل الكرة ومن حوله؟ */
  const fov = C.fov * RAD, R = Math.hypot(C.h, C.d) / C.zoom, half = Math.tan(fov / 2) * W.cam.aspect * R, K = goal ? 'z' : 'x', c = goal ? fo.z.x : fo.x.x; let need = Math.abs((goal ? b.z : b.x) - c) + 4; const near = [], corner = m.state === 'set' && m.sp?.type === 'corner' ? 2 : 0;
  for (const p of sim.vw) { if (p.off || p.ref || p.id === undefined) continue; const e = Math.hypot(p.x - b.x, p.z - b.z); if (m.ctl && p.id === m.ctl.id && e < 34 || m.ball.target && m.ball.target.id === p.id) need = Math.max(need, Math.abs(p[K] - c) + 3); else if (e < 24) near.push([e, Math.abs(p[K] - c)]); }
  near.sort((x, y) => x[0] - y[0]); for (let i = 0; i < Math.min(U.crowd, near.length); i++) need = Math.max(need, near[i][1] + 2.5);
  const q0 = clamp((Math.abs(tx) - U.boxFrom) / (U.boxFull - U.boxFrom), 0, 1) * (1 - .45 * clamp((Math.abs(tz) - 16) / 16, 0, 1)), sp = clamp(need / (U.seen * half), .92, U.maxOut); let S0 = 1 + (sp - 1) * C.spread; if (!o && b.y > 3) S0 = Math.max(S0, 1 + .12 * C.spread); S0 = Math.max(S0 * (1 - C.box * q0), .62);
  if (snap) { fo.ax = tx; fo.az = tz; fo.x = S1(tx); fo.z = S1(tz); fo.s = S1(S0); fo.q = S1(q0); fo.l = S1(); fo.c = S1(corner); }
  else { const T = 2 / C.follow, a = 1 - Math.exp(-h / (.015 + C.smooth * .3)); fo.ax += (tx - fo.ax) * a; fo.az += (tz - fo.az) * a; spring(fo.x, fo.ax, T, h); spring(fo.z, fo.az, T * 1.15, h); spring(fo.s, S0, (S0 > fo.s.x ? U.zoomOut : U.zoomIn) * (.7 + C.smooth), h); spring(fo.q, q0, .9, h); spring(fo.c, corner, .8, h); }
  const fx = fo.x.x, fz = fo.z.x, S = fo.s.x, q = fo.q.x, D = C.d * S / C.zoom, H = C.h * Math.pow(S, .85) / C.zoom, set = fo.c.x; let f = fov;
  if (goal) { const w = Math.sin(C.a * RAD) * .7; cP.set(fx - d * D, H + set, fz * (C.track - .04) + fz * w); cL.set(fx + d * D * .3, 0, fz * (C.track + .04)); }
  else {
    const w = clamp(fx / 45, -1, 1), an = C.a * RAD * w * Math.sqrt(Math.abs(w)), lo = Math.max(0, fz - 4), z = fz * C.track + lo * lo / (lo + 9) * (1 - C.track) * 1.5, x = fx * (1 - C.pan), far = fx * C.pan; cP.set(x - Math.sin(an) * D, H + set, z + Math.cos(an) * D); cL.set(fx + Math.sin(an) * D * .1, 0, z - U.tilt * D);
    if (C.pan) f = 2 * Math.atan(Math.tan(f / 2) * Math.pow(Math.hypot(D, H) / Math.hypot(D, H, far), .75)); /* عدسة التلفاز تكبّر البعيد */
  }
  { const x = cP.x, z = cP.z, D0 = Math.hypot(x - fx, cP.y, z - cL.z); clearOf(cP); f = 2 * Math.atan(Math.tan(f / 2) * Math.pow(Math.max(1, D0 / Math.hypot(cP.x - fx, cP.y, cP.z - cL.z)), .6)); } const hid = m.state === 'play' && hidden(cP, b) ? 1 : 0; spring(fo.l, hid * U.lift, .55, h); if (fo.l.x > .01) cP.y += fo.l.x;
  play.fov = f / RAD; play.S = S; play.q = q; return play;
}
function shotOf(h, b) {
  const por = portrait(), wide = (x, y) => por ? x : y;
  if (mode === 'demo') { const a = time * .05 + 1, P = v3(Math.sin(a) * 36, 9 + Math.sin(time * .07) * 3, Math.cos(a) * 25), L = v3(b.x * .55, 1, b.z * .5); if (!por) { const f = L.clone().sub(P).normalize(); L.add(v3(-f.z, 0, f.x).multiplyScalar(9)); } else L.y -= 11; return { key: 'demo', P, L, fov: wide(58, 40), k: 1.2 }; }
  if (cine.k) return cineShot(b, por);
  if (rep) { const s = rep.s, P = rep.v ? v3(s * 58.5, 5.2, 9 + b.z * .15) : v3(b.x * .8 - s * 3, 3.4, b.z + 13), L = v3(b.x, rep.v ? b.y : Math.max(.8, b.y), b.z); return { key: 'rep' + rep.n, P, L, fov: wide(58, rep.v ? 36 : 34), k: 5 }; }
  if (m.state === 'pen' || m.pens && m.state !== 'end') { const Q = m.pen; if (Q) { const s = Q.s, u = 41.5 * s; return { key: 'pen', P: Q.keep ? v3(u - 7.5 * s, 2.6, 0) : v3(u - 6.6 * s, 2.3, -.5 * s), L: v3(52.5 * s, 1.35, 0), fov: wide(62, 36), k: 8 }; } }
  if (m.state === 'goal' && m.st > .9 || m.state === 'goaldone' && rig.key.startsWith('goal')) { /* أمام وجه المسجل، ثم تبتعد لترى الفريق والمدرج */
    const p = sim.at(m.gl.p); const to = 1.2 * Math.sin(p.rot); /* تبقى في جهة الكاميرا (وإليها يلتفت المحتفل) وتميل مع اتجاهه، فلا تدور دورة كاملة حوله */ if (partyA === null) partyS = S1(to); partyA = spring(partyS, to, .5, h); const v = m.gl.p;
    if (m.st < TUNE.cine.goalB && m.state === 'goal') { const a = partyA + .32, r = wide(6, 5.6); return { key: 'goalA', P: v3(p.x + Math.sin(a) * r + v.vx * .25, 1.75, p.z + Math.cos(a) * r + v.vz * .25), L: v3(p.x, 1.42, p.z), fov: wide(50, 34), k: 6 }; }
    const a = partyA - .35 - m.st * .06, r = wide(9.5, 8.4); return { key: 'goalB', P: v3(p.x + Math.sin(a) * r, 2.7, p.z + Math.cos(a) * r), L: v3(p.x, 1.5, p.z), fov: wide(54, 38), k: 4 };
  } partyA = null;
  if (m.ref.an === AN.card) { const r = m.ref, a = r.rot + .75, q = wide(5.4, 4.6); return { key: 'card', P: v3(r.x + Math.sin(a) * q, 1.7, r.z + Math.cos(a) * q), L: v3(r.x + Math.sin(r.rot) * .7, 1.35, r.z + Math.cos(r.rot) * .7), fov: wide(50, 34), k: 6 }; }
  if (kickCam(h)) { const s = m.dir[m.sp.team], t = cine.kt; return { key: 'kick', P: v3((-6.2 + t * .35) * s, 1.9 + t * .12, 4.4), L: v3(3 * s, 1.1, -1.2), fov: wide(56, 38), k: 9 }; }
  return { key: 'play', P: play.P, L: play.L, fov: play.fov, k: 0 };
}
function camera(h, b) {
  const c = W.cam, inPlay = mode === 'play' && !rep && !cine.k; if (inPlay) playShot(h, b, camSnap || rig.key.startsWith('rep') || !cam.p); const s = shotOf(h, b), r = rig, F = r.from;
  /* لقطة جديدة: قطع إذا غطتها ستارة، وإلا انتقال ناعم من حيث نحن */
  if (s.key !== r.key || camSnap) {
    const B = TUNE.cam.blend, dur = camSnap || !cam.p ? 0 : r.key === 'kick' && s.key === 'play' ? TUNE.cine.kickRise  : B[s.key] ? clamp(cam.p.distanceTo(s.P) / TUNE.cam.swoop, B[s.key], 1.8) : 0; r.tp.copy(s.P); r.tl.copy(s.L);
    if (dur) { F.p.copy(cam.p); F.q.copy(r.q); F.fov = c.fov; F.v.copy(r.vp).clampLength(0, 45); F.d = cam.p.distanceTo(cam.l); F.c = s.L.clone(); F.a0 = Math.atan2(cam.p.x - s.L.x, cam.p.z - s.L.z); F.R0 = Math.hypot(cam.p.x - s.L.x, cam.p.z - s.L.z); F.turn = angd(Math.atan2(s.P.x - s.L.x, s.P.z - s.L.z), F.a0); } r.dur = dur; r.t = 0; r.key = s.key; camSnap = false;
  } else if (s.k) { const q = 1 - Math.exp(-h * s.k); r.tp.lerp(s.P, q); r.tl.lerp(s.L, q); } else { r.tp.copy(s.P); r.tl.copy(s.L); }
  if (!cam.p) { cam.p = r.tp.clone(); cam.l = r.tl.clone(); } _last.copy(cam.p); _q.setFromRotationMatrix(_m4.lookAt(r.tp, r.tl, _up)); r.t += h * (m.state === 'play' && s.key === 'play' ? TUNE.cam.rush : 1); const D = r.tp.distanceTo(r.tl);
  if (r.t < r.dur) { const e = ease(r.t / r.dur), g = r.t * Math.max(0, 1 - r.t / r.dur); cA.copy(F.p).addScaledVector(F.v, g);
    if (s.key === 'goalA') { /* تدور حول المسجل وعينها عليه، بدل خط مستقيم يمر على مرمى فارغ */
      const L = r.tl, a1 = Math.atan2(r.tp.x - L.x, r.tp.z - L.z), R1 = Math.hypot(r.tp.x - L.x, r.tp.z - L.z); F.turn += angd(a1 - F.a0, F.turn); /* متصلة: لا تعكس جهة الدوران في منتصفه */
      const a = F.a0 + F.turn * e, R = F.R0 + (R1 - F.R0) * e; cam.p.set(F.c.x + (L.x - F.c.x) * e + Math.sin(a) * R + F.v.x * g * (1 - e), F.p.y + (r.tp.y - F.p.y) * e + F.v.y * g * (1 - e), F.c.z + (L.z - F.c.z) * e + Math.cos(a) * R + F.v.z * g * (1 - e)); cam.p.lerp(clearOf(cB.copy(cam.p)), 1 - e); _q.setFromRotationMatrix(_m4.lookAt(cam.p, L, _up)); r.q.copy(F.q).slerp(_q, ease(r.t / r.dur * 1.6));
    } else { cam.p.copy(cA).lerp(r.tp, e); r.q.copy(F.q).slerp(_q, e); }
     r.fov = F.fov + (s.fov - F.fov) * e; cam.l.set(0, 0, -(F.d + (D - F.d) * e)).applyQuaternion(r.q).add(cam.p); }
  else { cam.p.copy(r.tp); cam.l.copy(r.tl); r.q.copy(_q); r.fov = s.fov; }
  if (h > 1e-4) r.vp.copy(cam.p).sub(_last).divideScalar(h); c.position.copy(cam.p); c.quaternion.copy(r.q); if (Math.abs(c.fov - r.fov) > .005) { c.fov = r.fov; c.updateProjectionMatrix(); }
}
