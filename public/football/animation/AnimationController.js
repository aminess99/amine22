/* آلة حالات الحركة في المحرك: الحركة الحالية وزمنها وجهتها */
extend(class {
  anim(p, a, side) { p.an = a; p.at = 0; p.mv = 0; if (a === AN.kick) p.side = side || p.foot || 1; if (a !== AN.kick) p.wind = null; if (side) p.side = side; }
  /* وقفات تتبع الموقف: حامل الكرة يحميها بظهره، والحارس يتجمع قبل التسديدة، والحائط يقفز معها */
  stance(h) {
    const b = this.ball, o = b.owner, play = this.state === 'play'; if (this.gdP && this.gdP !== o) { this.gdP.gd = 0; this.gdP = null; }
    if (o && o.i) { const [n, d] = this.near(o.x, o.z, this.act(1 - o.team)), a = n ? angd(Math.atan2(n.x - o.x, n.z - o.z), o.rot) : 0; o.gd = play && d < 1.9 && Math.abs(a) > 1.5 && o.sp < 4 && !o.an ? a > 0 ? 1 : -1 : 0; this.gdP = o; }
    if (this.plP && !(this.plP.pull > this.t && this.plP.sp > 1)) { this.plP.gd = 0; this.plP = null; }
    for (const t of [0, 1]) { const g = this.gkOf(t); if (!g) continue; g.setT = Math.max(0, (g.setT || 0) - h); if (play && o && o.team !== t && o.wind && o.an === AN.kick && shotMv(o.mv) && hyp(o.x - g.x, o.z - g.z) < 32) g.setT = .25; }
    if (play && this.st < 1.5) { if (b.isShot === b.kick) for (const p of this.pl) if (p.wl && (p.wl -= h * 9) <= 0) { p.wl = 0; if (!p.an && !(p.stun > 0)) { this.anim(p, AN.hop); p.mv = 1; } } } else if (play) for (const p of this.pl) p.wl = 0;
  }
  /* رد فعل يظهر والكرة ميتة: 1 يداه على رأسه، 2 يحتج، 3 يصفق، 4 يداه على خصره، 5 يلتقط أنفاسه، 6 يوجّه، 7 يعتذر، 8 يشد جوربه */
  react(p, mv) { if (!p || p.off || p.an || !p.i || p.stun > 0) return; this.anim(p, AN.sad); p.mv = mv; }
  /* سقوط: من يركض يتعثر ويتدحرج، ومن يُضرب من أمامه يسقط على ظهره */
  drop(p, by) { this.anim(p, AN.fall); const f = by ? Math.sin(p.rot) * (by.x - p.x) + Math.cos(p.rot) * (by.z - p.z) : 0; p.side = Math.random() < .5 ? 1 : -1; p.mv = p.sp > 3.2 ? 1 : f > .25 ? 2 : 0;
    /* كيف ينهض؟ متعب أو متألم: ببطء. والكرة قريبة وهو متوازن: يدفع بيديه ويقفز على قدميه */
    const R = CFG.duel.rise, b = this.ball; if (p.mv !== 1 && (p.hurt || p.stam < R.slow) || p.mv === 1 && p.stam < R.slow * .8) p.mv = 4; else if (hyp(b.x - p.x, b.z - p.z) < R.near && Math.random() < R.quick * (.4 + p.bal * .8) * (p.mv === 1 ? .6 : 1)) p.mv = 3; }
  /* كم يبقى خارج اللعب بعد السقوط: من نهض بسرعة يعود أسرع */
  downed(p, s) { p.stun = p.mv === 3 ? Math.min(s, CFG.duel.rise.stun) : p.mv === 4 ? Math.max(s, FALLEN[4] - .2) : s; }
});
