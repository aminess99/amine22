/* التمريرات البينية */
extend(class {
  /* تحليل البينية: لكل زميل نجرب نقاطاً أمامه وعلى جانبيه خلف الدفاع، ونقارن زمن وصوله (حسب سرعته واتجاه جريه) بزمن وصول أسرع مدافع والحارس وبزمن الكرة.
     تفوز المساحة التي يصلها زميلنا أولاً، والأقرب إلى اتجاه عصاك والقوة التي ضغطتها */
  throughSpot(p, m, ax, az, ideal, high) {
    const s = this.dir[p.team], b = this.ball, T = TUNE.through, foes = this.act(1 - p.team), a0 = Math.atan2(ax, az), top = this.top(m) * .96; let best = null, bv = -99;
    for (const g of T.lead) for (const w of T.wide) {
      const x = clamp(m.x + m.vx * .35 + s * g, 3.5 - PL, PL - 3.5), z = clamp(m.z + m.vz * .35 + w, 2 - PW, PW - 2), dx = x - b.x, dz = z - b.z, d = hyp(dx, dz); if (d < 6 || d > (high ? 52 : 42)) continue;
      const ang = Math.abs(angd(Math.atan2(dx, dz), a0)); if (ang > 1.25) continue;
      const rx = x - m.x, rz = z - m.z, rl = hyp(rx, rz) || 1, vr = (m.vx * rx + m.vz * rz) / rl, tr = (rl - clamp(vr, -3, 8) * .28) / top + .3;
      const arr = clamp(T.arr - tr * 2.1, T.slow, T.fast), tb = high ? clamp(d / 16.5, .95, 2.5) : 2 * d / (Math.min(25, rollV(d, arr)) + arr), at = Math.max(tr, tb); let tf = 9;
      for (const o of foes) { const l = hyp(x - o.x, z - o.z), t = o.i ? Math.max(0, l - .7) / (this.top(o) * .95) + .25 : Math.max(0, l - 1) / 7.2 + .3; if (t < tf) tf = t; }
      const ln = high ? 1.4 : clamp(this.lane(b.x, b.z, x, z, foes), -1, 1.8), v = clamp(tf - at, -1.6, 1) * T.margin + ln * T.lane + (x - m.x) * s * .035 - ang * T.dir - Math.abs(d - ideal) * .035 - Math.abs(w) * .02 - Math.max(0, tr - tb) * .6 - Math.max(0, tb - tr - .6) * .3 + (Math.abs(z) < 16 ? .12 : 0);
      if (v > bv) { bv = v; best = { x, z, v, arr, margin: tf - at, tr, tb, lane: ln }; }
    } return best;
  }
  aimThrough(p, ax, az, pow, ideal, mod) {
    const H = AST(this.U[p.team].help), s = this.dir[p.team], line = this.offLine(p.team), a0 = Math.atan2(ax, az), high = mod === 'chip'; let best = null, bv = -99;
    for (const m of this.act(p.team)) {
      if (m === p || !m.i || m.x * s > line + .3) continue; const dx = m.x - p.x, dz = m.z - p.z, d = hyp(dx, dz); if (d < 3 || d > 44) continue; if (Math.abs(angd(Math.atan2(dx, dz), a0)) > H.cone + .45) continue;
      const q = this.throughSpot(p, m, ax, az, ideal, high); if (!q) continue; const v = q.v + (m.run > 0 ? .5 : 0) + (m.call > 0 ? .15 : 0) + m.base[0] * .35 + (m.pace - .75) * .8 + (m.x - p.x) * s * .012; if (v > bv) { bv = v; best = { m, spot: q }; }
    } return best;
  }
});
