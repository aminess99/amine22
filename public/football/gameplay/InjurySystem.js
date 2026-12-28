/* الإصابات: كدمة تزول بعد قليل، أو إصابة تحتاج تبديلاً. p.hurt: 0 سليم، 1 كدمة، 2 مصاب لا يكمل بسرعته */
extend(class {
  injuries() { return this.cfg.injuries !== false && !this.cfg.solo && !this.pens; }
  /* التحام: احتمال الأذى من قوة التدخل، ويزيد مع التعب وضعف التوازن */
  knock(p, base) {
    if (!p.i || p.off || p.hurt === 2 || !this.injuries()) return; const I = CFG.rules.injury, k = base * (1 + (1 - p.fit) * I.tired) * (1.75 - p.bal);
    if (Math.random() < k) this.injure(p, Math.random() < I.serious * (2 - p.fit) || p.hurt ? 2 : 1, 'hit');
  }
  /* شد عضلي: جري أقصى بلياقة منخفضة. يُستدعى كل خطوة محاكاة */
  strain(p, h) {
    if (p.hurt === 1 && (p.hurtT -= h) <= 0) { p.hurt = 0; this.on('healed', p); }
    const I = CFG.rules.injury; if (p.hurt === 2 || !p.i || p.sp < I.sprint || p.fit > I.fit || !this.injuries()) return; if (Math.random() < I.muscle * (I.fit - p.fit) * h / this.cfg.half) this.injure(p, 2, 'muscle');
  }
  injure(p, lvl, why) {
    const I = CFG.rules.injury, t = p.team; p.hurt = lvl; p.hurtT = I.knock; let k = -1;
    if (lvl === 2) { p.dash = 0; p.stun = Math.max(p.stun, I.down); this.lost += I.lost; k = this.replace(t, p); }
    this.on('injury', { team: t, p, lvl, why, slot: p.i, k });
  }
  /* بديل تلقائي من الخط نفسه يدخل عند أول توقف. المدرب أو اللاعب يستطيع تغييره من شاشة التشكيلة */
  replace(t, p) {
    const q = this.queue[t], had = q.find(x => x.slot === p.i); if (had) return had.k; if (this.used[t] + q.length >= SUBS && q.length) q.pop(); if (this.subsLeft(t) < 1) return -1;
    let k = -1, bv = -1; this.bench[t].forEach((b, j) => { if (b.gone || b.ln === 'gk' || q.some(x => x.k === j)) return; const v = b.man.ovr + (b.ln === p.ln ? 100 : 0); if (v > bv) { bv = v; k = j; } });
    return k >= 0 && this.sub(t, p.i, k) ? k : -1;
  }
});
