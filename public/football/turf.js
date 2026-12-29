/* أرض الملعب: العشب والخطوط تُحسب داخل بطاقة الرسوم، فهي حادة من أي مسافة. والشعيرات القريبة مجسمات حقيقية.
   مقاسات الملعب هنا للرسم فقط، ومن physics/BallPhysics.js للعب */
/* مشترك بين الأرض والشعيرات، فيخرج لونهما واحداً. P بالمتر، والعمق z */
const TURF = `uniform sampler2D gl2,plight;uniform float wet,shade,pat,night;uniform vec3 shine,led;
float bx(vec2 p,vec2 b){vec2 d=abs(p)-b;return abs(length(max(d,0.))+min(max(d.x,d.y),0.));}
float lines(vec2 P){vec2 p=abs(P);float d=bx(P,vec2(52.5,34.));if(p.y<34.)d=min(d,p.x);d=min(d,abs(length(P)-9.15));
  d=min(d,bx(p-vec2(44.25,0.),vec2(8.25,20.16)));d=min(d,bx(p-vec2(49.75,0.),vec2(2.75,9.16)));float s=length(p-vec2(41.5,0.));if(p.x<36.)d=min(d,abs(s-9.15));d=min(d,min(s,length(P))-.06);
  if(p.x<52.5&&p.y<34.)d=min(d,abs(length(p-vec2(52.5,34.))-1.));return d;}
float ledge(vec2 P){return min(38.2-abs(P.y),58.-abs(P.x));}
/* اتجاه ميل العشب بعد القص: على طول الشريط ذهاباً أو إياباً */
vec2 lean(vec2 P){return pat>1.5?normalize(P+1e-4).yx*vec2(-1.,1.):vec2(0.,1.);}
/* band من 0 إلى 1: أي اتجاه قُص. V اتجاه الناظر. شريط أفتح وشريط أغمق، ويتبادلان إذا نظرت من الجهة الأخرى: هذا ما يصنع الخطوط في الملاعب الحقيقية */
vec3 turf(vec2 P,float band,float g1,float g2,float dry,vec2 V){
  float g3=texture2D(gl2,P*.021).r,g4=texture2D(gl2,P*.13+.5).r,t=band*2.-1.;
  vec3 gc=mix(vec3(.0372,.0925,.0163),vec3(.0418,.1015,.0177),band)*(1.+t*dot(V,lean(P))*GRAIN);
  gc*=.40+.74*g1+.46*g2;gc*=.80+.40*g3;gc=mix(gc,gc*vec3(1.22,1.02,.8),g4*.22);gc=mix(gc,gc*mix(vec3(.72,1.06,.8),vec3(1.5,1.02,.72),dry),.55);
  float f1=texture2D(gl2,P*vec2(.34,1.35)+.13).r,f2=texture2D(gl2,P*vec2(.83,2.7)+.61).r,f3=texture2D(gl2,P.yx*vec2(.23,.31)+.29).r;gc*=.90+.20*f3;gc+=vec3(.016,.028,.004)*(smoothstep(.62,.95,f1*.5+f2*.55)*(.3+.8*g1));gc*=1.-.13*smoothstep(.55,.9,1.-(f1*.4+f2*.6));
  /* تآكل: أمام المرميين، ونقطة الجزاء، ودائرة الوسط، وممر الحكم المساعد */
  vec2 q=abs(P)-vec2(49.6,0.);float w=exp(-dot(q*vec2(.42,.24),q*vec2(.42,.24)))*(.35+.65*g4);q=abs(P)-vec2(41.5,0.);w+=exp(-dot(q,q)*.5)*.5*g4;w+=exp(-dot(P,P)*.16)*.3*g4;w+=exp(-pow((abs(P.y)-35.1)*2.2,2.))*step(abs(P.x),53.)*.32*g3;gc=mix(gc,vec3(.105,.098,.034)*(.6+.7*g1),min(w,1.)*.42);
  if(abs(P.x)>54.5||abs(P.y)>36.)gc*=.82;return gc;}
/* ما يقع على الأرض من ضوء الملعب: ظل السقف نهاراً، وبقع الكشافات ليلاً، وقرب اللوحات ظل تلامس وانعكاس ضوئها */
float gSun;/* ضوء الشمس هنا، يُقرأ مرة واحدة */
vec3 fall(vec3 gc,vec2 P){vec4 pl=texture2D(plight,vec2(P.x/120.+.5,P.y/82.+.5));gSun=pl.r;float e=max(ledge(P),0.);gc*=mix(1.,.5+.5*pl.r,shade)*(.72+.28*pl.g);gc*=1.-.42*exp(-e*2.6);
  if(night>.5){vec2 k=(abs(P)-vec2(27.,17.))*vec2(.036,.05);gc*=.90+.24*exp(-dot(k,k));gc+=led*exp(-e*.85)*(.35+gc*4.);}return gc;}
`;
Object.assign(World.prototype, {
  pitch() {
    const g = this.g, A = Math.min([1, 8, 16][this.lvl], this.r.capabilities.getMaxAnisotropy()), D = this.turfD = { GRAIN: ['.07', '.12', '.13'][g] };
    const tex = GFX.tex('turf', [512, 1024, 2048][this.lvl], false), nor = g ? GFX.tex('turf_n', [512, 1024, 2048][this.lvl], false) : null; tex.anisotropy = A; if (nor) nor.anisotropy = A;
    const low = canvasTex(64, 64, (x, w, h) => { const d = x.createImageData(w, h), g = Array.from({ length: 64 }, () => Math.random()), at = (i, j) => g[(i & 7) + (j & 7) * 8]; for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) { const u = i / 8, v = j / 8, a = Math.floor(u), b = Math.floor(v), f = u - a, k = v - b, F = f * f * (3 - 2 * f), K = k * k * (3 - 2 * k), q = (at(a, b) * (1 - F) + at(a + 1, b) * F) * (1 - K) + (at(a, b + 1) * (1 - F) + at(a + 1, b + 1) * F) * K; d.data.set([q * 255, q * 255, q * 255, 255], (j * w + i) * 4); } x.putImageData(d, 0, 0); }, false); low.wrapS = low.wrapT = THREE.RepeatWrapping;
    const u = this.turfU = { gt: { value: tex }, tn: { value: nor }, gl2: { value: low } }; for (const k of ['wet', 'shade', 'shine', 'pat', 'plight', 'night', 'led']) u[k] = this.u[k];
    const mat = new THREE.MeshLambertMaterial({ color: '#ffffff' }); mat.defines = { ...D, TG: g }; mat.onBeforeCompile = s => {
      Object.assign(s.uniforms, u); s.vertexShader = 'varying vec2 vP;\n' + s.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvP=vec2(position.x,-position.y);');
      s.fragmentShader = `varying vec2 vP;uniform sampler2D gt,tn;float gG;vec3 gN;float bnd(float q){float a=fwidth(q)*1.2+.02,f=fract(q),b=mod(floor(q),2.);b=mix(b,1.-b,smoothstep(1.-a,1.+a,f)*.5);return f<a?mix(.5,b,smoothstep(0.,a,f)):b;}\n` + TURF + s.fragmentShader.replace('#include <map_fragment>', `
        vec3 gx=texture2D(gt,vP*.72).rgb;float g1=gx.r,g2=texture2D(gt,vP.yx*.115+.37).r;gG=g1;
        float band=bnd((vP.x+52.5)/5.25);if(pat>1.5)band=bnd(length(vP)/5.25);else if(pat>.5){float k=bnd((vP.y+34.)/5.667);band=band+k-2.*band*k;}
        vec3 wV=normalize(cameraPosition-vec3(vP.x,0.,vP.y));vec3 gc=turf(vP,band,g1,g2,gx.g,wV.xz);
        float ld=lines(vP),aa=max(fwidth(vP.x)+fwidth(vP.y),.004)*.55;
        #if TG>0
        ld+=(g1-.5)*.013*(1.-smoothstep(.004,.02,aa)); /* حافة الخط على العشب ليست مسطرة */
        #endif
        float ln=clamp((.062-ld)/aa+.5,0.,1.)*min(1.,.124/aa);gc=mix(gc,vec3(.74,.78,.72)*(.72+.42*g1),ln*.93);
        gc*=1.-.3*wet;gc=fall(gc,vP);
        #if TG>0
        gN=texture2D(tn,vP*.72).xyz;gc*=mix(1.,.42+.72*gN.b,.75);
        #endif
        diffuseColor.rgb=gc;`).replace('#include <normal_fragment_maps>', `#include <normal_fragment_maps>
        #if TG>0
        vec3 tb=gN*2.-1.;vec3 gW=normalize(vec3(tb.x*.75,1.,tb.y*.75));normal=normalize((viewMatrix*vec4(gW,0.)).xyz);
        #endif`).replace('#include <opaque_fragment>', `
        #if TG>0&&NUM_DIR_LIGHTS>0
        { /* لمعة شمعية خفيفة على رؤوس الشفرات، أقوى حين تنظر نحو الضوء */
          vec3 E=normalize(vViewPosition),H2=normalize(directionalLights[0].direction+E);float sp=pow(max(dot(normal,H2),0.),22.)*(.25+gG);float gz=pow(1.-max(dot(normalize((viewMatrix*vec4(0.,1.,0.,0.)).xyz),E),0.),3.);
          outgoingLight+=directionalLights[0].color*vec3(.75,.92,.6)*(sp*.014+gz*.006*gG)*mix(1.,gSun,shade); }
        #endif
        if(wet>.5){float fr=1.-abs(dot(normalize(vViewPosition),nonPerturbedNormal)),pd=texture2D(gl2,vP*.043+.2).r;outgoingLight+=shine*mix(vec3(1.),vec3(.7,1.,.62),TG>0?1.:0.)*pow(fr,4.)*(TG>0?.11+.12*pd:.2+.1*pd)*(.5+.7*texture2D(gt,vP*.42).r);}
        #include <opaque_fragment>`); };
    const m = this.turfM = new THREE.Mesh(new THREE.PlaneGeometry(120, 82), mat); m.rotation.x = -Math.PI / 2; m.receiveShadow = true; this.s.add(m); this.flagsUp(); if (Q().blades) this.sward(Q().blades);
  },
  flagsUp() {
    const g = this.g, fl = new THREE.CylinderGeometry(.02, .022, 1.5, g ? 12 : 6), fg = new THREE.PlaneGeometry(.45, .3, g ? 6 : 1, 1), pm = new THREE.MeshStandardMaterial({ color: '#f6f6f0', roughness: .5 }), fm = new THREE.MeshStandardMaterial({ color: '#e5322d', side: THREE.DoubleSide, roughness: .8 }); this.flags = [];
    fm.onBeforeCompile = s => { s.uniforms.time = this.u.time; s.vertexShader = 'uniform float time;\n' + s.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nfloat fw=position.x+.225;transformed.z+=sin(fw*11.-time*6.)*.06*fw/.45;transformed.y+=sin(fw*7.-time*4.)*.02*fw/.45;'); };
    for (const x of [-1, 1]) for (const z of [-1, 1]) { const p = new THREE.Mesh(fl, pm); p.position.set(x * 52.5, .75, z * 34); p.castShadow = true; const f = new THREE.Mesh(fg, fm); f.position.set(.24, .59, 0); p.add(f); this.s.add(p); this.flags.push(p); }
  },
  /* شعيرات حقيقية حول الكاميرا حين تنزل إلى الأرض: الإعادة والمقدمة وركلات الجزاء. الرقعة تنتقل معها، وكل شعيرة تبقى مكانها */
  sward(n) {
    const R = this.swR = 3.4, g = new THREE.InstancedBufferGeometry(), a = new Float32Array(n * 4); for (let i = 0; i < n; i++) a.set([Math.random() * 2 * R, Math.random() * 2 * R, Math.random(), Math.random()], i * 4);
    g.setAttribute('position', new THREE.Float32BufferAttribute([-1, 0, 0, 1, 0, 0, -.8, .5, 0, .8, .5, 0, 0, 1, 0], 3)); g.setAttribute('normal', new THREE.Float32BufferAttribute([0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0], 3)); g.setIndex([0, 1, 2, 2, 1, 3, 2, 3, 4]); g.setAttribute('sd', new THREE.InstancedBufferAttribute(a, 4)); g.instanceCount = n;
    const m = new THREE.MeshLambertMaterial({ side: THREE.DoubleSide }), at = this.swAt = { value: new THREE.Vector3() }; m.defines = { ...this.turfD }; m.onBeforeCompile = s => {
      Object.assign(s.uniforms, this.turfU, { at }); s.vertexShader = `attribute vec4 sd;uniform vec3 at;varying vec3 vG;\n` + TURF + s.vertexShader.replace('#include <begin_vertex>', `
        vec2 P=mod(sd.xy-at.xy,${(2 * R).toFixed(4)})-${R.toFixed(4)}+at.xy;float far=length(P-at.xy)/${R.toFixed(4)},an=sd.z*6.283,h=(.017+.016*sd.w)*(1.-smoothstep(.55,1.,far))*at.z;
        float band=mod(floor((P.x+52.5)/5.25),2.);if(pat>1.5)band=mod(floor(length(P)/5.25),2.);else if(pat>.5){float k=mod(floor((P.y+34.)/5.667),2.);band=band+k-2.*band*k;}
        vec2 dr=vec2(cos(an),sin(an)),ld=lean(P)*(band*2.-1.)*.9+vec2(sd.w-.5,fract(sd.w*7.)-.5)*1.3;vec2 q=P+dr*position.x*.0021*(1.-position.y*.35)+ld*h*position.y*position.y*.8;
        vec3 transformed=vec3(q.x,position.y*h-.002,q.y);if(h<.002)transformed=vec3(0.,-5.,0.);
        vec3 wV=normalize(cameraPosition-vec3(P.x,0.,P.y));float dry=.42+.22*fract(sd.z*13.)+step(.965,fract(sd.w*31.))*.5;vG=turf(P,band,mix(.22,1.02,position.y)*(.8+.4*fract(sd.z*5.)),.5,dry,wV.xz);
        float ln=step(lines(P),.055);vG=mix(vG,vec3(.74,.78,.72)*mix(.45,1.08,position.y),ln*.93);vG=fall(vG*(1.-.3*wet),P)+wet*shine*vec3(.7,1.,.62)*pow(1.-abs(wV.y),4.)*.05*position.y;`);
      s.fragmentShader = 'varying vec3 vG;\n' + s.fragmentShader.replace('#include <map_fragment>', 'diffuseColor.rgb=vG;').replace('#include <normal_fragment_begin>', 'float faceDirection=1.;vec3 normal=normalize((viewMatrix*vec4(0.,1.,0.,0.)).xyz);vec3 nonPerturbedNormal=normal;'); };
    const x = this.blades = new THREE.Mesh(g, m); x.frustumCulled = false; x.receiveShadow = true; x.visible = false; this.s.add(x);
  },
  /* أين تقع الرقعة: أمام الكاميرا على العشب. فوق 3 أمتار لا تُرى الشعيرات أصلاً فلا تُرسم */
  mow() {
    const x = this.blades; if (!x) return; const p = this.cam.position, e = this.cam.matrixWorld.elements, fx = -e[8], fz = -e[10], l = Math.hypot(fx, fz) || 1, k = clamp((3 - p.y) / 1.2, 0, 1); x.visible = k > 0 && Math.abs(p.x) < 62 && Math.abs(p.z) < 42; if (!x.visible) return; const d = this.swR * .72 + Math.max(0, p.y - .6) * 1.2; this.swAt.value.set(p.x + fx / l * d, p.z + fz / l * d, k);
  },
});
