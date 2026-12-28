/* الاتصال بالخادم، وتوقع حركة لاعبك، وتنعيم حركة الآخرين. الخادم هو الحكم دائماً */
const netAddr = () => { const q = new URLSearchParams(location.search).get('server') || NET_SERVER; return q || (/^(localhost|127\.)/.test(location.hostname) && load('srv', '') || ''); };
class Net {
  constructor(on) { this.on = on; this.ws = null; this.me = null; this.g = null; this.want = null; this.tries = 0; this.closed = true; this.rtt = 0; }
  /* هوية الجهاز: رقم من الخادم ومفتاح عشوائي يبقى على الهاتف */
  id() { const s = load('net', { id: '', key: '' }); if (!/^[0-9a-f]{64}$/.test(s.key)) { s.key = [...crypto.getRandomValues(new Uint8Array(32))].map(b => b.toString(16).padStart(2, '0')).join(''); s.id = ''; save('net', s); } return s; }
  open() {
    const a = netAddr(); if (!a) { this.on('off'); return; } if (this.ws) return; this.closed = false; const w = this.ws = new WebSocket(a), s = this.id(); w.binaryType = 'arraybuffer';
    w.onopen = () => { this.send({ t: 'hi', v: NET_V, id: s.id || undefined, key: s.key, name: club?.name }); }; w.onmessage = e => { if (this.ws !== w) return; typeof e.data === 'string' ? this.msg(JSON.parse(e.data)) : this.snap(e.data); }; w.onerror = () => { };
    w.onclose = () => { if (this.ws !== w) return; this.ws = null; this.me = null; if (this.closed) return; this.tries++; if (this.tries > (this.g ? 40 : 3)) { this.closed = true; this.on('lost'); return; } this.on('retry'); setTimeout(() => { if (!this.closed && !this.ws) this.open(); }, Math.min(3000, 400 * this.tries)); };
  }
  close() { this.closed = true; this.g = null; const w = this.ws; this.ws = null; this.me = null; w?.close(); }
  send(o) { if (this.ws?.readyState === 1) this.ws.send(o instanceof ArrayBuffer ? o : JSON.stringify(o)); }
  msg(d) {
    if (d.t === 'ping') { this.rtt = d.rtt; this.send({ t: 'pong', n: d.n }); return; }
    if (d.t === 'me') { this.tries = 0; this.me = d; const s = this.id(); if (s.id !== d.id) { s.id = d.id; save('net', s); } } if (d.t === 'err' && d.e === 'login') { save('net', { id: '', key: '' }); this.close(); }
    if (d.t === 'start') this.g = { side: d.side, S: [], E: [], off: null, seq: 0, pend: [], out: [], acc: 0, P: null, ctl: -1, err: Array.from({ length: 24 }, () => ({ x: 0, y: 0, z: 0, r: 0 })), M: null, stats: null, delay: 90, jit: 0 };
    if (d.t === 'e') { if (this.g) { if (d.stats) this.g.stats = d.stats; this.g.E.push(d); } return; } if (d.t === 'over' && this.g) { this.g.over = d; this.g.E.push({ e: 'over', at: this.g.S.length ? this.g.S[this.g.S.length - 1].time : 0, d }); return; } this.on(d.t, d);
  }
  /* ربط المباراة المحلية: كائن Match عادي، لكن الخادم يملأ حالته */
  bind(M) { const g = this.g, N = this; g.M = M; g.ball = { ...M.ball }; M.online = true; M.cmd = (a, pow = .4, t, mod) => N.send({ t: 'c', a, p: pow, m: mod || undefined }); M.secondHalf = M.afterGoal = () => N.send({ t: 'c', a: 'skip' }); const F = M.setForm; M.setForm = (t, f) => { F.call(M, t, f); if (!t) N.send({ t: 'c', a: 'form', v: f }); }; const T = M.setTac; M.setTac = (t, o) => { T.call(M, t, o); if (!t) N.send({ t: 'c', a: 'tac', v: M.tac[0] }); }; const s = M.sub, u = M.unsub; M.sub = (t, slot, k) => { const r = s.call(M, t, slot, k); if (r) N.send({ t: 'c', a: 'sub', slot, k }); return r; }; M.unsub = (t, slot) => { u.call(M, t, slot); N.send({ t: 'c', a: 'unsub', slot }); }; }
  snap(B) {
    const g = this.g; if (!g || B.byteLength !== SNAP_LEN) return; const s = decSnap(B, g.side), now = performance.now(), o = now - s.time; if (g.S.length && s.time <= g.S[g.S.length - 1].time) return;
    /* فرق الساعتين: أسرع رسالة وصلت حديثاً، ومهلة العرض تتسع مع تذبذب الشبكة */
    g.off = g.off === null ? o : o < g.off ? o : g.off + Math.min(.4, (o - g.off) * .01); g.jit += (Math.abs(o - g.off) - g.jit) * .08; g.delay += (clamp(55 + g.jit * 2.2, 60, 260) - g.delay) * .05; g.S.push(s); if (g.S.length > 40) g.S.shift(); if (g.M) this.correct(s);
  }
  /* حالة الخادم الدقيقة + الأوامر التي لم تصله بعد = مكان لاعبي الآن */
  correct(s) {
    const g = this.g, M = g.M; while (g.pend.length && g.pend[0].seq <= s.ack) g.pend.shift(); const live = s.state === 'play' && s.ctl >= 0 && s.pl[s.ctl].an !== AN.dive; if (!live) { this.drop(); return; }
    const old = g.P && g.ctl === s.ctl ? g.P : null, base = M.pl[s.ctl], P = { ...base, ...s.me, an: s.pl[s.ctl].an, mv: s.pl[s.ctl].mv, side: s.pl[s.ctl].side, cd: 1 }; if (!old) this.drop(); const px = old ? old.x : base.x, pz = old ? old.z : base.z, pr = old ? old.rot : base.rot;
    g.ctl = s.ctl; g.P = P; this.world(s); for (const i of g.pend) this.pred(i); const e = g.err[s.ctl], dx = px - P.x, dz = pz - P.z; if (dx * dx + dz * dz < 16) { e.x += dx; e.z += dz; e.r += angd(pr, P.rot); } else e.x = e.z = e.r = 0;
  }
  drop() { const g = this.g; if (!g.P) return; const p = g.M.pl[g.ctl], q = this.at(g.ctl), e = g.err[g.ctl]; if (q) { e.x = p.x - q.x; e.z = p.z - q.z; e.r = angd(p.rot, q.rot); if (e.x * e.x + e.z * e.z > 25) e.x = e.z = e.r = 0; } g.P = null; }
  /* الكرة كما يعرفها الخادم الآن، لحساب التوقع فقط */
  world(s) { const g = this.g, b = g.ball, q = s.ball, M = g.M, w = i => i < 0 ? null : i === g.ctl ? g.P : M.pl[i]; Object.assign(b, q, { owner: w(q.owner), target: w(q.target) }); const B = M.ball; M.ball = b; if (!b.owner) M.path = M.predict(); M.ball = B; }
  pred(I) { const g = this.g, M = g.M, B = M.ball, S = M.state, U = M.U[0], old = U.inp, c = U.ctl; M.ball = g.ball; M.state = 'play'; U.inp = I; U.ctl = g.P; try { M.userMove(g.P, 1 / 60); M.move(g.P, 1 / 60); } finally { M.ball = B; M.state = S; U.inp = old; U.ctl = c; } }
  at(i) { const v = this.view; return v ? lerpP(v.a.pl[i], v.b.pl[i], v.k) : null; }
  frame(h) {
    const g = this.g, M = g?.M; if (!M || !g.S.length) return; const R = performance.now() - g.off - g.delay; let j = g.S.length - 1; while (j > 0 && g.S[j].time > R) j--; const a = g.S[j], b = g.S[Math.min(j + 1, g.S.length - 1)], k = b.time > a.time ? clamp((R - a.time) / (b.time - a.time), 0, 1) : 0; this.view = { a, b, k };
    /* أوامري: 60 في الثانية، تُرسل كل اثنين معاً */
    g.acc = Math.min(.1, g.acc + h); while (g.acc >= 1 / 60) { g.acc -= 1 / 60; const I = quantInp(M.inp); I.seq = ++g.seq; g.pend.push(I); g.out.push(I); if (g.pend.length > 90) g.pend.shift(); if (g.P) this.pred(I); if (g.out.length >= 2) { this.send(encInputs(g.out, g.side)); g.out = []; } }
    /* الحالة العامة */
    M.state = a.state; M.st = a.st; M.half = a.half; M.t = a.t; M.excite = a.excite; M.score[0] = a.score[0]; M.score[1] = a.score[1]; const d = a.half % 2 ? 1 : -1; M.dir = g.side ? [d, -d].map(v => v) : [d, -d]; if (M.sp && a.state === 'set') M.sp.aim = a.aim; if (M.pen && a.state === 'pen') { M.pen.az = a.aim * (g.side ? 1 : 1); M.pen.ay = a.ay; M.pen.ph = a.ph; }
    const z = Math.exp(-h * 11), last = g.S[g.S.length - 1], cur = last.ctl; if (cur >= 0) M.U[0].ctl = M.pl[cur];
    for (let i = 0; i < 23; i++) { const p = i < 22 ? M.pl[i] : M.ref, q = lerpP(a.pl[i], b.pl[i], k), e = g.err[i]; e.x *= z; e.z *= z; e.r *= z; const P = g.P && i === g.ctl ? g.P : null; Object.assign(p, q); if (P) { p.x = P.x; p.z = P.z; p.rot = P.rot; p.ph = P.ph; p.sp = P.sp; p.vx = P.vx; p.vz = P.vz; p.an = P.an; p.at = P.at; p.mv = P.mv; p.side = P.side; p.stam = P.stam; } p.x += e.x; p.z += e.z; p.rot += e.r; p.dive = q.an === AN.dive ? { y: q.dy } : null; p.netMood = q.mood; }
    /* الكرة: إن كانت مع لاعبي تتبع مكانه المتوقع، وإلا فهي على مسارها */
    const B = M.ball, qa = a.ball, qb = b.ball, eb = g.err[23], near = Math.hypot(qa.x - qb.x, qa.z - qb.z) < 6; let x = near ? qa.x + (qb.x - qa.x) * k : qa.x, y = near ? qa.y + (qb.y - qa.y) * k : qa.y, w = near ? qa.z + (qb.z - qa.z) * k : qa.z; const mine = g.P && last.ball.owner === g.ctl;
    if (mine) { const o = last.me, t = g.P.rot + g.err[g.ctl].r - o.rot, rx = last.ball.x - o.x, rz = last.ball.z - o.z, c = Math.cos(t), s = Math.sin(t), p = M.pl[g.ctl]; x = p.x + rx * c + rz * s; w = p.z + rz * c - rx * s; y = last.ball.y; } if (mine !== g.mine && g.mine !== undefined) { eb.x = B.x - x; eb.y = B.y - y; eb.z = B.z - w; if (Math.hypot(eb.x, eb.z) > 8) eb.x = eb.y = eb.z = 0; } g.mine = mine; eb.x *= z; eb.y *= z; eb.z *= z;
    B.x = x + eb.x; B.y = Math.max(.11, y + eb.y); B.z = w + eb.z; B.vx = qa.vx; B.vy = qa.vy; B.vz = qa.vz; B.inNet = qa.inNet; B.kind = qa.kind; B.kick = qa.kick; B.lastTeam = (mine ? last : a).ball.lastTeam; const ow = mine ? g.ctl : a.ball.owner; B.owner = ow < 0 ? null : M.pl[ow]; B.target = a.ball.target < 0 ? null : M.pl[a.ball.target];
    /* الأحداث في لحظة ظهورها على الشاشة */
    while (g.E.length && g.E[0].at <= R) { const e = g.E.shift(); if (e.e === 'over') { this.on('over', e.d); return; } this.event(e); if (this.g !== g) return; }
  }
  event(E) {
    const g = this.g, M = g.M, s = g.side; if (E.e === 'sub') { this.doSub(M, s ? 1 - E.d.team : E.d.team, E.d.slot, E.d.k); return; } const d = openEv(E.d, M, s);
    if (E.e === 'goal') { M.goals.push(d); M.gl = d; } if (E.e === 'set') M.sp = d; if (E.e === 'pen') { M.pen = { ...d, human: d.team === 0, keep: d.team === 1 }; M.on('pen', M.pen); return; } if (E.e === 'injury' && d.team === 0 && d.k >= 0) M.queue[0] = [...M.queue[0].filter(x => x.slot !== d.slot && x.k !== d.k), { slot: d.slot, k: d.k }]; if (E.e === 'end') { M.stats = s ? [E.stats[1], E.stats[0]] : E.stats; return; } if (E.stats) M.stats = s ? [E.stats[1], E.stats[0]] : E.stats; if (E.e === 'kick') { M.ball.last = d.p; if (d.kind === 'shot') M.lastShooter = d.p; } M.on(E.e, d);
  }
  doSub(M, t, slot, k) { const q = M.queue; M.queue = [[], []]; M.queue[t] = [{ slot, k }]; M.makeSubs(); M.queue = q; M.queue[t] = M.queue[t].filter(x => x.k !== k && x.slot !== slot); if (t === 0 && this.g.ctl === slot) this.g.P = null; }
}
const lerpP = (a, b, k) => { if (a.off || b.off || Math.hypot(a.x - b.x, a.z - b.z) > 4) return { ...a, vx: 0, vz: 0 }; const same = a.an === b.an && b.at >= a.at, dr = angd(b.rot, a.rot), dp = ((b.ph - a.ph) % TAU + TAU) % TAU; return { ...a, x: a.x + (b.x - a.x) * k, z: a.z + (b.z - a.z) * k, rot: a.rot + dr * k, ph: a.ph + (dp < 4 ? dp : 0) * k, sp: a.sp + (b.sp - a.sp) * k, at: same ? a.at + (b.at - a.at) * k : a.at, dy: a.dy + (b.dy - a.dy) * k, vx: Math.sin(a.rot) * a.sp, vz: Math.cos(a.rot) * a.sp }; };
