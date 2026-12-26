/* محرك المباراة: لا يعتمد على الرسم، ويمكن تشغيله في Node للاختبار.
   x على طول الملعب، z على عرضه، y للأعلى. الوحدة متر وثانية. */
const PL = 52.5, PW = 34, GW = 3.66, GH = 2.44, BR = .11, GRAV = 9.8, ROLL = 4;
const clamp = (v, a, b) => v < a ? a : v > b ? b : v;
const hyp = Math.hypot;
const rnd = (a, b) => a + Math.random() * (b - a);
const gauss = () => (Math.random() + Math.random() + Math.random() - 1.5) * 1.15;
const angd = (a, b) => { let d = (a - b) % (Math.PI * 2); if (d > Math.PI) d -= Math.PI * 2; if (d < -Math.PI) d += Math.PI * 2; return d; };
const AN = { run: 0, kick: 1, slide: 2, dive: 3, head: 4, party: 5, throwin: 6, hold: 7, poke: 8, fall: 9, spin: 10, sad: 11 };
const ANLEN = [0, .5, .95, 1.25, .7, 99, 99, 99, .4, 1.1, .5, 99];
const DIFF = [
  { n: 'سهل', spd: .9, react: .42, tack: .45, think: 1.7, err: 1.7, press: 3.2 },
  { n: 'عادي', spd: .96, react: .33, tack: .72, think: 1.25, err: 1.25, press: 2 },
  { n: 'صعب', spd: 1, react: .25, tack: 1, think: 1, err: 1, press: 1.2 },
  { n: 'أسطوري', spd: 1.035, react: .17, tack: 1.25, think: .75, err: .8, press: .8 },
];

function stepBall(b, h, hooks) {
  const n = Math.max(1, Math.ceil(hyp(b.vx, b.vy, b.vz) * h / .12)), k = h / n;
  for (let i = 0; i < n; i++) {
    const air = b.y > BR + .005 || b.vy > 0;
    if (air) b.vy -= GRAV * k;
    const sp = hyp(b.vx, b.vz);
    if (b.curl && sp > 3) { const c = b.curl * k / sp, vx = b.vx; b.vx += -b.vz * c; b.vz += vx * c; b.curl *= 1 - .5 * k; }
    b.x += b.vx * k; b.y += b.vy * k; b.z += b.vz * k;
    if (b.y <= BR) {
      b.y = BR;
      if (b.vy < -1.2) { b.vy *= -.52; b.vx *= .84; b.vz *= .84; if (hooks) hooks.bounce(); }
      else {
        b.vy = 0; const s = hyp(b.vx, b.vz), d = Math.max(0, s - ROLL * k);
        if (s > 0) { b.vx *= d / s; b.vz *= d / s; }
      }
    }
    if (hooks && hooks.sub(k)) return;
  }
}

class Match {
  constructor(c) {
    this.cfg = Object.assign({ human: 0, diff: 1, half: 120, forms: ['4-3-3', '4-3-3'], cup: false, shoot: false, on: () => { } }, c);
    this.on = this.cfg.on; this.human = this.cfg.human; this.D = DIFF[this.cfg.diff];
    this.teams = c.teams; this.score = [0, 0]; this.dir = [1, -1]; this.half = 1; this.t = 0; this.added = 0;
    this.stats = [0, 1].map(() => ({ shots: 0, on: 0, pass: 0, ok: 0, poss: 0, foul: 0, corner: 0, off: 0, save: 0, yel: 0, red: 0 }));
    this.goals = []; this.pl = [];
    for (let t = 0; t < 2; t++) for (let i = 0; i < 11; i++) {
      const T = this.teams[t], f = this.formOf(t)[i], ln = i === 0 ? 'gk' : f[0] < -.5 ? 'df' : f[0] < .4 ? 'mf' : 'fw';
      const v = () => rnd(-4, 4), q = x => clamp((x + v()) / 100, .55, .99);
      this.pl.push({
        id: t * 11 + i, team: t, i, ln, base: f, name: T.names ? T.names[i] : '' + i, num: NUMBERS[i],
        x: 0, y: 0, z: 0, vx: 0, vz: 0, rot: 0, ph: rnd(0, 6), sp: 0, an: 0, at: 0, side: 1,
        pace: q(ln === 'fw' ? T.att + 3 : ln === 'mf' ? T.mid : T.def - 2), sho: q(ln === 'fw' ? T.att + 2 : ln === 'mf' ? T.att - 5 : T.att - 18),
        pas: q(ln === 'mf' ? T.mid + 3 : T.mid - 4), dri: q(ln === 'df' ? T.mid - 9 : T.att), def: q(ln === 'df' ? T.def + 3 : ln === 'mf' ? T.def - 5 : T.def - 20), gk: q(T.def),
        stam: 1, cd: 0, stun: 0, think: 0, run: 0, wx: 0, wz: 0, ws: 0, dd: 0, yel: 0, off: false, dive: null, holdT: 0, tried: -1,
      });
    }
    this.ref = { id: 22, ref: true, x: 0, y: 0, z: 8, vx: 0, vz: 0, rot: 0, ph: 0, sp: 0, an: 0, at: 0, side: 1 };
    this.ball = { x: 0, y: BR, z: 0, vx: 0, vy: 0, vz: 0, curl: 0, owner: null, last: null, lastTeam: 0, kind: '', target: null, kick: 0, flags: null };
    this.inp = { x: 0, z: 0, sx: 0, sy: 0, mag: 0, sprint: false, press: false, double: false };
    this.buf = null; this.ctl = this.human < 0 ? null : this.pl[this.human * 11 + 9]; this.ctlT = 0;
    this.path = []; this.tick = 0; this.state = 'idle'; this.st = 0; this.sp = null; this.first = Math.random() < .5 ? 0 : 1;
    this.excite = 0; this.pens = null;
    if (!this.cfg.lazy) this.begin();
  }
  begin() { if (this.cfg.shoot) this.startShootout(); else this.kickoff(this.first); }
  formOf(t) { return FORMATIONS[this.cfg.forms[t]] || FORMATIONS['4-3-3']; }
  act(t) { const r = []; for (let i = t * 11; i < t * 11 + 11; i++) if (!this.pl[i].off) r.push(this.pl[i]); return r; }
  gkOf(t) { return this.pl[t * 11]; }
  get min() { return (this.half - 1) * 45 + this.t / this.cfg.half * 45; }
  mult(p) { return p.team === this.human || this.human < 0 ? 1 : this.D.spd; }
  top(p) { return (6.9 + p.pace * 1.5) * this.mult(p) * (.88 + .12 * p.stam); }
  anim(p, a, side) { p.an = a; p.at = 0; if (side) p.side = side; }
  near(x, z, list, skip) { let b = null, bd = 1e9; for (const p of list) { if (p === skip) continue; const d = hyp(p.x - x, p.z - z); if (d < bd) { bd = d; b = p; } } return [b, bd]; }

  /* ---------- أماكن اللاعبين ---------- */
  anchor(p, attacking) {
    const s = this.dir[p.team], b = this.ball, bl = b.x * s, [bx, bz] = p.base;
    let lx, z;
    if (attacking) { lx = bx * 27 + bl * .62 + 9; z = bz * 28 + b.z * .12; if (p.ln === 'df') lx = Math.min(lx, 14); }
    else { lx = bx * 23 + bl * .58 - 9; z = bz * 21 + b.z * .36; if (p.ln === 'fw') lx = Math.max(lx, bl - 14); }
    return [clamp(lx, -47, 46) * s, clamp(z, -32, 32)];
  }
  offLine(t) { /* خط التسلل للفريق المهاجم t بإحداثياته المحلية */
    const s = this.dir[t], xs = this.act(1 - t).map(p => p.x * s).sort((a, b) => b - a);
    return Math.max(xs[1] ?? 0, this.ball.x * s, 0);
  }
  place(p, x, z, rot) { p.x = x; p.z = z; p.y = 0; p.vx = p.vz = p.sp = 0; p.an = 0; p.at = 0; p.stun = 0; p.cd = 0; p.dive = null; p.run = 0; if (rot !== undefined) p.rot = rot; }

  /* ---------- الحالات ---------- */
  setState(s) { this.state = s; this.st = 0; }
  resetBall(x, z) { Object.assign(this.ball, { x, y: BR, z, vx: 0, vy: 0, vz: 0, curl: 0, owner: null, kind: '', target: null, flags: null }); this.path = []; }
  kickoff(team) {
    this.resetBall(0, 0);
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
    this.sp = { type, team, taker, wait: type === 'kickoff' ? .9 : rnd(1.1, 1.9), aim: this.dir[team] > 0 ? Math.PI / 2 : -Math.PI / 2 };
    this.ball.lastTeam = team; this.setState('set'); this.buf = null;
    if (team === this.human) this.ctl = taker; else if (this.human >= 0) this.ctl = this.near(this.ball.x, this.ball.z, this.act(this.human).slice(1))[0];
    this.on('set', this.sp);
  }
  dead(type, team, x, z, info) {
    if (this.state !== 'play') return;
    this.pend = { type, team, x, z }; this.setState('dead'); this.ball.owner = null; this.ball.target = null; this.cut = false;
    this.on('dead', { type, team, info });
  }
  arrange() {
    const { type, team, x, z } = this.pend, s = this.dir[team], o = 1 - team;
    this.resetBall(x, z);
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
        wall.forEach((p, k) => { const w = (k - (wall.length - 1) / 2) * .62; this.place(p, x + c * 9.2 - n * w, z + n * 9.2 + c * w); p.wall = true; });
      }
    }
    const R = type === 'throw' ? 3 : 9.2;
    for (const p of foes) if (!p.wall && type !== 'corner') { const d = hyp(p.x - x, p.z - z) || 1; if (d < R) { p.x = x - s * -R * .9; p.z = clamp(z + (p.z - z) / d * R, -33, 33); } }
    for (const p of this.pl) { p.wall = false; if (!p.off) p.rot = Math.atan2(x - p.x, z - p.z); }
    this.beginSet(type, team, taker);
    this.sp.aim = Math.atan2(PL * s - x, -z);
  }

  /* ---------- الركلات ---------- */
  kick(p, vx, vy, vz, kind, target) {
    const b = this.ball; b.owner = null; b.vx = vx; b.vy = vy; b.vz = vz; b.curl = 0; b.kind = kind; b.target = target || null;
    b.last = p; b.lastTeam = p.team; b.kick++; b.t0 = 0; p.cd = .45; p.holdT = 0; b.shotOn = false;
    if (kind !== 'head') this.anim(p, this.sp && this.sp.type === 'throw' && this.state === 'set' ? AN.throwin : AN.kick);
    if (p.an === AN.throwin) p.at = 98.6;
    p.rot = Math.atan2(vx, vz);
    const s = this.dir[p.team], line = this.offLine(p.team), free = this.state === 'set' && this.sp && ['throw', 'corner', 'goalkick'].includes(this.sp.type);
    b.flags = free ? null : new Set(this.act(p.team).filter(q => q !== p && q.x * s > line + .25).map(q => q.id));
    if (kind === 'pass' || kind === 'lob') { this.stats[p.team].pass++; b.passBy = p; } else b.passBy = null;
    if (this.state === 'set') { this.setState('play'); this.on('restart', this.sp.type); this.sp = null; }
    if (p.team === this.human && target && target.i) { this.ctl = target; this.ctlT = 0; }
    this.path = this.predict(); this.on('kick', { p, kind, pow: hyp(vx, vz) });
  }
  pressure(p) { return this.near(p.x, p.z, this.act(1 - p.team))[1]; }
  pickTarget(p, ax, az, ideal, through, cone = 1.05) {
    const s = this.dir[p.team], line = this.offLine(p.team); const foes = this.act(1 - p.team).slice(1); let best = null, bs = 1e9; const a0 = Math.atan2(ax, az);
    for (const m of this.act(p.team)) {
      if (m === p) continue; const dx = m.x - p.x, dz = m.z - p.z, d = hyp(dx, dz); if (d < 3 || d > 48) continue;
      const a = Math.abs(angd(Math.atan2(dx, dz), a0)); if (a > cone) continue;
      let v = a * 20 + Math.abs(d - ideal) * .38; if (!m.i) v += 14; if (m.x * s > line + .4) v += 6; if (through) v -= m.base[0] * 6; if (this.lane(p.x, p.z, m.x, m.z, foes) < .5) v += 5;
      if (v < bs) { bs = v; best = m; }
    }
    return best || (cone < 1.5 ? this.pickTarget(p, ax, az, ideal, through, 1.75) : null);
  }
  pass(p, ax, az, pow, type) { /* type: pass | through | lob */
    const s = this.dir[p.team], ideal = type === 'lob' ? 16 + pow * 28 : 9 + pow * 24, m = this.pickTarget(p, ax, az, ideal, type === 'through');
    this.passTo(p, m, type, ax, az, ideal);
  }
  passTo(p, m, type, ax, az, ideal) {
    const s = this.dir[p.team], b = this.ball; let tx, tz;
    const thr = this.state === 'set' && this.sp.type === 'throw';
    if (m) {
      const d0 = hyp(m.x - b.x, m.z - b.z), t = clamp(d0 / 13, .3, 2.2);
      tx = m.x + m.vx * t * .75; tz = m.z + m.vz * t * .75;
      if (type === 'through') { const g = clamp(d0 * .32, 5, 10); tx += s * g + (ax || 0) * 2; tz += (az || 0) * 3; m.run = 2; m.runTo = [tx, tz]; }
      tx = clamp(tx, -PL + 1, PL - 1); tz = clamp(tz, -PW + .8, PW - .8);
    } else { tx = p.x + ax * ideal; tz = p.z + az * ideal; }
    let dx = tx - b.x, dz = tz - b.z, d = hyp(dx, dz) || 1;
    const e = gauss() * (1.12 - p.pas) * (type === 'lob' ? .22 : .16) * (this.pressure(p) < 1.6 ? 1.6 : 1) * (p.team === this.human ? .8 : 1), c = Math.cos(e), n = Math.sin(e);
    [dx, dz] = [(dx * c - dz * n) / d, (dx * n + dz * c) / d];
    if (thr) { d = Math.min(d, 24); b.y = 2; const t = clamp(d / 13, .5, 1.5), v = d / t; this.kick(p, dx * v, (GRAV * t * t / 2 - 1.2) / t, dz * v, 'lob', m); return; }
    if (type === 'lob') { d = clamp(d, 8, 55); const t = clamp(d / 17.5, .85, 2.5), v = d / t; this.kick(p, dx * v, GRAV * t / 2 + .3, dz * v, 'lob', m); return; }
    const v = Math.min(24, Math.sqrt((type === 'through' ? 16 : p.team === this.human ? 100 : 60) + 2 * ROLL * d)); this.kick(p, dx * v, 0, dz * v, 'pass', m);
  }
  shoot(p, pow, az, kind) {
    const s = this.dir[p.team], b = this.ball, gx = PL * s, d = hyp(gx - b.x, b.z), gk = this.gkOf(1 - p.team), human = p.team === this.human;
    let z = az !== null && Math.abs(az) > .2 ? az * 3.35 : (gk.z > (b.z * .1) ? -1 : 1) * 2.7;
    let y = .25 + Math.pow(pow, 1.5) * 2.05;
    const e = (.65 + d * .085) * (1.5 - p.sho) * (this.pressure(p) < 1.4 ? 1.45 : 1) * (pow > .9 ? 1.8 : 1) * (human || this.human < 0 ? .95 : this.D.err);
    z += gauss() * e; y = Math.max(.12, y + gauss() * e * .55 + (pow > .92 ? rnd(0, 1.4) : 0));
    const v = (kind === 'head' ? 13 + 5 * pow : 18 + 14.5 * pow), t = d / v, dx = (gx - b.x) / d;
    const curl = kind === 'head' ? 0 : clamp(b.z / 14 + gauss() * .4, -1, 1) * (d > 13 ? 5.5 : 2) * s;
    /* تعويض التقوس حتى تنتهي الكرة عند الهدف */
    const cz = -curl * dx * t / 2, vz = (z - b.z) / t + cz;
    this.stats[p.team].shots++;
    if (y < .3 && b.y < .3) this.kick(p, (gx - b.x) / t, .4, vz, kind || 'shot');
    else this.kick(p, (gx - b.x) / t, (y - b.y + GRAV * t * t / 2) / t, vz, kind || 'shot');
    b.curl = curl; b.isShot = b.kick; this.path = this.predict();
    const on = this.path.find(q => q.x * s >= PL); b.shotOn = !!on && Math.abs(on.z) < GW && on.y < GH; if (b.shotOn) this.stats[p.team].on++;
    const D = this.human >= 0 && gk.team !== this.human ? this.D.react : .25; gk.react = D + rnd(0, .1) - (gk.gk - .8) * .25; gk.reactKick = b.kick;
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

  /* ---------- أوامر اللاعب البشري ---------- */
  cmd(a, pow = .4) {
    if (this.human < 0) return;
    if (this.state === 'pen') { this.penCmd(a, pow); return; }
    const p = this.ctl, b = this.ball; if (!p) return;
    const mine = b.owner === p && this.state === 'play' || this.state === 'set' && this.sp.taker === p;
    if (mine) { this.exec(p, a, pow); return; }
    if (this.state !== 'play') return;
    if (a === 'switch') { this.switchCtl(true); return; }
    if (a === 'slide' && !b.owner?.i && b.owner) return;
    if (a === 'slide') { if (b.lastTeam !== this.human || b.owner && b.owner.team !== this.human) this.slide(p); return; }
    if (['pass', 'through', 'lob', 'shoot'].includes(a)) this.buf = { a, pow, t: .9 };
  }
  exec(p, a, pow) {
    let { x, z, mag } = this.inp; if (mag < .25) { x = Math.sin(this.state === 'set' ? this.sp.aim : p.rot); z = Math.cos(this.state === 'set' ? this.sp.aim : p.rot); }
    const l = hyp(x, z) || 1; x /= l; z /= l;
    const set = this.state === 'set' ? this.sp.type : '';
    if (a === 'shoot') {
      const far = hyp(PL * this.dir[p.team] - this.ball.x, this.ball.z);
      if (set === 'throw' || set === 'kickoff') this.pass(p, x, z, pow, 'pass');
      else if (set === 'goalkick' || p.an === AN.hold || far > 42) this.pass(p, x, z, .9, 'lob');
      else this.shoot(p, pow, this.inp.mag > .25 ? z : null);
    }
    else if (a === 'skill') this.skill(p);
    else if (a === 'pass' || a === 'through' || a === 'lob') this.pass(p, x, z, pow, a);
  }
  skill(p) {
    if (p.skillCd > 0 || p.an === AN.hold) return; p.skillCd = 2.2; this.anim(p, AN.spin, Math.random() < .5 ? 1 : -1);
    const [o, d] = this.near(p.x, p.z, this.act(1 - p.team).slice(1));
    p.boost = .55; if (o && d < 2.6 && Math.random() < .45 + (p.dri - o.def) * 1.5) { o.stun = .75; this.anim(o, AN.poke); } this.on('skill');
  }
  switchCtl(manual) {
    if (this.human < 0) return; const b = this.ball, s = this.dir[this.human]; let best = null, bv = 1e9;
    for (const p of this.act(this.human)) { if (!p.i || p === this.ctl && manual) continue; let v = this.path.length && !b.owner ? this.meet(p).t * 7 : hyp(p.x - b.x, p.z - b.z); if (b.owner && p.x * s > b.x * s + 1) v += 5; if (v < bv) { bv = v; best = p; } }
    if (best) { this.ctl = best; this.ctlT = 0; }
  }
  slide(p) {
    if (p.stun > 0 || p.an === AN.slide) return; const b = this.ball; let a = p.rot; if (hyp(b.x - p.x, b.z - p.z) < 5) a = Math.atan2(b.x + b.vx * .15 - p.x, b.z + b.vz * .15 - p.z);
    this.anim(p, AN.slide); p.rot = a; p.vx = Math.sin(a) * 9.2; p.vz = Math.cos(a) * 9.2; p.slid = false; this.on('slide');
  }
  foul(p, v) {
    const o = v.team, s = this.dir[o]; this.stats[p.team].foul++; this.anim(v, AN.fall); v.stun = 1.1;
    const behind = Math.abs(angd(p.rot, v.rot)) < .9; let card = null;
    if (Math.random() < (behind ? .6 : .22)) { p.yel++; card = 'yel'; this.stats[p.team].yel++; if (p.yel > 1) { card = 'red'; this.stats[p.team].red++; } }
    const pen = v.x * s > 36 && Math.abs(v.z) < 20.15;
    this.dead(pen ? 'pen' : 'freekick', o, clamp(v.x, -51, 51), clamp(v.z, -33, 33), { foul: true, card, p });
    if (card === 'red' && this.act(p.team).length > 7) p.sent = true;
  }

  /* ---------- التحديث ---------- */
  step(h) {
    this.st += h;
    if (this.state === 'play') {
      this.t += h; const own = this.ball.owner ? this.ball.owner.team : this.ball.lastTeam; this.stats[own].poss += h;
      if (this.t >= this.cfg.half) { const bx = Math.abs(this.ball.x); if (bx < 30 || this.t > this.cfg.half * 1.07) { this.endHalf(); return; } }
      this.think(h); this.play(h);
    } else if (this.state === 'dead') {
      const L = this.pend.type === 'throw' ? .9 : this.pend.type === 'freekick' || this.pend.type === 'pen' ? 1.9 : 1.3;
      stepBall(this.ball, h, { bounce() { }, sub: () => this.net() }); this.idle(h);
      if (!this.cut && this.st > L - .28) { this.cut = true; this.on('cut'); }
      if (this.st > L) { for (const p of this.pl) if (p.sent) { p.off = true; p.sent = false; p.x = 0; p.z = -60; } this.arrange(); }
    } else if (this.state === 'set') this.doSet(h);
    else if (this.state === 'goal') this.party(h);
    else if (this.state === 'pen') this.doPen(h);
    else { stepBall(this.ball, h, { bounce() { }, sub: () => this.net() }); this.idle(h); }
    this.refMove(h);
    const s = this.ball, d = PL - Math.abs(s.x); this.excite += ((d < 20 && this.state === 'play' ? 1 - d / 20 : 0) - this.excite) * h * 2;
  }
  endHalf() {
    this.on('whistle', this.half === 1 ? 2 : 3); this.ball.owner = null;
    if (this.half === 1) { this.setState('half'); this.on('half'); }
    else if (this.cfg.cup && this.score[0] === this.score[1]) { this.setState('end'); this.on('pensNext'); }
    else { this.setState('end'); this.on('end'); }
  }
  secondHalf() { this.half = 2; this.t = 0; this.dir = [-1, 1]; for (const p of this.pl) p.stam = Math.min(1, p.stam + .3); this.kickoff(1 - this.first); }
  idle(h) { for (const p of this.pl) if (!p.off) { p.ws = 0; this.move(p, h); } }

  think(h) {
    const b = this.ball; this.tick -= h; if (this.tick > 0) return; this.tick = .1;
    if (!b.owner) this.path = this.predict();
    this.chase = [0, 1].map(t => {
      let best = null, bt = 1e9, sec = null, s2 = 1e9;
      for (const p of this.act(t)) {
        if (p.stun > 0 || !p.i && (b.owner || !this.inBox(b, t))) continue; let v;
        if (b.owner) { const s = this.dir[t]; v = hyp(p.x - b.x, p.z - b.z) / 7 + (p.x * s > b.x * s + .5 ? .5 : 0); } else { p.mp = this.meet(p); v = p.mp.t; if (b.target === p) v -= 1.5; }
        if (v < bt) { s2 = bt; sec = best; bt = v; best = p; } else if (v < s2) { s2 = v; sec = p; }
      } return [best, sec];
    });
    for (const t of [0, 1]) if (b.owner && b.owner.team === t) for (const p of this.act(t)) if (p.i && p.run <= 0 && p !== b.owner && Math.random() < (p.ln === 'fw' ? .045 : p.ln === 'mf' ? .018 : .003)) { p.run = rnd(1.2, 2.4); p.runTo = null; }
    if (this.human >= 0) {
      this.ctlT += .1;
      if (b.owner && b.owner.team === this.human) { if (this.ctl !== b.owner) { this.ctl = b.owner; this.ctlT = 0; } }
      else if (!this.ctl || this.ctl.off || !this.ctl.i || this.ctlT > 1.1 && b.target !== this.ctl) {
        const c = this.ctl, n = this.chase[this.human][0]; if (n && n.i && n !== c && (!c || c.off || !c.i || hyp(c.x - b.x, c.z - b.z) > hyp(n.x - b.x, n.z - b.z) + (b.owner ? 7 : 2.5))) { this.ctl = n; this.ctlT = 0; }
      }
    }
  }
  inBox(o, t) { return o.x * this.dir[t] < -36.5 && Math.abs(o.z) < 19.8; }

  play(h) {
    const b = this.ball; b.t0 = (b.t0 || 0) + h; if (this.buf && (this.buf.t -= h) <= 0) this.buf = null;
    for (const p of this.pl) {
      if (p.off) continue; p.cd -= h; p.stun -= h; p.run -= h; p.skillCd = (p.skillCd || 0) - h; p.boost = (p.boost || 0) - h;
      if (p === this.ctl && p.team === this.human && !(p.an === AN.hold && 0)) this.userMove(p, h);
      else if (!p.i) this.keeper(p, h);
      else if (b.owner === p) this.aiBall(p, h);
      else this.aiOff(p, h);
      this.move(p, h);
      if (p.an === AN.slide) this.slideHit(p);
    }
    for (let i = 0; i < 22; i++) for (let j = i + 1; j < 22; j++) { const p = this.pl[i], q = this.pl[j]; if (p.off || q.off) continue; const dx = q.x - p.x, dz = q.z - p.z, d = hyp(dx, dz); if (d < .7 && d > 0) { const k = (.7 - d) / d / 2; p.x -= dx * k; p.z -= dz * k; q.x += dx * k; q.z += dz * k; } }
    if (this.state !== 'play') return;
    if (b.owner) this.carry(h); else {
      stepBall(b, h, { bounce: () => { if (Math.abs(b.vy) > 1.5) this.on('bounce', Math.abs(b.vy)); }, sub: () => this.frame() || this.lines() });
      if (this.state === 'play') this.contact();
    }
  }
  setv(p, x, z, s) { const l = hyp(x, z); if (l < .001) { p.ws = 0; return; } p.wx = x / l; p.wz = z / l; p.ws = s; }
  go(p, x, z, s, tol = .4) { const dx = x - p.x, dz = z - p.z, d = hyp(dx, dz); if (d < tol) p.ws = 0; else this.setv(p, dx, dz, Math.min(s, d * 2.2 + .6)); }
  move(p, h) {
    if (p.an) { p.at += h; if (p.at > ANLEN[p.an]) { p.an = 0; p.at = 0; if (p.dive) p.dive = null; } }
    let tx = p.wx * p.ws, tz = p.wz * p.ws, acc = 17;
    if (p.an === AN.slide) { tx = tz = 0; acc = p.at < .4 ? 6 : 24; }
    else if (p.an === AN.dive) { acc = p.at < .55 ? 0 : 16; tx = tz = 0; }
    else if (p.stun > 0 || p.an === AN.fall) { tx *= .15; tz *= .15; acc = 11; }
    else if (p.an === AN.kick && p.at < .22) { tx *= .6; tz *= .6; }
    const dx = tx - p.vx, dz = tz - p.vz, d = hyp(dx, dz), k = Math.min(1, acc * h / (d || 1)); p.vx += dx * k; p.vz += dz * k;
    p.x += p.vx * h; p.z += p.vz * h; p.x = clamp(p.x, -PL - 3, PL + 3); p.z = clamp(p.z, -PW - 3, PW + 3);
    p.sp = hyp(p.vx, p.vz); p.ph += p.sp * h * 6.283 / (1.3 + .34 * p.sp);
    if (p.an !== AN.slide && p.an !== AN.dive && p.an !== AN.fall) {
      const b = this.ball, a = p.sp > .7 ? Math.atan2(p.vx, p.vz) : Math.atan2(b.x - p.x, b.z - p.z);
      if (!(p.sp <= .7 && b.owner === p) && !(p.an === AN.kick && p.at < .2)) p.rot += clamp(angd(a, p.rot), -11 * h, 11 * h);
    }
    p.stam = clamp(p.stam + (p.sp > 6.4 ? -.022 : p.sp < 4 ? .012 : .002) * h, .25, 1);
  }
  userMove(p, h) {
    const b = this.ball, I = this.inp, mine = b.owner === p, top = this.top(p); let sp = (I.sprint ? top : 5.3) * (mine ? .94 : 1) * Math.min(1, .35 + I.mag * .75);
    if (p.an === AN.hold) { p.holdT += h; p.ws = 0; if (I.mag > .25) p.rot += clamp(angd(Math.atan2(I.x, I.z), p.rot), -6 * h, 6 * h); if (p.holdT > 5) this.keepThrow(p); return; }
    if (mine) {
      p.keep = 0; if (p.boost > 0) sp = top * 1.12; if (I.mag > .15) this.setv(p, I.x, I.z, sp); else if (p.boost > 0) this.setv(p, Math.sin(p.rot), Math.cos(p.rot), sp); else p.ws = 0; return;
    }
    if (b.owner && b.owner.team !== p.team) {
      const o = b.owner;
      if (I.press) { const s = this.dir[p.team], gx = -PL * s, d = hyp(gx - o.x, o.z) || 1, dd = hyp(o.x - p.x, o.z - p.z), k = dd > 3 ? 1.6 : 0; this.setv(p, o.x + o.vx * .3 + (gx - o.x) / d * k + I.x * .6 - p.x, o.z + o.vz * .3 - o.z / d * k + I.z * .6 - p.z, top * (I.sprint || dd > 4 ? 1 : .9)); }
      else if (I.mag > .15) this.setv(p, I.x, I.z, sp); else p.ws = 0; return;
    }
    const q = this.meet(p), dx = q.x - p.x, dz = q.z - p.z, d = hyp(dx, dz) || 1, tgt = b.target === p; if (b.lastTeam === p.team && !tgt && b.target) { if (I.mag > .15) this.setv(p, I.x, I.z, sp); else p.ws = 0; return; }
    if (I.mag < .15) { if (d > .2) this.go(p, q.x, q.z, top, .15); else p.ws = 0; return; }
    const dot = (I.x * dx + I.z * dz) / d / (hyp(I.x, I.z) || 1), k = tgt ? (dot > -.5 ? .8 : .3) : dot > .3 ? .7 : 0;
    this.setv(p, dx / d * k + I.x * (1 - k), dz / d * k + I.z * (1 - k), k > .6 ? Math.max(sp, Math.min(top, d * 3 + 2)) : sp);
  }

  aiOff(p, h) {
    const b = this.ball, T = p.team, s = this.dir[T], ch = this.chase ? this.chase[T] : [], own = b.owner, top = this.top(p);
    const attacking = own ? own.team === T : b.lastTeam === T && b.kind !== 'loose';
    if (!own) {
      if (b.target === p || ch[0] === p && !(attacking && b.target && b.target.team === T) || ch[0] === p && b.t0 > 1.6) { const q = p.mp || b; this.go(p, q.x, q.z, top, .12); return; }
    } else if (own.team !== T) {
      const userT = T === this.human, press = ch[0] === p || ch[1] === p && ch[0] === this.ctl;
      if (press && !(own.an === AN.hold)) {
        const gx = -PL * s, d = hyp(gx - own.x, own.z) || 1, dd = hyp(own.x - p.x, own.z - p.z);
        const gap = userT ? (this.inp.double ? 0 : 4.2) : (dd > this.D.press + 1.4 ? this.D.press : p.duel > 0 ? 0 : this.D.press * .6);
        if (!userT) { p.duel = (p.duel || 0) - h; if (p.duel < -rnd(.3, 1.1) * this.D.think) p.duel = rnd(.5, 1.1); if (dd < 2.4 && dd > 1.2 && own.sp > 5 && Math.random() < h * .22 * this.D.tack && !this.inBox(own, T)) this.slide(p); }
        this.go(p, own.x + own.vx * .3 + (gx - own.x) / d * gap, own.z + own.vz * .3 - own.z / d * gap, top, .1); return;
      }
    }
    let [x, z] = this.anchor(p, attacking);
    if (attacking) {
      const line = this.offLine(T);
      if (p.run > 0) { if (p.runTo) [x, z] = p.runTo; else { x = (p.x * s + 14) * s; z = p.z + (p.base[1] ? 0 : Math.sin(p.id) * 5) + (0 - p.z) * .15; } }
      if (!p.runTo || p.run <= 0) if (x * s > line - .7) x = (line - .7) * s;
      if (own && b.x * s > 25 && p.ln !== 'df') { const box = [[42, -5], [45, 1], [41, 6], [35, 0]][p.i % 4]; if (p.ln === 'fw' || p.i % 2) { x = Math.min(box[0], line - .5) * s; z = box[1] + Math.sin(this.t + p.id) * 2; } }
      x = clamp(x, -PL + 2, PL - 2); z = clamp(z, -PW + 1, PW - 1);
    } else if (p.ln !== 'fw') {
      const [o, d] = this.near(x, z, this.act(1 - T).slice(1)); const deep = b.x * s < -5;
      if (o && d < (p.ln === 'df' ? 11 : 8) && deep) { const gx = -PL * s, l = hyp(gx - o.x, o.z) || 1; const mx = o.x + (gx - o.x) / l * 1.7, mz = o.z - o.z / l * 1.7; x += (mx - x) * .7; z += (mz - z) * .7; }
    }
    const d = hyp(x - p.x, z - p.z); this.go(p, x, z, p.run > 0 ? top : d > 9 ? top * .92 : d > 3 ? 5 : 2.6, .8);
  }

  lane(ax, az, bx, bz, foes, t) { let m = 9; const dx = bx - ax, dz = bz - az, L = dx * dx + dz * dz || 1; for (const o of foes) { const u = clamp(((o.x - ax) * dx + (o.z - az) * dz) / L, 0, 1); if (u < .04) continue; const d = hyp(ax + dx * u - o.x, az + dz * u - o.z) - u * Math.sqrt(L) / 15 * 2.6; if (d < m) m = d; } return m; }
  aiBall(p, h) {
    const T = p.team, s = this.dir[T], foes = this.act(1 - T), dg = hyp(PL * s - p.x, p.z), [no, nd] = this.near(p.x, p.z, foes), top = this.top(p) * .93; p.think -= h;
    const D = this.human < 0 ? DIFF[2] : this.D;
    if (p.think <= 0) {
      p.think = rnd(.16, .34) * D.think; p.keep = (p.keep || 0) + 1;
      const wide = Math.abs(p.z) > 14, lx = p.x * s;
      if (dg < 28) {
        const ang = Math.atan2(GW, dg) * Math.max(.15, (PL - lx) / dg), clear = this.lane(p.x, p.z, PL * s, p.z * .1, foes.slice(1));
        let q = ang * 2.8 * (clear > .5 ? 1 : .45) + (dg < 13 && (PL - lx) / dg > .45 ? .5 : 0); if (dg > 24) q *= .6;
        if (Math.random() < q) { const gk = foes[0], a = (gk.z > 0 ? -1 : 1) * rnd(.55, 1.08) * (Math.random() < .8 ? 1 : -1); this.shoot(p, clamp(rnd(.35, .62) + dg * .009, .3, .88), a); return; }
      }
      if (wide && lx > 33 && Math.random() < .4) { const box = this.act(T).filter(m => m !== p && m.x * s > 36 && Math.abs(m.z) < 12); if (box.length) { const m = box[Math.random() * box.length | 0]; this.passTo(p, m, lx > 46 && Math.random() < .5 ? 'pass' : 'lob'); return; } }
      const line = this.offLine(T); let best = null, bv = -9, bt = 'pass';
      for (const m of this.act(T)) {
        if (m === p) continue; const d = hyp(m.x - p.x, m.z - p.z); if (d < 5 || d > 42 || m.x * s > line + .1) continue; const open = Math.min(8, this.near(m.x, m.z, foes)[1]), ln = this.lane(p.x, p.z, m.x, m.z, foes), pr = m.x * s - lx;
        let v = clamp(pr, -18, 24) * .085 + open * .13 - (ln < .7 ? 2.2 : 0) - Math.abs(d - 15) * .02 + rnd(-.35, .35) - (m.i ? 0 : 1.6), t = 'pass';
        if (ln < .7 && d > 20 && open > 3.5) { v += 1.5; t = 'lob'; }
        if (m.ln !== 'df' && pr > 2 && line < 40 && this.near(clamp(m.x + 9 * s, -50, 50), m.z, foes)[1] > 5 && ln > .4) { v += .5; t = 'through'; }
        if (v > bv) { bv = v; best = m; bt = t; }
      }
      const urge = nd < 1.8 ? .85 : nd < 3.5 ? .45 : .16 + p.keep * .02; if (best && Math.random() < urge && (bv > (nd < 2 ? -.2 : nd < 3.5 ? .7 : 1.25))) { p.keep = 0; this.passTo(p, best, bt, s * .5, 0); return; }
      if (lx < -30 && nd < 2.2 && Math.random() < .35) { const [m] = [this.act(T)[9]]; this.passTo(p, m || null, 'lob', s, rnd(-.6, .6), 38); return; }
      let ba = 0, bs = -99; const g = Math.atan2((PL - 3) * s - p.x, (dg < 30 ? 0 : p.z * .7) - p.z);
      for (let k = -4; k <= 4; k++) { const a = g + k * .42, x = p.x + Math.sin(a) * 5, z = p.z + Math.cos(a) * 5; let v = Math.cos(k * .42) * 3.2; v += Math.min(6, this.near(x, z, foes)[1]) * .62; if (Math.abs(z) > PW - 1.5 || Math.abs(x) > PL - 1) v -= 6; v -= Math.abs(angd(a, p.rot)) * .25; if (v > bs) { bs = v; ba = a; } }
      p.dd = ba; if (nd < 2 && Math.random() < .05 * (p.dri * 1.4)) this.skill(p);
    }
    this.setv(p, Math.sin(p.dd), Math.cos(p.dd), p.boost > 0 ? top * 1.1 : nd > 4.5 ? top : nd > 2 ? top * .92 : 6.3);
  }

  keepThrow(p) { const m = this.act(p.team).filter(q => q.ln === 'df' && this.near(q.x, q.z, this.act(1 - p.team))[1] > 6); p.an = 0; if (m.length && Math.random() < .7) this.passTo(p, m[Math.random() * m.length | 0], 'pass'); else { const f = this.act(p.team).filter(q => q.ln !== 'df' && q.i); this.passTo(p, f[Math.random() * f.length | 0], 'lob'); } }
  keeper(p, h) {
    const b = this.ball, s = this.dir[p.team], gx = -PL * s, own = b.owner, top = this.top(p) * .9; p.react = (p.react ?? 0) - h;
    if (own === p) { if (p.an !== AN.hold) { p.an = AN.hold; p.at = 0; } p.holdT += h; p.ws = 0; p.rot += clamp(angd(s > 0 ? Math.PI / 2 : -Math.PI / 2, p.rot), -5 * h, 5 * h); if (p.holdT > 1.5) this.keepThrow(p); return; }
    if (p.an === AN.dive) return;
    if (!own && b.isShot === b.kick && b.vx * s < -3 && b.lastTeam !== p.team) {
      if (p.react > 0 || p.reactKick !== b.kick) { p.ws = 0; return; }
      const t = (p.x - b.x) / b.vx; if (t > 0 && t < 1.1) {
        const q = this.path.find(o => (o.x - p.x) * s <= 0) || b, dz = q.z - p.z; if (Math.abs(q.z) > 5.2) { p.ws = 0; return; }
        if (Math.abs(dz) > .75 && t < .72) { this.dive(p, dz, q.y, Math.max(.12, t)); return; }
        this.setv(p, 0, dz, Math.min(4.2, Math.abs(dz) * 5)); return;
      }
    }
    const ch = this.chase && this.chase[p.team][0] === p;
    if (!own && ch && b.isShot !== b.kick && this.inBox(p.mp || b, p.team)) { const q = p.mp || b, o = this.chase[1 - p.team][0]; if (!o || !o.mp || q.t < o.mp.t + .25 || hyp(b.x - gx, b.z) < 7) { this.go(p, q.x, q.z, top, .1); return; } }
    let out = clamp((hyp(b.x - gx, b.z) - 6) * .13, .7, 9);
    if (own && own.team !== p.team && this.inBox(own, p.team)) { const dd = this.near(b.x, b.z, this.act(p.team).slice(1))[1], d = hyp(b.x - gx, b.z); if (dd > 1.8 && d < 15) out = clamp(d * .55, 1, 8); else out = clamp(d * .22, .7, 3); if (hyp(p.x - b.x, p.z - b.z) < 2.6) { this.go(p, b.x, b.z, top, .1); return; } }
    const dx = b.x - gx, d = hyp(dx, b.z) || 1; this.go(p, gx + dx / d * out, clamp(b.z / d * out, -3.2, 3.2), hyp(p.x - gx, p.z) > 5 ? top : 4.6, .15);
  }
  dive(p, dz, y, t) {
    const v = clamp(Math.abs(dz) / t, 1, 4.4 + p.gk * 1.7) * Math.sign(dz); this.anim(p, AN.dive); p.vx = 0; p.vz = v * .86; p.dive = { y: clamp(y, .15, 2.4) };
    p.rot = this.dir[p.team] > 0 ? Math.PI / 2 : -Math.PI / 2; p.side = Math.sign(dz) * this.dir[p.team];
  }
  hold(p) { const b = this.ball; b.owner = p; b.last = p; b.lastTeam = p.team; b.kind = ''; b.target = null; p.holdT = 0; p.dive = null; p.an = AN.hold; p.at = 0; if (p.team === this.human) this.ctl = p; this.on('catch', p); }

  gain(p) {
    const b = this.ball, prev = b.passBy; if (b.flags && b.flags.has(p.id) && b.lastTeam === p.team) { this.stats[p.team].off++; this.dead('freekick', 1 - p.team, clamp(p.x, -50, 50), clamp(p.z, -32, 32), { offside: true, p }); return; }
    if (prev && prev.team === p.team && prev !== p) this.stats[p.team].ok++; b.passBy = null; b.flags = null;
    if (prev && prev.team === p.team) p.assist = prev; else p.assist = null;
    b.owner = p; b.last = p; b.lastTeam = p.team; b.target = null; b.kind = ''; b.vx = b.vy = b.vz = 0; p.think = rnd(.1, .3) * (p.team === this.human ? 1 : this.D.think); p.keep = 0; p.safe = p.team === this.human ? .7 : .35;
    if (p.team === this.human) { this.ctl = p; this.ctlT = 0; if (this.buf) { const q = this.buf; this.buf = null; this.carry(0); this.exec(p, q.a, q.pow); } }
  }
  carry(h) {
    const b = this.ball, p = b.owner, px = b.x, pz = b.z;
    if (p.an === AN.hold) { b.x = p.x + Math.sin(p.rot) * .34; b.z = p.z + Math.cos(p.rot) * .34; b.y = 1.12; b.vx = p.vx; b.vz = p.vz; b.vy = 0; return; }
    if (!p.i && this.inBox(p, p.team)) { this.hold(p); return; }
    const r = .48 + .09 * p.sp * (.55 + .45 * Math.sin(p.ph)), k = Math.min(1, h * 16); b.x += (p.x + Math.sin(p.rot) * r - b.x) * k; b.z += (p.z + Math.cos(p.rot) * r - b.z) * k; b.y += (BR - b.y) * Math.min(1, h * 12);
    if (h) { b.vx = (b.x - px) / h; b.vz = (b.z - pz) / h; } b.vy = 0; p.safe -= h;
    if (this.lines()) return;
    for (const o of this.act(1 - p.team)) {
      if (o.stun > 0 || o.cd > 0 || o.an === AN.slide) continue; const d = hyp(o.x - b.x, o.z - b.z); if (d > 1.1) continue;
      if (!o.i) { if (this.inBox(b, o.team) && Math.random() < h * 5.5 * o.gk) { p.stun = .5; p.cd = .7; this.hold(o); this.stats[o.team].save++; return; } continue; }
      const user = o.team === this.human && o === this.ctl; let rate = user ? (this.inp.press ? 3 : .9) : o.team === this.human ? 1.3 : 1.9 * this.D.tack * (o.duel > 0 ? 1 : .4);
      if (this.human < 0) rate = 1.9; rate *= Math.pow(o.def / p.dri, 2.2); const face = Math.cos(angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot)); if (face < -.2) rate *= .3; if (p.sp > 6.5) rate *= 1.25; if (p.boost > 0) rate *= .25; if (p.safe > 0) rate *= .2;
      if (Math.random() < rate * h) {
        this.anim(o, AN.poke); p.cd = .75; p.stun = .38; this.on('tackle', o); b.last = o; b.lastTeam = o.team; b.passBy = null; b.flags = null; b.kick++;
        if (Math.random() < .62) this.gain(o); else { b.owner = null; b.kind = 'loose'; const a = Math.atan2(b.x - o.x, b.z - o.z) + rnd(-.9, .9), v = rnd(3, 7); b.vx = Math.sin(a) * v; b.vz = Math.cos(a) * v; o.cd = .15; this.path = this.predict(); this.tick = 0; }
        return;
      }
    }
  }
  slideHit(p) {
    const b = this.ball; if (p.slid || p.at > .5) return; const o = b.owner, d = hyp(b.x - p.x - Math.sin(p.rot) * .6, b.z - p.z - Math.cos(p.rot) * .6);
    if (d < .85 && b.y < .7 && (!o || o.team !== p.team && o.an !== AN.hold)) {
      p.slid = true; const clean = o ? Math.random() < .82 * (Math.abs(angd(p.rot, o.rot)) < .8 ? .55 : 1) : true;
      if (clean) { if (o) { o.stun = .6; o.cd = .8; this.anim(o, AN.fall); } b.owner = null; b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.passBy = null; b.flags = null; b.kick++; b.target = null; const v = rnd(5, 9); b.vx = Math.sin(p.rot) * v; b.vz = Math.cos(p.rot) * v; b.vy = rnd(0, 2); p.cd = .5; this.path = this.predict(); this.on('tackle', p); return; }
      this.foul(p, o); return;
    }
    for (const q of this.act(1 - p.team)) if (hyp(q.x - p.x, q.z - p.z) < .62 && q.an !== AN.fall) { p.slid = true; if (Math.random() < .8) this.foul(p, q); return; }
  }

  contact() {
    const b = this.ball, v = hyp(b.vx, b.vy, b.vz); let c = null, cd = 9;
    for (const p of this.pl) {
      if (p.off || p.cd > 0 || p.stun > 0 && p.an !== AN.dive || p.an === AN.slide) continue; const dx = b.x - p.x, dz = b.z - p.z, d = hyp(dx, dz);
      if (!p.i && this.inBox(p, p.team) && b.lastTeam !== p.team || !p.i && b.target === p) { if (this.save(p, dx, dz, d, v)) return; continue; }
      if (!p.i && p.an === AN.dive) continue;
      const tgt = b.target === p, reach = tgt ? 1.05 : .8; if (d > reach || b.y > 2.45) continue;
      if (b.y > 1.35) { if (p.tried === b.kick) continue; if (v > 24) continue; const w = d + rnd(0, .5) - p.def * .1; if (w < cd) { cd = w; c = p; } continue; }
      if (p.team !== b.lastTeam && !tgt && b.kind !== 'loose' && v > 5) { if (p.tried === b.kick) continue; if (d > .62) continue; p.tried = b.kick; const shot = b.isShot === b.kick, ch = shot ? .5 : clamp(1.15 - v * .034, .3, .95) * (p.team === this.human || this.human < 0 ? 1 : .4 + .45 * this.D.tack); if (Math.random() > ch) continue; if (shot || v > 19) { this.deflect(p); return; } }
      else if (v > 21 && !tgt) continue;
      if (d < cd) { cd = d; c = p; }
    }
    if (!c) return; if (b.y > 1.35) this.header(c); else this.gain(c);
  }
  deflect(p) { const b = this.ball, k = rnd(.2, .45), a = rnd(-1, 1); const vx = -b.vx * k * Math.cos(a) - b.vz * k * Math.sin(a), vz = b.vx * k * Math.sin(a) - b.vz * k * Math.cos(a); b.vx = vx; b.vz = vz; b.vy = rnd(1, 4); b.curl = 0; b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.kick++; b.target = null; b.flags = null; b.passBy = null; p.cd = .3; this.path = this.predict(); this.on('block'); }
  header(p) {
    const b = this.ball, s = this.dir[p.team], dg = hyp(PL * s - p.x, p.z); if (b.flags && b.flags.has(p.id) && b.lastTeam === p.team) { this.gain(p); return; }
    p.tried = b.kick; this.anim(p, AN.head); const human = p.team === this.human && p === this.ctl, q = this.buf; if (human) this.buf = null; if (b.passBy && b.passBy.team === p.team) { this.stats[p.team].ok++; p.assist = b.passBy; }
    if (dg < 17 && (!human || !q || q.a === 'shoot')) { this.shoot(p, human && q ? clamp(q.pow, .3, .8) : rnd(.3, .7), human && this.inp.mag > .25 ? this.inp.z : rnd(-.9, .9), 'head'); return; }
    let ax = s, az = rnd(-.8, .8); if (human && this.inp.mag > .25) { ax = this.inp.x; az = this.inp.z; }
    const m = this.pickTarget(p, ax, az, 11), d = m ? hyp(m.x - b.x, m.z - b.z) : 13, l = hyp(ax, az), t = clamp(d / 12, .5, 1.3); if (m) { ax = (m.x - b.x) / d; az = (m.z - b.z) / d; } else { ax /= l; az /= l; }
    this.kick(p, ax * d / t, (GRAV * t * t / 2 - b.y + .2) / t, az * d / t, 'head', m);
  }
  save(p, dx, dz, d, v) {
    const b = this.ball; if (v < 9 || b.isShot !== b.kick) { if (d < 1.1 && b.y < 2.5) { this.hold(p); return true; } return false; }
    if (Math.abs(dx) > .55 || p.tried === b.kick) return false; const az = Math.abs(dz), reach = p.an === AN.dive ? 1.45 : .85, low = p.an === AN.dive ? (b.y < 2.35) : b.y < 2.5; if (az > reach || !low) return false;
    p.tried = b.kick; const pr = clamp(1.16 - v * .0125 - az * .22 + (p.gk - .8) * .8, .2, .97) * (this.human >= 0 && p.team !== this.human ? [.8, .92, 1, 1.05][this.cfg.diff] : 1);
    if (Math.random() > pr) return false; this.stats[p.team].save++; this.on('save', p);
    if (v < 19 && az < .8 || az < .4 && Math.random() < .6) { this.hold(p); return true; }
    const s = this.dir[p.team]; b.vx = s * rnd(1, 5) * (Math.random() < .35 ? -1 : 1); b.vz = (Math.sign(dz) || 1) * rnd(4, 8); b.vy = rnd(1, 4); b.curl = 0; b.last = p; b.lastTeam = p.team; b.kick++; b.kind = 'loose'; b.target = null; b.flags = null; p.cd = .5; this.path = this.predict(); return true;
  }
  frame() { /* القائمان والعارضة */
    const b = this.ball, sx = Math.sign(b.x), gx = PL * sx, dx = b.x - gx, r = .17; if (Math.abs(dx) > .4) return false;
    for (const gz of [-GW, GW]) { const dz = b.z - gz, d = hyp(dx, dz); if (d < r && b.y < GH + .1) { const nx = dx / d, nz = dz / d, vn = b.vx * nx + b.vz * nz; if (vn < 0) { b.vx -= 1.65 * vn * nx; b.vz -= 1.65 * vn * nz; b.x = gx + nx * r; b.z = gz + nz * r; b.curl = 0; this.hitPost(); } } }
    const dy = b.y - GH, d = hyp(dx, dy); if (d < r && Math.abs(b.z) < GW) { const nx = dx / d, ny = dy / d, vn = b.vx * nx + b.vy * ny; if (vn < 0) { b.vx -= 1.65 * vn * nx; b.vy -= 1.65 * vn * ny; b.x = gx + nx * r; b.y = GH + ny * r; b.curl = 0; this.hitPost(); } }
    return false;
  }
  hitPost() { const b = this.ball; b.kick++; b.kind = 'loose'; b.shotOn = false; this.on('post'); }
  lines() {
    const b = this.ball; if (this.state !== 'play') return this.net(); const ax = Math.abs(b.x), az = Math.abs(b.z);
    if (ax > PL + BR && az < GW && b.y < GH) { this.goal(b.x > 0 ? 1 : -1); return true; }
    if (az > PW + BR) { const t = 1 - b.lastTeam; this.dead('throw', t, clamp(b.x, -51, 51), Math.sign(b.z) * PW); return true; }
    if (ax > PL + BR) { const side = Math.sign(b.x), dfn = this.dir[0] === -side ? 0 : 1; if (b.lastTeam === dfn) { this.stats[1 - dfn].corner++; this.dead('corner', 1 - dfn, side * (PL - .3), Math.sign(b.z || 1) * (PW - .3)); } else this.dead('goalkick', dfn, side * (PL - 5.5), Math.sign(b.z || 1) * 5); return true; }
    return false;
  }
  net() { const b = this.ball, ax = Math.abs(b.x), s = Math.sign(b.x); if (ax > PL && ax < PL + 3 && Math.abs(b.z) < GW + .2 && b.y < GH + .1 && b.inNet) { if (ax > PL + 1.9) { b.x = s * (PL + 1.9); if (Math.abs(b.vx) > 4) this.on('net', { z: b.z, y: b.y, s, v: Math.abs(b.vx) }); b.vx *= -.12; b.vz *= .4; b.vy *= .5; } if (Math.abs(b.z) > GW - .12) { b.z = Math.sign(b.z) * (GW - .12); b.vz *= -.1; } if (b.y > GH - .12) { b.y = GH - .12; b.vy *= -.1; } } else if (ax > PL + 5 || Math.abs(b.z) > PW + 4) { b.vx *= -.2; b.vz *= -.2; b.x = clamp(b.x, -PL - 5, PL + 5); b.z = clamp(b.z, -PW - 4, PW + 4); } return false; }
  goal(side) {
    const b = this.ball, t = this.dir[0] === side ? 0 : 1; this.score[t]++; let p = b.last, og = false; b.inNet = true; if (p.team !== t) { const sh = this.lastShot; og = true; }
    const g = { team: t, p, og, min: Math.min(this.half * 45, Math.floor(this.min) + 1), assist: !og && p.assist || null }; this.goals.push(g); this.gl = g; this.setState('goal'); b.owner = null; this.on('goal', g);
  }
  party(h) {
    const b = this.ball, g = this.gl, s = this.dir[g.team]; stepBall(b, h, { bounce() { }, sub: () => this.net() });
    for (const p of this.pl) { if (p.off) continue; if (p.an === AN.dive && p.at < 1.2) { this.move(p, h); continue; }
      if (p.team === g.team && p.i) { if (p === g.p) { this.go(p, 47 * s, Math.sign(p.z || 1) * 29, 6.6, 1.5); } else if (hyp(p.x - g.p.x, p.z - g.p.z) < 45 && !g.og) this.go(p, g.p.x - s * 1.2 + Math.sin(p.id) * 1.6, g.p.z + Math.cos(p.id * 2) * 1.6, 6.2, .9); else p.ws = 0; if (this.st > .5 && p.an !== AN.party && (p === g.p || p.sp < 1.5)) this.anim(p, AN.party); }
      else { p.ws = 0; if (p.team !== g.team && this.st > .8 && p.an === 0) this.anim(p, AN.sad); } this.move(p, h); }
    if (this.st > 4.2) { this.setState('goaldone'); b.inNet = false; this.on('goalDone', g); }
  }
  afterGoal() { this.ball.inNet = false; if (this.t >= this.cfg.half) this.endHalf(); else this.kickoff(1 - this.gl.team); }

  /* ---------- الكرات الثابتة ---------- */
  doSet(h) {
    const S = this.sp, p = S.taker, b = this.ball; for (const q of this.pl) if (!q.off && q !== p) { q.ws = 0; this.move(q, h); }
    const user = S.team === this.human;
    if (user && this.inp.mag > .25) S.aim += clamp(angd(Math.atan2(this.inp.x, this.inp.z), S.aim), -4 * h, 4 * h);
    p.rot = S.aim; p.vx = p.vz = p.sp = 0; if (S.type === 'throw') { p.an = AN.throwin; p.at = 0; b.x = p.x; b.z = p.z - Math.sign(p.z) * .1; b.y = 2.05; }
    else if (S.type !== 'kickoff') { p.x = b.x - Math.sin(S.aim) * .9; p.z = b.z - Math.cos(S.aim) * .9; }
    if (user && this.st < 14) return; if (this.st < S.wait) return;
    const s = this.dir[p.team], mine = this.act(p.team), foes = this.act(1 - p.team), dg = hyp(PL * s - b.x, b.z);
    if (S.type === 'corner') { const m = mine.filter(q => q !== p && q.x * s > 38), q = m[Math.random() * m.length | 0]; this.passTo(p, q || null, 'lob', s, 0, 25); return; }
    if (S.type === 'freekick' && dg < 30) { this.shoot(p, clamp(.5 + dg * .006 + rnd(-.06, .08), .4, .8), (Math.random() < .5 ? -1 : 1) * rnd(.6, .95)); return; }
    if (S.type === 'goalkick' && Math.random() < .5) { const m = mine.filter(q => q.ln !== 'df' && q.i); this.passTo(p, m[Math.random() * m.length | 0], 'lob'); return; }
    const c = mine.filter(q => q !== p && q.i && hyp(q.x - b.x, q.z - b.z) > 4 && hyp(q.x - b.x, q.z - b.z) < (S.type === 'throw' ? 20 : 30)).map(q => [q, this.near(q.x, q.z, foes)[1] - Math.abs(hyp(q.x - b.x, q.z - b.z) - 12) * .25 + rnd(0, 2)]).sort((a, z) => z[1] - a[1]);
    this.passTo(p, c[0] ? c[0][0] : mine[5], 'pass');
  }

  /* ---------- ركلات الجزاء والترجيح ---------- */
  startShootout() {
    this.pens = { r: [[], []], turn: Math.random() < .5 ? 0 : 1, n: [0, 0], over: false }; this.dir = [1, 1]; this.nextPen();
  }
  nextPen() { const P = this.pens; this.startPen(P.turn, true); }
  startPen(team, so) {
    const s = so ? 1 : this.dir[team], o = 1 - team, all = this.act(team).slice(1).sort((a, b) => b.sho - a.sho), k = so ? all[this.pens.n[team] % all.length] : all[0], gk = this.gkOf(o);
    if (so) { this.dir = [0, 0]; this.dir[team] = 1; this.dir[o] = -1; }
    this.resetBall((PL - 11) * s, 0); let i = 0;
    for (const p of this.pl) if (!p.off && p !== k && p !== gk) { if (so) this.place(p, 2 + (p.i % 3) * .4, (p.team ? 1 : -1) * (2 + p.i * 1.05), Math.PI / 2); else if (!p.i) this.place(p, -48 * s, 0); else { this.place(p, (33 - (i % 3)) * s, -15 + (i * 7 % 31), 0); i++; } p.rot = Math.PI / 2 * s; }
    this.place(k, (PL - 11 - 3.2) * s, .9, Math.PI / 2 * s); this.place(gk, (PL - .25) * s, 0, -Math.PI / 2 * s);
    this.pen = { team, so, k, gk, s, ph: 'aim', t: 0, az: 0, ay: .8, wait: rnd(1.3, 2.4), human: team === this.human, keep: o === this.human, res: null };
    this.ctl = team === this.human ? k : gk.team === this.human ? gk : this.ctl; this.ball.lastTeam = team; this.setState('pen'); this.on('pen', this.pen);
  }
  penCmd(a, pow) { const P = this.pen; if (a === 'shoot' && P.human && P.ph === 'aim') { P.pow = pow; P.ph = 'run'; P.t = 0; } }
  doPen(h) {
    const P = this.pen, b = this.ball, { k, gk, s } = P; P.t += h;
    if (P.ph === 'aim') {
      if (P.human) { P.az = clamp(P.az + this.inp.sx * 5.5 * h, -4, 4); P.ay = clamp(P.ay - this.inp.sy * 3.2 * h, .15, 2.7); if (P.t > 15) { P.pow = .5; P.ph = 'run'; P.t = 0; } }
      else if (P.t > P.wait) { P.az = (Math.random() < .5 ? -1 : 1) * rnd(1.2, 3.3); P.ay = Math.random() < .6 ? rnd(.2, .7) : rnd(1, 2.1); P.pow = rnd(.45, .8); P.ph = 'run'; P.t = 0; }
    } else if (P.ph === 'run') {
      const tx = b.x - .45 * s; k.wx = s; k.wz = -.25 * Math.sign(k.z); this.setv(k, tx - k.x, .12 - k.z, 5.6);
      if (Math.abs(k.x - tx) < .35 || P.t > 1.2) this.penKick();
    } else {
      if (P.ph === 'fly') this.penFly(h); else stepBall(b, h, { bounce() { }, sub: () => this.net() });
      k.ws = 0; if (P.ph === 'done') { if (P.t > (P.so ? 2.2 : 0)) { this.penNext(); return; } }
    }
    if (this.state !== 'pen') return; for (const p of this.pl) if (!p.off) { if (p !== k) p.ws = 0; const r = p.rot; this.move(p, h); if (p === gk && P.ph !== 'done') p.rot = -Math.PI / 2 * s; if (p !== k && p !== gk) p.rot = r; }
    if (P.ph === 'aim' || P.ph === 'run') gk.z = Math.sin(P.t * 2.2) * .22;
  }
  penKick() {
    const P = this.pen, b = this.ball, { k, gk, s } = P, e = (1.15 - k.sho) * (P.pow > .88 ? 2.4 : 1) * (P.human ? .8 : 1), side = s; let z = P.az * side + gauss() * e, y = Math.max(.12, P.ay + gauss() * e * .6 + (P.pow > .88 ? rnd(0, 1.5) : 0));
    const v = 15 + 13 * P.pow, d = hyp(11, z), t = d / v; this.anim(k, AN.kick); b.vx = 11 * s / t; b.vz = z / t; b.vy = y < .3 ? .3 : (y - BR + GRAV * t * t / 2) / t; b.last = k; b.lastTeam = k.team; b.kick++; b.kind = 'shot'; P.ph = 'fly'; P.t = 0; k.assist = null;
    this.stats[k.team].shots++; if (Math.abs(z) < GW && y < GH) this.stats[k.team].on++; this.on('kick', { p: k, kind: 'shot', pow: v });
    let dz, dy; if (P.keep) { const ix = this.inp.sx; dz = Math.abs(ix) < .3 ? 0 : Math.sign(ix) * -s * 2.3 * -1; dy = this.inp.sy < -.35 ? 1.8 : .6; } else { const lv = [.3, .42, .5, .58][this.cfg.diff], ok = Math.random() < lv; dz = ok ? clamp(z, -2.7, 2.7) : [-2.3, 0, 2.3][Math.random() * 3 | 0]; dy = ok ? y : 1; }
    P.dz = dz; if (Math.abs(dz) > .4) { this.dive(gk, dz, dy, .42); gk.vz = clamp(dz, -2.5, 2.5) / .62; }
  }
  penFly(h) {
    const P = this.pen, b = this.ball, gk = P.gk, s = P.s; let out = null;
    stepBall(b, h, { bounce() { }, sub: () => {
      this.frame(); const dx = b.x - gk.x, sp = hyp(b.vx, b.vz);
      if (!P.tested && Math.abs(dx) < .4) { P.tested = true; const dz = Math.abs(b.z - gk.z), R = gk.an === AN.dive ? 1.3 : .8, hi = gk.an === AN.dive && Math.abs(b.y - gk.dive.y) > 1.25; if (dz < R && !hi && b.y < 2.4 && Math.random() < clamp(1.1 - (sp - 15) * .03, .35, .95)) { out = 'save'; b.vx = -s * rnd(3, 6); b.vz = Math.sign(b.z - gk.z || 1) * rnd(3, 7); b.vy = rnd(1, 3); b.last = gk; b.lastTeam = gk.team; return true; } }
      if (b.x * s > PL + BR) { out = Math.abs(b.z) < GW && b.y < GH ? 'goal' : 'miss'; return true; } return false;
    } });
    if (!out && P.t > 2.2) out = 'miss'; if (!out) { if (!P.so && P.t > .3 && b.vx * s < 0) { P.ph = 'done'; this.penOpen(); } return; }
    P.res = out; P.ph = 'done'; P.t = 0; if (out === 'save') { this.stats[gk.team].save++; this.on('save', gk); }
    if (P.so) { if (out === 'goal') { b.inNet = true; } this.pens.r[P.team].push(out === 'goal' ? 1 : 0); this.pens.n[P.team]++; this.on('penRes', { out, team: P.team }); this.anim(P.k, out === 'goal' ? AN.party : AN.sad); }
    else if (out === 'goal') { b.last = P.k; this.state = 'play'; this.goal(s); } else { b.kind = 'loose'; this.penOpen(); if (out === 'miss') this.lines(); }
  }
  penOpen() { this.ball.kind = 'loose'; this.ball.flags = null; this.ball.passBy = null; this.setState('play'); this.pen.k.cd = .4; this.path = this.predict(); this.tick = 0; }
  penNext() {
    this.ball.inNet = false; const P = this.pens, [a, c] = P.r, sa = a.reduce((x, y) => x + y, 0), sc = c.reduce((x, y) => x + y, 0), la = Math.max(0, 5 - a.length), lc = Math.max(0, 5 - c.length); let w = -1;
    if (a.length < 5 || c.length < 5 || a.length !== c.length) { if (a.length <= 5 && c.length <= 5) { if (sa > sc + lc) w = 0; if (sc > sa + la) w = 1; } } else if (sa !== sc) w = sa > sc ? 0 : 1;
    if (w >= 0) { P.over = true; P.win = w; P.s = [sa, sc]; this.setState('end'); this.on('end'); return; } P.turn = 1 - P.turn; this.nextPen();
  }
  refMove(h) { const r = this.ref, b = this.ball; const tx = clamp(b.x * .85 - 4, -42, 42), tz = clamp(b.z * .6 + (b.z > 0 ? -9 : 9), -28, 28), dx = tx - r.x, dz = tz - r.z, d = hyp(dx, dz), v = d > 3 ? Math.min(6.5, d * .8) : 0; r.vx += ((d ? dx / d * v : 0) - r.vx) * Math.min(1, h * 5); r.vz += ((d ? dz / d * v : 0) - r.vz) * Math.min(1, h * 5); r.x += r.vx * h; r.z += r.vz * h; r.sp = hyp(r.vx, r.vz); r.ph += r.sp * h * 6.283 / (1.3 + .34 * r.sp); const a = r.sp > .8 ? Math.atan2(r.vx, r.vz) : Math.atan2(b.x - r.x, b.z - r.z); r.rot += clamp(angd(a, r.rot), -7 * h, 7 * h); }
  get winner() { if (this.pens && this.pens.over) return this.pens.win; return this.score[0] === this.score[1] ? -1 : this.score[0] > this.score[1] ? 0 : 1; }
}
let FORMATIONS, NUMBERS;
if (typeof module !== 'undefined') { const d = require('./data.js'); FORMATIONS = d.FORMS; NUMBERS = d.NUMS; module.exports = { Match, AN, DIFF, stepBall }; }
else { FORMATIONS = FORMS; NUMBERS = NUMS; }
