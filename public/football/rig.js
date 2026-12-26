/* اللاعبون: أجسام مفصلية تُرسم بنسخ متكررة (InstancedMesh) لتبقى سريعة على الهاتف */
const V2 = (x, y) => new THREE.Vector2(x, y);
function lathe(pts, seg = 12, sx = 1, sz = 1) { const g = new THREE.LatheGeometry(pts.map(p => V2(p[0], p[1])), seg); g.scale(sx, 1, sz); g.computeVertexNormals(); return g; }
function canvasTex(w, h, draw, srgb = true) { const c = document.createElement('canvas'); c.width = w; c.height = h; draw(c.getContext('2d'), w, h); const t = new THREE.CanvasTexture(c); if (srgb) t.colorSpace = THREE.SRGBColorSpace; t.anisotropy = 4; return t; }
/* يحرر نسخة الصورة من الذاكرة بعد رفعها إلى بطاقة الرسوم */
const freeAfter = t => { t.onUpdate = () => { t.onUpdate = null; const c = t.image; setTimeout(() => { c.width = c.height = 1; }, 0); }; return t; };

function shirtTex(k, num, px = 256) {
  return canvasTex(px, px, (x, w, h) => {
    x.scale(px / 256, px / 256); w = h = 256;
    x.fillStyle = k.a; x.fillRect(0, 0, w, h); x.fillStyle = k.b;
    if (k.pat === 'stripes') for (let i = 0; i < 8; i++) x.fillRect(i * 32 + 8, 0, 16, h);
    if (k.pat === 'hoops') for (let i = 0; i < 4; i++) x.fillRect(0, 60 + i * 50, w, 20);
    if (k.pat === 'half') x.fillRect(64, 0, 128, 0), x.fillRect(0, 150, w, 106);
    if (k.pat === 'side') { x.fillRect(56, 0, 16, h); x.fillRect(184, 0, 16, h); }
    if (k.pat === 'chest') x.fillRect(0, 96, w, 34);
    if (k.pat === 'sash') { for (const o of [-256, 0]) { x.beginPath(); x.moveTo(o + 190, 0); x.lineTo(o + 240, 0); x.lineTo(o + 326, h); x.lineTo(o + 276, h); x.fill(); } }
    x.fillRect(0, 0, w, 9); x.fillRect(0, 246, w, 10);
    if (num) {
      if (k.pat !== 'side' && k.pat !== 'chest') { x.fillStyle = k.a; x.beginPath(); x.roundRect(84, 62, 88, 120, 14); x.fill(); }
      if (k.pat === 'chest') { x.fillStyle = k.a; x.fillRect(74, 90, 108, 46); }
      x.fillStyle = k.num; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = '900 112px "Arial Black",Impact,sans-serif'; x.save(); x.translate(128, 126); x.scale(num > 9 ? .74 : .95, 1); x.fillText(num, 0, 0); x.restore();
      x.font = '900 34px Arial,sans-serif'; x.fillText(num, 22, 62);
    }
    const g = x.createLinearGradient(0, 0, w, 0); [[0, 0], [.25, .22], [.5, 0], [.75, .22], [1, 0]].forEach(([p, a]) => g.addColorStop(p, `rgba(0,0,0,${a})`)); x.fillStyle = g; x.fillRect(0, 0, w, h);
  });
}
const faceTex = () => canvasTex(256, 128, (x, w, h) => {
  x.fillStyle = '#fff'; x.fillRect(0, 0, w, h); const cx = 64;
  for (const s of [-1, 1]) { x.fillStyle = '#fff'; x.beginPath(); x.ellipse(cx + s * 13, 63, 6, 3.6, 0, 0, 7); x.fill(); x.fillStyle = '#2a1a12'; x.beginPath(); x.arc(cx + s * 13, 63, 3, 0, 7); x.fill(); x.fillStyle = '#4a2f22'; x.fillRect(cx + s * 13 - 8, 53, 16, 3.4); x.fillStyle = 'rgba(90,40,25,.16)'; x.beginPath(); x.ellipse(cx + s * 13, 66, 10, 7, 0, 0, 7); x.fill(); }
  x.fillStyle = 'rgba(110,50,30,.35)'; x.fillRect(cx - 3, 72, 6, 5); x.fillStyle = '#9b4a3c'; x.beginPath(); x.ellipse(cx, 86, 9, 2.4, 0, 0, 7); x.fill();
});

const N = 23;
class Squad {
  constructor(scene, lvl = 2) {
    this.px = lvl > 1 ? 256 : 128;
    this.g = new THREE.Group(); scene.add(this.g); const G = {};
    G.torso = lathe([[.0, 0], [.145, 0], [.15, .06], [.155, .2], [.185, .36], [.195, .44], [.17, .5], [.1, .54], [.055, .56]], 18, 1.06, .66);
    G.hips = lathe([[0, -.13], [.13, -.12], [.158, -.02], [.152, .07], [0, .08]], 14, 1.06, .74);
    G.head = new THREE.SphereGeometry(.112, 18, 14); G.head.scale(.86, 1.12, .98); G.head.translate(0, .16, 0);
    const hair = new THREE.SphereGeometry(.12, 16, 10, 0, 6.283, 0, 1.62); hair.scale(.9, 1.08, 1.02); hair.rotateX(-.42); hair.translate(0, .172, -.006); G.hair = hair;
    G.neck = lathe([[.05, -.03], [.048, .09]], 10);
    G.sleeve = lathe([[0, .03], [.06, .015], [.07, -.03], [.068, -.12], [.062, -.17], [0, -.17]], 10);
    G.uarm = lathe([[.05, 0], [.046, -.14], [.04, -.28], [0, -.3]], 9); G.farm = lathe([[0, .02], [.041, 0], [.043, -.07], [.03, -.22], [0, -.23]], 9);
    G.hand = new THREE.SphereGeometry(.043, 8, 7); G.hand.scale(.75, 1.35, .95); G.hand.translate(0, -.27, 0);
    G.leg = lathe([[0, .07], [.085, .05], [.098, -.04], [.104, -.16], [.108, -.25], [.085, -.25]], 12);
    G.thigh = lathe([[.082, -.1], [.08, -.24], [.062, -.38], [.057, -.44], [0, -.46]], 11);
    G.sock = lathe([[.055, .0], [.06, -.05], [.066, -.13], [.056, -.24], [.04, -.36], [.04, -.41], [0, -.42]], 11);
    G.knee = new THREE.SphereGeometry(.059, 9, 8);
    const boot = new THREE.SphereGeometry(.1, 12, 8); boot.scale(.47, .42, 1.32); boot.translate(0, -.405, .062); G.boot = boot;
    const M = o => new THREE.MeshStandardMaterial({ roughness: .75, ...o }), im = (g, n, m) => { const x = new THREE.InstancedMesh(g, m || M(), n); x.castShadow = true; x.frustumCulled = false; this.g.add(x); return x; };
    this.im = { hips: im(G.hips, N), head: im(G.head, N, M({ map: faceTex(), roughness: .6 })), hair: im(G.hair, N, M({ roughness: .95 })), neck: im(G.neck, N), sleeve: im(G.sleeve, N * 2), uarm: im(G.uarm, N * 2), farm: im(G.farm, N * 2), hand: im(G.hand, N * 2), leg: im(G.leg, N * 2, M({ side: THREE.DoubleSide })), thigh: im(G.thigh, N * 2), knee: im(G.knee, N * 2), sock: im(G.sock, N * 2), boot: im(G.boot, N * 2, M({ roughness: .35 })) };
    this.torso = []; this.rigs = [];
    for (let i = 0; i < N; i++) {
      const t = new THREE.Mesh(G.torso, M()); t.castShadow = true; t.matrixAutoUpdate = false; t.frustumCulled = false; this.g.add(t); this.torso.push(t);
      const o = p => { const x = new THREE.Object3D(); if (p) p.add(x); return x; }, r = { root: o() }; r.tilt = o(r.root); r.hips = o(r.tilt); r.torso = o(r.hips); r.head = o(r.torso);
      r.torso.position.y = .05; r.head.position.y = .53; r.arm = []; r.fa = []; r.th = []; r.sh = [];
      for (const s of [1, -1]) { const a = o(r.torso); a.position.set(.205 * s, .45, 0); const f = o(a); f.position.y = -.28; const t2 = o(r.hips); t2.position.set(.088 * s, -.06, 0); const k = o(t2); k.position.y = -.43; r.arm.push(a); r.fa.push(f); r.th.push(t2); r.sh.push(k); }
      this.rigs.push(r);
    }
    /* ظل دائري بسيط يحل محل الظلال الحقيقية على الهواتف */
    const bg = new THREE.PlaneGeometry(1.3, 1.3); bg.rotateX(-Math.PI / 2); this.blob = new THREE.InstancedMesh(bg, new THREE.MeshBasicMaterial({ transparent: true, depthWrite: false, map: canvasTex(32, 32, x => { const q = x.createRadialGradient(16, 16, 2, 16, 16, 16); q.addColorStop(0, 'rgba(0,20,0,.62)'); q.addColorStop(1, 'rgba(0,20,0,0)'); x.fillStyle = q; x.fillRect(0, 0, 32, 32); }) }), N + 1); this.blob.frustumCulled = false; this.g.add(this.blob); this.bm = new THREE.Matrix4();
    this.zero = new THREE.Matrix4().makeScale(0, 0, 0); this.c = new THREE.Color();
  }
  dress(match) {
    const set = (m, i, c) => this.im[m].setColorAt(i, this.c.set(c)), kits = match.kits;
    for (let i = 0; i < N; i++) {
      const p = match.pl[i], ref = !p, k = ref ? { a: '#18181c', b: '#e8e14a', pat: 'side', sh: '#18181c', so: '#18181c', num: '#fff' } : p.i ? kits[p.team] : match.gkKits[p.team], L = ref ? ['#d9a679', '#17110e', '#111'] : p.look;
      const t = this.torso[i]; if (t.material.map) t.material.map.dispose(); t.material.map = freeAfter(shirtTex(k, ref ? 0 : p.num, this.px)); t.material.needsUpdate = true;
      set('hips', i, k.sh); set('head', i, L[0]); set('neck', i, L[0]); set('hair', i, L[1]);
      for (const j of [i * 2, i * 2 + 1]) { set('sleeve', j, k.pat === 'side' || k.pat === 'half' ? k.b : k.a); set('uarm', j, p && !p.i ? k.a : L[0]); set('farm', j, p && !p.i ? k.a : L[0]); set('hand', j, p && !p.i ? '#f4f4f4' : L[0]); set('leg', j, k.sh); set('thigh', j, L[0]); set('knee', j, L[0]); set('sock', j, k.so); set('boot', j, L[2]); }
    }
    for (const k in this.im) this.im[k].instanceColor.needsUpdate = true;
  }
  /* s: x y z rot ph sp an at side dy */
  pose(i, s, time) {
    const r = this.rigs[i], { an, at } = s, A = Math.min(1, s.sp / 7.2), w = Math.min(1, s.sp / 1.2), ph = s.ph, sn = Math.sin(ph); const br = Math.sin(time * 2 + i) * .02;
    let y = .9 + Math.abs(Math.cos(ph)) * .05 * A - .03 * A, lean = .04 + .2 * A, roll = 0, spin = 0, up = 0, tw = sn * .16 * A, hx = -.06 - .12 * A, hipz = 0;
    const amp = w * (.28 + .62 * A), th = [0, 0], kn = [0, 0], ar = [0, 0], fa = [0, 0], az = [.13, .13], tz = [.03, .03];
    for (const k of [0, 1]) { const q = ph + k * Math.PI; th[k] = -Math.sin(q) * amp - .1 * A; kn[k] = .06 + w * (.12 + .15 * A + 1.55 * A * Math.max(0, Math.cos(q - .25)) + .4 * Math.max(0, Math.cos(q - .25))); ar[k] = Math.sin(q) * amp * 1.05 + br; fa[k] = -(.22 + 1.25 * A * w); az[k] = .13 + .1 * A; }
    const e = (a, b) => { const t = Math.max(0, Math.min(1, (at - a) / (b - a))); return t * t * (3 - 2 * t); };
    if (an === AN.kick) { const f = e(0, .12), o = 1 - e(.22, .5), k = o; th[1] = th[1] * (1 - k) + k * (-.35 - f * .95); kn[1] = kn[1] * (1 - k) + k * (.5 - f * .4); th[0] = th[0] * (1 - k) + k * .12; kn[0] = kn[0] * (1 - k) + k * .22; ar[0] = -.9 * k + ar[0] * (1 - k); az[0] = .13 + .7 * k; az[1] = .13 + .6 * k; ar[1] = .7 * k + ar[1] * (1 - k); fa[0] = fa[1] = -.4; lean = lean * (1 - k) - .12 * k; tw = .3 * k; }
    else if (an === AN.slide) { const d = e(0, .16) * (1 - e(.68, .95)); y = y * (1 - d) + .24 * d; lean = lean * (1 - d) - 1.05 * d; th[1] = -.55 * d; kn[1] = .1; th[0] = -.9 * d; kn[0] = 1.5 * d; hx = .5 * d; ar[0] = .9 * d; ar[1] = .6 * d; az[0] = az[1] = .13 + .8 * d; roll = .25 * d; }
    else if (an === AN.dive) { const d = e(0, .3), u = e(.85, 1.25), k = d * (1 - u), hy = s.dy || 1; roll = s.side * 1.42 * k; const arc = Math.sin(Math.min(1, at / .62) * Math.PI); y = .9 * (1 - k) + k * (at < .62 ? .3 + arc * Math.max(.05, hy * .62) + (1 - Math.min(1, at / .62)) * .4 : .2); ar[0] = ar[1] = -2.9 * k; fa[0] = fa[1] = -.15; az[0] = az[1] = .06; th[0] = -.2 * k; th[1] = -.7 * k * (s.side > 0 ? 1 : .4); kn[0] = .3 * k; kn[1] = .9 * k; lean = 0; }
    else if (an === AN.head) { const j = Math.sin(Math.min(1, at / .6) * Math.PI); up = j * .5; lean = -.25 + e(.12, .32) * .75 * (1 - e(.4, .7)); hx = .2 - e(.12, .3) * .6; ar[0] = ar[1] = -.7 * j; az[0] = az[1] = .6 * j + .13; kn[0] = .7 * j; kn[1] = .9 * j; th[0] = .1; th[1] = -.2 * j; }
    else if (an === AN.party) { const j = Math.abs(Math.sin(at * 5 + i)); if (s.sp < 1.5) up = j * .22; ar[0] = ar[1] = -2.6 + Math.sin(at * 8 + i) * .2; az[0] = az[1] = .42; fa[0] = fa[1] = -.35; hx = -.3; lean = -.06; }
    else if (an === AN.throwin) { const f = at > 98 ? e(98.6, 98.8) : 0; ar[0] = ar[1] = -2.95 + f * 1.4; fa[0] = fa[1] = -.75 + f * .6; az[0] = az[1] = -.05; lean = -.14 + f * .4; }
    else if (an === AN.hold) { ar[0] = ar[1] = -.75; fa[0] = fa[1] = -1.05; az[0] = az[1] = -.14; }
    else if (an === AN.poke) { const k = Math.sin(Math.min(1, at / .4) * Math.PI); th[1] = th[1] * (1 - k) - 1 * k; kn[1] = kn[1] * (1 - k) + .15 * k; lean = -.12 * k + lean * (1 - k); y -= .1 * k; kn[0] += .5 * k; az[0] = az[1] = .13 + .6 * k; }
    else if (an === AN.fall) { const d = e(0, .28) * (1 - e(.75, 1.1)); y = y * (1 - d) + .2 * d; lean = lean * (1 - d) + 1.4 * d; ar[0] = ar[1] = -2.2 * d; th[0] = .1; th[1] = -.5 * d; kn[0] = .8 * d; kn[1] = 1.1 * d; hx = -.6 * d; }
    else if (an === AN.spin) { spin = s.side * e(0, .5) * 6.283; lean = .1; az[0] = az[1] = .7; y -= .05; }
    else if (an === AN.sad) { hx = .5; lean = .12; ar[0] = ar[1] = -.35; fa[0] = fa[1] = -1.5; az[0] = az[1] = .5; }
    if (s.sp < .8 && an === 0) { kn[0] += .1; kn[1] += .1; th[0] -= .06; th[1] -= .06; az[0] = az[1] = .16; }
    r.root.position.set(s.x, up, s.z); r.root.rotation.y = s.rot + spin; r.tilt.position.y = y; r.tilt.rotation.set(lean * .45, 0, roll); r.hips.rotation.y = -tw * .6;
    if (an === AN.slide || an === AN.fall) r.tilt.rotation.x = lean;
    r.torso.rotation.set(an === AN.slide || an === AN.fall ? 0 : lean * .8, tw * 1.6, hipz); r.head.rotation.set(hx - lean * .5 * (an === AN.fall || an === AN.slide ? 0 : 1), -tw, 0);
    for (const k of [0, 1]) { const g = k ? -1 : 1; r.arm[k].rotation.set(ar[k], 0, az[k] * g); r.fa[k].rotation.x = fa[k]; r.th[k].rotation.set(th[k] - r.tilt.rotation.x * (an === AN.slide || an === AN.fall ? 0 : .6), 0, tz[k] * g); r.sh[k].rotation.x = kn[k]; }
    this.blob.setMatrixAt(i, this.bm.makeTranslation(s.x, .025, s.z));
    r.root.updateMatrixWorld(true); const I = this.im, W = o => o.matrixWorld;
    this.torso[i].visible = true; this.torso[i].matrix.copy(W(r.torso)); this.torso[i].matrixWorldNeedsUpdate = true;
    I.hips.setMatrixAt(i, W(r.hips)); I.head.setMatrixAt(i, W(r.head)); I.hair.setMatrixAt(i, W(r.head)); I.neck.setMatrixAt(i, W(r.head));
    for (const k of [0, 1]) { const j = i * 2 + k; I.sleeve.setMatrixAt(j, W(r.arm[k])); I.uarm.setMatrixAt(j, W(r.arm[k])); I.farm.setMatrixAt(j, W(r.fa[k])); I.hand.setMatrixAt(j, W(r.fa[k])); I.leg.setMatrixAt(j, W(r.th[k])); I.thigh.setMatrixAt(j, W(r.th[k])); I.knee.setMatrixAt(j, W(r.sh[k])); I.sock.setMatrixAt(j, W(r.sh[k])); I.boot.setMatrixAt(j, W(r.sh[k])); }
  }
  hide(i) { this.torso[i].visible = false; this.blob.setMatrixAt(i, this.zero); for (const k in this.im) { const m = this.im[k]; if (m.count > N) { m.setMatrixAt(i * 2, this.zero); m.setMatrixAt(i * 2 + 1, this.zero); } else m.setMatrixAt(i, this.zero); } }
  ballBlob(b) { const k = Math.max(.12, .3 - b.y * .03); this.bm.makeScale(k, 1, k).setPosition(b.x, .027, b.z); this.blob.setMatrixAt(N, this.bm); this.blob.instanceMatrix.needsUpdate = true; }
  flush() { for (const k in this.im) this.im[k].instanceMatrix.needsUpdate = true; }
}
