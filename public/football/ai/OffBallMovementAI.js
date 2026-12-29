/* التحرك بلا كرة: يهرب المهاجم خلف الدفاع، ويفتح الجناح العرض، ويقترب الوسط، وينطلق الظهير، ويسحب آخر مدافعاً. */
extend(class {
  attack(t, s, c, all, foes) {
    const K = this.plan(t), T = this.tm[t], R = CFG.team.runs, b = this.ball, own = b.owner, lx = c.x * s, line = this.offLine(t), side = Math.sign(c.z) || 1, plan = [], left = new Set(all), nd = this.near(c.x, c.z, foes)[1], D = this.human < 0 || this.hum(t) ? 1 : this.D.think, fast = K.phase === 'counter' && c.x * s < 40 && !(K.style === 'keep');
    const put = (p, x, z, v, role) => { this.put(p, x, z, v, role); plan.push(p); left.delete(p); }, wide = p => Math.abs(p.base[1]) > .6 && p.ln !== 'df', O = CFG.team.orders, od = new Map(all.map(p => [p, this.order(p)])), is = (p, k) => od.get(p) === k; T.runT -= .2;
    /* 1. ملء منطقة الجزاء عند العرضيات: القائم القريب، البعيد، نقطة الجزاء، وقوس المنطقة للكرة المرتدة */
    if (lx > 24 && Math.abs(c.z) > 9) {
      const cut = lx > 45, spots = [[46.5, side * 3.4], [45.5, -side * 5.2], [41, side * .4], [34.5, -side * 5]].map(([x, z]) => [Math.min(cut ? Math.min(x, lx - 1.2) : x, line - .5), z]);
      const pool = all.filter(p => p.ln !== 'df' && !is(p, 'stay') && !is(p, 'wide') && !(Math.abs(p.base[1]) > .6 && Math.sign(p.base[1]) === side));
      this.assign(spots, pool, (p, q) => hyp(q[0] * s - p.x, q[1] - p.z) - (p.role === 'box' ? 3 : 0) - (p.ln === 'fw' ? 6 : 0) - (is(p, 'up') ? O.up : 0), 34, (w, q) => { put(w, q[0], q[1] + Math.sin(this.t * 1.7 + w.id) * 1.3, 1, 'box'); if (this.near(w.x, w.z, foes)[1] > 2.4 && Math.random() < .12) w.call = .9; });
    }
    /* 2. الظهير: من الخارج إن كان زميله في الداخل، ومن الداخل إن التصق زميله بالخط. لا يصعد إلا وخلفه من يحمي */
    const fb = all.find(p => !is(p, 'stay') && (p.ln === 'df' || p.ln === 'mf' && p.base[0] < -.05 && p.base[0] > -.2) && Math.abs(p.base[1]) > .6 && Math.sign(p.base[1]) === side); let gone = null;
    const go = fb && (K.wings || is(fb, 'up')); if (fb && left.has(fb) && lx > -6 && lx < 43 && Math.abs(c.z) > (go ? 7 : 12) && (c.ln !== 'df' || go) && this.hasT > (go ? .6 : 1.2) && fb.stam > .35 && this.behind(t, lx, fb) >= CFG.team.rest.min - (K.mind > .5 || is(fb, 'up') ? 1 : 0)) {
      const under = Math.abs(c.z) > (fb.role === 'under' ? 20 : 25); gone = fb; put(fb, Math.min(lx + 9, line - .5), under ? side * (31 * R.underlap + 5) : side * 31, 1, under ? 'under' : 'over'); if (fb.x * s > lx - 1 && this.near(fb.x, fb.z, foes)[1] > 4 && Math.random() < .25) fb.call = 1;
    }
    /* 3. الجري الحر الذي بدأ يستمر. ثم جري جديد: مستقيم أو قطري خلف الدفاع إلى أوسع ثغرة، مع زميل يسحب مدافعاً إلى الجهة الأخرى */
    let running = 0; for (const p of all) if (left.has(p) && p.run > 0 && p.runTo) { const role = p.runK === 'back' ? 'drop' : p.runK === 'decoy' ? 'decoy' : 'run'; if (p.role !== role) { p.role = role; p.roleT = this.t; } plan.push(p); left.delete(p); p.tx = p.runTo[0]; p.tz = p.runTo[1]; p.tv = 1; running++; }
    const ready = own && own.team === t && (nd > 2.4 || Math.cos(angd(own.rot, s > 0 ? Math.PI / 2 : -Math.PI / 2)) > .3 && nd > 1.5);
    if (ready && line < 42 && lx > -20 && T.runT <= 0 && !own.wind && running < R.max + (fast && K.counter ? 1 : 0)) {
      let w = null, wv = 1.1, to = null, gap = 0; const back = this.field(1 - t);
      for (const p of left) { if (p.ln === 'df' || p.stam < .3 || is(p, 'stay')) continue; const px = p.x * s, d = hyp(p.x - c.x, p.z - c.z); if (line - px > 13 || px > line + .3 || d > 36 || d < 6) continue;
        for (const dz of [-11, -6, 0, 6, 11]) { const x = Math.min(line + 11, 49), z = clamp(p.z + dz, -29, 29); let v = Math.min(9, this.near(x * s, z, back)[1]) * .3 + clamp(this.lane(c.x, c.z, x * s, z, back), -1, 2) * .7 + (p.ln === 'fw' ? .7 : 0) + (is(p, 'up') ? 1.2 : 0) + p.pace + (p.pos - .75) - Math.abs(z) * .02 - Math.abs(dz) * .03; if (v > wv) { wv = v; w = p; to = [x * s, z]; gap = dz; } } }
      const start = (p, k, x, z, d) => { p.run = d; p.runTo = [x, z]; p.runK = k; p.slack = gauss() * (1.25 - p.pos) * 1.1; put(p, x * s, z, 1, k === 'back' ? 'drop' : k === 'decoy' ? 'decoy' : 'run'); p.tx = x; p.tz = z; };
      if (w) {
        w.call = 1.4; const px = w.x * s, pz = w.z; start(w, Math.abs(gap) > 5 ? 'diagonal' : 'forward', to[0], to[1], rnd(1.7, 2.5)); T.runT = rnd(R.every[0], R.every[1]) * D * K.runs * (fast ? K.counter ? .35 : .7 : 1);
        if (Math.random() < R.decoy) { let d = null, dv = 18; for (const p of left) { if (p.ln === 'df' || p.stam < .35 || is(p, 'stay') || is(p, 'wide')) continue; const x = p.x * s, v = Math.abs(x - px) + Math.abs(p.z - pz) * .5; if (line - x < 16 && x < line && v < dv) { dv = v; d = p; } } if (d) { const k = Math.sign(d.z - to[1]) || 1; start(d, 'decoy', Math.min(line + 5, 48) * s, clamp(d.z + k * 9, -30, 30), rnd(1.4, 2)); } }
      } else T.runT = .4;
    }
    /* النزول للاستلام: مهاجم مراقَب عن قرب يترك الخط ويطلبها بين الخطوط، فيجر مدافعه أو يستدير حراً */
    if (own && own.team === t && lx < line - 15 && !fast && Math.random() < R.drop * (K.hold > 0 ? 1.8 : 1)) for (const p of left) { if (p.ln !== 'fw' || wide(p) || this.near(p.x, p.z, foes)[1] > 2.6) continue; p.run = rnd(1.2, 1.7); p.runK = 'back'; p.runTo = [clamp(Math.max(lx + 9, p.x * s - 9), -45, line - 3) * s, clamp(p.z * .5 + c.z * .5, -26, 26)]; p.call = 1; plan.push(p); left.delete(p); p.role = 'drop'; p.roleT = this.t; p.tx = p.runTo[0]; p.tz = p.runTo[1]; p.tv = .95; break; }
    if (gone) { let w = null, wd = 26; for (const p of left) { if (p.ln !== 'mf' || is(p, 'up')) continue; const d = hyp(p.x * s - (lx - 9), p.z - side * 21) + (p.base[0] + .4) * 12 - (p.cov === gone.id ? 5 : 0); if (d < wd) { wd = d; w = p; } } if (w) { w.cov = gone.id; put(w, clamp(lx - 10, -36, 22), side * 20, .9, 'rest'); } } /* الظهير صعد: لاعب وسط يحل مكانه حتى يعود */
    /* 4. مثلثات حول حامل الكرة: أقرب ثلاثة يفتحون زوايا. وإن لم يكن خلفه أحد نزل واحد منهم خياراً خلفياً */
    const nearest = [...left].filter(p => (p.base[0] > -.66 || lx < -18) && (!is(p, 'stay') || lx < 0) && !(is(p, 'wide') && Math.abs(c.z) < 14)).map(p => [hyp(p.x - c.x, p.z - c.z) + (wide(p) && Math.sign(p.base[1]) !== side ? 14 : 0) + (p.ln === 'df' ? 6 : 0) - (p.role === 'sup' || p.role === 'back' ? 4 : 0), p]).filter(q => q[0] < 27).sort((x, y) => x[0] - y[0]).slice(0, nd < CFG.team.support.trap ? 4 : 3);
    let safe = lx < -24; if (!safe) for (const p of all) if (p.x * s < lx - 2 && hyp(p.x - c.x, p.z - c.z) < 17 && this.lane(c.x, c.z, p.x, p.z, foes) > .8) { safe = true; break; }
    nearest.forEach(([, p], i) => {
      const back = !safe && i === nearest.length - 1, pts = [], a0 = back ? Math.atan2(-1, -c.z * .02) : Math.atan2(p.x * s - lx, p.z - c.z); for (let k = 0; k < 12; k++) for (const q of K.keep ? (nd < 3 ? [8, 12] : [10, 15]) : nd < 3 ? [8, 12] : [11, 16]) { const a = k * Math.PI / 6 + .26, X = lx + Math.cos(a) * q, Z = c.z + Math.sin(a) * q, da = Math.abs(angd(Math.PI / 2 - a, a0)); if (Math.abs(Z) > PW - 1.5 || back && X > lx - 1) continue; pts.push([X, Z, da * da * CFG.team.support.turn]); } /* كل الزوايا حوله داخل الملعب، والأقرب إلى زاويته الحالية أفضل */
      const role = back ? 'back' : 'sup', q = this.space(p, pts, c, foes, plan, s, line, role), open = this.near(p.x, p.z, foes)[1]; put(p, q[0], q[1], nd < 3 || fast ? .95 : .8, role); if (own && open > 3.4 && nd < 3.2 && this.lane(c.x, c.z, p.x, p.z, foes) > .8 && Math.random() < .3) p.call = .8;
    });
    /* 5. الباقون: عرض الملعب، وعمق، وحماية خلفية. وإن انطلق الظهير من الخارج دخل الجناح ليفرغ له الخط */
    for (const p of [...left]) {
      const [ax, az] = this.anchor(p, true); let x = ax * s + (is(p, 'up') ? O.up : 0), z = az; if (p.ln === 'mf' && is(p, 'stay')) { put(p, clamp(Math.min(x, lx - 8), -38, 16), z, .75, 'rest'); continue; }
      if (p.ln === 'df') { const u = is(p, 'up') ? O.up : is(p, 'stay') ? -O.up * .6 : 0; x = Math.min(x + Math.min(0, u), lx - 9 + u > -30 ? lx - 9 + u : x); x = clamp(x + K.line * .6, -42, 12 + K.line * .5 + u); if (is(p, 'wide')) z = Math.sign(p.base[1]) * 30.5; if (Math.abs(p.base[1]) < .5) { let o = null, od = 1e9; for (const f of foes) if (f.ln === 'fw') { const d = hyp(f.x - p.x, f.z - p.z); if (d < od) { od = d; o = f; } } if (o && lx > -10) { z = z * .55 + o.z * .45; x = Math.min(x, Math.max(-40, o.x * s - 3)); } } put(p, x, z, .75, 'rest'); continue; }
      let role = 'free'; if (is(p, 'wide')) z = Math.sign(p.base[1]) * 31.5; else if (wide(p)) { const same = Math.sign(p.base[1]) === side; if (same && gone && gone.role === 'over' && p !== c) { z = side * 13; x = Math.min(lx + 11, line - 1); role = 'space'; } else z = Math.sign(p.base[1]) * (same || Math.abs(c.z) < 10 || K.wings ? (K.wings ? 31.5 : 29.5) * Math.min(1, K.width) : 19); }
      const pts = [[x, z, 0], [x + 5, z, .3], [x - 5, z, .3], [x, z + 5, .3], [x, z - 5, .3], [x + 4, z - 4, .4], [x - 4, z + 4, .4]], q = this.space(p, pts, c, foes, plan, s, line, role); put(p, q[0], q[1], fast ? 1 : role === 'space' ? .9 : .8, role);
      if (own && this.hasT > 1 && this.near(p.x, p.z, foes)[1] > 7 && Math.random() < .06) p.call = 1;
    }
  }
});
