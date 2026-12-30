/* الجسم الممدود على العشب جسم حقيقي: من يصل إليه يقفز فوقه أو يتعثر به، والمنزلق والحارس المرتمي يقفان عند ساقه ولا يعبرانها */
extend(class {
  /* هل جسمه ممدود الآن؟ منزلق، أو حارس في ارتمائه، أو ساقط */
  isLow(k) {
    if (k.an === AN.slide) return k.at > .08 && k.at < .82; if (k.an === AN.hold) return k.mv === 3 && k.at < 1.8;
    if (k.an === AN.fall) return k.at > .15; return k.an === AN.dive && k.at > (k.mv === 6 || k.mv === 3 ? .1 : .3) && k.at < (k.mv === 7 ? .3 : k.mv === 1 || k.mv === 2 || k.mv === 5 ? .9 : 1.5);
  }
  /* طول الجسم الممدود من وسطه إلى طرفيه، وهل يمتد إلى الأمام أم إلى الجانب */
  lieFore(k) { return k.an === AN.slide ? .95 : k.an === AN.fall ? .55 : k.an === AN.dive && k.mv === 6 ? .7 : .75; }
  lieBack(k) { return k.an === AN.slide ? .25 : k.an === AN.fall ? .6 : .7; }
  lieAhead(k) { return k.an === AN.slide || k.an === AN.fall || k.an === AN.dive && k.mv === 6; }
  tumble(h) {
    const C = CFG.player.contact.low, b = this.ball;
    for (const k of this.pl) {
      if (k.off || !this.isLow(k)) continue; const fw = this.lieAhead(k), sd = k.side > 0 ? -1 : 1, ax = fw ? Math.sin(k.rot) : Math.cos(k.rot) * sd, az = fw ? Math.cos(k.rot) : -Math.sin(k.rot) * sd, f = this.lieFore(k), r = this.lieBack(k);
      for (const q of this.pl) {
        if (q === k || q.off || this.isLow(q) || q.an === AN.dive || q.an === AN.fall || q.an === AN.slide || q.an === AN.hold) continue; const dx = q.x - k.x, dz = q.z - k.z; if (dx * dx + dz * dz > 9) continue;
        const u = clamp(dx * ax + dz * az, -r, f), ex = dx - ax * u, ez = dz - az * u, d = hyp(ex, ez) || .01, nx = ex / d, nz = ez / d, rv = (q.vx - k.vx) * nx + (q.vz - k.vz) * nz, up = q.an === AN.hop && q.at < C.air, busy = k.an === AN.slide && !k.slid && b.owner === q; /* تدخل على كرته هو: يحكم عليه slideHit */
        /* يراه أمامه: يقفز في وقته */
        if (!up && !busy && d > C.r && rv < -1.5 && q.sp > C.run && (!q.an || q.an === AN.cut) && q.stun <= 0) { const t = (d - C.r) / -rv, px = dx + (q.vx - k.vx) * (t + .1), pz = dz + (q.vz - k.vz) * (t + .1), w = clamp(px * ax + pz * az, -r, f); if (t < C.see && hyp(px - ax * w, pz - az * w) < C.r && q.lowT !== k.id) { q.lowT = k.id; q.lowAt = this.t; if (Math.random() < clamp(C.hop + (q.rea + q.bal - 1.5) * C.skill, .2, .97)) { this.anim(q, AN.hop); this.on('hop', q); continue; } } }
        if (q.lowT === k.id && this.t - q.lowAt > 1.2) q.lowT = -1; if (up || d >= C.r) continue;
        /* لمسه: يتباعدان، والممدود يفقد اندفاعه */
        const out = Math.min(C.r - d, C.push * h); q.x += nx * out; q.z += nz * out; const kn = k.vx * nx + k.vz * nz; if (kn > 0) { const s = Math.min(1, C.stop * h); k.vx -= nx * kn * s; k.vz -= nz * kn * s; } const vn = q.vx * nx + q.vz * nz; if (vn < 0) { q.vx -= nx * vn * .8; q.vz -= nz * vn * .8; }
        if (busy || rv > -C.trip || q.lowHit > this.t - 1.2) continue; q.lowHit = this.t; q.jolt = this.t; q.tripAt = this.t; this.trips(q, k, -rv);
      }
    }
  }
  /* تعثر بجسم على العشب: خطوات متعثرة، وإن كان سريعاً سقط. من يركل الآن يكمل ركلته ثم يتعثر */
  trips(q, k, v) {
    const C = CFG.player.contact.low; if (q.an && q.an !== AN.cut || q.stun > 0 || !q.i || q.sp < 1.2) return; q.tripAt = -9; const hard = v + (.75 - q.bal) * C.bal;
    if (hard > C.fall) { this.drop(q, k); this.downed(q, .9); } else { this.anim(q, AN.bump, Math.random() < .5 ? 1 : -1); q.mv = 5; q.stun = CFG.duel.stumble.stun; } this.on('stumble', { p: q, down: hard > C.fall });
  }
  /* ساق تركل أو تمتد: لا تعبر جسم من يقف أمامها. مسافة أكبر قليلاً ما دامت مرفوعة */
  legRoom(p, dx, dz, d) { const C = CFG.player.contact; if (p.an === AN.kick ? p.at > C.legT : p.an !== AN.poke) return 0; return (dx * Math.sin(p.rot) + dz * Math.cos(p.rot)) / d > .35 ? C.leg : 0; }
});
