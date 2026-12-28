/* عقل الفريق: ينظم التحديث، ويوزع الهجوم والدفاع على الأنظمة المختصة */
extend(class {
  /* عشر مرات في الثانية: من يذهب إلى الكرة، ومن يملكها. وخمس مرات لكل فريق بالتناوب: الأدوار والمواقع. فتتوزع الحسابات على الإطارات */
  think(h) {
    const b = this.ball; this.tick -= h; if (this.tick > 0) return; this.tick = .1; if (!b.owner) { this.path = this.predict(); this.pathAge = 0; }
    this.seek(); this.holder(); this.turn = 1 - (this.turn || 0); for (const t of [0, 1]) if (t === this.turn || this.hasT < .15 || this.st < .15) this.brain(t);
    if (this.human >= 0) for (const t of [0, 1]) if (this.hum(t)) this.autoSwitch(t);
  }
  /* ---------- عقل الفريق ----------
     يوزع الأدوار خمس مرات في الثانية: مهاجمون يطلبون الكرة ويهربون خلف الدفاع ويفتحون زوايا التمرير،
     ومدافعون يضغطون ويغطون ويراقبون ويتحركون كخط واحد. */
  brain(t) {
    const b = this.ball, s = this.dir[t], own = b.owner, c = own || (b.target && !b.target.off ? b.target : b), all = this.act(t).filter(p => p.i && p !== c), foes = this.act(1 - t);
    if (this.has === t) this.attack(t, s, c, all, foes); else this.defend(t, s, c, all, foes);
  }
  inBox(o, t) { return o.x * this.dir[t] < -36.5 && Math.abs(o.z) < 19.8; }
});
