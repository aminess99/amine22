/* الكرة مع اللاعب: الركل والاستلام والحمل */
/* طريق الكرة وهي تغادر يدي الحارس: [أمامه، الارتفاع، إلى جهة يده] عند كل جزء من الحركة */
const HANDP = { 4: [[0, .34, 1.12, 0], [.28, -.1, .85, .28], [.55, -.28, .42, .41], [.7, -.08, .2, .45], [.84, .24, .13, .38], [1, .58, .14, .3]], 5: [[0, .34, 1.12, 0], [.25, -.25, .95, .1], [.5, -.72, 1.2, .02], [.62, -.55, 1.5, .15], [.75, -.1, 1.74, .35], [.88, .5, 1.76, .32], [1, .92, 1.5, .1]], 6: [[0, .34, 1.12, 0], [.3, .46, 1.04, .02], [.56, .58, 1, .06], [.8, .72, .8, .1], [1, .82, .46, .12]] }; /* 4 و5 مقيستان من يد الحارس في التسجيل */
const handPath = (mv, u) => { const K = HANDP[mv]; let i = 0; while (i < K.length - 2 && K[i + 1][0] <= u) i++; const a = K[i], b = K[i + 1], q = clamp((u - a[0]) / (b[0] - a[0]), 0, 1), w = i === K.length - 2 ? q : q * q * (3 - 2 * q); return [1, 2, 3].map(j => a[j] + (b[j] - a[j]) * w); };
extend(class {
  kick(p, vx, vy, vz, kind, target, top = 0, side = 0) {
    const b = this.ball; this.free(); b.safe = p.an === AN.hold || p.hands ? { k: b.kick + 1, t: this.t + CFG.keeper.safe, team: p.team } : null; p.hands = false; /* تخرج من يدي الحارس: لا يحق لخصم أن يعترضها فوراً */
    /* رمية التماس تنطلق من فوق الخط وإلى داخل الملعب، ولو صوّب اللاعب على امتداد الخط: وإلا احتُسبت خارجة لحظة رميها */
    if (this.state === 'set' && this.sp.type === 'throw') { const s = Math.sign(b.z) || 1, v = hyp(vx, vz), n = v * CFG.rules.throwIn; b.z = s * Math.min(PW, Math.abs(b.z)); if (vz * -s < n) { vz = -s * n; vx = (Math.sign(vx) || 1) * Math.sqrt(v * v - n * n); } }
    b.vx = vx; b.vy = vy; b.vz = vz; Object.assign(b, spinOf(vx, vz, top, side)); b.knuck = 0; b.kind = kind; b.target = target || null;
    b.last = p; b.lastTeam = p.team; b.kick++; b.t0 = 0; p.cd = .45; p.holdT = 0; b.shotOn = false;
    if (kind !== 'head') {
      if (this.sp && this.sp.type === 'throw' && this.state === 'set') { this.anim(p, AN.throwin); p.at = 98 + CFG.rules.throw.whip; p.rot = Math.atan2(vx, vz); }
      else { if (!p.wound) { p.sty = ''; this.anim(p, AN.kick); p.mv = kind === 'shot' ? 1 : kind === 'lob' || kind === 'clear' ? 2 : 0; p.at = HIT[p.mv]; } if (this.state === 'set') p.rot = Math.atan2(vx, vz); if (p.sty !== 'heel') { p.face = Math.atan2(vx, vz); p.faceT = .22; } }
    }
    const s = this.dir[p.team], line = this.offLine(p.team), free = this.state === 'set' && this.sp && ['throw', 'corner', 'goalkick'].includes(this.sp.type);
    b.flags = free ? null : new Set(this.act(p.team).filter(q => q !== p && q.x * s > line + .25).map(q => q.id));
    if (kind === 'pass' || kind === 'lob') { this.stats[p.team].pass++; b.passBy = p; } else b.passBy = null;
    if (this.state === 'set') { this.setState('play'); this.on('restart', this.sp.type); this.sp = null; }
    if (target && target.i && this.hum(p.team)) this.take(p.team, target);
    p.feet = false; this.path = this.predict(); this.on('kick', { p, kind, pow: hyp(vx, vz) });
  }
  /* تمريرة مقصودة من زميل بالقدم: لا يحق للحارس أن يمسكها بيديه */
  backPass(p) { const b = this.ball; return !p.i && b.lastTeam === p.team && !!b.last && b.last !== p && !!b.last.i && (b.kind === 'pass' || b.kind === 'lob'); }
  /* الاستلام: يحدد جزء الجسم من ارتفاع الكرة، والقدم من جهتها، وجودة اللمسة من المهارة والسرعة والضغط، ثم يوجه الكرة إلى الحركة التالية */
  gain(p, by, part) {
    const b = this.ball, prev = b.passBy, how = by || (b.lastTeam !== p.team && b.kind !== 'loose' && b.kind !== '' ? 'intercept' : prev && prev.team === p.team && prev !== p ? 'receive' : 'loose'); if (b.flags && b.flags.has(p.id) && b.lastTeam === p.team) { this.stats[p.team].off++; this.dead('freekick', 1 - p.team, clamp(p.x, -50, 50), clamp(p.z, -32, 32), { offside: true, p }); return; }
    if (prev && prev.team === p.team && prev !== p) this.stats[p.team].ok++; b.passBy = null; b.flags = null;
    if (prev && prev.team === p.team) p.assist = prev; else p.assist = null;
    const u = this.U[p.team], hu = this.hum(p.team), C = CFG.player.touch, y = b.y, k = part || (y > .95 ? 'chest' : y > .5 ? 'thigh' : 'foot'); let away = 0, dir = p.rot;
    if (p.i && how !== 'tackle' && b.touchBy !== p && !u.buf) {
      const rx = b.vx - p.vx, rz = b.vz - p.vz, rv = hyp(rx, rz) + Math.abs(b.vy) * .6, near = this.pressure(p); dir = this.nextWay(p, hu, near);
      /* القدم القوية ما أمكن، والأخرى إن جاءت الكرة بعيدة في جهتها أو ضاق الوقت */
      const rel = angd(Math.atan2(b.x - p.x, b.z - p.z), p.rot), R = Math.abs(rel), foot = k === 'foot' && R > .5 && R < 2.6 && (rel < 0 ? -1 : 1) !== p.foot && (near < 2 || R > 1.15) ? -p.foot : p.foot; p.weak = k === 'foot' && foot !== p.foot; if (k === 'foot') p.tf = foot;
      const bad = clamp((rv - C.free) * C.rate, 0, C.max) * (1.75 - p.dri) * (1 + CFG.player.fatigue.touch * (1 - p.stam)) * (p.sp > 6 ? C.running : 1) * (near < 1.8 ? C.pressed + (.78 - p.com) * .8 : 1) * (p.weak ? 1 + (C.weak - 1) * (1.7 - p.wf) / .9 : 1) * ({ chest: C.chest, thigh: C.thigh, head: C.head }[k] || 1) * (hu ? C.human : 1);
      if (Math.random() < bad) { /* لمسة ثقيلة: تفلت وتبقى قريبة */
        const a = Math.atan2(b.vx * .35 + p.vx + rnd(-1.5, 1.5), b.vz * .35 + p.vz + rnd(-1.5, 1.5)), v = p.sp * .9 + rnd(1.6, 3.4); b.vx = Math.sin(a) * v; b.vz = Math.cos(a) * v; b.vy = Math.max(0, rnd(-1, 1.4)); Object.assign(b, spinOf(b.vx, b.vz, v / BR, 0)); this.free(); b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.target = p; b.touchBy = p; b.kick++; p.cd = .22; this.path = this.predict(); this.pathAge = 0; p.touch = { k, q: 'heavy', foot, weak: p.weak }; this.on('touch', p); return; }
      const run = p.sp > 4.5 || p.ws > 4.5; away = k === 'foot' ? (run ? C.away : near < 2.2 ? .1 : .28) * (1.25 - p.dri * .4) : .1; p.touch = { k, q: k !== 'foot' ? k : run ? 'running' : near < 2.4 || p.dri > .84 ? 'controlled' : 'normal', foot, weak: p.weak };
      p.tch = { t: C.time, a: dir, d: away, k }; if (!p.an && k !== 'foot') { this.anim(p, AN.bump); p.mv = k === 'chest' ? 1 : k === 'thigh' ? 2 : 3; } else if (!p.an && p.sp < 2.4 && rv > 6) { this.anim(p, AN.bump, foot); p.mv = 4; } this.on('touch', p);
    } b.touchBy = null;
    p.cush = p.i && how !== 'tackle' ? { t: 0, vx: b.vx, vz: b.vz } : null; this.own(p, how); b.vx = b.vy = b.vz = 0; p.think = !hu && how === 'receive' && b.y < .5 && Math.random() < CFG.ball.pass.oneTouch + (p.pas - .75) ? .01 : rnd(.1, .3) * (hu ? 1 : this.D.think); p.keep = 0; p.hold = 0; p.shield = 0; p.safe = hu ? .7 : .35; if (!hu && p.i) p.dd = dir;
    if (hu) { this.take(p.team, p); if (u.buf) { const q = u.buf; u.buf = null; this.carry(0); if (q.a === 'shoot') this.on('first', p); this.exec(p, q.a, q.pow, q.mod); } }
  }
  /* إلى أين يوجه لمسته الأولى؟ المستخدم: عصاه. الذكاء: إلى الأمام بعيداً عن أقرب خصم */
  nextWay(p, hu, near) {
    const I = this.U[p.team].inp; if (hu) return I.mag > .2 ? Math.atan2(I.x, I.z) : p.rot; const s = this.dir[p.team], [o] = this.near(p.x, p.z, this.act(1 - p.team)), g = Math.atan2(s * 18, -p.z * .35); if (near > 5) return g;
    const f = Math.atan2(p.x - o.x, p.z - o.z), e = angd(f, g); return g + clamp(e, -1.5, 1.5) * clamp((5 - near) / 3.5, 0, 1);
  }
  /* هل الكرة حرة بين اللمسات الآن؟ أثناء الجري العادي فقط. في المهارة والركلة والاستلام والوقوف تتولاها القدم مباشرة */
  rolls(p, sk, T) { const C = p.cush; return p.i > 0 && this.state === 'play' && sk < 0 && !p.wind && !T && p.stun <= 0 && (!p.an || p.an === AN.cut) && p.sp > (p.roll ? .7 : 1) * CFG.player.dribble.from && !(C && C.t < CFG.player.control.cushion); }
  /* المراوغة لمسة بلمسة: القدم تدفع الكرة عند خطوتها، ثم تتدحرج الكرة وحدها وتبطئ حتى يلحق بها. لا شيء يشدها بين اللمستين */
  dribble(p, h) {
    const b = this.ball, D = CFG.player.dribble, R = p.roll || (p.roll = { t: 9, n: 0, s: null }); R.t += h; { const v = hyp(b.vx, b.vz), k = v > .01 ? Math.max(0, v - D.drag * h) / v : 0; b.vx *= k; b.vz *= k; b.x += b.vx * h; b.z += b.vz * h; }
    const c = Math.floor((p.ph / 6.2832 - .42) * 2), step = R.s !== null && c !== R.s; R.s = c; const foot = c & 1 ? -1 : 1, go = p.ws > 1, dx = go ? p.wx : Math.sin(p.rot), dz = go ? p.wz : Math.cos(p.rot), rx = b.x - p.x, rz = b.z - p.z, gap = hyp(rx, rz), f = rx * dx + rz * dz, bv = hyp(b.vx, b.vz), want = go ? p.ws : 0;
    if (gap > D.lose) { this.free(); Object.assign(b, { kind: 'loose', passBy: null, flags: null, last: p, lastTeam: p.team, target: p }); b.kick++; b.touchBy = p; p.roll = null; this.path = this.predict(); this.pathAge = 0; this.tick = 0; return; } /* لمسة طويلة: الكرة لمن يصل أولاً */
    const turn = bv > .6 ? Math.abs(angd(Math.atan2(dx, dz), Math.atan2(b.vx, b.vz))) : 9, off = turn > D.turn || bv > want + D.over, near = gap < .3 || f < D.under && gap < D.reach; if (!(near && R.t > .1 || gap < D.reach && (step && (off || R.t > R.n - .06) || off && p.an === AN.cut && R.t > .12))) return;
    /* أين سيكون بعد T ثانية وهو يتجه حيث يريد؟ هناك تلاقيه الكرة، أمام القدم التي ستلمس */
    const wx = dx * want, wz = dz * want, ex = wx - p.vx, ez = wz - p.vz, e = hyp(ex, ez) || 1, sp = Math.max(1.5, p.sp), P = STRIDE(sp) / sp / 2, [o, od] = this.near(b.x, b.z, this.act(1 - p.team)), tight = o && od < D.press ? D.tight : 1, n = Math.max(1, Math.round((D.time + D.perSpeed * Math.max(0, sp - 3)) * tight * (1.24 - .3 * p.dri) / P)), T = n * P, A = D.acc, ta = Math.min(T, e / A), m = A * (ta * T - ta * ta / 2) / e, next = n & 1 ? -foot : foot, sd = .1 * next + (tight < 1 ? .12 * -Math.sign(angd(Math.atan2(o.x - p.x, o.z - p.z), Math.atan2(dx, dz))) : 0);
    const r = D.ahead + D.reachPer * sp, X = p.x + p.vx * T + ex * m + dx * r - dz * -sd, Z = p.z + p.vz * T + ez * m + dz * r - dx * sd; let vx = (X - b.x) / T, vz = (Z - b.z) / T; const v = hyp(vx, vz) || .01, bad = D.err * (1.3 - p.dri) * (1 + Math.max(0, sp - 6) * .35) * (1 + (1 - p.stam) * .4), V = Math.min(D.max, (v + D.drag * T / 2) * (1 + gauss() * bad)), a = Math.atan2(vx, vz) + gauss() * bad * .5;
    b.vx = Math.sin(a) * V; b.vz = Math.cos(a) * V; if (p.dash > 0) { b.vx *= D.dash; b.vz *= D.dash; } R.t = 0; R.n = T; R.f = foot; p.tf = next; p.tapT = this.t; p.taps = (p.taps || 0) + 1;
  }
  carry(h) {
    const b = this.ball, p = b.owner, px = b.x, pz = b.z;
    if (p.an === AN.hold) { const X = PL - CFG.keeper.inside; /* الكرة في يديه لا تعبر خط المرمى، ولو دفعه أحد أو أمسكها واقفاً عليه: يخطو إلى الملعب */
      if (Math.abs(p.x) > X) { const s = Math.sign(p.x); if (p.vx * s > 0) p.vx = 0; p.x -= s * Math.min(Math.abs(p.x) - X, 2.4 * h); }
      if (p.rel && p.mv > 3) { const R = p.rel, e = angd(R.dir, p.rot); p.rot += clamp(e, -9 * h, 9 * h); const [fw, y, sd] = handPath(p.mv, 1 - Math.max(0, R.t) / HIT[p.mv + 3]), S = Math.sin(p.rot), C = Math.cos(p.rot), k = p.side < 0 ? 1 : -1; b.x = clamp(p.x + S * fw + C * sd * k, .2 - PL, PL - .2); b.z = p.z + C * fw - S * sd * k; b.y = y; b.vx = p.vx; b.vz = p.vz; b.vy = 0; if ((R.t -= h) <= 0) { p.rel = null; R.fn(); } return; }
      const f = p.grab ? Math.min(1, (p.grab.t += h) / (p.mv === 3 ? .3 : CFG.keeper.gather)) : 1, g = f * f * (3 - 2 * f); /* يسحبها من حيث أمسكها إلى صدره، ولا تقفز */ const deep = p.mv === 7, ly = p.mv === 3 || deep ? 1 - smooth01((p.at - (deep ? .5 : 1.35)) / .6) : 0, fw = .34 + (deep ? .42 : p.mv === 3 ? .12 * smooth01(p.at / .3) : 0) * ly + (p.mv === 1 ? .4 * smooth01(p.at / .22) * (1 - smooth01((p.at - .45) / .4)) : 0); b.x = p.x + Math.sin(p.rot) * fw; b.z = p.z + Math.cos(p.rot) * fw; /* طريق اليدين كما في التسجيلات: من الأرض إلى الصدر، ومن فوق الرأس إليه، وعلى العشب حتى ينهض */ b.y = deep ? 1.12 - .94 * ly : p.mv === 3 ? .3 + .82 * smooth01((p.at - 1.35) / .6) : p.mv === 1 ? .3 + .56 * smooth01((p.at - .06) / .36) + .26 * smooth01((p.at - 1) / .35) : p.mv === 2 ? 1.95 - 1.15 * smooth01((p.at - .06) / .42) + .32 * smooth01((p.at - .6) / .5) : 1.12; if (f < 1) { b.x += p.grab.x * (1 - g); b.y += p.grab.y * (1 - g); b.z += p.grab.z * (1 - g); } else p.grab = null; b.x = clamp(b.x, .2 - PL, PL - .2); b.vx = p.vx; b.vz = p.vz; b.vy = 0; return; }
    if (!p.i && this.inBox(p, p.team) && !p.feet) { this.hold(p); return; }
    if (p.nextSkill && p.an === AN.spin && p.at >= COMBO.at * SLEN[p.mv]) { const n = p.nextSkill; p.nextSkill = null; this.skill(p, n.x, n.z, n.mod); if (b.owner !== p) return; }
    /* القدم المختارة هي التي تلمس: اليسرى بعد اليمنى بنصف خطوة */ const u = ((p.ph / 6.2832 - (p.tf < 0 ? .92 : .42)) % 1 + 1) % 1, push = Math.sin(Math.PI * Math.pow(u, .62)), sk = p.an === AN.spin ? p.mv : -1, w = sk < 0 ? 0 : Math.sin(Math.min(1, p.at / SLEN[sk]) * Math.PI), G = CFG.player.control;
    /* القدم التي تلمس الكرة: تتغير مع اتجاه الدوران، وتبعد الكرة عن أقرب خصم */
    if (u < .08 || p.tf === undefined) { const [o, d] = this.near(p.x, p.z, this.act(1 - p.team)), a = o ? angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot) : 0, turn = p.ws > 1 ? angd(Math.atan2(p.wx, p.wz), p.rot) : 0; p.tf = d < 2.6 && Math.abs(a) > .35 && Math.abs(a) < 2.6 ? (a > 0 ? -1 : 1) : Math.abs(turn) > .3 ? (turn > 0 ? -1 : 1) : p.foot; } p.ts = (p.ts || 0) + (p.tf - (p.ts || 0)) * Math.min(1, h * 7);
    const T = p.tch; if (T && (T.t -= h) <= 0) p.tch = null; const tq = T && T.t > 0 ? Math.sin(Math.min(1, 1 - T.t / CFG.player.touch.time) * Math.PI) * T.d : 0;
    if (h) { const a = p.sp > 1 ? Math.atan2(p.vx, p.vz) : p.rot; p.sway = (p.sway || 0) * Math.exp(-h / .35) + Math.abs(angd(a, p.swA ?? a)); p.swA = a; } /* كم غيّر اتجاهه للتو */
    const heavy = 1 + (.82 - p.dri) * G.loose + (p.sp > 6.2 ? .12 : 0), [r, sd] = sk >= 0 ? this.skillBall(p, sk, w) : p.wind ? [p.an === AN.kick && (p.mv === 3 || p.mv === 13) ? G.heel : G.plant, (p.an === AN.kick && p.mv === 12 ? .16 : -.12) * p.side] : /* قبل الركلة تقع قدم الارتكاز بجانب الكرة، فتصير في مدى الساق */ [.4 + G.front * Math.min(4, p.sp) + (G.push + G.perSpeed * p.sp) * push * heavy + (p.dash > 0 ? .25 * push : 0), -.1 * p.ts], k = Math.min(1, h * (p.wind ? G.step : p.sp > 3 ? G.lagRun : G.lag) * (.72 + .36 * p.dri)), S = Math.sin(p.rot), C = Math.cos(p.rot); const qx = tq ? Math.sin(T.a) * tq : 0, qz = tq ? Math.cos(T.a) * tq : 0; const X = p.x + S * r + C * sd + qx, Z = p.z + C * r - S * sd + qz; if (h && p.roll && !this.rolls(p, sk, T)) { p.roll = null; if (!p.wind) p.cush = { t: 0, vx: b.vx, vz: b.vz }; } const U = p.cush;
    /* أول لحظات الاستلام: القدم تمتص سرعة الكرة، فتبطئ في بضعة إطارات بدل أن تقف في إطار واحد. نابض مخمّد يبدأ بسرعة الكرة نفسها */
    if (h && this.rolls(p, sk, T)) { this.dribble(p, h); if (b.owner !== p) return; }
    else if (U && h && U.t < G.cushion && !p.wind && sk < 0) { const w = G.absorb, E = Math.exp(-w * h), ax = b.x - X, az = b.z - Z, ux = U.vx - p.vx, uz = U.vz - p.vz, cx = ux + w * ax, cz = uz + w * az; U.t += h; b.x = X + (ax + cx * h) * E; b.z = Z + (az + cz * h) * E; U.vx = p.vx + (ux - w * cx * h) * E; U.vz = p.vz + (uz - w * cz * h) * E; }
    else { if (h) p.cush = null; b.x += (X - b.x) * k; b.z += (Z - b.z) * k; } b.y += (BR - b.y) * Math.min(1, h * (T && T.k !== 'foot' ? 6.5 : 12));
    if (h) { if (!p.roll) { b.vx = (b.x - px) / h; b.vz = (b.z - pz) / h; } b.wz = -b.vx / BR; b.wx = b.vz / BR; } b.vy = 0; b.wy = 0; p.safe -= h;
    if (this.lines()) return;
    for (const o of this.act(1 - p.team)) {
      if (o.stun > 0 || o.cd > 0 || o.an === AN.slide) continue; const d = hyp(o.x - b.x, o.z - b.z); if (d > G.steal) continue;
      if (!o.i) { if (this.inBox(b, o.team) && Math.random() < h * 5.5 * o.gk) { p.stun = .5; p.cd = .7; this.hold(o); this.stats[o.team].save++; return; } continue; }
      const DU = CFG.duel, F = DU.front, face = Math.cos(angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot)), front = face > .6 && p.sp > F.sprint && !(p.boost > 0) && p.sway < F.turn ? Math.min(F.max, 1 + (p.sp - F.sprint) * F.k) : 1; /* يجري مستقيماً في وجه مدافع: الكرة تصل إلى المدافع أولاً */
      const hu = this.hum(o.team), user = hu && o === this.U[o.team].ctl; let rate = user ? (this.U[o.team].inp.press ? DU.ratePress : this.U[o.team].inp.jock ? DU.rateJockey : DU.rateUser) : hu ? 1.3 : DU.rate * this.D.tack * (o.duel > 0 || front > 1 ? 1 : .4);
      if (this.human < 0) rate = DU.rate; rate *= Math.exp(this.edge(o, p) * 1.7) * (1 + clamp(this.po.gap - .55, -.2, .8) * DU.weights.timing); rate *= front; if (face < -.2) rate *= .3; if (p.sp > 6.5) rate *= 1.15; if (p.shield > 0 && face < .3) rate *= clamp(1.35 - p.str, .3, .8); if (p.boost > 0) rate *= .25; if (p.dash > 0) rate *= TUNE.dash.loose; if (p.safe > 0) rate *= .2; if (p.an === AN.hop) continue; if (face < -.4 && p.i && Math.random() < h * DU.foul.back * (.4 + o.agg * .8)) { this.foul(o, p); return; }
      if (face >= -.4 && p.i && !user && p.sp > 3 && hyp(o.x - p.x, o.z - p.z) < DU.foul.reach && Math.random() < h * DU.foul.near * (.4 + o.agg * .8)) { this.foul(o, p); return; } /* يمسكه أو يدوس قدمه وهو يزاحمه */
      if (Math.random() < rate * h) {
        this.anim(o, AN.poke); this.steal(o, p, .62); return;
      }
    }
  }
});
