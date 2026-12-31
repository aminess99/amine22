/* قرار حامل الكرة: يقدّر قيمة كل خيار بالمقياس نفسه (من 0 إلى 1) ويختار الأعلى.
   تسديدة، أو تمريرة إلى كل زميل، أو بينية، أو عرضية، أو تقدم بالكرة، أو حمايتها، أو إبعادها.
   الصفات تغيّر القرار: الهادئ يخطئ التقدير أقل، وصاحب الرؤية يرى تمريرات أبعد، والمراوغ يثق في نفسه، والسريع يهاجم المساحة. */
extend(class {
  aiBall(p, h) {
    if (p.wind) { this.setv(p, Math.sin(p.dd), Math.cos(p.dd), p.sp); return; }
    const T = p.team, s = this.dir[T], foes = this.act(1 - T), dg = hyp(PL * s - p.x, p.z), [no, nd] = this.near(p.x, p.z, foes), top = this.top(p) * .97; p.think -= h; p.hold = (p.hold || 0) + h;
    /* خصم يقترب بسرعة: ينظر الآن ويقرر قبل أن يصل إليه، لا بعد أن يلتصق به */
    const S = CFG.ball.decide.soon; if (p.think > S.react && p.hold > S.settle && nd < S.from && this.t - (p.soonT ?? -9) > S.every && this.closing(p, no, nd) > S.v) { p.think = S.react; p.soonT = this.t; }
    if (p.think <= 0) { const D = this.human < 0 ? DIFF[2] : this.D; p.think = rnd(.16, .32) * D.think * (1.5 - p.rea * .6) * (1 + CFG.player.fatigue.react * (1 - p.stam)); if (this.decide(p, T, s, foes, dg, no, nd, D)) return; }
    if (p.shield > 0) { p.shield -= h; this.shield(p, no, nd); return; }
    this.setv(p, Math.sin(p.dd), Math.cos(p.dd), p.boost > 0 ? top * 1.1 : nd > 2.2 || Math.cos(angd(Math.atan2(no.x - p.x, no.z - p.z), p.dd)) < .1 ? top * (this.plan(T).hold > .4 && nd > 5 && dg > 30 ? .8 : 1) : 6.6);
  }
  /* سرعة اقتراب الخصم منه، م/ث */
  closing(p, o, d) { return -((o.x - p.x) * (o.vx - p.vx) + (o.z - p.z) * (o.vz - p.vz)) / Math.max(d, .3); }
  /* مرّر وتحرّك: يهرب من ظهر مدافعه إلى الجهة الخالية ويطلب الكرة ثانية */
  giveGo(p, m, chance) {
    const s = this.dir[p.team], lx = p.x * s; if (p.ln === 'df' || lx < -10 || lx > 42 || p.stam < .4 || this.order(p) === 'stay' || Math.random() > chance) return; const line = this.offLine(p.team), k = m.z > p.z ? -1 : 1, foes = this.field(1 - p.team), x = Math.min(lx + 13, 48); let z = p.z, bv = -9;
    for (const dz of [-7, -3.5, 0, 3.5, 7]) { const q = clamp(p.z + dz, -30, 30), v = Math.min(8, this.near(x * s, q, foes)[1]) + (Math.sign(dz) === k ? .8 : 0) - Math.abs(q) * .04; if (v > bv) { bv = v; z = q; } }
    p.run = lx > line - 2 ? 1.1 : 1.8; p.runK = 'forward'; p.runTo = [x * s, z]; p.call = 1;
  }
  decide(p, T, s, foes, dg, no, nd, D) {
    const K = this.plan(T), C = CFG.ball.decide, lx = p.x * s, wide = Math.abs(p.z) > 14, press = nd < 1.6 ? 1 : nd < 3 ? .5 : 0, noise = () => (Math.random() + Math.random() - 1) * C.noise * D.think * (1.75 - p.com) * (1 + press), risk = C.risk * (1 - K.mind * .35) * (K.keep ? 1.15 : 1), lose = (x, z) => (this.worth(-x, z) - .08) * risk;
    /* في المرتدة لا يلعب التمريرة الآمنة إلى الخلف: يقدّر التقدم، ويثق أقل بالقصيرة، ويسدد أبكر قبل أن يتنظم الدفاع */
    const rush = K.phase === 'counter' || K.phase === 'chance' && this.hasT < C.rush.time ? K.counter ? 1 : C.rush.other : 0, trust = C.trust.pass * (1 - rush * C.rush.trust);
    let U = -9, act = null; const see = (u, a) => { if (u > U) { U = u; act = a; } };
    /* التسديد */
    const xg = dg < 34 ? this.xg(p) : 0; if (xg > .018) see((.33 + xg * 2.25 + (p.sho - .78) * .25 + (K.phase === 'chance' ? .03 : 0) + (K.final && K.lead < 0 ? .05 : 0) - Math.max(0, dg - C.far) * C.farCost * (1 - rush * C.rush.far)) * C.shot + noise() * .8, 'shot');
    /* العرضية: من الطرف إلى من دخل المنطقة */
    let cross = null; if (wide && lx > 31) { let bv = -9, n = 0; for (const q of this.act(T)) { if (q === p || q.x * s < 36 || Math.abs(q.z) > 13) continue; n++; const o = this.near(q.x, q.z, foes)[1], low = this.passChance(p, q, q.x, q.z, false, foes, nd), v = Math.min(5, o) * .5 + low * 1.8 + (q.call > 0 ? .7 : 0) + q.tall * .03 + rnd(0, .8); if (v > bv) { bv = v; cross = { m: q, t: low > .62 && lx > 40 ? 'pass' : 'lob' }; } } if (cross) see(.475 + Math.min(3, n) * .04 + (K.wings ? .09 : K.keep ? -.06 : 0) + (lx > 40 ? .05 : 0) + noise(), 'cross'); }
    /* التمرير: احتمال النجاح × قيمة المكان الجديد - احتمال القطع × خطر فقدها هناك */
    let crowd = 0; for (const o of foes) if (hyp(o.x - p.x, o.z - p.z) < 13) crowd++; /* كم خصماً في هذه الجهة؟ إن تجمعوا فالجهة الأخرى أفضل */
    const line = this.offLine(T); let best = null, kind = 'pass', bp = -9;
    for (const m of this.act(T)) {
      if (m === p) continue; const d0 = hyp(m.x - p.x, m.z - p.z); if (d0 < 5 || d0 > 30 + p.vis * 18 || m.x * s > line + .1 + (1 - p.vis) * 1.6) continue; const tt = d0 / 14, fx = clamp(m.x + m.vx * tt, 1 - PL, PL - 1), fz = clamp(m.z + m.vz * tt, 1 - PW, PW - 1), open = Math.min(9, this.near(fx, fz, foes)[1]), d = hyp(fx - p.x, fz - p.z);
      const g0 = this.passChance(p, m, fx, fz, false, foes, nd), g = g0 + (1 - g0) * trust, extra = rush * clamp(fx * s - lx, -12, 18) * C.rush.fwd + (m.call > 0 ? .02 : 0) + (m === p.gave && fx * s > lx + 3 ? .02 : 0) + (K.wings && Math.abs(fz) > 19 && fx * s > lx - 8 ? .03 : 0) + Math.min(.05, open * .007) + clamp(fx * s - lx, -14, 22) * (K.fwd - .06) * .06 - (m.i ? 0 : .07), W = this.worth(fx * s, fz);
      let v = g * (W + extra) - (1 - g) * lose(fx * s, fz), k = 'pass';
      if (d > 17) { const q = this.passChance(p, m, fx, fz, true, foes, nd) * C.trust.lob, u = q * (W + extra - .015 + K.long * .06 + (crowd > 3 && open > 6 && (fz - p.z) * Math.sign(p.z || 1) < -22 ? C.swap : 0)) - (1 - q) * lose(fx * s, fz) * .75; if (u > v) { v = u; k = 'lob'; } }
      if (m.run > 0 && m.runTo && m.runK !== 'back' && m.i) { const rx = m.runTo[0] - p.x, rz = m.runTo[1] - p.z, rl = hyp(rx, rz) || 1, S = this.throughSpot(p, m, rx / rl, rz / rl, rl, 0); if (S) { const x = S.x, z = S.z, q = 1 / (1 + Math.exp(-(Math.min(S.margin, S.lane) + .05) / .2)) * C.trust.through * (m.runK === 'decoy' ? .8 : 1), u = q * (this.worth(x * s, z) + .06 + (K.counter && K.phase === 'counter' ? .05 : 0) + (p.vis - .78) * .2) - (1 - q) * lose(x * s, z) * .8 + (p.cue === m ? CFG.ball.thru.cueWorth : 0); if (u > v) { v = u; k = 'through'; } } }
      else if (m.ln !== 'df' && fx * s > lx + 5 && lx > -8 && line < 42 && g > .55 && this.near(clamp(m.x + 9 * s, -50, 50), m.z, this.field(1 - T))[1] > 6) { v += .018; k = 'through'; }
      v += noise(); if (v > bp) { bp = v; best = m; kind = k; }
    }
    /* لا يستعجل: من استلم بلا ضغط ينظر لحظة. والاستحواذ يمرر أسرع */
    const SN = C.soon, soon = clamp((SN.from - nd) / (SN.from - SN.to), 0, 1) * clamp(this.closing(p, no, nd) / SN.full, 0, 1); if (best) see(bp - (press ? 0 : Math.max(0, SN.wait - p.hold * .05) * (K.keep ? .4 : 1)) + Math.max(press > .5 ? C.early : 0, soon * SN.gain * (p.dri > .85 ? .6 : 1)) + Math.min(SN.most, Math.max(0, p.hold - SN.hold) * SN.late) + CFG.player.puff.ai * this.gasp(p), 'pass');
    /* التقدم بالكرة: أفضل اتجاه من تسعة، وفرصة أن يحافظ عليها */
    let ba = 0, bs = -99, fo = 9; const g = Math.atan2((PL - 3) * s - p.x, (dg < 30 ? 0 : p.z * .7) - p.z), back = this.field(1 - T);
    for (let k = -4; k <= 4; k++) { const a = g + k * .42, x = p.x + Math.sin(a) * 5, z = p.z + Math.cos(a) * 5, f = Math.min(6, this.near(x, z, foes)[1]); let v = Math.cos(k * .42) * 3.4 + f * .55 + Math.min(6, this.near(p.x + Math.sin(a) * 10, p.z + Math.cos(a) * 10, back)[1]) * .22; if (Math.abs(z) > PW - 1.5 || Math.abs(x) > PL - 1) v -= 6; v -= Math.abs(angd(a, p.rot)) * .25; if (v > bs) { bs = v; ba = a; fo = f; } }
    const e = this.edge(no, p), keep = clamp(.985 - Math.max(0, 3.2 - nd) * C.keep * Math.exp(e * 1.4) - Math.max(0, 3 - fo) * .05, .35, .985), nx = lx + Math.sin(ba) * s * 5.5, nz = p.z + Math.cos(ba) * 5.5;
    see(keep * (this.worth(nx, nz) + (p.dri - .78) * .12 * (nd < 4 ? 1 : .4) + (fo > 5 ? (p.pace - .75) * .1 : 0)) - (1 - keep) * lose(lx, p.z) + (K.hold > .4 && lx < 20 ? -.02 : 0) + (K.phase === 'counter' ? (K.fwd - .1) * .35 : 0), 'run');
    /* حماية الكرة: الخصم خلفه أو بجانبه ولا خيار أفضل. وعند التقدم في آخر الدقائق يحتفظ بها قرب الراية */
    const behind = Math.cos(angd(Math.atan2(no.x - p.x, no.z - p.z), g)) < .35; if (nd < 2.4 && behind) see(.955 * this.worth(lx, p.z) - .05 * lose(lx, p.z) + (p.str + p.bal - 1.5) * .05 - Math.min(.06, p.hold * .02) + (K.final && K.lead > 0 ? .05 : 0), 'shield');
    /* الإبعاد تحت الضغط قرب المرمى */
    if (lx < -30 && nd < 2.2) see(.1 + (1 - p.com) * .12 + (lx < -42 ? .05 : 0) + (K.lead > 0 && K.final ? .04 : 0), 'clear');
    p.dd = ba; p.act = act; p.util = U;
    if (act === 'shot') { const q = this.shotPlan(p); p.hold = 0; this.strike(p, 1, Math.atan2(PL * s - p.x, q.az * 3.3 - p.z), () => this.shoot(p, q.pow, q.az, undefined, q.mod), undefined, 0, q.mod); if (q.mod === 'power' && p.wind) p.wind.t += TUNE.shots.power.wind; return true; }
    if (act === 'cross') { const { m, t } = cross; p.hold = 0; this.strike(p, t === 'lob' ? 2 : 0, Math.atan2(m.x - p.x, m.z - p.z), () => this.passTo(p, m, 'lob', undefined, undefined, undefined, false, t === 'pass' ? 'low' : ''), undefined, 0, t === 'lob' ? 'cross' : ''); return true; }
    if (act === 'pass') {
      const m = best, k = kind, ax = k === 'through' ? (m.runTo && m.run > 0 ? m.runTo[0] : m.x + 9 * s) - p.x : m.x - p.x, az = k === 'through' ? (m.runTo && m.run > 0 ? m.runTo[1] : m.z) - p.z : m.z - p.z, l = hyp(ax, az) || 1; p.hold = 0; const Q = CFG.ball.thru; if (k === 'through' && !(m.run > 0) && p.cue !== m) { /* لم ينطلق بعد: يناديه بعينه، ينطلق، ثم تخرج الكرة */ p.cue = m; this.thruRun(m, m.x + 9 * s, m.z, 1.8); p.think = rnd(Q.cue[0], Q.cue[1]); return false; } p.cue = null; const S = k === 'through' ? this.throughSpot(p, m, ax / l, az / l, l, 0) : null, hi = S && S.k === 2 ? 1 : 0; if (S) this.thruRun(m, S.x, S.z, 1);
      this.strike(p, k === 'lob' || hi ? 2 : 0, Math.atan2(ax, az), () => {
        const q = k === 'through' ? this.throughSpot(p, m, ax / l, az / l, l, hi ? 1 : 2) : null; this.passTo(p, m, k, ax / l, az / l, undefined, false, '', q && q.margin > -.35 ? q : null); m.gave = p;
        this.giveGo(p, m, C.giveGo);
      }, undefined, k === 'pass' || k === 'lob' ? l : 0, k); return true;
    }
    if (act === 'clear') { const q = Math.abs(p.z) > 9 ? Math.sign(p.z) * rnd(.1, .8) : rnd(-.7, .7); p.hold = 0; this.strike(p, nd < CFG.ball.clear.near ? 15 : 2, Math.atan2(s, q), () => this.clear(p, s, q)); return true; }
    if (act === 'shield') { p.shield = rnd(.3, .55); return false; } p.shield = 0;
    /* واحد ضد واحد: المراوغ يستعمل مهارته إن كان المدافع أمامه وعلى مسافة مناسبة */
    if (nd < 3 && nd > 1 && !behind && Math.random() < (.1 + Math.max(0, p.dri - .72) * 1.5) * (lx > -15 ? 1 : .25) * (K.phase === 'chance' || wide ? 1.3 : 1)) this.skill(p, Math.sin(ba), Math.cos(ba)); return false;
  }
});
