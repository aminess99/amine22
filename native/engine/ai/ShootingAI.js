/* التسديد والرأس */
extend(class {
  /* mod: '' عادية، power قوية، curve مقوسة، chip ساقطة. aim: نقطة z على خط المرمى (يدوي) */
  shoot(p, pow, az, kind, mod = '', aim) {
    const s = this.dir[p.team], b = this.ball, gx = PL * s, d = hyp(gx - b.x, b.z), gk = this.gkOf(1 - p.team), human = this.hum(p.team), hp = this.U[p.team].help, fst = kind !== 'head' && mod !== 'volley' && mod !== 'half' && this.state === 'play' && this.po.by === p && this.po.how === 'receive' && this.po.at < .3 ? CFG.ball.shot.first : null, M = mod === 'volley' ? CFG.ball.shot.volley : mod === 'half' ? CFG.ball.shot.half : TUNE.shots[mod] || null; if (human && hp === 0 && kind !== 'head' && !M) pow = Math.min(pow, .86);
    let z = aim !== undefined ? aim : az !== null && Math.abs(az) > .2 ? human && hp === 0 ? Math.sign(az) * 2.95 : az * 3.35 : (gk.z > (b.z * .1) ? -1 : 1) * 2.7;
    let y = mod === 'low' ? .12 + pow * .22 : mod === 'power' ? .3 + pow * 1.35 : .25 + Math.pow(pow, 1.5) * 2.05;
    /* الجسم المائل عن الهدف والجري والتعب والضغط والقوة الزائدة: كلها تقلل الدقة، والأول يقلل السرعة أيضاً */
    const F = p.wound && p.an === AN.kick && kind !== 'head' ? CFG.ball.shot.style[SHOTK[p.mv]] : null, off0 = kind === 'head' || this.state === 'set' ? 0 : Math.abs(angd(Math.atan2(gx - b.x, z - b.z), p.rot)) / Math.PI, off = p.mv === 13 && F ? 1 - off0 : off0, run = kind === 'head' ? 0 : p.sp / 9;
    const e = (.65 + d * .085) * (1.5 - p.sho) * (this.pressure(p) < 1.4 ? 1.45 + (.78 - p.com) * .9 : 1) * (.82 + 2.6 * Math.pow(Math.max(0, pow - .45), 1.7)) * (p.weak && kind !== 'head' ? 1 + (TUNE.foot.err - 1) * (1.7 - p.wf) / .9 : 1) * CFG.ball.shot.err * (1 + off * (p.side < 0 === angd(Math.atan2(gx - b.x, z - b.z), p.rot) < 0 ? 1.25 : 1.6) + run * .22 + (1 - p.stam) * .35 + (kind === 'head' ? 0 : CFG.player.puff.shot * this.gasp(p))) * (human ? AST(hp).shotErr : this.human < 0 ? .95 : this.D.err) * (M ? M.err : 1) * (fst ? fst.err : 1) * (F ? F.err : 1) * (1 + this.offBal(p, kind));
    const Q = CFG.ball.shot, v = (kind === 'head' ? Q.head + Q.headPower * pow : (Q.base + Q.power * pow) * (.86 + .16 * p.sho)) * (1 - off * .42) * (M ? M.v : 1) * (fst ? fst.v : 1) * (F ? F.v : 1) * (p.weak && kind !== 'head' ? 1 - (1 - TUNE.foot.v) * (1.7 - p.wf) / .9 : 1);
    /* قوة متوسطة: لف جانبي حول الحارس. قوة عالية: دوران أمامي يهبط بالكرة، أو كرة بلا دوران */
    const placed = kind !== 'head' && (mod === 'curve' || !mod && pow < .72 && d > 9), hard = kind !== 'head' && (mod === 'power' || !mod && pow > .72), knuck = hard && d > 19 && Math.random() < .3;
    /* خارج القدم: الكرة تلف إلى الجهة الأخرى */ const side = kind === 'head' ? 0 : F && F.side ? -p.side * F.side : -clamp(-z / 3.4 + b.z / 16, -1, 1) * s * (mod === 'curve' ? M.side : placed ? 66 : 18) * (knuck ? 0 : 1), top = kind === 'head' ? 0 : mod === 'low' ? 24 : hard ? (knuck ? 0 : 26) : y < .5 ? 20 : -6;
    y = Math.max(.12, y + (pow > .92 ? rnd(0, 1.2) : 0)); let [vx, vy, vz] = mod === 'chip' ? loftBall(b, gx, 1.15, z, clamp(d / 12, .95, 1.9), -14) : aimBall(b, gx, y, z, v, top, side);
    /* نقطة ملامسة القدم للكرة: hx يميناً ويساراً، hy فوق مركزها أو تحته. البعد عن المركز يغيّر الاتجاه والارتفاع واللف معاً، ويضيّع جزءاً من القوة */
    const C = Q.contact, hx = gauss(), hy = gauss(), ea = hx * e / d, eu = -hy * e * .55 / d, c = Math.cos(ea), n = Math.sin(ea), loss = kind === 'head' ? 1 : 1 - C.loss * Math.min(1.5, hx * hx + hy * hy) * Math.min(1.4, e); [vx, vz] = [(vx * c - vz * n) * loss, (vx * n + vz * c) * loss]; vy = Math.max(.25, vy + eu * v); p.hit = { x: hx, y: hy, first: !!fst };
    this.lastShooter = p; this.stats[p.team].shots++; this.kick(p, vx, vy, vz, kind || 'shot', null, top + (kind === 'head' || knuck ? 0 : hy * C.top), side - (kind === 'head' || knuck ? 0 : hx * C.side)); if (knuck) { b.knuck = rnd(.1, 6.2); b.knuck2 = rnd(3, 6); }
    b.isShot = b.kick; b.mod = mod; this.path = this.predict();
    const on = this.path.find(q => q.x * s >= PL); b.shotOn = !!on && Math.abs(on.z) < GW && on.y < GH; if (b.shotOn) this.stats[p.team].on++; this.shotBy = { p, on: b.shotOn, t: this.t };
    this.sight(gk, p); if (this.state === 'play' && kind !== 'head') this.brave(p, z);
  }
  /* كم هو غير متوازن لحظة التسديد؟ دوران حاد للتو، أو دفعة خصم، أو كرة بعيدة عن قدمه. صفة التوازن تخفف ذلك */
  offBal(p, kind) { if (kind === 'head' || this.state !== 'play') return 0; const B = CFG.ball.shot.bal, j = Math.max(0, 1 - (this.t - (p.jolt ?? -9)) / B.time); return (Math.min(1.6, p.sway || 0) * B.sway + j * B.jolt + clamp(this.po.gap - .75, 0, .6) * B.gap) * (1.75 - p.bal); }
  /* احتمال الهدف من هنا الآن: زاوية المرمى المفتوحة، والمسافة، ومن يقف في الطريق، ومكان الحارس، والضغط، والقدم، والمهارة */
  xg(p) {
    const s = this.dir[p.team], dx = PL - p.x * s, z = p.z, d = hyp(dx, z), foes = this.act(1 - p.team), gk = this.gkOf(1 - p.team); if (d > 36 || dx < .3) return 0; const th = Math.atan2(2 * GW * dx, dx * dx + z * z - GW * GW); let q = .62 * Math.pow(th < 0 ? th + Math.PI : th, 2.1), wall = 1;
    for (const o of foes) { if (!o.i) continue; const u = (o.x * s - p.x * s) / dx; if (u < .04 || u > .97) continue; const e = Math.abs(o.z - z * (1 - u)), w = GW * u + .55; if (e < w) wall *= 1 - .5 * (1 - e / w * .5) * (u < .5 ? 1 : .7); }
    const nd = this.near(p.x, p.z, foes)[1], rel = Math.abs(angd(Math.atan2(PL * s - p.x, -z), p.rot)); if (gk && !gk.off) { const u = (gk.x * s - p.x * s) / dx, e = Math.abs(gk.z - z * (1 - clamp(u, 0, 1))); if (u < 0 || e > GW + 1) q *= 2.1; else if (dx * (1 - u) > 6 && d > 13) q *= 1.35; }
    return clamp(q * wall * (nd < 1.4 ? .72 : nd < 2.4 ? .9 : 1) * (.45 + .7 * p.sho) * (rel > 1.3 ? .55 : rel > .7 ? .82 : 1), 0, .85);
  }
  /* كيف يسدد؟ ساقطة إن تقدم الحارس، ومقوسة للزاوية البعيدة، وأرضية في الزحام القريب، وقوية من بعيد. ثم يختار الزاوية الأبعد عن الحارس والأقل إغلاقاً */
  shotPlan(p) {
    const s = this.dir[p.team], gk = this.gkOf(1 - p.team), foes = this.act(1 - p.team), d = hyp(PL * s - p.x, p.z), out = PL - gk.x * s, nd = this.near(p.x, p.z, foes)[1]; let z = 0, bv = -9;
    for (const q of [-3, -2.2, 2.2, 3]) { let v = Math.abs(q - (gk.z + (q - gk.z) * .1)) * .5 + clamp(this.lane(p.x, p.z, PL * s, q, this.field(1 - p.team)), -1, 1.4) * 1.1 + rnd(0, .9 * (1.7 - p.com)) - (Math.abs(q) > 2.5 ? .25 : 0); if (v > bv) { bv = v; z = q; } }
    const far = Math.sign(z) !== Math.sign(p.z || z), mod = out > 5.5 && d > 11 && d < 30 && nd > 1.6 ? 'chip' : d > 21 ? (p.sho > .8 && Math.random() < .55 ? 'power' : 'curve') : d < 13 ? (nd < 2 || Math.random() < .45 ? 'low' : '') : far && Math.random() < .55 ? 'curve' : Math.random() < .3 ? 'low' : '';
    return { mod, az: z / 3.35, pow: clamp((mod === 'chip' ? .4 : mod === 'low' ? .42 : .38) + d * .012 + rnd(-.09, .12) * (1.6 - p.com), .28, .9) };
  }
  header(p) {
    const b = this.ball, s = this.dir[p.team], dg = hyp(PL * s - p.x, p.z); if (this.U[p.team].buf?.a === 'clear' && p === this.U[p.team].ctl && this.hum(p.team)) { this.U[p.team].buf = null; if (p.an !== AN.head) { this.anim(p, AN.head); p.at = .22; } const I = this.U[p.team].inp; this.clear(p, I.mag > .25 ? I.x : s, I.mag > .25 ? I.z : rnd(-.7, .7), true); return; } if (b.flags && b.flags.has(p.id) && b.lastTeam === p.team) { this.gain(p); return; }
    p.tried = b.kick; if (p.an !== AN.head || p.at > .5) { this.anim(p, AN.head); p.at = .22; } const u = this.U[p.team], human = this.hum(p.team) && p === u.ctl, q = u.buf, I = u.inp; if (human) u.buf = null; if (b.passBy && b.passBy.team === p.team) { this.stats[p.team].ok++; p.assist = b.passBy; }
    if (dg < 17 && (!human || !q || q.a === 'shoot')) { this.shoot(p, human && q ? clamp(q.pow, .3, .8) : rnd(.3, .7), human && I.mag > .25 ? I.z : rnd(-.9, .9), 'head'); return; }
    /* لا أحد قريب ولا أمر منتظر: يهدّئها برأسه لنفسه */
    if (!q && b.isShot !== b.kick && p.x * s > -30 && this.pressure(p) > 3 && hyp(b.vx, b.vz) < 17) { this.gain(p, b.passBy && b.passBy.team === p.team ? 'receive' : 'loose', 'head'); return; }
    const H = CFG.player.air.pass, aim = human && I.mag > .25; let ax = s, az = rnd(-.8, .8); if (aim) { ax = I.x; az = I.z; }
    /* رأسية إلى زميل: الأقرب إلى جهة العصا، وإلا فأفضل زميل حر. تنزل أمام قدمه وهو يجري. وبلا زميل: يبعدها بعيداً داخل الملعب */
    const m = aim ? this.pickTarget(p, ax, az, 11) : this.headTo(p); if (m) {
      const d0 = hyp(m.x - b.x, m.z - b.z), t = clamp(d0 / H.v, .5, 1.5), er = (1.15 - p.str * .3 - p.pas * .7) * H.turn, tx = clamp(m.x + m.vx * t * .9 + gauss() * er, 1 - PL, PL - 1), tz = clamp(m.z + m.vz * t * .9 + gauss() * er, 1 - PW, PW - 1);
      this.kick(p, (tx - b.x) / t, (GRAV * t * t / 2 - b.y + .25) / t, (tz - b.z) / t, 'head', m); return; }
    const l = hyp(ax, az) || 1, deep = p.x * s < H.deep, d = deep ? H.clear : 13, t = deep ? H.clearT : 1.1, tx = clamp(b.x + ax / l * d, 1 - PL, PL - 1), tz = clamp(b.z + az / l * d, 1.5 - PW, PW - 1.5);
    this.kick(p, (tx - b.x) / t, (GRAV * t * t / 2 - b.y + .2) / t, (tz - b.z) / t, 'head', null);
  }
  /* أفضل زميل لرأسية: قريب وحر وطريق الكرة إليه مفتوح. قرب مرمانا لا يلعبها إلا لحر تماماً وليس إلى الخلف */
  headTo(p) {
    const H = CFG.player.air.pass, s = this.dir[p.team], foes = this.act(1 - p.team), line = this.offLine(p.team), deep = p.x * s < H.deep; let m = null, bv = H.min;
    for (const q of this.act(p.team)) {
      if (q === p || !q.i || q.stun > 0) continue; const d = hyp(q.x - p.x, q.z - p.z), f = (q.x - p.x) * s; if (d < H.near || d > H.far || q.x * s > line + .1) continue;
      const o = this.near(q.x, q.z, foes)[1], ln = clamp(this.lane(p.x, p.z, q.x, q.z, foes), -1, 2.5); if (deep && (o < H.safe || f < 0)) continue;
      const v = Math.min(H.open, o) * .5 + ln * H.lane * .5 + f * H.fwd + (q.call > 0 ? .4 : 0) - d * .03; if (v > bv) { bv = v; m = q; }
    } return m;
  }
});
