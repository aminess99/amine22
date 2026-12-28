// غرفة مباراة: الخادم وحده يحسبها. الهاتف يرسل اتجاه العصا والأزرار فقط، ولا يستطيع إرسال موقع أو نتيجة.
const E = require('./engine'), H = 1 / 60, AWAY = 30, LAG_MAX = .2, CMDS = new Set(['pass', 'shoot', 'through', 'lob', 'skill', 'slide', 'switch', 'tackle', 'dash', 'clear', 'quick']), MODS = new Set(['power', 'curve', 'chip', 'low', 'one', 'f', 'b', 'l', 'r']);
const elo = (a, b, s) => { const d = Math.round(32 * (s - 1 / (1 + 10 ** ((b - a) / 400)))); return [Math.max(100, a + d), Math.max(100, b - d)]; };
let nid = 1;
class Room {
  /* seats: [{ pid, name, elo, team, form, tac, assist, send }] */
  constructor(seats, o) {
    this.id = nid++; this.env = o.env || { light: ['day', 'dusk', 'night'][Math.random() * 3 | 0], rain: Math.random() < .2 ? 1 : 0 }; this.o = { half: 120, ranked: true, away: AWAY, ...o }; this.time = 0; this.acc = 0; this.over = false; this.t0 = Date.now(); this.hist = []; this.evs = [];
    this.s = seats.map((x, i) => ({ ...x, side: i, q: [], last: null, ack: 0, on: true, gone: 0, rtt: .1, cmdT: 0, cmds: 0, skip: false, miss: 0 }));
    this.m = new E.Match({ teams: seats.map(x => E.TEAMS[x.team]), human: 0, two: true, diff: 2, half: this.o.half, forms: seats.map(x => x.form), tac: seats.map(x => x.tac), assist: seats.map(x => x.assist), asw: seats.map(x => x.asw || ''), coach: false, wet: this.env.rain, lazy: true, on: (e, d) => this.event(e, d) });
    this.m.past = t => this.past(t); for (const x of this.s) this.start(x); this.m.begin();
  }
  start(x) { const o = this.s[1 - x.side], m = this.m; x.send({ t: 'start', side: x.side, room: this.id, ranked: this.o.ranked, half: this.o.half, first: m.first, env: this.env, me: { team: x.team, form: x.form, tac: x.tac, elo: x.elo }, opp: { team: o.team, form: o.form, name: o.name, elo: o.elo }, goals: m.goals.map(E.packEv), subs: m.subLog.map(e => ({ team: e.team, slot: e.on.i, k: e.k })) }); }
  event(e, d) {
    if (e === 'sub') d.k = this.m.bench[d.team].findIndex(b => b.name === d.on.name); if (!E.NEV.has(e)) return;
    const M = { t: 'e', e, at: Math.round(this.time * 1000), d: e === 'sub' ? { team: d.team, slot: d.on.i, k: d.k } : E.packEv(d) }; if (e === 'half' || e === 'end') M.stats = this.m.stats; for (const x of this.s) if (x.on) x.send(M);
    if (e === 'end') this.finish('full');
  }
  /* تعويض التأخير: أين كانت الكرة عندما ضغط هذا اللاعب زر الانزلاق على شاشته؟ */
  past(t) { const L = Math.min(LAG_MAX, this.s[t].rtt + .08), n = Math.round(L / H); return this.hist[this.hist.length - 1 - n] || null; }
  inputs(x, L) { for (const I of L) if (I.seq > x.ack && (!x.q.length || I.seq > x.q[x.q.length - 1].seq)) x.q.push(I); if (x.q.length > 30) x.q.splice(0, x.q.length - 6); }
  cmd(x, c) {
    if (this.over) return; const now = this.time; if (now - x.cmdT > 1) { x.cmdT = now; x.cmds = 0; } if (++x.cmds > 14) return;
    if (c.a === 'sub') { if (Number.isInteger(c.slot) && c.slot >= 0 && c.slot < 11 && Number.isInteger(c.k) && c.k >= 0 && c.k < 7) this.m.sub(x.side, c.slot, c.k); }
    else if (c.a === 'unsub') this.m.unsub(x.side, c.slot); else if (c.a === 'form') { if (Object.hasOwn(E.FORMS, c.v)) this.m.setForm(x.side, c.v); } else if (c.a === 'tac') this.m.setTac(x.side, cleanTac(c.v));
    else if (c.a === 'skip') x.skip = true; else if (CMDS.has(c.a)) { const p = Number(c.p); this.m.cmd(c.a, Number.isFinite(p) ? Math.min(1, Math.max(0, p)) : .4, x.side, MODS.has(c.m) ? c.m : ''); }
  }
  leave(x) { if (this.over || !x.on) return; x.on = false; x.gone = this.time; this.m.U[x.side].away = true; x.q = []; const o = this.s[1 - x.side]; if (o.on) o.send({ t: 'opp', away: true, secs: this.o.away }); }
  back(x, send) { x.send = send; x.on = true; x.q = []; x.last = null; x.ack = 0; this.m.U[x.side].away = false; this.m.U[x.side].inp = zero(); this.m.U[x.side].ctl ||= this.m.pl[x.side * 11 + 9]; this.start(x); const o = this.s[1 - x.side]; if (o.on) o.send({ t: 'opp', away: false }); }
  tick(dt) {
    if (this.over) return; this.acc = Math.min(.25, this.acc + dt); while (this.acc >= H && !this.over) { this.acc -= H; this.step(); }
  }
  step() {
    const m = this.m; this.time += H;
    for (const x of this.s) {
      if (!x.on) { if (this.time - x.gone > this.o.away) { this.forfeit(x, 'left'); return; } continue; }
      if (x.q.length > 8) { const drop = x.q.splice(0, x.q.length - 4); x.ack = drop[drop.length - 1].seq; } const I = x.q.shift(); if (I) { x.last = I; x.ack = I.seq; x.miss = 0; } else if (++x.miss > 30) x.last = null; /* بعد نصف ثانية بلا أوامر يتوقف اللاعب */ Object.assign(m.U[x.side].inp, x.last || zero());
    }
    if (m.state === 'half') { if (m.st > 9 || this.both()) { this.s.forEach(x => { x.skip = false; }); m.secondHalf(); } else m.st += H; }
    else if (m.state === 'goaldone') { if (m.st > 6.5 || this.both()) { this.s.forEach(x => { x.skip = false; }); m.afterGoal(); } else m.st += H; }
    else { if (m.state !== 'goaldone' && m.state !== 'half') for (const x of this.s) x.skip = false; m.step(H); }
    this.hist.push({ x: m.ball.x, z: m.ball.z, y: m.ball.y, o: m.ball.owner }); if (this.hist.length > 20) this.hist.shift();
    this.n = (this.n || 0) + 1; if (this.n % (60 / E.SNAP_HZ) === 0) for (const x of this.s) if (x.on) x.send(E.encSnap(m, x.side, Math.round(this.time * 1000), x.ack, E.moodOf));
  }
  both() { return this.s.every(x => x.skip || !x.on); }
  forfeit(x, reason) { const o = this.s[1 - x.side]; if (!x.on && !o.on) { this.finish('void'); return; } this.m.score = x.side ? [Math.max(3, this.m.score[0]), 0] : [0, Math.max(3, this.m.score[1])]; this.finish(reason, o.side); }
  finish(reason, win) {
    if (this.over) return; this.over = true; const [A, B] = this.s, [x, y] = this.m.score, w = win ?? (x === y ? -1 : x > y ? 0 : 1); if (reason === 'void') { this.o.done?.(this, null); return; }
    const [ea, eb] = this.o.ranked ? elo(A.elo, B.elo, w < 0 ? .5 : w ? 0 : 1) : [A.elo, B.elo], r = { a: A.pid, b: B.pid, sa: x, sb: y, ea, eb, win: w < 0 ? '' : 'ab'[w], reason, secs: Math.round(this.time), ranked: this.o.ranked };
    this.s.forEach((s, i) => s.on && s.send({ t: 'over', reason, ranked: this.o.ranked, win: w < 0 ? -1 : w === i ? 0 : 1, score: i ? [y, x] : [x, y], elo: [s.elo, i ? eb : ea], stats: i ? [this.m.stats[1], this.m.stats[0]] : this.m.stats })); this.o.done?.(this, r);
  }
}
const zero = () => ({ x: 0, z: 0, sx: 0, sy: 0, mag: 0, sprint: false, press: false, double: false, jock: false });
const cleanWho = w => Object.fromEntries((w && typeof w === 'object' ? Object.entries(w) : []).filter(([i, k]) => /^([1-9]|10)$/.test(i) && Object.hasOwn(E.ORDERS, k)).slice(0, E.CFG.team.orders.max));
const cleanTac = v => ({ style: Object.hasOwn(E.STYLES, v?.style) ? v.style : 'balanced', press: [0, 1, 2].includes(v?.press) ? v.press : 1, line: [0, 1, 2].includes(v?.line) ? v.line : 1, mark: [0, 1, 2].includes(v?.mark) ? v.mark : 1, who: cleanWho(v?.who) });
module.exports = { Room, cleanTac, elo };
