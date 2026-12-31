/* القوانين: الكرات الثابتة والأخطاء والبطاقات والتسلل والأهداف وركلات الترجيح */
/* طريق الكرة في يدي رامي التماس: [اللحظة، أمامه، الارتفاع]. من 0 إلى 1 الرفع، ومن 1 إلى 2 الرمي */
const THROWP = [[0, .36, 1.12], [.3, .33, 1.5], [.6, .08, 2.0], [.82, -.2, 1.93], [1, -.3, 1.76], [1.5, -.08, 2.06], [2, .34, 2.1]];
const throwPath = u => { let i = 0; while (i < THROWP.length - 2 && THROWP[i + 1][0] <= u) i++; const a = THROWP[i], b = THROWP[i + 1], q = clamp((u - a[0]) / (b[0] - a[0]), 0, 1), w = q * q * (3 - 2 * q) * .5 + q * .5; return [a[1] + (b[1] - a[1]) * w, a[2] + (b[2] - a[2]) * w]; };
extend(class {
  offLine(t) { /* خط التسلل للفريق المهاجم t بإحداثياته المحلية */
    const s = this.dir[t], xs = this.act(1 - t).map(p => p.x * s).sort((a, b) => b - a);
    return Math.max(xs[1] ?? 0, this.ball.x * s, 0);
  }
  kickoff(team) {
    this.resetBall(0, 0); this.review(); this.makeSubs();
    for (const p of this.pl) if (!p.off) {
      const s = this.dir[p.team], [bx, bz] = p.base;
      this.place(p, p.i ? Math.min(-1.5, bx * 24 - 13) * s : -50 * s, bz * 25, s > 0 ? Math.PI / 2 : -Math.PI / 2);
      if (p.team !== team && hyp(p.x, p.z) < 10) p.x = -10 * s;
    }
    const a = this.act(team), k = a[a.length - 2], m = a[a.length - 3], s = this.dir[team];
    this.place(k, -.6 * s, 0, s > 0 ? Math.PI / 2 : -Math.PI / 2); this.place(m, -7 * s, 5, 0);
    this.beginSet('kickoff', team, k);
  }
  beginSet(type, team, taker) {
    this.sp = { type, team, taker, wait: type === 'kickoff' ? CFG.rules.kickoff : rnd(1.1, 1.9), aim: this.dir[team] > 0 ? Math.PI / 2 : -Math.PI / 2, quick: type !== 'kickoff' && !!this.pend && !!this.pend.want && this.state === 'dead' };
    this.ball.lastTeam = team; this.setState('set'); for (const u of this.U) u.buf = null;
    for (const t of [0, 1]) if (this.hum(t)) this.U[t].ctl = t === team ? taker : this.near(this.ball.x, this.ball.z, this.field(t))[0];
    this.on('set', this.sp);
  }
  dead(type, team, x, z, info) { if (this.cfg.drill) { this.drillDead(team, info); return; }
    if (this.state !== 'play') return;
    /* بطاقة تأجلت لأن اللعب استمر: تُرفع عند أول توقف */
    this.adv = null; const L = this.late && !(info && info.card) && this.late.shift(); if (L) info = { ...info, card: L.card, p: L.p, late: true }; const D = CFG.rules.lost; this.lost += (info && info.card ? D.card : 0) + (type === 'pen' ? D.pen : info && info.foul ? D.foul : 0);
    const dg = hyp(PL * this.dir[team] - x, z), hurt = this.pl.some(p => p.hurt === 2 && !p.off && this.queue[p.team].some(q => q.slot === p.i)), quick = !hurt && !(info && info.card) && this.near(x, z, type === 'goalkick' ? [this.gkOf(team)] : this.field(team))[1] < CFG.rules.quick.near && (type === 'throw' || type === 'goalkick' || type === 'freekick' && dg > CFG.rules.quick.far);
    this.pend = { type, team, x, z, card: info && info.card, p: info && info.p, quick, hurt, want: false, slow: false }; this.setState('dead'); this.free(); this.ball.target = null; this.cut = false; this.feelings(type, team, info);
    if (quick && !this.hum(team)) { const Q = CFG.rules.quick, K = this.plan(team); this.pend.want = Math.random() < Q.ai + (K.counter ? Q.counter : 0) + K.mind * Q.mind; }
    this.signal(type === 'pen' ? 1 : type === 'corner' ? 4 : info && info.offside ? 5 : info && info.foul ? 0 : -1, type === 'corner' ? Math.atan2(x - this.ref.x, z - this.ref.z) : type === 'pen' ? Math.atan2(this.dir[team] * (PL - 11) - this.ref.x, -this.ref.z) : this.dir[team] * Math.PI / 2);
    this.on('dead', { type, team, info, quick });
  }
  /* من ضيّع الفرصة يضع يديه على رأسه ويصفق له أقرب زميل، ومن احتُسب عليه خطأ أو تسلل يحتج أحياناً */
  feelings(type, team, info) {
    const L = this.pend.re = [], S = this.shotBy; if (info && (info.foul || info.offside) && !info.card) { const q = info.p || this.ball.last; if (q && Math.random() < .55) L.push([q, 2, .35]); }
    else if (S && this.t - S.t < 3 && (type === 'goalkick' || type === 'corner')) { L.push([S.p, 1, .12]); const m = this.near(S.p.x, S.p.z, this.field(S.p.team), S.p)[0]; if (m) L.push([m, 3, .45]); if (S.saved || S.on) { const g = this.near(PL * -this.dir[1 - S.p.team], 0, this.field(1 - S.p.team))[0]; if (g) L.push([g, 3, .5]); } }
    else if (type === 'throw' || type === 'goalkick') { const q = this.ball.last; if (q && q.i && q.team !== team && Math.random() < .5) L.push([q, 7, .3]); }
    this.rest(L, .3);
  }
  /* من هو بعيد عن الكرة وهي متوقفة: المتعب يلتقط أنفاسه، والمدافع يوجّه، والبقية يداه على خصره أو يشد جوربه. والمستخدم لا يُمس */
  rest(L, t0) {
    const b = this.ball, F = this.pl.filter(p => p.i && !p.off && !p.an && !(p.stun > 0) && p !== this.U[p.team].ctl && !(this.sp && p === this.sp.taker) && hyp(p.x - b.x, p.z - b.z) > 14 && !L.some(q => q[0] === p)); let n = 2 + Math.random() * 2.4 | 0;
    while (n-- > 0 && F.length) { const p = F.splice(Math.random() * F.length | 0, 1)[0], r = Math.random(), mv = p.stam < .5 && r < .7 ? 5 : p.ln === 'df' && r < .5 ? 6 : r < .74 ? 4 : r < .88 ? 8 : 5; L.push([p, mv, t0 + Math.random() * .7]); }
  }
  /* إشارة الحكم */
  signal(mv, aim) { const r = this.ref; if (mv < 0 || r.an === AN.card || this.cfg.solo) return; r.an = AN.sig; r.at = 0; r.mv = mv; r.aim = aim; }
  /* التنفيذ السريع: أقرب لاعب يجري إلى مكان الكرة ويلعبها فوراً، والبقية يكملون من أماكنهم بلا ترتيب ولا حائط */
  hurry(h) {
    const P = this.pend, Q = CFG.rules.quick, L = P.type === 'goalkick' ? [this.gkOf(P.team)] : this.field(P.team).filter(q => q.an !== AN.fall); /* الساقط لا ينفّذ وهو على العشب */ if (!P.want || this.st < Q.min) return false; let [p, d] = P.by ? [P.by, hyp(P.by.x - P.x, P.by.z - P.z)] : this.near(P.x, P.z, L); if (!p || p.off || d > Q.near || p.stun > .4) { P.want = false; return false; }
    P.by = p; if (d > Q.at) { this.go(p, P.x, P.z, this.top(p), .3); return true; }
    const s = this.dir[P.team], thr = P.type === 'throw'; this.resetBall(P.x, P.z); this.ball.lastTeam = P.team; this.ref.an = 0; for (const q of this.pl) { q.tk = null; q.wind = null; q.nextSkill = null; if (q.an === AN.slide || q.an === AN.kick || q.an === AN.spin || q.an === AN.sad) q.an = 0; }
    this.place(p, thr ? P.x : P.x - s * .9, thr ? Math.sign(P.z) * 34.25 : P.z); this.beginSet(P.type, P.team, p); this.sp.quick = true; this.sp.wait = Q.wait; this.on('quick', p); return true;
  }
  /* البطاقة: الحكم أمام المخالف يرفعها */
  showCard() {
    const { p, card } = this.pend, r = this.ref, a = Math.atan2(-p.x || .1, 30 - p.z), dx = Math.sin(a), dz = Math.cos(a); this.pend.card = null; for (const q of [p, r]) { q.vx = q.vz = q.sp = 0; q.at = 0; }
    p.an = 0; p.stun = 0; p.rot = p.face = a; p.faceT = 9; r.x = p.x + dx * 1.7; r.z = p.z + dz * 1.7; r.rot = Math.atan2(-dx, -dz); r.an = AN.card; r.mv = card === 'red' ? 1 : 0;
    /* من يقف قربهما يبتعد إلى الخلف حتى لا يحجب المشهد */
    const mx = p.x + dx * .85, mz = p.z + dz * .85, ca = r.rot + .75; for (const q of this.pl) { if (q === p || q.off) continue; const d = hyp(q.x - mx, q.z - mz); if (d > 7) continue; let e = d ? Math.atan2(q.x - mx, q.z - mz) : 0; if (Math.cos(e - ca) > -.2) e = ca + Math.PI + (q.id % 5 - 2) * .35; q.x = mx + Math.sin(e) * (5 + q.id % 3); q.z = mz + Math.cos(e) * (5 + q.id % 3); q.vx = q.vz = 0; q.an = 0; }
  }
  arrange() {
    this.ref.an = 0; if (this.pend.p) this.pend.p.faceT = 0;
    const { type, team, x, z } = this.pend, s = this.dir[team], o = 1 - team;
    this.resetBall(x, z); this.review(); this.makeSubs();
    if (type === 'pen') { this.startPen(team, false); return; }
    this.ball.lastTeam = team;
    for (const p of this.pl) if (!p.off) {
      const [ax, az] = this.anchor(p, p.team === team);
      this.place(p, p.i ? ax : -this.dir[p.team] * 50.5, p.i ? az : 0);
    }
    const line = this.offLine(team);
    for (const p of this.act(team)) if (p.i && p.x * s > line - .6) p.x = (line - .6) * s;
    let taker;
    const mine = this.act(team), foes = this.act(o);
    if (type === 'goalkick') { taker = mine[0]; this.place(taker, x - s, z); for (const p of foes) if (p.x * s < -34) p.x = -34 * s; }
    else if (type === 'throw') { taker = this.near(x, z, mine.slice(1))[0]; this.place(taker, x, Math.sign(z) * 34.25); }
    else if (type === 'corner') {
      taker = mine.filter(p => p.ln === 'mf').sort((a, b) => b.pas - a.pas)[0] || mine[1];
      const spots = [[44, 0], [46, -4], [46, 4], [42, 6], [41, -6], [36, 2]]; let k = 0;
      const order = mine.filter(p => p.i && p !== taker).sort((a, b) => b.base[0] - a.base[0] || 0);
      const tall = order.filter(p => p.ln === 'fw').concat(order.filter(p => p.i === 2 || p.i === 3), order.filter(p => p.ln === 'mf'));
      for (const p of tall.slice(0, 6)) { const q = spots[k++]; this.place(p, (q[0] + rnd(-1, 1)) * s, q[1] + rnd(-1, 1)); }
      const df = foes.slice(1); k = 0;
      for (const p of df.slice(0, 7)) { const q = spots[k % 6]; this.place(p, (q[0] + 1.7) * s, q[1] + (k > 5 ? -4 : .6)); k++; }
      this.place(foes[0], 51.6 * s, 0); this.place(taker, x + .7 * s, z + Math.sign(z) * .5);
    } else {
      const dg = hyp(PL * s - x, z);
      taker = mine.slice(1).sort((a, b) => (dg < 32 ? b.sho - a.sho : hyp(a.x - x, a.z - z) - hyp(b.x - x, b.z - z)))[0];
      const a = Math.atan2(-z, PL * s - x); this.place(taker, x - Math.cos(a) * 1.4, z - Math.sin(a) * 1.4);
      if (dg < 30) {
        const wall = foes.slice(1).sort((p, q) => q.base[0] - p.base[0]).slice(0, dg < 24 ? 4 : 3), c = Math.cos(a), n = Math.sin(a);
        foes[0].wset = true; wall.forEach((p, k) => { const w = (k - (wall.length - 1) / 2) * .62; this.place(p, x + c * 9.2 - n * w, z + n * 9.2 + c * w); p.wall = true; });
      }
    }
    const R = type === 'throw' ? 3 : 9.2;
    for (const p of foes) if (!p.wall && type !== 'corner') { const d = hyp(p.x - x, p.z - z) || 1; if (d < R) { p.x = x - s * -R * .9; p.z = clamp(z + (p.z - z) / d * R, -33, 33); } }
    for (const p of this.pl) { p.wl = p.wall ? .3 + Math.random() * .9 : 0; p.wall = false; if (!p.off) p.rot = Math.atan2(x - p.x, z - p.z); }
    this.beginSet(type, team, taker); for (const p of this.pl) if (p.wl) { this.anim(p, AN.sad); p.mv = 9; } else if (p.wset) { p.wset = false; this.anim(p, AN.sad); p.mv = 10; } /* الحارس يوجّه الحائط بيديه */ this.sp.re = []; if (type !== 'throw') this.rest(this.sp.re, .1);
    this.sp.aim = Math.atan2(PL * s - x, -z);
  }
  foul(p, v) {
    const o = v.team, s = this.dir[o], R = CFG.rules, b = this.ball, had = b.owner === v; this.stats[p.team].foul++;
    /* آخر مدافع أسقط من كان منفرداً؟ */
    const lx = v.x * s, last = had && lx > R.red.lastFrom && Math.abs(v.z) < 21 && !this.field(p.team).some(q => q !== p && q.x * s > lx - .5 && Math.abs(q.z - v.z * (1 - (q.x * s - lx) / (PL - lx + 1))) < 9);
    this.drop(v, p); v.stun = 1.1; this.knock(v, p.an === AN.slide ? CFG.rules.injury.slide : CFG.rules.injury.foul); const pen0 = v.x * s > 36 && Math.abs(v.z) < 20.15;
    const behind = Math.abs(angd(p.rot, v.rot)) < .9; let card = null; const straight = last && !pen0 && Math.random() < R.red.last || p.an === AN.slide && behind && Math.random() < R.red.slide * (.5 + p.agg);
    if (straight) { card = 'red'; this.stats[p.team].red++; }
    else if (last || Math.random() < (behind ? .6 : .22)) { p.yel++; card = 'yel'; this.stats[p.team].yel++; if (p.yel > 1) { card = 'red'; this.stats[p.team].red++; } }
    const pen = pen0; if (!pen && card !== 'red' && this.advantage(p, v, card)) return;
    this.dead(pen ? 'pen' : 'freekick', o, clamp(v.x, -51, 51), clamp(v.z, -33, 33), { foul: true, card, p, v }); if (v.an === AN.fall && v.mv !== 5 && v.at < .1 && this.state === 'dead' && Math.random() < CFG.duel.rise.foul) v.mv = 4; if (v.an === AN.fall && v.mv === 4 && this.state === 'dead') this.pend.slow = true;
    if (card === 'red' && this.act(p.team).length > 7) p.sent = true;
  }
  /* إتاحة الفرصة: زميل المخطأ عليه سيصل إلى الكرة أولاً والهجوم واعد؟ يستمر اللعب، ويعود الحكم إلى الخطأ إن ضاعت الكرة سريعاً */
  advantage(p, v, card) {
    const A = CFG.rules.adv, b = this.ball, t = v.team, s = this.dir[t]; if (this.state !== 'play' || v.x * s < A.from || this.cfg.adv === false) return false; const x = b.x + v.vx * .4, z = b.z + v.vz * .4; let m = 9, f = 9;
    for (const q of this.field(t)) if (q !== v) m = Math.min(m, this.eta(q, x, z)); for (const q of this.field(1 - t)) if (q !== p) f = Math.min(f, this.eta(q, x, z)); if (m + A.gain > f || m > 1.3) return false;
    if (b.owner) { this.free(); Object.assign(b, { kind: 'loose', passBy: null, flags: null, target: null, vx: v.vx * .8, vz: v.vz * .8, vy: 0, last: v, lastTeam: t }); b.kick++; this.path = this.predict(); this.pathAge = 0; this.tick = 0; } p.stun = Math.max(p.stun, .7); p.tk = null; v.cd = 1;
    if (this.adv) this.advEnd(); this.adv = { team: t, t: 0, x: clamp(v.x, -51, 51), z: clamp(v.z, -33, 33), x0: b.x * s, card, p, v }; this.on('adv', { team: t, p, v }); this.signal(2, 0); return true;
  }
  /* انتهت الفرصة بخير: البطاقة إن وُجدت تنتظر أول توقف */
  advEnd() { const A = this.adv; this.adv = null; if (A && A.card) this.late.push({ card: A.card, p: A.p }); }
  advStep(h) {
    const A = this.adv, C = CFG.rules.adv, b = this.ball; A.t += h; const lost = b.owner && b.owner.team !== A.team; if (lost && A.t < C.keep) { this.adv = null; this.on('advBack', A.p); this.dead('freekick', A.team, A.x, A.z, { foul: true, card: A.card, p: A.p, v: A.v, back: true }); return; }
    if (lost || A.t > C.t || b.isShot === b.kick || b.x * this.dir[A.team] - A.x0 > C.win && b.owner) this.advEnd();
  }
  frame() { /* القائمان والعارضة */
    const b = this.ball, sx = Math.sign(b.x), gx = PL * sx, dx = b.x - gx, r = .17; if (Math.abs(dx) > .4) return false;
    for (const gz of [-GW, GW]) { const dz = b.z - gz, d = hyp(dx, dz); if (d < r && b.y < GH + .1) { const nx = dx / d, nz = dz / d, vn = b.vx * nx + b.vz * nz; if (vn < 0) { b.vx -= 1.65 * vn * nx; b.vz -= 1.65 * vn * nz; b.x = gx + nx * r; b.z = gz + nz * r; this.hitPost(); } } }
    const dy = b.y - GH, d = hyp(dx, dy); if (d < r && Math.abs(b.z) < GW) { const nx = dx / d, ny = dy / d, vn = b.vx * nx + b.vy * ny; if (vn < 0) { b.vx -= 1.65 * vn * nx; b.vy -= 1.65 * vn * ny; b.x = gx + nx * r; b.y = GH + ny * r; this.hitPost(); } }
    return false;
  }
  hitPost() { const b = this.ball; b.kick++; b.kind = 'loose'; b.shotOn = false; this.on('post'); }
  lines(k = 1 / 240) {
    const b = this.ball; if (this.state !== 'play') return this.net(k); const ax = Math.abs(b.x), az = Math.abs(b.z);
    if (this.cfg.solo && (ax > PL + BR || az > PW + BR)) { this.soloEnd(ax > PL + BR && az < GW && b.y < GH); return true; }
    if (ax > PL + BR && az < GW && b.y < GH) { this.goal(b.x > 0 ? 1 : -1); return true; }
    if (az > PW + BR) { const t = 1 - b.lastTeam; this.dead('throw', t, clamp(b.x, -51, 51), Math.sign(b.z) * PW); return true; }
    if (ax > PL + BR) { const side = Math.sign(b.x), dfn = this.dir[0] === -side ? 0 : 1; if (b.lastTeam === dfn) { this.stats[1 - dfn].corner++; this.dead('corner', 1 - dfn, side * (PL - .3), Math.sign(b.z || 1) * (PW - .3)); } else this.dead('goalkick', dfn, side * (PL - 5.5), Math.sign(b.z || 1) * 5); return true; }
    return false;
  }
  /* الشبكة من الخارج: كرة تمر بجانب القائم أو فوق العارضة تصطدم بها ولا تخترقها. من جهة الملعب (واللعب متوقف) تدخل وتمسكها الشبكة */
  netOut() {
    const b = this.ball, N = CFG.ball.net, s = Math.sign(b.x), ax = Math.abs(b.x); if (b.inNet || ax <= PL || ax >= PL + N.depth + BR || Math.abs(b.z) >= GW + BR || b.y >= GH + BR) return;
    const zs = Math.sign(b.z) || 1, F = [[ax - PL, -b.vx * s], [PL + N.depth + BR - ax, b.vx * s], [GW + BR - Math.abs(b.z), b.vz * zs], [GH + BR - b.y, b.vy]].map(([d, v]) => v < 0 ? d : 9), k = F.indexOf(Math.min(...F)); if (F[k] > 8) return; if (k === 0) { b.inNet = true; return; }
    const v = k === 1 ? Math.abs(b.vx) : k === 2 ? Math.abs(b.vz) : Math.abs(b.vy); if (v > 3) this.on('net', { z: b.z, y: b.y, s, v }); if (k === 1) { b.x = s * (PL + N.depth + BR); b.vx *= -N.give; b.vz *= .7; } else if (k === 2) { b.z = zs * (GW + BR); b.vz *= -N.give; b.vx *= .7; } else { b.y = GH + BR; b.vy *= -N.give; b.vx *= .8; b.vz *= .8; }
  }
  /* الشبكة من الداخل قماش مشدود: تتمدد مع الكرة وتبطئها، ثم تردّها ببطء فتسقط داخل المرمى. d كم دخلت الكرة في القماش */
  net(k = 1 / 240) {
    this.netOut(); const b = this.ball, N = CFG.ball.net, ax = Math.abs(b.x), s = Math.sign(b.x); b.stretch = 0; if (b.inNet && ax > PL && ax < PL + 4.5) {
      const zs = Math.sign(b.z) || 1, back = ax + BR - PL - N.depth, wide = Math.abs(b.z) + BR - GW, top = b.y + BR - GH; if (back > 0) { if (!b.netK || b.netK !== b.kick) { b.netK = b.kick; const v = Math.abs(b.vx); if (v > 4) this.on('net', { z: b.z, y: b.y, s, v }); } const v = b.vx * s, q = this.cloth(back, v, k); b.vx = s * q; const f = Math.exp(-N.rub * k); b.vz *= f; b.vy *= f; b.stretch = back; if (back > N.max) { b.x = s * (PL + N.depth + N.max - BR); if (b.vx * s > 0) b.vx = 0; } }
      if (wide > 0) { b.vz = zs * this.cloth(wide, b.vz * zs, k); b.vx *= Math.exp(-N.rub * .5 * k); if (wide > N.max * .6) { b.z = zs * (GW - BR + N.max * .6); if (b.vz * zs > 0) b.vz = 0; } } if (top > 0) { b.vy = this.cloth(top, b.vy, k); b.vx *= Math.exp(-N.rub * .5 * k); if (top > N.max * .5) { b.y = GH - BR + N.max * .5; if (b.vy > 0) b.vy = 0; } }
    } else if (ax > PL + 5 || Math.abs(b.z) > PW + 4) { b.vx *= -.2; b.vz *= -.2; b.x = clamp(b.x, -PL - 5, PL + 5); b.z = clamp(b.z, -PW - 4, PW + 4); } return false;
  }
  /* نابض القماش: قاسٍ وهو يتمدد، رخو وهو يعود */
  cloth(d, v, k) { const N = CFG.ball.net; return v > 0 ? Math.max(-.5, v - (N.stiff * d + N.damp * v) * k) : v - (N.back * d + N.slow * v) * k; }
  /* تسديدة نحو المرمى لمسها الحارس أو مدافع ثم دخلت: الهدف لمن سددها. والهدف العكسي لكرة لم تكن ذاهبة إلى المرمى */
  goal(side) {
    const b = this.ball, t = this.dir[0] === side ? 0 : 1; this.score[t]++; let p = b.last, og = false; b.inNet = true; const sh = this.shotBy, hit = sh && sh.p.team === t && this.t - sh.t < CFG.rules.ownGoal ? sh : null; if (p.team !== t) { if (hit && hit.on) { if (hit.saved) this.stats[p.team].save--; /* لمسها ولم يمنعها: ليس تصدياً */ p = hit.p; } else og = true; }
    if (!og && !(hit && hit.on)) { const S = this.stats[t]; S.on++; if (!hit) S.shots++; } this.shotBy = null;
    const g = { team: t, p, og, min: Math.min(this.cap, Math.floor(this.min) + 1), plus: Math.max(0, Math.floor(this.min) + 1 - this.cap), assist: !og && p.assist || null }; this.goals.push(g); this.gl = g; this.lost += CFG.rules.lost.goal; this.advEnd(); this.setState('goal'); this.free(); this.signal(3, Math.atan2(-this.ref.x, -this.ref.z)); this.on('goal', g);
  }
  party(h) {
    const b = this.ball, g = this.gl, s = this.dir[g.team]; stepBall(b, h, { bounce() { }, sub: k => this.net(k) });
    for (const p of this.pl) { if (p.off) continue; if (p.an === AN.dive && p.at < 1.2) { this.move(p, h); continue; }
      if (p.team === g.team && p.i) {
        const T = this.st, me = p === g.p, d = me ? 0 : hyp(p.x - g.p.x, p.z - g.p.z);
        if (me) {
          if (g.style === undefined) g.style = Math.random() * 11 | 0; const run = g.style % 4 === 1 ? 1 : g.style % 3 === 0 ? 6 : 2, end = [0, 1, 4, 3, 0, 7, 8, 9, 3, 10, 3][g.style], slide = g.style === 0 || g.style === 4 || g.style === 10;
          if (p.an !== AN.knee && !(!slide && g.style > 1 && T > 2.1)) this.go(p, 47 * s, 29, 7, 1.5) /* نحو الزاوية القريبة من الكاميرا: يُرى وجهه لا ظهره */; else p.ws = 0;
          if (T > .45 && p.an !== AN.party && p.an !== AN.knee) { this.anim(p, AN.party); p.mv = run; }
          if (T > 1.9 && !g.fin) { if (slide) { if (p.sp > 4) { g.fin = 1; this.anim(p, AN.knee); p.mv = g.style ? 1 : 0; p.face = p.rot; } } else if (g.style > 1 && T > 2.1) { g.fin = 1; this.anim(p, AN.party); p.mv = end; p.face = Math.atan2(-p.x * .1, 1); p.faceT = 1; } }
        } else if (g.og || d > 45) p.ws = 0;
        else if (g.style > 8) { /* عناق جماعي حول الهدّاف، أو كومة فوقه وهو على بطنه */
          const pile = g.style > 9, a = p.i * 2.4 + 1, r = pile ? .28 : .8, on = g.fin && d < (pile ? 1.5 : 1.35); this.go(p, g.p.x + Math.sin(a) * r, g.p.z + Math.cos(a) * r, 6.6, .12); if (on) { p.face = pile ? g.p.rot + (p.i % 2 ? .5 : -.5) * (1 + p.i % 3) : Math.atan2(g.p.x - p.x, g.p.z - p.z); p.faceT = 2; if (pile) p.ws *= .5; }
          const mv = on ? pile ? p.i % 3 < 2 ? 11 : 5 : 10 : p.i % 2 ? 6 : 2; if (T > .35 + (p.id * 7 % 6) * .3 && (p.an !== AN.party || p.mv !== mv && p.mv !== 11)) { this.anim(p, AN.party); p.mv = mv; } }
        else { this.go(p, g.p.x - s * 1.5 + Math.sin(p.id * 1.9) * 1.7, g.p.z + Math.cos(p.id * 1.9) * 1.7, 6.6, .9); if (T > .35 + (p.id * 7 % 6) * .3 && (d < 3 || (p.id + this.goals.length) % 5 > 1) && (p.an !== AN.party || (p.mv === 1 || p.mv === 2 || p.mv === 6) && d < 3 && p.sp < 1.5)) { this.anim(p, AN.party); const his = g.style % 4 === 1 ? 1 : g.style % 3 === 0 ? 6 : 2, L3 = [2, 6, 1], n3 = (p.id + this.goals.length) % 3; p.mv = d > 3 ? L3[n3] === his ? L3[(n3 + 1) % 3] : L3[n3] : [0, 7, 8, 5, 9][(p.id * 3 + this.goals.length) % 5]; if (d < 3) { p.face = Math.atan2(g.p.x - p.x, g.p.z - p.z); p.faceT = 2; } } }
      }
      else if (p.team !== g.team) { /* الفريق الذي تلقى الهدف: صدمة بحركة واحدة، ثم يمشي ببطء عائداً إلى نصفه */
        const T = this.st, w = .45 + (p.id * 7 % 5) * .16, e = w + 1.9 + (p.id * 3 % 4) * .45, u = -this.dir[p.team]; p.ws = 0;
        /* لا يقف وسط من يحتفلون: يبتعد عن الهدّاف */ const hx = p.x - g.p.x, hz = p.z - g.p.z, hd = hyp(hx, hz) || 1; if (p.i && hd < 8 && T > .4 && p.an !== AN.fall && p.an !== AN.slide) { if (p.an === AN.sad) { p.an = 0; p.at = 0; } this.go(p, p.x + hx / hd * 4 + u * 1.5, p.z + hz / hd * 4, 2.4, .3); this.move(p, h); continue; }
        if (p.i === 2 + this.goals.length % 3) { /* هذا تقترب منه الكاميرا: لا يصدّق، ثم يداه على رأسه، ثم على خصره */ if (T > .7 && T < 3.7 && p.an === 0) { this.anim(p, AN.sad); p.mv = 0; } else if (T > 3.7 && T < 5.5 && p.mv !== 1) { this.anim(p, AN.sad); p.mv = 1; } else if (T > 5.5 && p.an === 0) { this.anim(p, AN.sad); p.mv = 4; } this.move(p, h); continue; }
        if (T > w && T < w + .7 && p.an === 0) { this.anim(p, AN.sad); p.mv = [1, 4, 1, 5, 0, 4][(p.id + this.goals.length) % 6]; }
        if (T > e && p.i && (p.an === AN.sad || p.an === 0)) { if (p.an === AN.sad && p.at < 90) { p.an = 0; p.at = 0; } this.go(p, u * -(6 + (p.id * 5 % 7) * 3), p.z * .8, 1.25 + (p.id % 3) * .15, 1); } }
      else p.ws = 0;  this.move(p, h); }
    if (!(g.style > 8)) this.apart(h); if (this.st > 6.8) { this.setState('goaldone'); b.inNet = false; this.on('goalDone', g); }
  }
  afterGoal() { this.ball.inNet = false; if (this.t >= this.len + this.extra) this.endHalf(); else this.kickoff(1 - this.gl.team); }
  doSet(h) {
    const S = this.sp, p = S.taker, b = this.ball; for (const q of this.pl) if (!q.off && q !== p) { if (S.quick) { const [ax, az] = this.anchor(q, q.team === S.team); q.look = q.team !== S.team; this.go(q, q.i ? ax : -this.dir[q.team] * 50, q.i ? az : 0, 5.2, 1.5); } else q.ws = 0; this.move(q, h); }
    if (S.type !== 'kickoff') this.apart(h); const user = this.hum(S.team), I = this.U[S.team].inp;
    /* الحرة القريبة: التصويب هادئ، يميناً ويساراً، لأن الكاميرا خلف اللاعب */
    if (user && I.mag > .25) { const q = angd(Math.atan2(I.x, I.z), S.aim); S.aim += S.type === 'freekick' && hyp(PL * this.dir[S.team] - b.x, b.z) < 38 ? Math.sin(q) * I.mag * .55 * h : clamp(q, -4 * h, 4 * h); }
    if (S.re && S.re.length) S.re = S.re.filter(([q, mv, t]) => { if (this.st < t) return true; if (!S.quick) this.react(q, mv); return false; }); if (S.type === 'corner') p.call = this.st > .2 && this.st < 1.1 ? 1 : 0; /* يرفع ذراعه قبل الركنية */
    p.rot = S.aim; p.vx = p.vz = p.sp = 0; if (S.type === 'throw') { if (this.throwIn(S, p, h)) return; }
    else if (S.type !== 'kickoff') { /* يقف خلف الكرة بخطوتين، ثم يجري إليها ويضربها وقدمه عندها */
      const R = CFG.rules.runUp, G = S.go, u = G ? Math.min(1, G.t / R.t) : 0, w = u * u * (1.6 - .6 * u), d = R.back + (R.near - R.back) * w; if (G && G.dir !== undefined) S.aim += clamp(angd(G.dir, S.aim), -5 * h, 5 * h);
      p.x = b.x - Math.sin(S.aim) * d - Math.cos(S.aim) * .12 * p.foot; p.z = b.z - Math.cos(S.aim) * d + Math.sin(S.aim) * .12 * p.foot; if (G) { G.t += h; p.sp = (R.back - R.near) / R.t * (3.2 * u - 1.8 * u * u); p.vx = Math.sin(S.aim) * p.sp; p.vz = Math.cos(S.aim) * p.sp; p.ph += p.sp * h * 6.2832 / STRIDE(p.sp); const left = R.t - G.t; if (left < HIT[G.mv] && p.an !== AN.kick) { this.anim(p, AN.kick, p.foot); p.mv = G.mv; p.at = HIT[G.mv] - left; } else if (p.an === AN.kick) p.at += h; if (left > 0) return; p.at = HIT[G.mv]; p.wound = true; S.go = null; G.fn(); p.wound = false; return; }
    }
    if (user && (this.st < 14 || this.cfg.drill)) return; if (this.st < S.wait) return;
    const s = this.dir[p.team], mine = this.act(p.team), foes = this.act(1 - p.team), dg = hyp(PL * s - b.x, b.z);
    if (S.type === 'corner') { const m = mine.filter(q => q !== p && q.x * s > 38), q = m[Math.random() * m.length | 0]; this.runUp(2, () => this.passTo(p, q || null, 'lob', s, 0, 25), q && Math.atan2(q.x - b.x, q.z - b.z)); return; }
    if (S.type === 'freekick' && dg < 30) { this.runUp(1, () => this.shoot(p, clamp(.5 + dg * .006 + rnd(-.06, .08), .4, .8), (Math.random() < .5 ? -1 : 1) * rnd(.6, .95)), Math.atan2(PL * s - b.x, -b.z)); return; }
    if (S.type === 'goalkick') { this.runUp(2, () => this.keepThrow(p)); return; }
    const c = mine.filter(q => q !== p && q.i && hyp(q.x - b.x, q.z - b.z) > 4 && hyp(q.x - b.x, q.z - b.z) < (S.type === 'throw' ? 20 : 30)).map(q => [q, this.near(q.x, q.z, foes)[1] - Math.abs(hyp(q.x - b.x, q.z - b.z) - 12) * .25 + rnd(0, 2)]).sort((a, z) => z[1] - a[1]);
    const q = c[0] ? c[0][0] : mine[5]; this.runUp(0, () => this.passTo(p, q, 'pass'), Math.atan2(q.x - b.x, q.z - b.z));
  }
  /* ركلة ثابتة: خطوات الاقتراب ثم الضربة. التماس وضربة البداية فوريان */
  /* رمية التماس: يقف خلف الخط والكرة أمام صدره، ثم يخطو إلى الخط وهو يرفعها خلف رأسه، يتقوس ظهره، ويرميها بجسمه كله. الكرة في يديه حتى لحظة الإفلات. at: من 90 الرفع، ومن 98 الرمي */
  throwIn(S, p, h) {
    const b = this.ball, T = CFG.rules.throw, G = S.go, s = Math.sign(b.z) || 1, t = G ? G.t : 0; if (S.x0 === undefined) S.x0 = p.x; if (G) { if (G.dir !== undefined) S.aim += clamp(angd(G.dir, S.aim), -7 * h, 7 * h); G.t += h; }
    const u = clamp(t / T.run, 0, 1), d = T.back * (1 - u * u * (3 - 2 * u)), sn = Math.sin(S.aim), cs = Math.cos(S.aim); p.rot = S.aim; p.x = S.x0 - sn * d; p.z = s * Math.max(PW + .25, Math.abs(s * (PW + .25) - cs * d)); p.sp = G ? T.back / T.run * 6 * u * (1 - u) : 0; p.vx = sn * p.sp; p.vz = cs * p.sp; p.ph += p.sp * h * 6.2832 / STRIDE(p.sp);
    p.an = AN.throwin; p.at = !G ? 0 : t < T.run ? 90 + t : 98 + t - T.run; const [f, y] = throwPath(!G ? 0 : t < T.run ? u : 1 + (t - T.run) / T.whip), in0 = clamp((t - T.run) / T.whip, 0, 1); b.x = p.x + sn * f; b.z = p.z + cs * f; if (Math.abs(b.z) > PW) b.z += (s * PW - b.z) * in0; b.y = y; b.vx = b.vy = b.vz = 0;
    if (!G) return false; if (t < T.run + T.whip) return true; S.go = null; G.fn(); return true;
  }
  runUp(mv, fn, dir) { const S = this.sp; if (S.type === 'kickoff') { fn(); return; } if (!S.go) S.go = { t: 0, mv, fn, dir }; }
  startShootout() {
    this.pens = { r: [[], []], turn: Math.random() < .5 ? 0 : 1, n: [0, 0], over: false }; this.dir = [1, 1]; this.nextPen();
  }
  nextPen() { const P = this.pens; this.startPen(P.turn, true); }
  startPen(team, so) {
    const s = so ? 1 : this.dir[team], o = 1 - team, all = this.field(team).sort((a, b) => b.sho - a.sho), k = so ? all[this.pens.n[team] % all.length] : all[0], gk = this.gkOf(o);
    if (so) { this.dir = [0, 0]; this.dir[team] = 1; this.dir[o] = -1; }
    this.resetBall((PL - 11) * s, 0); let i = 0;
    for (const p of this.pl) if (!p.off && p !== k && p !== gk) { if (so) this.place(p, 2 + (p.i % 3) * .4, (p.team ? 1 : -1) * (2 + p.i * 1.05), Math.PI / 2); else if (!p.i) this.place(p, -48 * s, 0); else { this.place(p, (33 - (i % 3)) * s, -15 + (i * 7 % 31), 0); i++; } p.rot = Math.PI / 2 * s; }
    this.place(k, (PL - 11 - 3.2) * s, .9, Math.PI / 2 * s); this.place(gk, (PL - .25) * s, 0, -Math.PI / 2 * s);
    this.pen = { team, so, k, gk, s, ph: 'aim', t: 0, az: 0, ay: .8, wait: rnd(1.3, 2.4), human: this.hum(team), keep: this.hum(o), res: null };
    if (this.hum(team)) this.U[team].ctl = k; if (this.hum(o)) this.U[o].ctl = gk; this.ball.lastTeam = team; this.setState('pen'); this.on('pen', this.pen);
  }
  penCmd(a, pow, t, mod = '') { const P = this.pen; if (a === 'shoot' && P.human && P.team === t && P.ph === 'aim') { P.pow = pow; P.mod = TUNE.pen[mod] ? mod : ''; P.ph = 'run'; P.t = 0; } }
  doPen(h) {
    const P = this.pen, b = this.ball, { k, gk, s } = P; P.t += h;
    if (P.ph === 'aim') {
      if (P.human) { const I = this.U[P.team].inp; P.az = clamp(P.az + I.sx * 5.5 * h, -4, 4); P.ay = clamp(P.ay - I.sy * 3.2 * h, .15, 2.7); if (P.t > 15 && !this.cfg.drill) { P.pow = .5; P.ph = 'run'; P.t = 0; } }
      else if (P.t > P.wait) { P.az = (Math.random() < .5 ? -1 : 1) * rnd(1.2, 3.3); P.ay = Math.random() < .6 ? rnd(.2, .7) : rnd(1, 2.1); P.pow = rnd(.45, .8); P.ph = 'run'; P.t = 0; }
    } else if (P.ph === 'run') {
      const tx = b.x - .45 * s; k.wx = s; k.wz = -.25 * Math.sign(k.z); this.setv(k, tx - k.x, .12 - k.z, 5.6);
      if (Math.abs(k.x - tx) < .35 || P.t > 1.2) this.penKick();
    } else {
      if (P.ph === 'fly') this.penFly(h); else stepBall(b, h, { bounce() { }, sub: k => this.net(k) });
      k.ws = 0; if (P.so && P.ph === 'done' && P.t > 2.2) { this.penNext(); return; } /* في المباراة: penOpen أعادت اللعب، حتى لو ارتدت الكرة من القائم */
    }
    if (this.state !== 'pen') return; for (const p of this.pl) if (!p.off) { if (p !== k) p.ws = 0; const r = p.rot; this.move(p, h); if (p === gk && P.ph !== 'done') p.rot = -Math.PI / 2 * s; if (p !== k && p !== gk) p.rot = r; }
    if (P.ph === 'aim' || P.ph === 'run') gk.z = Math.sin(P.t * 2.2) * .22;
  }
  penKick() {
    const P = this.pen, b = this.ball, { k, gk, s } = P, M = TUNE.pen[P.mod], e = (1.15 - k.sho) * (P.pow > .88 ? 2.4 : 1) * (P.human ? .8 : 1) * (M ? M.err : 1), side = s; let z = P.az * side + gauss() * e, y = Math.max(.12, (P.mod === 'low' ? .14 : P.mod === 'chip' ? 1.35 : P.ay) + gauss() * e * .6 + (P.pow > .88 ? rnd(0, 1.5) : 0));
    const v = (15 + 13 * P.pow) * (M ? M.v : 1), d = hyp(11, z); this.anim(k, AN.kick); k.kd = P.mod === 'low' ? 2 : P.mod === 'power' ? 3 : P.mod === 'curve' ? 1 : 0; [b.vx, b.vy, b.vz] = P.mod === 'chip' ? loftBall(b, PL * s, y, z, 1.05, 6) : aimBall(b, PL * s, y, z, v, 6, 0); Object.assign(b, spinOf(b.vx, b.vz, 6, 0)); b.knuck = 0; b.last = k; b.lastTeam = k.team; b.kick++; b.kind = 'shot'; P.ph = 'fly'; P.t = 0; k.assist = null;
    this.stats[k.team].shots++; this.shotBy = { p: k, on: Math.abs(z) < GW && y < GH, t: this.t }; if (this.shotBy.on) this.stats[k.team].on++; this.on('kick', { p: k, kind: 'shot', pow: v });
    let dz, dy; if (P.keep) { const I = this.U[gk.team].inp, ix = I.sx; dz = Math.abs(ix) < .3 ? 0 : Math.sign(ix) * -s * 2.3 * -1; dy = I.sy < -.35 ? 1.8 : .6; } else { const lv = [.14, .24, .33, .4][this.cfg.diff], ok = Math.random() < lv; dz = ok ? clamp(z, -2.7, 2.7) : [-2.3, 0, 2.3][Math.random() * 3 | 0]; dy = ok ? y : 1; }
    P.dz = dz; if (Math.abs(dz) > .4) { this.dive(gk, dz, dy, .42); }
  }
  penFly(h) {
    const P = this.pen, b = this.ball, gk = P.gk, s = P.s; let out = null;
    stepBall(b, h, { bounce() { }, sub: () => {
      this.frame(); const dx = b.x - gk.x, sp = hyp(b.vx, b.vz);
      if (!P.tested && Math.abs(dx) < .4) { P.tested = true; const dz = gk.an === AN.dive ? this.gap(gk, b.z - gk.z, b.y) + .15 : Math.abs(b.z - gk.z), R = .8, hi = gk.an === AN.dive && Math.abs(b.y - gk.dive.y) > 1.25; if (dz < R && !hi && b.y < 2.4 && Math.random() < clamp(1.1 - (sp - 15) * .03, .35, .95) * (1 - .42 * dz / R)) { out = 'save'; b.vx = -s * rnd(3, 6); b.vz = Math.sign(b.z - gk.z || 1) * rnd(3, 7); b.vy = rnd(1, 3); b.last = gk; b.lastTeam = gk.team; return true; } }
      if (b.x * s > PL + BR) { out = Math.abs(b.z) < GW && b.y < GH ? 'goal' : 'miss'; return true; } return false;
    } });
    if (!out && P.t > 2.2) out = 'miss'; if (!out) { if (!P.so && P.t > .3 && b.vx * s < 0) { P.ph = 'done'; this.penOpen(); } return; }
    P.res = out; P.ph = 'done'; P.t = 0; if (out === 'save') { this.stats[gk.team].save++; this.on('save', gk); }
    if (P.so) { if (out === 'goal') { b.inNet = true; } this.pens.r[P.team].push(out === 'goal' ? 1 : 0); this.pens.n[P.team]++; this.on('penRes', { out, team: P.team }); if (this.cfg.drill) this.drillTally(out); this.anim(P.k, out === 'goal' ? AN.party : AN.sad); if (out !== 'goal') P.k.mv = 1; }
    else if (out === 'goal') { b.last = P.k; this.state = 'play'; this.goal(s); } else { b.kind = 'loose'; this.penOpen(); if (out === 'miss') this.lines(); }
  }
  penOpen() { this.ball.kind = 'loose'; this.ball.flags = null; this.ball.passBy = null; this.setState('play'); this.pen.k.cd = .4; this.path = this.predict(); this.tick = 0; }
  penNext() {
    if (this.cfg.drill) { this.nextDrill(); return; }
    this.ball.inNet = false; const P = this.pens, [a, c] = P.r, sa = a.reduce((x, y) => x + y, 0), sc = c.reduce((x, y) => x + y, 0), la = Math.max(0, 5 - a.length), lc = Math.max(0, 5 - c.length); let w = -1;
    if (a.length < 5 || c.length < 5 || a.length !== c.length) { if (a.length <= 5 && c.length <= 5) { if (sa > sc + lc) w = 0; if (sc > sa + la) w = 1; } } else if (sa !== sc) w = sa > sc ? 0 : 1;
    if (w >= 0) { P.over = true; P.win = w; P.s = [sa, sc]; this.setState('end'); this.on('end'); return; } P.turn = 1 - P.turn; this.nextPen();
  }
});
