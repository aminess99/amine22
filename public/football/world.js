/* الملعب: العشب والمدرجات والجمهور والأضواء والمرميان والكرة */
class World {
  constructor(canvas, lvl = 2) { /* 0 أخف وضع، 1 هاتف، 2 حاسوب */
    this.lvl = lvl;
    const R = this.r = new THREE.WebGLRenderer({ canvas, antialias: lvl > 1 });
    R.shadowMap.enabled = true; R.shadowMap.type = THREE.PCFSoftShadowMap; R.toneMapping = THREE.ACESFilmicToneMapping; R.toneMappingExposure = 1.08;
    this.pr = 1; R.setPixelRatio(1);
    const S = this.s = new THREE.Scene(); S.fog = new THREE.Fog('#5a4a63', 120, 330); this.cam = new THREE.PerspectiveCamera(32, 2, .3, 500);
    S.add(new THREE.HemisphereLight('#dfe6ff', '#3f6a35', 1.7)); const L = this.sun = new THREE.DirectionalLight('#fff3df', 3); L.castShadow = true; L.shadow.mapSize.setScalar(lvl > 1 ? 2048 : 1024); Object.assign(L.shadow.camera, { left: -34, right: 34, top: 26, bottom: -26, near: 10, far: 120 }); L.shadow.bias = -.0006; L.shadow.normalBias = .03; S.add(L, L.target);
    const fill = new THREE.DirectionalLight('#a9b8ff', .9); fill.position.set(30, 25, -40); S.add(fill);
    this.u = { time: { value: 0 }, joy: { value: 0 } }; this.sky(); this.pitch(); this.stands(); this.goals(); this.boards(); this.makeBall(); this.marks();
  }
  sky() { const g = new THREE.SphereGeometry(320, 24, 12), t = canvasTex(4, 256, (x, w, h) => { const q = x.createLinearGradient(0, 0, 0, h); [[0, '#141a3c'], [.28, '#2c2f63'], [.42, '#8a5a7c'], [.49, '#ee9a6b'], [.53, '#6b4a5e'], [1, '#20202c']].forEach(c => q.addColorStop(...c)); x.fillStyle = q; x.fillRect(0, 0, w, h); }); this.s.add(new THREE.Mesh(g, new THREE.MeshBasicMaterial({ map: t, side: THREE.BackSide, fog: false }))); }
  pitch() {
    const W = 120, H = 82, pw = [768, 1024, 2048][this.lvl], k = pw / W, tex = canvasTex(pw, Math.round(pw * H / W), (x, w, h) => {
      x.fillStyle = '#2f7a2c'; x.fillRect(0, 0, w, h); const X = v => (v + W / 2) * k, Z = v => (v + H / 2) * k;
      const sw = 105 / 20; for (let i = -2; i < 22; i++) { x.fillStyle = i & 1 ? '#33802f' : '#296f29'; x.fillRect(X(-52.5 + i * sw), 0, sw * k + 1, h); }
      for (let i = 0; i < pw * 12; i++) { x.fillStyle = Math.random() < .5 ? 'rgba(255,255,180,.045)' : 'rgba(0,30,0,.07)'; x.fillRect(Math.random() * w, Math.random() * h, 1 + Math.random() * 3, 1 + Math.random() * 2); }
      for (const gx of [-49, 49]) for (let i = 0; i < 500; i++) { x.fillStyle = 'rgba(120,125,60,.028)'; x.beginPath(); x.arc(X(gx + gaussN() * 2.6), Z(gaussN() * 3), (6 + Math.random() * 10) * pw / 2048, 0, 7); x.fill(); }
      x.strokeStyle = 'rgba(255,255,255,.93)'; x.fillStyle = x.strokeStyle; x.lineWidth = .16 * k; const rect = (a, b, c, d) => x.strokeRect(X(a), Z(b), (c - a) * k, (d - b) * k), dot = (a, b) => { x.beginPath(); x.arc(X(a), Z(b), .2 * k, 0, 7); x.fill(); }, arc = (a, b, r, s, e) => { x.beginPath(); x.arc(X(a), Z(b), r * k, s, e); x.stroke(); };
      rect(-52.5, -34, 52.5, 34); x.beginPath(); x.moveTo(X(0), Z(-34)); x.lineTo(X(0), Z(34)); x.stroke(); arc(0, 0, 9.15, 0, 7); dot(0, 0);
      for (const s of [-1, 1]) { const q = (a, z) => rect(Math.min(s * 52.5, s * (52.5 - a)), -z, Math.max(s * 52.5, s * (52.5 - a)), z); q(16.5, 20.16); q(5.5, 9.16); dot(s * 41.5, 0); const c = s > 0 ? Math.PI : 0; arc(s * 41.5, 0, 9.15, c - .925, c + .925); for (const z of [-1, 1]) arc(s * 52.5, z * 34, 1, s > 0 ? (z > 0 ? Math.PI : Math.PI / 2) : (z > 0 ? -Math.PI / 2 : 0), s > 0 ? (z > 0 ? Math.PI * 1.5 : Math.PI) : (z > 0 ? 0 : Math.PI / 2)); }
    }); freeAfter(tex); tex.anisotropy = Math.min(this.lvl > 1 ? 16 : 4, this.r.capabilities.getMaxAnisotropy());
    const m = new THREE.Mesh(new THREE.PlaneGeometry(W, H), new THREE.MeshStandardMaterial({ map: tex, roughness: .95 })); m.rotation.x = -Math.PI / 2; m.receiveShadow = true; this.s.add(m);
    const o = new THREE.Mesh(new THREE.PlaneGeometry(260, 220), new THREE.MeshStandardMaterial({ color: '#4d3640', roughness: 1 })); o.rotation.x = -Math.PI / 2; o.position.y = -.05; this.s.add(o);
    const fl = new THREE.CylinderGeometry(.02, .02, 1.5, 6), fg = new THREE.PlaneGeometry(.45, .3); this.flags = []; for (const x of [-1, 1]) for (const z of [-1, 1]) { const p = new THREE.Mesh(fl, new THREE.MeshStandardMaterial({ color: '#fff' })); p.position.set(x * 52.5, .75, z * 34); const f = new THREE.Mesh(fg, new THREE.MeshStandardMaterial({ color: '#e5322d', side: THREE.DoubleSide })); f.position.set(.22, .6, 0); p.add(f); this.s.add(p); this.flags.push(p); }
  }
  /* كل المدرجات أحادية الوجه: لا تحجب الرؤية عندما تكون الكاميرا خلفها */
  stands() {
    const con = new THREE.MeshLambertMaterial({ color: '#6d6777' }), roofM = new THREE.MeshLambertMaterial({ color: '#d9d4de' }), wall = new THREE.MeshLambertMaterial({ color: '#a51f28' });
    const spots = [], quad = (a, b, c, d, m) => { /* وجّه السطح نحو الملعب */ const e = (p, q) => q.map((v, i) => v - p[i]), u = e(a, b), v = e(a, c), nn = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]; if (-nn[0] * a[0] + nn[1] * (10 - a[1]) - nn[2] * a[2] < 0) [b, d] = [d, b]; const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.Float32BufferAttribute([...a, ...b, ...c, ...a, ...c, ...d], 3)); g.computeVertexNormals(); const x = new THREE.Mesh(g, m); this.s.add(x); return x; };
    const side = (ang, dist, half, rows) => {
      const c = Math.cos(ang), n = Math.sin(ang), P = (u, y, d) => [u * c + (dist + d) * n, y, -u * n + (dist + d) * c];
      const tiers = [[0, 1.4, 15, 9, rows[0]], [17, 13, 16, 13, rows[1]]];
      for (const [d0, y0, dd, dy, nr] of tiers) {
        const g = half + d0 * .75, g2 = half + (d0 + dd) * .75; quad(P(g, y0, d0), P(g2, y0 + dy, d0 + dd), P(-g2, y0 + dy, d0 + dd), P(-g, y0, d0), con);
        quad(P(-g, y0 - (d0 ? 3 : 1.4), d0), P(g, y0 - (d0 ? 3 : 1.4), d0), P(g, y0, d0), P(-g, y0, d0), wall);
        for (let r = 0; r < nr; r++) { const f = (r + .5) / nr, w = half + (d0 + dd * f) * .75 - 1; for (let u = -w; u < w; u += .92) { if (Math.abs((u + 200) % 17) < 1.4 || Math.random() < [.72, .5, .07][this.lvl]) continue; const p = P(u + Math.random() * .3, y0 + dy * f, d0 + dd * f); spots.push([p, ang]); } }
      }
      const gr = half + 26; quad(P(-gr, 33, 14), P(-gr - 6, 30, 36), P(gr + 6, 30, 36), P(gr, 33, 14), roofM);
      quad(P(-gr, 31.4, 14), P(gr, 31.4, 14), P(gr, 33.1, 14), P(-gr, 33.1, 14), new THREE.MeshBasicMaterial({ color: '#fff6e2', fog: false }));
      quad(P(-g3(half), 25, 34), P(g3(half), 25, 34), P(g3(half) + 6, 31, 36), P(-g3(half) - 6, 31, 36), con);
    }; const g3 = h => h + 26;
    side(0, 41, 50, [13, 13]); side(Math.PI, 41, 50, [13, 13]); side(Math.PI / 2, 60, 33, [13, 13]); side(-Math.PI / 2, 60, 33, [13, 13]);
    const n = spots.length, g = new THREE.PlaneGeometry(...[[1.25, 1.5], [1.05, 1.4], [.8, 1.25]][this.lvl]); g.translate(0, .62, 0); const seed = new Float32Array(n); for (let i = 0; i < n; i++) seed[i] = Math.random(); g.setAttribute('seed', new THREE.InstancedBufferAttribute(seed, 1));
    const tex = canvasTex(64, 100, (x) => { x.clearRect(0, 0, 64, 100); x.fillStyle = '#fff'; x.beginPath(); x.roundRect(11, 40, 42, 60, 15); x.fill(); x.fillStyle = '#c99a78'; x.beginPath(); x.ellipse(32, 24, 12, 15, 0, 0, 7); x.fill(); x.fillStyle = '#2a1d18'; x.beginPath(); x.ellipse(32, 16, 13, 10, 0, 0, 7); x.fill(); });
    const m = new THREE.MeshLambertMaterial({ map: tex, alphaTest: .5 }); m.onBeforeCompile = s => { s.uniforms.time = this.u.time; s.uniforms.joy = this.u.joy; s.fragmentShader = s.fragmentShader.replace('#include <color_fragment>', 'diffuseColor.rgb*=mix(vColor*1.5,vec3(1.25),step(.6,vMapUv.y));'); s.vertexShader = 'attribute float seed;uniform float time,joy;\n' + s.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\n float js=max(joy,step(.93,seed)*.35);transformed.y+=abs(sin(time*(5.+seed*3.)+seed*40.))*js*.55;transformed.x+=sin(time*1.3+seed*50.)*.03;'); };
    const c = this.crowd = new THREE.InstancedMesh(g, m, n), o = new THREE.Object3D(); spots.forEach(([p, a], i) => { o.position.set(...p); o.rotation.y = a + Math.PI; o.scale.setScalar(.9 + Math.random() * .2); o.updateMatrix(); c.setMatrixAt(i, o.matrix); }); c.frustumCulled = false; this.spots = spots; this.s.add(c); this.paint(['#b5121b', '#ffffff'], ['#1d2f6f', '#ffffff']);
    const gl = canvasTex(128, 128, (x) => { const q = x.createRadialGradient(64, 64, 0, 64, 64, 64); q.addColorStop(0, 'rgba(255,250,235,.95)'); q.addColorStop(.2, 'rgba(255,240,215,.35)'); q.addColorStop(1, 'rgba(255,230,200,0)'); x.fillStyle = q; x.fillRect(0, 0, 128, 128); });
    for (const [x, z] of [[-60, -56], [-20, -56], [20, -56], [60, -56], [-75, 0], [75, 0]]) { const s = new THREE.Sprite(new THREE.SpriteMaterial({ map: gl, blending: THREE.AdditiveBlending, depthWrite: false, fog: false, opacity: .8 })); s.position.set(x, 32, z); s.scale.setScalar(17); this.s.add(s); }
  }
  paint(a, b) { const c = new THREE.Color(), rest = ['#e8e4ea', '#3a3542', '#c9b9a5', '#7e8aa5', '#b04a4a']; this.spots.forEach(([p], i) => { const t = p[0] < -6 + Math.sin(i) * 9 ? a : b, r = Math.random(); c.set(r < .55 ? t[0] : r < .78 ? t[1] : rest[Math.random() * 5 | 0]); c.multiplyScalar(.6 + Math.random() * .4); this.crowd.setColorAt(i, c); }); this.crowd.instanceColor.needsUpdate = true; }
  goals() {
    const m = new THREE.MeshStandardMaterial({ color: '#fff', roughness: .35 }), cyl = (l) => new THREE.CylinderGeometry(.06, .06, l, 10), net = canvasTex(64, 64, x => { x.clearRect(0, 0, 64, 64); x.strokeStyle = 'rgba(255,255,255,.95)'; x.lineWidth = 5; x.strokeRect(0, 0, 64, 64); });
    net.wrapS = net.wrapT = THREE.RepeatWrapping; this.nets = {};
    for (const s of [-1, 1]) {
      const G = new THREE.Group(); G.position.x = 52.5 * s; const add = (g, x, y, z, rx) => { const o = new THREE.Mesh(g, m); o.position.set(x, y, z); if (rx) o.rotation.x = rx; o.castShadow = true; G.add(o); };
      add(cyl(2.5), 0, 1.25, -3.72); add(cyl(2.5), 0, 1.25, 3.72); add(cyl(7.56), 0, 2.5, 0, Math.PI / 2);
      const nm = (w, h) => { const t = net.clone(); t.needsUpdate = true; t.repeat.set(w * 5, h * 5); return new THREE.MeshBasicMaterial({ map: t, transparent: true, opacity: .55, side: THREE.DoubleSide, depthWrite: false }); };
      const back = new THREE.Mesh(new THREE.PlaneGeometry(7.4, 2.5, 28, 10), nm(7.4, 2.5)); back.rotation.y = -Math.PI / 2 * s; back.position.set(2.05 * s, 1.25, 0); G.add(back); this.nets[s] = { m: back, base: back.geometry.attributes.position.array.slice(), t: 9, z: 0, y: 1 };
      for (const z of [-3.7, 3.7]) { const q = new THREE.Mesh(new THREE.PlaneGeometry(2.05, 2.5), nm(2.05, 2.5)); q.position.set(1.02 * s, 1.25, z); G.add(q); } const top = new THREE.Mesh(new THREE.PlaneGeometry(2.05, 7.4), nm(2.05, 7.4)); top.rotation.x = -Math.PI / 2; top.position.set(1.02 * s, 2.5, 0); G.add(top); this.s.add(G);
    }
  }
  hitNet(d) { const n = this.nets[d.s]; n.t = 0; n.z = d.z; n.y = d.y; n.a = Math.min(1.1, d.v / 22); }
  reboard() { for (const m of this.bm || []) { this.s.remove(m); m.geometry.dispose(); m.material.map.dispose(); } this.boards(); }
  boards() { this.bm = [];
    const words = ['صافرة', 'العب بنزاهة', 'كرة القدم للجميع', 'صوت واحد', 'احترم الحكم', 'ليلة كروية'], cols = ['#e5322d', '#ffffff', '#1f1b2e', '#ffffff', '#e5322d', '#1f1b2e'];
    const bw = this.lvl > 1 ? 3072 : 1536, t = canvasTex(bw, bw / 32, (x, w, h) => { const cw = w / 6; words.forEach((s, i) => { x.fillStyle = cols[i]; x.fillRect(i * cw, 0, cw + 1, h); x.fillStyle = cols[i] === '#ffffff' ? '#e5322d' : '#fff'; x.font = `${h * .67}px Lalezar,Arial`; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillText(s, (i + .5) * cw, h / 2 + 4); }); }); t.wrapS = THREE.RepeatWrapping; this.bt = [];
    const put = (l, x, z, r) => { const q = t.clone(); q.needsUpdate = true; q.repeat.x = l / 34; this.bt.push(q); const m = new THREE.Mesh(new THREE.PlaneGeometry(l, 1), new THREE.MeshBasicMaterial({ map: q, color: '#d8d8d8' })); m.position.set(x, .5, z); m.rotation.y = r; this.s.add(m); this.bm.push(m); };
    put(108, 0, -38.2, 0); put(108, 0, 38.2, Math.PI); put(72, -58, 0, Math.PI / 2); put(72, 58, 0, -Math.PI / 2);
  }
  makeBall() {
    const f = (1 + Math.sqrt(5)) / 2, V = []; for (const a of [-1, 1]) for (const b of [-f, f]) V.push([0, a, b], [a, b, 0], [b, 0, a]); V.forEach(v => { const l = Math.hypot(...v); v[0] /= l; v[1] /= l; v[2] /= l; });
    const t = canvasTex(256, 128, (x, w, h) => { const d = x.createImageData(w, h); for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) { const p = i / w * 6.2832, q = j / h * Math.PI, v = [-Math.cos(p) * Math.sin(q), Math.cos(q), Math.sin(p) * Math.sin(q)], s = V.map(a => a[0] * v[0] + a[1] * v[1] + a[2] * v[2]).sort((a, b) => b - a), o = (j * w + i) * 4, c = s[0] > .945 ? [229, 50, 45] : s[0] > .925 ? [30, 27, 46] : s[0] - s[1] < .012 ? [150, 150, 160] : [252, 252, 252]; d.data.set([...c, 255], o); } x.putImageData(d, 0, 0); });
    this.ball = new THREE.Mesh(new THREE.SphereGeometry(.125, 20, 14), new THREE.MeshStandardMaterial({ map: t, roughness: .4 })); this.ball.castShadow = true; this.s.add(this.ball); this.ax = new THREE.Vector3();
  }
  marks() {
    const b = (g, c, o = 1) => { const m = new THREE.Mesh(g, new THREE.MeshBasicMaterial({ color: c, transparent: true, opacity: o, depthWrite: false, side: THREE.DoubleSide })); this.s.add(m); return m; };
    const ring = (a, c, o) => { const g = new THREE.RingGeometry(a, a + .1, 36); g.rotateX(-Math.PI / 2); g.translate(0, .03, 0); return b(g, c, o); };
    this.ring = ring(.55, '#ffffff', .95); this.tgt = ring(.6, '#e5322d', .95); const c = new THREE.ConeGeometry(.2, .34, 4); c.rotateX(Math.PI); this.arrow = b(c, '#ff3b30'); this.arrow.material.depthTest = false; this.arrow.renderOrder = 5;
    const ag = new THREE.PlaneGeometry(.5, 6, 1, 1); ag.rotateX(-Math.PI / 2); ag.translate(0, .04, 4.2); this.aim = b(ag, '#ffffff', .6); this.aim.material.map = canvasTex(32, 192, x => { x.fillStyle = '#fff'; for (let i = 0; i < 5; i++) { x.globalAlpha = 1 - i * .17; const y = 160 - i * 36; x.beginPath(); x.moveTo(0, y); x.lineTo(16, y - 22); x.lineTo(32, y); x.lineTo(32, y + 9); x.lineTo(16, y - 13); x.lineTo(0, y + 9); x.fill(); } });
    this.aim.material.map.flipY = true; const rg = new THREE.RingGeometry(.24, .34, 28); this.ret = b(rg, '#ffe94a'); this.ret.material.depthTest = false; this.ret.renderOrder = 6; const dg = new THREE.Mesh(new THREE.CircleGeometry(.07, 16), new THREE.MeshBasicMaterial({ color: '#ff3b30', depthTest: false })); dg.renderOrder = 7; this.ret.add(dg); this.ret.rotation.y = Math.PI / 2;
    this.hideMarks();
  }
  hideMarks() { for (const k of ['ring', 'tgt', 'arrow', 'aim', 'ret']) this[k].visible = false; }
  setBall(b, h) { const m = this.ball, dx = b.x - m.position.x, dz = b.z - m.position.z, d = Math.hypot(dx, dz); if (d > 1e-4 && d < 3) { this.ax.set(dz / d, 0, -dx / d); m.rotateOnWorldAxis(this.ax, d / .125 * .6); } m.position.set(b.x, b.y + .015, b.z); }
  shadows(on) { this.sun.castShadow = on; }
  ratio(p) { this.pr = p; this.r.setPixelRatio(p); this.size(this.w, this.h); }
  size(w, h) { this.w = w; this.h = h; this.r.setSize(w, h, false); this.cam.aspect = w / h; this.cam.updateProjectionMatrix(); }
  draw(h, fx, fz) {
    this.u.time.value += h; for (const t of this.bt) t.offset.x += h * .012; this.sun.position.set(fx - 14, 46, fz + 26); this.sun.target.position.set(fx, 0, fz);
    for (const s of [-1, 1]) { const n = this.nets[s]; if (n.t > 1.6) continue; n.t += h; const a = n.m.geometry.attributes.position, k = n.a * Math.exp(-n.t * 2.6) * Math.cos(n.t * 7); for (let i = 0; i < a.count; i++) { const x = n.base[i * 3], y = n.base[i * 3 + 1], dz = x - n.z * s, dy = y + 1.25 - n.y; a.array[i * 3 + 2] = -k * Math.exp(-(dz * dz + dy * dy) * .9); } a.needsUpdate = true; }
    this.r.render(this.s, this.cam);
  }
}
const gaussN = () => (Math.random() + Math.random() + Math.random() - 1.5) * 1.3;
