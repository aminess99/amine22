/* أفعال اللاعب: الحركة والالتحام والمراوغة والتمرير والتسديد والرأس */
extend(class {
  kick(p, vx, vy, vz, kind, target, top = 0, side = 0) {
    const b = this.ball; b.owner = null; b.vx = vx; b.vy = vy; b.vz = vz; Object.assign(b, spinOf(vx, vz, top, side)); b.knuck = 0; b.kind = kind; b.target = target || null;
    b.last = p; b.lastTeam = p.team; b.kick++; b.t0 = 0; p.cd = .45; p.holdT = 0; b.shotOn = false;
    if (kind !== 'head') {
      if (this.sp && this.sp.type === 'throw' && this.state === 'set') { this.anim(p, AN.throwin); p.at = 98.6; p.rot = Math.atan2(vx, vz); }
      else { if (!p.wound) { this.anim(p, AN.kick); p.mv = kind === 'shot' ? 1 : kind === 'lob' ? 2 : 0; p.at = HIT[p.mv]; } if (this.state === 'set') p.rot = Math.atan2(vx, vz); p.face = Math.atan2(vx, vz); p.faceT = .22; }
    }
    const s = this.dir[p.team], line = this.offLine(p.team), free = this.state === 'set' && this.sp && ['throw', 'corner', 'goalkick'].includes(this.sp.type);
    b.flags = free ? null : new Set(this.act(p.team).filter(q => q !== p && q.x * s > line + .25).map(q => q.id));
    if (kind === 'pass' || kind === 'lob') { this.stats[p.team].pass++; b.passBy = p; } else b.passBy = null;
    if (this.state === 'set') { this.setState('play'); this.on('restart', this.sp.type); this.sp = null; }
    if (target && target.i && this.hum(p.team)) this.take(p.team, target);
    this.path = this.predict(); this.on('kick', { p, kind, pow: hyp(vx, vz) });
  }
  /* القدم المناسبة: القوية عادةً. وإن كانت الكرة ستذهب بعيداً عن اتجاه جسمه ضربها بالقدم التي تفتح تلك الجهة، وإن أغلق خصم جهة القوية أبعد الكرة عنه */
  footFor(p, dir) {
    const F = TUNE.foot, rel = angd(dir, p.rot); let f = p.foot; if (Math.abs(rel) > F.turn && Math.abs(rel) < 2.2) f = rel < 0 ? -1 : 1;
    else { const [o, d] = this.near(p.x, p.z, this.act(1 - p.team)); if (o && d < F.near) { const a = angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot); if (Math.abs(a) > .5 && Math.abs(a) < 2.4 && (a < 0 ? 1 : -1) === f) f = -f; } }
    p.weak = f !== p.foot; return f;
  }
  strike(p, mv, ang, fn, dir = ang ?? p.rot) {
    const ft = this.state === 'play' ? this.footFor(p, dir) : p.foot; if (this.state !== 'play') p.weak = false;
    if (this.state !== 'play' || p.an === AN.hold) { p.side = ft; fn(); return; } if (p.wind) return;
    const d = [.07, .13, .11][mv]; this.anim(p, AN.kick, ft); p.mv = mv; p.at = HIT[mv] - d; p.wind = { t: d, fn }; if (ang !== null) { p.face = ang; p.faceT = d + .2; }
  }
  windUp(p, h) {
    const w = p.wind; if (this.ball.owner !== p || p.stun > 0) { p.wind = null; return; }
    if ((w.t -= h) <= 0) { p.wind = null; p.wound = true; w.fn(); p.wound = false; }
  }
  pressure(p) { return this.near(p.x, p.z, this.act(1 - p.team))[1]; }
  pickTarget(p, ax, az, ideal, through, cone) {
    const H = this.hum(p.team) && AST(this.U[p.team].help), pro = H && this.U[p.team].help === 2 && !(this.state === 'set'); if (!cone) cone = H ? pro ? .5 : H.cone : 1.05;
    const s = this.dir[p.team], line = this.offLine(p.team); const foes = this.act(1 - p.team).slice(1); let best = null, bs = 1e9; const a0 = Math.atan2(ax, az);
    for (const m of this.act(p.team)) {
      if (m === p) continue; const dx = m.x - p.x, dz = m.z - p.z, d = hyp(dx, dz); if (d < 3 || d > 48) continue;
      const a = Math.abs(angd(Math.atan2(dx, dz), a0)); if (a > cone) continue;
      let v = a * 20 + Math.abs(d - ideal) * .38; if (!m.i) v += 14; if (m.x * s > line + .4) v += 12; if (m.call > 0) v -= 2; if (through && m.run > 0 && m.runTo) v -= 5; if (through) v -= m.base[0] * 6; v += clamp(1.7 - this.lane(p.x, p.z, m.x + m.vx * d / 17, m.z + m.vz * d / 17, foes), 0, 2.4) * (H && H.lane || 6);
      if (v < bs) { bs = v; best = m; }
    }
    return best || (cone < 1.5 && !pro ? this.pickTarget(p, ax, az, ideal, through, 1.75) : null);
  }
  pass(p, ax, az, pow, type, mod = '') { /* type: pass | through | lob. mod: chip بينية فوق الدفاع، power سريعة، one مرّر وانطلق */
    const a = this.aimPass(p, ax, az, pow, type, mod); this.passTo(p, a.m, type, ax, az, a.ideal, a.free, mod, a.spot);
    if (mod === 'one' && p.i && this.state === 'play') { const s = this.dir[p.team]; p.run = 2.2; p.runTo = [clamp(Math.min(p.x * s + 15, Math.max(this.offLine(p.team) - .4, p.x * s + 4)) * s, 3 - PL, PL - 3), clamp(p.z + (a.m && a.m.z > p.z ? -3 : 3), -30, 30)]; p.role = 'run'; p.call = 1.4; }
  }
  /* تحليل البينية: لكل زميل نجرب نقاطاً أمامه وعلى جانبيه خلف الدفاع، ونقارن زمن وصوله (حسب سرعته واتجاه جريه) بزمن وصول أسرع مدافع والحارس وبزمن الكرة.
     تفوز المساحة التي يصلها زميلنا أولاً، والأقرب إلى اتجاه عصاك والقوة التي ضغطتها */
  throughSpot(p, m, ax, az, ideal, high) {
    const s = this.dir[p.team], b = this.ball, T = TUNE.through, foes = this.act(1 - p.team), a0 = Math.atan2(ax, az), top = this.top(m) * .96; let best = null, bv = -99;
    for (const g of T.lead) for (const w of T.wide) {
      const x = clamp(m.x + m.vx * .35 + s * g, 3.5 - PL, PL - 3.5), z = clamp(m.z + m.vz * .35 + w, 2 - PW, PW - 2), dx = x - b.x, dz = z - b.z, d = hyp(dx, dz); if (d < 6 || d > (high ? 52 : 42)) continue;
      const ang = Math.abs(angd(Math.atan2(dx, dz), a0)); if (ang > 1.25) continue;
      const rx = x - m.x, rz = z - m.z, rl = hyp(rx, rz) || 1, vr = (m.vx * rx + m.vz * rz) / rl, tr = (rl - clamp(vr, -3, 8) * .28) / top + .3;
      const arr = clamp(9 - tr * 2.1, T.slow, T.fast), tb = high ? clamp(d / 16.5, .95, 2.5) : 2 * d / (Math.min(25, rollV(d, arr)) + arr), at = Math.max(tr, tb); let tf = 9;
      for (const o of foes) { const l = hyp(x - o.x, z - o.z), t = o.i ? Math.max(0, l - .7) / (this.top(o) * .95) + .25 : Math.max(0, l - 1) / 7.2 + .3; if (t < tf) tf = t; }
      const ln = high ? 1.4 : clamp(this.lane(b.x, b.z, x, z, foes), -1, 1.8), v = clamp(tf - at, -1.6, 1) * T.margin + ln * T.lane + (x - m.x) * s * .035 - ang * T.dir - Math.abs(d - ideal) * .035 - Math.abs(w) * .02 - Math.max(0, tr - tb) * .6 - Math.max(0, tb - tr - .6) * .3 + (Math.abs(z) < 16 ? .12 : 0);
      if (v > bv) { bv = v; best = { x, z, v, arr, margin: tf - at, tr, tb, lane: ln }; }
    } return best;
  }
  aimThrough(p, ax, az, pow, ideal, mod) {
    const H = AST(this.U[p.team].help), s = this.dir[p.team], line = this.offLine(p.team), a0 = Math.atan2(ax, az), high = mod === 'chip'; let best = null, bv = -99;
    for (const m of this.act(p.team)) {
      if (m === p || !m.i || m.x * s > line + .3) continue; const dx = m.x - p.x, dz = m.z - p.z, d = hyp(dx, dz); if (d < 3 || d > 44) continue; if (Math.abs(angd(Math.atan2(dx, dz), a0)) > H.cone + .45) continue;
      const q = this.throughSpot(p, m, ax, az, ideal, high); if (!q) continue; const v = q.v + (m.run > 0 ? .5 : 0) + (m.call > 0 ? .15 : 0) + m.base[0] * .35 + (m.pace - .75) * .8 + (m.x - p.x) * s * .012; if (v > bv) { bv = v; best = { m, spot: q }; }
    } return best;
  }
  /* أين ستذهب التمريرة؟ بمساعدة: إلى أفضل زميل. يدوي: إلى النقطة التي تشير إليها بالضبط، والقوة هي المسافة */
  aimPass(p, ax, az, pow, type, mod = '') {
    const ideal = type === 'lob' ? 16 + pow * 28 : 9 + pow * 24, hu = this.hum(p.team);
    if (type === 'through' && hu && this.state === 'play' && this.U[p.team].help !== 2) { const q = this.aimThrough(p, ax, az, pow, ideal + 5, mod); if (q) return { m: q.m, spot: q.spot, ideal, free: false }; }
    if (!(this.hum(p.team) && this.U[p.team].help === 2) || this.state === 'set') return { m: this.pickTarget(p, ax, az, ideal, type === 'through'), ideal, free: false };
    const x = clamp(p.x + ax * ideal, -PL + .5, PL - .5), z = clamp(p.z + az * ideal, -PW + .5, PW - .5); let m = null, mv = 99; for (const q of this.act(p.team)) { if (q === p || !q.i) continue; const a = Math.abs(angd(Math.atan2(q.x - p.x, q.z - p.z), Math.atan2(ax, az))), v = hyp(q.x - x, q.z - z); if ((a < AST(2).cone || v < 7) && v < mv) { mv = v; m = q; } }
    return { m: mv < 16 ? m : null, ideal, free: true, x, z };
  }
  passTo(p, m, type, ax, az, ideal, free, mod = '', spot = null) {
    const s = this.dir[p.team], b = this.ball; let tx, tz;
    const thr = this.state === 'set' && this.sp.type === 'throw';
    if (m && !free) {
      /* نقطة اللقاء: زمن وصول الكرة يحدد مكان الزميل، ومكانه يحدد زمن الوصول. ثلاث جولات تكفي */
      const d0 = hyp(m.x - b.x, m.z - b.z), arr = type === 'through' ? 4.4 : 9.2; tx = m.x; tz = m.z;
      for (let k = 0; k < 3; k++) { const d = hyp(tx - b.x, tz - b.z), t = type === 'lob' ? clamp(d / 17.5, .85, 2.6) : 2 * d / (Math.min(25, rollV(d, arr)) + arr); tx = m.x + m.vx * t * .95; tz = m.z + m.vz * t * .95; }
      /* إلى القدم البعيدة عن المدافع */
      if (type === 'pass') { const [o, od] = this.near(m.x, m.z, this.act(1 - p.team)); if (o && od < 3) { tx += (m.x - o.x) / (od || 1) * .45; tz += (m.z - o.z) / (od || 1) * .45; } }
      if (spot) { tx = spot.x; tz = spot.z; m.run = 2.2; m.runTo = [tx, tz]; m.role = 'run'; m.call = 0; }
      else if (type === 'through') {
        if (m.run > 0 && m.runTo) { const rx = m.runTo[0] - m.x, rz = m.runTo[1] - m.z, l = hyp(rx, rz) || 1, g = clamp(d0 * .42, 5.5, Math.max(6, Math.min(13, l + 2))); tx = m.x + rx / l * g; tz = m.z + rz / l * g; }
        else { const g = clamp(d0 * .32, 5, 10); tx += s * g + (ax || 0) * 2; tz += (az || 0) * 3; }
        tx = clamp(tx, -PL + 2.5, PL - 2.5); m.run = 2; m.runTo = [tx, tz]; m.role = 'run'; m.call = 0; }
      tx = clamp(tx, -PL + 1, PL - 1); tz = clamp(tz, -PW + .8, PW - .8);
    } else { tx = p.x + ax * ideal; tz = p.z + az * ideal; }
    let dx = tx - b.x, dz = tz - b.z, d = hyp(dx, dz) || 1;
    const e = gauss() * (1.12 - p.pas) * (type === 'lob' ? .22 : .16) * (this.pressure(p) < 1.6 ? 1.6 : 1) * (this.hum(p.team) ? AST(this.U[p.team].help).passErr : 1) * (p.weak ? TUNE.foot.pass : 1) * (spot ? .7 : 1), c = Math.cos(e), n = Math.sin(e);
    [dx, dz] = [(dx * c - dz * n) / d, (dx * n + dz * c) / d];
    if (thr) { d = Math.min(d, 24); b.y = 2; const [vx, vy, vz] = loftBall(b, b.x + dx * d, .8, b.z + dz * d, clamp(d / 13, .5, 1.5), -8); this.kick(p, vx, vy, vz, 'lob', m, -8); return; }
    if (type === 'through' && mod === 'chip') { const t = spot ? clamp(d / 16.5, .95, 2.5) : clamp(d / 17, .95, 2.5), [vx, vy, vz] = loftBall(b, b.x + dx * d, BR, b.z + dz * d, t, -30); this.kick(p, vx, vy, vz, 'lob', m, -30); return; }
    if (type === 'lob') { d = clamp(d, 8, 55); const box = m && (PL - tx * s) < 16 && Math.abs(tz) < 14, [vx, vy, vz] = loftBall(b, b.x + dx * d, box && d > 13 ? 1.75 : BR, b.z + dz * d, clamp(d / 17.5, .85, 2.6), -22); this.kick(p, vx, vy, vz, 'lob', m, -22); return; }
    /* شبه مساعدة: القوة التي ضغطتها تسرّع التمريرة أو تبطئها حول القوة المناسبة */
    const mix = !free && m && ideal && this.hum(p.team) ? AST(this.U[p.team].help).powMix : 0, v = Math.min(25, rollV(d, spot ? spot.arr : type === 'through' ? 4.4 : free ? 6.5 : 9.2) * (mod === 'power' ? TUNE.passHard : 1) * (mix > 0 && mix < 1 ? 1 + mix * clamp((ideal - d) / d, -.4, .6) * .45 : 1)); this.kick(p, dx * v, 0, dz * v, 'pass', m, v / BR * .75);
  }
  /* mod: '' عادية، power قوية، curve مقوسة، chip ساقطة. aim: نقطة z على خط المرمى (يدوي) */
  shoot(p, pow, az, kind, mod = '', aim) {
    const s = this.dir[p.team], b = this.ball, gx = PL * s, d = hyp(gx - b.x, b.z), gk = this.gkOf(1 - p.team), human = this.hum(p.team), hp = this.U[p.team].help, M = TUNE.shots[mod] || null; if (human && hp === 0 && kind !== 'head' && !M) pow = Math.min(pow, .86);
    let z = aim !== undefined ? aim : az !== null && Math.abs(az) > .2 ? human && hp === 0 ? Math.sign(az) * 2.95 : az * 3.35 : (gk.z > (b.z * .1) ? -1 : 1) * 2.7;
    let y = mod === 'low' ? .12 + pow * .22 : mod === 'power' ? .3 + pow * 1.35 : .25 + Math.pow(pow, 1.5) * 2.05;
    /* الجسم المائل عن الهدف والجري والتعب والضغط والقوة الزائدة: كلها تقلل الدقة، والأول يقلل السرعة أيضاً */
    const off = kind === 'head' || this.state === 'set' ? 0 : Math.abs(angd(Math.atan2(gx - b.x, z - b.z), p.rot)) / Math.PI, run = kind === 'head' ? 0 : p.sp / 9;
    const e = (.65 + d * .085) * (1.5 - p.sho) * (this.pressure(p) < 1.4 ? 1.45 : 1) * (.82 + 2.6 * Math.pow(Math.max(0, pow - .45), 1.7)) * (p.weak && kind !== 'head' ? TUNE.foot.err : 1) * (1 + off * (p.side < 0 === angd(Math.atan2(gx - b.x, z - b.z), p.rot) < 0 ? 1.25 : 1.6) + run * .22 + (1 - p.stam) * .35) * (human ? AST(hp).shotErr : this.human < 0 ? .95 : this.D.err) * (M ? M.err : 1);
    const v = (kind === 'head' ? 13 + 5 * pow : (16 + 18 * pow) * (.86 + .16 * p.sho)) * (1 - off * .42) * (M ? M.v : 1) * (p.weak && kind !== 'head' ? TUNE.foot.v : 1);
    /* قوة متوسطة: لف جانبي حول الحارس. قوة عالية: دوران أمامي يهبط بالكرة، أو كرة بلا دوران */
    const placed = kind !== 'head' && (mod === 'curve' || !mod && pow < .72 && d > 9), hard = kind !== 'head' && (mod === 'power' || !mod && pow > .72), knuck = hard && d > 19 && Math.random() < .3;
    const side = kind === 'head' ? 0 : -clamp(-z / 3.4 + b.z / 16, -1, 1) * s * (mod === 'curve' ? M.side : placed ? 66 : 18) * (knuck ? 0 : 1), top = kind === 'head' ? 0 : mod === 'low' ? 24 : hard ? (knuck ? 0 : 26) : y < .5 ? 20 : -6;
    y = Math.max(.12, y + (pow > .92 ? rnd(0, 1.2) : 0)); let [vx, vy, vz] = mod === 'chip' ? loftBall(b, gx, 1.15, z, clamp(d / 12, .95, 1.9), -14) : aimBall(b, gx, y, z, v, top, side);
    const ea = gauss() * e / d, eu = gauss() * e * .55 / d, c = Math.cos(ea), n = Math.sin(ea); [vx, vz] = [vx * c - vz * n, vx * n + vz * c]; vy = Math.max(.25, vy + eu * v);
    this.lastShooter = p; this.stats[p.team].shots++; this.kick(p, vx, vy, vz, kind || 'shot', null, top, side); if (knuck) { b.knuck = rnd(.1, 6.2); b.knuck2 = rnd(3, 6); }
    b.isShot = b.kick; b.mod = mod; this.path = this.predict();
    const on = this.path.find(q => q.x * s >= PL); b.shotOn = !!on && Math.abs(on.z) < GW && on.y < GH; if (b.shotOn) this.stats[p.team].on++;
    const D = this.human >= 0 && !this.hum(gk.team) ? this.D.react : .25; gk.react = D + rnd(0, .1) - (gk.gk - .8) * .25; gk.reactKick = b.kick;
  }
  predict() {
    const b = { ...this.ball, owner: null }, r = []; let t = 0;
    for (let i = 0; i < 70; i++) { r.push({ x: b.x, y: b.y, z: b.z, t }); stepBall(b, .05); t += .05; if (Math.abs(b.x) > PL + 3 || Math.abs(b.z) > PW + 3) { r.push({ x: b.x, y: b.y, z: b.z, t }); break; } }
    return r;
  }
  meet(p) { /* أقرب نقطة يصل فيها اللاعب إلى الكرة */
    const v = this.top(p) * .92, P = this.path, hi = p.i ? 1.9 : 2.3; let last = P[P.length - 1] || this.ball;
    for (const q of P) if (q.y < hi && hyp(q.x - p.x, q.z - p.z) <= v * q.t + .5) return q;
    return { ...last, t: 4 + hyp(last.x - p.x, last.z - p.z) / v };
  }
  cmd(a, pow = .4, t = this.human, mod = '') { ground(this.cfg.wet);
    if (t < 0 || !this.hum(t)) return; const u = this.U[t];
    if (this.state === 'pen') { this.penCmd(a, pow, t, mod); return; }
    const p = u.ctl, b = this.ball; if (!p) return;
    const mine = b.owner === p && this.state === 'play' || this.state === 'set' && this.sp.taker === p;
    if (a === 'dash') { if (this.state === 'play') this.dash(p); return; }
    if (mine) { this.exec(p, a, pow, mod); return; }
    if (this.state !== 'play') return;
    if (a === 'switch') { this.switchCtl(true, t); return; }
    if (a === 'slide' && !b.owner?.i && b.owner) return;
    if (a === 'slide') { if (b.lastTeam !== t || b.owner && b.owner.team !== t) this.slide(p); return; }
    if (a === 'tackle') { if (b.lastTeam !== t || b.owner && b.owner.team !== t) this.tackle(p); return; }
    if (['pass', 'through', 'lob', 'shoot'].includes(a)) u.buf = { a, pow, mod, t: .9 };
  }
  /* اندفاع: قفزة سرعة قصيرة. بالكرة تبتعد عن القدم فيسهل قطعها، وتكلف من اللياقة */
  dash(p) {
    const D = TUNE.dash; if (p.dashCd > 0 || p.stun > 0 || p.stam < D.min || p.an === AN.slide || p.an === AN.fall || p.an === AN.hold || p.wind) return false; p.dash = D.t; p.dashCd = D.cd; p.stam = Math.max(.25, p.stam - D.stam); p.fit = Math.max(.35, p.fit - D.stam * .12);
    const I = this.U[p.team].inp, a = I.mag > .25 ? Math.atan2(I.x, I.z) : p.rot, v = Math.max(p.sp, 3); if (Math.abs(angd(a, p.rot)) < 1.2) { p.vx = Math.sin(a) * v; p.vz = Math.cos(a) * v; } this.on('dash', p); return true;
  }
  /* تدخل مباشر وهو واقف: خطوة نحو الكرة ثم حكم. الفشل يترك المدافع خلف اللعب لحظة */
  tackle(p) {
    const T = TUNE.tackle, b = this.ball, d = hyp(b.x - p.x, b.z - p.z); if (p.tkCd > 0 || p.tk || p.stun > 0 || p.an === AN.slide || p.an === AN.fall) return false;
    if (d > T.far) return this.dash(p); /* بعيد عن الكرة: يندفع ليصل أولاً */
    const a = Math.atan2(b.x + b.vx * T.t - p.x, b.z + b.vz * T.t - p.z), v = Math.min(6.5, 2.4 + d * 2.1); p.vx = p.vx * .4 + Math.sin(a) * v; p.vz = p.vz * .4 + Math.cos(a) * v; this.anim(p, AN.poke); p.face = a; p.faceT = .35; p.tk = { t: T.t }; p.tkCd = T.cd; return true;
  }
  tackleHit(p, h) {
    if ((p.tk.t -= h) > 0) return; p.tk = null; const T = TUNE.tackle, b = this.ball, o = b.owner; if (!o || o.team === p.team || o.an === AN.hold || p.stun > 0) return;
    if (hyp(b.x - p.x, b.z - p.z) > T.reach) { p.stun = T.miss; return; } const f = Math.cos(angd(Math.atan2(p.x - o.x, p.z - o.z), o.rot)), hu = this.hum(p.team);
    const ch = T.base * Math.pow(p.def / o.dri, 1.6) * (f > .2 ? 1 : f > -.4 ? .82 : .4) * (o.boost > 0 ? .4 : 1) * (o.dash > 0 ? 1.25 : 1) * (hu ? [1.12, 1, .94][this.U[p.team].help] : 1);
    if (Math.random() < ch) { this.steal(p, o, .72); return; } if (f < -.4 && Math.random() < T.foul) { this.foul(p, o); return; } p.stun = T.miss;
  }
  steal(o, p, keep) {
    const b = this.ball; p.cd = .75; p.stun = .38; this.on('tackle', o); b.last = o; b.lastTeam = o.team; b.passBy = null; b.flags = null; b.kick++;
    if (Math.random() < keep) this.gain(o); else { b.owner = null; b.kind = 'loose'; const a = Math.atan2(b.x - o.x, b.z - o.z) + rnd(-.9, .9), v = rnd(3, 7); b.vx = Math.sin(a) * v; b.vz = Math.cos(a) * v; o.cd = .15; this.path = this.predict(); this.tick = 0; }
  }
  exec(p, a, pow, mod = '') {
    if (p.wind) return; const I = this.U[p.team].inp;
    let { x, z, mag } = I; if (mag < .25) { x = Math.sin(this.state === 'set' ? this.sp.aim : p.rot); z = Math.cos(this.state === 'set' ? this.sp.aim : p.rot); }
    const l = hyp(x, z) || 1; x /= l; z /= l;
    const set = this.state === 'set' ? this.sp.type : '';
    if (a === 'shoot') {
      const far = hyp(PL * this.dir[p.team] - this.ball.x, this.ball.z);
      if (set === 'throw' || set === 'kickoff') this.pass(p, x, z, pow, 'pass');
      else if (set === 'goalkick' || p.an === AN.hold || far > 42) this.strike(p, 2, Math.atan2(x, z), () => this.pass(p, x, z, .9, 'lob'), Math.atan2(x, z));
      else {
        const b = this.ball, s = this.dir[p.team], az = I.mag > .25 ? z : null, man = this.U[p.team].help === 2 && az !== null && x * s > .12, aim = man ? clamp(b.z + z / (x * s) * (PL - b.x * s), -11, 11) : undefined; /* يدوي: الكرة تذهب حيث تشير العصا، ولو خارج المرمى */
        this.strike(p, 1, null, () => this.shoot(p, pow, az, undefined, mod, aim), Math.atan2(PL * s - b.x, (aim ?? (az ? Math.sign(az) * 2.6 : 0)) - b.z)); if (mod === 'power' && p.wind) p.wind.t += TUNE.shots.power.wind;
      }
    }
    else if (a === 'skill') this.skill(p, x, z);
    else if (a === 'pass' || a === 'through' || a === 'lob') this.strike(p, a === 'lob' ? 2 : 0, null, () => this.pass(p, x, z, pow, a, mod), Math.atan2(x, z));
  }
  skill(p, x, z) {
    if (p.skillCd > 0 || p.an === AN.hold || p.wind) return; p.skillCd = 1.9; const rel = x === undefined ? 0 : angd(Math.atan2(x, z), p.rot), A = Math.abs(rel);
    const mv = A > 2.1 ? 3 : A > .55 ? 2 : p.sp > 3 && Math.random() < .7 ? 1 : 0; this.anim(p, AN.spin, A > .2 ? Math.sign(rel) : Math.random() < .5 ? 1 : -1); p.mv = mv;
    if (mv === 3) { p.vx *= .35; p.vz *= .35; } if (mv > 1) { p.face = p.rot + rel; p.faceT = .35; }
    const [o, d] = this.near(p.x, p.z, this.act(1 - p.team).slice(1));
    p.boost = .6; if (o && d < 2.8 && Math.random() < .45 + (p.dri - o.def) * 1.5) { o.stun = .7; this.anim(o, mv === 2 ? AN.bump : AN.poke, -p.side); } this.on('skill');
  }
  switchCtl(manual, t = this.human) {
    if (t < 0) return; const u = this.U[t], best = this.nextCtl(t, manual); if (!best) return;
    if (manual && u.ctl) { u.seen = u.seen.filter(q => this.t - q[1] < 1.6 && this.t >= q[1]).slice(-3); u.seen.push([u.ctl, this.t]); } this.take(t, best);
  }
  /* من الأنسب الآن؟ الأسرع إلى نقطة أمام حامل الكرة في طريقه إلى مرمانا، وليس الأقرب إليه فقط. الضغط المتكرر يمر على التالي */
  nextCtl(t, manual = true) {
    const u = this.U[t], b = this.ball, s = this.dir[t], o = b.owner; let best = null, bv = 1e9, gx = 0, gz = 0; if (o) { const l = hyp(-PL * s - o.x, o.z) || 1; gx = (-PL * s - o.x) / l; gz = -o.z / l; }
    for (const p of this.act(t)) {
      if (!p.i || p === u.ctl && manual || p.stun > .3 || p.an === AN.fall) continue; let v;
      if (o) { const d = hyp(p.x - o.x, p.z - o.z), k = Math.min(5, d * .4); v = hyp(p.x - o.x - gx * k, p.z - o.z - gz * k); const ahead = (p.x - o.x) * gx + (p.z - o.z) * gz; if (ahead < -1) v += 4 + Math.min(4, -ahead * .5); v -= ((o.x - p.x) * p.vx + (o.z - p.z) * p.vz) / (d || 1) * .15; } else v = this.path.length ? this.meet(p).t * 7 : hyp(p.x - b.x, p.z - b.z);
      if (manual) for (const [q, w] of u.seen) if (q === p && this.t - w < 1.6 && this.t >= w) v += 40; if (v < bv) { bv = v; best = p; }
    } return best;
  }
  slide(p) {
    const late = p.tkCd > TUNE.tackle.cd - .35 && p.an !== AN.fall; /* سحبة على «تدخل»: يتحول التدخل الواقف إلى انزلاق */
    if (p.stun > 0 && !late || p.an === AN.slide) return; if (late) { p.stun = 0; p.tk = null; } const b = this.ball; let a = p.rot; if (hyp(b.x - p.x, b.z - p.z) < 5) a = Math.atan2(b.x + b.vx * .15 - p.x, b.z + b.vz * .15 - p.z);
    this.anim(p, AN.slide); p.rot = a; p.vx = Math.sin(a) * 9.2; p.vz = Math.cos(a) * 9.2; p.slid = false; this.on('slide');
  }
  /* تصادم الأجسام: دفع متبادل حسب الكتلة، والالتحام القوي يُفقد التوازن */
  bodies(h) {
    const b = this.ball, L = this.pl;
    for (let i = 0; i < 22; i++) { const p = L[i]; if (p.off) continue; for (let j = i + 1; j < 22; j++) {
      const q = L[j]; if (q.off) continue; const dx = q.x - p.x, dz = q.z - p.z; if (dx > .74 || dx < -.74 || dz > .74 || dz < -.74) continue; const d = hyp(dx, dz) || .01; if (d > .74) continue;
      const nx = dx / d, nz = dz / d, dn = p.an === AN.fall || q.an === AN.fall || p.an === AN.slide || q.an === AN.slide, M = p.mass + q.mass, k = (.74 - d) * (dn ? .25 : .55); p.x -= nx * k * q.mass / M; p.z -= nz * k * q.mass / M; q.x += nx * k * p.mass / M; q.z += nz * k * p.mass / M; if (dn) continue;
      const vn = (q.vx - p.vx) * nx + (q.vz - p.vz) * nz; if (vn >= 0) continue; const J = -vn * 1.12 * p.mass * q.mass / M; p.vx -= nx * J / p.mass; p.vz -= nz * J / p.mass; q.vx += nx * J / q.mass; q.vz += nz * J / q.mass;
      if (vn > -3.4 || p.team === q.team) continue; if (vn < -4.6) this.on('bump', -vn);
      for (const [a, o, sg] of [[p, q, 1], [q, p, -1]]) {
        if (a.an || a.stun > 0 || !a.i) continue; const hit = -vn * o.mass / a.mass * (b.owner === a ? .85 : 1) * rnd(.7, 1.2); if (hit < 5) continue;
        this.anim(a, AN.bump, Math.sign(Math.cos(a.rot) * nx * sg - Math.sin(a.rot) * nz * sg) || 1); a.stun = .3;
        if (b.owner === a) { const back = Math.cos(angd(Math.atan2(nx * sg, nz * sg), a.rot)) < -.55; if (back && hit > 5.4 && this.state === 'play' && Math.random() < .4) { this.foul(o, a); return; } if (Math.random() < .45) { b.owner = null; b.kind = 'loose'; b.passBy = null; b.flags = null; b.kick++; b.target = null; b.vx = a.vx * .8 + rnd(-2, 2); b.vz = a.vz * .8 + rnd(-2, 2); a.cd = .35; this.path = this.predict(); this.pathAge = 0; this.tick = 0; } }
      }
    } }
  }
  setv(p, x, z, s) { const l = hyp(x, z); if (l < .001) { p.ws = 0; return; } p.wx = x / l; p.wz = z / l; p.ws = s; }
  go(p, x, z, s, tol = .4) { const dx = x - p.x, dz = z - p.z, d = hyp(dx, dz); if (d < tol) p.ws = 0; else this.setv(p, dx, dz, Math.min(s, d * 2.2 + .6)); }
  move(p, h) {
    if (p.an) { p.at += h; const L = p.an === AN.kick ? KLEN[p.mv] : p.an === AN.spin ? SLEN[p.mv] : ANLEN[p.an]; if (p.at > L) { p.an = 0; p.at = 0; if (p.dive) p.dive = null; } }
    p.cutCd = (p.cutCd || 0) - h; let tx = p.wx * p.ws, tz = p.wz * p.ws, acc = 16; const v0 = hyp(p.vx, p.vz), top = 8.6, user = p === this.U[p.team].ctl;
    if (p.an === AN.slide) { tx = tz = 0; acc = p.at < .4 ? 6 : 24; }
    else if (p.an === AN.dive) { acc = p.at < .55 ? 0 : 16; tx = tz = 0; }
    else if (p.an === AN.knee) { tx = tz = 0; acc = 4.2; }
    else if (p.stun > 0 || p.an === AN.fall) { tx *= .15; tz *= .15; acc = p.an === AN.fall && p.mv === 1 ? 6 : 11; }
    else if (p.an === AN.kick && p.at < HIT[p.mv] + .08) { tx *= .7; tz *= .7; }
    else {
      const dot = tx * p.vx + tz * p.vz, turn = v0 > .5 && p.ws > .5 ? Math.abs(angd(Math.atan2(tx, tz), Math.atan2(p.vx, p.vz))) : 0;
      if (p.an === AN.cut) acc = 27; else if (dot > 0 && p.ws > v0) acc = (user ? 17 : 14.5) * (1 - .58 * Math.min(1, v0 / top)); else acc = user ? 19 : 16.5; if (p.dash > 0) acc *= TUNE.dash.acc;
      p.tu = turn > 1.45 ? (p.tu || 0) + h : 0; if (p.tu > (user ? .02 : .09) && v0 > (user ? 4.1 : 4.7) && p.ws > 2.8 && !p.an && p.cutCd <= 0) { this.anim(p, AN.cut, Math.sign(angd(Math.atan2(tx, tz), Math.atan2(p.vx, p.vz)))); p.cutCd = user ? .7 : 1.5; }
    }
    const dx = tx - p.vx, dz = tz - p.vz, d = hyp(dx, dz), k = Math.min(1, acc * h / (d || 1)); p.vx += dx * k; p.vz += dz * k;
    p.x += p.vx * h; p.z += p.vz * h; p.x = clamp(p.x, -PL - 3, PL + 3); p.z = clamp(p.z, -PW - 3, PW + 3);
    p.sp = hyp(p.vx, p.vz); p.ph += p.sp * h * 6.2832 / STRIDE(p.sp) / clamp((p.sp - .25) / .9, .55, 1);
    if (p.an !== AN.slide && p.an !== AN.dive && p.an !== AN.fall && p.an !== AN.knee) {
      const b = this.ball, tb = Math.atan2(b.x - p.x, b.z - p.z); p.faceT = (p.faceT || 0) - h;
      const a = p.faceT > 0 ? p.face : p.look && p.sp < 5 && p.ws < 5.2 ? tb : p.sp > .7 ? p.an === AN.cut && p.ws ? Math.atan2(tx, tz) : Math.atan2(p.vx, p.vz) : tb;
      if (p.faceT > 0 || !(p.sp <= .7 && b.owner === p)) { const e = angd(a, p.rot), m = (p.an === AN.cut || p.faceT > 0 ? 15 : 10) * h; p.rot += clamp(e * Math.min(1, 13 * h), -m, m); }
    }
    /* fit: لياقة المباراة، تنقص بالجري ولا تعود إلا في الاستراحة. stam: نَفَس اللاعب الآن، وسقفه fit */
    if (this.state === 'play' && !this.cfg.solo) p.fit = Math.max(.35, p.fit - (p.i ? .62 : .15) * (1.8 - p.sta) * p.sp * p.sp / 49 * h / this.cfg.half); p.stam = clamp(p.stam + (p.sp > 6.4 ? -.022 : p.sp < 4 ? .012 : .002) * h, .25, p.fit);
  }
  userMove(p, h) {
    const x = p.wx * p.ws, z = p.wz * p.ws; p.look = false; this.drive(p, h);
    if (p.hand > 0) { const k = 1 - p.hand / TUNE.hand, X = x + (p.wx * p.ws - x) * k, Z = z + (p.wz * p.ws - z) * k; p.hand -= h; if (this.ball.owner !== p) this.setv(p, X, Z, hyp(X, Z)); }
  }
  /* تراجع واحتواء: يبقى بين حامل الكرة والمرمى ووجهه للكرة. وإن كان بعيداً عنه وقف في خط التمرير إلى أخطر خصم */
  contain(p, o, I, top) {
    const J = TUNE.jockey, s = this.dir[p.team], gx = -PL * s, d = hyp(gx - o.x, o.z) || 1, dd = hyp(o.x - p.x, o.z - p.z), ax = (gx - o.x) / d, az = -o.z / d; p.look = true;
    if (dd < J.near) { const k = J.gap, x = o.x + o.vx * .36 + ax * k + I.x * .9, z = o.z + o.vz * .36 + az * k + I.z * .9, e = hyp(x - p.x, z - p.z); this.go(p, x, z, dd > J.gap + 3 || o.sp > top * J.v ? top : Math.max(top * J.v, Math.min(top, o.sp + e)), .12); return; }
    let r = null, rv = 1e9; for (const q of this.act(1 - p.team)) { if (q === o || !q.i) continue; const dx = q.x - o.x, dz = q.z - o.z, L = hyp(dx, dz); if (L < 6 || L > 34) continue; const u = clamp(((p.x - o.x) * dx + (p.z - o.z) * dz) / (L * L), .3, .8), v = hyp(o.x + dx * u - p.x, o.z + dz * u - p.z) + (q.x * s) * .12 - (I.mag > .25 ? (dx * I.x + dz * I.z) / L * 3 : 0); if (v < rv) { rv = v; r = [o.x + dx * u, o.z + dz * u]; } }
    if (r) this.go(p, r[0], r[1], top * .92, .25); else this.go(p, o.x + ax * 8, o.z + az * 8, top * .9, .4);
  }
  drive(p, h) {
    const b = this.ball, I = this.U[p.team].inp, mine = b.owner === p, top = this.top(p), R = TUNE.sprint; p.spr = clamp((p.spr || 0) + (I.sprint && I.mag > .15 ? h / R.up : -h / R.down), 0, 1); let sp = (R.jog + (top - R.jog) * p.spr * (2 - p.spr)) * (mine ? .94 : 1) * Math.min(1, .35 + I.mag * .75); if (p.dash > 0) sp = top * TUNE.dash.v; const auto = AST(this.U[p.team].help).press;
    if (p.an === AN.hold) { p.holdT += h; p.ws = 0; if (I.mag > .25) p.rot += clamp(angd(Math.atan2(I.x, I.z), p.rot), -6 * h, 6 * h); if (p.holdT > 5) this.keepThrow(p); return; }
    if (mine) {
      p.keep = 0; if (p.boost > 0) sp = Math.max(sp, top * 1.12); if (I.mag > .15) this.setv(p, I.x, I.z, sp); else if (p.boost > 0 || p.dash > 0) this.setv(p, Math.sin(p.rot), Math.cos(p.rot), sp); else p.ws = 0; return;
    }
    if (b.owner && b.owner.team !== p.team) {
      const o = b.owner, od = hyp(o.x - p.x, o.z - p.z), idle = I.mag < .15 && !I.press && o.an !== AN.hold; if (o.an === AN.hold && !I.jock && I.mag < .15) { p.ws = 0; return; }
      if (p.tk) { this.setv(p, o.x - p.x, o.z - p.z, top * .8); return; }
      if (I.jock || idle && auto === 1 && od < 9) { this.contain(p, o, I, top); return; }
      if (I.press || idle && auto === 2 && od < 14) { const s = this.dir[p.team], gx = -PL * s, d = hyp(gx - o.x, o.z) || 1, dd = hyp(o.x - p.x, o.z - p.z), k = dd > 3 ? 1.6 : 0; this.setv(p, o.x + o.vx * .3 + (gx - o.x) / d * k + I.x * .6 - p.x, o.z + o.vz * .3 - o.z / d * k + I.z * .6 - p.z, top * (I.sprint || dd > 4 ? 1 : .9)); }
      else if (I.mag > .15) this.setv(p, I.x, I.z, sp); else if (p.dash > 0) this.setv(p, Math.sin(p.rot), Math.cos(p.rot), sp); else p.ws = 0; return;
    }
    const q = this.meet(p), dx = q.x - p.x, dz = q.z - p.z, d = hyp(dx, dz) || 1, tgt = b.target === p; if (b.lastTeam === p.team && !tgt && b.target) { if (I.mag > .15) this.setv(p, I.x, I.z, sp); else p.ws = 0; return; }
    if (I.mag < .15) { if (d > .2) this.go(p, q.x, q.z, top, .15); else p.ws = 0; return; }
    const dot = (I.x * dx + I.z * dz) / d / (hyp(I.x, I.z) || 1), k = tgt ? (dot > -.5 ? .8 : .3) : dot > .3 ? .7 : 0;
    this.setv(p, dx / d * k + I.x * (1 - k), dz / d * k + I.z * (1 - k), k > .6 ? Math.max(sp, Math.min(top, d * 3 + 2)) : sp);
  }
  gain(p) {
    const b = this.ball, prev = b.passBy; if (b.flags && b.flags.has(p.id) && b.lastTeam === p.team) { this.stats[p.team].off++; this.dead('freekick', 1 - p.team, clamp(p.x, -50, 50), clamp(p.z, -32, 32), { offside: true, p }); return; }
    if (prev && prev.team === p.team && prev !== p) this.stats[p.team].ok++; b.passBy = null; b.flags = null;
    if (prev && prev.team === p.team) p.assist = prev; else p.assist = null;
    if (p.i && b.touchBy !== p && !this.U[p.team].buf) { /* لمسة أولى: كرة سريعة أو تحت ضغط قد تبتعد عن القدم */
      const rv = hyp(b.vx - p.vx, b.vz - p.vz) + Math.abs(b.vy) * .6, bad = clamp((rv - 9) * .035, 0, .5) * (1.75 - p.dri) * (p.sp > 6 ? 1.35 : 1) * (this.pressure(p) < 1.8 ? 1.3 : 1) * (this.hum(p.team) ? .55 : 1);
      if (Math.random() < bad) { const a = Math.atan2(b.vx * .35 + p.vx + rnd(-1.5, 1.5), b.vz * .35 + p.vz + rnd(-1.5, 1.5)), v = p.sp * .9 + rnd(1.6, 3.4); b.vx = Math.sin(a) * v; b.vz = Math.cos(a) * v; b.vy = Math.max(0, rnd(-1, 1.4)); Object.assign(b, spinOf(b.vx, b.vz, v / BR, 0)); b.owner = null; b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.target = p; b.touchBy = p; b.kick++; p.cd = .22; this.path = this.predict(); this.pathAge = 0; return; }
    } b.touchBy = null;
    b.owner = p; b.last = p; b.lastTeam = p.team; b.target = null; b.kind = ''; b.vx = b.vy = b.vz = 0; const hu = this.hum(p.team), u = this.U[p.team]; p.think = rnd(.1, .3) * (hu ? 1 : this.D.think); p.keep = 0; p.safe = hu ? .7 : .35;
    if (hu) { this.take(p.team, p); if (u.buf) { const q = u.buf; u.buf = null; this.carry(0); if (q.a === 'shoot') this.on('first', p); this.exec(p, q.a, q.pow, q.mod); } }
  }
  carry(h) {
    const b = this.ball, p = b.owner, px = b.x, pz = b.z;
    if (p.an === AN.hold) { b.x = p.x + Math.sin(p.rot) * .34; b.z = p.z + Math.cos(p.rot) * .34; b.y = p.mv === 1 ? .3 + .82 * smooth01((p.at - .5) / .75) : p.mv === 2 ? 1.95 - .83 * smooth01(p.at / .6) : 1.12; b.vx = p.vx; b.vz = p.vz; b.vy = 0; return; }
    if (!p.i && this.inBox(p, p.team)) { this.hold(p); return; }
    const u = ((p.ph / 6.2832 - .42) % 1 + 1) % 1, push = Math.sin(Math.PI * Math.pow(u, .62)), sk = p.an === AN.spin ? p.mv : -1, w = sk < 0 ? 0 : Math.sin(Math.min(1, p.at / SLEN[sk]) * Math.PI);
    const r = sk === 0 ? .42 : sk === 3 ? .5 - .5 * w : .4 + (.05 + .085 * p.sp) * push + (p.dash > 0 ? .25 * push : 0), sd = sk === 2 ? p.side * .45 * w : -.1, k = Math.min(1, h * (p.sp > 3 ? 19 : 12)), S = Math.sin(p.rot), C = Math.cos(p.rot); b.x += (p.x + S * r + C * sd - b.x) * k; b.z += (p.z + C * r - S * sd - b.z) * k; b.y += (BR - b.y) * Math.min(1, h * 12);
    if (h) { b.vx = (b.x - px) / h; b.vz = (b.z - pz) / h; b.wz = -b.vx / BR; b.wx = b.vz / BR; } b.vy = 0; b.wy = 0; p.safe -= h;
    if (this.lines()) return;
    for (const o of this.act(1 - p.team)) {
      if (o.stun > 0 || o.cd > 0 || o.an === AN.slide) continue; const d = hyp(o.x - b.x, o.z - b.z); if (d > 1.1) continue;
      if (!o.i) { if (this.inBox(b, o.team) && Math.random() < h * 5.5 * o.gk) { p.stun = .5; p.cd = .7; this.hold(o); this.stats[o.team].save++; return; } continue; }
      const hu = this.hum(o.team), user = hu && o === this.U[o.team].ctl; let rate = user ? (this.U[o.team].inp.press ? 2.5 : this.U[o.team].inp.jock ? 1.2 : .9) : hu ? 1.3 : 1.9 * this.D.tack * (o.duel > 0 ? 1 : .4);
      if (this.human < 0) rate = 1.9; rate *= Math.pow(o.def / p.dri, 2.2); const face = Math.cos(angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot)); if (face < -.2) rate *= .3; if (p.sp > 6.5) rate *= 1.25; if (p.boost > 0) rate *= .25; if (p.dash > 0) rate *= TUNE.dash.loose; if (p.safe > 0) rate *= .2; if (p.an === AN.hop) continue; if (face < -.4 && p.i && Math.random() < h * .16) { this.foul(o, p); return; }
      if (Math.random() < rate * h) {
        this.anim(o, AN.poke); this.steal(o, p, .62); return;
      }
    }
  }
  slideHit(p) {
    const b = this.ball; if (p.slid || p.at > .5) return; const o = b.owner, at = (x, z) => hyp(x - p.x - Math.sin(p.rot) * .6, z - p.z - Math.cos(p.rot) * .6); let d = at(b.x, b.z);
    if (this.past && d > .85 && d < 2.2) { const g = this.past(p.team); if (g && g.o === o && g.y < .7) d = Math.min(d, at(g.x, g.z)); } /* أونلاين: نحكم بما كان على شاشة المنزلق */
    if (d < .85 && b.y < .7 && (!o || o.team !== p.team && o.an !== AN.hold)) {
      p.slid = true; if (o && o.i && !o.an && o.hopT !== b.kick && Math.random() < (o.boost > 0 ? .75 : .1 + .32 * o.dri)) { o.hopT = b.kick; this.anim(o, AN.hop); return; } const clean = o ? Math.random() < .82 * (Math.abs(angd(p.rot, o.rot)) < .8 ? .55 : 1) : true;
      if (clean) { if (o) { o.stun = .6; o.cd = .8; this.drop(o, p); } b.owner = null; b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.passBy = null; b.flags = null; b.kick++; b.target = null; const v = rnd(5, 9); b.vx = Math.sin(p.rot) * v; b.vz = Math.cos(p.rot) * v; b.vy = rnd(0, 2); p.cd = .5; this.path = this.predict(); this.on('tackle', p); return; }
      this.foul(p, o); return;
    }
    for (const q of this.act(1 - p.team)) if (hyp(q.x - p.x, q.z - p.z) < .62 && q.an !== AN.fall) { p.slid = true; if (Math.random() < .8) this.foul(p, q); return; }
  }
  /* الرأس فقط عند الالتحام أو للتسديد أو للإبعاد؛ غير ذلك ينتظر نزولها إلى صدره أو قدمه */
  wantsHead(p) {
    const s = this.dir[p.team], x = p.x * s, near = this.near(p.x, p.z, this.act(1 - p.team).slice(1))[1]; if (p === this.U[p.team].ctl && this.U[p.team].buf) return true;
    return near < 1.9 || x > 36 && Math.abs(p.z) < 11 || x < -36 && near < 5;
  }
  /* يقفز اللاعب قبل وصول الكرة، فيلتقيها رأسه في أعلى نقطة، ويقفز معه منافسه */
  leap(h) {
    this.pathAge += h; const b = this.ball; if (b.y < 1.1 && b.vy <= 0 || b.isShot === b.kick || !this.chase) return;
    for (const q of [...this.chase[0], ...this.chase[1]]) {
      if (!q || !q.i || q.an || q.stun > 0 || q.cd > 0 || q.jump === b.kick || !this.wantsHead(q)) continue;
      for (const o of this.path) { const t = o.t - this.pathAge; if (t < .16) continue; if (t > .3) break; if (o.y > 1.4 && o.y < 2.6 && hyp(o.x - q.x - q.vx * t, o.z - q.z - q.vz * t) < .95) { q.jump = b.kick; this.anim(q, AN.head); q.at = Math.max(0, .3 - t); break; } }
    }
  }
  contact() {
    const b = this.ball, v = hyp(b.vx, b.vy, b.vz); let c = null, cd = 9;
    for (const p of this.pl) {
      if (p.off || p.cd > 0 || p.stun > 0 && p.an !== AN.dive || p.an === AN.slide) continue; const dx = b.x - p.x, dz = b.z - p.z, d = hyp(dx, dz);
      if (!p.i && this.inBox(p, p.team) && b.lastTeam !== p.team || !p.i && b.target === p) { if (this.save(p, dx, dz, d, v)) return; continue; }
      if (!p.i && p.an === AN.dive) continue;
      const tgt = b.target === p, reach = tgt ? 1.05 : .8; if (d > reach || b.y > 2.45) continue;
      if (b.y > 1.35) { if (p.tried === b.kick || v > 24 || !this.wantsHead(p)) continue; const w = d + rnd(0, .5) - p.def * .1; if (w < cd) { cd = w; c = p; } continue; }
      if (p.team !== b.lastTeam && !tgt && b.kind !== 'loose' && v > 5) { const cut = this.U[p.team].inp.jock && p === this.U[p.team].ctl ? TUNE.jockey.cut : 1; if (p.tried === b.kick) continue; if (d > Math.min(.8, .62 * cut)) continue; p.tried = b.kick; const shot = b.isShot === b.kick, ch = shot ? .5 : cut * clamp(1.15 - v * .034, .3, .95) * (this.hum(p.team) || this.human < 0 ? .85 : [.35, .5, .68, .85][this.cfg.diff]); if (Math.random() > ch) continue; if (shot || v > 19) { this.deflect(p); return; } }
      else if (v > 21 && !tgt) continue;
      if (d < cd) { cd = d; c = p; }
    }
    if (!c) return; if (b.y > 1.35) this.header(c); else { if (b.y > .75 && !c.an) { this.anim(c, AN.bump); c.mv = 1; } this.gain(c); }
  }
  deflect(p) { /* انعكاس عن الجسم: يعتمد على موضع الاصطدام وسرعة اللاعب */
    const b = this.ball, l = hyp(b.x - p.x, b.z - p.z) || 1, a = Math.atan2(b.x - p.x, b.z - p.z) + rnd(-.35, .35), nx = Math.sin(a), nz = Math.cos(a), rx = b.vx - p.vx, rz = b.vz - p.vz, vn = rx * nx + rz * nz, e = rnd(.35, .55);
    if (vn < 0) { b.vx -= (1 + e) * vn * nx; b.vz -= (1 + e) * vn * nz; } b.vx = b.vx * .72 + p.vx * .2; b.vz = b.vz * .72 + p.vz * .2; b.vy = Math.abs(b.vy) * .4 + rnd(.4, 3.2) * Math.min(1, -vn / 14); b.wx *= .3; b.wz *= .3; b.wy = rnd(-20, 20); b.knuck = 0;
    b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.kick++; b.target = null; b.flags = null; b.passBy = null; p.cd = .3; this.path = this.predict(); this.on('block');
  }
  header(p) {
    const b = this.ball, s = this.dir[p.team], dg = hyp(PL * s - p.x, p.z); if (b.flags && b.flags.has(p.id) && b.lastTeam === p.team) { this.gain(p); return; }
    p.tried = b.kick; if (p.an !== AN.head || p.at > .5) { this.anim(p, AN.head); p.at = .22; } const u = this.U[p.team], human = this.hum(p.team) && p === u.ctl, q = u.buf, I = u.inp; if (human) u.buf = null; if (b.passBy && b.passBy.team === p.team) { this.stats[p.team].ok++; p.assist = b.passBy; }
    if (dg < 17 && (!human || !q || q.a === 'shoot')) { this.shoot(p, human && q ? clamp(q.pow, .3, .8) : rnd(.3, .7), human && I.mag > .25 ? I.z : rnd(-.9, .9), 'head'); return; }
    let ax = s, az = rnd(-.8, .8); if (human && I.mag > .25) { ax = I.x; az = I.z; }
    const m = this.pickTarget(p, ax, az, 11), d = m ? hyp(m.x - b.x, m.z - b.z) : 13, l = hyp(ax, az), t = clamp(d / 12, .5, 1.3); if (m) { ax = (m.x - b.x) / d; az = (m.z - b.z) / d; } else { ax /= l; az /= l; }
    this.kick(p, ax * d / t, (GRAV * t * t / 2 - b.y + .2) / t, az * d / t, 'head', m);
  }
});
