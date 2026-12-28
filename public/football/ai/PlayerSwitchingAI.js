/* اختيار اللاعب الذي يتحكم به المستخدم: الزر والتبديل التلقائي */
extend(class {
  switchCtl(manual, t = this.human) {
    if (t < 0) return; const u = this.U[t], best = this.nextCtl(t, manual); if (!best) return;
    if (manual && u.ctl) { u.seen = u.seen.filter(q => this.t - q[1] < 1.6 && this.t >= q[1]).slice(-3); u.seen.push([u.ctl, this.t]); } this.take(t, best);
  }
  /* من الأنسب الآن؟
     الكرة حرة أو ممررة: من يصل إلى مسارها أولاً، أي من يستطيع اعتراض التمريرة.
     مع خصم: أسرع من يصل إلى نقطة أمامه في طريقه إلى مرمانا، وهو أمامه لا خلفه.
     من هو خارج الشاشة (الكاميرا تتبع الكرة) يتأخر في الترتيب، والضغط المتكرر يمر على التالي. */
  nextCtl(t, manual = true) {
    const u = this.U[t], b = this.ball, s = this.dir[t], o = b.owner; let best = null, bv = 1e9, gx = 0, gz = 0; if (o) { const l = hyp(-PL * s - o.x, o.z) || 1; gx = (-PL * s - o.x) / l; gz = -o.z / l; }
    for (const p of this.act(t)) {
      if (!p.i || p === u.ctl && manual || p.stun > .3 || p.an === AN.fall) continue; const db = hyp(p.x - b.x, p.z - b.z); let v;
      if (o) { const d = hyp(p.x - o.x, p.z - o.z), k = Math.min(5, d * .4), ahead = (p.x - o.x) * gx + (p.z - o.z) * gz; v = this.eta(p, o.x + o.vx * .35 + gx * k, o.z + o.vz * .35 + gz * k) * 6 + (ahead < -1 ? 4 + Math.min(4, -ahead * .5) : 0) - p.awr * 1.2; } else v = this.path.length ? this.meet(p).t * 7 : db;
      if (db > 24) v += (db - 24) * .5;
      if (manual) for (const [q, w] of u.seen) if (q === p && this.t - w < 1.6 && this.t >= w) v += 40; if (v < bv) { bv = v; best = p; }
    } return best;
  }
  /* تبديل تلقائي حسب مكان الكرة ومستوى المساعدة. لا ينتزع منك لاعباً تضغط به، واليدوي لا يبدّل في الدفاع أبداً */
  autoSwitch(t) {
    const b = this.ball, u = this.U[t]; u.ctlT += .1; if (b.owner && b.owner.team === t) { if (u.ctl !== b.owner) this.take(t, b.owner); return; }
    const c = u.ctl; if (c && !c.off && c.i && b.target === c) return;
    const A = AST(u.asw === 'on' ? 0 : u.asw === 'half' ? 1 : u.asw === 'off' ? 2 : u.help), dead = !c || c.off || !c.i, ours = !b.owner && b.lastTeam === t, wait = A.auto || (ours ? 1.1 : 0), busy = !dead && b.owner && (u.inp.press || u.inp.jock || c.tk) && hyp(c.x - b.x, c.z - b.z) < 9;
    if (!dead && (!wait || u.ctlT <= wait || busy)) return; const n = b.owner ? this.nextCtl(t, false) : this.chase[t][0];
    if (n && n.i && n !== c && (dead || hyp(c.x - b.x, c.z - b.z) > hyp(n.x - b.x, n.z - b.z) + (b.owner ? 5.5 * (A.gap || 2.5) / 2 : 2.5))) this.take(t, n);
  }
});
