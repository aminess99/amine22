/* التعاون: توزيع البقع والأدوار بين الزملاء بلا تزاحم.
   كل نظام يطلب دوراً من هنا، فلا يذهب لاعبان إلى المكان نفسه ولا يترك الفريق خلفه فراغاً.
   الأدوار بالكرة: run جري خلف الدفاع، decoy جري يسحب مدافعاً، drop نزول للاستلام، over/under ظهير من الخارج أو الداخل، sup زاوية تمرير، back خيار خلفي، space يفرغ المكان، box المنطقة، free العرض والعمق، rest حماية.
   بدون الكرة: press ضاغط، cover مغطٍّ، lane يغلق التمرير، guard يحمي المساحة، mark مراقب، zone في مكانه بالتشكيل. */
extend(class {
  anchor(p, attacking) {
    const s = this.dir[p.team], b = this.ball, bl = b.x * s, [bx, bz] = p.base, W = this.plan(p.team).width;
    let lx, z;
    if (attacking) { lx = bx * 27 + bl * .62 + 9; z = bz * 28 * W + b.z * .12; if (p.ln === 'df') lx = Math.min(lx, 14); }
    else { lx = bx * 23 + bl * .58 - 9; z = bz * 21 + b.z * .36; if (p.ln === 'fw') lx = Math.max(lx, bl - 14); }
    return [clamp(lx, -47, 46) * s, clamp(z, -32, 32)];
  }
  /* يسجل دور اللاعب ومكانه. من تمركزه أضعف يقف أبعد قليلاً عن المكان المثالي، ويتغير خطؤه ببطء كإنسان */
  put(p, x, z, v, role) {
    const k = role === 'press' || role === 'run' || role === 'cover' ? 0 : clamp(.95 - (role === 'mark' || role === 'zone' || role === 'lane' ? p.awr : p.pos), 0, .5) * (role === 'mark' ? 2.4 : 5), s = this.dir[p.team];
    p.tx = clamp(x + Math.sin(this.t * .31 + p.id * 2.1) * k, -PL + 2, PL - 1.5) * s; p.tz = clamp(z + Math.cos(this.t * .27 + p.id * 1.3) * k, -PW + 1.2, PW - 1.2); p.tv = v; if (p.role !== role) { p.role = role; p.roleT = this.t; }
  }
  /* يعطي كل بقعة لأنسب لاعب متبقٍ. cost(p, q) أصغر = أنسب، وما فوق max يبقى بلا لاعب */
  assign(spots, pool, cost, max, give) { const used = new Set(); for (const q of spots) { let w = null, wv = max; for (const p of pool) { if (used.has(p)) continue; const v = cost(p, q); if (v < wv) { wv = v; w = p; } } if (w) { used.add(w); give(w, q); } } return used; }
  /* كم لاعباً سيبقى خلف الكرة لو صعد p؟ */
  behind(t, lx, but) { const s = this.dir[t]; let n = 0; for (const p of this.act(t)) if (p.i && p !== but && (p.ln === 'df' || p.role === 'rest') && p.role !== 'over' && p.role !== 'under' && p.x * s < Math.max(lx - 4, -30) + 6) n++; return n; }
  /* كم يبعد أقرب خصم عن خط التمرير، بعد لحظة من الآن؟ المدافع يتحرك، فالزميل يفتح الخط حيث سيكون لا حيث كان. وكلما طالت التمريرة وصل إليها من أبعد */
  openGap(ax, az, bx, bz, foes) {
    const S = CFG.team.support, dx = bx - ax, dz = bz - az, L = hyp(dx, dz) || 1; let m = 9;
    for (const o of foes) { const ox = o.x + o.vx * S.ahead, oz = o.z + o.vz * S.ahead, u = clamp(((ox - ax) * dx + (oz - az) * dz) / (L * L), 0, 1); if (u < .06) continue; const d = hyp(ax + dx * u - ox, az + dz * u - oz) - S.reach - u * L * S.grow; if (d < m) m = d; } return m;
  }
  /* أفضل بقعة قريبة: بعيدة عن الخصوم، وخط التمرير إليها مفتوح، ولا يزاحم زميلاً */
  space(p, pts, c, foes, plan, s, line, near) {
    let bx = p.tx * s, bz = p.tz, bv = -99; const n = pts.length + (p.role === near ? 1 : 0);
    for (let i = 0; i < n; i++) {
      const cur = i === pts.length, qx = cur ? p.tx * s : pts[i][0], qz = cur ? p.tz : pts[i][1], lx = Math.min(qx, line - .6), z = clamp(qz, -PW + 1.5, PW - 1.5), x = lx * s, d = hyp(x - c.x, z - c.z); const S = CFG.team.support, tight = near === 'sup' || near === 'back', open = this.near(x, z, foes)[1], ln = tight ? this.openGap(c.x + c.vx * S.lead, c.z + c.vz * S.lead, x, z, foes) : this.lane(c.x, c.z, x, z, foes); let v = tight ? Math.min(S.free, open) * S.open + Math.min(4, Math.max(0, open - S.free)) * .2 + clamp(ln, -1, S.clear) * S.lane - (ln < S.hid ? S.hide : 0) : Math.min(7, open) * .5 + clamp(ln, -1, 2.6) * .9; if (tight && p.ln === 'fw' && Math.abs(p.base[1]) > .55) v -= Math.max(0, S.wide - Math.abs(z)) * .07; /* الجناح يساند من جهته ولا يترك الخط */ v += lx * .012 - (cur ? 0 : pts[i][2] || 0) - hyp(x - p.x, z - p.z) * (tight ? S.move : .07);
      for (const m of plan) { const e = hyp(m.tx - x, m.tz - z); if (e < 10) v -= (10 - e) * .42; } if (d < 6) v -= (6 - d) * .6; if (cur) v += tight ? ln > S.hid ? S.stay : 0 : .75; if (v > bv) { bv = v; bx = lx; bz = z; }
    } return [bx, bz];
  }
  /* ماذا يفعل كل لاعب الآن؟ للاختبارات وللعرض */
  roles(t) { const r = {}; for (const p of this.act(t)) if (p.i) { const k = this.ball.owner === p ? 'ball' : p.role || '-'; r[k] = (r[k] || 0) + 1; } return r; }
});
