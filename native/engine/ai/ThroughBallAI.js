/* نظام التمريرات البينية: أين تلتقي الكرة المستلم، وبأي نوع تُضرب، وكيف يجري إليها دون أن يتوقف، وكيف يلاحقها الدفاع.
   الأنواع: 0 أرضية بين مدافعين، 1 أرضية ملتفة حول مدافع، 2 مرفوعة خفيفة فوق الخط */
extend(class {
  /* المرحلة الأولى: لكل زميل نقاط أمامه وعلى جانبيه، ونقارن زمن وصوله بزمن أسرع مدافع والحارس. ثم تُجرَّب الأنواع الثلاثة على أفضل النقاط بمحاكاة الكرة نفسها.
     mode: 0 يختار النوع وحده، 1 مرفوعة، 2 أرضية فقط */
  throughSpot(p, m, ax, az, ideal, mode) {
    const s = this.dir[p.team], b = this.ball, T = TUNE.through, C = CFG.ball.thru, foes = this.act(1 - p.team), a0 = Math.atan2(ax, az), line = this.offLine(p.team), top = []; for (let i = 0; i < C.tries; i++) top.push({ x: 0, z: 0, v: -99, tr: 0, tf: 0, d: 0 });
    for (const g of T.lead) for (const w of T.wide) {
      const x = clamp(m.x + m.vx * .35 + s * g, 3.5 - PL, PL - 3.5), z = clamp(m.z + m.vz * .35 + w, 2 - PW, PW - 2), dx = x - b.x, dz = z - b.z, d = hyp(dx, dz); if (d < 6 || d > (mode === 1 ? 52 : 42)) continue;
      const ang = Math.abs(angd(Math.atan2(dx, dz), a0)); if (ang > 1.25) continue;
      const tr = this.eta(m, x, z) + C.look; let tf = 9;
      for (const o of foes) { const l = hyp(x - o.x, z - o.z), t = o.i ? Math.max(0, this.eta(o, x, z) - .1) + .2 : Math.max(0, l - 1) / 7.2 + .3; if (t < tf) tf = t; }
      const v = clamp(tf - tr, -1.6, 1) * T.margin + (x - m.x) * s * C.deep + (x * s > line + 1 ? C.behind : 0) - ang * T.dir - Math.abs(d - ideal) * .035 - Math.abs(w) * .02 + (Math.abs(z) < 16 ? .12 : 0);
      let i = C.tries - 1; if (v <= top[i].v) continue; for (; i > 0 && top[i - 1].v < v; i--) top[i] = top[i - 1]; top[i] = { x, z, v, tr, tf, d };
    }
    let best = null, bv = -99;
    for (const q of top) {
      if (q.v < -90) continue; const d = q.d, ux = (q.x - b.x) / d, uz = (q.z - b.z) / d, sx = b.x, sz = b.z;
      /* قوة الكرة: تصل إلى النقطة مع المستلم، وتكون قد هدأت فلا تهرب منه */
      let arr = C.fast, near = 9; for (let a = C.fast; a >= C.slow; a -= .5) { const e = Math.abs(2 * d / (Math.min(CFG.ball.pass.max, rollV(d, a)) + a) - q.tr + C.early); if (e < near) { near = e; arr = a; } }
      const v0 = Math.min(CFG.ball.pass.max, rollV(d, arr)), out = Math.max(0, arr - C.edge * Math.sqrt(CFG.ball.pass.inside.k * this.roomTo(q.x, q.z, ux, uz))); /* قريبة من الخط وسريعة: ستخرج */
      for (let k = 0; k < 4; k++) {
        const kind = k === 3 ? 2 : k ? 1 : 0; if (mode === 1 ? kind !== 2 : mode === 2 && kind === 2) continue; if (kind === 1 && (d < C.curlMin || p.pas < C.curlSkill) || kind === 2 && mode === 0 && (d < C.chipMin || p.pas < C.chipSkill)) continue;
        const wy = kind === 1 ? (k === 1 ? C.curl : -C.curl) : 0, r = this.thruTry(ux, uz, d, v0, kind, wy, foes), at = Math.max(q.tr, r.t), margin = q.tf - at;
        const v = q.v - C.wait * Math.max(0, r.t - q.tr - .1) - C.away * Math.max(0, q.tr - r.t - .5) + clamp(r.gap, -1, C.clear) * C.gap - C.flee * Math.max(0, r.v - C.keep) /* تصل وهي مسرعة: تهرب منه */ - out * C.out - (kind === 2 ? C.chipCost : kind ? C.curlCost : 0);
        if (v > bv) { bv = v; best = { x: q.x, z: q.z, v, arr, margin, tr: q.tr, tb: r.t, lane: r.gap, k: kind, wy }; }
      }
    } return best;
  }
  /* مسار الكرة إلى النقطة، مختصراً: متى تصل، وبأي سرعة، وبكم يتأخر عنها أقرب خصم على طول الطريق؟ العالية لا تُقطع إلا حين تنزل.
     المسار يُحسب مرة في اتجاهه ثم يُدار حتى ينتهي عند النقطة، والركلة نفسها تُحل بالفيزياء الكاملة */
  thruTry(ux, uz, d, v0, kind, wy, foes) {
    const b = this.ball, C = CFG.ball.thru, H = .08, A = [], L = [], g = d * C.land, T = this.chipTime(g), hi = kind === 2; let v = hi ? g / T : v0 * .955, a = 0, l = 0, f = 0, w = wy, t = 0, gap = 9, down = false;
    while (t < 3.6 && a < d) {
      if (hi && t < T) a += v * H; else { if (hi && !down) { down = true; v *= C.bounce; } v -= ((DRAG + (v < 14 ? (14 - v) * .0006 : 0)) * v * v + ROLL + (v < SLOWV ? (SLOWV - v) * GRIP : 0)) * H; if (v < 1) { t = 5; break; } f += w * MAG * H; w *= 1 - 1.8 * H; a += v * Math.cos(f) * H; l += v * Math.sin(f) * H; }
      t += H; A.push(a); L.push(l);
    }
    const e = Math.atan2(l, a || 1), c = Math.cos(e), n = Math.sin(e);
    for (const o of foes) {
      const X = o.x + o.vx * .25 - b.x, Z = o.z + o.vz * .25 - b.z, oa = X * ux + Z * uz, ol = X * uz - Z * ux; if (oa < -4 || oa > d + 9 || Math.abs(ol) > 11) continue; const fast = C.react - o.rea * .18, arm = o.i ? .8 : 1.3;
      for (let i = 0; i < A.length; i++) { const s = (i + 1) * H; if (hi && s < T && GRAV * s * (T - s) / 2 > C.over) continue; const e0 = hyp(A[i] * c + L[i] * n - oa, L[i] * c - A[i] * n - ol); if (e0 < C.body) { gap = Math.min(gap, -1); continue; } /* واقف في طريقها: جسمه يسدّها */ const w = Math.max(0, e0 - arm), q = (w < 2.7 ? Math.sqrt(w * .225) : .78 + (w - 2.7) / 7) /* يبدأ من وقوف ثم يسرع */ + fast - s; if (q < gap) gap = q; }
    } return { t, gap, v };
  }
  chipTime(d) { const C = CFG.ball.thru; return clamp(d / C.air, C.up, 2.4); }
  aimThrough(p, ax, az, pow, ideal, mode) {
    const H = AST(this.U[p.team].help), s = this.dir[p.team], line = this.offLine(p.team), a0 = Math.atan2(ax, az); let best = null, bv = -99;
    for (const m of this.act(p.team)) {
      if (m === p || !m.i || m.x * s > line + .3) continue; const dx = m.x - p.x, dz = m.z - p.z, d = hyp(dx, dz); if (d < 3 || d > 44) continue; if (Math.abs(angd(Math.atan2(dx, dz), a0)) > H.cone + .45) continue;
      const q = this.throughSpot(p, m, ax, az, ideal, mode); if (!q) continue; const v = q.v + (m.run > 0 ? .5 : 0) + (m.call > 0 ? .15 : 0) + m.base[0] * .35 + (m.pace - .75) * .8 + (m.x - p.x) * s * .012; if (v > bv) { bv = v; best = { m, spot: q }; }
    } return best;
  }
  /* الانطلاق أولاً: ما إن يرفع الممرر قدمه حتى يبدأ المستلم جريه، والكرة تخرج وهو في سرعته */
  thruRun(m, x, z, t) { m.run = Math.max(m.run, t); m.runTo = [x, z]; m.role = 'run'; m.runK = 'forward'; m.fake = 0; m.call = 0; m.rest = false; }
  /* الكرة خرجت: هذه بينية، وهذه نقطة لقائها. من يلاحقها يعرف أين يذهب */
  thruMark(m, x, z) { const b = this.ball; b.thK = b.kick; b.thX = x; b.thZ = z; b.thR = m; }
  thru() { const b = this.ball; return this.state === 'play' && b.thK === b.kick && !b.owner && !!b.thR; }
  /* أين يلتقيها المستلم؟ لا أول نقطة يصلها، بل التي يأخذها فيها وهو يجري: في اتجاه جريه، بلا انتظار، وقبل أي خصم */
  meetThru(p) {
    const b = this.ball, C = CFG.ball.thru, gx = b.thX - p.x, gz = b.thZ - p.z, g = hyp(gx, gz) || 1, s = this.dir[p.team], far = g > 1.5, ax = far ? gx / g : s, az = far ? gz / g : 0, foes = this.act(1 - p.team).filter(o => hyp(o.x - p.x, o.z - p.z) < 24); let best = null, bv = 1e9;
    const E = this.path[this.path.length - 1], soon = E && (Math.abs(E.x) > PL || Math.abs(E.z) > PW) ? C.save : C.soon; /* في طريقها إلى خارج الملعب: يلحقها من أقصر طريق */ let safe = 9; /* أضيق فارق حتى هذه النقطة: كرة يقطعها مدافع في أول الطريق لا تصل إلى آخره */
    for (let i = 0; i < this.path.length; i += 2) {
      const q = this.path[i]; if (Math.abs(q.x) > PL - .6 || Math.abs(q.z) > PW - .4) break; if (q.y > 1.3) continue; let tf = 9; for (const o of foes) { const t = o.i ? this.eta(o, q.x, q.z) + .12 : Math.max(0, hyp(q.x - o.x, q.z - o.z) - 1) / 7.2 + .15; if (t < tf) tf = t; } safe = Math.min(safe, tf - q.t);
      const e = this.eta(p, q.x, q.z); if (e > q.t + .12) continue; const dx = q.x - p.x, dz = q.z - p.z, d = hyp(dx, dz) || .01;
      const v = q.t * soon + (1 - (dx * ax + dz * az) / d) * C.turn * Math.min(1, d / 2) + Math.max(0, q.t - e - .15) * C.idle + clamp(C.safe - safe, 0, 1.2) * C.risk; if (v < bv) { bv = v; best = q; }
    } return best;
  }
  /* جري المستلم إلى نقطة اللقاء دون أن يبطئ عندها: سرعته تصل به مع الكرة، ثم يكمل نحو المرمى */
  chaseThru(p, top) {
    const b = this.ball, C = CFG.ball.thru, q = p.mp || b, dx = q.x - p.x, dz = q.z - p.z, d = hyp(dx, dz), t = Math.max(.12, (q.t || 0) - this.pathAge), s = this.dir[p.team]; p.look = false;
    const ex = b.x - p.x, ez = b.z - p.z, e = hyp(ex, ez) || .01; if (e < C.grab && b.y < 1 && b.vx * ex + b.vz * ez > 0) { this.hunt(p, q, top); return; }
    if (d < .5) { const a = Math.atan2(s * 18, -p.z * .35); this.setv(p, Math.sin(a), Math.cos(a), e > C.reach ? C.hold : clamp(p.sp, C.jog, top)); return; } /* وصل قبلها: يهدئ خطوته ولا يسبقها */ this.setv(p, dx, dz, clamp(d / t, C.jog, top));
  }
  /* تمر بجانبه وما زالت تسبقه إلى المساحة، ولا خصم قريب: يتركها تجري أمامه ولا يوقفها */
  letRun(p) {
    const b = this.ball, C = CFG.ball.thru; if (!this.thru() || b.thR !== p || p.sp < C.jog || b.y > 1.2) return false; const q = p.mp; if (!q || hyp(q.x - p.x, q.z - p.z) < C.let) return false; const v = hyp(b.vx, b.vz);
    return v > p.sp + .4 && (b.vx * p.vx + b.vz * p.vz) / (v * (p.sp || 1)) > .72 && this.pressure(p) > 1.4;
  }
  /* الدفاع: من لا يطارد الكرة يستدير ويجري بينها وبين مرماه، ولا يقف في الخط يتفرج */
  coverThru(p, top, first) {
    const b = this.ball, C = CFG.ball.thru, s = this.dir[p.team], g = -PL * s, x = b.thX, z = b.thZ, l = hyp(g - x, z) || 1, side = Math.sign(p.z - z) || 1, k = first ? C.goal : C.goal + 2.5; if (hyp(p.x - x, p.z - z) > C.near || this.blind(p)) return false;
    let tx = x + (g - x) / l * k, tz = z - z / l * k + (first ? 0 : side * 3.5); if (tx * s > p.x * s + 1 && !first) return false; p.look = false; this.go(p, clamp(tx, 1.5 - PL, PL - 1.5), clamp(tz, 1.5 - PW, PW - 1.5), top, .3); return true;
  }
});
