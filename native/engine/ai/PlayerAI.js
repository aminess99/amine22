/* سلوك لاعب لا يملك الكرة: ينفذ دوره بحركة طبيعية */
extend(class {
  aiOff(p, h) {
    const b = this.ball, T = p.team, s = this.dir[T], ch = this.chase ? this.chase[T] : [], own = b.owner, top = this.top(p);
    const attacking = own ? own.team === T : b.lastTeam === T && b.kind !== 'loose';
    if (!own) {
      const late = b.kind === 'pass' && b.lastTeam !== T && this.blind(p); if (!late && (b.target === p || ch[0] === p && !(attacking && b.target && b.target.team === T) || ch[0] === p && b.t0 > 1.6)) {
        /* لا أمل في السباق ولا أحد يغطي: يقف بين الكرة والمرمى بدل أن يركض خلفها */
        /* يفهم الكرة قبل وصولها: إن كانت ستصل إلى قدمه بدأ خطوته في اتجاه لعبه التالي، بدل أن يركض نحوها ثم يستدير */
        if (this.thru() && b.thR === p) { this.chaseThru(p, top); return; } const R = CFG.player.reaction; if (b.target === p && b.y < 1 && !p.an) { const dx = b.x - p.x, dz = b.z - p.z, v2 = b.vx * b.vx + b.vz * b.vz, t = -(dx * b.vx + dz * b.vz) / (v2 || 1); /* خصم قربه: يقطع الطريق إلى الكرة بخطوات سريعة ويسبقه إليها، بدل أن ينتظرها أو يخطو بعيداً عنها */ const sx = dx + b.vx * t, sz = dz + b.vz * t; if (v2 > 9 && t > R.last && hyp(sx, sz) < R.side && this.pressure(p) < R.shy) { const w = Math.sqrt(v2) || 1, g = R.pull / Math.max(t, .25); this.setv(p, -b.vx / w * R.come + sx * g, -b.vz / w * R.come + sz * g, Math.min(top, R.come)); p.look = true; return; } if (v2 > 9 && t > 0 && t < R.turn && hyp(dx + b.vx * t, dz + b.vz * t) < R.near) { const near = this.pressure(p); const a = this.nextWay(p, false, near); this.setv(p, Math.sin(a), Math.cos(a), R.step * (near < 2.5 ? 1.3 : 1)); return; } }
        const q = p.mp || b, o = this.chase[1 - T][0]; p.look = false; if (b.target !== p && p.win < CFG.team.chase.giveUp && o && o.mp && b.isShot !== b.kick && q.x * s < 30) { const g = -PL * s, l = hyp(g - o.mp.x, o.mp.z) || 1; p.look = true; this.go(p, o.mp.x + (g - o.mp.x) / l * 2.6, o.mp.z - o.mp.z / l * 2.6, top, .2); return; }
        this.hunt(p, q, top); return; }
      /* كرة ردّها الحارس: المدافع الثاني يندفع إليها أيضاً من جهة المرمى، ولا يقف يتفرج */
      if (ch[1] === p && p.mp && b.kind === 'loose' && this.t - (b.reb ?? -9) < CFG.keeper.block.rush && this.t - (b.reb ?? -9) > .16 && p.mp.x * s < -PL + 24 && p.mp.t < 2.4) { p.look = false; const g = -PL * s, l = hyp(g - p.mp.x, p.mp.z) || 1; this.go(p, p.mp.x + (g - p.mp.x) / l * .9, p.mp.z - p.mp.z / l * .9, top, .1); return; }
      if (this.thru() && b.lastTeam !== T && p.ln === 'df' && this.coverThru(p, top, ch[1] === p)) return; if (this.stepIn(p)) return;
    } else if (own.team !== T) {
      const userT = this.hum(T), ctl = this.U[T].ctl, press = ch[0] === p || ch[1] === p && ch[0] === ctl;
      if (press && !(own.an === AN.hold)) { if (p === ch[0] && p.sx !== undefined && !userT && hyp(own.x - p.x, own.z - p.z) > 7) { p.look = false; this.go(p, p.sx + own.vx * .4, p.sz + own.vz * .4, top, .2); return; } /* من بعيد: يقترب من زاوية الظل */
        const KP = this.plan(T), delay = this.tm[T].mode === 'delay' && !this.inBox(own, T), gx = -PL * s, d = hyp(gx - own.x, own.z) || 1, dd = hyp(own.x - p.x, own.z - p.z);
        const far = userT && (this.U[T].help === 0 || !ctl || hyp(ctl.x - b.x, ctl.z - b.z) > 9 || this.inBox(own, T)), cv = ch[1] && hyp(ch[1].x - own.x, ch[1].z - own.z) < 7, tr = this.tm[T].trig, K = (userT ? 1 : this.D.think) * clamp(1 - KP.press * .45, .5, 1.7) * (1.35 - p.agg * .5), hold = KP.press < -.6 && b.x * s > 6 && !this.inBox(own, T) ? 5 : 0;
        p.duel = (p.duel || 0) - h; if (p.duel < -(tr ? .3 : cv ? .8 : 1.5) * K - (p.wait || 0)) { p.duel = tr ? rnd(.8, 1.3) : rnd(.5, .9); p.wait = rnd(0, .4) * K; }
        const jock = Math.min(2.4, this.D.press), P = CFG.team.press, soft = !tr && !this.inBox(own, T) && own.x * s > -25 && this.t - (own.got || 0) < P.settle && this.hasT > P.counter; let gap = userT ? (this.U[T].inp.double ? 0 : far ? (p.duel > 0 ? 0 : 1.7) : 4.2) : (dd > jock + 1.4 ? jock : p.duel > 0 ? 0 : Math.max(1.1, jock * .75)) + (delay ? 1.6 : 0) + (userT && this.inp.double ? 0 : hold);
        p.look = dd < 7; if (!userT && dd < 2.4 && dd > 1.2 && own.sp > 5 && !delay && Math.random() < h * .3 * p.agg * this.D.tack && !this.inBox(own, T)) this.slide(p);
        /* حامل واقف يحمي الكرة بظهره: لا يدفعه من الخلف، بل يلتف حوله إلى جهة الكرة ويمد قدمه */
        if (!userT && !delay && this.hum(own.team) && own.sp < 1.6 && dd < 3 && this.t - (own.shAt || 0) < .2 && this.t - (own.sh0 || 0) > .7) { const ox = b.x - own.x, oz = b.z - own.z, l = hyp(ox, oz) || 1, sd = (p.x - own.x) * oz - (p.z - own.z) * ox > 0 ? 1 : -1, wr = (p.x - own.x) * ox + (p.z - own.z) * oz < 0 ? 1.05 : .3; this.go(p, b.x + oz / l * sd * wr, b.z - ox / l * sd * wr, top * .62, .05); return; }
        /* حامل مسرع نحو مرمانا: يبدأ التراجع معه قبل أن يصل، بحسب قراءته للعب. من يندفع إليه يفوته */
        const N = CFG.duel.contain, on = own.sp > N.sprint && dd > 1 && ((gx - own.x) * own.vx - own.z * own.vz) / d > N.sprint * .7 && (p.x * s < own.x * s), lead = on ? clamp(dd / N.per * (userT || this.human < 0 ? 1 : this.D.read), N.min, N.max) : N.min; if (on && !userT) gap = Math.max(gap, p.duel > 0 ? N.gap * .5 : N.gap);
        this.go(p, own.x + own.vx * lead + (gx - own.x) / d * gap, own.z + own.vz * lead - own.z / d * gap, soft && dd > 3 ? top * P.calm : top, .1); return;
      }
    } else p.look = false;
    const run = (p.role === 'run' || p.role === 'decoy' || p.role === 'drop') && p.run > 0, stick = p.role === 'mark' && p.mark != null && this.order(p) === 'man', q = Math.min(1, h * (run || stick ? 20 : p.role === 'mark' || p.role === 'cover' || p.role === 'box' || p.role === 'lane' || p.role === 'sup' || p.role === 'back' ? 7 : p.ln === 'df' ? 5 : 3)); p.qx = p.qx === undefined ? p.tx : p.qx + (p.tx - p.qx) * q; p.qz = p.qz === undefined ? p.tz : p.qz + (p.tz - p.qz) * q;
    /* مراقَب عن قرب: خطوتان نحو الكرة تجرّان مدافعه، ثم ينطلق خلفه */
    if (run && p.fake > 0 && own) { p.fake -= h; const F = CFG.team.runs.fake; p.look = false; this.setv(p, own.x - p.x, own.z - p.z, F.v); return; }
    let x = p.qx, z = p.qz;
    if (run && own && own.team === T) { /* رفع قدمه للبينية: ينطلق الآن، بشرط ألا يسبق الخط لحظة خروج الكرة */ const go = own.wind && own.kd === 4, lim = this.offLine(T) - (go ? .05 : .35) + (go ? 0 : p.slack || 0); /* توقيت الجري بشري: قد يسبق الخط قليلاً */ if (go ? (p.x + p.vx * own.wind.t) * s > lim : !own.wind && x * s > lim) { x = lim * s; /* ينتظر وهو يجري بمحاذاة الخط، لا واقفاً */ if (Math.abs(p.x - x) < 2.5 && p.runK !== 'back' && Math.abs(z - p.z) < 3) z = clamp(p.z + (Math.sign(z - p.z) || 1) * 4, -30, 30); } }
    if (stick) { const o = this.pl[p.mark]; x += o.vx * .3; z += o.vz * .3; } /* رقابة لصيقة: يتحرك معه لا خلفه */
    p.look = own && own.team !== T || !own && !attacking;
    /* لا يزاحم حامل الكرة ولا من يجري إليها: يبقى على مسافة تفتح التمرير، والمدافع الزائد يحمي المساحة */
    const F = CFG.team.crowd, c = own || (ch[0] && ch[0] !== p ? ch[0] : null); if (c && c !== p && p.role !== 'cover' && p.role !== 'over' && p.role !== 'under' && !run && !(b.target === p)) { const R = own && own.team !== T ? p.role === 'mark' ? 0 : F.def : F.att, ex = x - c.x, ez = z - c.z, e = hyp(ex, ez); if (e < R) { const g = e > .3 ? [ex / e, ez / e] : hyp(p.x - c.x, p.z - c.z) > .3 ? [(p.x - c.x) / hyp(p.x - c.x, p.z - c.z), (p.z - c.z) / hyp(p.x - c.x, p.z - c.z)] : [-s, 0]; x = clamp(c.x + g[0] * R, -PL + 1, PL - 1); z = clamp(c.z + g[1] * R, -PW + 1, PW - 1); } }
    const d = hyp(x - p.x, z - p.z); const sup = p.role === 'sup' || p.role === 'back', E = CFG.team.effort; if (p.rest ? d < (sup ? CFG.team.support.wake : E.wake) : d < (sup ? .5 : .7)) { p.rest = true; p.ws = 0; return; } p.rest = false;
    if (c && c !== p && c.team === T && hyp(p.x - c.x, p.z - c.z) < F.leave) { this.setv(p, x - p.x, z - p.z, Math.min(top * .92, 2 + d * 1.6)); return; } /* قريب جداً من زميله: يبتعد بسرعة ويفتح له التمرير */
    let v = Math.min(top * (run || stick ? 1 : p.tv), 1 + d * (run || stick ? 3 : p.tv > .9 ? 1.5 : p.ln === 'df' ? 1.9 : sup ? CFG.team.support.pace : .85));
    /* الكرة تجاوزته نحو مرماه: يعود خلفها بأقصى سرعته. وما لم يكن مستعجلاً يمشي أو يهرول، ويسرع كلما ابتعد عن مكانه أو اقتربت الكرة. مقيس من مباريات حقيقية: اللاعب يمشي نصف الوقت */
    if (own && own.team !== T && p.ln !== 'fw' && (p.x - b.x) * s > 1 && (x - p.x) * s < -1.5 && b.x * s < E.back) v = Math.max(v, Math.min(top, 1 + d * 2));
    else if (!run && !stick && p.tv < .95) v = Math.min(v, clamp(E.walk + (d - E.free) * E.k, E.walk, E.run) + (1 - clamp((hyp(p.x - b.x, p.z - b.z) - E.near) / (E.far - E.near), 0, 1)) * E.plus);
    this.setv(p, x - p.x, z - p.z, v);
  }
});
