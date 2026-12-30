/* المراوغة: حماية الكرة، والمهارات الخمس عشرة، وربط مهارتين أو ثلاث. لكل مهارة مسار للكرة، ومسافة مناسبة من المدافع، ومستوى تحتاجه، وأثر في الحركة. */
/* win: أفضل مسافة إلى المدافع. req: المهارة اللازمة لتنفيذها بلا خطأ. base: سهولة خداع المدافع بها */
const SKILLS = [
  { k: 'marseille', n: 'دوران مرسيليا', win: [1.1, 2.1], req: .74, base: .15 }, { k: 'stepover', n: 'مقص', win: [1.6, 3], req: .62, base: -.1 }, { k: 'bodyfeint', n: 'تمويه بالجسم', win: [1.5, 2.8], req: .55, base: -.05 }, { k: 'dragback', n: 'سحب للخلف', win: [.9, 2.2], req: .6, base: .1 },
  { k: 'doubletouch', n: 'لمستان', win: [1, 1.9], req: .72, base: .2 }, { k: 'roulette', n: 'روليت جانبي', win: [1, 2.2], req: .78, base: .15 }, { k: 'rainbow', n: 'قوس قزح', win: [1.5, 3], req: .86, base: .35 }, { k: 'feint', n: 'تسديدة وهمية', win: [1.4, 3.6], req: .6, base: .05 },
  { k: 'ballroll', n: 'دحرجة الكرة', win: [1, 2.3], req: .58, base: 0 }, { k: 'nutmeg', n: 'بين القدمين', win: [.85, 1.9], req: .76, base: -.15 },
  { k: 'elastico', n: 'إلاستيكو', win: [1, 2.3], req: .84, base: .28 }, { k: 'cruyff', n: 'دوران كرويف', win: [.9, 2.4], req: .72, base: .2 }, { k: 'sombrero', n: 'سومبريرو', win: [.9, 2], req: .86, base: .2 }, { k: 'doublestep', n: 'مقص مزدوج', win: [1.7, 3.2], req: .74, base: .05 }, { k: 'stopgo', n: 'توقف وانطلاق', win: [1.2, 3], req: .66, base: .05 },
];
const COMBO = { max: 3, at: .6, fail: .07, win: .3, stam: .012 }; /* ربط المهارات: متى تبدأ التالية من طول الأولى، وكم تزيد صعوبتها، وكم يزيد ارتباك المدافع */
extend(class {
  /* الجسم بين الخصم والكرة، بخطوات صغيرة */
  /* من يترك العصا يحمي الكرة: خطوة أو خطوتان بعيداً عن خصمه ثم يثبت في مكانه، ولا يتراجع إلى مرماه. وكلما طالت الوقفة ضعفت الحماية */
  shield(p, o, d) {
    let a = Math.atan2(p.x - o.x, p.z - o.z), k = 1, turn = true;
    /* قرب مرماه لا يدير وجهه إلى الشبكة ولا يتراجع إليها: ينحرف بمحاذاة خط المرمى بعيداً عن الخصم */ { const g = this.dir[p.team]; if (p.x * g < -PL + 16 && Math.abs(p.z) < 20 && Math.sin(a) * g < .15) { const e = Math.abs(p.z) > 2.5 ? Math.sign(p.z) : Math.sign(p.z - o.z) || 1; a = Math.atan2(g * .25, e); } }
    if (this.hum(p.team)) { if (this.t - (p.shAt || 0) > .5 || this.t < (p.shAt || 0)) p.sh0 = this.t; p.shAt = this.t; const w = this.t - (p.sh0 || 0); k = clamp(1.3 - w * 1.6, 0, 1); if (w > 1.6) { p.shield = 0; turn = w < 2; } } if (turn) { p.face = p.rot + clamp(angd(a, p.rot), -2.4, 2.4); p.faceT = .12; }
    if (d < 1.9 && k > 0) this.setv(p, Math.sin(a), Math.cos(a), (1.5 + p.str * .8) * k); else p.ws = 0;
  }
  /* مكان الكرة أثناء المهارة: [أمام اللاعب، إلى جانبه] */
  skillBall(p, k, w) {
    const u = Math.min(1, p.at / SLEN[k]); switch (k) { case 0: case 5: return [.42, 0]; case 2: return [.45, p.side * .4 * w]; case 3: return [.5 - .62 * w, 0]; case 4: return [.42 + .1 * u, p.side * (u < .4 ? -.28 * u / .4 : -.28 + .7 * smooth01((u - .4) / .4) * (1 - smooth01((u - .8) / .2)))]; case 7: return [.5, .1 * p.side]; case 8: return [.38, p.side * (-.2 + .46 * smooth01(u))]; case 10: return [.46, p.side * (u < .42 ? -.4 * smooth01(u / .42) : -.4 + .8 * smooth01((u - .42) / .28) - .3 * smooth01((u - .75) / .25))]; case 11: return [.5 - .72 * smooth01((u - .28) / .3) + .62 * smooth01((u - .68) / .3), p.side * .14 * w]; case 13: return [.46, 0]; case 14: return [.44 - .1 * Math.sin(Math.min(1, u / .6) * Math.PI), -.08 * p.side]; default: return [.42, -.1]; }
  }
  /* أي مهارة تناسب الموقف؟ rel: الاتجاه المطلوب بالنسبة إلى جسمه */
  pickSkill(p, rel, d, flick) {
    const A = Math.abs(rel), quick = p.sp > 3.6; if (A > 2.1) return p.dri > .7 && Math.random() < .5 ? 11 : 3; if (A > 1.05) return quick && p.dri > .72 ? 5 : !quick ? 8 : d < 2 ? 4 : 2; if (A > .4) return d < 2.3 && p.dri > .82 && Math.random() < .5 ? 10 : d < 2 && p.dri > .7 ? 4 : 2; if (d > .8 && d < 1.8 && p.dri > .82 && p.sp < 4.8 && Math.random() < (flick ? .4 : .22)) return 12; if (d > 1.2 && d < 3.4 && p.sp > 4.4 && Math.random() < .28) return 14; if (d > .8 && d < 1.9 && p.dri > .74 && (flick || Math.random() < .12)) return 9;
    if (d > 6) return p.sp > 3 ? 1 : 2; if (flick && d > 1.7 && d < 3.4 && p.dri > .8 && p.sp > 3) return 6; if (d < 1.9 && quick && p.dri > .72) return 0; if (p.x * this.dir[p.team] > 28 && d > 1.8 && Math.random() < .35) return 7; if (p.dri > .87 && quick && d < 3 && Math.random() < .07) return 6; return p.dri > .74 && d > 1.6 && Math.random() < .4 ? 13 : 1;
  }
  /* mod: '' حسب الموقف، f b l r سحبة بالنسبة إلى اتجاه الجري، أو اسم مهارة من القائمة */
  skill(p, x, z, mod = '') {
    if (p.an === AN.hold || p.wind || this.ball.owner !== p) return; const link = p.an === AN.spin && p.skillCd > 0;
    /* مهارة ثانية أثناء الأولى: تُحفظ وتبدأ حين تقترب الأولى من نهايتها */
    if (p.skillCd > 0) { if (!link || (p.combo || 1) >= COMBO.max) return; if (p.at < COMBO.at * SLEN[p.mv]) { p.nextSkill = { x, z, mod }; return; } } p.combo = link ? (p.combo || 1) + 1 : 1; p.nextSkill = null; const prevMv = link ? p.mv : -1, F = { f: 0, b: Math.PI, l: 1.35, r: -1.35 }, rel = mod in F ? F[mod] : x === undefined ? 0 : angd(Math.atan2(x, z), p.rot), A = Math.abs(rel), [o, d] = this.near(p.x, p.z, this.field(1 - p.team)), named = SKILLS.findIndex(q => q.k === mod), pickd = named >= 0 ? named : this.pickSkill(p, rel, o ? d : 9, mod === 'f'), front0 = o ? Math.cos(angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot)) : 0, mv0 = pickd === prevMv && named < 0 ? (pickd === 2 ? 4 : 2) : pickd, mv = mv0 === 9 && !(o && o.i && d < 2.3 && front0 > .6) ? 1 : mv0, K = SKILLS[mv];
    p.skillCd = 1.9; this.anim(p, AN.spin, A > .2 && A < 2.9 ? Math.sign(rel) : o && d < 3 ? (angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot) > 0 ? -1 : 1) : Math.random() < .5 ? 1 : -1); p.mv = mv; p.last_skill = K.k; p.boost = mv === 14 ? 1 : .6; if (p.combo > 1) p.stam = Math.max(.25, p.stam - COMBO.stam);
    /* التنفيذ: المهارة الصعبة على لاعب أضعف منها قد تفلت منه، خاصة وهو مسرع أو متعب */
    const fail = clamp((K.req - p.dri) * 1.6 + (p.sp > 7 ? .06 : 0) + (1 - p.stam) * .06 + CFG.player.puff.skill * this.gasp(p) + (.7 - p.bal) * .15 + (p.combo - 1) * COMBO.fail * (1.6 - p.dri), 0, .5), S = Math.sin(p.rot), C = Math.cos(p.rot), b = this.ball;
    if (mv === 3 || mv === 5 || mv === 2 || mv === 8 || mv === 11) { p.face = p.rot + rel; p.faceT = .35; } if (mv === 5) { const a = p.rot + rel * .8, v = Math.max(3, p.sp * .85); p.vx = Math.sin(a) * v; p.vz = Math.cos(a) * v; }
    if (Math.random() < fail) { this.free(); Object.assign(b, { kind: 'loose', passBy: null, flags: null, vx: p.vx * .7 + rnd(-2, 2), vz: p.vz * .7 + rnd(-2, 2), vy: 0, last: p, lastTeam: p.team, target: null }); b.kick++; p.cd = .35; p.boost = 0; this.path = this.predict(); this.pathAge = 0; this.tick = 0; this.on('skill', { p, k: K.k, win: false, fail: true }); return; }
    if (mv === 6 || mv === 12) { const v = mv === 12 ? Math.max(3.4, p.sp * .9) : Math.max(5.2, p.sp + .8); this.free(); Object.assign(b, { kind: 'loose', passBy: null, flags: null, vx: S * v, vz: C * v, vy: mv === 12 ? 6.3 : 6.1, y: .3, wx: 0, wy: 0, wz: 0, last: p, lastTeam: p.team, target: p }); b.kick++; b.touchBy = p; p.cd = .42; this.path = this.predict(); this.pathAge = 0; this.tick = 0; }
    /* هل خُدع المدافع؟ الفارق بينهما، والمسافة والتوقيت، والسرعة، واندفاع المدافع أو تأنيه */
    let win = false; if (o && d < 3.6) {
      const front = Math.cos(angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot)), time = d >= K.win[0] && d <= K.win[1] ? .12 : -1.1, calm = o.look && !o.tk && o.sp < 3 ? -.35 : 0, dive = o.tk || o.duel > 0 || o.sp > 5 ? .5 : 0, foot = p.side === p.foot ? .12 : -.12 * (1.7 - p.wf);
      win = front > -.2 && Math.random() < 1 / (1 + Math.exp(-(K.base + (p.combo - 1) * COMBO.win + time + calm + dive + foot + ((p.dri - (o.def + o.awr) / 2) * 3.4 + (p.bal - o.bal) * 1.2 + clamp(p.sp - 2.5, -1, 3) * .1))));
      if (win && o.an !== AN.fall && o.an !== AN.slide) { /* من هو على الأرض يبقى عليها حتى ينهض */ o.tk = null; o.stun = rnd(.5, .75); this.anim(o, mv === 2 || mv === 4 || mv === 10 || mv === 13 ? AN.bump : AN.poke, -p.side); }
    }
    /* بين القدمين: الكرة تمر من تحت المدافع واللاعب يلحق بها من جانبه. وإن قرأها المدافع أغلق ساقيه وبقيت عنده */
    if (mv === 9) {
      const a = Math.atan2(o.x + o.vx * .1 - p.x, o.z + o.vz * .1 - p.z), v = Math.max(6.4, p.sp + 2.6); if (!win) { this.on('skill', { p, k: K.k, win }); this.steal(o, p, .6); return; }
      this.free(); Object.assign(b, { kind: 'loose', passBy: null, flags: null, vx: Math.sin(a) * v, vz: Math.cos(a) * v, vy: 0, last: p, lastTeam: p.team, target: p, ...spinOf(Math.sin(a), Math.cos(a), v / BR, 0) }); b.kick++; b.touchBy = p; p.cd = .28; o.cd = .55; o.nut = b.kick; /* ساقاه مفتوحتان: لا ترتد عنه */ this.path = this.predict(); this.pathAge = 0; this.tick = 0;
    }
    /* لاعب ماهر من الذكاء يصل مهارة بأخرى إن لم يُخدع المدافع بعد */
    if (!win && o && d < 2.8 && mv !== 6 && mv !== 9 && mv !== 12 && !this.hum(p.team) && p.combo < COMBO.max && Math.random() < (p.dri - .74) * 1.6) p.nextSkill = { x: Math.sin(p.rot - p.side * .8), z: Math.cos(p.rot - p.side * .8), mod: '' };
    this.on('skill', { p, k: K.k, win, n: p.combo });
  }
});
