/* المراوغة: حماية الكرة، والمهارات الثماني. لكل مهارة مسار للكرة، ومسافة مناسبة من المدافع، ومستوى تحتاجه، وأثر في الحركة. */
/* win: أفضل مسافة إلى المدافع. req: المهارة اللازمة لتنفيذها بلا خطأ. base: سهولة خداع المدافع بها */
const SKILLS = [
  { k: 'marseille', n: 'دوران مرسيليا', win: [1.1, 2.1], req: .74, base: .15 }, { k: 'stepover', n: 'مقص', win: [1.6, 3], req: .62, base: -.1 }, { k: 'bodyfeint', n: 'تمويه بالجسم', win: [1.5, 2.8], req: .55, base: -.05 }, { k: 'dragback', n: 'سحب للخلف', win: [.9, 2.2], req: .6, base: .1 },
  { k: 'doubletouch', n: 'لمستان', win: [1, 1.9], req: .72, base: .2 }, { k: 'roulette', n: 'روليت جانبي', win: [1, 2.2], req: .78, base: .15 }, { k: 'rainbow', n: 'قوس قزح', win: [1.5, 3], req: .86, base: .35 }, { k: 'feint', n: 'تسديدة وهمية', win: [1.4, 3.6], req: .6, base: .05 },
];
extend(class {
  /* الجسم بين الخصم والكرة، بخطوات صغيرة */
  shield(p, o, d) { const a = Math.atan2(p.x - o.x, p.z - o.z); p.face = p.rot + clamp(angd(a, p.rot), -2.4, 2.4); p.faceT = .12; if (d < 1.9) this.setv(p, Math.sin(a), Math.cos(a), 1.5 + p.str * .8); else p.ws = 0; }
  /* مكان الكرة أثناء المهارة: [أمام اللاعب، إلى جانبه] */
  skillBall(p, k, w) {
    const u = Math.min(1, p.at / SLEN[k]); switch (k) { case 0: case 5: return [.42, 0]; case 2: return [.45, p.side * .4 * w]; case 3: return [.5 - .62 * w, 0]; case 4: return [.42 + .1 * u, p.side * (u < .4 ? -.28 * u / .4 : -.28 + .7 * smooth01((u - .4) / .4) * (1 - smooth01((u - .8) / .2)))]; case 7: return [.5, .1 * p.side]; default: return [.42, -.1]; }
  }
  /* أي مهارة تناسب الموقف؟ rel: الاتجاه المطلوب بالنسبة إلى جسمه */
  pickSkill(p, rel, d, flick) {
    const A = Math.abs(rel), quick = p.sp > 3.6; if (A > 2.1) return 3; if (A > 1.05) return quick && p.dri > .72 ? 5 : d < 2 ? 4 : 2; if (A > .4) return d < 2 && p.dri > .7 ? 4 : 2;
    if (d > 6) return p.sp > 3 ? 1 : 2; if (flick && d > 1.7 && d < 3.4 && p.dri > .8 && p.sp > 3) return 6; if (d < 1.9 && quick && p.dri > .72) return 0; if (p.x * this.dir[p.team] > 28 && d > 1.8 && Math.random() < .35) return 7; if (p.dri > .87 && quick && d < 3 && Math.random() < .07) return 6; return 1;
  }
  /* mod: '' حسب الموقف، f b l r سحبة بالنسبة إلى اتجاه الجري، أو اسم مهارة من القائمة */
  skill(p, x, z, mod = '') {
    if (p.skillCd > 0 || p.an === AN.hold || p.wind || this.ball.owner !== p) return; const F = { f: 0, b: Math.PI, l: 1.35, r: -1.35 }, rel = mod in F ? F[mod] : x === undefined ? 0 : angd(Math.atan2(x, z), p.rot), A = Math.abs(rel), [o, d] = this.near(p.x, p.z, this.field(1 - p.team)), named = SKILLS.findIndex(q => q.k === mod), mv = named >= 0 ? named : this.pickSkill(p, rel, o ? d : 9, mod === 'f'), K = SKILLS[mv];
    p.skillCd = 1.9; this.anim(p, AN.spin, A > .2 && A < 2.9 ? Math.sign(rel) : o && d < 3 ? (angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot) > 0 ? -1 : 1) : Math.random() < .5 ? 1 : -1); p.mv = mv; p.last_skill = K.k; p.boost = .6;
    /* التنفيذ: المهارة الصعبة على لاعب أضعف منها قد تفلت منه، خاصة وهو مسرع أو متعب */
    const fail = clamp((K.req - p.dri) * 1.6 + (p.sp > 7 ? .06 : 0) + (1 - p.stam) * .06 + (.7 - p.bal) * .15, 0, .45), S = Math.sin(p.rot), C = Math.cos(p.rot), b = this.ball;
    if (mv === 3 || mv === 7) { p.vx *= .4; p.vz *= .4; } if (mv === 4) { p.vx += C * p.side * 2.6; p.vz -= S * p.side * 2.6; } if (mv === 3 || mv === 5 || mv === 2) { p.face = p.rot + rel; p.faceT = .35; } if (mv === 5) { const a = p.rot + rel * .8, v = Math.max(3, p.sp * .85); p.vx = Math.sin(a) * v; p.vz = Math.cos(a) * v; }
    if (Math.random() < fail) { this.free(); Object.assign(b, { kind: 'loose', passBy: null, flags: null, vx: p.vx * .7 + rnd(-2, 2), vz: p.vz * .7 + rnd(-2, 2), vy: 0, last: p, lastTeam: p.team, target: null }); b.kick++; p.cd = .35; p.boost = 0; this.path = this.predict(); this.pathAge = 0; this.tick = 0; this.on('skill', { p, k: K.k, win: false, fail: true }); return; }
    if (mv === 6) { const v = Math.max(5.2, p.sp + .8); this.free(); Object.assign(b, { kind: 'loose', passBy: null, flags: null, vx: S * v, vz: C * v, vy: 6.1, y: .3, wx: 0, wy: 0, wz: 0, last: p, lastTeam: p.team, target: p }); b.kick++; b.touchBy = p; p.cd = .42; this.path = this.predict(); this.pathAge = 0; this.tick = 0; }
    /* هل خُدع المدافع؟ الفارق بينهما، والمسافة والتوقيت، والسرعة، واندفاع المدافع أو تأنيه */
    let win = false; if (o && d < 3.6) {
      const front = Math.cos(angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot)), time = d >= K.win[0] && d <= K.win[1] ? .12 : -1.1, calm = o.look && !o.tk && o.sp < 3 ? -.35 : 0, dive = o.tk || o.duel > 0 || o.sp > 5 ? .5 : 0, foot = p.side === p.foot ? .12 : -.12 * (1.7 - p.wf);
      win = front > -.2 && Math.random() < 1 / (1 + Math.exp(-(K.base + time + calm + dive + foot + ((p.dri - (o.def + o.awr) / 2) * 3.4 + (p.bal - o.bal) * 1.2 + clamp(p.sp - 2.5, -1, 3) * .1))));
      if (win) { o.tk = null; o.stun = rnd(.5, .75); this.anim(o, mv === 2 || mv === 4 ? AN.bump : AN.poke, -p.side); }
    } this.on('skill', { p, k: K.k, win });
  }
});
