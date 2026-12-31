/* حركة الأجسام وتصادمها */
extend(class {
  /* حارس مستلقٍ على العشب: جسمه طويل، لا نقطة. من يصل إليه يلتف حوله ولا يدوس عليه */
  aroundKeeper(k, h) {
    /* الحارس والكرة في يديه: الخصم يتراجع عنه ولا يلتصق به */ if (!k.off && k.an === AN.hold && this.ball.owner === k && k.holdT > .2) { const W = CFG.player.contact.keeper; for (const q of this.pl) { if (q.team === k.team || q.off || q.an === AN.fall || q.an === AN.slide) continue; const dx = q.x - k.x, dz = q.z - k.z, d = hyp(dx, dz) || .01; if (d >= W) continue; const nx = dx / d, nz = dz / d, out = Math.min(W - d, 2.4 * h), vn = q.vx * nx + q.vz * nz; q.x += nx * out; q.z += nz * out; if (vn < 0) { q.vx -= nx * vn; q.vz -= nz * vn; } } }
  }
  /* تصادم الأجسام: دفع متبادل حسب الكتلة، والالتحام القوي يُفقد التوازن */
  bodies(h) {
    const b = this.ball, L = this.pl;
    this.aroundKeeper(L[0], h); this.aroundKeeper(L[11], h); this.tumble(h);
    for (let i = 0; i < 22; i++) { const p = L[i]; if (p.off) continue; for (let j = i + 1; j < 22; j++) {
      const q = L[j]; if (q.off) continue; const dx = q.x - p.x, dz = q.z - p.z; if (dx > 2.4 || dx < -2.4 || dz > 2.4 || dz < -2.4) continue; const d = hyp(dx, dz) || .01; if (d < CFG.duel.battle.reach && p.team !== q.team) this.battle(p, q, dx / d, dz / d, d, h); if (d > CFG.player.contact.gap) { const lg = CFG.player.contact.gap + Math.max(this.legRoom(p, dx, dz, d), this.legRoom(q, -dx, -dz, d)); if (d < lg) { const w = Math.min(lg - d, CFG.player.contact.legV * h) / d, wp = p.an ? .25 : .75; p.x -= dx * w * wp; p.z -= dz * w * wp; q.x += dx * w * (1 - wp); q.z += dz * w * (1 - wp); } if (d < 2.4) this.avoid(p, q, dx, dz, h); continue; }
      const nx = dx / d, nz = dz / d, dn = p.an === AN.fall || q.an === AN.fall || p.an === AN.slide || q.an === AN.slide, hp = p.an === AN.hold, hq = q.an === AN.hold, pm = hp ? 900 : p.mass, qm = hq ? 900 : q.mass, M = pm + qm, k = (CFG.player.contact.gap - d) * (dn ? .25 : .55); p.x -= nx * k * qm / M; p.z -= nz * k * qm / M; q.x += nx * k * pm / M; q.z += nz * k * pm / M; if (dn) continue; /* الحارس والكرة في يديه لا يُدفع */
      const vn = (q.vx - p.vx) * nx + (q.vz - p.vz) * nz; if (vn >= 0) continue; const J = -vn * CFG.player.contact.push * pm * qm / M; /* الدفعة تتوزع على بضع خطوات: الجسم ليّن، ولا يقف فجأة */ p.vx -= nx * J / pm; p.vz -= nz * J / pm; q.vx += nx * J / qm; q.vz += nz * J / qm;
      if (vn > -3.4 || p.team === q.team) continue; if (vn < -4.6) this.on('bump', -vn);
      for (const [a, o, sg] of [[p, q, 1], [q, p, -1]]) {
        if (a.an || a.stun > 0 || !a.i || o.tk) continue; /* من يتدخل على الكرة يُحكم على تدخله وحده، لا على دفعته */ const hit = -vn * o.mass / a.mass * (1 + (o.str - a.str) * CFG.duel.shoulder.str + (o.bal - a.bal) * .4) * (b.owner === a ? .85 : 1) * (a.shield > 0 ? .8 : 1) * rnd(.7, 1.2); if (hit > 2.5) a.jolt = this.t; if (hit < CFG.duel.shoulder.min) continue;
        /* دفعة عادية: يهتز. أقوى من توازنه: يتعثر ويحاول اللحاق بنفسه. أقوى بكثير: يسقط بلا خطأ */
        const U = CFG.duel.stumble, side = Math.sign(Math.cos(a.rot) * nx * sg - Math.sin(a.rot) * nz * sg) || 1, firm = hit - (a.bal - .75) * U.bal + (1 - a.stam) * .8, down = firm > U.fall && a.sp > 1.5;
        if (down) { this.drop(a, o); this.downed(a, 1); this.knock(a, CFG.rules.injury.fall); this.on('stumble', { p: a, down }); } else { this.anim(a, AN.bump, side); a.stun = .3; if (firm > U.min && a.sp > 2) { a.mv = 5; a.stun = U.stun; this.on('stumble', { p: a, down }); } }
        if (b.owner === a) { const back = Math.cos(angd(Math.atan2(nx * sg, nz * sg), a.rot)) < -.55; if (back && hit > 5.4 && this.state === 'play' && Math.random() < CFG.duel.shoulder.foul * (.4 + o.agg * .8)) { this.foul(o, a); return; } if (Math.random() < CFG.duel.shoulder.lose + (.75 - a.bal)) { this.free(); b.kind = 'loose'; b.passBy = null; b.flags = null; b.kick++; b.target = null; b.vx = a.vx * .8 + rnd(-2, 2); b.vz = a.vz * .8 + rnd(-2, 2); a.cd = .35; this.path = this.predict(); this.pathAge = 0; this.tick = 0; } }
      }
    } }
  }
  /* كتف بكتف: اثنان يجريان جنباً إلى جنب على الكرة. الأقوى والأثبت يزيح الآخر قليلاً قليلاً ويبطئه، ويهز توازنه */
  brawn(a) { const W = CFG.duel.battle; return a.str * W.str + a.bal * W.bal + (a.mass - 75) * W.mass + a.stam * W.stam; }
  battle(p, q, nx, nz, d, h) {
    const W = CFG.duel.battle, b = this.ball, o = b.owner, F = this.chase, hot = a => a === o || F && F[a.team][0] === a; if (this.state !== 'play' || !p.i || !q.i || !hot(p) || !hot(q)) return; if (p.an && p.an !== AN.cut || q.an && q.an !== AN.cut || p.stun > 0 || q.stun > 0 || p.tk || q.tk || p.sp < W.from || q.sp < W.from) return;
    const al = (p.vx * q.vx + p.vz * q.vz) / (p.sp * q.sp), side = Math.abs(nx * p.vz - nz * p.vx) / p.sp; if (al > .7 && side < .75 && (p === o || q === o)) this.grab(p === o ? q : p, o, h); if (al < .5 || side < .45 || hyp(b.x - p.x, b.z - p.z) > W.ball) return;
    const pow = a => this.brawn(a) + (a.shield > 0 ? .1 : 0) + (a === o ? W.owner : 0), e = clamp(pow(p) - pow(q), -.6, .6), k = Math.min(1, (W.reach - d) / .25) * side, f = W.push * k * h; /* e موجب: p أقوى */
    const vp = f * (.35 - e), vq = f * (.35 + e); p.vx -= nx * vp; p.vz -= nz * vp; q.vx += nx * vq; q.vz += nz * vq; const lo = e > 0 ? q : p, sl = 1 - Math.min(.5, Math.abs(e)) * W.slow * k * h; lo.vx *= sl; lo.vz *= sl;
    for (const [a, g] of [[p, 1], [q, -1]]) { const L = Math.sign(Math.cos(a.rot) * nx * g - Math.sin(a.rot) * nz * g) || 1; a.lean = clamp((a.lean || 0) + L * h * 7, -1, 1); a.leanT = this.t; } if (Math.abs(e) > .12 && lo === o && Math.random() < h * W.jolt * Math.abs(e)) lo.jolt = this.t;
  }
  /* يلاحقه من الخلف وهو يجري بالكرة: يمد يده ويشد قميصه لحظة، فيبطئ قليلاً. وقد يراه الحكم */
  grab(c, a, h) {
    const P = CFG.duel.pull, f = ((c.x - a.x) * a.vx + (c.z - a.z) * a.vz) / a.sp; if (f > -.25 || a.sp < P.from) return;
    if (!(c.pull > this.t)) { if ((c.pullN || 0) > this.t || Math.random() > h * P.rate * (.4 + c.agg)) return; c.pull = this.t + P.t; c.pullN = this.t + P.rest; c.pullF = Math.random() < P.foul * (.4 + c.agg) ? this.t + P.t * .7 : 0; if (this.plP) this.plP.gd = 0; this.plP = c; c.gd = Math.cos(c.rot) * (a.x - c.x) - Math.sin(c.rot) * (a.z - c.z) > 0 ? 1 : -1; }
    const k = 1 - P.hold * h; a.vx *= k; a.vz *= k; if (c.pullF && this.t > c.pullF) { c.pullF = 0; this.foul(c, a); }
  }
  /* يتفادى الاصطدام قبل وقوعه: ينحرف كل منهما قليلاً إلى جهته. لا يعمل بين المتنافسين على الكرة، ولا على لاعبك أنت */
  avoid(p, q, dx, dz, h) {
    const C = CFG.player.contact, vx = q.vx - p.vx, vz = q.vz - p.vz, vv = vx * vx + vz * vz; if (vv < 2.2) return; const t = -(dx * vx + dz * vz) / vv; if (t <= 0 || t > C.ahead) return;
    let mx = dx + vx * t, mz = dz + vz * t; const miss = hyp(mx, mz); if (miss > C.room) return; const b = this.ball, o = b.owner, F = this.chase, first = a => a === o || F && (F[0][0] === a || F[1][0] === a); if (p.team !== q.team && first(p) && first(q)) return;
    if (miss < .06) { const v = Math.sqrt(vv); mx = -vz / v; mz = vx / v; } else { mx /= miss; mz /= miss; } const k = C.steer * (1 - miss / C.room * .6) * (1 - t / C.ahead * .5) * h;
    for (const [a, c, g] of [[p, q, -1], [q, p, 1]]) { if (a.an || a.stun > 0 || a.tk || !a.i || a === o || a === this.U[a.team].ctl && this.hum(a.team) || a.sp < 1) continue; const w = first(a) && !first(c) ? .3 : 1; a.vx += mx * k * g * w; a.vz += mz * k * g * w; }
  }
  /* اللعب متوقف: لا أحد يقف في مكان غيره. يتباعدان بهدوء، ومن على العشب أو من سينفّذ الركلة لا يتحرك */
  apart(h) {
    const G = CFG.player.contact.idle, still = p => p.an === AN.fall || p.an === AN.knee || p.an === AN.dive || p.an === AN.hold || p.wall || p.an === AN.sad && p.mv === 9 || this.sp && p === this.sp.taker, low = p => p.an === AN.fall || p.an === AN.knee || p.an === AN.dive;
    for (let i = 0; i < 22; i++) { const p = this.pl[i]; if (p.off) continue; for (let j = i + 1; j < 22; j++) {
      const q = this.pl[j]; if (q.off) continue; const dx = q.x - p.x, dz = q.z - p.z, R = low(p) || low(q) ? G.low : G.room; if (dx > R || dx < -R || dz > R || dz < -R) continue; const d = hyp(dx, dz), a = still(p), b = still(q); if (d >= R || a && b) continue;
      const nx = d > .02 ? dx / d : Math.sin(p.id * 2.4), nz = d > .02 ? dz / d : Math.cos(p.id * 2.4), k = Math.min(R - d, G.v * h), w = a ? 0 : b ? 1 : .5; p.x -= nx * k * w; p.z -= nz * k * w; q.x += nx * k * (1 - w); q.z += nz * k * (1 - w);
      const vn = (q.vx - p.vx) * nx + (q.vz - p.vz) * nz; if (vn < 0) { p.vx += nx * vn * w; p.vz += nz * vn * w; q.vx -= nx * vn * (1 - w); q.vz -= nz * vn * (1 - w); }
    } }
  }
  /* الكرة الحرة تتدحرج بعيداً عنه: يجري أسرع منها حتى يلمسها، لا بسرعتها خلفها */
  hunt(p, q, v) {
    const b = this.ball, dx = b.x - p.x, dz = b.z - p.z, d = hyp(dx, dz), C = CFG.team.chase; if (b.owner || b.y > 1 || d > C.hunt || d < .05 || b.vx * dx + b.vz * dz < 0) { this.go(p, q.x, q.z, v, .12); return; }
    const x = dx / d * C.close + b.vx, z = dz / d * C.close + b.vz; this.setv(p, x, z, Math.min(v, hyp(x, z)));
  }
  setv(p, x, z, s) { const l = hyp(x, z); if (l < .001) { p.ws = 0; return; } p.wx = x / l; p.wz = z / l; p.ws = s; }
  go(p, x, z, s, tol = .4) { const dx = x - p.x, dz = z - p.z, d = hyp(dx, dz); if (d < tol) p.ws = 0; else this.setv(p, dx, dz, Math.min(s, d * 2.2 + .6)); }
  /* النَّفَس القصير: جري سريع بالكرة أو خلف حاملها يقطعه في ثوانٍ، والهدوء يعيده. من انقطع نفسه تضعف تمريرته وتسديدته حتى يسترد أنفاسه */
  gasp(p) { const F = CFG.player.puff; return this.cfg.solo ? 0 : clamp((F.low - p.puff) / F.low, 0, 1); }
  breath(p, h) {
    const F = CFG.player.puff, o = this.ball.owner, mine = o === p, U = this.U[p.team], hunt = o && o.team !== p.team && (p === U.ctl && this.hum(p.team) ? U.inp.press : p.role === 'press'); if (p.sp > F.v && (mine || hunt)) p.puff = Math.max(0, p.puff - h * (mine ? 1 : F.chase) / (F.t * (.4 + .6 * p.stam))); else p.puff = Math.min(1, p.puff + h / F.back);
  }
  move(p, h) {
    if (p.lean && this.t - p.leanT > .08) { p.lean *= Math.exp(-7 * h); if (Math.abs(p.lean) < .02) p.lean = 0; }
    if (p.an) { p.at += p.an === AN.dive && p.slow ? h * p.slow : h; const L = p.an === AN.kick ? KLEN[p.mv] : p.an === AN.spin ? SLEN[p.mv] : p.an === AN.bump && p.mv === 5 ? STUMBLE : p.an === AN.sad ? SADLEN[p.mv] : p.an === AN.head && p.mv === 2 ? 1.65 : p.an === AN.head && p.mv === 4 ? 1.5 : p.an === AN.head && p.mv === 5 ? .84 : p.an === AN.fall ? FALLEN[p.mv] : p.an === AN.dive ? DIVLEN[p.mv] : p.an === AN.poke && p.mv ? .52 : p.an === AN.hop && p.mv ? .72 : ANLEN[p.an]; if (p.at > L) { p.an = 0; p.at = 0; if (p.dive) p.dive = null; } } if (!p.an && p.tripAt > this.t - .7 && this.state === 'play') this.trips(p, p, 3);
    p.cutCd = (p.cutCd || 0) - h; let tx = p.wx * p.ws, tz = p.wz * p.ws, acc = 16, gain = 0; const v0 = hyp(p.vx, p.vz), top = 8.6, user = p === this.U[p.team].ctl;
    /* الكرة تدحرجت أبعد من قدمه: يصل إليها أولاً ثم يغيّر اتجاهه أو يبطئ */
    const wd = p.i && p.wind && !p.wind.come && this.state === 'play'; /* وقبل الركلة: يلحق كرته أولاً */ if ((p.roll || wd) && this.ball.owner === p) { const D = CFG.player.dribble, b = this.ball, rx = b.x - p.x, rz = b.z - p.z, g = hyp(rx, rz), q = clamp((g - (wd ? CFG.player.control.plant : D.chase)) / .3, 0, 1); if (q > 0) { const v = Math.max(p.ws, Math.min(top, hyp(b.vx, b.vz) + 1.2)), al = p.ws > .5 ? Math.max(0, (rx * p.wx + rz * p.wz) / g) : 0, k = q * (al > .94 && p.ws > hyp(b.vx, b.vz) - .5 ? 0 : 1) * D.fetch; tx += (rx / g * v - tx) * k; tz += (rz / g * v - tz) * k; } }
    if (p.an === AN.head && (p.mv === 2 || p.mv === 4) && p.at > .42 && !(p.stun > 0)) p.stun = (p.mv === 2 ? 1.6 : 1.45) - p.at; /* ارتمى برأسه: يحتاج أن ينهض */
    const owned = p.an && this.rootCarry(p, h), aim = p.an && !owned && p.stun <= 0 && this.rootAim(p, tx, tz);
    if (owned) { tx = p.vx; tz = p.vz; }
    else if (p.an === AN.knee) { tx = tz = 0; acc = 4.2; }
    else if (p.an === AN.bump && p.mv === 5) { const k = p.at / STUMBLE; tx = p.vx * .8 + tx * .25 * k; tz = p.vz * .8 + tz * .25 * k; acc = 7; } /* خطوات متعثرة: يحمله اندفاعه ولا يقدر على تغيير اتجاهه */
    else if (p.an === AN.poke && p.mv && !p.tk && p.at > .05 && p.at < .4) { const L = CFG.duel.lunge; tx *= L.keep; tz *= L.keep; acc = L.acc; } /* مدّ ساقه: قدمه الأخرى مغروسة فيبطئ جسمه معها */
    else if (p.stun > 0 || p.an === AN.fall || p.an === AN.dive) { tx *= .15; tz *= .15; acc = 11; }
    else if (p.an === AN.head && p.mv !== 1 && p.at > CFG.player.air.from && p.at < CFG.player.air.end) { const A = CFG.player.air; if (p.at < A.to) acc = A.acc; else { tx *= A.land; tz *= A.land; acc = 20; } } /* في الهواء لا يغيّر اتجاهه، وعند الهبوط تمتص ركبتاه السرعة */
    else if (aim) { [tx, tz] = aim; acc = CFG.player.accel.root; }
    else {
      const dot = tx * p.vx + tz * p.vz, turn = v0 > .5 && p.ws > .5 ? Math.abs(angd(Math.atan2(tx, tz), Math.atan2(p.vx, p.vz))) : 0;
      const A = CFG.player.accel; if (p.an === AN.cut) acc = A.cut * (user ? 1.15 : 1); else if (dot > 0 && p.ws > v0) acc = (user ? A.user : A.ai) * (1 - A.fade * Math.min(1, v0 / top)) * (1 + (p.acc - .77) * A.skill) * (1 - CFG.player.fatigue.acc * (1 - p.stam)); else { acc = user ? CFG.player.brake.user : CFG.player.brake.ai; if (p.ws < .3) acc *= CFG.root.stop.base - CFG.root.stop.fade * v0 / top; } if (p.dash > 0) acc *= TUNE.dash.acc; if (turn > A.turnFrom) acc = Math.max(acc, (user ? A.turnUser : A.turnAi) * (.55 + .45 * Math.min(1, turn)) * (1 + (p.acc - .77) * A.skill + (p.bal - .75) * .3) * (1 - CFG.player.fatigue.acc * (1 - p.stam)) * (1 - A.heavy * clamp((v0 - 4) / 3.5, 0, 1)));
      /* وزن الجسم: الكبح والانعطاف القوي يبدآن بغرس القدم، فتزيد قوتهما في عُشر ثانية ولا تظهر كاملة فوراً */ { const hard = v0 > 3.2 && (turn > .6 || p.ws < v0 - 1.5); p.pl0 = hard ? Math.min(1, (p.pl0 || 0) + h / A.plantT) : Math.max(0, (p.pl0 || 0) - h * 6); if (hard) acc *= A.plant0 + (1 - A.plant0) * p.pl0; }
      /* تسارع حقيقي: الخطوات الأولى قوية، ثم يزيد ببطء حتى السرعة القصوى. لا يقفز إليها في نصف ثانية */
      if (p.i && this.state === 'play') { const Q = A.late, f = smooth01((v0 - Q.from) / (Q.to - Q.from)), g0 = (user ? A.user : A.ai) * (1 - A.fade * Math.min(1, v0 / top)), g1 = (user ? Q.user : Q.ai) * (1 + (p.acc - .77) * Q.skill); gain = (g0 + (g1 - g0) * f) * (1 - CFG.player.fatigue.acc * (1 - p.stam)) * (p.dash > 0 || p.boost > 0 ? Q.boost : 1); }
      p.tu = turn > 1.45 ? (p.tu || 0) + h : 0; if (p.tu > (user ? .02 : .09) && v0 > (user ? 4.1 : 4.7) && p.ws > 2.8 && !p.an && p.cutCd <= 0) { this.anim(p, AN.cut, Math.sign(angd(Math.atan2(tx, tz), Math.atan2(p.vx, p.vz)))); p.cutCd = user ? .7 : 1.5; }
    }
    const dx = tx - p.vx, dz = tz - p.vz, d = hyp(dx, dz), k = Math.min(1, acc * h / (d || 1)); p.vx += dx * k; p.vz += dz * k; if (gain) { const v1 = hyp(p.vx, p.vz), m = v0 + gain * h; if (v1 > m) { p.vx *= m / v1; p.vz *= m / v1; } }
    p.x += p.vx * h; p.z += p.vz * h; p.x = clamp(p.x, -PL - 3, PL + 3); p.z = clamp(p.z, -PW - 3, PW + 3);
    p.sp = hyp(p.vx, p.vz); p.ph += p.sp * h * 6.2832 / STRIDE(p.sp) / clamp((p.sp - .25) / .9, .55, 1);
    if (p.an !== AN.slide && p.an !== AN.dive && p.an !== AN.fall && p.an !== AN.knee && !(p.an === AN.head && (p.mv === 2 || p.mv === 4))) {
      const b = this.ball, tb = Math.atan2(b.x - p.x, b.z - p.z); p.faceT = (p.faceT || 0) - h;
      const a = p.faceT > 0 ? p.face : p.look && p.sp < 5 && p.ws < 5.2 ? tb : p.sp > .7 ? p.an === AN.cut && p.ws ? Math.atan2(tx, tz) : Math.atan2(p.vx, p.vz) : tb;
      if (p.faceT > 0 || !(p.sp <= .7 && b.owner === p)) { const e = angd(a, p.rot), T = CFG.player.turn, m = (p.an === AN.cut || p.faceT > 0 ? T.fast : T.normal) * h; p.rot += clamp(e * Math.min(1, T.gain * h), -m, m); }
    }
    /* fit: لياقة المباراة، تنقص بالجري ولا تعود إلا في الاستراحة. stam: نَفَس اللاعب الآن، وسقفه fit */
    if (p.i && this.state === 'play') this.breath(p, h); if (this.state === 'play' && !this.online) this.strain(p, h); if (this.state === 'play' && !this.cfg.solo) p.fit = Math.max(.35, p.fit - (p.i ? .62 : .15) * (1.8 - p.sta) * p.sp * p.sp / 49 * h / this.cfg.half); p.stam = clamp(p.stam + (p.sp > 6.4 ? -.022 : p.sp < 4 ? .012 : .002) * h, .25, p.fit);
  }
});
