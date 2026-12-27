/* الذكاء الجماعي والفردي: الأدوار والضغط والتغطية وطلب الكرة */
extend(class {
  anchor(p, attacking) {
    const s = this.dir[p.team], b = this.ball, bl = b.x * s, [bx, bz] = p.base;
    let lx, z;
    if (attacking) { lx = bx * 27 + bl * .62 + 9; z = bz * 28 + b.z * .12; if (p.ln === 'df') lx = Math.min(lx, 14); }
    else { lx = bx * 23 + bl * .58 - 9; z = bz * 21 + b.z * .36; if (p.ln === 'fw') lx = Math.max(lx, bl - 14); }
    return [clamp(lx, -47, 46) * s, clamp(z, -32, 32)];
  }
  think(h) {
    const b = this.ball; this.tick -= h; if (this.tick > 0) return; this.tick = .1;
    if (!b.owner) { this.path = this.predict(); this.pathAge = 0; }
    this.chase = [0, 1].map(t => {
      let best = null, bt = 1e9, sec = null, s2 = 1e9;
      for (const p of this.act(t)) {
        if (p.stun > 0 || !p.i && (b.owner || !this.inBox(b, t))) continue; let v;
        if (b.owner) { const s = this.dir[t]; const d = hyp(p.x - b.x, p.z - b.z); v = d / 7 + (p.x * s > b.x * s + .5 ? .5 : 0) + (p.ln === 'df' && d > 9 ? .4 : 0) - (this.last && this.last[t] === p ? .25 : 0); } else { p.mp = this.meet(p); v = p.mp.t; if (b.target === p) v -= 1.5; else if (b.kind === 'pass' && b.lastTeam !== t && (b.t0 || 0) < (this.hum(t) || this.human < 0 ? .22 : this.D.react * 1.1)) v += 1.4; }
        if (v < bt) { s2 = bt; sec = best; bt = v; best = p; } else if (v < s2) { s2 = v; sec = p; }
      } return [best, sec];
    }); this.last = [this.chase[0][0], this.chase[1][0]];
    /* من يملك الكرة؟ ومنذ متى؟ */
    const has = b.owner ? b.owner.team : b.kind === 'loose' && this.chase[0][0] && this.chase[1][0] ? ((this.chase[0][0].mp?.t ?? 9) + (this.has === 0 ? -.35 : 0) < (this.chase[1][0].mp?.t ?? 9) + (this.has === 1 ? -.35 : 0) ? 0 : 1) : b.lastTeam;
    if (has !== this.has && !b.owner && this.has >= 0 && (this.flip = (this.flip || 0) + 1) < 3) { /* كرة مشتركة: لا يتسرع أحد */ } else if (has !== this.has) { this.flip = 0; this.has = has; this.hasT = 0; for (const p of this.pl) { p.run = 0; p.runTo = null; p.call = 0; p.mark = null; } } else { this.flip = 0; this.hasT += .1; }
    this.turn = 1 - (this.turn || 0); for (const t of [0, 1]) if (t === this.turn || this.hasT < .15 || this.st < .15) this.brain(t);
    if (this.human >= 0) {
      for (const t of [0, 1]) { if (!this.hum(t)) continue; const u = this.U[t]; u.ctlT += .1;
      if (b.owner && b.owner.team === t) { if (u.ctl !== b.owner) this.take(t, b.owner); }
      else if (!u.ctl || u.ctl.off || !u.ctl.i || b.target !== u.ctl) {
        /* تبديل تلقائي حسب مكان الكرة ومستوى المساعدة. لا ينتزع منك لاعباً تضغط به، واليدوي لا يبدّل في الدفاع أبداً */
        const c = u.ctl, A = AST(u.asw === 'on' ? 0 : u.asw === 'half' ? 1 : u.asw === 'off' ? 2 : u.help), dead = !c || c.off || !c.i, ours = !b.owner && b.lastTeam === t, wait = A.auto || (ours ? 1.1 : 0), busy = !dead && b.owner && (u.inp.press || u.inp.jock || c.tk) && hyp(c.x - b.x, c.z - b.z) < 9;
        if (dead || wait && u.ctlT > wait && !busy) { const n = b.owner ? this.nextCtl(t, false) : this.chase[t][0]; if (n && n.i && n !== c && (dead || hyp(c.x - b.x, c.z - b.z) > hyp(n.x - b.x, n.z - b.z) + (b.owner ? 5.5 * (A.gap || 2.5) / 2 : 2.5))) this.take(t, n); }
      } }
    }
  }
  /* ---------- عقل الفريق ----------
     يوزع الأدوار خمس مرات في الثانية: مهاجمون يطلبون الكرة ويهربون خلف الدفاع ويفتحون زوايا التمرير،
     ومدافعون يضغطون ويغطون ويراقبون ويتحركون كخط واحد. */
  brain(t) {
    const b = this.ball, s = this.dir[t], own = b.owner, c = own || (b.target && !b.target.off ? b.target : b), all = this.act(t).filter(p => p.i && p !== c), foes = this.act(1 - t);
    if (this.has === t) this.attack(t, s, c, all, foes); else this.defend(t, s, c, all, foes);
  }
  put(p, x, z, v, role) { p.tx = clamp(x, -PL + 2, PL - 1.5) * this.dir[p.team]; p.tz = clamp(z, -PW + 1.2, PW - 1.2); p.tv = v; p.role = role; }
  /* أفضل بقعة قريبة: بعيدة عن الخصوم، وخط التمرير إليها مفتوح، ولا يزاحم زميلاً */
  space(p, pts, c, foes, plan, s, line, near) {
    let best = null, bv = -99; const cur = [p.tx * s, p.tz];
    for (const q of p.role === near ? pts.concat([cur]) : pts) {
      const lx = Math.min(q[0], line - .6), z = clamp(q[1], -PW + 1.5, PW - 1.5), x = lx * s, d = hyp(x - c.x, z - c.z); let v = Math.min(7, this.near(x, z, foes)[1]) * .5 + clamp(this.lane(c.x, c.z, x, z, foes), -1, 2.6) * .9 - (q[2] || 0) - hyp(x - p.x, z - p.z) * .07 + lx * .012;
      for (const m of plan) { const e = hyp(m.tx - x, m.tz - z); if (e < 10) v -= (10 - e) * .42; } if (d < 6) v -= (6 - d) * .6; if (q === cur) v += .75; if (v > bv) { bv = v; best = [lx, z]; }
    } return best;
  }
  attack(t, s, c, all, foes) {
    const K = this.plan(t), T = this.tm[t], b = this.ball, own = b.owner, lx = c.x * s, line = this.offLine(t), side = Math.sign(c.z) || 1, plan = [], left = new Set(all), nd = this.near(c.x, c.z, foes)[1], D = this.human < 0 || this.hum(t) ? 1 : this.D.think;
    const put = (p, x, z, v, role) => { this.put(p, x, z, v, role); plan.push(p); left.delete(p); }; T.runT -= .2;
    /* 1. ملء منطقة الجزاء عند العرضيات: القائم القريب، البعيد، نقطة الجزاء، وقوس المنطقة للكرة المرتدة */
    if (lx > 24 && Math.abs(c.z) > 9) {
      const cut = lx > 45, spots = [[46.5, side * 3.4], [45.5, -side * 5.2], [41, side * .4], [34.5, -side * 5]].map(([x, z]) => [Math.min(cut ? Math.min(x, lx - 1.2) : x, line - .5), z]);
      const pool = all.filter(p => p.ln !== 'df' && !(Math.abs(p.base[1]) > .6 && Math.sign(p.base[1]) === side));
      for (const q of spots) { let w = null, wd = 34; for (const p of pool) if (left.has(p)) { const d = hyp(q[0] * s - p.x, q[1] - p.z) - (p.role === 'box' ? 3 : 0) - (p.ln === 'fw' ? 6 : 0); if (d < wd) { wd = d; w = p; } } if (w) { put(w, q[0], q[1] + Math.sin(this.t * 1.7 + w.id) * 1.3, 1, 'box'); if (this.near(w.x, w.z, foes)[1] > 2.4 && Math.random() < .12) w.call = .9; } }
    }
    /* 2. الظهير ينطلق خارج زميله على الخط */
    const fb = all.find(p => p.ln === 'df' && Math.abs(p.base[1]) > .6 && Math.sign(p.base[1]) === side);
    if (fb && left.has(fb) && lx > -6 && lx < 43 && Math.abs(c.z) > (K.wings ? 7 : 12) && (c.ln !== 'df' || K.wings) && this.hasT > (K.wings ? .6 : 1.2) && fb.stam > .35) { const inside = Math.abs(c.z) > 27; put(fb, Math.min(lx + 9, line - .5), inside ? side * 19 : side * 31, 1, 'over'); if (fb.x * s > lx - 1 && this.near(fb.x, fb.z, foes)[1] > 4 && Math.random() < .25) fb.call = 1; }
    /* 3. الهروب خلف الدفاع: يختار الثغرة الأوسع ويبقى على خط التسلل حتى تُلعب الكرة */
    for (const p of all) if (left.has(p) && p.run > 0 && p.runTo) { p.role = 'run'; plan.push(p); left.delete(p); p.tx = p.runTo[0]; p.tz = p.runTo[1]; }
    const ready = own && own.team === t && (nd > 2.4 || Math.cos(angd(own.rot, s > 0 ? Math.PI / 2 : -Math.PI / 2)) > .3 && nd > 1.5);
    if (ready && line < 42 && lx > -20 && T.runT <= 0 && !own.wind) {
      let w = null, wv = 1.1, to = null;
      for (const p of left) { if (p.ln === 'df' || p.stam < .3) continue; const px = p.x * s, d = hyp(p.x - c.x, p.z - c.z); if (line - px > 13 || px > line + .3 || d > 36 || d < 6) continue;
        for (const dz of [-11, -6, 0, 6, 11]) { const x = Math.min(line + 11, 49), z = clamp(p.z + dz, -29, 29); let v = Math.min(9, this.near(x * s, z, foes.slice(1))[1]) * .3 + clamp(this.lane(c.x, c.z, x * s, z, foes.slice(1)), -1, 2) * .7 + (p.ln === 'fw' ? .7 : 0) + p.pace - Math.abs(z) * .02 - Math.abs(dz) * .03; if (v > wv) { wv = v; w = p; to = [x * s, z]; } } }
      if (w) { w.run = rnd(1.7, 2.5); w.runTo = to; w.call = 1.4; put(w, to[0] * s, to[1], 1, 'run'); w.tx = to[0]; T.runT = rnd(1.5, 2.8) * D * K.runs; }
    }
    /* 4. مثلثات حول حامل الكرة: أقرب ثلاثة يفتحون زوايا */
    const wide = p => Math.abs(p.base[1]) > .6 && p.ln !== 'df', nearest = [...left].filter(p => p.base[0] > -.66 || lx < -18).map(p => [hyp(p.x - c.x, p.z - c.z) + (wide(p) && Math.sign(p.base[1]) !== side ? 14 : 0) + (p.ln === 'df' ? 6 : 0) - (p.role === 'sup' ? 4 : 0), p]).filter(q => q[0] < 27).sort((x, y) => x[0] - y[0]).slice(0, 3);
    for (const [, p] of nearest) {
      const pts = [], a0 = Math.atan2(p.x * s - lx, p.z - c.z); for (const da of [-.7, -.35, 0, .35, .7]) for (const R of K.keep ? (nd < 3 ? [8, 12] : [10, 15]) : nd < 3 ? [10, 14] : [13, 18]) { const a = a0 + da; pts.push([lx + Math.sin(a) * R, c.z + Math.cos(a) * R, Math.abs(da) * .3]); }
      const q = this.space(p, pts, c, foes, plan, s, line, 'sup'), open = this.near(p.x, p.z, foes)[1]; put(p, q[0], q[1], nd < 3 ? .95 : .8, 'sup'); if (own && open > 3.4 && nd < 3.2 && this.lane(c.x, c.z, p.x, p.z, foes) > .8 && Math.random() < .3) p.call = .8;
    }
    /* 5. الباقون: عرض الملعب، وعمق، وحماية خلفية */
    for (const p of [...left]) {
      const [ax, az] = this.anchor(p, true); let x = ax * s, z = az;
      if (p.ln === 'df') { x = Math.min(x, lx - 9 > -30 ? lx - 9 : x); x = clamp(x + K.line * .6, -42, 12 + K.line * .5); if (Math.abs(p.base[1]) < .5) { const [o] = this.near(p.x, p.z, foes.slice(1).filter(o => o.ln === 'fw')); if (o && lx > -10) { z = z * .55 + o.z * .45; x = Math.min(x, Math.max(-40, o.x * s - 3)); } } put(p, x, z, .75, 'rest'); continue; }
      if (wide(p)) z = Math.sign(p.base[1]) * (Math.sign(p.base[1]) === side || Math.abs(c.z) < 10 || K.wings ? K.wings ? 31.5 : 29.5 : 19);
      const pts = [[x, z, 0], [x + 5, z, .3], [x - 5, z, .3], [x, z + 5, .3], [x, z - 5, .3], [x + 4, z - 4, .4], [x - 4, z + 4, .4]], q = this.space(p, pts, c, foes, plan, s, line, 'free'); put(p, q[0], q[1], .8, 'free');
      if (own && this.hasT > 1 && this.near(p.x, p.z, foes)[1] > 7 && Math.random() < .06) p.call = 1;
    }
  }
  defend(t, s, c, all, foes) {
    const K = this.plan(t), T = this.tm[t], b = this.ball, own = b.owner, lx = c.x * s, gx = -PL * s, ch = this.chase[t], pr = ch[0], cov = ch[1], left = new Set(all), loose = this.human < 0 || this.hum(t) ? 1 : this.D.loose, D = this.human < 0 || this.hum(t) ? 1 : this.D.think;
    const nd = own ? this.near(c.x, c.z, all)[1] : 5, facing = own ? Math.cos(angd(own.rot, s > 0 ? -Math.PI / 2 : Math.PI / 2)) > .1 : true, put = (p, x, z, v, role) => { this.put(p, x, z, v, role); left.delete(p); };
    /* خط الدفاع يصعد إذا أدار حامل الكرة ظهره، ويتراجع إذا كان حراً ووجهه للمرمى */
    let L = lx * .55 - 17 + (own && !facing ? 3 : 0) - (own && facing && nd > 4.5 ? 3.5 : 0); L = clamp(Math.min(L + K.line, lx - 1.5), -45.5, 7 + K.line); T.L += (L - T.L) * .4; L = T.L;
    const back3 = all.filter(p => p.ln === 'df').length < 4, zone = p => { const [bx, bz] = p.base; if (p.ln === 'df' || back3 && Math.abs(bz) > .8 && lx < -14) return [L + (Math.abs(bz) < .4 ? -.8 : 0), clamp(bz * 20 + c.z * .42, -30, 30)]; if (p.ln === 'mf') return [Math.min(L + 11 + (bx + .25) * 13, Math.max(lx + 5, L + 7)), clamp(bz * 21 + c.z * .45, -30, 30)]; return [Math.max(clamp(bx * 23 + lx * .55 - 8 + K.press * 6, lx - 13, 34), K.counter && p.ln === 'fw' ? 2 : -99), clamp(bz * 21 + c.z * .4, -28, 28)]; };
    const goalDir = o => { const l = hyp(gx - o.x, o.z) || 1; return [(gx - o.x) / l, -o.z / l]; }, ballDir = o => { const l = hyp(b.x - o.x, b.z - o.z) || 1; return [(b.x - o.x) / l, (b.z - o.z) / l]; };
    /* هل يستحق الأمر الضغط؟ على الخط، أو ظهره للمرمى، أو لمسة ثقيلة، أو استلم الآن، أو فقدنا الكرة للتو في ملعبهم */
    const lost = this.hasT < 2 && lx > 2; T.trig = !!own && (Math.abs(c.z) > 26 || !facing || hyp(b.x - c.x, b.z - c.z) > 1.05 || lost || lx < -34 || K.press > 0 && lx > -12);
    if (pr) { const g = goalDir(c); put(pr, (c.x + g[0] * 1.5) * s, c.z + g[1] * 1.5, 1, 'press'); }
    /* المغطي خلف الضاغط من جهة العمق */
    if (cov && left.has(cov) && own) { const g = goalDir(c), k = lx < -34 ? 3 : 5.2; put(cov, (c.x + g[0] * k) * s, c.z + g[1] * k - Math.sign(c.z) * 1.4, .95, 'cover'); }
    /* المراقبة: كل خصم خطير له مدافع واحد */
    const th = foes.filter(o => o.i && o !== c && o.x * s < L + 27).sort((x, y) => x.x * s + Math.abs(x.z) * .25 - (y.x * s + Math.abs(y.z) * .25));
    for (const o of th) {
      const ox = o.x * s; let w = null, wv = 13.5; for (const p of left) { if (p.ln === 'fw' && !lost) continue; const z = zone(p); let v = hyp(z[0] - ox, z[1] - o.z) * .6 + hyp(p.x - o.x, p.z - o.z) * .45; if (p.mark === o.id) v -= 3; if (p.ln === 'mf' && ox < L + 5) v += 3; if (p.ln === 'df' && ox > L + 13) v += 6; if (v < wv) { wv = v; w = p; } }
      if (!w) continue; w.mark = o.id; const g = goalDir(o), q = ballDir(o), box = ox < -33, away = o.vx * s < -5.6, k = (lost ? 1 : box ? 1.1 : 2.7) * loose, m = lost ? 1.4 : .7, z = zone(w); let W = (box || away ? .92 : ox < L + 7 ? .62 : .38) / Math.sqrt(loose); if (lost && hyp(o.x - c.x, o.z - c.z) < 16) W = .95;
      let x = z[0] + ((o.x + g[0] * k + q[0] * m ) * s - z[0]) * W, zz = z[1] + (o.z + g[1] * k + q[1] * m - z[1]) * W; if (w.ln === 'df' && !away && !box) x = Math.max(x, L - 1.2); if (w.ln === 'df' && away) x = Math.min(x, ox - .8); put(w, x, zz, box || away || lost ? .96 : .7 + K.press * .16, 'mark');
    }
    /* البقية يقفون في خطوط التمرير ويغلقون المساحات */
    for (const p of [...left]) {
      p.mark = null; let [x, z] = zone(p); if (p.ln === 'mf' && own) { let g = null, gv = 99; for (const o of th) { const v = o.x * s + Math.abs(o.z) * .3, d = hyp(p.x - o.x, p.z - o.z); if (d < 16 && v < gv) { gv = v; g = o; } } if (g) { const u = .62; x = x * .5 + (c.x + (g.x - c.x) * u) * s * .5; z = z * .5 + (c.z + (g.z - c.z) * u) * .5; x = Math.max(x, L + 3); } }
      put(p, x, z, (p.ln === 'fw' ? .66 : .74) + K.press * (lx > -15 ? .18 : .06), 'zone');
    }
  }
  inBox(o, t) { return o.x * this.dir[t] < -36.5 && Math.abs(o.z) < 19.8; }
  aiOff(p, h) {
    const b = this.ball, T = p.team, s = this.dir[T], ch = this.chase ? this.chase[T] : [], own = b.owner, top = this.top(p);
    const attacking = own ? own.team === T : b.lastTeam === T && b.kind !== 'loose';
    if (!own) {
      const late = b.kind === 'pass' && b.lastTeam !== T && b.t0 < (this.hum(T) || this.human < 0 ? .22 : this.D.react * 1.1); if (!late && (b.target === p || ch[0] === p && !(attacking && b.target && b.target.team === T) || ch[0] === p && b.t0 > 1.6)) { const q = p.mp || b; p.look = false; this.go(p, q.x, q.z, top, .12); return; }
    } else if (own.team !== T) {
      const userT = this.hum(T), ctl = this.U[T].ctl, press = ch[0] === p || ch[1] === p && ch[0] === ctl;
      if (press && !(own.an === AN.hold)) {
        const gx = -PL * s, d = hyp(gx - own.x, own.z) || 1, dd = hyp(own.x - p.x, own.z - p.z);
        const far = userT && (this.U[T].help === 0 || !ctl || hyp(ctl.x - b.x, ctl.z - b.z) > 9 || this.inBox(own, T)), cv = ch[1] && hyp(ch[1].x - own.x, ch[1].z - own.z) < 7, tr = this.tm[T].trig, K = (userT ? 1 : this.D.think) * [1.5, 1, .6][this.tac[T].press], hold = !this.tac[T].press && b.x * s > 6 && !this.inBox(own, T) ? 5 : 0;
        p.duel = (p.duel || 0) - h; if (p.duel < -(tr ? .3 : cv ? .8 : 1.5) * K - (p.wait || 0)) { p.duel = tr ? rnd(.8, 1.3) : rnd(.5, .9); p.wait = rnd(0, .4) * K; }
        const jock = Math.min(2.4, this.D.press), gap = userT ? (this.U[T].inp.double ? 0 : far ? (p.duel > 0 ? 0 : 1.7) : 4.2) : (dd > jock + 1.4 ? jock : p.duel > 0 ? 0 : Math.max(1.1, jock * .75)) + (userT && this.inp.double ? 0 : hold);
        p.look = dd < 7; if (!userT && dd < 2.4 && dd > 1.2 && own.sp > 5 && Math.random() < h * .22 * this.D.tack && !this.inBox(own, T)) this.slide(p);
        const lead = .16; this.go(p, own.x + own.vx * lead + (gx - own.x) / d * gap, own.z + own.vz * lead - own.z / d * gap, top, .1); return;
      }
    } else p.look = false;
    const run = p.role === 'run' && p.run > 0, q = Math.min(1, h * (run ? 20 : p.role === 'mark' || p.role === 'cover' || p.role === 'box' ? 6 : 3)); p.qx = p.qx === undefined ? p.tx : p.qx + (p.tx - p.qx) * q; p.qz = p.qz === undefined ? p.tz : p.qz + (p.tz - p.qz) * q;
    let x = p.qx, z = p.qz;
    if (run && own && own.team === T && !own.wind) { const lim = this.offLine(T) - .35; if (x * s > lim) x = lim * s; }
    p.look = own && own.team !== T || !own && !attacking;
    const d = hyp(x - p.x, z - p.z); if (p.rest ? d < 1.7 : d < .7) { p.rest = true; p.ws = 0; return; } p.rest = false;
    this.setv(p, x - p.x, z - p.z, Math.min(top * (run ? 1 : p.tv), 1 + d * (run ? 3 : p.tv > .9 ? 1.5 : .85)));
  }
  lane(ax, az, bx, bz, foes, t) { let m = 9; const dx = bx - ax, dz = bz - az, L = dx * dx + dz * dz || 1; for (const o of foes) { const u = clamp(((o.x - ax) * dx + (o.z - az) * dz) / L, 0, 1); if (u < .04) continue; const d = hyp(ax + dx * u - o.x, az + dz * u - o.z) - u * Math.sqrt(L) / 15 * 2.6; if (d < m) m = d; } return m; }
  aiBall(p, h) {
    if (p.wind) { this.setv(p, Math.sin(p.dd), Math.cos(p.dd), p.sp); return; }
    const T = p.team, s = this.dir[T], foes = this.act(1 - T), K = this.plan(T), dg = hyp(PL * s - p.x, p.z), [no, nd] = this.near(p.x, p.z, foes), top = this.top(p) * .97; p.think -= h;
    const D = this.human < 0 ? DIFF[2] : this.D;
    if (p.think <= 0) {
      p.think = rnd(.16, .34) * D.think; p.keep = (p.keep || 0) + 1;
      const wide = Math.abs(p.z) > 14, lx = p.x * s;
      if (dg < 28) {
        const ang = Math.atan2(GW, dg) * Math.max(.15, (PL - lx) / dg), clear = this.lane(p.x, p.z, PL * s, p.z * .1, foes.slice(1));
        let q = ang * 4.4 * (clear > .5 ? 1 : .5) + (dg < 13 && (PL - lx) / dg > .45 ? .6 : 0); if (dg > 24) q *= .6;
        if (Math.random() < q) { const gk = foes[0], a = (gk.z > 0 ? -1 : 1) * rnd(.55, 1.08) * (Math.random() < .8 ? 1 : -1); const pw = clamp(rnd(.35, .62) + dg * .009, .3, .88); this.strike(p, 1, Math.atan2(PL * s - p.x, a * 3 - p.z), () => this.shoot(p, pw, a)); return; }
      }
      if (wide && lx > 33 && Math.random() < (K.wings ? .7 : K.keep ? .22 : .4)) { const box = this.act(T).filter(m => m !== p && m.x * s > 36 && Math.abs(m.z) < 12); if (box.length) { /* عرضية: لأكثر زميل تحرراً؛ أرضية للخلف إذا كان عند خط المرمى */
          let m = null, mv = -9, mt = 'lob'; for (const q of box) { const o = this.near(q.x, q.z, foes)[1], low = this.lane(p.x, p.z, q.x, q.z, foes) > .6, v = Math.min(5, o) * .5 + (low ? 1.2 : 0) + (q.call > 0 ? .7 : 0) + rnd(0, .8); if (v > mv) { mv = v; m = q; mt = low && lx > 40 ? 'pass' : 'lob'; } }
          this.strike(p, mt === 'lob' ? 2 : 0, Math.atan2(m.x - p.x, m.z - p.z), () => this.passTo(p, m, mt)); return; } }
      const line = this.offLine(T); let best = null, bv = -9, bt = 'pass';
      for (const m of this.act(T)) {
        if (m === p) continue; const d0 = hyp(m.x - p.x, m.z - p.z); if (d0 < 5 || d0 > 44 || m.x * s > line + .1) continue;
        /* يقيّم أين سيكون زميله عند وصول الكرة، لا أين هو الآن */
        const tt = d0 / 14, fx = clamp(m.x + m.vx * tt, -PL + 1, PL - 1), fz = clamp(m.z + m.vz * tt, -PW + 1, PW - 1), d = hyp(fx - p.x, fz - p.z), open = Math.min(8, this.near(fx, fz, foes)[1]), ln = this.lane(p.x, p.z, fx, fz, foes), pr = fx * s - lx;
        let v = clamp(pr, -16, 24) * K.fwd + (K.wings && Math.abs(fz) > 19 && fx * s > lx - 8 ? .55 : 0) - (K.keep && d > 22 ? .5 : 0) + open * .14 - (ln < .7 ? 2.4 : ln < 1.4 ? .9 : 0) - Math.abs(d - 15) * .02 + rnd(-.3, .3) - (m.i ? 0 : 1.6) + (m.call > 0 ? .4 : 0) + (m === p.gave && pr > 3 ? .35 : 0) - (d < 7 && open < 2.5 ? .8 : 0), t = 'pass';
        if (ln < .7 && d > 20 && open > 5) { v += 1.1; t = 'lob'; }
        if (Math.abs(fz - p.z) > 28 && open > 6 && nd < 5) { v += .5; if (d > 26) t = 'lob'; }
        if (m.run > 0 && m.runTo) { const gl = this.lane(p.x, p.z, m.runTo[0], m.runTo[1], foes.slice(1)); if (gl > (K.keep ? .8 : .3)) { v += (K.counter && this.hasT < 5 ? 1.7 : 1.15) + Math.min(1, gl * .4); t = 'through'; } }
        else if (m.ln !== 'df' && pr > 5 && lx > -8 && line < 42 && this.near(clamp(m.x + 9 * s, -50, 50), m.z, foes.slice(1))[1] > 6 && ln > .6) { v += .45; t = 'through'; }
        if (v > bv) { bv = v; best = m; bt = t; }
      }
      const urge = (nd < 1.6 ? .5 : nd < 3 ? .2 : .07 + p.keep * .02) + (bt === 'through' ? .3 : 0) + (K.keep ? .16 : 0); if (best && Math.random() < urge && (bv > (nd < 1.8 ? -.2 : nd < 3.5 ? .8 : 1.25) - (K.keep ? .55 : 0))) { p.keep = 0; const m = best, k = bt; this.strike(p, k === 'lob' ? 2 : 0, Math.atan2(m.x - p.x, m.z - p.z), () => {
          this.passTo(p, m, k, s * .5, 0); m.gave = p;
          /* مرّر وتحرّك */ if (p.ln !== 'df' && lx > -10 && lx < 36 && p.stam > .4 && Math.random() < .5) { p.run = 1.7; p.runTo = [clamp((lx + 13) * s, -49, 49), clamp(p.z + (m.z > p.z ? -4 : 4), -30, 30)]; p.call = 1; }
        }); return; }
      if (lx < -30 && nd < 2.2 && Math.random() < .35) { const [m] = [this.act(T)[9]]; const q = rnd(-.6, .6); this.strike(p, 2, Math.atan2(s, q), () => this.passTo(p, m || null, 'lob', s, q, 38)); return; }
      let ba = 0, bs = -99; const g = Math.atan2((PL - 3) * s - p.x, (dg < 30 ? 0 : p.z * .7) - p.z);
      for (let k = -4; k <= 4; k++) { const a = g + k * .42, x = p.x + Math.sin(a) * 5, z = p.z + Math.cos(a) * 5; let v = Math.cos(k * .42) * 3.4; v += Math.min(6, this.near(x, z, foes)[1]) * .55 + Math.min(6, this.near(p.x + Math.sin(a) * 10, p.z + Math.cos(a) * 10, foes.slice(1))[1]) * .22; if (Math.abs(z) > PW - 1.5 || Math.abs(x) > PL - 1) v -= 6; v -= Math.abs(angd(a, p.rot)) * .25; if (v > bs) { bs = v; ba = a; } }
      p.dd = ba; if (nd < 2.4 && Math.random() < .09 * (p.dri * 1.4) * (lx > -15 ? 1 : .3)) this.skill(p, Math.sin(ba), Math.cos(ba));
    }
    this.setv(p, Math.sin(p.dd), Math.cos(p.dd), p.boost > 0 ? top * 1.1 : nd > 2.2 || Math.cos(angd(Math.atan2(no.x - p.x, no.z - p.z), p.dd)) < .1 ? top : 6.6);
  }
});
