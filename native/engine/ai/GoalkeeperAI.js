/* حارس المرمى */
/* مدى كل تصدٍّ بالمتر من وسط الجسم إلى اليد (أو القدم)، ولحظة اكتماله. مقيسة من الحركات نفسها */
const DIVE = [{ ext: .97, at: .36 }, { ext: .5, at: .33 }, { ext: .8, at: .33 }, { ext: .85, at: .22 }, { ext: .55, at: .2 }, { ext: .35, at: .28 }, { ext: .5, at: .25 }, { ext: .3, at: .3 }, { ext: .4, at: .28 }];
/* الارتماء الكامل: على الأرضية يكتمل متأخراً حين يصل الجسم إلى العشب، وللعالية يمتد أقل لأن الجسم مائل إلى أعلى */
const diveOf = (mv, y) => mv ? DIVE[mv] : { ext: .97 - .2 * clamp((y - 1.2) / .9, 0, 1), at: .36 + .14 * clamp((.8 - y) / .5, 0, 1) };
extend(class {
  /* توزيع الكرة: قصيرة لمدافع حر، أو سريعة إلى الجناح في المرتدة، أو طويلة إن ضغط الخصم. ينتظر إن لم يجد أحداً */
  keepThrow(p) {
    const T = p.team, s = this.dir[T], K = this.plan(T), foes = this.act(1 - T); let m = null, bv = -9, kind = 'pass';
    for (const q of this.act(T)) { if (q === p) continue; const d = hyp(q.x - p.x, q.z - p.z); if (d < 7 || d > 58) continue; const open = Math.min(9, this.near(q.x, q.z, foes)[1]), hand = p.an === AN.hold && d > 14 && d < CFG.keeper.throw && open > 4 && this.lane(p.x, p.z, q.x, q.z, foes) < 2.2, far = d > 27 || hand, g = hand ? Math.min(.93, .72 + open * .025) : this.passChance(p, q, q.x + q.vx * d / 15, q.z + q.vz * d / 15, far, foes, 9), v = g * (.35 + this.worth(q.x * s, q.z)) - (1 - g) * (far && !hand ? .12 : .75) + open * .012 + (far && !hand ? K.long * .12 + (K.counter ? .08 : 0) + (K.press > .4 ? 0 : 0) : K.keep ? .08 : 0) + (far && q.tall > 4 ? .04 : 0) + rnd(0, .06); if (v > bv) { bv = v; m = q; kind = far ? 'lob' : 'pass'; } }
    if (!m) m = this.act(T).filter(q => q.ln === 'fw')[0]; const d = m ? hyp(m.x - p.x, m.z - p.z) : 40, a = m ? Math.atan2(m.x - p.x, m.z - p.z) : s * Math.PI / 2; this.release(p, kind === 'pass' ? 7 : d < CFG.keeper.throw ? 8 : 9, a, () => this.passTo(p, m, kind, s, 0, 40));
  }
  /* الكرة تخرج من يديه بحركتها: 7 دحرجة على الأرض، 8 رمية من فوق الكتف، 9 ركلة من اليد. حتى تخرج تبقى حالته «ممسك» فلا يُنازَع عليها */
  release(p, mv, dir, fn) {
    const go = () => { const held = p.an === AN.hold; p.hands = held; p.an = 0; fn(); if (held && p.an === AN.kick) { p.mv = mv; p.at = HIT[mv]; } }; if (this.state !== 'play' || p.an !== AN.hold) { go(); return; } if (p.rel) return;
    p.grab = null; p.at = 0; p.mv = mv - 3; p.side = p.foot || 1; p.rel = { t: HIT[mv], dir, fn: go }; if (this.path) this.on('release', p);
  }
  /* لحظة التسديد: زمن رد فعله، وهل حجب أحد رؤيته، وخطأ تقديره الأول. لا يعرف أين ستذهب الكرة، بل يقدّر */
  sight(gk, by) {
    const Q = CFG.keeper, b = this.ball, D = this.human >= 0 && !this.hum(gk.team) ? this.D.react : Q.react; let wall = 0; for (const o of this.pl) { if (o.off || o === gk || o === by) continue; const dx = gk.x - b.x, dz = gk.z - b.z, L = dx * dx + dz * dz || 1, u = ((o.x - b.x) * dx + (o.z - b.z) * dz) / L; if (u > .08 && u < .95 && hyp(b.x + dx * u - o.x, b.z + dz * u - o.z) < .5) wall++; }
    gk.react = D + rnd(0, Q.reactRange) - (gk.gk - .8) * Q.reactSkill - (gk.rea - .78) * .1 + Math.min(2, wall) * .05; gk.reactKick = b.kick; const e = Q.see * (1 + Math.min(3, wall) * Q.screen) * Math.max(.35, 1 + (.8 - gk.gk) * Q.skill); gk.eye = { z: gauss() * e, y: gauss() * e * .5 };
    /* تسديدة قريبة: لا وقت للتفكير. رد فعل فقط، حسب صفته، وعلى ما يصل إليه وهو واقف */
    const F = Q.reflex, d = hyp(gk.x - b.x, gk.z - b.z); gk.reflex = d < F.far && wall < 2 && Math.random() < clamp(F.base + (gk.rea - .75) * F.rea + (gk.gk - .8) * F.gk, .05, .75) ? b.kick : -1;
  }
  /* تقديره الآن: يقترب من الحقيقة كلما اقتربت الكرة، ولا يرى الانحراف المتأخر إلا متأخراً */
  guess(p, q, t) { const e = p.eye || { z: 0, y: 0 }, k = clamp(t, 0, 1.1); return { z: q.z + e.z * k, y: Math.max(.1, q.y + e.y * k) }; }
  keeper(p, h) {
    const b = this.ball, s = this.dir[p.team], gx = -PL * s, own = b.owner, top = this.top(p) * .9; p.react = (p.react ?? 0) - h;
    if (own === p && p.feet) { /* الكرة عند قدميه (تمريرة خلفية): يلعبها بقدمه قبل أن يصل الضغط */
      p.rel = null; p.holdT += h; const [o, d] = this.near(p.x, p.z, this.field(1 - p.team)); if (!p.wind) { if (p.holdT > .9 || d < 6) { p.feet = false; if (d < 3.2 || p.com < .6 && d < 5) this.strike(p, d < CFG.ball.clear.near ? 15 : 2, Math.atan2(s, p.z * .05), () => this.clear(p, s, Math.sign(p.z || 1) * .5)); else this.keepThrow(p); } else this.setv(p, s, -p.z * .04, 1.6); } return; }
    if (own === p) { if (p.rel) { p.ws = 0; return; } if (p.an !== AN.hold) { p.an = AN.hold; p.at = 0; p.mv = 0; } p.holdT += h; p.ws = 0; p.rot += clamp(angd(s > 0 ? Math.PI / 2 : -Math.PI / 2, p.rot), -5 * h, 5 * h); if (p.holdT > (p.wait ||= rnd(CFG.keeper.hold[0], CFG.keeper.hold[1]) * (this.plan(p.team).final && this.plan(p.team).lead > 0 ? 2 : this.plan(p.team).counter ? .6 : 1))) { p.wait = 0; this.keepThrow(p); }; return; }
    if (p.an === AN.dive) { /* صدّها وبقيت حية قريبة: ينهض فوراً، ويقدر أن يرتمي مرة ثانية قبل أن يقف */
      const A = CFG.keeper.again; if (p.mv < 6 && p.at > (p.mv === 3 || p.mv === 4 ? .36 : .66) && !(own && own.team === p.team) && hyp(b.x - gx, b.z) < A.near) { p.at = 0; p.dive = null; p.slow = 1; if (p.mv === 1 || p.mv === 2 || p.mv === 5) { p.an = 0; p.mv = 0; return; } /* صدّها وهو على قدميه: لا يحتاج إلى النهوض */ p.mv = 7; p.vx *= .3; p.vz *= .3; this.on('again', p); }
      p.ws = 0; if (p.mv !== 7 || p.at < A.at || !(b.isShot === b.kick && b.vx * s < -3)) return; }
    if (!own && b.isShot === b.kick && b.vx * s < -3 && b.lastTeam !== p.team) {
      /* ظنها في جهة وجاءت من الأخرى، أو تأخر: في آخر لحظة يراها حيث هي ويمد جسمه إليها، ولا يبقى واقفاً وهي تمر بجانبه */
      { const F = CFG.keeper.reflex, t = (p.x - b.x) / b.vx; if (p.late !== b.kick && p.an === 0 && t > .02 && t < F.last) { const q = this.path.find(o => (o.x - p.x) * s <= 0) || b, dz = q.z - p.z; if ((Math.abs(dz) > .32 || q.y > 1.7) && Math.abs(dz) < F.beat && q.y < 2.75) { p.late = b.kick; this.dive(p, dz, q.y, Math.max(.1, t)); return; } } }
      if (p.react > 0 || p.reactKick !== b.kick) {
        p.ws = 0; const F = CFG.keeper.reflex, t = (p.x - b.x) / b.vx; if (p.reflex === b.kick && t > .02 && t < F.t) { const q = this.path.find(o => (o.x - p.x) * s <= 0) || b, dz = q.z - p.z; if (Math.abs(dz) > .35 && Math.abs(dz) < F.wide && q.y < 2.3) { p.reflex = -1; this.dive(p, dz, q.y, Math.max(.1, t)); this.on('reflex', p); } } return;
      }
      const t = (p.x - b.x) / b.vx, B = CFG.keeper.back;
      /* كرة ستمر فوق رأسه نحو المرمى: يتراجع إلى خطه وعينه عليها، ثم يقفز أو يرتمي هناك */
      if (t > -.05) { const at = this.path.find(o => (o.x - p.x) * s <= 0), end = this.path.find(o => o.x * s <= -PL + B.line); if (at && end && at.y > B.over && end.y < GH + .5 && Math.abs(end.z) < GW + 1 && (p.x - gx) * s > B.line + .25) { const left = end.t - this.pathAge, g = this.guess(p, end, left), dz = g.z - p.z; if (left < .3 && (Math.abs(dz) > .75 || g.y > 1.7)) { this.dive(p, dz, g.y, Math.max(.12, left)); return; } p.look = true; this.go(p, gx + s * B.line, clamp(g.z, -GW, GW), top * B.v, .05); return; } }
      if (t > 0 && t < 1.1) {
        const q = this.path.find(o => (o.x - p.x) * s <= 0) || b, g = this.guess(p, q, t), dz = g.z - p.z; if (Math.abs(g.z) > 5.2) { p.ws = 0; return; }
        if ((Math.abs(dz) > CFG.keeper.dive.from || g.y > 1.85) && t < this.diveAt(p, dz, g.y)) { this.dive(p, dz, g.y, Math.max(.1, t)); return; }
        this.setv(p, 0, dz, Math.min(4.2, Math.abs(dz) * 5)); return;
      }
    }
    const ch = this.chase && this.chase[p.team][0] === p;
    if (!own && ch && b.isShot !== b.kick && this.keeperZone(p, p.mp || b)) {
      const q = p.mp || b, o = this.chase[1 - p.team][0], box = this.inBox(q, p.team), high = (q.y || 0) > 1.1, m = box ? (high ? CFG.keeper.cross.margin * (p.gk + p.pos) * .6 : .25) : -(this.thru() ? CFG.ball.thru.sweep : CFG.keeper.sweep.margin) * (1.7 - p.com) /* بينية خلف خطه: يقرؤها ويخرج إليها أبكر */;
      /* في المنطقة: يخرج للعرضية إن سبق المهاجم. خارجها: يخرج كليبرو فقط إن كان متأكداً */
      if (!o || !o.mp || q.t < o.mp.t + m || box && hyp(b.x - gx, b.z) < 7) { this.go(p, q.x, q.z, top, .1); return; }
    }
    const O = CFG.keeper.out, KP = this.plan(p.team); let out = clamp((hyp(b.x - gx, b.z) - 6) * O.k, O.min, O.max) + (Math.abs(b.x - gx) > 48 ? Math.max(0, KP.line) * .5 : 0); /* خط دفاع متقدم: يتقدم معه */
    { /* الكرة بعيدة: يتقدم خلف دفاعه كما يفعل الحراس، فيلتقط الكرات الطويلة. وإن كانت مع الخصم تقدم أقل */ const F = O.far; out += clamp((hyp(b.x - gx, b.z) - F.from) * F.k, 0, F.max) * (this.has === p.team ? 1 : F.lose); }
    /* انفراد: يخرج بسرعة، ثم يرتمي على الكرة عند قدمي المهاجم */
    if (own && own.team !== p.team && this.inBox(own, p.team) && own.an !== AN.hold) { const q = hyp(p.x - b.x, p.z - b.z), gap = hyp(b.x - own.x, b.z - own.z); if (q < CFG.keeper.feet.far && p.an === 0 && (p.rushT ?? -1) < this.t && hyp(b.x - gx, b.z) < 15) { p.rushT = this.t + 2.2; this.smother(p, own, q, gap); return; } }
    if (own && own.team !== p.team && this.inBox(own, p.team)) { const dd = this.near(b.x, b.z, this.field(p.team))[1], d = hyp(b.x - gx, b.z); if (dd > 1.8 && d < 15) out = clamp(d * .55, 1, 8); else out = clamp(d * .22, .7, 3); if (hyp(p.x - b.x, p.z - b.z) < 2.6) { this.go(p, b.x, b.z, top, .1); return; } }
    const dx = b.x - gx, d = hyp(dx, b.z) || 1; if (own && own.team !== p.team && d < O.shot) out = Math.min(out, O.near + d * O.slope); /* من يحمل الكرة هنا يقدر أن يسدد من فوقه: لا يتقدم كثيراً */
    /* مهاجم وصل بالكرة قرب المرمى: لا ينتظره على الخط، بل يتقدم إليه حتى يبقى بينهما متران، فيضيّق زاوية التسديد */
    if (own && own.team !== p.team && d < O.close && this.inBox(own, p.team)) out = clamp(d - O.gap, out, O.most);
    this.go(p, gx + dx / d * out, clamp(b.z / d * out, -3.2, 3.2), hyp(p.x - gx, p.z) > 5 ? top : 4.6, .15);
  }
  /* أي تصدٍّ يناسب هذه الكرة؟ فوق العارضة، أو قفزة، أو بالساق، أو نجمة أمام مهاجم قريب، أو ارتماء كامل */
  diveKind(p, dz, y) {
    const az = Math.abs(dz), b = this.ball, by = this.shotBy, near = by && hyp(by.p.x - p.x, by.p.z - p.z) < 8; if (y > 1.95 && az < 1.5 || y > 1.7 && az < .75) return p.vx * this.dir[p.team] < -CFG.keeper.back.from ? 8 : 5; if (near && az < 1.15 && y < 1.5 && b.kick % 3) return 4; if (az >= 1.4) return 0; return y > 1.4 ? 1 : y < .62 ? 3 : 2;
  }
  /* كم يحتاج من الوقت: يرتمي في آخر لحظة ممكنة، وقبلها يتحرك على قدميه */
  diveAt(p, dz, y) { const K = diveOf(this.diveKind(p, dz, y), y), v = CFG.keeper.dive.base + p.gk * CFG.keeper.dive.gk; return Math.max(K.at + .05, (Math.abs(dz) - K.ext) / v / .92 + .06); }
  /* بُعد الكرة عن متناول يديه الآن: صفر إن كانت بين جسمه وآخر ذراعه */
  gap(p, dz, y = 0) { if (p.an !== AN.dive || !p.dive) return Math.abs(dz); const A = DIVE[p.mv].at, top = 2.5 - 1.9 * clamp((p.at - A - .12) / .25, 0, 1); /* بعد أن يهبط لا يصل إلا إلى القريب من العشب */ if (y > top) return this.gap(p, dz) + (y - top); const e = p.dive.ext ?? .5, q = dz * Math.sign(p.side * this.dir[p.team]); if (!p.mv && p.at > .15 && q < -.25 && y < .6 + .5 * clamp((.45 - p.at) / .3, 0, 1)) return Math.max(0, -q - .85); /* ساقاه تمتدان خلفه وهو يرتمي */ return q > e ? q - e : q < -.25 ? -q + .2 : 0; }
  /* شكل التصدي من التسديدة نفسها، للعرض وحده: ارتفاعها، وبعدها عنه، ومن أين سُددت، وكم بقي له من الوقت */
  diveLook(p, mv, az, y, t) {
    const L = CFG.keeper.look, by = this.shotBy, far = by ? hyp(by.p.x - p.x, by.p.z - p.z) : 20; if (mv === 1 || mv === 5) return y > L.palm ? 7 : 0; if (mv) return 0; const late = p.late === this.ball.kick || far < L.near || t < L.late;
    if (y < L.low) return late || az < L.wide ? 2 : 1; if (y > L.top) return 6; if (late && y < L.high + .15) return 3; return y > L.high ? 5 : az < L.wide ? 3 : 4;
  }
  dive(p, dz, y, t) {
    /* الجسم يقطع ما بقي بعد طول ذراعه، والحركة تبدأ من حيث تكتمل لحظة وصول الكرة */
    const mv = this.diveKind(p, dz, y), K = diveOf(mv, y), az = Math.abs(dz), v = clamp(Math.max(.12, az - K.ext) / t, .3, CFG.keeper.dive.base + p.gk * CFG.keeper.dive.gk) * Math.sign(dz); this.anim(p, AN.dive); p.vx = mv === 8 ? p.vx * .8 : 0; p.dive = { y: clamp(y, .15, 2.4), ext: K.ext, k: this.diveLook(p, mv, az, y, t) }; p.mv = mv; p.at = clamp(K.at - t, 0, K.at * .6); const run = K.at - p.at; p.slow = clamp(run / t, .55, 1); /* وقت أطول: يدفع بقدمه أبطأ، فيكتمل امتداده مع الكرة لا قبلها */ p.vz = this.rootWarp(this.rootName(p), v * t, run, p.at) * Math.min(1, run / t);
    p.rot = this.dir[p.team] > 0 ? Math.PI / 2 : -Math.PI / 2; p.side = Math.sign(dz) * this.dir[p.team];
  }
  /* لمسها ولم يمنعها: تنزلق من يده وتكمل أبطأ ومنحرفة */
  squirm(p, dz, v) {
    const b = this.ball, C = CFG.keeper.touch, e = Math.sign(dz) || 1, k = rnd(C.keep[0], C.keep[1]); b.vx *= k; b.vz = b.vz * k + e * rnd(C.side[0], C.side[1]); b.vy = b.y > .7 ? rnd(-1, 2.6) : rnd(.6, 3); b.wx *= .2; b.wz *= .2; b.wy = rnd(-25, 25); b.knuck = 0; p.nut = b.kick; this.path = this.predict(); this.pathAge = 0; this.tick = 0; this.on('graze', p);
  }
  smother(p, o, q, gap) {
    const b = this.ball, u = this.hum(o.team) && o === this.U[o.team].ctl, k = clamp(.34 + (p.gk - .8) * 1.6 + (gap - .5) * .5 - (o.dri - .8) * .9 - (o.boost > 0 ? .2 : 0) + (u || this.human < 0 ? 0 : [.1, .04, 0, -.04][this.cfg.diff]) - Math.max(0, q - 1.5) * CFG.keeper.feet.cost, .12, .75);
    this.anim(p, AN.dive); p.slow = 1; p.mv = 6; p.dive = { y: .15 }; p.rot = Math.atan2(b.x - p.x, b.z - p.z); p.side = Math.random() < .5 ? 1 : -1; const l = q || 1, v = this.rootWarp('smoth', clamp(q - .2, 1.2, 2.2), .5); p.vx = (b.x - p.x) / l * v; p.vz = (b.z - p.z) / l * v;
    if (Math.random() < k) { o.stun = Math.max(o.stun, .35); this.free(); this.hold(p, 7); this.on('rush', p); } else p.stun = .55;
  }
  /* عرضية أو كرة عالية وسط الزحام: يبعدها بقبضتيه. وقد يخطئ التوقيت */
  punch(p) {
    const b = this.ball, s = this.dir[p.team]; p.tried = b.kick; this.anim(p, AN.punch); p.at = .2; p.rot = Math.atan2(b.x - p.x || s, b.z - p.z); if (Math.random() > clamp(.93 + (p.gk - .8) * .5 - (this.cfg.wet ? .05 : 0), .7, .98)) return false;
    const a = Math.atan2(clamp(b.z, -12, 12) + rnd(-9, 9), 16), v = rnd(10, 14.5); this.free(); Object.assign(b, { vx: s * Math.cos(a) * v, vz: Math.sin(a) * v, vy: rnd(3.5, 6), wx: 0, wy: 0, wz: 0, knuck: 0, last: p, lastTeam: p.team, kind: 'clear', target: null, flags: null, passBy: null }); b.kick++; p.cd = .6; this.path = this.predict(); this.on('punch', p); return true;
  }
  /* تفلت منه الكرة: تسقط أمامه حية */
  spill(p, v) { const b = this.ball, s = this.dir[p.team]; this.free(); Object.assign(b, { vx: s * rnd(1.2, 2.8), vz: (Math.random() < .7 ? Math.sign(b.z || 1) : -Math.sign(b.z || 1)) * rnd(.8, 3.4), vy: rnd(.4, 1.8), wx: 0, wy: 0, wz: 0, knuck: 0, last: p, lastTeam: p.team, kind: 'loose', target: null, flags: null }); b.kick++; p.cd = .75; b.reb = this.t; this.path = this.predict(); this.on('spill', p); }
  slip(p, v) { return Math.random() < clamp((v - 9) * .006 + (.92 - p.gk) * .28 + (this.cfg.wet ? .05 : 0), .008, .22); }
  /* أين يحق له الذهاب إلى الكرة الحرة؟ منطقته، ومساحة أمامها إن كان خط الدفاع متقدماً */
  keeperZone(p, q) { if (this.inBox(q, p.team)) return true; const W = CFG.keeper.sweep, s = this.dir[p.team], far = W.far + Math.max(0, this.tm[p.team].L + 30) * .3 + (p.com - .75) * W.bold; return q === this.ball ? hyp(q.x + PL * s, q.z) < far + 22 && this.ball.lastTeam !== p.team : hyp(q.x + PL * s, q.z) < far + 6; }
  hold(p, how) { const b = this.ball; this.own(p, 'hold'); p.feet = false; p.holdT = 0; const fly = p.an === AN.dive; p.fell = fly && p.mv === 0 && p.at > .2 ? 0 : 1; p.dive = null; p.rel = null; p.an = AN.hold; p.at = 0; p.mv = fly && p.fell === 0 ? 3 : b.y < .6 ? 1 : b.y > 1.7 && !fly ? 2 : 0; p.fell = 1; if (how) p.mv = how; const fr = p.mv === 7 ? .76 : .34; if (p.mv === 3 || p.mv === 7) p.wait = p.mv === 3 ? rnd(2.2, 2.9) : rnd(1.6, 2.4); p.how = 'catch'; p.grab = { t: 0, x: b.x - p.x - Math.sin(p.rot) * fr, y: b.y - ([1.12, .3, 1.95, .3][p.mv] ?? .18), z: b.z - p.z - Math.cos(p.rot) * fr }; if (this.hum(p.team)) this.U[p.team].ctl = p; this.on('catch', p); }
  save(p, dx, dz, d, v) {
    const b = this.ball; if (v < 9 || b.isShot !== b.kick) {
      if (d < 1.35 && b.y > 1.55 && b.y < 2.95 && p.an !== AN.dive && b.lastTeam !== p.team && p.tried !== b.kick) { const c = this.near(b.x, b.z, this.act(1 - p.team))[1]; if (c < 2.1 || v > 15) return this.punch(p); }
      if (p.tried === b.kick) return false; if (d < 1.1 && b.y < 2.5) { if (b.lastTeam !== p.team && v > 8 && this.slip(p, v)) this.spill(p, v); else if (this.backPass(p)) { this.own(p, 'receive'); p.feet = true; p.holdT = 0; b.vx = b.vy = b.vz = 0; b.flags = b.passBy = null; if (this.hum(p.team)) this.take(p.team, p); this.on('feet', p); } else this.hold(p); return true; } return false; }
    if (Math.abs(dx) > CFG.keeper.reach.front || p.tried === b.kick) return false; const D = p.an === AN.dive, az = this.gap(p, dz, b.y), Q = CFG.keeper, reach = D ? Q.reach.dive : Q.reach.stand; if (az > reach || b.y > (D && (p.mv === 5 || p.mv === 8) ? 2.7 : 2.45)) return false;
    p.tried = b.kick; const pr = (p.late === b.kick ? Q.reflex.weak : 1) * clamp(Q.save.base - v * Q.save.speed - (D ? Q.save.fly + az * Q.save.far : az * Q.save.wide) + (p.gk - .8) * Q.save.gk, .2, .97) * (this.human >= 0 && !this.hum(p.team) ? [.8, .92, 1, 1.05][this.cfg.diff] : 1) + (this.shotBy ? clamp((this.t - this.shotBy.t - Q.save.from) * Q.save.time, 0, Q.save.max) : 0); /* تسديدة بعيدة: وقت أطول ليتمركز */
    /* الجسم صلب: ما أصاب جذعه يرتد عنه دائماً، وما لامس يده أو ساقه دون أن يصده يغيّر طريقه ويبطئ، وقد يدخل */
    const chest = !D && Math.abs(dz) < Q.touch.chest, limb = D ? az < (p.late === b.kick ? Q.touch.late : Q.touch.dive) : Math.abs(dz) < Q.touch.stand; if (Math.random() > pr && !chest) { if (!limb) return false; this.squirm(p, dz, v); return true; } this.stats[p.team].save++; if (this.shotBy) this.shotBy.saved = true; this.on('save', p);
    /* يمسكها إن أتته أمام يديه وبسرعة مقبولة. وبالساق أو بأطراف الأصابع يصدها فقط */
    const both = D ? p.mv < 3 && az < .12 : az < .8; if (both && Math.random() < (D ? Q.grip.fly : 1) * clamp(1 - (v - Q.grip.v) * Q.grip.k, .08, 1)) { if (this.slip(p, v)) this.spill(p, v); else this.hold(p); return true; }
    /* يدفعها بعيداً عن المرمى: إلى الجانب، أو حول القائم إلى ركنية حين يكفي الوقت لتتجاوزه */
    const s = this.dir[p.team], e = Math.sign(dz) || 1, far = Math.max(.3, b.x * s + PL), tips = D && (az > .1 || p.mv === 5 || p.mv === 8 || p.mv === 0), go = clamp(v * Q.parry.keep, 3, 9), need = (GW + .7 - b.z * e) * go / far, t0 = far / go, up = (GH + .32 - b.y) / t0 + GRAV * .5 * t0;
    if (D && b.y > 1.75 && up < Q.parry.up && this.state === 'play') { b.vx = -s * go; b.vz = b.vz * .25 + e * rnd(0, 1.5); b.vy = up + rnd(.3, 1); p.how = 'over'; } /* يحوّلها فوق العارضة */
    else if (tips && Math.random() < Q.parry.p && need < Q.parry.v) { b.vx = -s * go; b.vz = e * Math.max(4, need + .8); b.vy = rnd(.5, 3); p.how = 'round'; } /* بأطراف أصابعه حول القائم */
    else { /* إلى الجناح بعيداً عن المهاجمين، وبزاوية تتبع مهارته. قوية أو قليل المهارة: قد تفلت إلى الوسط */ const k = p.mv === 3 && D ? 1.25 : 1, B = Q.block, bad = Math.random() < clamp(B.bad + (.85 - p.gk) * B.gk + (v - 24) * B.fast, .05, .5), a = bad ? rnd(.1, .7) : rnd(B.a0, B.a1), w = clamp(v * rnd(B.v0, B.v1) * k, 5, 13), g = !bad && b.z * e < -1.5 && Math.abs(dz) < .35 ? -e : e; b.vx = s * Math.cos(a) * w; b.vz = g * Math.sin(a) * w; b.reb = this.t; b.vy = D && p.mv === 3 ? rnd(.2, 1.6) : rnd(.8, 3.6); p.how = D && p.mv === 3 ? 'leg' : 'block'; } /* ترتد بقدر قوتها */ b.wx = b.wz = b.wy = 0; b.last = p; b.lastTeam = p.team; b.kick++; b.kind = 'loose'; b.target = null; b.flags = null; p.cd = .5; this.path = this.predict(); return true;
  }
});
