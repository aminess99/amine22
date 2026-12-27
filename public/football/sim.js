/* محرك المباراة: لا يعتمد على الرسم، ويمكن تشغيله في Node للاختبار.
   x على طول الملعب، z على عرضه، y للأعلى. الوحدة متر وثانية. */
const PL = 52.5, PW = 34, GW = 3.66, GH = 2.44, BR = .11, GRAV = 9.8, ROLL = 2.4;
const clamp = (v, a, b) => v < a ? a : v > b ? b : v;
const hyp = Math.hypot;
const rnd = (a, b) => a + Math.random() * (b - a);
const gauss = () => (Math.random() + Math.random() + Math.random() - 1.5) * 1.15;
const angd = (a, b) => { let d = (a - b) % (Math.PI * 2); if (d > Math.PI) d -= Math.PI * 2; if (d < -Math.PI) d += Math.PI * 2; return d; };
const AN = { run: 0, kick: 1, slide: 2, dive: 3, head: 4, party: 5, throwin: 6, hold: 7, poke: 8, fall: 9, spin: 10, sad: 11, cut: 12, hop: 13, bump: 14, knee: 15 };
const ANLEN = [0, .5, .95, 1.25, .7, 99, 99, 99, .4, 1.1, .5, 99, .36, .52, .46, 99];
/* لحظة ملامسة القدم للكرة وطول الحركة: 0 تمريرة بباطن القدم، 1 تسديدة، 2 كرة مرفوعة */
const HIT = [.13, .2, .18], KLEN = [.44, .64, .58], SLEN = [.52, .56, .46, .5];
const DIFF = [
  { n: 'سهل', spd: .9, react: .42, tack: .45, think: 1.7, err: 1.7, press: 3.2, loose: 2 },
  { n: 'عادي', spd: .96, react: .35, tack: .7, think: 1.3, err: 1.3, press: 2.3, loose: 1.65 },
  { n: 'صعب', spd: 1, react: .25, tack: 1, think: 1, err: 1, press: 1.4, loose: 1.15 },
  { n: 'أسطوري', spd: 1.035, react: .17, tack: 1.25, think: .75, err: .8, press: 1, loose: 1 },
];

/* ---------- فيزياء الكرة ----------
   سحب الهواء ∝ مربع السرعة، قوة ماغنوس من الدوران (wx, wy, wz)، ارتداد باحتكاك يبادل الدوران والسرعة، انزلاق ثم دحرجة. كرة جوفاء: I = ⅔ m r² */
const DRAG = .0105, MAG = .0042, MU = .42, SKID = 3.6;
const spinOf = (vx, vz, top, side) => { const l = hyp(vx, vz) || 1; return { wx: vz / l * top, wy: side || 0, wz: -vx / l * top }; };
const STRIDE = v => v < 1.5 ? 1.34 : v < 3.6 ? 1.34 + (v - 1.5) * .552 : v < 5.8 ? 2.5 + (v - 3.6) * .4545 : 3.5 + (Math.min(v, 9) - 5.8) * .375;
function stepBall(b, h, hooks) {
  const n = Math.max(1, Math.ceil(hyp(b.vx, b.vy, b.vz) * h / .12)), k = h / n;
  for (let i = 0; i < n; i++) {
    const air = b.y > BR + .005 || b.vy > 0, v = hyp(b.vx, b.vy, b.vz), { wx, wy, wz } = b;
    if (v > .02) {
      const c = Math.min(.5, (DRAG + (v < 14 ? (14 - v) * .0006 : 0)) * v * k), m = MAG * k, vx = b.vx, vy = b.vy, vz = b.vz;
      b.vx += -vx * c + (wy * vz - (air ? wz * vy : 0)) * m; b.vz += -vz * c + ((air ? wx * vy : 0) - wy * vx) * m; if (air) b.vy += -vy * c + (wz * vx - wx * vz) * m;
      /* كرة قوية بلا دوران تتذبذب */
      if (air && b.knuck && v > 17) { const w = Math.sin(b.x * .55 + b.knuck) * b.knuck2 * k / v; b.vx -= vz * w; b.vz += vx * w; }
    }
    if (air) b.vy -= GRAV * k; b.wy *= 1 - .35 * k;
    b.x += b.vx * k; b.y += b.vy * k; b.z += b.vz * k;
    if (b.y <= BR) {
      b.y = BR; const ux = b.vx + b.wz * BR, uz = b.vz - b.wx * BR, u = hyp(ux, uz);
      if (b.vy < -.9) {
        const e = clamp(.66 - .012 * -b.vy, .4, .62), J = Math.min(MU * (1 + e) * -b.vy, .4 * u), jx = u ? -J * ux / u : 0, jz = u ? -J * uz / u : 0;
        if (hooks) hooks.bounce(); b.vy *= -e; b.vx = (b.vx + jx) * .965; b.vz = (b.vz + jz) * .965; b.wz += 1.5 * jx / BR; b.wx -= 1.5 * jz / BR; b.wy *= .75; b.knuck = 0;
      } else {
        b.vy = 0; b.knuck = 0;
        if (u > .12) { const J = Math.min(SKID * k, .4 * u), jx = -J * ux / u, jz = -J * uz / u; b.vx += jx; b.vz += jz; b.wz += 1.5 * jx / BR; b.wx -= 1.5 * jz / BR; }
        const q = hyp(b.vx, b.vz), d = Math.max(0, q - ROLL * k); if (q > 0) { b.vx *= d / q; b.vz *= d / q; } if (u <= .12) { b.wz = -b.vx / BR; b.wx = b.vz / BR; } b.wy *= 1 - 1.5 * k;
      }
    }
    if (hooks && hooks.sub(k)) return;
  }
}
/* سرعة تمريرة أرضية تصل بعد d بسرعة ve */
const rollV = (d, ve) => { const c = .0145, a = ROLL / c; return Math.sqrt((ve * ve + a) * Math.exp(2 * c * d) - a); };
/* يحل اتجاه الركلة بالمحاكاة: كرة بسرعة أفقية v تمر بالنقطة (x, y, z) مع حساب السحب والدوران */
function aimBall(b0, x, y, z, v, top, side) {
  const dx = x - b0.x, dz = z - b0.z, d = hyp(dx, dz) || .1, fx = dx / d, fz = dz / d; let t = d / v, vy = (y - b0.y + GRAV * t * t / 2) / t, lat = 0;
  for (let i = 0; i < 7; i++) {
    const vx = fx * v - fz * lat, vz = fz * v + fx * lat, b = { x: b0.x, y: b0.y, z: b0.z, vx, vy, vz, ...spinOf(vx, vz, top, side) }; let T = 0, B = 0; const H = { bounce() { B = 1; }, sub: () => 0 };
    while (T < 4 && (b.x - b0.x) * fx + (b.z - b0.z) * fz < d) { stepBall(b, 1 / 90, H); T += 1 / 90; }
    const el = (b.z - b0.z) * fx - (b.x - b0.x) * fz; lat -= el / T; if (B && y < .35) { vy = Math.min(vy, .5); } else vy += clamp((y - b.y) / T, -4, 4); if (Math.abs(el) < .02 && (B || Math.abs(y - b.y) < .02)) break;
  }
  return [fx * v - fz * lat, vy, fz * v + fx * lat];
}
/* كرة مرفوعة تهبط عند النقطة بارتفاع y بعد زمن t */
function loftBall(b0, x, y, z, t, top) {
  const dx = x - b0.x, dz = z - b0.z, d = hyp(dx, dz) || .1, fx = dx / d, fz = dz / d; let v = d / t * 1.1, vy = (y - b0.y + GRAV * t * t / 2) / t;
  for (let i = 0; i < 8; i++) {
    const b = { x: b0.x, y: b0.y, z: b0.z, vx: fx * v, vy, vz: fz * v, ...spinOf(fx, fz, top, 0) }; let T = 0, B = 0; const H = { bounce() { B = 1; }, sub: () => B };
    while (T < 5 && !B && (b.vy > 0 || b.y > Math.max(y, BR + .01))) { stepBall(b, 1 / 90, H); T += 1 / 90; }
    const g = (b.x - b0.x) * fx + (b.z - b0.z) * fz; v *= clamp(d / (g || .1), .6, 1.6); vy += clamp((t - T) * GRAV / 2, -3, 3); if (Math.abs(g - d) < .1 && Math.abs(t - T) < .03) break;
  }
  return [fx * v, vy, fz * v];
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
        stam: 1, cd: 0, stun: 0, think: 0, run: 0, wx: 0, wz: 0, ws: 0, dd: 0, yel: 0, off: false, dive: null, holdT: 0, tried: -1, mass: 71 + (i ? ln === 'df' ? 8 : ln === 'mf' ? 1 : 4 : 11) + rnd(-4, 5), mv: 0, call: 0, look: false, tx: 0, tz: 0, tv: 1, role: '', mark: null,
      });
    }
    this.ref = { id: 22, ref: true, x: 0, y: 0, z: 8, vx: 0, vz: 0, rot: 0, ph: 0, sp: 0, an: 0, at: 0, side: 1 };
    this.ball = { x: 0, y: BR, z: 0, vx: 0, vy: 0, vz: 0, wx: 0, wy: 0, wz: 0, knuck: 0, knuck2: 0, owner: null, last: null, lastTeam: 0, kind: '', target: null, kick: 0, flags: null };
    this.inp = { x: 0, z: 0, sx: 0, sy: 0, mag: 0, sprint: false, press: false, double: false };
    this.tm = [0, 1].map(() => ({ L: -30, runT: 1, lost: 9, brain: 0 })); this.has = -1; this.hasT = 0; this.pathAge = 0;
    this.buf = null; this.ctl = this.human < 0 ? null : this.pl[this.human * 11 + 9]; this.ctlT = 0;
    this.path = []; this.tick = 0; this.state = 'idle'; this.st = 0; this.sp = null; this.first = Math.random() < .5 ? 0 : 1;
    this.excite = 0; this.pens = null;
    if (!this.cfg.lazy) this.begin();
  }
  begin() { if (this.cfg.solo) this.startSolo(); else if (this.cfg.shoot) this.startShootout(); else this.kickoff(this.first); }
  /* التدريب: لاعب واحد وكرة وملعب، بلا خصوم ولا وقت */
  startSolo() { for (const p of this.pl) if (p !== this.ctl) { p.off = true; p.x = 0; p.z = -60; } this.has = 0; this.place(this.ctl, 8, 0, Math.PI / 2); this.soloBall(); }
  soloBall() { const p = this.ctl; if (Math.abs(p.x) > PL - 4 || Math.abs(p.z) > PW - 3) this.place(p, clamp(p.x, 4 - PL, PL - 12), clamp(p.z, 4 - PW, PW - 4), Math.PI / 2); this.resetBall(p.x + Math.sin(p.rot) * .9, p.z + Math.cos(p.rot) * .9); Object.assign(this.ball, { last: p, lastTeam: 0, inNet: false, kind: 'loose' }); p.cd = 0; this.tick = 0; this.setState('play'); this.on('soloBall'); }
  soloEnd(goal) { this.ball.owner = null; this.ball.inNet = goal; if (goal) this.score[0]++; this.setState('solo'); this.on('soloEnd', goal); }
  formOf(t) { return FORMATIONS[this.cfg.forms[t]] || FORMATIONS['4-3-3']; }
  act(t) { const r = []; for (let i = t * 11; i < t * 11 + 11; i++) if (!this.pl[i].off) r.push(this.pl[i]); return r; }
  gkOf(t) { return this.pl[t * 11]; }
  get min() { return (this.half - 1) * 45 + this.t / this.cfg.half * 45; }
  mult(p) { return p.team === this.human || this.human < 0 ? 1 : this.D.spd; }
  top(p) { return (6.9 + p.pace * 1.5) * this.mult(p) * (.88 + .12 * p.stam); }
  anim(p, a, side) { p.an = a; p.at = 0; p.mv = 0; if (a !== AN.kick) p.wind = null; if (side) p.side = side; }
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
  place(p, x, z, rot) { p.x = x; p.z = z; p.y = 0; p.vx = p.vz = p.sp = 0; p.an = 0; p.at = 0; p.stun = 0; p.cd = 0; p.dive = null; p.run = 0; p.runTo = null; p.wind = null; p.face = null; p.mark = null; p.role = ''; p.call = 0; p.look = false; p.tx = p.qx = x; p.tz = p.qz = z; if (rot !== undefined) p.rot = rot; }

  /* ---------- الحالات ---------- */
  setState(s) { this.state = s; this.st = 0; }
  resetBall(x, z) { Object.assign(this.ball, { x, y: BR, z, vx: 0, vy: 0, vz: 0, wx: 0, wy: 0, wz: 0, knuck: 0, owner: null, kind: '', target: null, flags: null }); this.path = []; }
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
    if (p.team === this.human && target && target.i) { this.ctl = target; this.ctlT = 0; }
    this.path = this.predict(); this.on('kick', { p, kind, pow: hyp(vx, vz) });
  }
  strike(p, mv, ang, fn) {
    if (this.state !== 'play' || p.an === AN.hold) { fn(); return; } if (p.wind) return;
    const d = [.07, .13, .11][mv]; this.anim(p, AN.kick); p.mv = mv; p.at = HIT[mv] - d; p.wind = { t: d, fn }; if (ang !== null) { p.face = ang; p.faceT = d + .2; }
  }
  windUp(p, h) {
    const w = p.wind; if (this.ball.owner !== p || p.stun > 0) { p.wind = null; return; }
    if ((w.t -= h) <= 0) { p.wind = null; p.wound = true; w.fn(); p.wound = false; }
  }
  pressure(p) { return this.near(p.x, p.z, this.act(1 - p.team))[1]; }
  pickTarget(p, ax, az, ideal, through, cone = 1.05) {
    const s = this.dir[p.team], line = this.offLine(p.team); const foes = this.act(1 - p.team).slice(1); let best = null, bs = 1e9; const a0 = Math.atan2(ax, az);
    for (const m of this.act(p.team)) {
      if (m === p) continue; const dx = m.x - p.x, dz = m.z - p.z, d = hyp(dx, dz); if (d < 3 || d > 48) continue;
      const a = Math.abs(angd(Math.atan2(dx, dz), a0)); if (a > cone) continue;
      let v = a * 20 + Math.abs(d - ideal) * .38; if (!m.i) v += 14; if (m.x * s > line + .4) v += 12; if (m.call > 0) v -= 2; if (through && m.run > 0 && m.runTo) v -= 5; if (through) v -= m.base[0] * 6; v += clamp(1.7 - this.lane(p.x, p.z, m.x + m.vx * d / 17, m.z + m.vz * d / 17, foes), 0, 2.4) * 6;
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
      if (type === 'through') {
        if (m.run > 0 && m.runTo) { const rx = m.runTo[0] - m.x, rz = m.runTo[1] - m.z, l = hyp(rx, rz) || 1, g = clamp(d0 * .42, 5.5, Math.max(6, Math.min(13, l + 2))); tx = m.x + rx / l * g; tz = m.z + rz / l * g; }
        else { const g = clamp(d0 * .32, 5, 10); tx += s * g + (ax || 0) * 2; tz += (az || 0) * 3; }
        tx = clamp(tx, -PL + 2.5, PL - 2.5); m.run = 2; m.runTo = [tx, tz]; m.role = 'run'; m.call = 0; }
      tx = clamp(tx, -PL + 1, PL - 1); tz = clamp(tz, -PW + .8, PW - .8);
    } else { tx = p.x + ax * ideal; tz = p.z + az * ideal; }
    let dx = tx - b.x, dz = tz - b.z, d = hyp(dx, dz) || 1;
    const e = gauss() * (1.12 - p.pas) * (type === 'lob' ? .22 : .16) * (this.pressure(p) < 1.6 ? 1.6 : 1) * (p.team === this.human ? .8 : 1), c = Math.cos(e), n = Math.sin(e);
    [dx, dz] = [(dx * c - dz * n) / d, (dx * n + dz * c) / d];
    if (thr) { d = Math.min(d, 24); b.y = 2; const [vx, vy, vz] = loftBall(b, b.x + dx * d, .8, b.z + dz * d, clamp(d / 13, .5, 1.5), -8); this.kick(p, vx, vy, vz, 'lob', m, -8); return; }
    if (type === 'lob') { d = clamp(d, 8, 55); const box = m && (PL - tx * s) < 16 && Math.abs(tz) < 14, [vx, vy, vz] = loftBall(b, b.x + dx * d, box && d > 13 ? 1.75 : BR, b.z + dz * d, clamp(d / 17.5, .85, 2.6), -22); this.kick(p, vx, vy, vz, 'lob', m, -22); return; }
    const v = Math.min(25, rollV(d, type === 'through' ? 4.4 : 9.2)); this.kick(p, dx * v, 0, dz * v, 'pass', m, v / BR * .75);
  }
  shoot(p, pow, az, kind) {
    const s = this.dir[p.team], b = this.ball, gx = PL * s, d = hyp(gx - b.x, b.z), gk = this.gkOf(1 - p.team), human = p.team === this.human;
    let z = az !== null && Math.abs(az) > .2 ? az * 3.35 : (gk.z > (b.z * .1) ? -1 : 1) * 2.7;
    let y = .25 + Math.pow(pow, 1.5) * 2.05;
    /* الجسم المائل عن الهدف والجري والتعب والضغط والقوة الزائدة: كلها تقلل الدقة، والأول يقلل السرعة أيضاً */
    const off = kind === 'head' || this.state === 'set' ? 0 : Math.abs(angd(Math.atan2(gx - b.x, z - b.z), p.rot)) / Math.PI, run = kind === 'head' ? 0 : p.sp / 9;
    const e = (.65 + d * .085) * (1.5 - p.sho) * (this.pressure(p) < 1.4 ? 1.45 : 1) * (.82 + 2.6 * Math.pow(Math.max(0, pow - .45), 1.7)) * (1 + off * 1.3 + run * .22 + (1 - p.stam) * .35) * (human || this.human < 0 ? .95 : this.D.err);
    const v = (kind === 'head' ? 13 + 5 * pow : (16 + 18 * pow) * (.86 + .16 * p.sho)) * (1 - off * .42);
    /* قوة متوسطة: لف جانبي حول الحارس. قوة عالية: دوران أمامي يهبط بالكرة، أو كرة بلا دوران */
    const placed = kind !== 'head' && pow < .72 && d > 9, hard = kind !== 'head' && pow > .72, knuck = hard && d > 19 && Math.random() < .3;
    const side = kind === 'head' ? 0 : -clamp(-z / 3.4 + b.z / 16, -1, 1) * s * (placed ? 66 : 18) * (knuck ? 0 : 1), top = kind === 'head' ? 0 : hard ? (knuck ? 0 : 26) : y < .5 ? 20 : -6;
    y = Math.max(.12, y + (pow > .92 ? rnd(0, 1.2) : 0)); let [vx, vy, vz] = aimBall(b, gx, y, z, v, top, side);
    const ea = gauss() * e / d, eu = gauss() * e * .55 / d, c = Math.cos(ea), n = Math.sin(ea); [vx, vz] = [vx * c - vz * n, vx * n + vz * c]; vy = Math.max(.25, vy + eu * v);
    this.stats[p.team].shots++; this.kick(p, vx, vy, vz, kind || 'shot', null, top, side); if (knuck) { b.knuck = rnd(.1, 6.2); b.knuck2 = rnd(3, 6); }
    b.isShot = b.kick; this.path = this.predict();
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
    if (p.wind) return;
    let { x, z, mag } = this.inp; if (mag < .25) { x = Math.sin(this.state === 'set' ? this.sp.aim : p.rot); z = Math.cos(this.state === 'set' ? this.sp.aim : p.rot); }
    const l = hyp(x, z) || 1; x /= l; z /= l;
    const set = this.state === 'set' ? this.sp.type : '';
    if (a === 'shoot') {
      const far = hyp(PL * this.dir[p.team] - this.ball.x, this.ball.z);
      if (set === 'throw' || set === 'kickoff') this.pass(p, x, z, pow, 'pass');
      else if (set === 'goalkick' || p.an === AN.hold || far > 42) this.strike(p, 2, Math.atan2(x, z), () => this.pass(p, x, z, .9, 'lob'));
      else { const az = this.inp.mag > .25 ? z : null; this.strike(p, 1, null, () => this.shoot(p, pow, az)); }
    }
    else if (a === 'skill') this.skill(p, x, z);
    else if (a === 'pass' || a === 'through' || a === 'lob') this.strike(p, a === 'lob' ? 2 : 0, null, () => this.pass(p, x, z, pow, a));
  }
  skill(p, x, z) {
    if (p.skillCd > 0 || p.an === AN.hold || p.wind) return; p.skillCd = 1.9; const rel = x === undefined ? 0 : angd(Math.atan2(x, z), p.rot), A = Math.abs(rel);
    const mv = A > 2.1 ? 3 : A > .55 ? 2 : p.sp > 3 && Math.random() < .7 ? 1 : 0; this.anim(p, AN.spin, A > .2 ? Math.sign(rel) : Math.random() < .5 ? 1 : -1); p.mv = mv;
    if (mv === 3) { p.vx *= .35; p.vz *= .35; } if (mv > 1) { p.face = p.rot + rel; p.faceT = .35; }
    const [o, d] = this.near(p.x, p.z, this.act(1 - p.team).slice(1));
    p.boost = .6; if (o && d < 2.8 && Math.random() < .45 + (p.dri - o.def) * 1.5) { o.stun = .7; this.anim(o, mv === 2 ? AN.bump : AN.poke, -p.side); } this.on('skill');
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
      if (this.t >= this.cfg.half && !this.cfg.solo) { const bx = Math.abs(this.ball.x); if (bx < 30 || this.t > this.cfg.half * 1.07) { this.endHalf(); return; } }
      this.think(h); this.play(h);
    } else if (this.state === 'dead') {
      const L = this.pend.type === 'throw' ? .9 : this.pend.type === 'freekick' || this.pend.type === 'pen' ? 1.9 : 1.3;
      stepBall(this.ball, h, { bounce() { }, sub: () => this.net() }); this.idle(h);
      if (!this.cut && this.st > L - .28) { this.cut = true; this.on('cut'); }
      if (this.st > L) { for (const p of this.pl) if (p.sent) { p.off = true; p.sent = false; p.x = 0; p.z = -60; } this.arrange(); }
    } else if (this.state === 'set') this.doSet(h);
    else if (this.state === 'goal') this.party(h);
    else if (this.state === 'solo') { stepBall(this.ball, h, { bounce() { }, sub: () => this.net() }); this.userMove(this.ctl, h); this.move(this.ctl, h); if (this.st > 1.5) this.soloBall(); }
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
    if (!b.owner) { this.path = this.predict(); this.pathAge = 0; }
    this.chase = [0, 1].map(t => {
      let best = null, bt = 1e9, sec = null, s2 = 1e9;
      for (const p of this.act(t)) {
        if (p.stun > 0 || !p.i && (b.owner || !this.inBox(b, t))) continue; let v;
        if (b.owner) { const s = this.dir[t]; const d = hyp(p.x - b.x, p.z - b.z); v = d / 7 + (p.x * s > b.x * s + .5 ? .5 : 0) + (p.ln === 'df' && d > 9 ? .4 : 0) - (this.last && this.last[t] === p ? .25 : 0); } else { p.mp = this.meet(p); v = p.mp.t; if (b.target === p) v -= 1.5; else if (b.kind === 'pass' && b.lastTeam !== t && (b.t0 || 0) < (t === this.human || this.human < 0 ? .22 : this.D.react * 1.1)) v += 1.4; }
        if (v < bt) { s2 = bt; sec = best; bt = v; best = p; } else if (v < s2) { s2 = v; sec = p; }
      } return [best, sec];
    }); this.last = [this.chase[0][0], this.chase[1][0]];
    /* من يملك الكرة؟ ومنذ متى؟ */
    const has = b.owner ? b.owner.team : b.kind === 'loose' && this.chase[0][0] && this.chase[1][0] ? ((this.chase[0][0].mp?.t ?? 9) + (this.has === 0 ? -.35 : 0) < (this.chase[1][0].mp?.t ?? 9) + (this.has === 1 ? -.35 : 0) ? 0 : 1) : b.lastTeam;
    if (has !== this.has && !b.owner && this.has >= 0 && (this.flip = (this.flip || 0) + 1) < 3) { /* كرة مشتركة: لا يتسرع أحد */ } else if (has !== this.has) { this.flip = 0; this.has = has; this.hasT = 0; for (const p of this.pl) { p.run = 0; p.runTo = null; p.call = 0; p.mark = null; } } else { this.flip = 0; this.hasT += .1; }
    this.turn = 1 - (this.turn || 0); for (const t of [0, 1]) if (t === this.turn || this.hasT < .15 || this.st < .15) this.brain(t);
    if (this.human >= 0) {
      this.ctlT += .1;
      if (b.owner && b.owner.team === this.human) { if (this.ctl !== b.owner) { this.ctl = b.owner; this.ctlT = 0; } }
      else if (!this.ctl || this.ctl.off || !this.ctl.i || this.ctlT > 1.1 && b.target !== this.ctl) {
        const c = this.ctl, n = this.chase[this.human][0]; if (n && n.i && n !== c && (!c || c.off || !c.i || hyp(c.x - b.x, c.z - b.z) > hyp(n.x - b.x, n.z - b.z) + (b.owner ? 7 : 2.5))) { this.ctl = n; this.ctlT = 0; }
      }
    }
  }
  /* ---------- عقل الفريق ----------
     يوزع الأدوار خمس مرات في الثانية: مهاجمون يطلبون الكرة ويهربون خلف الدفاع ويفتحون زوايا التمرير،
     ومدافعون يضغطون ويغطون ويراقبون ويتحركون كخط واحد. */
  brain(t) {
    const b = this.ball, s = this.dir[t], own = b.owner, c = own || (b.target && !b.target.off ? b.target : b), all = this.act(t).filter(p => p.i && p !== c), foes = this.act(1 - t);
    if (this.has === t) this.attack(t, s, c, all, foes); else this.defend(t, s, c, all, foes);
  }
  put(p, x, z, v, role) { p.tx = clamp(x, -PL + 2, PL - 1.5) * this.dir[p.team]; p.tz = clamp(z, -PW + 1.2, PW - 1.2); p.tv = v; p.role = role; }
  /* أفضل بقعة قريبة: بعيدة عن الخصوم، وخط التمرير إليها مفتوح، ولا يزاحم زميلاً */
  space(p, pts, c, foes, plan, s, line, near) {
    let best = null, bv = -99; const cur = [p.tx * s, p.tz];
    for (const q of p.role === near ? pts.concat([cur]) : pts) {
      const lx = Math.min(q[0], line - .6), z = clamp(q[1], -PW + 1.5, PW - 1.5), x = lx * s, d = hyp(x - c.x, z - c.z); let v = Math.min(7, this.near(x, z, foes)[1]) * .5 + clamp(this.lane(c.x, c.z, x, z, foes), -1, 2.6) * .9 - (q[2] || 0) - hyp(x - p.x, z - p.z) * .07 + lx * .012;
      for (const m of plan) { const e = hyp(m.tx - x, m.tz - z); if (e < 10) v -= (10 - e) * .42; } if (d < 6) v -= (6 - d) * .6; if (q === cur) v += .75; if (v > bv) { bv = v; best = [lx, z]; }
    } return best;
  }
  attack(t, s, c, all, foes) {
    const T = this.tm[t], b = this.ball, own = b.owner, lx = c.x * s, line = this.offLine(t), side = Math.sign(c.z) || 1, plan = [], left = new Set(all), nd = this.near(c.x, c.z, foes)[1], D = this.human < 0 || t === this.human ? 1 : this.D.think;
    const put = (p, x, z, v, role) => { this.put(p, x, z, v, role); plan.push(p); left.delete(p); }; T.runT -= .2;
    /* 1. ملء منطقة الجزاء عند العرضيات: القائم القريب، البعيد، نقطة الجزاء، وقوس المنطقة للكرة المرتدة */
    if (lx > 24 && Math.abs(c.z) > 9) {
      const cut = lx > 45, spots = [[46.5, side * 3.4], [45.5, -side * 5.2], [41, side * .4], [34.5, -side * 5]].map(([x, z]) => [Math.min(cut ? Math.min(x, lx - 1.2) : x, line - .5), z]);
      const pool = all.filter(p => p.ln !== 'df' && !(Math.abs(p.base[1]) > .6 && Math.sign(p.base[1]) === side));
      for (const q of spots) { let w = null, wd = 34; for (const p of pool) if (left.has(p)) { const d = hyp(q[0] * s - p.x, q[1] - p.z) - (p.role === 'box' ? 3 : 0) - (p.ln === 'fw' ? 6 : 0); if (d < wd) { wd = d; w = p; } } if (w) { put(w, q[0], q[1] + Math.sin(this.t * 1.7 + w.id) * 1.3, 1, 'box'); if (this.near(w.x, w.z, foes)[1] > 2.4 && Math.random() < .12) w.call = .9; } }
    }
    /* 2. الظهير ينطلق خارج زميله على الخط */
    const fb = all.find(p => p.ln === 'df' && Math.abs(p.base[1]) > .6 && Math.sign(p.base[1]) === side);
    if (fb && left.has(fb) && lx > -6 && lx < 43 && Math.abs(c.z) > 12 && c.ln !== 'df' && this.hasT > 1.2 && fb.stam > .35) { const inside = Math.abs(c.z) > 27; put(fb, Math.min(lx + 9, line - .5), inside ? side * 19 : side * 31, 1, 'over'); if (fb.x * s > lx - 1 && this.near(fb.x, fb.z, foes)[1] > 4 && Math.random() < .25) fb.call = 1; }
    /* 3. الهروب خلف الدفاع: يختار الثغرة الأوسع ويبقى على خط التسلل حتى تُلعب الكرة */
    for (const p of all) if (left.has(p) && p.run > 0 && p.runTo) { p.role = 'run'; plan.push(p); left.delete(p); p.tx = p.runTo[0]; p.tz = p.runTo[1]; }
    const ready = own && own.team === t && (nd > 2.4 || Math.cos(angd(own.rot, s > 0 ? Math.PI / 2 : -Math.PI / 2)) > .3 && nd > 1.5);
    if (ready && line < 42 && lx > -20 && T.runT <= 0 && !own.wind) {
      let w = null, wv = 1.1, to = null;
      for (const p of left) { if (p.ln === 'df' || p.stam < .3) continue; const px = p.x * s, d = hyp(p.x - c.x, p.z - c.z); if (line - px > 13 || px > line + .3 || d > 36 || d < 6) continue;
        for (const dz of [-11, -6, 0, 6, 11]) { const x = Math.min(line + 11, 49), z = clamp(p.z + dz, -29, 29); let v = Math.min(9, this.near(x * s, z, foes.slice(1))[1]) * .3 + clamp(this.lane(c.x, c.z, x * s, z, foes.slice(1)), -1, 2) * .7 + (p.ln === 'fw' ? .7 : 0) + p.pace - Math.abs(z) * .02 - Math.abs(dz) * .03; if (v > wv) { wv = v; w = p; to = [x * s, z]; } } }
      if (w) { w.run = rnd(1.7, 2.5); w.runTo = to; w.call = 1.4; put(w, to[0] * s, to[1], 1, 'run'); w.tx = to[0]; T.runT = rnd(1.5, 2.8) * D; }
    }
    /* 4. مثلثات حول حامل الكرة: أقرب ثلاثة يفتحون زوايا */
    const wide = p => Math.abs(p.base[1]) > .6 && p.ln !== 'df', nearest = [...left].filter(p => p.base[0] > -.66 || lx < -18).map(p => [hyp(p.x - c.x, p.z - c.z) + (wide(p) && Math.sign(p.base[1]) !== side ? 14 : 0) + (p.ln === 'df' ? 6 : 0) - (p.role === 'sup' ? 4 : 0), p]).filter(q => q[0] < 27).sort((x, y) => x[0] - y[0]).slice(0, 3);
    for (const [, p] of nearest) {
      const pts = [], a0 = Math.atan2(p.x * s - lx, p.z - c.z); for (const da of [-.7, -.35, 0, .35, .7]) for (const R of nd < 3 ? [10, 14] : [13, 18]) { const a = a0 + da; pts.push([lx + Math.sin(a) * R, c.z + Math.cos(a) * R, Math.abs(da) * .3]); }
      const q = this.space(p, pts, c, foes, plan, s, line, 'sup'), open = this.near(p.x, p.z, foes)[1]; put(p, q[0], q[1], nd < 3 ? .95 : .8, 'sup'); if (own && open > 3.4 && nd < 3.2 && this.lane(c.x, c.z, p.x, p.z, foes) > .8 && Math.random() < .3) p.call = .8;
    }
    /* 5. الباقون: عرض الملعب، وعمق، وحماية خلفية */
    for (const p of [...left]) {
      const [ax, az] = this.anchor(p, true); let x = ax * s, z = az;
      if (p.ln === 'df') { x = Math.min(x, lx - 9 > -30 ? lx - 9 : x); x = clamp(x, -42, 12); if (Math.abs(p.base[1]) < .5) { const [o] = this.near(p.x, p.z, foes.slice(1).filter(o => o.ln === 'fw')); if (o && lx > -10) { z = z * .55 + o.z * .45; x = Math.min(x, Math.max(-40, o.x * s - 3)); } } put(p, x, z, .75, 'rest'); continue; }
      if (wide(p)) z = Math.sign(p.base[1]) * (Math.sign(p.base[1]) === side || Math.abs(c.z) < 10 ? 29.5 : 19);
      const pts = [[x, z, 0], [x + 5, z, .3], [x - 5, z, .3], [x, z + 5, .3], [x, z - 5, .3], [x + 4, z - 4, .4], [x - 4, z + 4, .4]], q = this.space(p, pts, c, foes, plan, s, line, 'free'); put(p, q[0], q[1], .8, 'free');
      if (own && this.hasT > 1 && this.near(p.x, p.z, foes)[1] > 7 && Math.random() < .06) p.call = 1;
    }
  }
  defend(t, s, c, all, foes) {
    const T = this.tm[t], b = this.ball, own = b.owner, lx = c.x * s, gx = -PL * s, ch = this.chase[t], pr = ch[0], cov = ch[1], left = new Set(all), loose = this.human < 0 || t === this.human ? 1 : this.D.loose, D = this.human < 0 || t === this.human ? 1 : this.D.think;
    const nd = own ? this.near(c.x, c.z, all)[1] : 5, facing = own ? Math.cos(angd(own.rot, s > 0 ? -Math.PI / 2 : Math.PI / 2)) > .1 : true, put = (p, x, z, v, role) => { this.put(p, x, z, v, role); left.delete(p); };
    /* خط الدفاع يصعد إذا أدار حامل الكرة ظهره، ويتراجع إذا كان حراً ووجهه للمرمى */
    let L = lx * .55 - 17 + (own && !facing ? 3 : 0) - (own && facing && nd > 4.5 ? 3.5 : 0); L = clamp(Math.min(L, lx - 1.5), -45.5, 7); T.L += (L - T.L) * .4; L = T.L;
    const back3 = all.filter(p => p.ln === 'df').length < 4, zone = p => { const [bx, bz] = p.base; if (p.ln === 'df' || back3 && Math.abs(bz) > .8 && lx < -14) return [L + (Math.abs(bz) < .4 ? -.8 : 0), clamp(bz * 20 + c.z * .42, -30, 30)]; if (p.ln === 'mf') return [Math.min(L + 11 + (bx + .25) * 13, Math.max(lx + 5, L + 7)), clamp(bz * 21 + c.z * .45, -30, 30)]; return [clamp(bx * 23 + lx * .55 - 8, lx - 13, 30), clamp(bz * 21 + c.z * .4, -28, 28)]; };
    const goalDir = o => { const l = hyp(gx - o.x, o.z) || 1; return [(gx - o.x) / l, -o.z / l]; }, ballDir = o => { const l = hyp(b.x - o.x, b.z - o.z) || 1; return [(b.x - o.x) / l, (b.z - o.z) / l]; };
    /* هل يستحق الأمر الضغط؟ على الخط، أو ظهره للمرمى، أو لمسة ثقيلة، أو استلم الآن، أو فقدنا الكرة للتو في ملعبهم */
    const lost = this.hasT < 2 && lx > 2; T.trig = !!own && (Math.abs(c.z) > 26 || !facing || hyp(b.x - c.x, b.z - c.z) > 1.05 || lost || lx < -34);
    if (pr) { const g = goalDir(c); put(pr, (c.x + g[0] * 1.5) * s, c.z + g[1] * 1.5, 1, 'press'); }
    /* المغطي خلف الضاغط من جهة العمق */
    if (cov && left.has(cov) && own) { const g = goalDir(c), k = lx < -34 ? 3 : 5.2; put(cov, (c.x + g[0] * k) * s, c.z + g[1] * k - Math.sign(c.z) * 1.4, .95, 'cover'); }
    /* المراقبة: كل خصم خطير له مدافع واحد */
    const th = foes.filter(o => o.i && o !== c && o.x * s < L + 27).sort((x, y) => x.x * s + Math.abs(x.z) * .25 - (y.x * s + Math.abs(y.z) * .25));
    for (const o of th) {
      const ox = o.x * s; let w = null, wv = 13.5; for (const p of left) { if (p.ln === 'fw' && !lost) continue; const z = zone(p); let v = hyp(z[0] - ox, z[1] - o.z) * .6 + hyp(p.x - o.x, p.z - o.z) * .45; if (p.mark === o.id) v -= 3; if (p.ln === 'mf' && ox < L + 5) v += 3; if (p.ln === 'df' && ox > L + 13) v += 6; if (v < wv) { wv = v; w = p; } }
      if (!w) continue; w.mark = o.id; const g = goalDir(o), q = ballDir(o), box = ox < -33, away = o.vx * s < -5.6, k = (lost ? 1 : box ? 1.1 : 2.7) * loose, m = lost ? 1.4 : .7, z = zone(w); let W = (box || away ? .92 : ox < L + 7 ? .62 : .38) / Math.sqrt(loose); if (lost && hyp(o.x - c.x, o.z - c.z) < 16) W = .95;
      let x = z[0] + ((o.x + g[0] * k + q[0] * m ) * s - z[0]) * W, zz = z[1] + (o.z + g[1] * k + q[1] * m - z[1]) * W; if (w.ln === 'df' && !away && !box) x = Math.max(x, L - 1.2); if (w.ln === 'df' && away) x = Math.min(x, ox - .8); put(w, x, zz, box || away || lost ? .96 : .7, 'mark');
    }
    /* البقية يقفون في خطوط التمرير ويغلقون المساحات */
    for (const p of [...left]) {
      p.mark = null; let [x, z] = zone(p); if (p.ln === 'mf' && own) { let g = null, gv = 99; for (const o of th) { const v = o.x * s + Math.abs(o.z) * .3, d = hyp(p.x - o.x, p.z - o.z); if (d < 16 && v < gv) { gv = v; g = o; } } if (g) { const u = .62; x = x * .5 + (c.x + (g.x - c.x) * u) * s * .5; z = z * .5 + (c.z + (g.z - c.z) * u) * .5; x = Math.max(x, L + 3); } }
      put(p, x, z, p.ln === 'fw' ? .66 : .74, 'zone');
    }
  }
  inBox(o, t) { return o.x * this.dir[t] < -36.5 && Math.abs(o.z) < 19.8; }

  play(h) {
    const b = this.ball; b.t0 = (b.t0 || 0) + h; if (this.buf && (this.buf.t -= h) <= 0) this.buf = null;
    for (const p of this.pl) {
      if (p.off) continue; p.cd -= h; p.stun -= h; p.run -= h; p.skillCd = (p.skillCd || 0) - h; p.boost = (p.boost || 0) - h; p.call -= h; if (p.wind) { this.windUp(p, h); if (this.state !== 'play') return; }
      if (p === this.ctl && p.team === this.human && !(p.an === AN.hold && 0)) this.userMove(p, h);
      else if (!p.i) this.keeper(p, h);
      else if (b.owner === p) this.aiBall(p, h);
      else this.aiOff(p, h);
      this.move(p, h);
      if (p.an === AN.slide) this.slideHit(p);
    }
    this.bodies(h);
    if (this.state !== 'play') return;
    if (b.owner) this.carry(h); else {
      stepBall(b, h, { bounce: () => { if (Math.abs(b.vy) > 1.5) this.on('bounce', Math.abs(b.vy)); }, sub: () => this.frame() || this.lines() });
      if (this.state === 'play') { this.leap(h); this.contact(); }
    }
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
    p.cutCd = (p.cutCd || 0) - h; let tx = p.wx * p.ws, tz = p.wz * p.ws, acc = 16; const v0 = hyp(p.vx, p.vz), top = 8.6, user = p === this.ctl;
    if (p.an === AN.slide) { tx = tz = 0; acc = p.at < .4 ? 6 : 24; }
    else if (p.an === AN.dive) { acc = p.at < .55 ? 0 : 16; tx = tz = 0; }
    else if (p.an === AN.knee) { tx = tz = 0; acc = 4.2; }
    else if (p.stun > 0 || p.an === AN.fall) { tx *= .15; tz *= .15; acc = 11; }
    else if (p.an === AN.kick && p.at < HIT[p.mv] + .08) { tx *= .7; tz *= .7; }
    else {
      const dot = tx * p.vx + tz * p.vz, turn = v0 > .5 && p.ws > .5 ? Math.abs(angd(Math.atan2(tx, tz), Math.atan2(p.vx, p.vz))) : 0;
      if (p.an === AN.cut) acc = 27; else if (dot > 0 && p.ws > v0) acc = (user ? 17 : 14.5) * (1 - .58 * Math.min(1, v0 / top)); else acc = user ? 19 : 16.5;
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
      const late = b.kind === 'pass' && b.lastTeam !== T && b.t0 < (T === this.human || this.human < 0 ? .22 : this.D.react * 1.1); if (!late && (b.target === p || ch[0] === p && !(attacking && b.target && b.target.team === T) || ch[0] === p && b.t0 > 1.6)) { const q = p.mp || b; p.look = false; this.go(p, q.x, q.z, top, .12); return; }
    } else if (own.team !== T) {
      const userT = T === this.human, press = ch[0] === p || ch[1] === p && ch[0] === this.ctl;
      if (press && !(own.an === AN.hold)) {
        const gx = -PL * s, d = hyp(gx - own.x, own.z) || 1, dd = hyp(own.x - p.x, own.z - p.z);
        const far = userT && (!this.ctl || hyp(this.ctl.x - b.x, this.ctl.z - b.z) > 9 || this.inBox(own, T)), cv = ch[1] && hyp(ch[1].x - own.x, ch[1].z - own.z) < 7, tr = this.tm[T].trig, K = userT ? 1 : this.D.think;
        p.duel = (p.duel || 0) - h; if (p.duel < -(tr ? .3 : cv ? .8 : 1.5) * K - (p.wait || 0)) { p.duel = tr ? rnd(.8, 1.3) : rnd(.5, .9); p.wait = rnd(0, .4) * K; }
        const jock = Math.min(2.4, this.D.press), gap = userT ? (this.inp.double ? 0 : far ? (p.duel > 0 ? 0 : 1.7) : 4.2) : (dd > jock + 1.4 ? jock : p.duel > 0 ? 0 : Math.max(1.1, jock * .75));
        p.look = dd < 7; if (!userT && dd < 2.4 && dd > 1.2 && own.sp > 5 && Math.random() < h * .22 * this.D.tack && !this.inBox(own, T)) this.slide(p);
        const lead = .16; this.go(p, own.x + own.vx * lead + (gx - own.x) / d * gap, own.z + own.vz * lead - own.z / d * gap, top, .1); return;
      }
    } else p.look = false;
    const run = p.role === 'run' && p.run > 0, q = Math.min(1, h * (run ? 20 : p.role === 'mark' || p.role === 'cover' || p.role === 'box' ? 6 : 3)); p.qx = p.qx === undefined ? p.tx : p.qx + (p.tx - p.qx) * q; p.qz = p.qz === undefined ? p.tz : p.qz + (p.tz - p.qz) * q;
    let x = p.qx, z = p.qz;
    if (run && own && own.team === T && !own.wind) { const lim = this.offLine(T) - .35; if (x * s > lim) x = lim * s; }
    p.look = own && own.team !== T || !own && !attacking;
    const d = hyp(x - p.x, z - p.z); if (p.rest ? d < 1.7 : d < .7) { p.rest = true; p.ws = 0; return; } p.rest = false;
    this.setv(p, x - p.x, z - p.z, Math.min(top * (run ? 1 : p.tv), 1 + d * (run ? 3 : p.tv > .9 ? 1.5 : .85)));
  }

  lane(ax, az, bx, bz, foes, t) { let m = 9; const dx = bx - ax, dz = bz - az, L = dx * dx + dz * dz || 1; for (const o of foes) { const u = clamp(((o.x - ax) * dx + (o.z - az) * dz) / L, 0, 1); if (u < .04) continue; const d = hyp(ax + dx * u - o.x, az + dz * u - o.z) - u * Math.sqrt(L) / 15 * 2.6; if (d < m) m = d; } return m; }
  aiBall(p, h) {
    if (p.wind) { this.setv(p, Math.sin(p.dd), Math.cos(p.dd), p.sp); return; }
    const T = p.team, s = this.dir[T], foes = this.act(1 - T), dg = hyp(PL * s - p.x, p.z), [no, nd] = this.near(p.x, p.z, foes), top = this.top(p) * .97; p.think -= h;
    const D = this.human < 0 ? DIFF[2] : this.D;
    if (p.think <= 0) {
      p.think = rnd(.16, .34) * D.think; p.keep = (p.keep || 0) + 1;
      const wide = Math.abs(p.z) > 14, lx = p.x * s;
      if (dg < 28) {
        const ang = Math.atan2(GW, dg) * Math.max(.15, (PL - lx) / dg), clear = this.lane(p.x, p.z, PL * s, p.z * .1, foes.slice(1));
        let q = ang * 4.4 * (clear > .5 ? 1 : .5) + (dg < 13 && (PL - lx) / dg > .45 ? .6 : 0); if (dg > 24) q *= .6;
        if (Math.random() < q) { const gk = foes[0], a = (gk.z > 0 ? -1 : 1) * rnd(.55, 1.08) * (Math.random() < .8 ? 1 : -1); const pw = clamp(rnd(.35, .62) + dg * .009, .3, .88); this.strike(p, 1, Math.atan2(PL * s - p.x, a * 3 - p.z), () => this.shoot(p, pw, a)); return; }
      }
      if (wide && lx > 33 && Math.random() < .4) { const box = this.act(T).filter(m => m !== p && m.x * s > 36 && Math.abs(m.z) < 12); if (box.length) { /* عرضية: لأكثر زميل تحرراً؛ أرضية للخلف إذا كان عند خط المرمى */
          let m = null, mv = -9, mt = 'lob'; for (const q of box) { const o = this.near(q.x, q.z, foes)[1], low = this.lane(p.x, p.z, q.x, q.z, foes) > .6, v = Math.min(5, o) * .5 + (low ? 1.2 : 0) + (q.call > 0 ? .7 : 0) + rnd(0, .8); if (v > mv) { mv = v; m = q; mt = low && lx > 40 ? 'pass' : 'lob'; } }
          this.strike(p, mt === 'lob' ? 2 : 0, Math.atan2(m.x - p.x, m.z - p.z), () => this.passTo(p, m, mt)); return; } }
      const line = this.offLine(T); let best = null, bv = -9, bt = 'pass';
      for (const m of this.act(T)) {
        if (m === p) continue; const d0 = hyp(m.x - p.x, m.z - p.z); if (d0 < 5 || d0 > 44 || m.x * s > line + .1) continue;
        /* يقيّم أين سيكون زميله عند وصول الكرة، لا أين هو الآن */
        const tt = d0 / 14, fx = clamp(m.x + m.vx * tt, -PL + 1, PL - 1), fz = clamp(m.z + m.vz * tt, -PW + 1, PW - 1), d = hyp(fx - p.x, fz - p.z), open = Math.min(8, this.near(fx, fz, foes)[1]), ln = this.lane(p.x, p.z, fx, fz, foes), pr = fx * s - lx;
        let v = clamp(pr, -16, 24) * .085 + open * .14 - (ln < .7 ? 2.4 : ln < 1.4 ? .9 : 0) - Math.abs(d - 15) * .02 + rnd(-.3, .3) - (m.i ? 0 : 1.6) + (m.call > 0 ? .4 : 0) + (m === p.gave && pr > 3 ? .35 : 0) - (d < 7 && open < 2.5 ? .8 : 0), t = 'pass';
        if (ln < .7 && d > 20 && open > 5) { v += 1.1; t = 'lob'; }
        if (Math.abs(fz - p.z) > 28 && open > 6 && nd < 5) { v += .5; if (d > 26) t = 'lob'; }
        if (m.run > 0 && m.runTo) { const gl = this.lane(p.x, p.z, m.runTo[0], m.runTo[1], foes.slice(1)); if (gl > .3) { v += 1.15 + Math.min(1, gl * .4); t = 'through'; } }
        else if (m.ln !== 'df' && pr > 5 && lx > -8 && line < 42 && this.near(clamp(m.x + 9 * s, -50, 50), m.z, foes.slice(1))[1] > 6 && ln > .6) { v += .45; t = 'through'; }
        if (v > bv) { bv = v; best = m; bt = t; }
      }
      const urge = (nd < 1.6 ? .5 : nd < 3 ? .2 : .07 + p.keep * .02) + (bt === 'through' ? .3 : 0); if (best && Math.random() < urge && (bv > (nd < 1.8 ? -.2 : nd < 3.5 ? .8 : 1.25))) { p.keep = 0; const m = best, k = bt; this.strike(p, k === 'lob' ? 2 : 0, Math.atan2(m.x - p.x, m.z - p.z), () => {
          this.passTo(p, m, k, s * .5, 0); m.gave = p;
          /* مرّر وتحرّك */ if (p.ln !== 'df' && lx > -10 && lx < 36 && p.stam > .4 && Math.random() < .5) { p.run = 1.7; p.runTo = [clamp((lx + 13) * s, -49, 49), clamp(p.z + (m.z > p.z ? -4 : 4), -30, 30)]; p.call = 1; }
        }); return; }
      if (lx < -30 && nd < 2.2 && Math.random() < .35) { const [m] = [this.act(T)[9]]; const q = rnd(-.6, .6); this.strike(p, 2, Math.atan2(s, q), () => this.passTo(p, m || null, 'lob', s, q, 38)); return; }
      let ba = 0, bs = -99; const g = Math.atan2((PL - 3) * s - p.x, (dg < 30 ? 0 : p.z * .7) - p.z);
      for (let k = -4; k <= 4; k++) { const a = g + k * .42, x = p.x + Math.sin(a) * 5, z = p.z + Math.cos(a) * 5; let v = Math.cos(k * .42) * 3.4; v += Math.min(6, this.near(x, z, foes)[1]) * .55 + Math.min(6, this.near(p.x + Math.sin(a) * 10, p.z + Math.cos(a) * 10, foes.slice(1))[1]) * .22; if (Math.abs(z) > PW - 1.5 || Math.abs(x) > PL - 1) v -= 6; v -= Math.abs(angd(a, p.rot)) * .25; if (v > bs) { bs = v; ba = a; } }
      p.dd = ba; if (nd < 2.4 && Math.random() < .09 * (p.dri * 1.4) * (lx > -15 ? 1 : .3)) this.skill(p, Math.sin(ba), Math.cos(ba));
    }
    this.setv(p, Math.sin(p.dd), Math.cos(p.dd), p.boost > 0 ? top * 1.1 : nd > 2.2 || Math.cos(angd(Math.atan2(no.x - p.x, no.z - p.z), p.dd)) < .1 ? top : 6.6);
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
    if (p.i && b.touchBy !== p && !this.buf) { /* لمسة أولى: كرة سريعة أو تحت ضغط قد تبتعد عن القدم */
      const rv = hyp(b.vx - p.vx, b.vz - p.vz) + Math.abs(b.vy) * .6, bad = clamp((rv - 9) * .035, 0, .5) * (1.75 - p.dri) * (p.sp > 6 ? 1.35 : 1) * (this.pressure(p) < 1.8 ? 1.3 : 1) * (p.team === this.human ? .55 : 1);
      if (Math.random() < bad) { const a = Math.atan2(b.vx * .35 + p.vx + rnd(-1.5, 1.5), b.vz * .35 + p.vz + rnd(-1.5, 1.5)), v = p.sp * .9 + rnd(1.6, 3.4); b.vx = Math.sin(a) * v; b.vz = Math.cos(a) * v; b.vy = Math.max(0, rnd(-1, 1.4)); Object.assign(b, spinOf(b.vx, b.vz, v / BR, 0)); b.owner = null; b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.target = p; b.touchBy = p; b.kick++; p.cd = .22; this.path = this.predict(); this.pathAge = 0; return; }
    } b.touchBy = null;
    b.owner = p; b.last = p; b.lastTeam = p.team; b.target = null; b.kind = ''; b.vx = b.vy = b.vz = 0; p.think = rnd(.1, .3) * (p.team === this.human ? 1 : this.D.think); p.keep = 0; p.safe = p.team === this.human ? .7 : .35;
    if (p.team === this.human) { this.ctl = p; this.ctlT = 0; if (this.buf) { const q = this.buf; this.buf = null; this.carry(0); this.exec(p, q.a, q.pow); } }
  }
  carry(h) {
    const b = this.ball, p = b.owner, px = b.x, pz = b.z;
    if (p.an === AN.hold) { b.x = p.x + Math.sin(p.rot) * .34; b.z = p.z + Math.cos(p.rot) * .34; b.y = 1.12; b.vx = p.vx; b.vz = p.vz; b.vy = 0; return; }
    if (!p.i && this.inBox(p, p.team)) { this.hold(p); return; }
    const u = ((p.ph / 6.2832 - .42) % 1 + 1) % 1, push = Math.sin(Math.PI * Math.pow(u, .62)), sk = p.an === AN.spin ? p.mv : -1, w = sk < 0 ? 0 : Math.sin(Math.min(1, p.at / SLEN[sk]) * Math.PI);
    const r = sk === 0 ? .42 : sk === 3 ? .5 - .5 * w : .4 + (.05 + .085 * p.sp) * push, sd = sk === 2 ? p.side * .45 * w : -.1, k = Math.min(1, h * (p.sp > 3 ? 19 : 12)), S = Math.sin(p.rot), C = Math.cos(p.rot); b.x += (p.x + S * r + C * sd - b.x) * k; b.z += (p.z + C * r - S * sd - b.z) * k; b.y += (BR - b.y) * Math.min(1, h * 12);
    if (h) { b.vx = (b.x - px) / h; b.vz = (b.z - pz) / h; b.wz = -b.vx / BR; b.wx = b.vz / BR; } b.vy = 0; b.wy = 0; p.safe -= h;
    if (this.lines()) return;
    for (const o of this.act(1 - p.team)) {
      if (o.stun > 0 || o.cd > 0 || o.an === AN.slide) continue; const d = hyp(o.x - b.x, o.z - b.z); if (d > 1.1) continue;
      if (!o.i) { if (this.inBox(b, o.team) && Math.random() < h * 5.5 * o.gk) { p.stun = .5; p.cd = .7; this.hold(o); this.stats[o.team].save++; return; } continue; }
      const user = o.team === this.human && o === this.ctl; let rate = user ? (this.inp.press ? 3 : .9) : o.team === this.human ? 1.3 : 1.9 * this.D.tack * (o.duel > 0 ? 1 : .4);
      if (this.human < 0) rate = 1.9; rate *= Math.pow(o.def / p.dri, 2.2); const face = Math.cos(angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot)); if (face < -.2) rate *= .3; if (p.sp > 6.5) rate *= 1.25; if (p.boost > 0) rate *= .25; if (p.safe > 0) rate *= .2; if (p.an === AN.hop) continue; if (face < -.4 && p.i && Math.random() < h * .16) { this.foul(o, p); return; }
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
      p.slid = true; if (o && o.i && !o.an && o.hopT !== b.kick && Math.random() < (o.boost > 0 ? .75 : .1 + .32 * o.dri)) { o.hopT = b.kick; this.anim(o, AN.hop); return; } const clean = o ? Math.random() < .82 * (Math.abs(angd(p.rot, o.rot)) < .8 ? .55 : 1) : true;
      if (clean) { if (o) { o.stun = .6; o.cd = .8; this.anim(o, AN.fall); } b.owner = null; b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.passBy = null; b.flags = null; b.kick++; b.target = null; const v = rnd(5, 9); b.vx = Math.sin(p.rot) * v; b.vz = Math.cos(p.rot) * v; b.vy = rnd(0, 2); p.cd = .5; this.path = this.predict(); this.on('tackle', p); return; }
      this.foul(p, o); return;
    }
    for (const q of this.act(1 - p.team)) if (hyp(q.x - p.x, q.z - p.z) < .62 && q.an !== AN.fall) { p.slid = true; if (Math.random() < .8) this.foul(p, q); return; }
  }

  /* الرأس فقط عند الالتحام أو للتسديد أو للإبعاد؛ غير ذلك ينتظر نزولها إلى صدره أو قدمه */
  wantsHead(p) {
    const s = this.dir[p.team], x = p.x * s, near = this.near(p.x, p.z, this.act(1 - p.team).slice(1))[1]; if (p === this.ctl && this.buf) return true;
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
      if (p.team !== b.lastTeam && !tgt && b.kind !== 'loose' && v > 5) { if (p.tried === b.kick) continue; if (d > .62) continue; p.tried = b.kick; const shot = b.isShot === b.kick, ch = shot ? .5 : clamp(1.15 - v * .034, .3, .95) * (p.team === this.human || this.human < 0 ? .85 : [.35, .5, .68, .85][this.cfg.diff]); if (Math.random() > ch) continue; if (shot || v > 19) { this.deflect(p); return; } }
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
    p.tried = b.kick; if (p.an !== AN.head || p.at > .5) { this.anim(p, AN.head); p.at = .22; } const human = p.team === this.human && p === this.ctl, q = this.buf; if (human) this.buf = null; if (b.passBy && b.passBy.team === p.team) { this.stats[p.team].ok++; p.assist = b.passBy; }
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
    const s = this.dir[p.team]; b.vx = s * rnd(1, 5) * (Math.random() < .35 ? -1 : 1); b.vz = (Math.sign(dz) || 1) * rnd(4, 8); b.vy = rnd(1, 4); b.last = p; b.lastTeam = p.team; b.kick++; b.kind = 'loose'; b.target = null; b.flags = null; p.cd = .5; this.path = this.predict(); return true;
  }
  frame() { /* القائمان والعارضة */
    const b = this.ball, sx = Math.sign(b.x), gx = PL * sx, dx = b.x - gx, r = .17; if (Math.abs(dx) > .4) return false;
    for (const gz of [-GW, GW]) { const dz = b.z - gz, d = hyp(dx, dz); if (d < r && b.y < GH + .1) { const nx = dx / d, nz = dz / d, vn = b.vx * nx + b.vz * nz; if (vn < 0) { b.vx -= 1.65 * vn * nx; b.vz -= 1.65 * vn * nz; b.x = gx + nx * r; b.z = gz + nz * r; this.hitPost(); } } }
    const dy = b.y - GH, d = hyp(dx, dy); if (d < r && Math.abs(b.z) < GW) { const nx = dx / d, ny = dy / d, vn = b.vx * nx + b.vy * ny; if (vn < 0) { b.vx -= 1.65 * vn * nx; b.vy -= 1.65 * vn * ny; b.x = gx + nx * r; b.y = GH + ny * r; this.hitPost(); } }
    return false;
  }
  hitPost() { const b = this.ball; b.kick++; b.kind = 'loose'; b.shotOn = false; this.on('post'); }
  lines() {
    const b = this.ball; if (this.state !== 'play') return this.net(); const ax = Math.abs(b.x), az = Math.abs(b.z);
    if (this.cfg.solo && (ax > PL + BR || az > PW + BR)) { this.soloEnd(ax > PL + BR && az < GW && b.y < GH); return true; }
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
      if (p.team === g.team && p.i) {
        const T = this.st, me = p === g.p, d = me ? 0 : hyp(p.x - g.p.x, p.z - g.p.z);
        if (me) {
          if (g.style === undefined) g.style = Math.random() * 4 | 0;
          if (p.an !== AN.knee && !(g.style > 1 && T > 2.1)) this.go(p, 47 * s, Math.sign(p.z || 1) * 29, 7, 1.5); else p.ws = 0;
          if (T > .45 && p.an !== AN.party && p.an !== AN.knee) { this.anim(p, AN.party); p.mv = g.style === 1 ? 1 : 2; }
          if (T > 1.9 && !g.fin) { if (g.style === 0) { if (p.sp > 4) { g.fin = 1; this.anim(p, AN.knee); p.face = p.rot; } } else if (g.style > 1 && T > 2.1) { g.fin = 1; this.anim(p, AN.party); p.mv = g.style === 2 ? 4 : 3; p.face = Math.atan2(-p.x * .1, 1); p.faceT = 1; } }
        } else if (g.og || d > 45) p.ws = 0;
        else { this.go(p, g.p.x - s * 1.5 + Math.sin(p.id * 1.9) * 1.7, g.p.z + Math.cos(p.id * 1.9) * 1.7, 6.6, .9); if (T > .5 + (p.id % 5) * .13 && (p.an !== AN.party || p.mv === 2 && d < 3 && p.sp < 1.5)) { this.anim(p, AN.party); p.mv = d > 3 ? 2 : p.id % 3 ? 0 : 5; if (d < 3) { p.face = Math.atan2(g.p.x - p.x, g.p.z - p.z); p.faceT = 2; } } }
      }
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
    const v = 15 + 13 * P.pow, d = hyp(11, z); this.anim(k, AN.kick); [b.vx, b.vy, b.vz] = aimBall(b, PL * s, y, z, v, 6, 0); Object.assign(b, spinOf(b.vx, b.vz, 6, 0)); b.knuck = 0; b.last = k; b.lastTeam = k.team; b.kick++; b.kind = 'shot'; P.ph = 'fly'; P.t = 0; k.assist = null;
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
  refMove(h) { const r = this.ref, b = this.ball; const tx = clamp(b.x * .85 - 4, -42, 42), tz = clamp(b.z * .6 + (b.z > 0 ? -9 : 9), -28, 28), dx = tx - r.x, dz = tz - r.z, d = hyp(dx, dz), v = d > 3 ? Math.min(6.5, d * .8) : 0; r.vx += ((d ? dx / d * v : 0) - r.vx) * Math.min(1, h * 5); r.vz += ((d ? dz / d * v : 0) - r.vz) * Math.min(1, h * 5); r.x += r.vx * h; r.z += r.vz * h; r.sp = hyp(r.vx, r.vz); r.ph += r.sp * h * 6.2832 / STRIDE(r.sp); const a = r.sp > .8 ? Math.atan2(r.vx, r.vz) : Math.atan2(b.x - r.x, b.z - r.z); r.rot += clamp(angd(a, r.rot), -7 * h, 7 * h); }
  get winner() { if (this.pens && this.pens.over) return this.pens.win; return this.score[0] === this.score[1] ? -1 : this.score[0] > this.score[1] ? 0 : 1; }
}
let FORMATIONS, NUMBERS;
if (typeof module !== 'undefined') { const d = require('./data.js'); FORMATIONS = d.FORMS; NUMBERS = d.NUMS; module.exports = { Match, AN, DIFF, stepBall, HIT }; }
else { FORMATIONS = FORMS; NUMBERS = NUMS; }
