/* الملعب: العشب والمدرجات والجمهور والأضواء والمرميان والكرة */
class World {
  constructor(canvas, lvl = 2) { /* 0 أخف وضع، 1 هاتف، 2 حاسوب */
    this.lvl = lvl;
    const R = this.r = new THREE.WebGLRenderer({ canvas, antialias: lvl > 1 });
    R.shadowMap.enabled = true; R.shadowMap.type = THREE.PCFSoftShadowMap; R.toneMapping = THREE.ACESFilmicToneMapping; R.toneMappingExposure = 1.08;
    if (!R.capabilities.isWebGL2) throw new Error('WebGL2'); this.pr = 1; R.setPixelRatio(1);
    const S = this.s = new THREE.Scene(); S.fog = new THREE.Fog('#5a4a63', 150, 380); this.cam = new THREE.PerspectiveCamera(32, 2, .3, 500);
    S.add(this.hemi = new THREE.HemisphereLight('#dfe6ff', '#3f6a35', 1.7)); const L = this.sun = new THREE.DirectionalLight('#fff3df', 3); L.castShadow = true; L.shadow.mapSize.setScalar(lvl > 1 ? 2048 : 1024); Object.assign(L.shadow.camera, { left: -34, right: 34, top: 26, bottom: -26, near: 10, far: 120 }); L.shadow.bias = -.0006; L.shadow.normalBias = .03; S.add(L, L.target);
    const fill = this.fill = new THREE.DirectionalLight('#a9b8ff', .9); fill.position.set(30, 25, -40); S.add(fill);
    this.u = { time: { value: 0 }, joy: { value: 0 }, wet: { value: 0 }, shade: { value: 0 }, shine: { value: new THREE.Color() }, sel: { value: new THREE.Vector3(0, 1, 0) }, pat: { value: 0 }, bnc: { value: new THREE.Color() }, plight: { value: null } }; this.tint = []; this.spots = []; const w = this.white = new THREE.DataTexture(new Uint8Array([255, 255, 255, 255]), 1, 1); w.needsUpdate = true; this.u.plight.value = w; this.dir = [-14, 46, 26]; this.lamps = []; this.sky(); this.pitch(); this.fans(); this.goals(); this.boards(); this.makeBall(); this.marks();
  }
  sky() { const g = new THREE.SphereGeometry(320, 24, 12), t = canvasTex(4, 256, (x, w, h) => { const q = x.createLinearGradient(0, 0, 0, h); [[0, '#141a3c'], [.28, '#2c2f63'], [.42, '#8a5a7c'], [.49, '#ee9a6b'], [.53, '#6b4a5e'], [1, '#20202c']].forEach(c => q.addColorStop(...c)); x.fillStyle = q; x.fillRect(0, 0, w, h); }); this.s.add(this.dome = new THREE.Mesh(g, new THREE.MeshBasicMaterial({ map: t, side: THREE.BackSide, fog: false }))); }
  /* العشب والخطوط تُحسب داخل بطاقة الرسوم: حادة من أي مسافة ولا تستهلك ذاكرة */
  pitch() {
    const n = this.lvl ? 512 : 256, tex = freeAfter(canvasTex(n, n, (x, w, h) => x.drawImage(HUMAN.grass, 0, 0, w, h), false)); tex.wrapS = tex.wrapT = THREE.RepeatWrapping; tex.anisotropy = Math.min(this.lvl > 1 ? 16 : 4, this.r.capabilities.getMaxAnisotropy());
    const low = canvasTex(64, 64, (x, w, h) => { const d = x.createImageData(w, h), g = Array.from({ length: 64 }, () => Math.random()), at = (i, j) => g[(i & 7) + (j & 7) * 8]; for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) { const u = i / 8, v = j / 8, a = Math.floor(u), b = Math.floor(v), f = u - a, k = v - b, F = f * f * (3 - 2 * f), K = k * k * (3 - 2 * k), q = (at(a, b) * (1 - F) + at(a + 1, b) * F) * (1 - K) + (at(a, b + 1) * (1 - F) + at(a + 1, b + 1) * F) * K; d.data.set([q * 255, q * 255, q * 255, 255], (j * w + i) * 4); } x.putImageData(d, 0, 0); }, false); low.wrapS = low.wrapT = THREE.RepeatWrapping;
    const mat = new THREE.MeshLambertMaterial({ color: '#ffffff' }); mat.onBeforeCompile = s => {
      s.uniforms.gt = { value: tex }; s.uniforms.wet = this.u.wet; s.uniforms.shade = this.u.shade; s.uniforms.shine = this.u.shine; s.uniforms.pat = this.u.pat; s.uniforms.plight = this.u.plight; s.uniforms.gl2 = { value: low }; s.vertexShader = 'varying vec2 vP;\n' + s.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvP=vec2(position.x,-position.y);');
      s.fragmentShader = `varying vec2 vP;uniform sampler2D gt,gl2;uniform sampler2D plight;uniform float wet,shade,pat;float bnd(float q){float a=fwidth(q)*1.2+.02,f=fract(q),b=mod(floor(q),2.);b=mix(b,1.-b,smoothstep(1.-a,1.+a,f)*.5);return f<a?mix(.5,b,smoothstep(0.,a,f)):b;}uniform vec3 shine;
        float bx(vec2 p,vec2 b){vec2 d=abs(p)-b;return abs(length(max(d,0.))+min(max(d.x,d.y),0.));}
        float lines(vec2 P){vec2 p=abs(P);float d=bx(P,vec2(52.5,34.));if(p.y<34.)d=min(d,p.x);d=min(d,abs(length(P)-9.15));
          d=min(d,bx(p-vec2(44.25,0.),vec2(8.25,20.16)));d=min(d,bx(p-vec2(49.75,0.),vec2(2.75,9.16)));float s=length(p-vec2(41.5,0.));if(p.x<36.)d=min(d,abs(s-9.15));d=min(d,min(s,length(P))-.06);
          if(p.x<52.5&&p.y<34.)d=min(d,abs(length(p-vec2(52.5,34.))-1.));return d;}
        ` + s.fragmentShader.replace('#include <map_fragment>', `
        vec3 gx=texture2D(gt,vP*.72).rgb;float g1=gx.r,g2=texture2D(gt,vP.yx*.115+.37).r,g3=texture2D(gl2,vP*.021).r,g4=texture2D(gl2,vP*.13+.5).r;
        float band=bnd((vP.x+52.5)/5.25);if(pat>1.5)band=bnd(length(vP)/5.25);else if(pat>.5){float k=bnd((vP.y+34.)/5.667);band=band+k-2.*band*k;}
        vec3 gc=mix(vec3(.035,.084,.016),vec3(.044,.110,.018),band);
        gc*=.40+.74*g1+.46*g2;gc*=.80+.40*g3;gc=mix(gc,gc*vec3(1.22,1.02,.8),g4*.22);gc=mix(gc,gc*mix(vec3(.72,1.06,.8),vec3(1.5,1.02,.72),gx.g),.55);
        /* خصل فاتحة ممتدة مع اتجاه القص، وبقع أغمق بينها */
        float f1=texture2D(gl2,vP*vec2(.34,1.35)+.13).r,f2=texture2D(gl2,vP*vec2(.83,2.7)+.61).r,f3=texture2D(gl2,vP.yx*vec2(.23,.31)+.29).r;gc*=.90+.20*f3;gc+=vec3(.030,.052,.008)*(smoothstep(.62,.95,f1*.5+f2*.55)*(.3+.8*g1));gc*=1.-.13*smoothstep(.55,.9,1.-(f1*.4+f2*.6));
        vec2 q=abs(vP)-vec2(49.6,0.);float w=exp(-dot(q*vec2(.42,.24),q*vec2(.42,.24)))*(.35+.65*g4);gc=mix(gc,vec3(.105,.098,.034)*(.6+.7*g1),w*.42);
        if(abs(vP.x)>54.5||abs(vP.y)>36.)gc*=.82;
        float ld=lines(vP),aa=max(fwidth(vP.x)+fwidth(vP.y),.004)*.55,ln=clamp((.062-ld)/aa+.5,0.,1.)*min(1.,.124/aa);gc=mix(gc,vec3(.74,.78,.72)*(.72+.42*g1),ln*.93);
        gc*=1.-.3*wet;vec4 pl=texture2D(plight,vec2(vP.x/120.+.5,vP.y/82.+.5));gc*=mix(1.,.5+.5*pl.r,shade)*(.72+.28*pl.g);diffuseColor.rgb=gc;`).replace('#include <opaque_fragment>', 'if(wet>.5){float fr=1.-abs(dot(normalize(vViewPosition),normal)),pd=texture2D(gl2,vP*.043+.2).r;outgoingLight+=shine*pow(fr,4.)*(.2+.1*pd)*(.5+.7*texture2D(gt,vP*.42).r);}\n#include <opaque_fragment>'); };
    const m = new THREE.Mesh(new THREE.PlaneGeometry(120, 82), mat); m.rotation.x = -Math.PI / 2; m.receiveShadow = true; this.s.add(m);
    const fl = new THREE.CylinderGeometry(.02, .02, 1.5, 6), fg = new THREE.PlaneGeometry(.45, .3); this.flags = []; for (const x of [-1, 1]) for (const z of [-1, 1]) { const p = new THREE.Mesh(fl, new THREE.MeshStandardMaterial({ color: '#fff' })); p.position.set(x * 52.5, .75, z * 34); const f = new THREE.Mesh(fg, new THREE.MeshStandardMaterial({ color: '#e5322d', side: THREE.DoubleSide })); f.position.set(.22, .6, 0); p.add(f); this.s.add(p); this.flags.push(p); }
  }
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
  /* شريط إعلانات ضوئي متصل بلونين لكل ملعب، بكلمات وأشكال من تصميم اللعبة */
  boards() { this.bm = []; const [bg, fg] = this.sta?.ex.ads || { 1: ['#101a44', '#ffffff'], 2: ['#0d3d28', '#ffe27a'], 3: ['#0b566f', '#ffffff'], 4: ['#0a0f96', '#ffe817'] }[this.sta?.id] || ['#101a44', '#ffffff'], words = ['العب بشغف', 'صافرة', 'كرة القدم للجميع', 'SAFARA', 'الملعب ملعبنا'], pal = ['#e5322d', '#ff8a1f', '#18a058', '#ffffff'];
    const bw = [1024, 2048, 4096][this.lvl], t = canvasTex(bw, bw / 32, (x, w, h) => {
      x.fillStyle = bg; x.fillRect(0, 0, w, h); x.font = `${h * .84}px Lalezar,Arial`; x.textAlign = 'left'; x.textBaseline = 'middle'; const ws = words.map(q => x.measureText(q).width), gap = (w - ws.reduce((p, q) => p + q, 0)) / words.length, u = Math.min(h * .72, gap / 4.4); let X = gap / 2;
      const shape = (k, X, Y) => { x.fillStyle = pal[k % 4]; x.beginPath(); if (k % 4 === 0) { x.moveTo(X, Y + u); x.lineTo(X + u * .8, Y); x.lineTo(X + u * .8, Y + u); } else if (k % 4 === 1) { x.arc(X, Y + u, u * .8, -Math.PI / 2, 0); x.lineTo(X, Y + u); } else if (k % 4 === 2) { x.moveTo(X, Y); x.lineTo(X + u * .3, Y); x.lineTo(X + u * .8, Y + u); x.lineTo(X + u * .5, Y + u); } else x.arc(X + u * .4, Y + u / 2, u * .34, 0, 7); x.fill(); };
      words.forEach((q, i) => { x.fillStyle = fg; x.fillText(q, X, h * .55); X += ws[i]; for (let k = 0; k < 3; k++) shape(k + i, X + gap / 2 - u * 1.5 + k * u * 1.05, (h - u) / 2); X += gap; });
    }); t.wrapS = THREE.RepeatWrapping; t.anisotropy = Math.min(8, this.r.capabilities.getMaxAnisotropy()); this.bt = [];
    const put = (l, x, z, r) => { const q = t.clone(); q.needsUpdate = true; q.repeat.x = l / 34; this.bt.push(q); const m = new THREE.Mesh(new THREE.PlaneGeometry(l, 1), new THREE.MeshBasicMaterial({ map: q, color: '#d8d8d8' })); m.position.set(x, .5, z); m.rotation.y = r; this.s.add(m); this.bm.push(m); };
    put(108, 0, -38.2, 0); put(108, 0, 38.2, Math.PI); put(72, -58, 0, Math.PI / 2); put(72, 58, 0, -Math.PI / 2); for (const x of [-1, 1]) for (const z of [-1, 1]) put(4.6, x * 56, z * 37.1, Math.atan2(-x, -z)); this.screens?.(t);
  }
  makeBall() {
    const f = (1 + Math.sqrt(5)) / 2, V = []; for (const a of [-1, 1]) for (const b of [-f, f]) V.push([0, a, b], [a, b, 0], [b, 0, a]); V.forEach(v => { const l = Math.hypot(...v); v[0] /= l; v[1] /= l; v[2] /= l; });
    const t = canvasTex(256, 128, (x, w, h) => { const d = x.createImageData(w, h); for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) { const p = i / w * 6.2832, q = j / h * Math.PI, v = [-Math.cos(p) * Math.sin(q), Math.cos(q), Math.sin(p) * Math.sin(q)], s = V.map(a => a[0] * v[0] + a[1] * v[1] + a[2] * v[2]).sort((a, b) => b - a), o = (j * w + i) * 4, c = s[0] > .945 ? [229, 50, 45] : s[0] > .925 ? [30, 27, 46] : s[0] - s[1] < .012 ? [150, 150, 160] : [252, 252, 252]; d.data.set([...c, 255], o); } x.putImageData(d, 0, 0); });
    this.ball = new THREE.Mesh(new THREE.SphereGeometry(.125, 20, 14), new THREE.MeshStandardMaterial({ map: t, roughness: .4 })); this.ball.castShadow = true; this.s.add(this.ball); this.ghost = [.34, .24, .16, .1, .05].map(o => { const g = new THREE.Mesh(this.ball.geometry, new THREE.MeshStandardMaterial({ map: t, roughness: .4, transparent: true, opacity: o, depthWrite: false })); g.visible = false; this.s.add(g); return g; }); this.ax = new THREE.Vector3();
  }
  marks() {
    const b = (g, c, o = 1) => { const m = new THREE.Mesh(g, new THREE.MeshBasicMaterial({ color: c, transparent: true, opacity: o, toneMapped: false, depthWrite: false, side: THREE.DoubleSide })); this.s.add(m); return m; };
    const ring = (a, c, o) => { const g = new THREE.RingGeometry(a, a + .13, 40); g.rotateX(-Math.PI / 2); g.translate(0, .03, 0); return b(g, c, o); };
    this.ring = ring(.78, '#ffffff', .72); this.tgt = ring(.6, '#e5322d', .95); const tri = () => { const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.Float32BufferAttribute([-.27, .34, 0, 0, -.12, 0, .27, .34, 0], 3)); return g; }, up = (c, k) => { const m = b(tri(), c); m.material.depthTest = false; m.renderOrder = 5; const e = b(tri(), '#1f1b2e', .75); e.material.depthTest = false; e.renderOrder = 4; e.scale.setScalar(1.28); e.position.y = -.035; m.add(e); m.scale.setScalar(k); return m; }; this.arrow = up('#10bdf0', 1.2); this.mate = up('#ffe94a', .9);
    /* خط التمرير: من الكرة إلى المستلم */
    const lg = new THREE.BufferGeometry(); lg.setAttribute('position', new THREE.Float32BufferAttribute([-.2, .035, .6, .2, .035, .6, .2, .035, 1, -.2, .035, 1], 3)); lg.setIndex([0, 1, 2, 0, 2, 3]); this.lane = b(lg, '#ffffff', .34); lg.attributes.position.setZ(0, .04); lg.attributes.position.setZ(1, .04);
    const cg = new THREE.BufferGeometry(), cp = []; for (const o of [0, .42, .84]) cp.push(-.34, .04, o, 0, .04, o + .4, 0, .04, o + .66, -.34, .04, o, 0, .04, o + .66, -.34, .04, o + .26, .34, .04, o, 0, .04, o + .66, 0, .04, o + .4, .34, .04, o, .34, .04, o + .26, 0, .04, o + .66); cg.setAttribute('position', new THREE.Float32BufferAttribute(cp, 3)); this.run = b(cg, '#17c7c4', .95);
    const ag = new THREE.PlaneGeometry(.5, 6, 1, 1); ag.rotateX(-Math.PI / 2); ag.translate(0, .04, 4.2); this.aim = b(ag, '#ffffff', .6); this.aim.material.map = canvasTex(32, 192, x => { x.fillStyle = '#fff'; for (let i = 0; i < 5; i++) { x.globalAlpha = 1 - i * .17; const y = 160 - i * 36; x.beginPath(); x.moveTo(0, y); x.lineTo(16, y - 22); x.lineTo(32, y); x.lineTo(32, y + 9); x.lineTo(16, y - 13); x.lineTo(0, y + 9); x.fill(); } });
    this.aim.material.map.flipY = true; const rg = new THREE.RingGeometry(.24, .34, 28); this.ret = b(rg, '#ffe94a'); this.ret.material.depthTest = false; this.ret.renderOrder = 6; const dg = new THREE.Mesh(new THREE.CircleGeometry(.07, 16), new THREE.MeshBasicMaterial({ color: '#ff3b30', depthTest: false })); dg.renderOrder = 7; this.ret.add(dg); this.ret.rotation.y = Math.PI / 2;
    this.hideMarks();
  }
  hideMarks() { for (const k of ['ring', 'tgt', 'arrow', 'aim', 'ret', 'mate', 'lane', 'run']) this[k].visible = false; }
  /* أثر الحركة: ما تراه عدسة حقيقية من كرة سريعة. يظهر فوق 13 م/ث ويزيد مع السرعة، ولا يطول أكثر من نصف متر */
  blurBall(b) { const v = Math.hypot(b.vx || 0, b.vy || 0, b.vz || 0), on = b.owner === null && v > 13, k = on ? Math.min(.5, (v - 9) * .022) / v / this.ghost.length : 0; this.ghost.forEach((g, i) => { g.visible = on; if (on) { const n = (i + 1) * k; g.position.set(b.x - b.vx * n, Math.max(.11, b.y + .015 - b.vy * n), b.z - b.vz * n); g.quaternion.copy(this.ball.quaternion); } }); }
  setBall(b, h) { this.blurBall(b); const m = this.ball, dx = b.x - m.position.x, dz = b.z - m.position.z, d = Math.hypot(dx, dz); const w = b.owner === null && b.wx !== undefined ? Math.hypot(b.wx, b.wy, b.wz) : 0; if (w > .5) { this.ax.set(b.wx / w, b.wy / w, b.wz / w); m.rotateOnWorldAxis(this.ax, Math.min(.9, w * h)); } else if (d > 1e-4 && d < 3) { this.ax.set(dz / d, 0, -dx / d); m.rotateOnWorldAxis(this.ax, d / .125 * .6); } m.position.set(b.x, b.y + .015, b.z); }
  shadows(on) { const n = on > 1 ? 2048 : 1024, s = this.sun.shadow; if (on && s.mapSize.x !== n) { s.mapSize.setScalar(n); s.map?.dispose(); s.map = null; } this.sun.castShadow = !!on; }
  ratio(p) { this.pr = p; this.r.setPixelRatio(p); this.size(this.w, this.h); }
  size(w, h) { this.w = w; this.h = h; this.r.setSize(w, h, false); this.cam.aspect = w / h; this.cam.updateProjectionMatrix(); }
  draw(h, fx, fz) {
    this.u.time.value += h; for (const t of this.bt) t.offset.x += h * .012; if (this.led) this.led.offset.x -= h * .012; this.roofs(); this.sun.position.set(fx + this.dir[0], this.dir[1], fz + this.dir[2]); if (this.rain?.visible) { this.rainU.o.value.copy(this.cam.position); this.drops.material.uniforms.o.value.set(fx, 0, fz); } this.sun.target.position.set(fx, 0, fz);
    for (const s of [-1, 1]) { const n = this.nets[s]; if (n.t > 1.6) continue; n.t += h; const a = n.m.geometry.attributes.position, k = n.a * Math.exp(-n.t * 2.6) * Math.cos(n.t * 7); for (let i = 0; i < a.count; i++) { const x = n.base[i * 3], y = n.base[i * 3 + 1], dz = x - n.z * s, dy = y + 1.25 - n.y; a.array[i * 3 + 2] = -k * Math.exp(-(dz * dz + dy * dy) * .9); } a.needsUpdate = true; }
    this.r.render(this.s, this.cam);
  }
}
const gaussN = () => (Math.random() + Math.random() + Math.random() - 1.5) * 1.3;
