/* من يذهب إلى الكرة الحرة؟ توقع مسارها، وزمن وصول كل لاعب، واحتمال أن يفوز بها.
   واحد فقط من كل فريق يطاردها، والثاني يؤمّن خلفه، والبقية في أدوارهم. */
extend(class {
  predict() {
    const b = { ...this.ball, owner: null }, r = []; let t = 0;
    for (let i = 0; i < 70; i++) { r.push({ x: b.x, y: b.y, z: b.z, t }); stepBall(b, .05); t += .05; if (Math.abs(b.x) > PL + 3 || Math.abs(b.z) > PW + 3) { r.push({ x: b.x, y: b.y, z: b.z, t }); break; } }
    return r;
  }
  /* زمن وصول اللاعب إلى نقطة: سرعته القصوى وتسارعه، واتجاه جريه الآن. من يجري بعكس الاتجاه يحتاج أن يقف ويستدير */
  eta(p, x, z) {
    const dx = x - p.x, dz = z - p.z, d = hyp(dx, dz); if (d < .4) return 0; const v = this.top(p) * .96, E = CFG.player.accel.eta, k = .7 + p.acc * .4, a = E.low * k, a2 = E.high * k, vm = Math.min(E.mid, v), stun = p.stun > 0 ? p.stun : 0; let r = clamp((p.vx * dx + p.vz * dz) / d, -v, v), t = 0, e = d;
    /* مرحلتان كحركته نفسها: خطوات أولى قوية، ثم تسارع بطيء حتى سرعته القصوى */
    if (r < vm) { const q = (vm * vm - r * r) / (2 * a); if (e <= q) return (Math.sqrt(Math.max(0, r * r + 2 * a * e)) - r) / a + stun; t = (vm - r) / a; e -= q; r = vm; }
    const q2 = (v * v - r * r) / (2 * a2); if (e <= q2) return t + (Math.sqrt(r * r + 2 * a2 * e) - r) / a2 + stun; return t + (v - r) / a2 + (e - q2) / v + stun;
  }
  /* أول نقطة على مسار الكرة يصل إليها اللاعب معها أو قبلها */
  meet(p) {
    if (this.thru() && this.ball.thR === p) { const q = this.meetThru(p); if (q) return q; } const v = this.top(p), P = this.path, hi = p.i ? 1.9 : 2.3; let last = P[P.length - 1] || this.ball;
    for (const q of P) { if (q.y >= hi) continue; const d = hyp(q.x - p.x, q.z - p.z); if (d > v * q.t + .55) continue; if (d < .55 || this.eta(p, q.x, q.z) <= q.t + .5 / v) return q; }
    return { ...last, t: Math.max(last.t || 0, .2) + this.eta(p, last.x, last.z) };
  }
  /* كرة ستمر بجانبه بخطوة: يخطو إليها ولا يتركها تعبر. كرة الخصم يقطعها، وكرة زميله الموجهة إلى غيره يأخذها إن كان صاحبها بعيداً */
  stepIn(p) {
    const b = this.ball, N = CFG.ball.pass.near, v2 = b.vx * b.vx + b.vz * b.vz; if (b.owner || !p.i || b.y > 1.1 || v2 < 4 || b.isShot === b.kick || b.target === p || b.last === p || p.stun > 0 || p.an && p.an !== AN.cut || p.tried === b.kick || this.thru() && b.lastTeam === p.team) return false;
    const mate = b.lastTeam === p.team, dx = b.x - p.x, dz = b.z - p.z, t = -(dx * b.vx + dz * b.vz) / v2; if (t < .04 || t > N.t) return false; const sx = dx + b.vx * t, sz = dz + b.vz * t, m = hyp(sx, sz); if (m < N.min || m > (mate ? N.mate : N.max) || m - N.reach > t * N.v) return false;
    if (mate) { const q = b.target; if (q && (hyp(q.x - p.x - sx, q.z - p.z - sz) < N.far || (b.t0 || 0) * Math.sqrt(v2) < N.from)) return false; } else if (this.blind(p)) return false;
    p.look = true; this.setv(p, sx, sz, Math.min(this.top(p), Math.max(2.2, (m - .25) / t))); return true;
  }
  /* احتمال الفوز بها أمام أسرع خصم: فارق الزمن، وفي الهواء الطول والقوة أيضاً */
  chance(p, foe) {
    if (!foe || !foe.mp || !p.mp) return 1; const A = CFG.duel.air, hi = p.mp.y > 1.2, k = hi ? (p.tall - foe.tall) * A.height + (p.str - foe.str) * A.str : (p.str - foe.str) * .25 + (p.agg - foe.agg) * .15;
    return 1 / (1 + Math.exp(-((foe.mp.t - p.mp.t) + k) / CFG.team.chase.logit));
  }
  seek() {
    const b = this.ball; this.chase = [0, 1].map(t => {
      let best = null, bt = 1e9, sec = null, s2 = 1e9;
      for (const p of this.act(t)) {
        if (p.stun > .5 || !p.i && (b.owner || !this.keeperZone(p, b))) continue; let v;
        if (b.owner) { const s = this.dir[t], o = b.owner, d = hyp(p.x - b.x, p.z - b.z); v = this.eta(p, o.x + o.vx * .3, o.z + o.vz * .3) + (p.x * s > b.x * s + .5 ? .5 : 0) + (p.ln === 'df' && d > 9 ? .4 : 0) - (p.awr + p.agg - 1.4) * .25 - (this.order(p) === 'press' ? CFG.team.orders.press : this.order(p) === 'wait' && d > 6 ? -1.5 : 0) - (this.last && this.last[t] === p ? .25 : 0); }
        else { p.mp = this.meet(p); v = p.mp.t - (this.last && this.last[t] === p ? .12 : 0); if (b.target === p) v -= 1.5; else if (b.kind === 'pass' && b.lastTeam !== t && this.blind(p)) v += 1.4; }
        if (v < bt) { s2 = bt; sec = best; bt = v; best = p; } else if (v < s2) { s2 = v; sec = p; }
      } return [best, sec];
    }); this.last = [this.chase[0][0], this.chase[1][0]];
    for (const t of [0, 1]) { const p = this.chase[t][0]; if (p) p.win = b.owner ? 0 : this.chance(p, this.chase[1 - t][0]); }
  }
  /* زمن رد الفعل البشري: لا يعرف اللاعب بركلة جديدة إلا بعد لحظة تحددها صفته وصعوبة الخصم */
  blind(p) { const R = CFG.player.reaction, k = this.hum(p.team) || this.human < 0 ? .85 : this.D.react * 3.4; return (this.ball.t0 || 0) < (R.slow - (R.slow - R.fast) * p.rea) * (1 + CFG.player.fatigue.react * (1 - p.stam)) * k; }
});
