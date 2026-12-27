/* الكاميرات */
const cam = { p: null, l: null }; let partyA = null, camSnap = true, joy = 0, time = 0; const v3 = (x, y, z) => new THREE.Vector3(x, y, z);
function camera(h, b) {
  let P, L, fov, k = 3.2; const por = portrait(), d = (m.dir[0]) || 1, c = W.cam;
  if (mode === 'demo') { const a = time * .05 + 1; P = v3(Math.sin(a) * 36, 9 + Math.sin(time * .07) * 3, Math.cos(a) * 25); L = v3(b.x * .55, 1, b.z * .5); fov = por ? 58 : 40; k = 1.2; if (!por) { const f = L.clone().sub(P).normalize(); L.add(v3(-f.z, 0, f.x).multiplyScalar(9)); } else L.y -= 11; }
  else if (rep) { const s = rep.s; if (rep.v) { P = v3(s * 58.5, 5.2, 9); L = v3(b.x, b.y, b.z); } else { P = v3(b.x * .8 - s * 3, 3.4, b.z + 13); L = v3(b.x, Math.max(.8, b.y), b.z); } fov = por ? 58 : 34; k = 5; }
  else if (m.state === 'pen' || m.pens) { const Q = m.pen, s = Q.s, u = 41.5 * s; if (Q.keep) { P = v3(u - 7.5 * s, 2.6, 0); } else P = v3(u - 6.6 * s, 2.3, -.5 * s); L = v3(52.5 * s, 1.35, 0); fov = por ? 62 : 36; k = 8; }
  else if (m.state === 'goal' && m.st > .9) { const p = m.gl.p; /* أمام وجه المسجل، وتبتعد أمامه وهو يركض */ if (partyA === null) partyA = p.rot; partyA += angd(p.rot, partyA) * Math.min(1, h * 2.2); const a = partyA + .32, r = por ? 5.2 : 4.4; P = v3(p.x + Math.sin(a) * r + p.vx * .25, 1.75, p.z + Math.cos(a) * r + p.vz * .25); L = v3(p.x, 1.32, p.z); fov = por ? 50 : 34; k = 6; }
  else {
    let fx = b.x, fz = b.z; if (m.state === 'goal') { fx = clamp(fx, -50, 50); }
    if (tall()) { fx = clamp(fx, -47, 47); const near = por ? 19 : 17; P = v3(fx - d * near, por ? 17 : 12.5, fz * .72); L = v3(fx + d * 5, 0, fz * .8); fov = por ? 56 : 42; }
    else { const far = opt.cam === 'far'; fx = clamp(fx + (m.ball.owner ? m.dir[m.ball.owner.team] * 5 : 0), -47, 47); P = v3(fx * .97, far ? 19 : 13.6, fz * .74 + (far ? 41 : 31)); L = v3(fx, 0, fz * .74 - (far ? 6 : 4.6)); fov = 31; }
    if (m.state === 'set' && m.sp.type === 'corner' && !tall()) { P.y += 2; }
  }
  if (m.state !== 'goal') partyA = null;
  if (!cam.p || camSnap) { cam.p = P; cam.l = L; camSnap = false; } else { const q = 1 - Math.exp(-h * k); cam.p.lerp(P, q); cam.l.lerp(L, q); }
  c.position.copy(cam.p); c.lookAt(cam.l); if (Math.abs(c.fov - fov) > .05) { c.fov += (fov - c.fov) * (camSnap ? 1 : 1 - Math.exp(-h * 5)); c.updateProjectionMatrix(); }
}
