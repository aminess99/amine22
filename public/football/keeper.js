/* حارس المرمى */
extend(class {
  keepThrow(p) { const m = this.act(p.team).filter(q => q.ln === 'df' && this.near(q.x, q.z, this.act(1 - p.team))[1] > 6); p.an = 0; if (m.length && Math.random() < .7) this.passTo(p, m[Math.random() * m.length | 0], 'pass'); else { const f = this.act(p.team).filter(q => q.ln !== 'df' && q.i); this.passTo(p, f[Math.random() * f.length | 0], 'lob'); } }
  keeper(p, h) {
    const b = this.ball, s = this.dir[p.team], gx = -PL * s, own = b.owner, top = this.top(p) * .9; p.react = (p.react ?? 0) - h;
    if (own === p) { if (p.an !== AN.hold) { p.an = AN.hold; p.at = 0; p.mv = 0; } p.holdT += h; p.ws = 0; p.rot += clamp(angd(s > 0 ? Math.PI / 2 : -Math.PI / 2, p.rot), -5 * h, 5 * h); if (p.holdT > 1.5) this.keepThrow(p); return; }
    if (p.an === AN.dive) return;
    if (!own && b.isShot === b.kick && b.vx * s < -3 && b.lastTeam !== p.team) {
      if (p.react > 0 || p.reactKick !== b.kick) { p.ws = 0; return; }
      const t = (p.x - b.x) / b.vx; if (t > 0 && t < 1.1) {
        const q = this.path.find(o => (o.x - p.x) * s <= 0) || b, dz = q.z - p.z; if (Math.abs(q.z) > 5.2) { p.ws = 0; return; }
        if (Math.abs(dz) > .75 && t < .72) { this.dive(p, dz, q.y, Math.max(.12, t)); return; }
        this.setv(p, 0, dz, Math.min(4.2, Math.abs(dz) * 5)); return;
      }
    }
    const ch = this.chase && this.chase[p.team][0] === p;
    if (!own && ch && b.isShot !== b.kick && this.inBox(p.mp || b, p.team)) { const q = p.mp || b, o = this.chase[1 - p.team][0]; if (!o || !o.mp || q.t < o.mp.t + .25 || hyp(b.x - gx, b.z) < 7) { this.go(p, q.x, q.z, top, .1); return; } }
    let out = clamp((hyp(b.x - gx, b.z) - 6) * .13, .7, 9);
    /* انفراد: يخرج بسرعة، ثم يرتمي على الكرة عند قدمي المهاجم */
    if (own && own.team !== p.team && this.inBox(own, p.team) && own.an !== AN.hold) { const q = hyp(p.x - b.x, p.z - b.z), gap = hyp(b.x - own.x, b.z - own.z); if (q < 1.9 && p.an === 0 && (p.rushT ?? -1) < this.t && hyp(b.x - gx, b.z) < 15) { p.rushT = this.t + 2.2; this.smother(p, own, q, gap); return; } }
    if (own && own.team !== p.team && this.inBox(own, p.team)) { const dd = this.near(b.x, b.z, this.act(p.team).slice(1))[1], d = hyp(b.x - gx, b.z); if (dd > 1.8 && d < 15) out = clamp(d * .55, 1, 8); else out = clamp(d * .22, .7, 3); if (hyp(p.x - b.x, p.z - b.z) < 2.6) { this.go(p, b.x, b.z, top, .1); return; } }
    const dx = b.x - gx, d = hyp(dx, b.z) || 1; this.go(p, gx + dx / d * out, clamp(b.z / d * out, -3.2, 3.2), hyp(p.x - gx, p.z) > 5 ? top : 4.6, .15);
  }
  dive(p, dz, y, t) {
    const v = clamp(Math.abs(dz) / t, 1, 4.4 + p.gk * 1.7) * Math.sign(dz); this.anim(p, AN.dive); p.vx = 0; p.vz = v * .86; p.dive = { y: clamp(y, .15, 2.4) }; /* كرة قريبة: قفزة أو انخفاض بخطوة، لا ارتماء كامل */ p.mv = Math.abs(dz) < 1.45 ? y > 1.45 ? 1 : y < 1 ? 2 : 0 : 0;
    p.rot = this.dir[p.team] > 0 ? Math.PI / 2 : -Math.PI / 2; p.side = Math.sign(dz) * this.dir[p.team];
  }
  smother(p, o, q, gap) {
    const b = this.ball, u = this.hum(o.team) && o === this.U[o.team].ctl, k = clamp(.34 + (p.gk - .8) * 1.6 + (gap - .5) * .5 - (o.dri - .8) * .9 - (o.boost > 0 ? .2 : 0) + (u || this.human < 0 ? 0 : [.1, .04, 0, -.04][this.cfg.diff]), .12, .75);
    this.anim(p, AN.dive); p.dive = { y: .15 }; p.rot = Math.atan2(b.x - p.x, b.z - p.z); p.side = Math.random() < .5 ? 1 : -1; const l = q || 1; p.vx = (b.x - p.x) / l * 3.2; p.vz = (b.z - p.z) / l * 3.2;
    if (Math.random() < k) { o.stun = Math.max(o.stun, .35); b.owner = null; this.hold(p); this.on('rush', p); } else p.stun = .55;
  }
  /* عرضية أو كرة عالية وسط الزحام: يبعدها بقبضتيه. وقد يخطئ التوقيت */
  punch(p) {
    const b = this.ball, s = this.dir[p.team]; p.tried = b.kick; this.anim(p, AN.punch); p.at = .2; p.rot = Math.atan2(b.x - p.x || s, b.z - p.z); if (Math.random() > clamp(.93 + (p.gk - .8) * .5 - (this.cfg.wet ? .05 : 0), .7, .98)) return false;
    const a = Math.atan2(clamp(b.z, -12, 12) + rnd(-9, 9), 16), v = rnd(10, 14.5); Object.assign(b, { owner: null, vx: s * Math.cos(a) * v, vz: Math.sin(a) * v, vy: rnd(3.5, 6), wx: 0, wy: 0, wz: 0, knuck: 0, last: p, lastTeam: p.team, kind: 'clear', target: null, flags: null, passBy: null }); b.kick++; p.cd = .6; this.path = this.predict(); this.on('punch', p); return true;
  }
  /* تفلت منه الكرة: تسقط أمامه حية */
  spill(p, v) { const b = this.ball, s = this.dir[p.team]; Object.assign(b, { owner: null, vx: s * rnd(1.5, 3.6), vz: rnd(-2.6, 2.6), vy: rnd(.4, 1.8), wx: 0, wy: 0, wz: 0, knuck: 0, last: p, lastTeam: p.team, kind: 'loose', target: null, flags: null }); b.kick++; p.cd = .75; this.path = this.predict(); this.on('spill', p); }
  slip(p, v) { return Math.random() < clamp((v - 9) * .006 + (.92 - p.gk) * .28 + (this.cfg.wet ? .05 : 0), .008, .22); }
  hold(p) { const b = this.ball; b.owner = p; b.last = p; b.lastTeam = p.team; b.kind = ''; b.target = null; p.holdT = 0; const fly = p.an === AN.dive; p.dive = null; p.an = AN.hold; p.at = 0; p.mv = b.y < .6 ? 1 : b.y > 1.7 && !fly ? 2 : 0; if (this.hum(p.team)) this.U[p.team].ctl = p; this.on('catch', p); }
  save(p, dx, dz, d, v) {
    const b = this.ball; if (v < 9 || b.isShot !== b.kick) {
      if (d < 1.35 && b.y > 1.55 && b.y < 2.95 && p.an !== AN.dive && b.lastTeam !== p.team && p.tried !== b.kick) { const c = this.near(b.x, b.z, this.act(1 - p.team))[1]; if (c < 2.1 || v > 15) return this.punch(p); }
      if (p.tried === b.kick) return false; if (d < 1.1 && b.y < 2.5) { if (b.lastTeam !== p.team && v > 8 && this.slip(p, v)) this.spill(p, v); else this.hold(p); return true; } return false; }
    if (Math.abs(dx) > .55 || p.tried === b.kick) return false; const az = Math.abs(dz), reach = p.an === AN.dive ? 1.45 : .85, low = p.an === AN.dive ? (b.y < 2.35) : b.y < 2.5; if (az > reach || !low) return false;
    p.tried = b.kick; const pr = clamp(1.16 - v * .0125 - az * .22 + (p.gk - .8) * .8, .2, .97) * (this.human >= 0 && !this.hum(p.team) ? [.8, .92, 1, 1.05][this.cfg.diff] : 1);
    if (Math.random() > pr) return false; this.stats[p.team].save++; this.on('save', p);
    if (v < 19 && az < .8 || az < .4 && Math.random() < .6) { if (this.slip(p, v)) this.spill(p, v); else this.hold(p); return true; }
    const s = this.dir[p.team]; b.vx = s * rnd(1, 5) * (Math.random() < .35 ? -1 : 1); b.vz = (Math.sign(dz) || 1) * rnd(4, 8); b.vy = rnd(1, 4); b.last = p; b.lastTeam = p.team; b.kick++; b.kind = 'loose'; b.target = null; b.flags = null; p.cd = .5; this.path = this.predict(); return true;
  }
});
