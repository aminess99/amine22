/* المباراة: الحالة والوقت وحلقة التحديث. بقية الأنظمة تضيف دوالها عبر extend */
class Match {
  constructor(c) {
    this.cfg = Object.assign({ human: 0, diff: 1, half: 120, forms: ['4-3-3', '4-3-3'], cup: false, shoot: false, assist: 1, on: () => { } }, c);
    this.on = this.cfg.on; this.human = this.cfg.human; this.two = !!this.cfg.two; this.D = DIFF[this.cfg.diff];
    /* لكل فريق متحكم مستقل: الأوامر، واللاعب المختار، ومستوى المساعدة (0 مبتدئ، 1 عادي، 2 محترف). في اللعب الفردي يُستعمل واحد فقط */
    const as = [].concat(this.cfg.assist); this.U = [0, 1].map(t => ({ inp: { x: 0, z: 0, sx: 0, sy: 0, mag: 0, sprint: false, press: false, double: false, jock: false }, buf: null, ctl: null, ctlT: 0, seen: [], asw: [].concat(this.cfg.asw ?? '')[t] || '', help: this.human < 0 ? 1 : as[t] ?? as[0], away: false }));
    this.teams = c.teams; this.score = [0, 0]; this.dir = [1, -1]; this.half = 1; this.t = 0; this.added = 0; this.lost = 0; this.late = []; this.adv = null; /* added: الدقائق المضافة بعد إعلانها، lost: ما ضاع حتى الآن، late: بطاقات مؤجلة، adv: فرصة متاحة الآن */
    this.stats = [0, 1].map(() => ({ shots: 0, on: 0, pass: 0, ok: 0, poss: 0, foul: 0, corner: 0, off: 0, save: 0, yel: 0, red: 0 }));
    this.goals = []; this.pl = [];
    for (let t = 0; t < 2; t++) for (let i = 0; i < 11; i++) this.pl.push(this.makePlayer(t, i, i));
    this.initTactics();
    this.ref = { id: 22, ref: true, x: 0, y: 0, z: 8, vx: 0, vz: 0, rot: 0, ph: 0, sp: 0, an: 0, at: 0, side: 1 };
    this.ball = { x: 0, y: BR, z: 0, vx: 0, vy: 0, vz: 0, wx: 0, wy: 0, wz: 0, knuck: 0, knuck2: 0, owner: null, last: null, lastTeam: 0, kind: '', target: null, kick: 0, flags: null };
    this.po = { s: 'loose', prev: '', since: 0, team: -1, t: 0, at: 9, how: '', by: null, seq: 0, won: null, air: false, free: true, ready: false, gap: 0, near: [null, null], dist: [99, 99] }; this.tm = [0, 1].map(() => ({ L: -30, runT: 1, lost: 9, brain: 0 })); this.has = -1; this.hasT = 0; this.pathAge = 0;
    for (const t of [0, 1]) if (this.hum(t)) this.U[t].ctl = this.pl[t * 11 + 9];
    this.path = []; this.chase = [[null, null], [null, null]]; this.tick = 0; this.state = 'idle'; this.st = 0; this.sp = null; this.first = Math.random() < .5 ? 0 : 1;
    this.excite = 0; this.pens = null;
    if (!this.cfg.lazy) this.begin();
  }
  /* لاعب جديد في الخانة i؛ who رقمه في قائمة الفريق (0-10 أساسيون، 11-17 بدلاء) */
  makePlayer(t, i, who, ln) {
    const T = this.teams[t], f = this.formOf(t)[i], man = rosterOf(T)[who], a = man.ab; ln = ln || lineOf(i, f); const out = T.id === 'club' && man.ln !== ln ? .92 : 1, q = k => a[k] / 100 * out, X = traitsOf(man), x = k => X[k] / 100 * out; /* خارج مركزه يفقد من مستواه */
    return {
      id: t * 11 + i, team: t, i, ln, base: f, who, man, look3: man.look, name: man.name, num: man.num || (who < 11 ? NUMBERS[who] : who + 1),
      x: 0, y: 0, z: 0, vx: 0, vz: 0, rot: 0, ph: rnd(0, 6), sp: 0, an: 0, at: 0, side: 1, foot: who % 4 === 1 ? -1 : 1, weak: false, spr: 0,
      pace: q('pace'), sho: q('sho'), pas: q('pas'), dri: q('dri'), def: q('def'), gk: q('gk'), sta: q('sta'), acc: x('acc'), str: x('str'), bal: x('bal'), agg: x('agg'), pos: x('pos'), rea: x('rea'), com: x('com'), wf: x('wf'), awr: x('awr'), vis: x('vis'), tall: man.look.h - 181, runK: '', win: 0, tripAt: -9, lowT: -1, lowAt: -9, lowHit: -9, puff: 1, stam: 1, fit: 1, cd: 0, stun: 0, think: 0, run: 0, wx: 0, wz: 0, ws: 0, dd: 0, yel: 0, off: false, dive: null, holdT: 0, tried: -1,
      mass: 74 + (man.look.h - 180) * .75 + man.look.build * 7, mv: 0, call: 0, look: false, tx: 0, tz: 0, tv: 1, role: '', mark: null,
    };
  }
  /* هل يتحكم إنسان بهذا الفريق الآن؟ من انقطع اتصاله يلعب عنه الذكاء */
  hum(t) { return !this.U[t].away && (this.two || t === this.human); }
  get mine() { return this.U[this.human < 0 ? 0 : this.human]; }
  get inp() { return this.mine.inp; } get buf() { return this.mine.buf; } set buf(v) { this.mine.buf = v; } get ctl() { return this.mine.ctl; } set ctl(v) { this.mine.ctl = v; } get ctlT() { return this.mine.ctlT; } set ctlT(v) { this.mine.ctlT = v; } get help() { return this.mine.help; } set help(v) { this.mine.help = v; }
  /* تسليم التحكم: اللاعب الجديد يكمل حركته، ثم تأخذ عصاك القيادة خلال ربع ثانية */
  take(t, p) { const u = this.U[t]; if (u.ctl !== p) { p.hand = this.state === 'play' && this.ball.owner !== p ? TUNE.hand : 0; p.look = false; p.spr = clamp((p.sp - TUNE.sprint.jog) / 2.6, 0, 1); } u.ctl = p; u.ctlT = 0; }
  begin() { if (this.cfg.drill) this.startDrill(); else if (this.cfg.solo) this.startSolo(); else if (this.cfg.shoot) this.startShootout(); else this.kickoff(this.first); }
  /* التدريب: لاعب واحد وكرة وملعب، بلا خصوم ولا وقت */
  startSolo() { for (const p of this.pl) if (p !== this.ctl) { p.off = true; p.x = 0; p.z = -60; } this.has = 0; this.place(this.ctl, 8, 0, Math.PI / 2); this.soloBall(); }
  soloBall() { const p = this.ctl; if (Math.abs(p.x) > PL - 4 || Math.abs(p.z) > PW - 3) this.place(p, clamp(p.x, 4 - PL, PL - 12), clamp(p.z, 4 - PW, PW - 4), Math.PI / 2); this.resetBall(p.x + Math.sin(p.rot) * .9, p.z + Math.cos(p.rot) * .9); Object.assign(this.ball, { last: p, lastTeam: 0, inNet: false, kind: 'loose' }); p.cd = 0; this.tick = 0; this.setState('play'); this.on('soloBall'); }
  soloEnd(goal) { if (this.cfg.drill) { this.drillEnd(goal && this.ball.x * this.dir[this.dr.team] > 0 ? 'goal' : 'miss'); return; } this.free(); this.ball.inNet = goal; if (goal) this.score[0]++; this.setState('solo'); this.on('soloEnd', goal); }
  formOf(t) { return FORMATIONS[this.cfg.forms[t]] || FORMATIONS['4-3-3']; }
  /* لاعبو الفريق في الملعب. القائمة محفوظة ولا تُبنى من جديد إلا إذا تغيّر أحد، فلا قمامة في الذاكرة. لا تعدّلها: انسخها أولاً */
  act(t) { const C = this.alive || (this.alive = [[], []]), r = C[t], e = t * 11 + 11; let k = 0, i = t * 11; for (; i < e; i++) if (!this.pl[i].off && r[k++] !== this.pl[i]) break; if (i === e && k === r.length) return r; const n = []; for (i = t * 11; i < e; i++) if (!this.pl[i].off) n.push(this.pl[i]); return C[t] = n; }
  gkOf(t) { return this.pl[t * 11]; }
  /* اللاعبون بلا حارسهم. لا نفترض أن أول القائمة حارس: قد يكون مطروداً. محفوظة مع القائمة الأصلية */
  field(t) { const r = this.act(t), F = this.fields || (this.fields = [{}, {}]); if (F[t].of !== r) F[t] = { of: r, list: r.filter(p => p.i) }; return F[t].list; }
  /* الأشواط: 1 و2 كاملان، و3 و4 وقت إضافي طول كل منهما ثلث الشوط */
  get len() { return this.half > 2 ? this.cfg.half / 3 : this.cfg.half; }
  /* الوقت بدل الضائع بثواني اللعبة */
  get extra() { return this.added * this.cfg.half / 45; }
  get cap() { return [45, 90, 105, 120][this.half - 1]; }
  get min() { return [0, 45, 90, 105][this.half - 1] + this.t / this.len * (this.half > 2 ? 15 : 45); }
  mult(p) { return this.hum(p.team) || this.human < 0 ? 1 : this.D.spd; }
  top(p) { const S = CFG.player.speed; return (S.base + p.pace * S.pace) * (p.hurt ? (p.hurt > 1 ? CFG.rules.injury.limp : CFG.rules.injury.slow) : 1) * this.mult(p) * (1 - S.tired + S.tired * p.stam); }
  place(p, x, z, rot) { p.x = x; p.z = z; p.y = 0; p.vx = p.vz = p.sp = 0; p.an = 0; p.at = 0; p.stun = 0; p.cd = 0; p.dive = null; p.run = 0; p.runTo = null; p.wind = p.rel = null; p.tk = null; p.dash = 0; p.hand = 0; p.face = null; p.mark = null; p.role = ''; p.call = 0; p.look = false; p.tx = p.qx = x; p.tz = p.qz = z; if (rot !== undefined) p.rot = rot; }
  setState(s) { for (const p of this.pl) p.gd = 0; if (s === 'play') { for (const p of this.pl) if (p.an === AN.sad) { p.an = 0; p.at = 0; } } this.state = s; this.st = 0; }
  resetBall(x, z) { this.free(); Object.assign(this.ball, { x, y: BR, z, vx: 0, vy: 0, vz: 0, wx: 0, wy: 0, wz: 0, knuck: 0, kind: '', target: null, flags: null, inNet: false }); this.path = []; }
  step(h) {
    ground(this.cfg.wet);
    this.st += h;
    if (this.state === 'play') {
      this.t += h; const own = this.ball.owner ? this.ball.owner.team : this.ball.lastTeam; this.stats[own].poss += h;
      if (this.t >= this.len && !this.cfg.solo) {
        if (!this.added) { this.added = clamp(Math.round(CFG.rules.lost.base + this.lost), 1, CFG.rules.lost.max); this.on('added', this.added); }
        const e = this.t - this.len - this.extra; if (e >= 0 && (Math.abs(this.ball.x) < 30 || e > this.len * .06)) { this.endHalf(); return; }
      } if (this.adv) { this.advStep(h); if (this.state !== 'play') return; }
      this.think(h); this.play(h); if (this.cfg.drill && this.state === 'play') this.drillStep(h);
    } else if (this.state === 'dead') {
      const L = (this.pend.type === 'throw' ? .9 : this.pend.type === 'freekick' || this.pend.type === 'pen' ? 1.9 : 1.3) + (this.pend.p && (this.pend.card || this.ref.an === AN.card) ? this.pend.p.sent || this.ref.mv ? 2.7 : 1.7 : 0) + (this.pend.slow ? this.pend.card || this.ref.an === AN.card ? 1.3 : .5 : 0) + (this.pend.hurt ? 1.2 : 0); /* slow: نراه يقوم قبل البطاقة وقبل ترتيب الركلة */
      if (this.pend.card && this.st > (this.pend.slow ? 2.2 : .9)) this.showCard(); const go = this.pend.want && this.hurry(h); if (this.state !== 'dead') return;
      stepBall(this.ball, h, { bounce() { }, sub: k => this.net(k) }); if (this.pend.re && this.pend.re.length) this.pend.re = this.pend.re.filter(([q, mv, t]) => { if (this.st < t) return true; if (q !== this.pend.by) this.react(q, mv); return false; }); this.idle(h, go ? this.pend.by : null);
      if (!this.cut && !go && this.st > L - .28) { this.cut = true; this.on('cut'); }
      if (this.st > L + (go ? 1.6 : 0)) { this.pend.want = false; for (const p of this.pl) if (p.sent) { p.off = true; p.sent = false; p.x = 0; p.z = -60; } this.arrange(); }
    } else if (this.state === 'set') this.doSet(h);
    else if (this.state === 'goal') this.party(h);
    else if (this.state === 'solo') { stepBall(this.ball, h, { bounce() { }, sub: k => this.net(k) }); this.userMove(this.ctl, h); this.move(this.ctl, h); if (this.st > 1.5) this.soloBall(); }
    else if (this.state === 'drill') this.drillRest(h);
    else if (this.state === 'pen') this.doPen(h);
    else { stepBall(this.ball, h, { bounce() { }, sub: k => this.net(k) }); this.idle(h); }
    this.refMove(h);
    const s = this.ball, d = PL - Math.abs(s.x); this.excite += ((d < 20 && this.state === 'play' ? 1 - d / 20 : 0) - this.excite) * h * 2;
  }
  endHalf() {
    this.on('whistle', this.half % 2 ? 2 : 3); this.free();
    const draw = this.score[0] === this.score[1];
    if (this.half === 1 || this.half === 3 || this.half === 2 && this.cfg.cup && draw) { this.setState('half'); this.on('half', this.half); }
    else if (this.cfg.cup && draw) { this.setState('end'); this.on('pensNext'); }
    else { this.setState('end'); this.on('end'); }
  }
  secondHalf() { /* يبدأ الشوط التالي أياً كان رقمه */
    this.on('second');    this.half++; this.t = 0; this.added = 0; this.lost = 0; this.adv = null; this.ball.bt = this.ball.reb = -9; this.ball.safe = null; this.shotBy = null; /* الساعة تعود إلى الصفر: كل وقت محفوظ من الشوط السابق يُمحى، وإلا بقي من دُفع في الشوط الأول مختل التوازن فتطير تسديداته */ for (const p of this.pl) { p.tripAt = p.lowAt = p.lowHit = p.jolt = p.tapT = p.leanT = p.pull = p.pullN = p.roleT = p.rushT = -9; }
    const s = this.half % 2 ? 1 : -1; this.dir = [s, -s]; if (this.half === 3) this.first = Math.random() < .5 ? 0 : 1;
    for (const p of this.pl) { p.fit = Math.min(1, p.fit + (this.half === 2 ? .06 : .02)); p.stam = Math.min(p.fit, p.stam + (this.half === 2 ? .3 : .12)); } this.kickoff(this.half % 2 ? this.first : 1 - this.first);
  }
  idle(h, but) { for (const p of this.pl) if (!p.off) { if (p !== but) p.ws = 0; this.move(p, h); } if (this.state === 'dead') this.apart(h); }
  play(h) {
    const b = this.ball; b.t0 = (b.t0 || 0) + h; for (const u of this.U) if (u.buf && (u.buf.t -= h) <= 0) u.buf = null;
    for (const p of this.pl) {
      if (p.off) continue; p.cd -= h; p.stun -= h; p.run -= h; p.skillCd = (p.skillCd || 0) - h; p.boost = (p.boost || 0) - h; p.dash = (p.dash || 0) - h; p.dashCd = (p.dashCd || 0) - h; p.tkCd = (p.tkCd || 0) - h; p.call -= h; if (p.tk) { this.tackleHit(p, h); if (this.state !== 'play') return; } if (p.wind) { this.windUp(p, h); if (this.state !== 'play') return; }
      if (p === this.U[p.team].ctl && this.hum(p.team)) this.userMove(p, h);
      else if (!p.i) this.keeper(p, h);
      else if (b.owner === p) this.aiBall(p, h);
      else this.aiOff(p, h);
      this.move(p, h);
      if (p.an === AN.slide) this.slideHit(p);
    }
    this.bodies(h);
    if (this.state !== 'play') return;
    if (b.owner) this.carry(h); else {
      stepBall(b, h, { bounce: () => { b.bt = this.t; if (Math.abs(b.vy) > 1.5) this.on('bounce', Math.abs(b.vy)); }, sub: k => this.frame() || this.lines(k) });
      if (this.state === 'play') { this.leap(h); this.contact(); }
    }
    this.stance(h);
    this.possession(h);
  }
  refMove(h) { const r = this.ref, b = this.ball; if (r.an) { r.at += h; const sg = r.an === AN.sig; if (r.at > (sg ? SIGLEN[r.mv] : r.mv ? 3.6 : 2.7)) r.an = 0; if (!sg) { r.sp = 0; return; } if (r.mv !== 2) { r.vx *= Math.exp(-6 * h); r.vz *= Math.exp(-6 * h); r.x += r.vx * h; r.z += r.vz * h; r.sp = hyp(r.vx, r.vz); r.rot += clamp(angd(r.aim, r.rot), -7 * h, 7 * h); return; } } /* إتاحة الفرصة: يشير وهو يجري */ const tx = clamp(b.x * .85 - 4, -42, 42), tz = clamp(b.z * .6 + (b.z > 0 ? -9 : 9), -28, 28), dx = tx - r.x, dz = tz - r.z, d = hyp(dx, dz), v = d > 3 ? Math.min(6.5, d * .8) : 0; r.vx += ((d ? dx / d * v : 0) - r.vx) * Math.min(1, h * 5); r.vz += ((d ? dz / d * v : 0) - r.vz) * Math.min(1, h * 5); r.x += r.vx * h; r.z += r.vz * h; r.sp = hyp(r.vx, r.vz); r.ph += r.sp * h * 6.2832 / STRIDE(r.sp); const a = r.sp > .8 ? Math.atan2(r.vx, r.vz) : Math.atan2(b.x - r.x, b.z - r.z); r.rot += clamp(angd(a, r.rot), -7 * h, 7 * h); }
  get winner() { if (this.pens && this.pens.over) return this.pens.win; return this.score[0] === this.score[1] ? -1 : this.score[0] > this.score[1] ? 0 : 1; }
}
/* مركز اللاعب من مكانه في الخطة */
const lineOf = (i, f) => i === 0 ? 'gk' : f[0] < -.5 ? 'df' : f[0] < .4 ? 'mf' : 'fw';
const extend = C => { for (const k of Object.getOwnPropertyNames(C.prototype)) if (k !== 'constructor') Object.defineProperty(Match.prototype, k, Object.getOwnPropertyDescriptor(C.prototype, k)); };
const FORMATIONS = FORMS, NUMBERS = NUMS;
