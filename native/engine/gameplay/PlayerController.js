/* أوامر المستخدم وحركة لاعبه */
extend(class {
  cmd(a, pow = .4, t = this.human, mod = '') { ground(this.cfg.wet);
    if (t < 0 || !this.hum(t)) return; const u = this.U[t];
    if (this.state === 'pen') { this.penCmd(a, pow, t, mod); return; }
    const p = u.ctl, b = this.ball; if (!p) return;
    const mine = b.owner === p && this.state === 'play' || this.state === 'set' && this.sp.taker === p;
    if (a === 'quick') { if (this.state === 'dead' && this.pend.quick && this.pend.team === t) this.pend.want = true; return; }
    if (a === 'dash') { if (this.state === 'play') this.dash(p); return; }
    if (mine) { this.exec(p, a, pow, mod); return; }
    if (this.state !== 'play') return;
    if (a === 'switch') { this.switchCtl(true, t); return; }
    if (a === 'slide' && !b.owner?.i && b.owner) return;
    if (a === 'slide') { if (b.lastTeam !== t || b.owner && b.owner.team !== t) this.slide(p); return; }
    /* كرة حرة أو عالية قرب مرمانا: «تدخل» يبعدها من أول لمسة */
    if (a === 'clear' || a === 'tackle' && !b.owner && b.x * this.dir[t] < -22 && hyp(b.x - p.x, b.z - p.z) < 8) { if (!b.owner) u.buf = { a: 'clear', pow, mod, t: .9 }; return; }
    if (a === 'tackle') { if (b.lastTeam !== t || b.owner && b.owner.team !== t) this.tackle(p); return; }
    if (['pass', 'through', 'lob', 'shoot'].includes(a)) u.buf = { a, pow, mod, t: .9 };
  }
  exec(p, a, pow, mod = '') {
    if (p.wind || p.rel && p.an === AN.hold) return; const I = this.U[p.team].inp;
    let { x, z, mag } = I; if (mag < .25) { x = Math.sin(this.state === 'set' ? this.sp.aim : p.rot); z = Math.cos(this.state === 'set' ? this.sp.aim : p.rot); }
    /* العصا متروكة ووجهه إلى مرماه القريب: اللعبة تخرج إلى الأمام والجانب، لا إلى شبكته */ { const g = this.dir[p.team]; if (mag < .25 && this.state === 'play' && p.x * g < -PL + 30 && x * g < .25) { x = g * .8; z = p.z < 0 ? -.6 : .6; } else if (p.an === AN.hold && x * g < 0) x = -x; }
    const l = hyp(x, z) || 1; x /= l; z /= l;
    const set = this.state === 'set' ? this.sp.type : '';
    if (a === 'shoot') {
      const far = hyp(PL * this.dir[p.team] - this.ball.x, this.ball.z);
      if (set === 'throw' || set === 'kickoff') this.pass(p, x, z, pow, 'pass');
      else if (set === 'goalkick' || p.an === AN.hold || far > 42) this.strike(p, 2, Math.atan2(x, z), () => this.pass(p, x, z, .9, 'lob'), Math.atan2(x, z));
      else {
        const b = this.ball, s = this.dir[p.team], az = I.mag > .25 ? z : null, man = this.U[p.team].help === 2 && az !== null && x * s > .12, aim = man ? clamp(b.z + z / (x * s) * (PL - b.x * s), -11, 11) : undefined; /* يدوي: الكرة تذهب حيث تشير العصا، ولو خارج المرمى */
        this.strike(p, 1, null, () => this.shoot(p, pow, az, undefined, mod, aim), Math.atan2(PL * s - b.x, (aim ?? (az ? Math.sign(az) * 2.6 : 0)) - b.z), 0, mod); if (mod === 'power' && p.wind) p.wind.t += TUNE.shots.power.wind;
      }
    }
    else if (a === 'clear') { if (p.an === AN.hold || set) this.strike(p, 2, null, () => this.pass(p, x, z, .9, 'lob'), Math.atan2(x, z)); else { const s = this.dir[p.team]; if (I.mag < .25) { x = s; z = Math.sign(p.z || 1) * .45; } this.strike(p, this.pressure(p) < CFG.ball.clear.near ? 15 : 2, null, () => this.clear(p, x, z), Math.atan2(x, z)); } }
    else if (a === 'skill') this.skill(p, x, z, mod);
    else if (a === 'through' && this.state === 'play' && this.U[p.team].help !== 2 && p.an !== AN.hold) { const q = this.aimThrough(p, x, z, pow, 14 + pow * 24, mod === 'chip' ? 1 : 0), hi = q && q.spot.k === 2; p.thk = hi ? 1 : 2; if (q) this.thruRun(q.m, q.spot.x, q.spot.z, 1); this.strike(p, hi ? 2 : 0, null, () => this.pass(p, x, z, pow, a, mod), Math.atan2(x, z), 0, a); }
    else if (a === 'pass' || a === 'through' || a === 'lob') this.strike(p, a === 'lob' ? 2 : 0, null, () => this.pass(p, x, z, pow, a, mod), Math.atan2(x, z), (a === 'pass' && !mod || a === 'lob') && !set ? (a === 'lob' ? 16 + pow * 28 : 9 + pow * 24) : 0, a);
  }
  /* اندفاع: قفزة سرعة قصيرة. بالكرة تبتعد عن القدم فيسهل قطعها، وتكلف من اللياقة */
  dash(p) {
    const D = TUNE.dash; if (p.hurt === 2 || p.dashCd > 0 || p.stun > 0 || p.stam < D.min || p.an === AN.slide || p.an === AN.fall || p.an === AN.hold || p.wind) return false; p.dash = D.t; p.dashCd = D.cd; p.puff = Math.max(0, p.puff - CFG.player.puff.dash); p.stam = Math.max(.25, p.stam - D.stam); p.fit = Math.max(.35, p.fit - D.stam * .12);
    const I = this.U[p.team].inp, a = I.mag > .25 ? Math.atan2(I.x, I.z) : p.rot, v = Math.max(p.sp, 3); if (Math.abs(angd(a, p.rot)) < 1.2) { p.vx = Math.sin(a) * v; p.vz = Math.cos(a) * v; } this.on('dash', p); return true;
  }
  userMove(p, h) {
    const x = p.wx * p.ws, z = p.wz * p.ws; p.look = false; this.drive(p, h);
    if (p.hand > 0) { const k = 1 - p.hand / TUNE.hand, X = x + (p.wx * p.ws - x) * k, Z = z + (p.wz * p.ws - z) * k; p.hand -= h; if (this.ball.owner !== p) this.setv(p, X, Z, hyp(X, Z)); }
  }
  drive(p, h) {
    const b = this.ball, I = this.U[p.team].inp, mine = b.owner === p, top = this.top(p), R = TUNE.sprint; p.spr = clamp((p.spr || 0) + ((I.sprint || p.flow > this.t && I.mag > .6) && I.mag > .15 ? h / R.up : -h / R.down), 0, 1); let sp = (R.jog + (top - R.jog) * p.spr * (2 - p.spr)) * (mine ? .94 : 1) * Math.min(1, .35 + I.mag * .75); if (p.dash > 0) sp = top * TUNE.dash.v; const auto = AST(this.U[p.team].help).press;
    if (p.an === AN.hold) { if (p.rel) { p.ws = 0; return; } p.holdT += h; p.ws = 0; if (I.mag > .25) p.rot += clamp(angd(Math.atan2(I.x, I.z), p.rot), -6 * h, 6 * h); if (p.holdT > 5) this.keepThrow(p); return; }
    if (mine) {
      p.keep = 0; if (p.boost > 0) sp = Math.max(sp, top * 1.12); if (I.mag > .15) this.setv(p, I.x, I.z, sp); else if (p.boost > 0 || p.dash > 0) this.setv(p, Math.sin(p.rot), Math.cos(p.rot), sp); else { p.ws = 0; const [o, d] = this.near(p.x, p.z, this.act(1 - p.team)); p.shield = 0; if (o && d < 2.3 && !p.an && !p.wind) { p.shield = .1; this.shield(p, o, d); } } return; /* ترك العصا وخصم قريب: يحمي الكرة بجسمه */
    }
    if (b.owner && b.owner.team !== p.team) {
      const o = b.owner, od = hyp(o.x - p.x, o.z - p.z), idle = I.mag < .15 && !I.press && o.an !== AN.hold; if (o.an === AN.hold && !I.jock && I.mag < .15) { p.ws = 0; return; }
      if (p.tk) { this.setv(p, o.x - p.x, o.z - p.z, top * .8); return; }
      if (I.jock || idle && auto === 1 && od < 9) { this.contain(p, o, I, top); return; }
      if (I.press || idle && auto === 2 && od < 14) { const s = this.dir[p.team], gx = -PL * s, d = hyp(gx - o.x, o.z) || 1, dd = hyp(o.x - p.x, o.z - p.z), k = dd > 3 ? 1.6 : 0; this.setv(p, o.x + o.vx * .3 + (gx - o.x) / d * k + I.x * .6 - p.x, o.z + o.vz * .3 - o.z / d * k + I.z * .6 - p.z, top * (I.sprint || dd > 4 ? 1 : .9)); }
      else if (I.mag > .15) this.setv(p, I.x, I.z, sp); else if (p.dash > 0) this.setv(p, Math.sin(p.rot), Math.cos(p.rot), sp); else p.ws = 0; return;
    }
    { const x = b.x - p.x, z = b.z - p.z; if ((I.mag < .15 || I.x * x + I.z * z > CFG.ball.pass.near.away * hyp(x, z) * I.mag) && this.stepIn(p)) return; }
    const q = this.meet(p), dx = q.x - p.x, dz = q.z - p.z, d = hyp(dx, dz) || 1, tgt = b.target === p; if (b.lastTeam === p.team && !tgt && b.target) { if (I.mag > .15) this.setv(p, I.x, I.z, sp); else p.ws = 0; return; }
    if (this.thru() && b.thR === p && (I.mag < .15 || I.x * dx + I.z * dz > 0)) { p.mp = q; this.chaseThru(p, top); if (I.mag > .15) this.setv(p, p.wx * .85 + I.x * .15, p.wz * .85 + I.z * .15, p.ws); return; }
    if (I.mag < .15) { if (d > .2) this.hunt(p, q, top); else p.ws = 0; return; }
    const N = CFG.ball.pass.near, near = b.y < 1.1 && hyp(b.x - p.x, b.z - p.z) < N.user, dot = (I.x * dx + I.z * dz) / d / (hyp(I.x, I.z) || 1), k = tgt ? (dot > -.5 ? .8 : .3) : dot > (near ? N.away : .3) ? .7 : 0; /* الكرة الحرة القريبة: يذهب إليها ولو كانت العصا في جهة أخرى، إلا إن أبعده اللاعب عمداً */
    this.setv(p, dx / d * k + I.x * (1 - k), dz / d * k + I.z * (1 - k), k > .6 ? Math.max(sp, Math.min(top, d * 3 + 2)) : sp); { const b = this.ball, C = CFG.team.chase, ex = b.x - p.x, ez = b.z - p.z, e = hyp(ex, ez) || 1; if (k > .6 && e < C.mine && b.y < 1 && (I.x * ex + I.z * ez) / e > (near ? N.away : .3)) this.hunt(p, q, top); } /* الكرة عند قدميه ويجري نحوها: يلحقها */
  }
  strike(p, mv, ang, fn, dir = ang ?? p.rot, far = 0, kd = '') {
    let ft = this.state === 'play' ? this.footFor(p, dir) : p.foot; const sty = p.sty = mv === 0 && far ? this.passStyle(p, dir, far, ft) : ''; if (sty === 'out') { ft = p.foot; p.weak = false; } mv = { heel: 3, out: 4, drive: 5, dink: 2 }[sty] ?? mv; if (this.state !== 'play') p.weak = false; else if (mv === 1 || mv === 2) { mv = this.finish(p, dir, mv); if (mv === 11 || mv === 12) { ft = p.foot; p.weak = false; } } const back = sty === 'heel' || mv === 13;
    if (this.state !== 'play' || p.an === AN.hold) { p.side = ft; if (this.state === 'set' && this.sp.taker === p) this.runUp(mv, fn, dir); else if (p.an === AN.hold) this.release(p, mv === 2 || mv === 15 ? 9 : 7, dir, fn); else fn(); return; } if (p.wind) return;
    /* هدف خلفه أو بعيد عن جهته: يحتاج لحظة ليدير جسمه، ثم يضرب */ const T = CFG.ball.pass.turn; /* التحضير: وقت يكفي لترجع الساق ثم تضرب */ let d = [.19, .26, .24, .1, .14, .2, , , , , .14, .22, .2, .1, .2, .18][mv] * (shotMv(mv) || !p.i ? 1 : 1 - (p.pas - CFG.ball.pass.weight.mid) * CFG.ball.pass.weight.swing) /* والماهر رجله أسرع */ + (p.i && !back ? clamp((Math.abs(angd(dir, p.rot)) - T.free) * T.wait, 0, T.max) : 0); this.anim(p, AN.kick, ft); p.mv = mv; /* نوع الضربة، للعرض وحده */ p.kd = { curve: 1, low: 2, power: 3, through: 4 }[kd] || this.passKind(p, mv, dir, far, kd); if (p.roll && this.ball.owner === p) d += clamp((hyp(this.ball.x - p.x, this.ball.z - p.z) - T.near) * T.step, 0, T.stepMax) * (mv === 2 ? 1.5 : 1); /* الكرة أمامه بخطوة: يصل إليها ثم يضرب */ let come = 0; { const G = CFG.player.control, b = this.ball, vx = b.vx - p.vx, vz = b.vz - p.vz, v = hyp(vx, vz); if (p.i && b.owner === p && v > G.wait.v && (b.x - p.x) * vx + (b.z - p.z) * vz < -G.wait.in * v) come = 1; if (come && mv === 0 && !p.kd) p.kd = 5; if (come) d = Math.min(d, shotMv(mv) ? G.wait.shot : G.wait.pass); } /* الكرة قادمة بسرعتها: لمسة واحدة، تذهب القدم إليها مباشرة */ p.at = HIT[mv] - d; p.wind = { t: d, fn, w: 0, c: 0, come }; if (shotMv(mv)) this.lunge(p, dir); if (!back && sty !== 'out' && (ang !== null || Math.abs(angd(dir, p.rot)) > T.free)) { p.face = dir; p.faceT = d + .2; }
  }
  /* أي تمريرة طويلة؟ للعرض: عرضية من الطرف، تغيير الجهة إلى البعيد، منخفضة سريعة */
  passKind(p, mv, dir, far, kd) {
    if (this.state !== 'play' || !p.i) return 0; const s = this.dir[p.team], X = CFG.ball.cross, G = Math.cos(angd(dir, Math.atan2(0, -p.z))); if (mv === 5) return far > CFG.ball.pass.style.low ? 8 : 0; if (mv !== 2 || kd !== 'lob' && kd !== 'cross') return 0;
    return kd === 'cross' || Math.abs(p.z) > X.wide && p.x * s > X.deep && G > .3 ? 7 : far > CFG.ball.pass.style.far ? 6 : 0;
  }
  windUp(p, h) {
    const w = p.wind; if (this.ball.owner !== p || p.stun > 0) { p.wind = null; return; }
    if ((w.t -= h) <= 0) { p.wind = null; p.wound = true; w.fn(); p.wound = false; p.sty = ''; if (p.an === AN.kick && p.mv === 14) p.stun = CFG.ball.shot.style.fall.stun; /* سدد وهو يسقط: يحتاج أن ينهض */ }
  }
  /* بأي شكل يضرب؟ mv 1 تسديدة، 2 مرفوعة. المرمى خلفه: كعب. مختل التوازن: يسددها وهو يسقط. خصم فوقه أمام المرمى: برأس القدم. والكرة على قدمه الضعيفة: بخارج القوية أو رابونا */
  finish(p, dir, mv) {
    const S = CFG.ball.shot.style, rel = Math.abs(angd(dir, p.rot)), s = this.dir[p.team], dg = hyp(PL * s - p.x, p.z), nd = this.pressure(p), r = Math.random(), shot = mv === 1; if (!p.i) return mv;
    if (shot && rel > S.heel.turn && dg < S.heel.far) return 13; if (shot && this.offBal(p) > S.fall.bal && r < S.fall.try) return 14; if (shot && nd < S.toe.near && dg < S.toe.far && r < S.toe.try) return 10;
    if (!p.weak || rel > .8) return mv; if (shot && p.sho > S.out.sho && dg > 7 && r < S.out.try) return 11; return p.dri > S.rabona.dri && p.wf < S.rabona.wf && p.sp < S.rabona.sp && nd > S.rabona.room && Math.random() < S.rabona.try ? 12 : mv;
  }
  /* القدم المناسبة: القوية عادةً. وإن كانت الكرة ستذهب بعيداً عن اتجاه جسمه ضربها بالقدم التي تفتح تلك الجهة، وإن أغلق خصم جهة القوية أبعد الكرة عنه */
  footFor(p, dir) {
    const F = TUNE.foot, rel = angd(dir, p.rot); let f = p.foot; if (Math.abs(rel) > F.turn && Math.abs(rel) < 2.2) f = rel < 0 ? -1 : 1;
    else { const [o, d] = this.near(p.x, p.z, this.act(1 - p.team)); if (o && d < F.near) { const a = angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot); if (Math.abs(a) > .5 && Math.abs(a) < 2.4 && (a < 0 ? 1 : -1) === f) f = -f; } }
    p.weak = f !== p.foot; return f;
  }
});
