/* التدريب: تمارين قصيرة تتكرر، ولكل محاولة نتيجة. النوع في cfg.drill:
   freekick ضربة حرة | corner ركنية | pen ركلة جزاء | keep صدّ ركلات الجزاء | duel انفراد بالحارس | dribble مراوغة مدافعين | defend قطع الكرة
   cfg.side: الجهة (0 متنوعة، 1 يسار، 2 وسط، 3 يمين)، cfg.far: البعد (0 متنوع، 1 قريب، 2 متوسط، 3 بعيد). الأرقام في CFG.drill */
extend(class {
  startDrill() {
    this.dr = { kind: this.cfg.drill, team: this.cfg.drill === 'defend' ? 1 : 0, n: 0, ok: 0, run: 0, best: 0, t: 0, lost: 0, res: '', win: false }; this.adv = null; this.dir = [1, -1];
    if (this.dr.kind === 'pen' || this.dr.kind === 'keep') this.pens = { r: [[], []], turn: this.dr.kind === 'keep' ? 1 : 0, n: [0, 0], over: false };
    this.nextDrill();
  }
  /* محاولة جديدة: الكل مرتاح وبلا بطاقات، والكرة في مكان جديد */
  nextDrill() {
    const d = this.dr, k = d.kind; d.t = 0; d.lost = 0; d.res = ''; this.adv = null; this.shotBy = null; this.sp = null; this.late.length = 0; this.has = -1; this.tick = 0; for (const u of this.U) u.buf = null; this.ball.inNet = false;
    for (const p of this.pl) { p.stam = p.fit = p.puff = 1; p.hurt = 0; p.yel = 0; p.sent = false; p.holdT = 0; p.call = 0; this.place(p, p.x, p.z); }
    if (k === 'pen' || k === 'keep') { this.pens.r[this.pens.turn].length = 0; this.nextPen(); return; }
    if (k === 'freekick' || k === 'corner') { const q = k === 'corner' ? this.cornerSpot() : this.freeSpot(); this.pend = { type: k, team: 0, x: q[0], z: q[1], card: null, p: null, quick: false, hurt: false, want: false, slow: false }; this.arrange(); return; }
    this.openDrill(d.team, k === 'duel' ? CFG.drill.duel : CFG.drill.dribble, k !== 'duel');
  }
  /* الجهة كما يراها من يهاجم: اليمين جهة z الموجبة */
  sideOf() { const s = this.cfg.side; return s === 1 ? -1 : s === 2 ? 0 : s === 3 ? 1 : Math.floor(Math.random() * 3) - 1; }
  cornerSpot() { const s = this.cfg.side; return [PL - .3, (s === 1 ? -1 : s === 3 ? 1 : Math.random() < .5 ? -1 : 1) * (PW - .3)]; }
  freeSpot() {
    const F = CFG.drill.free, f = this.cfg.far, D = F.dist[f > 0 ? f - 1 : Math.floor(Math.random() * 3)] + rnd(-1, 1), w = this.sideOf(), z = w ? w * rnd(F.wide[0], F.wide[1]) : rnd(-F.mid, F.mid);
    return [PL - Math.max(F.box, Math.sqrt(Math.max(0, D * D - z * z))), z]; /* خارج منطقة الجزاء دائماً */
  }
  /* لعب مفتوح: المهاجم ومعه الكرة، وأمامه الحارس وحده أو معه مدافعان، والبقية خلفه يلحقون به. A الفريق المهاجم */
  openDrill(A, C, men) {
    const s = this.dir[A], x = rnd(C.x[0], C.x[1]), z = (this.sideOf() * .7 + rnd(-.3, .3)) * C.z, face = Math.atan2(s, 0), mates = this.act(A), foes = this.act(1 - A), P = this.pl[A * 11 + 9]; this.resetBall((x + .7) * s, z);
    for (const p of mates) this.place(p, p.i ? (x - C.mates - (p.i * 5 % 11) * 1.6) * s : -50.5 * s, p.i ? -27 + p.i * 5 : 0, face);
    for (const p of foes) this.place(p, p.i ? (x - C.back - (p.i * 7 % 11) * 1.3) * s : 50.5 * s, p.i ? 27 - p.i * 5 : 0, face);
    if (men) { this.place(foes[2], (x + C.men[0]) * s, z * .8 + rnd(-1, 1), -face); this.place(foes[3], (x + C.men[1]) * s, z * .45 + rnd(-2, 2), -face); }
    this.place(P, x * s, z, face); this.setState('play'); this.own(P, 'receive'); this.ball.lastTeam = A; this.has = A; this.take(0, A ? foes[2] : P); this.on('drill', this.dr.kind);
  }
  /* هل انتهت المحاولة؟ ضاعت الكرة، أو ابتعدت، أو طال الوقت */
  drillStep(h) {
    const d = this.dr, b = this.ball, o = b.owner, C = CFG.drill, s = this.dir[d.team]; d.t += h; d.lost = o && o.team !== d.team ? d.lost + h : 0;
    if (d.lost > C.lost) this.drillEnd(o.i ? 'lost' : 'save'); else if (b.x * s < C.away && d.t > 1) this.drillEnd('lost'); else if (d.t > C.limit) this.drillEnd('time');
  }
  /* توقف اللعب أثناء التمرين: خطأ أو تسلل أو كرة خارج الملعب */
  drillDead(team, info) { const d = this.dr; this.drillEnd(info && info.foul ? team === d.team ? 'foul' : 'lost' : info && info.offside ? 'offside' : 'miss'); }
  /* res: goal هدف، miss خارج المرمى، save أمسكها الحارس، lost قُطعت، foul خطأ على من يهاجم، offside تسلل، time انتهى الوقت */
  drillEnd(res) { if (this.dr.res) return; this.free(); this.adv = null; this.ball.inNet = res === 'goal'; this.drillTally(res); this.setState('drill'); }
  /* في الهجوم ينجح الهدف وحده، وفي الدفاع ينجح كل ما عدا الهدف والخطأ. والخطأ على مهاجمك لا يُحسب: تُعاد المحاولة */
  drillTally(res) {
    const d = this.dr, def = d.kind === 'defend' || d.kind === 'keep', again = res === 'foul' && !def; d.res = res; d.win = def ? res !== 'goal' && res !== 'foul' : res === 'goal';
    if (!again) { d.n++; if (d.win) { d.ok++; d.run++; d.best = Math.max(d.best, d.run); } else d.run = 0; } this.on('drillEnd', { out: res, win: d.win });
  }
  /* بين المحاولتين: الكرة تكمل طريقها واللاعبون يهدؤون */
  drillRest(h) { const T = CFG.drill.after; stepBall(this.ball, h, { bounce() { }, sub: k => this.net(k) }); this.idle(h); if (this.st > T - .28 && !this.cut) { this.cut = true; this.on('cut'); } if (this.st > T) { this.cut = false; this.nextDrill(); } }
});
