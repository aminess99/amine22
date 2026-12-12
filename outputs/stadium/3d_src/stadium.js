// Stylized Grand Stade Hassan II (illustrative, not to scale). Units: metres.
import * as THREE from 'three';
import { mergeGeometries } from 'three/addons/utils/BufferGeometryUtils.js';

export const GOLD = 0xF5B800, NAVY = 0x0A1830;
const V = (x, y, z) => new THREE.Vector3(x, y, z);
export const RX0 = 64, RZ0 = 48, SE = 2.6;          // inner superellipse (pitch + surround)
export const NTH = 288;

// point on the bowl at angle th and offset d outward from the inner edge
export function bowlPt(th, d) {
  const c = Math.cos(th), s = Math.sin(th);
  const A = RX0 + d, B = RZ0 + d * 0.98;
  return [A * Math.sign(c) * Math.pow(Math.abs(c), 2 / SE), B * Math.sign(s) * Math.pow(Math.abs(s), 2 / SE)];
}

// ring surface from a list of [d, y] profile points (inner -> outer); uv in metres
function ring(profile, yFn = null, n = NTH) {
  const pos = [], uv = [], idx = [], np = profile.length;
  let ul = 0, prev = bowlPt(0, profile[0][0]);
  for (let i = 0; i <= n; i++) {
    const th = (i / n) * Math.PI * 2;
    const cur = bowlPt(th, profile[0][0]); ul += Math.hypot(cur[0] - prev[0], cur[1] - prev[1]); prev = cur;
    let v = 0;
    for (let j = 0; j < np; j++) {
      const [d, y0] = profile[j], [x, z] = bowlPt(th, d);
      const y = yFn ? yFn(th, d, y0) : y0;
      if (j > 0) { const [d1, y1] = profile[j - 1]; v += Math.hypot(d - d1, y0 - y1); }
      pos.push(x, y, z); uv.push(ul, v);
    }
  }
  for (let i = 0; i < n; i++) for (let j = 0; j < np - 1; j++) {
    const a = i * np + j, b = (i + 1) * np + j;
    idx.push(a, b, a + 1, b, b + 1, a + 1);
  }
  const g = new THREE.BufferGeometry();
  g.setAttribute('position', new THREE.Float32BufferAttribute(pos, 3));
  g.setAttribute('uv', new THREE.Float32BufferAttribute(uv, 2));
  g.setIndex(idx); g.computeVertexNormals();
  // perimeter length for u scaling
  let per = 0; for (let i = 0; i < n; i++) { const [a, b] = bowlPt(i / n * 6.2832, profile[0][0]), [c, d] = bowlPt((i + 1) / n * 6.2832, profile[0][0]); per += Math.hypot(a - c, b - d); }
  g.userData.per = per;
  return g;
}

const canvasTex = (w, h, draw, rep = true) => {
  const c = document.createElement('canvas'); c.width = w; c.height = h; draw(c.getContext('2d'), w, h);
  const t = new THREE.CanvasTexture(c); t.colorSpace = THREE.SRGBColorSpace; t.anisotropy = 8;
  if (rep) t.wrapS = t.wrapT = THREE.RepeatWrapping; return t;
};
const rnd = (() => { let s = 12345; return () => (s = (s * 16807) % 2147483647) / 2147483647; })();

// ---------- textures ----------
function seatTex(crowd) {
  return canvasTex(1024, 1024, (x, w, h) => {
    const cols = 48, rows = 40, cw = w / cols, rh = h / rows;
    x.fillStyle = '#2a0f14'; x.fillRect(0, 0, w, h);
    for (let r = 0; r < rows; r++) {
      x.fillStyle = '#1a0a0d'; x.fillRect(0, r * rh, w, rh * 0.25);                      // step riser
      for (let c = 0; c < cols; c++) {
        if (crowd && rnd() < 0.93) {
          const pal = ['#e8e8e8', '#c1272d', '#006233', '#1b1b1b', '#d9b48a', '#f5b800', '#2a55a8', '#8b2a2a', '#ffffff', '#c1272d'];
          x.fillStyle = pal[Math.floor(rnd() * pal.length)];
          x.beginPath(); x.ellipse((c + 0.5) * cw, (r + 0.55) * rh, cw * 0.36, rh * 0.38, 0, 0, 7); x.fill();
          x.fillStyle = '#3b2a22'; x.beginPath(); x.arc((c + 0.5) * cw, (r + 0.3) * rh, cw * 0.2, 0, 7); x.fill();
        } else {
          x.fillStyle = '#9e1b24'; x.fillRect(c * cw + 2, r * rh + rh * 0.35, cw - 4, rh * 0.5);
        }
      }
    }
  });
}
// tent / lattice pattern: diamond grid with 8-point stars (transparent background)
export function latticeTex(line = '#ffffff', bg = null, lw = 14) {
  return canvasTex(512, 512, (x, w, h) => {
    if (bg) { x.fillStyle = bg; x.fillRect(0, 0, w, h); }
    x.strokeStyle = line; x.lineWidth = lw; x.lineCap = 'round';
    x.beginPath(); x.moveTo(0, h / 2); x.lineTo(w / 2, 0); x.lineTo(w, h / 2); x.lineTo(w / 2, h); x.closePath(); x.stroke();
    for (const [cx, cy] of [[0, 0], [w, 0], [0, h], [w, h], [w / 2, h / 2]]) {
      x.save(); x.translate(cx, cy); x.lineWidth = lw * 0.7;
      for (let k = 0; k < 2; k++) { x.rotate(Math.PI / 4 * k); x.strokeRect(-46, -46, 92, 92); }
      x.restore();
    }
    x.lineWidth = lw * 0.5; x.beginPath(); x.moveTo(w / 2, 0); x.lineTo(w / 2, h); x.moveTo(0, h / 2); x.lineTo(w, h / 2); x.stroke();
  });
}
function pitchTex() {
  return canvasTex(1250, 900, (x, w, h) => {
    for (let i = 0; i < 18; i++) { x.fillStyle = i % 2 ? '#2f8a3c' : '#3a9a46'; x.fillRect(i * w / 18, 0, w / 18 + 1, h); }
    const s = w / 125, ox = 10 * s, oy = 11 * s, L = 105 * s, Wd = 68 * s;
    x.strokeStyle = 'rgba(255,255,255,.95)'; x.lineWidth = 0.14 * s * 2.2;
    x.strokeRect(ox, oy, L, Wd); x.beginPath(); x.moveTo(ox + L / 2, oy); x.lineTo(ox + L / 2, oy + Wd); x.stroke();
    x.beginPath(); x.arc(ox + L / 2, oy + Wd / 2, 9.15 * s, 0, 7); x.stroke();
    for (const e of [0, 1]) {
      const sx = e ? ox + L - 16.5 * s : ox; x.strokeRect(sx, oy + Wd / 2 - 20.16 * s, 16.5 * s, 40.32 * s);
      const gx = e ? ox + L - 5.5 * s : ox; x.strokeRect(gx, oy + Wd / 2 - 9.16 * s, 5.5 * s, 18.32 * s);
    }
  }, false);
}
function groundTex() {
  return canvasTex(2048, 2048, (x, w, h) => {
    x.fillStyle = '#d9c8a0'; x.fillRect(0, 0, w, h);
    for (let i = 0; i < 2600; i++) { x.fillStyle = `rgba(${150 + rnd() * 60},${140 + rnd() * 50},${90 + rnd() * 40},${0.12 + rnd() * 0.15})`; const r = 6 + rnd() * 40; x.beginPath(); x.arc(rnd() * w, rnd() * h, r, 0, 7); x.fill(); }
  }, true);
}

export function buildStadium(scene) {
  const S = new THREE.Group(); scene.add(S);
  const parts = {};

  // ground
  const gt = groundTex(); gt.repeat.set(6, 6);
  const ground = new THREE.Mesh(new THREE.PlaneGeometry(6000, 6000), new THREE.MeshStandardMaterial({ map: gt, roughness: 1 }));
  ground.rotation.x = -Math.PI / 2; ground.position.y = -0.05; ground.receiveShadow = true; S.add(ground); parts.ground = ground;
  // plaza (lighter stone ellipse) + ring road
  const plaza = new THREE.Mesh(ring([[60, 0.02], [190, 0.02]], null, 160), new THREE.MeshStandardMaterial({ color: 0xece3cf, roughness: 0.9 }));
  plaza.receiveShadow = true; S.add(plaza);
  const road = new THREE.Mesh(ring([[190, 0.04], [206, 0.04]], null, 160), new THREE.MeshStandardMaterial({ color: 0x4a4f57, roughness: 0.9 }));
  road.receiveShadow = true; S.add(road);
  // access roads (to the motorway, east) + parking
  const roadMat = road.material;
  const mkRoad = (x0, z0, x1, z1, w) => { const L = Math.hypot(x1 - x0, z1 - z0); const m = new THREE.Mesh(new THREE.PlaneGeometry(L, w), roadMat); m.rotation.x = -Math.PI / 2; m.rotation.z = -Math.atan2(z1 - z0, x1 - x0); m.position.set((x0 + x1) / 2, 0.05, (z0 + z1) / 2); m.receiveShadow = true; S.add(m); return m; };
  parts.roads = [mkRoad(200, 0, 1400, -300, 22), mkRoad(-200, 40, -1500, 500, 16), mkRoad(0, 190, 200, 1500, 16)];
  const park = new THREE.InstancedMesh(new THREE.PlaneGeometry(36, 60).rotateX(-Math.PI / 2), new THREE.MeshStandardMaterial({ color: 0x8a8f96, roughness: 0.95 }), 24);
  { const m = new THREE.Matrix4(); let k = 0; for (const sx of [-1, 1]) for (let i = 0; i < 12; i++) { m.makeTranslation(-200 + i * 40, 0.03, sx * 245); park.setMatrixAt(k++, m); } }
  park.receiveShadow = true; S.add(park);
  // trees
  const tg = mergeGeometries([new THREE.ConeGeometry(3.2, 9, 7).translate(0, 7, 0), new THREE.CylinderGeometry(0.4, 0.5, 3, 5).translate(0, 1.5, 0)]);
  const trees = new THREE.InstancedMesh(tg, new THREE.MeshStandardMaterial({ color: 0x4f7a3a, roughness: 0.9 }), 420);
  { const m = new THREE.Matrix4(); for (let i = 0; i < 420; i++) { const th = rnd() * 6.283, d = 140 + rnd() * 50 + (i % 3 === 0 ? 30 : 0); const [x, z] = bowlPt(th, d); const s = 0.7 + rnd() * 0.6; m.makeScale(s, s, s).setPosition(x, 0, z); trees.setMatrixAt(i, m); } }
  trees.castShadow = true; S.add(trees); parts.trees = trees;

  // pitch
  const pitch = new THREE.Mesh(new THREE.PlaneGeometry(125, 90), new THREE.MeshStandardMaterial({ map: pitchTex(), roughness: 0.9, emissive: 0xffffff, emissiveIntensity: 0 }));
  pitch.material.emissiveMap = pitch.material.map;
  pitch.rotation.x = -Math.PI / 2; pitch.position.y = 0.06; pitch.receiveShadow = true; S.add(pitch); parts.pitch = pitch;
  const surround = new THREE.Mesh(new THREE.ShapeGeometry((() => { const sh = new THREE.Shape(); for (let i = 0; i <= 96; i++) { const [x, z] = bowlPt(i / 96 * 6.2832, 0); i ? sh.lineTo(x, -z) : sh.moveTo(x, -z); } return sh; })()), new THREE.MeshStandardMaterial({ color: 0x2b6b35, roughness: 1 }));
  surround.rotation.x = -Math.PI / 2; surround.position.y = 0.03; surround.receiveShadow = true; S.add(surround);

  // stands: three tiers
  const seatEmpty = seatTex(false), seatCrowd = seatTex(true);
  for (const t of [seatEmpty, seatCrowd]) t.repeat.set(1 / 24, 1 / 30);
  Object.assign(parts, { seatEmpty, seatCrowd });
  const seatMat = new THREE.MeshStandardMaterial({ map: seatEmpty, roughness: 0.85, emissive: 0xffffff, emissiveMap: seatCrowd, emissiveIntensity: 0 });
  const wallMat = new THREE.MeshStandardMaterial({ color: 0xe9e4da, roughness: 0.7 });
  const conc = new THREE.MeshStandardMaterial({ color: 0xb9b2a5, roughness: 0.95 });
  const mkTier = (prof, front) => {
    const g = ring(prof); const per = g.userData.per;
    const m = new THREE.Mesh(g, seatMat); parts.seatMat = seatMat; m.castShadow = m.receiveShadow = true;
    const f = new THREE.Mesh(ring(front), wallMat); f.castShadow = f.receiveShadow = true;
    const grp = new THREE.Group(); grp.add(m, f); S.add(grp); return grp;
  };
  parts.tier1 = mkTier([[0, 1.4], [26, 13]], [[0, 0], [0, 1.4]]);
  parts.tier2 = mkTier([[30, 18], [52, 33]], [[29, 13], [30, 13], [30, 18]]);
  parts.tier3 = mkTier([[56, 39], [82, 58]], [[53, 33.5], [56, 34.5], [56, 39]]);
  // concourse slabs and back walls
  parts.slabs = new THREE.Group(); S.add(parts.slabs);
  for (const p of [[[26, 13], [30, 13]], [[52, 33], [53, 33.5]], [[82, 58], [84, 58], [84, 0]], [[26, 13], [27, 0]], [[52, 33], [53, 0]]]) {
    const m = new THREE.Mesh(ring(p, null, 144), conc); m.castShadow = m.receiveShadow = true; parts.slabs.add(m);
  }
  // LED ribbons on tier fronts (night)
  const ledMat = new THREE.MeshBasicMaterial({ color: new THREE.Color(5, 3.4, 0.4), toneMapped: false, transparent: true, opacity: 0 });
  parts.led = new THREE.Group(); S.add(parts.led);
  for (const p of [[[29.9, 15.6], [29.9, 16.6]], [[55.9, 37], [55.9, 38]]]) parts.led.add(new THREE.Mesh(ring(p, null, 200), ledMat));
  parts.ledMat = ledMat;

  // roof: tent-like lattice canopy
  const roofY = (th, d) => 62 + 14 * Math.sin(Math.PI * clamp01((d - 8) / 90)) + 5.5 * Math.pow(0.5 + 0.5 * Math.cos(12 * th), 2.2) * Math.sin(Math.PI * clamp01((d - 8) / 90));
  const roofProf = []; for (let i = 0; i <= 24; i++) roofProf.push([8 + 84 * i / 24, 0]);
  const rg = ring(roofProf, (th, d) => roofY(th, d), 288);
  const lat = latticeTex('#ffffff'); lat.repeat.set(1 / 7, 1 / 7);
  const roofMat = new THREE.MeshStandardMaterial({ color: 0xf3e6c4, map: lat, alphaMap: lat, alphaTest: 0.35, transparent: false, side: THREE.DoubleSide, metalness: 0.6, roughness: 0.35, emissive: 0xffc83a, emissiveMap: lat, emissiveIntensity: 0 });
  const roof = new THREE.Mesh(rg, roofMat); roof.castShadow = true; S.add(roof);
  const memMat = new THREE.MeshStandardMaterial({ color: 0xfaf6ec, transparent: true, opacity: 0.35, side: THREE.DoubleSide, roughness: 0.6, depthWrite: false, emissive: 0xffd27a, emissiveIntensity: 0 });
  const membrane = new THREE.Mesh(ring(roofProf, (th, d) => roofY(th, d) - 0.6, 288), memMat); S.add(membrane);
  // radial ribs (tent poles feel)
  const ribPts = [];
  for (let k = 0; k < 48; k++) { const th = k / 48 * 6.2832; for (let i = 0; i < 24; i++) { const d0 = 8 + 84 * i / 24, d1 = 8 + 84 * (i + 1) / 24; const [a, b] = bowlPt(th, d0), [c, e] = bowlPt(th, d1); ribPts.push(V(a, roofY(th, d0) + 0.3, b), V(c, roofY(th, d1) + 0.3, e)); } }
  const ribMat = new THREE.LineBasicMaterial({ color: GOLD, transparent: true, opacity: 0.9 });
  const ribs = new THREE.LineSegments(new THREE.BufferGeometry().setFromPoints(ribPts), ribMat); S.add(ribs);
  // inner edge light ring (floodlights)
  const flood = new THREE.Mesh(ring([[8, 0], [10, 0]], (th, d) => roofY(th, d) - 0.8, 288), new THREE.MeshBasicMaterial({ color: new THREE.Color(6, 6, 5.4), toneMapped: false, side: THREE.DoubleSide, transparent: true, opacity: 0 }));
  S.add(flood);
  parts.roof = new THREE.Group(); parts.roof.add(roof, membrane, ribs, flood); S.add(parts.roof);
  Object.assign(parts, { roofMat, memMat, ribMat, flood, roofY });

  // facade: lattice skin from ground to the roof edge + glowing core behind it
  const facProf = []; for (let i = 0; i <= 10; i++) facProf.push([88 + 4 * i / 10, 0]);
  const fg = ring(facProf, (th, d) => ((d - 88) / 4) * roofY(th, 92), 288);
  const flat = latticeTex('#ffffff'); flat.repeat.set(1 / 7, 1 / 7);
  const facMat = new THREE.MeshStandardMaterial({ color: 0xf1ead8, map: flat, alphaMap: flat, alphaTest: 0.35, side: THREE.DoubleSide, metalness: 0.5, roughness: 0.4, emissive: 0xffc83a, emissiveMap: flat, emissiveIntensity: 0 });
  const fac = new THREE.Mesh(fg, facMat); fac.castShadow = true;
  const coreMat = new THREE.MeshStandardMaterial({ color: 0x8c8578, roughness: 0.9, emissive: 0xff9a2a, emissiveIntensity: 0 });
  const core = new THREE.Mesh(ring([[85, 0], [85, 56]], null, 144), coreMat);
  parts.facade = new THREE.Group(); parts.facade.add(fac, core); S.add(parts.facade);
  Object.assign(parts, { facMat, coreMat });

  // crowd phone lights (points on the tiers)
  const NP = 26000, pp = new Float32Array(NP * 3), ph = new Float32Array(NP);
  const tiers = [[0, 1.4, 26, 13], [30, 18, 52, 33], [56, 39, 82, 58]];
  for (let i = 0; i < NP; i++) {
    const T = tiers[i % 3 === 0 ? 0 : (i % 3 === 1 ? 1 : 2)], u = rnd(), th = rnd() * 6.2832;
    const d = T[0] + (T[2] - T[0]) * u, y = T[1] + (T[3] - T[1]) * u + 1.3; const [x, z] = bowlPt(th, d);
    pp.set([x, y, z], i * 3); ph[i] = rnd() * 100;
  }
  const pg = new THREE.BufferGeometry(); pg.setAttribute('position', new THREE.BufferAttribute(pp, 3)); pg.setAttribute('phase', new THREE.BufferAttribute(ph, 1));
  const phoneMat = new THREE.ShaderMaterial({ transparent: true, depthWrite: false, blending: THREE.AdditiveBlending,
    uniforms: { time: { value: 0 }, amp: { value: 0 }, scale: { value: 540 } },
    vertexShader: `attribute float phase; uniform float time, scale; varying float vA;
      void main(){ vec4 mv = modelViewMatrix*vec4(position,1.); gl_Position = projectionMatrix*mv;
        vA = 0.55 + 0.45*sin(time*2.3 + phase*6.28); gl_PointSize = clamp(scale*0.9/(-mv.z), 1.2, 7.0); }`,
    fragmentShader: `uniform float amp; varying float vA; void main(){ float r = length(gl_PointCoord-0.5); if(r>0.5) discard;
      gl_FragColor = vec4(vec3(1.6,1.5,1.25)*vA*amp*(1.0-2.0*r), 1.0); }` });
  const phones = new THREE.Points(pg, phoneMat); S.add(phones); parts.phoneMat = phoneMat; parts.phones = phones;

  // tower cranes (construction state)
  parts.cranes = new THREE.Group(); S.add(parts.cranes);
  const craneMat = new THREE.MeshStandardMaterial({ color: 0xf0b81a, roughness: 0.6, metalness: 0.2 });
  for (const [th, d, h, rot] of [[0.3, 70, 95, 0.4], [2.2, 75, 105, 2.4], [3.9, 68, 90, 4.2], [5.3, 72, 100, 5.6]]) {
    const [x, z] = bowlPt(th, d), c = new THREE.Group();
    const mast = new THREE.Mesh(new THREE.BoxGeometry(2.4, h, 2.4), craneMat); mast.position.y = h / 2;
    const jib = new THREE.Group(); jib.position.y = h;
    const j1 = new THREE.Mesh(new THREE.BoxGeometry(70, 2, 1.8), craneMat); j1.position.x = 25;
    const j2 = new THREE.Mesh(new THREE.BoxGeometry(6, 4, 6), new THREE.MeshStandardMaterial({ color: 0x777777 })); j2.position.x = -8;
    const cab = new THREE.Mesh(new THREE.BoxGeometry(3, 3, 3), new THREE.MeshStandardMaterial({ color: 0xffffff })); cab.position.set(1.5, -2, 0);
    const tip = new THREE.Mesh(new THREE.BoxGeometry(1, 8, 1), craneMat); tip.position.y = 5;
    const cable = new THREE.Mesh(new THREE.BoxGeometry(0.2, 30, 0.2), new THREE.MeshBasicMaterial({ color: 0x333333 })); cable.position.set(40, -15, 0);
    jib.add(j1, j2, cab, tip, cable); jib.rotation.y = rot; c.add(mast, jib); c.position.set(x, 0, z);
    c.traverse(o => { if (o.isMesh) o.castShadow = true; }); c.userData.jib = jib; c.userData.rot = rot; parts.cranes.add(c);
  }

  // night interior lights
  parts.pls = [];
  for (const [x, z] of [[0, 0], [60, 0], [-60, 0]]) { const l = new THREE.PointLight(0xfff2d8, 0, 260, 1.2); l.position.set(x, 55, z); S.add(l); parts.pls.push(l); }

  return { group: S, parts, set: (st) => setState(parts, st) };
}
const clamp01 = x => Math.min(1, Math.max(0, x));

// st: { build: 0..1, night: 0..1, crowd: 0..1, phones: 0..1, time }
function setState(P, st) {
  const b = st.build ?? 1, n = st.night ?? 0;
  const grow = (g, a, z) => { const p = clamp01((b - a) / (z - a)); g.visible = p > 0.001; g.scale.y = Math.max(0.001, p); };
  grow(P.tier1, 0.05, 0.3); grow(P.slabs, 0.1, 0.55); grow(P.tier2, 0.3, 0.55); grow(P.tier3, 0.5, 0.75);
  const rp = clamp01((b - 0.75) / 0.2); P.roof.visible = rp > 0.001; P.roof.scale.set(1, Math.max(0.001, rp), 1);
  P.roofMat.opacity = 1; P.memMat.opacity = (0.35 - 0.2 * n) * rp;
  const fp = clamp01((b - 0.9) / 0.1); P.facade.visible = fp > 0.001; P.facade.scale.y = Math.max(0.001, fp);
  P.cranes.visible = b < 0.97; P.cranes.children.forEach((c, i) => c.userData.jib.rotation.y = c.userData.rot + 0.15 * Math.sin((st.time || 0) * 0.4 + i));
  // night look
  const gk = 1 - 0.62 * n; P.ground.material.color.setRGB(gk, gk, gk * 1.05);
  P.roofMat.emissiveIntensity = 0.3 * n * (st.roofGlow ?? 1); P.facMat.emissiveIntensity = 0.45 * n * (st.roofGlow ?? 1);
  P.memMat.emissiveIntensity = 0.04 * n; P.coreMat.emissiveIntensity = 0.6 * n;
  P.flood.material.opacity = n * (st.flood ?? 1); P.ledMat.opacity = n * (st.flood ?? 1);
  P.pitch.material.emissiveIntensity = 0.22 * n * (st.flood ?? 1);
  P.pls.forEach(l => l.intensity = 260 * n * (st.flood ?? 1));
  const cr = st.crowd ?? 0, sm = P.seatMat, want = cr > 0.5 ? P.seatCrowd : P.seatEmpty;
  if (sm.map !== want) { sm.map = want; sm.needsUpdate = true; }
  sm.emissiveIntensity = cr * (0.05 + 0.16 * n * (st.flood ?? 1));
  P.phoneMat.uniforms.amp.value = st.phones ?? 0; P.phoneMat.uniforms.time.value = st.time || 0; P.phones.visible = (st.phones ?? 0) > 0.001;
}
