/* تلامس الكرة مع اللاعبين: القفز والرأس والاعتراض والارتداد */
extend(class {
  near(x, z, list, skip) { let b = null, bd = 1e9; for (const p of list) { if (p === skip) continue; const d = hyp(p.x - x, p.z - z); if (d < bd) { bd = d; b = p; } } return [b, bd]; }
  pressure(p) { return this.near(p.x, p.z, this.act(1 - p.team))[1]; }
  /* الرأس فقط عند الالتحام أو للتسديد أو للإبعاد؛ غير ذلك ينتظر نزولها إلى صدره أو قدمه */
  wantsHead(p) {
    const s = this.dir[p.team], x = p.x * s, near = this.near(p.x, p.z, this.field(1 - p.team))[1]; if (p === this.U[p.team].ctl && this.U[p.team].buf) return true;
    if (near < CFG.player.air.pass.press && this.ball.lastTeam === p.team && this.headTo(p)) return true; /* مضغوط وزميله حر: يلعبها له برأسه بدل أن ينتظرها */
    return near < 1.9 || this.ball.target === p && near > 3.2 && this.ball.y < 1.95 && this.ball.vy < 0 && (this.ball.kick + p.id) % 3 === 0 || x > 36 && Math.abs(p.z) < 11 || x < -36 && near < 5;
  }
  /* يقفز اللاعب قبل وصول الكرة، فيلتقيها رأسه في أعلى نقطة، ويقفز معه منافسه */
  leap(h) {
    this.pathAge += h; const b = this.ball; if (b.y > .3 && this.chase) this.fling(b); if (b.y < 1.1 && b.vy <= 0 || b.isShot === b.kick || !this.chase) return;
    for (const q of [...this.chase[0], ...this.chase[1]]) {
      if (!q || !q.i || q.an || q.stun > 0 || q.cd > 0 || q.jump === b.kick || !this.wantsHead(q)) continue;
      for (const o of this.path) { const t = o.t - this.pathAge; if (t < .16) continue; if (t > .3) break; if (o.y > 1.4 && o.y < 2.6 && hyp(o.x - q.x - q.vx * t, o.z - q.z - q.vz * t) < .95) { q.jump = b.kick; this.anim(q, AN.head); q.at = Math.max(0, .3 - t); q.mv = o.y < CFG.player.air.nod ? 1 : q.x * this.dir[q.team] < -20 ? 3 : 0; /* في مستوى رأسه: نطحة وقدماه على الأرض. قرب مرماه: يقفز ويرفعها بعيداً */ if (q.mv !== 1) this.jostle(q); break; } }
    }
  }
  /* خصمان يقفزان على الكرة نفسها: كتف بكتف وذراع بذراع، والأقوى يزيح الآخر */
  jostle(q) {
    const A = CFG.duel.air; for (const r of this.chase[1 - q.team]) { if (!r || r === q || r.an !== AN.head || r.jump !== this.ball.kick || r.at > .34 || r.mv !== 0 && r.mv !== 3) continue; const dx = r.x - q.x, dz = r.z - q.z, d = hyp(dx, dz) || .01; if (d > A.room) continue;
      const e = clamp((q.str - r.str) * 1.4 + (q.bal - r.bal) * .8, -.5, .5), nx = dx / d, nz = dz / d; for (const [p, g, w] of [[q, 1, .5 - e], [r, -1, .5 + e]]) { p.mv = 5; p.side = Math.cos(p.rot) * nx * g - Math.sin(p.rot) * nz * g > 0 ? -1 : 1; p.vx -= nx * g * A.push * w; p.vz -= nz * g * A.push * w; if (w > .6) p.jolt = this.t; } this.on('jostle', { p: q, q: r }); return; }
  }
  /* الكرة القادمة في الهواء: المهاجم أمام المرمى يرتمي برأسه إلى كرة لا تصلها قدمه، ومن سيسدد طائرة يرفع ساقه قبل أن تصل */
  fling(b) {
    const D = CFG.player.air.dive, t0 = b.lastTeam; if (b.isShot === b.kick || b.owner) return;
    for (const q of this.act(t0)) {
      if (!q.i || q.an || q.stun > 0 || q.cd > 0 || q === b.last || q.jump === b.kick) continue; const s = this.dir[t0], dg = hyp(PL * s - q.x, q.z), u = this.U[t0], hu = this.hum(t0) && q === u.ctl; if (dg > 30 || hyp(b.x - q.x, b.z - q.z) > 9 || b.flags && b.flags.has(q.id) || hu && !(u.buf && u.buf.a === 'shoot')) continue;
      for (const o of this.path) {
        const t = o.t - this.pathAge; if (t < .1) continue; if (t > .3) break; const dx = o.x - q.x, dz = o.z - q.z, d = hyp(dx, dz), e = hyp(dx - q.vx * t, dz - q.vz * t);
        if (e < .7 && o.y > .55 && o.y < 1.35 && t < .17 && q.vol?.k !== b.kick && this.wantsVolley(q, b)) { q.vol = { k: b.kick, go: true }; q.jump = b.kick; q.side = this.footFor(q, Math.atan2(PL * s - q.x, -q.z)); this.anim(q, AN.kick, q.side); q.mv = 6; q.at = Math.max(0, HIT[6] - t); break; }
        /* المقصية: كرة عالية وظهره إلى المرمى ولا أحد ملتصق به */
        const K = CFG.player.air.bike; if (t > .2 && dg < K.goal && o.y > K.low && o.y < K.high && e < K.near && q.bk !== b.kick && Math.cos(q.rot - Math.atan2(PL * s - q.x, -q.z)) < K.back) {
          q.bk = b.kick; if (Math.random() > K.try * (.3 + q.sho) || this.near(q.x, q.z, this.act(1 - t0))[1] < K.room) continue;
          q.jump = b.kick; q.side = q.foot || 1; this.anim(q, AN.head, q.side); q.mv = 4; q.at = .3 - t; q.vx = dx / t * .8; q.vz = dz / t * .8; q.rot = Math.atan2(PL * s - q.x, -q.z) + Math.PI; this.on('bike', q); break;
        }
        if (t > .22 && dg < D.goal && o.y > D.low && o.y < D.high && e > D.near && d - D.body < D.far && dx * s > -.2 && (hu || q.dh !== b.kick)) { q.dh = b.kick; if (!hu && Math.random() > D.try * (.5 + q.pos)) break; if (this.near(o.x, o.z, this.act(t0))[0] !== q) break;
          q.jump = b.kick; this.anim(q, AN.head); q.mv = 2; q.at = .3 - t; const v = Math.min(D.top, Math.max(2.5, (d - D.body) / t)); q.vx = dx / d * v; q.vz = dz / d * v; q.sp = v; q.rot = Math.atan2(dx, dz); this.on('dive head', q); break; }
      }
    }
  }
  /* من يقدر على الطائرة ومن يريدها؟ يقرر مرة واحدة لكل كرة */
  wantsVolley(p) { const u = this.U[p.team], hu = this.hum(p.team) && p === u.ctl, d = hyp(PL * this.dir[p.team] - p.x, p.z); if (d > (hu ? 30 : 17)) return false; if (hu) return !!u.buf && u.buf.a === 'shoot'; if (Math.random() > .35 + p.sho * .5) { p.vol = { k: this.ball.kick, go: false }; return false; } return true; }
  contact() {
    const b = this.ball, v = hyp(b.vx, b.vy, b.vz); let c = null, cd = 99; const hands = b.safe && b.safe.k === b.kick && this.t < b.safe.t ? b.safe.team : -1;
    for (const p of this.pl) {
      if (p.off || hands >= 0 && p.team !== hands) continue; if (p.cd > (b.last === p ? 0 : CFG.player.control.ready) /* ركلها غيره بعدي: لا أنتظر */ || p.stun > 0 && p.an !== AN.dive || p.an === AN.slide) { if (this.body(p) || this.brush(p, hyp(b.x - p.x, b.z - p.z), v, .62)) return; continue; } const dx = b.x - p.x, dz = b.z - p.z, d = hyp(dx, dz);
      if (!p.i && this.inBox(p, p.team) && b.lastTeam !== p.team || !p.i && b.target === p) { if (this.save(p, dx, dz, d, v) || this.body(p)) return; continue; }
      if (!p.i && p.an === AN.dive) continue;
      if (p.an === AN.head && p.mv === 2) { if (p.at < .42 && d < CFG.player.air.dive.reach && b.y > .45 && b.y < 1.75) { this.header(p); return; } continue; }
      if (p.an === AN.head && p.mv === 4) { if (p.at > .25 && p.at < .42 && d < 1.05 && b.y > 1 && b.y < 2.35) { this.overhead(p); return; } continue; }
      if (this.letRun(p)) continue; const tgt = b.target === p, leg = !tgt && p.team !== b.lastTeam && b.kind !== 'loose' && v > 5 && b.y < .9, reach = tgt ? 1.05 : leg ? CFG.player.control.stretch : .8; if (d > reach || b.y > 2.45) continue; if (d > CFG.player.control.meet && b.y < 1.35 && (b.vx - p.vx) * dx + (b.vz - p.vz) * dz < -CFG.player.control.closing * d) continue; /* ما زالت تقترب: يلمسها بقدمه لا من بعيد. أما الواقفة بقربه فيأخذها فوراً */
      if (b.y > 1.35) { if (p.tried === b.kick || v > 24 || !this.wantsHead(p)) { if (this.body(p)) return; continue; } const X = CFG.duel.air, w = d + rnd(0, .5) - (p.tall * X.height + p.str * X.str) - (p.an === AN.head && Math.abs(p.at - .3) < .14 ? X.timing : 0) - (p.ln === 'df' && p.x * this.dir[p.team] < 0 ? p.awr : p.pos) * X.pos; if (w < cd) { cd = w; c = p; } continue; }
      if (p.team !== b.lastTeam && !tgt && b.kind !== 'loose' && v > 5) { const IN = CFG.duel.instinct; if (this.state === 'play' && (b.kind === 'pass' || b.kind === 'lob') && (b.t0 || 0) < IN.t * (1.7 - p.rea) && d > IN.body) { if (d < IN.late && leg && p.tried !== b.kick) { p.tried = b.kick; this.lungeAt(p, dx, dz, 1); } continue; } /* خرجت للتو: لا يمد ساقه قبل أن يرى التمريرة، ولا تقف إلا إن اصطدمت بجسمه */ const cut = this.U[p.team].inp.jock && p === this.U[p.team].ctl ? TUNE.jockey.cut : 1; if (p.tried === b.kick) { if (this.body(p) || leg && this.brush(p, d, v, CFG.player.control.graze)) return; continue; } const shot = b.isShot === b.kick, blk = shot && p.blk === b.kick; const far = d > (blk ? CFG.duel.brave.reach : Math.min(.8, .62 * cut)); if (far && (!leg || shot && !blk || p.an && p.an !== AN.cut)) continue; p.tried = b.kick; const ch = (far ? CFG.player.control.toe : 1) * (blk ? CFG.duel.brave.stop : shot ? .5 : cut * clamp(1.15 - v * .034, .3, .95) * (this.hum(p.team) && p === this.U[p.team].ctl ? CFG.duel.readUser : this.hum(p.team) || this.human < 0 ? .85 : [.35, .5, .68, .85][this.cfg.diff])); if (Math.random() > ch) { if (this.body(p)) return; if (!shot && leg) { if (d < CFG.player.control.graze) { this.graze(p); return; } this.lungeAt(p, dx, dz, 2); } continue; } if (shot || v > 19) { this.deflect(p); return; } if (far) { this.lungeAt(p, dx, dz, 2); this.nick(p); return; } }
      else if (v > 21 && !tgt) { if (this.body(p)) return; continue; }
      if (d < cd) { cd = d; c = p; }
    }
    if (c && this.cfg.hand && this.handball(c, v)) return;
    if (!c) return; if (b.y > 1.35 && b.vy < 2 && hyp(b.x - c.x, b.z - c.z) > CFG.player.control.head && (b.vx - c.vx) * (b.x - c.x) + (b.vz - c.vz) * (b.z - c.z) < 0) return; /* الرأس ينتظر الكرة حتى تصل إليه */
    if (b.y > 1.35) this.header(c); else if (!this.volley(c, v)) { const far = c.i && c.team !== b.lastTeam && b.kind !== 'loose' && v > 7 && b.y < .5 && cd > .55 && !c.an && !this.hum(c.team), sd = (b.x - c.x) * Math.cos(c.rot) - (b.z - c.z) * Math.sin(c.rot); this.gain(c); if (far && b.owner === c) { this.anim(c, AN.poke, sd > 0 ? -1 : 1); c.mv = 2; } /* قطعها وساقه ممدودة */ }
  }
  overhead(p) {
    const b = this.ball, u = this.U[p.team], hu = this.hum(p.team) && p === u.ctl, q = hu ? u.buf : null, s = this.dir[p.team], at = p.at, r = p.rot; if (b.passBy && b.passBy.team === p.team && b.passBy !== p) { this.stats[p.team].ok++; p.assist = b.passBy; }
    p.wound = true; p.rot = Math.atan2(PL * s - p.x, -p.z); this.shoot(p, q ? clamp(q.pow, .3, .85) : rnd(.45, .65), hu ? u.inp.mag > .25 ? u.inp.z : null : rnd(.5, .95) * (Math.random() < .5 ? 1 : -1), undefined, 'volley'); p.wound = false; if (hu) u.buf = null; p.rot = r; p.faceT = 0; p.an = AN.head; p.mv = 4; p.at = at;
  }
  /* تسديدة طائرة: كرة في الهواء بين الركبة والصدر. ونصف طائرة: يضربها لحظة ارتدادها من العشب. وأمر تسديد منتظر أو مهاجم أمام المرمى */
  volley(p, v) {
    const b = this.ball, u = this.U[p.team], hu = this.hum(p.team) && p === u.ctl, q = hu ? u.buf : null, s = this.dir[p.team], d = hyp(PL * s - p.x, p.z), half = b.y >= .16 && b.y < .6 && b.vy > .7 && this.t - (b.bt ?? -9) < .24; if (!p.i || b.flags && b.flags.has(p.id) && b.lastTeam === p.team || d > (hu ? 30 : 17)) return false;
    if (b.y < .38 && !half) return (hu ? !!q && q.a === 'shoot' : p.sho > .78 && !p.stun) && (b.vy < -1.5 || b.y < .16 && b.vy > .7 && this.t - (b.bt ?? -9) < .1); /* هابطة وقريبة من العشب: ينتظر ارتدادها بدل أن يوقفها */
    if (hu ? !q || q.a !== 'shoot' : p.stun > 0 || p.vol?.k === b.kick ? !p.vol?.go || p.stun > 0 : Math.random() > .35 + p.sho * .5) return false; if (hu) u.buf = null; if (b.passBy && b.passBy.team === p.team && b.passBy !== p) { this.stats[p.team].ok++; p.assist = b.passBy; } p.side = this.footFor(p, Math.atan2(PL * s - p.x, -p.z)); const mv = half ? 5 : 6; if (p.an !== AN.kick || p.mv !== mv) { this.anim(p, AN.kick, p.side); p.mv = mv; } p.at = HIT[mv]; p.wound = true;
    const I = u.inp; this.shoot(p, hu ? clamp(q.pow, .25, .9) : rnd(.4, .65), hu ? (I.mag > .25 ? I.z : null) : rnd(.5, .95) * (Math.random() < .5 ? 1 : -1), undefined, half ? 'half' : 'volley'); p.wound = false; this.on(half ? 'half volley' : 'volley', p); return true;
  }
  /* لمسة اليد (قاعدة اختيارية): كرة سريعة تصيب الذراع بعيداً عن الجسم. القرار من مكان الكرة لحظة اللمس */
  handball(p, v) {
    const b = this.ball; if (!p.i || b.y < .8 || b.y > 1.5 || v < 9 || b.kind === 'head') return false; const side = Math.abs((b.x - p.x) * Math.cos(p.rot) - (b.z - p.z) * Math.sin(p.rot)); if (side < .4 || side > .75 || Math.random() > .55) return false;
    const t = 1 - p.team, s = this.dir[t]; this.stats[p.team].foul++; this.dead(p.x * s > 36 && Math.abs(p.z) < 20.15 ? 'pen' : 'freekick', t, clamp(b.x, -51, 51), clamp(b.z, -33, 33), { foul: true, hand: true, card: null, p }); return true;
  }
  /* الجسم صلب: كرة مسارها يمر من لاعب واقف ترتد عنه، ولو فاتته محاولة قطعها. نفحص المسار كله لا نقطة واحدة، فالكرة السريعة تقطع 40 سم في الخطوة */
  body(p) {
    const C = CFG.player.control, b = this.ball, up = p.an === AN.hop && p.mv && p.at > .15 && p.at < .53 ? .36 * Math.sin((p.at - .15) / .38 * Math.PI) : 0; if (b.owner || b.last === p || p.nut === b.kick || b.y > C.bodyTop + up || b.y < up * .8 || (p.an === AN.fall || p.an === AN.dive) && (p.at < .3 || b.y > .5) /* المرميّ على العشب يسدّ الكرة الأرضية فقط */ || p.an === AN.slide || p.an === AN.hop && !p.mv || p.an === AN.hold) return false;
    const rx = b.vx - p.vx, rz = b.vz - p.vz, r = hyp(rx, rz); if (r < 2) return false; const ux = rx / r, uz = rz / r, dx = b.x - p.x, dz = b.z - p.z, along = dx * ux + dz * uz, side = dx * -uz + dz * ux; if (Math.abs(side) > C.body || along < -C.body || along > r / 60) return false;
    const back = Math.sqrt(C.body * C.body - side * side); b.x = p.x - uz * side - ux * back; b.z = p.z + ux * side - uz * back; const flags = p.team === b.lastTeam ? b.flags : null; this.deflect(p); b.flags = flags; if (!p.an && p.stun <= 0 && b.y < .7) { this.anim(p, AN.poke, side > 0 ? -1 : 1); p.mv = 1; } return true;
  }
  /* يمد ساقه إلى كرة تمر بجانبه */
  lungeAt(p, dx, dz, mv) { if (p.an && p.an !== AN.cut || p.sp > 7.5) return; this.anim(p, AN.poke, dx * Math.cos(p.rot) - dz * Math.sin(p.rot) > 0 ? -1 : 1); p.mv = mv; }
  /* كرة تمر ملاصقة لساق لاعب مشغول (ركل للتو، أو مدّ ساقه): تلمسه ولا تعبره كأنه هواء. نفحص عند أقرب نقطة، ومرة واحدة لكل ركلة */
  brush(p, d, v, R) { const b = this.ball; if (d > R || v < 5 || b.y > .6 || b.owner || b.last === p || b.isShot === b.kick || p.grz === b.kick || p.nut === b.kick || (p.an === AN.fall || p.an === AN.slide || p.an === AN.dive) || (b.vx - p.vx) * (b.x - p.x) + (b.vz - p.vz) * (b.z - p.z) < -.35 * v * d) return false; this.graze(p); return true; }
  /* لمسها ولم يمسكها: تبطئ وينحرف مسارها قليلاً، وتبقى لمن كانت له */
  graze(p) {
    const b = this.ball; p.grz = b.kick; const side = b.vx * (b.z - p.z) - b.vz * (b.x - p.x) > 0 ? -1 : 1, a = side * rnd(.04, .16), k = rnd(.8, .95), c = Math.cos(a) * k, n = Math.sin(a) * k, vx = b.vx; b.vx = vx * c + b.vz * n; b.vz = b.vz * c - vx * n; b.vy = Math.max(b.vy, 0) + rnd(0, 1.1); b.wx *= .5; b.wz *= .5; b.wy += side * rnd(5, 25);
    this.lungeAt(p, b.x - p.x, b.z - p.z, 1); this.path = this.predict(); this.pathAge = 0; this.tick = 0; this.on('graze', p);
  }
  /* وصلها برأس قدمه: يقطعها فتصبح حرة وبطيئة أمامه */
  nick(p) {
    const b = this.ball, s = this.dir[p.team], a = Math.atan2(s, 0) + rnd(-1, 1), v = hyp(b.vx, b.vz), w = rnd(2.5, 5.5); b.vx = b.vx * .22 + Math.sin(a) * w; b.vz = b.vz * .22 + Math.cos(a) * w; b.vy = rnd(0, .04) * v; Object.assign(b, spinOf(b.vx, b.vz, w / BR * .5, 0)); b.knuck = 0;
    b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.kick++; b.target = null; b.flags = null; b.passBy = null; p.cd = .12; this.path = this.predict(); this.pathAge = 0; this.tick = 0; this.on('block');
  }
  deflect(p) { /* انعكاس عن الجسم: يعتمد على موضع الاصطدام وسرعة اللاعب */
    const b = this.ball, l = hyp(b.x - p.x, b.z - p.z) || 1, a = Math.atan2(b.x - p.x, b.z - p.z) + rnd(-.35, .35), nx = Math.sin(a), nz = Math.cos(a), shot = b.isShot === b.kick, fx = b.vx, fz = b.vz, rx = b.vx - p.vx, rz = b.vz - p.vz, vn = rx * nx + rz * nz, e = rnd(.35, .55);
    if (vn < 0) { b.vx -= (1 + e) * vn * nx; b.vz -= (1 + e) * vn * nz; } b.vx = b.vx * .72 + p.vx * .2; b.vz = b.vz * .72 + p.vz * .2; b.vy = Math.abs(b.vy) * .4 + rnd(.4, 3.2) * Math.min(1, -vn / 14); b.wx *= .3; b.wz *= .3; b.wy = rnd(-20, 20); b.knuck = 0;
    if (shot && Math.random() < CFG.duel.brave.glance) { const g = rnd(.35, .6), w = rnd(5, 10) * (b.z < 0 ? -1 : 1); b.vx = fx * g; b.vz = fz * g + w; b.vy = rnd(1, 5); } /* تلمس طرف ساقه وتكمل طريقها منحرفة: كثيراً ما تخرج ركنية */
    b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.kick++; b.target = null; b.flags = null; b.passBy = null; p.cd = .3; this.path = this.predict(); this.on('block');
  }
});
