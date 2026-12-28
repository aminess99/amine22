/* جودة الرسم: ثلاثة مستويات، وصور البيئة، وما يُضاف فوق الصورة بعد رسمها.
   اللاعبون خارج هذا الملف: لا مادة ولا ضوء ولا صورة لهم تتغير هنا. ولذلك لا تُلوَّن الصورة كلها، بل مواد البيئة وحدها. */
/* lvl حجم الصور، g تفاصيل البيئة، mm لاعبون بحركة مطابقة، pr دقة الشاشة، sh خريطة الظل، blades شعيرات العشب في اللقطات القريبة */
const QL = {
  low: { lvl: 0, g: 0, mm: 7, pr: 1, sh: 0, lod: 420, blades: 0 },
  med: { lvl: 1, g: 1, mm: 13, pr: phone ? 1.6 : 1.25, sh: 0, lod: 190, blades: 9000 },
  high: { lvl: phone ? 1 : 2, g: 2, mm: 23, pr: phone ? 2 : 2.5, sh: phone ? 1 : 2, lod: 120, blades: phone ? 16000 : 30000 },
};
opt.q = { lite: safe.low ? 'low' : 'med', hi: 'high', ultra: 'high' }[opt.q] || opt.q; if (!QL[opt.q]) opt.q = phone ? 'med' : 'high'; const Q = () => QL[opt.q];
const GFX = {
  ready: null, names: ['ball', 'ball_n', 'turf', 'turf_n', 'conc_n', 'metal_n'],
  load(base = 'a/') { return this.ready ||= Promise.all(this.names.map(n => new Promise((ok, no) => { const i = new Image(); i.onload = () => ok(this[n] = i); i.onerror = () => no(new Error(n)); i.src = base + n + '.webp'; }))).catch(e => { this.ready = null; throw e; }); },
  /* نسخة بحجم يناسب المستوى، وتُحرر من ذاكرة الهاتف بعد رفعها */
  tex(n, size, srgb, rep = true) { const i = this[n], w = Math.min(size, i.width), t = freeAfter(canvasTex(w, w * i.height / i.width, (x, a, b) => { x.imageSmoothingQuality = 'high'; x.drawImage(i, 0, 0, a, b); }, srgb)); if (rep) t.wrapS = t.wrapT = THREE.RepeatWrapping; return t; },
  free() { for (const n of this.names) this[n] = null; this.ready = null; },
};
/* مثلث واحد يغطي الشاشة */
const FULL = 'varying vec2 vU;void main(){vU=position.xy*.5+.5;gl_Position=vec4(position.xy,0.,1.);}';
/* بعد الرسم: توهج خفيف، وتعتيم الأطراف، وعمق مجال في الإعادة فقط. يُنسخ ما على الشاشة ويُضاف فوقه، فيبقى الأصل كما رُسم */
class Post {
  constructor(W) {
    this.W = W; const g = this.geo = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.Float32BufferAttribute([-1, -1, 0, 3, -1, 0, -1, 3, 0], 3)); this.s = new THREE.Scene(); this.c = new THREE.Camera(); this.q = new THREE.Mesh(g); this.q.frustumCulled = false; this.s.add(this.q); this.on = true; this.dof = 0; this.v2 = new THREE.Vector2();
    const M = (f, u, o = {}) => new THREE.ShaderMaterial({ vertexShader: FULL, fragmentShader: 'varying vec2 vU;' + f, uniforms: u, depthTest: false, depthWrite: false, toneMapped: false, ...o }), U = this.u = { src: { value: null }, d: { value: this.v2 }, px: { value: new THREE.Vector2() }, blo: { value: null }, sm: { value: null }, dep: { value: null }, amt: { value: 0 }, vig: { value: .2 }, foc: { value: new THREE.Vector4() }, dk: { value: 0 } };
    this.pick = M('uniform sampler2D src;uniform vec2 px;void main(){vec3 c=vec3(0.);for(int i=0;i<4;i++){vec3 s=texture2D(src,vU+px*(vec2(i&1,i>>1)*2.-1.)).rgb;c+=s*smoothstep(.80,1.,max(s.r,max(s.g,s.b)));}gl_FragColor=vec4(c*.25,1.);}', U);
    this.down = M('uniform sampler2D src;uniform vec2 px;void main(){vec3 c=vec3(0.);for(int i=0;i<4;i++)c+=texture2D(src,vU+px*(vec2(i&1,i>>1)*2.-1.)).rgb;gl_FragColor=vec4(c*.25,1.);}', U);
    this.blur = M('uniform sampler2D src;uniform vec2 d;void main(){vec3 c=texture2D(src,vU).rgb*.227;c+=(texture2D(src,vU+d*1.385).rgb+texture2D(src,vU-d*1.385).rgb)*.316;c+=(texture2D(src,vU+d*3.231).rgb+texture2D(src,vU-d*3.231).rgb)*.0703;gl_FragColor=vec4(c,1.);}', U);
    /* الإضافة: لون فوق لون (one)، والتعتيم في ألفا */
    this.over = M('uniform sampler2D blo;uniform float amt,vig;void main(){vec2 q=vU-.5;float v=1.-vig*smoothstep(.16,.62,dot(q,q)*1.25);gl_FragColor=vec4(amt>0.?texture2D(blo,vU).rgb*amt:vec3(0.),1.-v);}', U, { transparent: true, blending: THREE.CustomBlending, blendSrc: THREE.OneFactor, blendDst: THREE.OneMinusSrcAlphaFactor, blendSrcAlpha: THREE.ZeroFactor, blendDstAlpha: THREE.OneFactor });
    this.lens = M('uniform sampler2D sm,dep;uniform vec4 foc;uniform float dk;void main(){float z=texture2D(dep,vU).r;float v=foc.x*foc.y/(foc.y-z*(foc.y-foc.x));float k=smoothstep(foc.z*1.3+2.,foc.z*2.6+9.,v);gl_FragColor=vec4(texture2D(sm,vU).rgb,k*dk*.8);}', U, { transparent: true, blending: THREE.CustomBlending, blendSrc: THREE.SrcAlphaFactor, blendDst: THREE.OneMinusSrcAlphaFactor, blendSrcAlpha: THREE.ZeroFactor, blendDstAlpha: THREE.OneFactor });
  }
  size() { const r = this.W.r, s = r.getDrawingBufferSize(new THREE.Vector2()); if (this.w === s.x && this.h === s.y) return; this.drop(); this.w = s.x; this.h = s.y; if (this.W.g < 2) return; this.shot = new THREE.FramebufferTexture(s.x, s.y); this.shot.minFilter = this.shot.magFilter = THREE.LinearFilter; const T = (k, o) => new THREE.WebGLRenderTarget(Math.max(1, s.x / k | 0), Math.max(1, s.y / k | 0), { depthBuffer: false, ...o }); this.a = T(4); this.b = T(4); }
  drop() { this.shot?.dispose(); for (const k of ['a', 'b', 'e', 'f', 'z']) { this[k]?.depthTexture?.dispose(); this[k]?.dispose(); this[k] = null; } this.shot = null; }
  pass(m, to, src) { const r = this.W.r; if (src) { this.u.src.value = src; const i = src.image; this.u.px.value.set(1 / i.width, 1 / i.height); } this.q.material = m; r.setRenderTarget(to || null); r.render(this.s, this.c); }
  soft(a, b, n) { for (let i = 0; i < n; i++) { this.v2.set(1 / a.width, 0); this.pass(this.blur, b, a.texture); this.v2.set(0, 1 / a.height); this.pass(this.blur, a, b.texture); } }
  /* focus: بعد ما تنظر إليه الكاميرا في الإعادة، أو صفر */
  run(focus, h) {
    const W = this.W, r = W.r, U = this.u; if (!this.on || W.g < 1) return; this.size(); const ac = r.autoClear, sa = r.shadowMap.autoUpdate; this.dof += ((focus ? 1 : 0) - this.dof) * Math.min(1, h * 6); if (this.dof < .02 || !focus && this.dof < .2) this.dof = 0; r.autoClear = false; U.amt.value = 0;
    if (W.g > 1) {
      r.setRenderTarget(null); r.copyFramebufferToTexture(new THREE.Vector2(), this.shot);
      if (this.dof) { /* المسافات تُرسم مرة ثانية بنصف الدقة: في الإعادة فقط */
        if (!this.z) { const w = this.w >> 1, H = this.h >> 1; this.z = new THREE.WebGLRenderTarget(w, H, { depthTexture: new THREE.DepthTexture(w, H) }); this.e = this.a.clone(); this.f = this.a.clone(); }
        r.shadowMap.autoUpdate = false; r.setRenderTarget(this.z); r.clear(); r.render(W.s, W.cam); r.shadowMap.autoUpdate = sa; this.pass(this.down, this.e, this.shot); this.soft(this.e, this.f, 2); U.sm.value = this.e.texture; U.dep.value = this.z.depthTexture; U.dk.value = this.dof; U.foc.value.set(W.cam.near, W.cam.far, focus || this.last || 20, 0); this.last = focus || this.last; this.pass(this.lens);
      }
      this.pass(this.pick, this.a, this.shot); this.soft(this.a, this.b, 2); U.blo.value = this.a.texture; U.amt.value = W.now?.light === 'night' ? .42 : W.now?.light === 'dusk' ? .3 : .13;
    }
    this.pass(this.over); r.autoClear = ac;
  }
}
/* أسطح الملعب حسب مادتها: [خشونة، معدنية، صورة السطح (c إسمنت، m معدن)، مقاسها بالمتر، قوتها] */
const SURF = {
  conc: [.93, 0, 'c', 4, .9], tread: [.9, 0, 'c', 3, .8], stair: [.9, 0, 'c', 3, .7], stairg: [.85, 0, 'c', 3, .6], smooth: [.72, 0, 'c', 6, .45], stone: [.9, 0, 'c', 3, 1], brick: [.92, 0, 'c', 2.4, .7], arch: [.7, 0, 'c', 5, .5], ground: [.95, 0, 'c', 5, .8], house: [.9, 0, 'c', 6, .5], tiles: [.55, 0, 'c', 3, .4],
  white: [.52, .05, 'm', 4, .35], panel: [.42, .3, 'm', 4, .6], louvre: [.45, .35, 'm', 4, .6], roof: [.5, .25, 'm', 5, .7], dark: [.55, .25, 'm', 3, .4], steel: [.36, .55, 'm', 3, .3], truss: [.42, .45, 'm', 3, .3], rail: [.34, .45], glass: [.06, .1], bench: [.42, 0], seatA: [.6, 0], seatB: [.6, 0], seatC: [.6, 0], sail: [.75, 0], sailin: [.8, 0], leaf: [.8, 0], frond: [.8, 0], trunk: [.9, 0], clock: [.4, 0],
};
/* لمعان البيئة من السماء نفسها، بلا إضاءة إضافية على السطح */
const specOnly = s => { s.fragmentShader = s.fragmentShader.replace('#include <lights_fragment_maps>', THREE.ShaderChunk.lights_fragment_maps.replace(/iblIrradiance \+= [^;]+;/g, '')); };
/* تفاصيل السطح تُوضع بمقاسها الحقيقي على أي جدار، مهما كانت إحداثيات صورته */
const DETAIL = `{vec3 fn=normalize(cross(dFdx(vWp),dFdy(vWp))),aa=abs(fn),tx,ty;vec2 uv;if(aa.y>=aa.x&&aa.y>=aa.z){uv=vWp.xz;tx=vec3(1.,0.,0.);ty=vec3(0.,0.,1.);}else if(aa.x>aa.z){uv=vWp.zy;tx=vec3(0.,0.,1.);ty=vec3(0.,1.,0.);}else{uv=vWp.xy;tx=vec3(1.,0.,0.);ty=vec3(0.,1.,0.);}
  vec3 d=texture2D(dtl,uv*dk.x).xyz;float nr=1.-smoothstep(30.,110.,length(vWp-cameraPosition));vec2 e=(d.xy*2.-1.)*dk.y*nr;normal=normalize(normal+(viewMatrix*vec4(tx*e.x+ty*e.y,0.)).xyz);dR=mix(1.,d.z*dk.z,nr);
  /* قِدَم: بقع واسعة وخيوط ماء تنزل على الجدران */
  float g=texture2D(dtl,uv*.021+.3).z*.6+texture2D(dtl,vec2((uv.x+uv.y*(aa.y>.7?1.:0.))*.11,uv.y*.013)).z*.4;diffuseColor.rgb*=1.+(g*dk.z-1.)*dk.w*2.2;}`;
Object.assign(World.prototype, {
  surfaces() { if (this.g) this.surf = { c: GFX.tex('conc_n', this.lvl > 1 ? 1024 : 512, false), m: GFX.tex('metal_n', this.lvl > 1 ? 1024 : 512, false) }; for (const k in this.surf) this.surf[k].anisotropy = [1, 4, 8][this.g]; },
  /* مادة سطح من الملعب، بإضاءته المحسوبة مسبقاً. الأخف: ضوء مسطح فقط. المتوسط: تفاصيل. العالي: لمعان وخشونة ومعدن أيضاً */
  stand(name, p) {
    const seat = /^seat/.test(name), S = SURF[name] || [.8, 0], hi = this.g > 1, D = this.g && S[2] && this.surf[S[2]], m = hi ? new THREE.MeshStandardMaterial({ ...p, name, flatShading: true, roughness: S[0], metalness: S[1], envMapIntensity: .55 }) : new THREE.MeshLambertMaterial({ ...p, name, flatShading: true });
    if (D) m.defines = { ...m.defines, DTL: 1 }; this.lit(m); const base = m.onBeforeCompile; m.onBeforeCompile = s => {
      base(s); if (hi) { specOnly(s); s.uniforms.wet = this.u.wet; s.fragmentShader = s.fragmentShader.replace('reflectedLight.directSpecular + reflectedLight.indirectSpecular', `(reflectedLight.directSpecular*vL.x+reflectedLight.indirectSpecular*vL.y)*${seat ? '.12' : '.8'}`).replace('#include <roughnessmap_fragment>', '#include <roughnessmap_fragment>\nfloat dR=1.;').replace('#include <lights_physical_fragment>', 'roughnessFactor=clamp(roughnessFactor*dR*(1.-.4*wet),.05,1.);\n#include <lights_physical_fragment>').replace('void main() {', 'uniform float wet;\nvoid main() {'); }
      if (!D) return; s.uniforms.dtl = { value: D }; s.uniforms.dk = { value: new THREE.Vector4(1 / S[3], S[4], S[2] === 'c' ? 1.19 : 2.4, S[2] === 'c' ? 1 : .16) }; s.vertexShader = 'varying vec3 vWp;\n' + s.vertexShader.replace('#include <project_vertex>', 'vWp=(modelMatrix*vec4(transformed,1.)).xyz;\n#include <project_vertex>'); s.fragmentShader = 'varying vec3 vWp;uniform sampler2D dtl;uniform vec4 dk;\n' + s.fragmentShader.replace('#include <normal_fragment_maps>', (hi ? '' : 'float dR=1.;') + '\n#include <normal_fragment_maps>\n' + DETAIL);
    }; m.customProgramCacheKey = () => 'sta' + (m.name === 'sailin') + seat + hi + !!D; return m;
  },
  /* ما تعكسه الكرة والقوائم والزجاج: السماء والمدرجات والعشب والأضواء، في صورة صغيرة تُحسب مرة لكل طقس */
  reflect(light) {
    if (this.g < 2) return; const S = new THREE.Scene(), B = (c, k = 1) => new THREE.MeshBasicMaterial({ color: new THREE.Color(c).multiplyScalar(k), side: THREE.DoubleSide, fog: false }), trash = [], add = (g, m, x = 0, y = 0, z = 0) => { const o = new THREE.Mesh(g, m); o.position.set(x, y, z); S.add(o); trash.push(g, m); return o; }, n = light === 'night';
    add(new THREE.SphereGeometry(60, 24, 16), new THREE.MeshBasicMaterial({ map: this.dome.material.map, side: THREE.BackSide, fog: false })); add(new THREE.CircleGeometry(40, 32), B(n ? '#1c3a16' : '#3d6a26'), 0, -1).rotation.x = Math.PI / 2; add(new THREE.CylinderGeometry(46, 40, 16, 32, 1, true), B(n ? '#2c2b33' : light === 'dusk' ? '#4a4046' : '#77736e'), 0, 7);
    const d = this.dir, l = Math.hypot(...d); if (n || light === 'dusk') for (const [x, z] of [[-30, -26], [30, -26], [-30, 26], [30, 26]]) add(new THREE.BoxGeometry(9, 2.4, 9), B('#fff6e4', n ? 26 : 12), x, 27, z); else add(new THREE.SphereGeometry(3, 12, 8), B('#fff0d2', this.now.rain ? 3 : 60), d[0] / l * 50, d[1] / l * 50, d[2] / l * 50);
    const P = this.pm ||= new THREE.PMREMGenerator(this.r), old = this.envT, tm = this.r.toneMapping; this.envT = P.fromScene(S, .015, 1, 100); trash.forEach(q => q.dispose()); for (const [m, k] of [[this.ballM, .55], [this.postM, .8], [this.stayM, 1], ...this.tint.filter(q => q[0].isMeshStandardMaterial).map(q => [q[0], { glass: 1.3, seatA: .15, seatB: .15, seatC: .15 }[q[0].name] ?? .5])]) { const first = !m.envMap; m.envMap = this.envT.texture; m.envMapIntensity = k; if (first) m.needsUpdate = true; } old?.dispose();
  },
  /* يحرر كل ما في بطاقة الرسوم قبل بناء عالم بجودة أخرى */
  end() { this.dropStadium(); this.post.drop(); this.pm?.dispose(); this.envT?.dispose(); this.r.dispose(); this.r.forceContextLoss(); },
});
