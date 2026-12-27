/* وقت المباراة والطقس: السماء والأضواء والضباب والمطر والعشب المبلل */
const LIGHTS = {
  day: { sky: [[0, '#2f6fbf'], [.3, '#5a9ad8'], [.44, '#a9cdec'], [.5, '#dfeaf2'], [.54, '#a9b4b0'], [1, '#6f7a70']], fog: '#b7cde0', far: 460, hemi: ['#e6f1ff', '#5a7a48', 2.05], sun: ['#fff1d6', 4.1, -24, 44, 25], fill: ['#cfe0ff', .55], ex: 1, lamp: 0, roof: '#eef2f6', cloud: .5, stand: 1.12, yard: '#6d7a5c' },
  dusk: { sky: [[0, '#141a3c'], [.28, '#2c2f63'], [.42, '#8a5a7c'], [.49, '#ee9a6b'], [.53, '#6b4a5e'], [1, '#20202c']], fog: '#5a4a63', far: 380, hemi: ['#dfe6ff', '#3f6a35', 1.7], sun: ['#fff3df', 3, -14, 46, 26], fill: ['#a9b8ff', .9], ex: 1.08, lamp: .8, roof: '#fff6e2', cloud: 0, stand: .92, yard: '#4d3640' },
  night: { sky: [[0, '#02030a'], [.3, '#060a1c'], [.44, '#0f1733'], [.5, '#22294a'], [.54, '#141828'], [1, '#0a0b12']], fog: '#141a2e', far: 330, hemi: ['#b4c6ff', '#1f4a26', 1.2], sun: ['#eaf1ff', 3.1, -10, 48, 20], fill: ['#b9c8ff', 1.35], ex: 1.12, lamp: 1, roof: '#fffdf4', cloud: 0, stand: .4, yard: '#10121c' },
};
const envOf = (l, w) => ({ light: LIGHTS[l] ? l : ['day', 'dusk', 'night'][Math.random() * 3 | 0], rain: w === 'rain' ? 1 : w === 'clear' ? 0 : Math.random() < .22 ? 1 : 0 });
Object.assign(World.prototype, {
  env({ light, rain }) {
    const E = LIGHTS[light], c = new THREE.Color(), grey = (h, k) => '#' + c.set(h).lerp(new THREE.Color(light === 'day' ? '#8d97a0' : light === 'dusk' ? '#4d4a58' : '#141822'), k).getHexString(), k = rain ? .72 : 0; this.now = { light, rain };
    const t = canvasTex(E.cloud || rain ? 512 : 4, 256, (x, w, h) => {
      const q = x.createLinearGradient(0, 0, 0, h); E.sky.forEach(([p, s]) => q.addColorStop(p, grey(s, k))); x.fillStyle = q; x.fillRect(0, 0, w, h); if (w < 9) return;
      const n = rain ? 70 : 26; for (let i = 0; i < n; i++) { const X = Math.random() * w, Y = h * (.2 + Math.random() * .24), r = 10 + Math.random() * 26; for (let j = 0; j < 5; j++) { const cx = X + (j - 2) * r * .62, cy = Y + Math.sin(j * 2.1 + i) * r * .16, g = x.createRadialGradient(cx, cy, 0, cx, cy, r), a = rain ? .13 : .2, s = rain ? (light === 'day' ? '116,124,134' : light === 'dusk' ? '52,48,62' : '20,24,34') : '255,255,255'; g.addColorStop(0, `rgba(${s},${a})`); g.addColorStop(1, `rgba(${s},0)`); x.fillStyle = g; x.save(); x.scale(1, .42); x.translate(0, cy * 1.38); x.fillRect(cx - r, cy - r, 2 * r, 2 * r); x.restore(); } }
    }); const M = this.dome.material; M.map.dispose(); M.map = t; M.needsUpdate = true;
    this.s.fog.color.set(grey(E.fog, k)); this.s.fog.far = rain ? E.far * .72 : E.far; this.hemi.color.set(E.hemi[0]); this.hemi.groundColor.set(E.hemi[1]); this.hemi.intensity = E.hemi[2] * (rain ? 1.02 : 1); this.sun.color.set(E.sun[0]); this.sun.intensity = E.sun[1] * (rain ? light === 'day' ? .42 : .8 : 1); this.dir = E.sun.slice(2); this.fill.color.set(E.fill[0]); this.fill.intensity = E.fill[1];
    this.r.toneMappingExposure = E.ex; this.lamps.forEach(s => { s.visible = E.lamp > 0; s.material.opacity = E.lamp; s.scale.setScalar(rain ? 23 : 17); }); this.roofs.color.set(E.roof); this.tint.forEach(([m, c]) => m.color.copy(c).multiplyScalar(E.stand)); this.yard.material.color.set(E.yard); this.u.shade.value = light === 'day' && !rain ? 1 : 0; this.u.wet.value = rain; this.u.shine.value.set(light === 'day' ? '#cfdbe6' : light === 'dusk' ? '#c9a9a0' : '#a9b9e0'); this.rainOn(rain);
  },
  /* المطر كله في بطاقة الرسوم: خيوط تلتف حول الكاميرا، ورذاذ على العشب */
  rainOn(on) {
    if (on && !this.rain) {
      const n = [500, 900, 1800][this.lvl], a = new Float32Array(n * 6), e = new Float32Array(n * 2), B = 44, H = 20; for (let i = 0; i < n; i++) { const x = Math.random() * B, y = Math.random() * H, z = Math.random() * B; a.set([x, y, z, x, y, z], i * 6); e[i * 2 + 1] = 1; }
      const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.BufferAttribute(a, 3)); g.setAttribute('e', new THREE.BufferAttribute(e, 1)); const u = this.rainU = { time: this.u.time, o: { value: new THREE.Vector3() }, al: { value: .46 } };
      this.rain = new THREE.LineSegments(g, new THREE.ShaderMaterial({ transparent: true, depthWrite: false, uniforms: u, vertexShader: `uniform float time;uniform vec3 o;attribute float e;varying float a;void main(){vec3 p=position;p.y-=time*19.;p.xz+=o.xz*0.+vec2(time*1.6,0.);p=mod(p-o,vec3(${B}.,${H}.,${B}.))-vec3(${B / 2}.,${H / 2}.,${B / 2}.)+o;p.y+=e*.62;p.x-=e*.052;vec4 q=viewMatrix*vec4(p,1.);a=(1.-e*.8)*smoothstep(1.5,5.,-q.z)*smoothstep(30.,12.,-q.z);if(p.y<0.)a=0.;gl_Position=projectionMatrix*q;}`, fragmentShader: 'uniform float al;varying float a;void main(){gl_FragColor=vec4(.86,.91,1.,a*al);}' })); this.rain.frustumCulled = false; this.s.add(this.rain);
      const k = [140, 240, 420][this.lvl], b = new Float32Array(k * 3); for (let i = 0; i < k; i++) b.set([Math.random(), Math.random(), Math.random()], i * 3); const G = new THREE.BufferGeometry(); G.setAttribute('position', new THREE.BufferAttribute(b, 3));
      this.drops = new THREE.Points(G, new THREE.ShaderMaterial({ transparent: true, depthWrite: false, uniforms: { time: this.u.time, o: { value: new THREE.Vector3() } }, vertexShader: 'uniform float time;uniform vec3 o;varying float a;void main(){float t=time*2.6+position.y*17.,f=fract(t),s=floor(t);vec2 p=fract(position.xz+vec2(s*.377,s*.619))*vec2(64.,44.)-vec2(32.,22.)+o.xz;vec4 q=viewMatrix*vec4(p.x,.05+f*.1,p.y,1.);a=1.-f;gl_Position=projectionMatrix*q;gl_PointSize=clamp(70./-q.z*(.5+f),1.,5.);}', fragmentShader: 'varying float a;void main(){gl_FragColor=vec4(.8,.88,1.,a*.34);}' })); this.drops.frustumCulled = false; this.s.add(this.drops);
    }
    if (this.rain) this.rain.visible = this.drops.visible = !!on;
  },
});
