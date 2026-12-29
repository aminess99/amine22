/* الاستحواذ: جهة واحدة تكتب من يملك الكرة وتقرر حالتها، ويقرأ منها كل نظام آخر.
   owner يتغير هنا فقط: own(p) يعطي الكرة لِلاعب، وfree() يحررها. والحالة po.s تُحسب مرة كل خطوة بعد الفيزياء. */
const POSS = { CONTROL: 'control', LOOSE: 'loose', AIR: 'air', PASS: 'pass', SHOT: 'shot', RECEIVE: 'receive', TACKLE: 'tackle', INTERCEPT: 'intercept' };
extend(class {
  /* how: كيف وصلت إليه؟ receive من زميل، intercept قطعها، tackle افتكها، loose كرة حرة، hold بيدي الحارس */
  own(p, how = 'loose') {
    const b = this.ball, P = this.po, was = P.team; this.shotBy = null; b.owner = p; p.feet = false; b.last = p; b.lastTeam = p.team; b.target = null; b.kind = '';
    if (was !== p.team) { P.team = p.team; P.t = 0; P.seq = 0; P.won = { p, how, at: this.t, x: p.x }; this.turnover(p, how); } else if (how === 'receive') P.seq++;
    P.how = how; P.by = p; P.at = 0;
  }
  free() { this.ball.owner = null; }
  turnover(p, how) { const c = this.count || (this.count = { intercept: [0, 0], tackle: [0, 0], loose: [0, 0], receive: [0, 0], hold: [0, 0] }); if (c[how]) c[how][p.team]++; }
  /* تُستدعى مرة واحدة في آخر كل خطوة */
  possession(h) {
    const b = this.ball, P = this.po, o = b.owner; P.t += h; P.at += h; P.air = b.y > .75; P.free = !o;
    let s; if (o) s = P.at < .35 && P.how !== 'loose' && P.how !== 'hold' ? P.how === 'receive' ? POSS.RECEIVE : P.how === 'tackle' ? POSS.TACKLE : POSS.INTERCEPT : POSS.CONTROL;
    else if (b.isShot === b.kick) s = POSS.SHOT; else if ((b.kind === 'pass' || b.kind === 'lob') && b.target) s = POSS.PASS; else s = P.air ? POSS.AIR : POSS.LOOSE;
    if (s !== P.s) { P.prev = P.s; P.s = s; P.since = 0; } else P.since += h;
    /* يستعد للتسديد؟ وكم الكرة بعيدة عن قدمه؟ ومن أقرب لاعب من كل فريق؟ */
    P.ready = !!(o && o.wind && shotMv(o.mv)); P.gap = o ? hyp(b.x - o.x, b.z - o.z) : 0;
    let d0 = 1e9, d1 = 1e9; for (const p of this.pl) { if (p.off || p === o) continue; const d = (p.x - b.x) * (p.x - b.x) + (p.z - b.z) * (p.z - b.z); if (p.team) { if (d < d1) { d1 = d; P.near[1] = p; } } else if (d < d0) { d0 = d; P.near[0] = p; } } P.dist[0] = Math.sqrt(d0); P.dist[1] = Math.sqrt(d1);
  }
  /* أي فريق في حالة هجوم؟ من معه الكرة، أو من سيصل إليها أولاً إن كانت حرة. كرة مشتركة لا تقلب الفريقين فوراً */
  holder() {
    const b = this.ball, a = this.chase[0][0], c = this.chase[1][0], has = b.owner ? b.owner.team : b.kind === 'loose' && a && c ? ((a.mp?.t ?? 9) + (this.has === 0 ? -.35 : 0) < (c.mp?.t ?? 9) + (this.has === 1 ? -.35 : 0) ? 0 : 1) : b.lastTeam;
    if (has === this.has) { this.flip = 0; this.hasT += .1; return; }
    if (!b.owner && this.has >= 0 && (this.flip = (this.flip || 0) + 1) < 3) return;
    this.flip = 0; this.has = has; this.hasT = 0; for (const p of this.pl) { p.run = 0; p.runTo = null; p.runK = ''; p.call = 0; p.mark = null; }
  }
});
