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
    this.u = { time: { value: 0 }, joy: { value: 0 }, wet: { value: 0 }, shade: { value: 0 }, shine: { value: new THREE.Color() } }; this.dir = [-14, 46, 26]; this.lamps = []; this.sky(); this.pitch(); this.stands(); this.goals(); this.boards(); this.makeBall(); this.marks();
  }
  sky() { const g = new THREE.SphereGeometry(320, 24, 12), t = canvasTex(4, 256, (x, w, h) => { const q = x.createLinearGradient(0, 0, 0, h); [[0, '#141a3c'], [.28, '#2c2f63'], [.42, '#8a5a7c'], [.49, '#ee9a6b'], [.53, '#6b4a5e'], [1, '#20202c']].forEach(c => q.addColorStop(...c)); x.fillStyle = q; x.fillRect(0, 0, w, h); }); this.s.add(this.dome = new THREE.Mesh(g, new THREE.MeshBasicMaterial({ map: t, side: THREE.BackSide, fog: false }))); }
  /* العشب والخطوط تُحسب داخل بطاقة الرسوم: حادة من أي مسافة ولا تستهلك ذاكرة */
  pitch() {
    const n = this.lvl > 1 ? 512 : 256, tex = canvasTex(n, n, (x, w, h) => {
      x.fillStyle = '#808080'; x.fillRect(0, 0, w, h); const S = w / 256;
      for (let i = 0; i < 9000; i++) { const X = Math.random() * w, Y = Math.random() * h, l = (3 + Math.random() * 8) * S, a = (Math.random() - .5) * 1.1, v = Math.random(); x.strokeStyle = v < .5 ? `rgba(25,25,25,${.1 + v * .5})` : `rgba(235,235,235,${.05 + (v - .5) * .55})`; x.lineWidth = (.6 + Math.random() * .7) * S; for (const ox of [0, X > w - 12 * S ? -w : w]) for (const oy of [0, Y < 12 * S ? h : -h]) { x.beginPath(); x.moveTo(X + ox, Y + oy); x.lineTo(X + ox + Math.sin(a) * l, Y + oy - Math.cos(a) * l); x.stroke(); } }
    }, false); tex.wrapS = tex.wrapT = THREE.RepeatWrapping; tex.anisotropy = Math.min(this.lvl > 1 ? 16 : 4, this.r.capabilities.getMaxAnisotropy());
    const low = canvasTex(64, 64, (x, w, h) => { const d = x.createImageData(w, h), g = Array.from({ length: 64 }, () => Math.random()), at = (i, j) => g[(i & 7) + (j & 7) * 8]; for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) { const u = i / 8, v = j / 8, a = Math.floor(u), b = Math.floor(v), f = u - a, k = v - b, F = f * f * (3 - 2 * f), K = k * k * (3 - 2 * k), q = (at(a, b) * (1 - F) + at(a + 1, b) * F) * (1 - K) + (at(a, b + 1) * (1 - F) + at(a + 1, b + 1) * F) * K; d.data.set([q * 255, q * 255, q * 255, 255], (j * w + i) * 4); } x.putImageData(d, 0, 0); }, false); low.wrapS = low.wrapT = THREE.RepeatWrapping;
    const mat = new THREE.MeshLambertMaterial({ color: '#ffffff' }); mat.onBeforeCompile = s => {
      s.uniforms.gt = { value: tex }; s.uniforms.wet = this.u.wet; s.uniforms.shade = this.u.shade; s.uniforms.shine = this.u.shine; s.uniforms.gl2 = { value: low }; s.vertexShader = 'varying vec2 vP;\n' + s.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvP=vec2(position.x,-position.y);');
      s.fragmentShader = `varying vec2 vP;uniform sampler2D gt,gl2;uniform float wet,shade;uniform vec3 shine;
        float bx(vec2 p,vec2 b){vec2 d=abs(p)-b;return abs(length(max(d,0.))+min(max(d.x,d.y),0.));}
        float lines(vec2 P){vec2 p=abs(P);float d=bx(P,vec2(52.5,34.));if(p.y<34.)d=min(d,p.x);d=min(d,abs(length(P)-9.15));
          d=min(d,bx(p-vec2(44.25,0.),vec2(8.25,20.16)));d=min(d,bx(p-vec2(49.75,0.),vec2(2.75,9.16)));float s=length(p-vec2(41.5,0.));if(p.x<36.)d=min(d,abs(s-9.15));d=min(d,min(s,length(P))-.06);
          if(p.x<52.5&&p.y<34.)d=min(d,abs(length(p-vec2(52.5,34.))-1.));return d;}
        ` + s.fragmentShader.replace('#include <map_fragment>', `
        float g1=texture2D(gt,vP*.42).r,g2=texture2D(gt,vP.yx*.115+.37).r,g3=texture2D(gl2,vP*.021).r,g4=texture2D(gl2,vP*.13+.5).r;
        float st=(vP.x+52.5)/5.25,aw=fwidth(st)*1.2+.02,sf=fract(st),band=mod(floor(st),2.);band=mix(band,1.-band,smoothstep(1.-aw,1.+aw,sf)*.5);if(sf<aw)band=mix(.5,band,smoothstep(0.,aw,sf));
        vec3 gc=mix(vec3(.030,.098,.012),vec3(.052,.150,.020),band);
        gc*=.52+.62*g1+.36*g2;gc*=.86+.28*g3;gc=mix(gc,gc*vec3(1.22,1.02,.8),g4*.22);
        vec2 q=abs(vP)-vec2(49.6,0.);float w=exp(-dot(q*vec2(.42,.24),q*vec2(.42,.24)))*(.35+.65*g4);gc=mix(gc,vec3(.105,.098,.034)*(.6+.7*g1),w*.42);
        if(abs(vP.x)>54.5||abs(vP.y)>36.)gc*=.82;
        float ld=lines(vP),aa=max(fwidth(vP.x)+fwidth(vP.y),.004)*.55,ln=clamp((.062-ld)/aa+.5,0.,1.)*min(1.,.124/aa);gc=mix(gc,vec3(.74,.78,.72)*(.72+.42*g1),ln*.93);
        gc*=1.-.3*wet;gc*=1.-.42*shade*smoothstep(23.6,24.4,vP.y+vP.x*.03);diffuseColor.rgb=gc;`).replace('#include <opaque_fragment>', 'if(wet>.5){float fr=1.-abs(dot(normalize(vViewPosition),normal)),pd=texture2D(gl2,vP*.043+.2).r;outgoingLight+=shine*pow(fr,4.)*(.2+.1*pd)*(.5+.7*texture2D(gt,vP*.42).r);}\n#include <opaque_fragment>'); };
    const m = new THREE.Mesh(new THREE.PlaneGeometry(120, 82), mat); m.rotation.x = -Math.PI / 2; m.receiveShadow = true; this.s.add(m);
    const o = this.yard = new THREE.Mesh(new THREE.PlaneGeometry(260, 220), new THREE.MeshStandardMaterial({ color: '#4d3640', roughness: 1 })); o.rotation.x = -Math.PI / 2; o.position.y = -.05; this.s.add(o);
    const fl = new THREE.CylinderGeometry(.02, .02, 1.5, 6), fg = new THREE.PlaneGeometry(.45, .3); this.flags = []; for (const x of [-1, 1]) for (const z of [-1, 1]) { const p = new THREE.Mesh(fl, new THREE.MeshStandardMaterial({ color: '#fff' })); p.position.set(x * 52.5, .75, z * 34); const f = new THREE.Mesh(fg, new THREE.MeshStandardMaterial({ color: '#e5322d', side: THREE.DoubleSide })); f.position.set(.22, .6, 0); p.add(f); this.s.add(p); this.flags.push(p); }
  }
  /* كل المدرجات أحادية الوجه: لا تحجب الرؤية عندما تكون الكاميرا خلفها */
  stands() {
    const L = o => new THREE.MeshLambertMaterial(o), rep = (t, u, v) => { t.wrapS = t.wrapT = THREE.RepeatWrapping; t.repeat.set(u, v); return t; };
    /* صف مقاعد واحد يتكرر: مقعدان وممشى */
    const seat = canvasTex(64, 64, x => { x.fillStyle = '#85848b'; x.fillRect(0, 0, 64, 64); x.fillStyle = '#5b5a63'; x.fillRect(0, 40, 64, 24); x.fillStyle = '#a9a8b0'; x.fillRect(0, 0, 64, 9); for (const o of [3, 35]) { x.fillStyle = '#7d0f16'; x.fillRect(o, 14, 26, 32); x.fillStyle = '#c41f28'; x.beginPath(); x.roundRect(o, 11, 26, 22, 6); x.fill(); x.fillStyle = '#e2454b'; x.fillRect(o + 4, 13, 18, 3); } }); rep(seat, 1, 1);
    const stair = canvasTex(32, 32, x => { x.fillStyle = '#b9b8bd'; x.fillRect(0, 0, 32, 32); x.fillStyle = '#d5d4d8'; x.fillRect(0, 0, 32, 7); x.fillStyle = '#7e7d86'; x.fillRect(0, 14, 32, 3); x.fillRect(0, 29, 32, 3); x.fillStyle = '#d5d4d8'; x.fillRect(0, 17, 32, 5); }); rep(stair, 1, 1);
    const rail = canvasTex(64, 64, x => { x.clearRect(0, 0, 64, 64); x.fillStyle = '#e4e4e8'; x.fillRect(0, 2, 64, 6); x.fillRect(0, 30, 64, 3); x.fillRect(0, 2, 5, 62); for (let i = 1; i < 6; i++) x.fillRect(i * 11, 8, 2, 56); }); rep(rail, 1, 1);
    const seatM = L({ map: seat }), stairM = L({ map: stair }), railM = L({ map: rail, transparent: true, alphaTest: .3, side: THREE.DoubleSide }), roofM = L({ color: '#c9c6d0' }), con = L({ color: '#7d7a86' }), wall = L({ color: '#d9d8dd' }), band = L({ color: '#a51f28' });
    this.tint = [seatM, stairM, railM, roofM, con, wall, band].map(m => [m, m.color.clone()]); const spots = [], quad = (a, b, c, d, m, uv) => { const e = (p, q) => q.map((v, i) => v - p[i]), u = e(a, b), v = e(a, c), nn = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]], fl = -nn[0] * a[0] + nn[1] * (10 - a[1]) - nn[2] * a[2] < 0, [U, V] = uv || [1, 1], g = new THREE.BufferGeometry(), P = [a, b, c, d], T = uv?.length > 2 ? uv.slice(2) : [[0, 0], [U, 0], [U, V], [0, V]], o = fl ? [0, 2, 1, 0, 3, 2] : [0, 1, 2, 0, 2, 3]; g.setAttribute('position', new THREE.Float32BufferAttribute(o.flatMap(i => P[i]), 3)); g.setAttribute('uv', new THREE.Float32BufferAttribute(o.flatMap(i => T[i]), 2)); g.computeVertexNormals(); const x = new THREE.Mesh(g, m); this.s.add(x); return x; };
    const side = (ang, dist, half) => {
      const c = Math.cos(ang), n = Math.sin(ang), P = (u, y, d) => [u * c + (dist + d) * n, y, -u * n + (dist + d) * c];
      for (const [d0, y0, dd, dy, nr] of [[0, 1.7, 15, 8.4, 17], [17, 12.4, 16, 12.5, 17]]) {
        const g = half + d0 * .75, g2 = half + (d0 + dd) * .75, sw = .56; quad(P(-g, y0, d0), P(g, y0, d0), P(g2, y0 + dy, d0 + dd), P(-g2, y0 + dy, d0 + dd), seatM, [0, 0, [-g / sw / 2, 0], [g / sw / 2, 0], [g2 / sw / 2, nr], [-g2 / sw / 2, nr]]);
        /* الحاجز الأمامي والدرابزين */
        const yb = y0 - (d0 ? 2.6 : 1.7); quad(P(-g, yb, d0 - .5), P(g, yb, d0 - .5), P(g, y0 - .1, d0 - .5), P(-g, y0 - .1, d0 - .5), d0 ? band : wall); quad(P(-g, y0 - .1, d0 - .5), P(g, y0 - .1, d0 - .5), P(g, y0 + .02, d0 + .1), P(-g, y0 + .02, d0 + .1), wall); quad(P(-g, y0 - .1, d0 - .45), P(g, y0 - .1, d0 - .45), P(g, y0 + .95, d0 - .45), P(-g, y0 + .95, d0 - .45), railM, [g * 2 / 1.6, 1]);
        const gap = 13.5, k0 = Math.ceil(-g2 / gap); for (let k = k0; k * gap <= g2; k++) { const u = k * gap + gap / 2; if (Math.abs(u) > g - 1) continue; const e = .045; quad(P(u - .85, y0 + e, d0 - e), P(u + .85, y0 + e, d0 - e), P(u + .85, y0 + dy + e, d0 + dd - e), P(u - .85, y0 + dy + e, d0 + dd - e), stairM, [1, nr]); }
        for (let r = 0; r < nr; r++) { const f = (r + .35) / nr, w = half + (d0 + dd * f) * .75 - .6; for (let u = -w; u < w; u += sw * [1.6, 1.12, 1][this.lvl]) { const q = ((u + gap / 2) % gap + gap) % gap; if (q < 1.15 || q > gap - 1.15) continue; if (Math.random() < [.42, .2, .1][this.lvl] + (d0 ? .06 : 0)) continue; spots.push([P(u + (Math.random() - .5) * .14, y0 + dy * f - .12, d0 + dd * f), ang]); } }
      }
      const gr = half + 26; quad(P(-gr, 33, 14), P(-gr - 6, 30, 36), P(gr + 6, 30, 36), P(gr, 33, 14), roofM);
      quad(P(-gr, 31.4, 14), P(gr, 31.4, 14), P(gr, 33.1, 14), P(-gr, 33.1, 14), this.roofs); quad(P(-gr, 24.8, 33), P(gr, 24.8, 33), P(gr + 6, 31, 36), P(-gr - 6, 31, 36), con);
    };
    this.roofs = new THREE.MeshBasicMaterial({ color: '#fff6e2', fog: false }); side(0, 41, 50); side(Math.PI, 41, 50); side(Math.PI / 2, 60, 33); side(-Math.PI / 2, 60, 33);
    /* المتفرجون: صور حقيقية لمجسمات بشرية، هادئ ومحتفل، تتبدل مع الحماس */
    const n = spots.length, g = new THREE.PlaneGeometry(1.12, 1.68); g.translate(0, .72, 0); const seed = new Float32Array(n * 2); for (let i = 0; i < n; i++) { seed[i * 2] = Math.random(); seed[i * 2 + 1] = Math.random() * 8 | 0; } g.setAttribute('seed', new THREE.InstancedBufferAttribute(seed, 2));
    const im = HUMAN.crowd, cw = this.lvl ? 1024 : 512, tex = freeAfter(canvasTex(cw, cw * .375, (x, w, h) => x.drawImage(im, 0, 0, w, h))); tex.anisotropy = 1;
    const m = new THREE.MeshLambertMaterial({ map: tex, alphaTest: .45 }); m.onBeforeCompile = s => { s.uniforms.time = this.u.time; s.uniforms.joy = this.u.joy;
      s.fragmentShader = s.fragmentShader.replace('#include <color_fragment>', 'float mx=max(diffuseColor.r,max(diffuseColor.g,diffuseColor.b)),mn=min(diffuseColor.r,min(diffuseColor.g,diffuseColor.b));float gy=(1.-smoothstep(.05,.16,(mx-mn)/(mx+.001)))*smoothstep(.12,.3,mx);diffuseColor.rgb*=mix(vec3(1.),vColor*1.25,gy)*1.15;');
      s.vertexShader = 'attribute vec2 seed;uniform float time,joy;\n' + s.vertexShader.replace('#include <uv_vertex>', '#include <uv_vertex>\nfloat js=max(joy,step(.95,seed.x)*.5),tw=sin(time*(3.+seed.x*3.)+seed.x*50.);float up=step(1.-js*1.25,fract(seed.x*7.3+floor(time*.6+seed.x*9.)*.37))*step(-.55,tw);vMapUv=vec2((seed.y+uv.x)/8.,(1.-up+uv.y)*.5);').replace('#include <begin_vertex>', '#include <begin_vertex>\ntransformed.y+=up*abs(sin(time*(5.+seed.x*3.)+seed.x*40.))*.22*js;transformed.x+=sin(time*1.1+seed.x*50.)*.025;'); };
    this.tint.push([m, m.color.clone()]); const c = this.crowd = new THREE.InstancedMesh(g, m, n), o = new THREE.Object3D(); spots.forEach(([p, a], i) => { o.position.set(...p); o.rotation.y = a + Math.PI; const k = .9 + Math.random() * .16; o.scale.set(Math.random() < .5 ? k : k, k, k); o.updateMatrix(); c.setMatrixAt(i, o.matrix); }); c.frustumCulled = false; this.spots = spots; this.s.add(c); this.paint(['#b5121b', '#ffffff'], ['#1d2f6f', '#ffffff']);
    const gl = canvasTex(128, 128, (x) => { const q = x.createRadialGradient(64, 64, 0, 64, 64, 64); q.addColorStop(0, 'rgba(255,250,235,.95)'); q.addColorStop(.2, 'rgba(255,240,215,.35)'); q.addColorStop(1, 'rgba(255,230,200,0)'); x.fillStyle = q; x.fillRect(0, 0, 128, 128); });
    for (const [x, z] of [[-60, -56], [-20, -56], [20, -56], [60, -56], [-75, 0], [75, 0]]) { const s = new THREE.Sprite(new THREE.SpriteMaterial({ map: gl, blending: THREE.AdditiveBlending, depthWrite: false, fog: false, opacity: .8 })); s.position.set(x, 32, z); s.scale.setScalar(17); this.s.add(s); this.lamps.push(s); }
  }
  paint(a, b) { const c = new THREE.Color(), rest = ['#e8e4ea', '#4a4552', '#c9b9a5', '#7e8aa5', '#6d7f6a', '#94785f', '#39456b']; this.spots.forEach(([p], i) => { const t = p[0] < -6 + Math.sin(i) * 9 ? a : b, r = Math.random(); c.set(r < .4 ? t[0] : r < .55 ? t[1] : rest[Math.random() * 7 | 0]); c.multiplyScalar(.6 + Math.random() * .4); this.crowd.setColorAt(i, c); }); this.crowd.instanceColor.needsUpdate = true; }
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
    this.ring = ring(.55, '#ffffff', .95); this.tgt = ring(.6, '#e5322d', .95); const tri = () => { const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.Float32BufferAttribute([-.27, .34, 0, 0, -.12, 0, .27, .34, 0], 3)); return g; }, up = (c, k) => { const m = b(tri(), c); m.material.depthTest = false; m.renderOrder = 5; const e = b(tri(), '#1f1b2e', .75); e.material.depthTest = false; e.renderOrder = 4; e.scale.setScalar(1.28); e.position.y = -.035; m.add(e); m.scale.setScalar(k); return m; }; this.arrow = up('#ff3b30', 1.15); this.mate = up('#ffe94a', .9);
    /* خط التمرير: من الكرة إلى المستلم */
    const lg = new THREE.BufferGeometry(); lg.setAttribute('position', new THREE.Float32BufferAttribute([-.1, .035, .6, .1, .035, .6, .24, .035, 1, -.24, .035, 1], 3)); lg.setIndex([0, 1, 2, 0, 2, 3]); this.lane = b(lg, '#ffffff', .34); lg.attributes.position.setZ(0, .04); lg.attributes.position.setZ(1, .04);
    const cg = new THREE.BufferGeometry(), cp = []; for (const o of [0, .42, .84]) cp.push(-.34, .04, o, 0, .04, o + .4, 0, .04, o + .66, -.34, .04, o, 0, .04, o + .66, -.34, .04, o + .26, .34, .04, o, 0, .04, o + .66, 0, .04, o + .4, .34, .04, o, .34, .04, o + .26, 0, .04, o + .66); cg.setAttribute('position', new THREE.Float32BufferAttribute(cp, 3)); this.run = b(cg, '#ffe94a', .85);
    const ag = new THREE.PlaneGeometry(.5, 6, 1, 1); ag.rotateX(-Math.PI / 2); ag.translate(0, .04, 4.2); this.aim = b(ag, '#ffffff', .6); this.aim.material.map = canvasTex(32, 192, x => { x.fillStyle = '#fff'; for (let i = 0; i < 5; i++) { x.globalAlpha = 1 - i * .17; const y = 160 - i * 36; x.beginPath(); x.moveTo(0, y); x.lineTo(16, y - 22); x.lineTo(32, y); x.lineTo(32, y + 9); x.lineTo(16, y - 13); x.lineTo(0, y + 9); x.fill(); } });
    this.aim.material.map.flipY = true; const rg = new THREE.RingGeometry(.24, .34, 28); this.ret = b(rg, '#ffe94a'); this.ret.material.depthTest = false; this.ret.renderOrder = 6; const dg = new THREE.Mesh(new THREE.CircleGeometry(.07, 16), new THREE.MeshBasicMaterial({ color: '#ff3b30', depthTest: false })); dg.renderOrder = 7; this.ret.add(dg); this.ret.rotation.y = Math.PI / 2;
    this.hideMarks();
  }
  hideMarks() { for (const k of ['ring', 'tgt', 'arrow', 'aim', 'ret', 'mate', 'lane', 'run']) this[k].visible = false; }
  setBall(b, h) { const m = this.ball, dx = b.x - m.position.x, dz = b.z - m.position.z, d = Math.hypot(dx, dz); const w = b.owner === null && b.wx !== undefined ? Math.hypot(b.wx, b.wy, b.wz) : 0; if (w > .5) { this.ax.set(b.wx / w, b.wy / w, b.wz / w); m.rotateOnWorldAxis(this.ax, Math.min(.9, w * h)); } else if (d > 1e-4 && d < 3) { this.ax.set(dz / d, 0, -dx / d); m.rotateOnWorldAxis(this.ax, d / .125 * .6); } m.position.set(b.x, b.y + .015, b.z); }
  shadows(on) { const n = on > 1 ? 2048 : 1024, s = this.sun.shadow; if (on && s.mapSize.x !== n) { s.mapSize.setScalar(n); s.map?.dispose(); s.map = null; } this.sun.castShadow = !!on; }
  ratio(p) { this.pr = p; this.r.setPixelRatio(p); this.size(this.w, this.h); }
  size(w, h) { this.w = w; this.h = h; this.r.setSize(w, h, false); this.cam.aspect = w / h; this.cam.updateProjectionMatrix(); }
  draw(h, fx, fz) {
    this.u.time.value += h; for (const t of this.bt) t.offset.x += h * .012; this.sun.position.set(fx + this.dir[0], this.dir[1], fz + this.dir[2]); if (this.rain?.visible) { this.rainU.o.value.copy(this.cam.position); this.drops.material.uniforms.o.value.set(fx, 0, fz); } this.sun.target.position.set(fx, 0, fz);
    for (const s of [-1, 1]) { const n = this.nets[s]; if (n.t > 1.6) continue; n.t += h; const a = n.m.geometry.attributes.position, k = n.a * Math.exp(-n.t * 2.6) * Math.cos(n.t * 7); for (let i = 0; i < a.count; i++) { const x = n.base[i * 3], y = n.base[i * 3 + 1], dz = x - n.z * s, dy = y + 1.25 - n.y; a.array[i * 3 + 2] = -k * Math.exp(-(dz * dz + dy * dy) * .9); } a.needsUpdate = true; }
    this.r.render(this.s, this.cam);
  }
}
const gaussN = () => (Math.random() + Math.random() + Math.random() - 1.5) * 1.3;
