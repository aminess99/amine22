/* خطوة ثابتة 1/60 للفيزياء، ورسم منعّم بين آخر خطوتين: الحركة نفسها على شاشة 30 أو 60 أو 120 إطاراً */
const SVF = ['x', 'z', 'ph', 'sp'];
const sim = {
  acc: 0, k: 1, n: 0, m: null, A: Array.from({ length: 23 }, () => ({})), vw: Array.from({ length: 23 }, () => ({})), ba: { x: 0, y: 0, z: 0 }, vb: { x: 0, y: 0, z: 0 },
  store() { for (let i = 0; i < 23; i++) { const p = m.pl[i] || m.ref, a = this.A[i]; a.p = p; a.x = p.x; a.z = p.z; a.rot = p.rot; a.ph = p.ph; a.sp = p.sp; a.an = p.an; a.at = p.at; a.off = p.off; } const b = m.ball, a = this.ba; a.x = b.x; a.y = b.y; a.z = b.z; },
  /* يعيد عدد الخطوات التي حُسبت. each تُنادى بعد كل خطوة */
  run(h, each) {
    const S = TUNE.sim.step; if (this.m !== m) { this.m = m; this.acc = 0; this.store(); } this.acc = Math.min(this.acc + h, S * TUNE.sim.max); let n = 0;
    while (this.acc >= S - 1e-6) { this.acc -= S; this.store(); m.step(S); n++; if (each && each(S) === false) { this.acc = 0; break; } }
    this.n += n; this.k = clamp(this.acc / S, 0, 1); return n;
  },
  /* ما يُرسم الآن */
  view(raw) {
    const k = raw ? 1 : this.k;
    for (let i = 0; i < 23; i++) {
      const p = m.pl[i] || m.ref, a = this.A[i], v = this.vw[i]; v.id = p.id; v.team = p.team; v.i = p.i; v.off = p.off; v.ref = p.ref; v.side = p.side; v.an = p.an; v.at = p.at; v.mv = p.mv; v.kd = p.kd; v.call = p.i === 0 ? p.setT > 0 || m.online && p.call > 0 ? 1 : 0 : p.call; v.gd = p.gd; v.look = p.look; v.wx = p.wx; v.wz = p.wz; v.ws = p.ws; v.dy = p.dive ? p.dive.y : 1; v.dk = p.dive ? p.dive.k || 0 : 0; v.x = p.x; v.z = p.z; v.vx = p.vx; v.vz = p.vz; v.cd = p.cd; v.stun = p.stun; v.foot = p.foot; v.ph = p.ph; v.sp = p.sp; v.rot = p.rot; v.lean = p.lean; v.tf = p.roll ? p.tf : undefined; v.roll = p.roll;
      if (k >= 1 || a.p !== p || a.off !== p.off || Math.abs(a.x - p.x) + Math.abs(a.z - p.z) > 1.2) continue;
      for (const f of SVF) v[f] = a[f] + (p[f] - a[f]) * k; v.rot = a.rot + angd(p.rot, a.rot) * k; if (a.an === p.an && p.at >= a.at) v.at = a.at + (p.at - a.at) * k;
    }
    const b = m.ball, a = this.ba, v = this.vb; Object.assign(v, b); if (k < 1 && Math.abs(a.x - b.x) + Math.abs(a.z - b.z) + Math.abs(a.y - b.y) < 2.5) { v.x = a.x + (b.x - a.x) * k; v.y = a.y + (b.y - a.y) * k; v.z = a.z + (b.z - a.z) * k; }
    return v;
  },
  at(p) { const v = this.vw[p.id]; return v && this.m === m ? v : p; },
};
