/* التكتيك والتشكيلة: أسلوب اللعب، الضغط، خط الدفاع، تغيير الخطة أثناء المباراة، والتبديلات */
const STYLES = Object.fromEntries(Object.entries(CFG.team.styles).map(([k, v]) => [k, v.n])), MARKS = ['منطقة', 'مختلطة', 'رجل لرجل'], PRESS = ['هادئ', 'عادي', 'عالٍ'], LINES = ['متأخر', 'عادي', 'متقدم'];
const TAC0 = { style: 'balanced', press: 1, line: 1, mark: 1 }, SUBS = 5,
  /* تعليمات لاعب واحد: [الاسم، لمن] */
  ORDERS = { stay: ['يبقى في الخلف', 'df mf'], up: ['يتقدم دائماً', 'df mf'], wide: ['يلتزم الخط', 'df mf fw'], press: ['يضغط دائماً', 'mf fw'], wait: ['ينتظر المرتدة', 'mf fw'], man: ['رقابة لصيقة', 'df mf'] },
  ordersFor = p => Object.keys(ORDERS).filter(k => ORDERS[k][1].includes(p.ln) && (k !== 'wide' || Math.abs(p.base[1]) > .6)), BENCH = ['gk', 'df', 'df', 'mf', 'mf', 'fw', 'fw'];
extend(class {
  initTactics() {
    this.tac = [0, 1].map(t => ({ ...TAC0, ...(this.cfg.tac && this.cfg.tac[t]) })); this.queue = [[], []]; this.used = [0, 0]; this.subLog = []; this.revT = 0;
    this.bench = [0, 1].map(t => BENCH.map((ln, k) => this.makePlayer(t, ln === 'gk' ? 0 : k, 11 + k, ln)));
  }
  /* أين نحن من المباراة؟ مرحلة اللعب، والنتيجة، والوقت. mind من -1 (نحافظ على التقدم) إلى 1 (نحتاج هدفاً) */
  situation(t, win = CFG.team.situation.counter) {
    const Q = CFG.team.situation, b = this.ball, s = this.dir[t], x = b.x * s, d = this.score[t] - this.score[1 - t], end = this.half > 2 ? 105 : Q.final, late = clamp((this.min - end + 20) / 35, 0, 1), k = this.hum(t) ? Q.mates : 1, mind = d < 0 ? late * Q.trail * k : d > 0 ? -late * Q.lead * Math.min(1, .6 + d * .2) * k : 0; let phase;
    if (this.state !== 'play') phase = this.state === 'pen' ? 'penalty' : this.sp ? this.sp.type : 'dead';
    else if (this.has === t) { let n = 0; for (const o of this.act(1 - t)) if (o.i && o.x * s > x) n++; phase = x > 30 && Math.abs(b.z) < 17 && b.owner ? 'chance' : this.hasT < win && this.st > this.hasT + .5 && n < 6 && x < 34 ? 'counter' : 'attack'; }
    else phase = x < -30 ? 'danger' : this.hasT < 2 ? 'lost' : 'defend';
    return { phase, mind, final: this.min > end, lead: Math.sign(d) };
  }
  /* تعليمات الفريق لبقية الأنظمة: الأسلوب من config/team.json، ثم الضغط والخط من المدرب، ثم حالة المباراة */
  plan(t) {
    const P = this.plans || (this.plans = []), p = P[t] || (P[t] = { at: -1 }); if (p.at === this.t + this.st * 1e3 && p.c === this.tac[t]) return p; const c = p.c = this.tac[t], S = CFG.team.styles[c.style] || CFG.team.styles.balanced, q = this.situation(t, S.win); p.hunt = S.hunt; p.at = this.t + this.st * 1e3;
    p.style = c.style; p.keep = c.style === 'keep' || q.mind < -.45 && q.final; p.counter = c.style === 'counter' || c.style === 'long'; p.wings = c.style === 'wings'; p.phase = q.phase; p.mind = q.mind; p.final = q.final; p.lead = q.lead;
    p.press = clamp(c.press - 1 + S.press + q.mind * .7, -1.5, 1.6); p.line = clamp((c.line - 1) * 7 + S.line + q.mind * 5, -13, 13); p.fwd = S.fwd * (1 + q.mind * .3) * (q.phase === 'counter' ? S.break : 1); p.runs = S.runs * (1 - Math.max(0, q.mind) * .3); p.width = S.width; p.long = S.long; p.hold = S.hold + (q.mind < 0 ? -q.mind : -q.mind * .4);
    p.tight = [CFG.team.mark.zone, CFG.team.mark.mix, CFG.team.mark.man][c.mark ?? 1] || 1; return p;
  }
  setForm(t, name) {
    if (!FORMATIONS[name]) return; this.cfg.forms[t] = name; const f = FORMATIONS[name];
    for (const p of this.pl) if (p.team === t) { p.base = f[p.i]; p.ln = lineOf(p.i, f[p.i]); }
  }
  setTac(t, o) { Object.assign(this.tac[t], o); }
  /* تعليمة هذا اللاعب بحسب مركزه في التشكيل، فيرثها البديل. تُهمل إن لم تعد تناسب خطه */
  order(p) { const w = this.tac[p.team].who, k = w && w[p.i]; return k && ORDERS[k] && ORDERS[k][1].includes(p.ln) ? k : ''; }
  setOrder(t, slot, k) { const w = { ...this.tac[t].who }; if (!k || w[slot] === k) delete w[slot]; else { if (!ORDERS[k] || !w[slot] && Object.keys(w).length >= CFG.team.orders.max) return false; w[slot] = k; } this.setTac(t, { who: w }); return true; }
  subsLeft(t) { return SUBS - this.used[t] - this.queue[t].length; }
  /* يُسجَّل التبديل الآن، ويدخل البديل عند أول توقف للكرة */
  sub(t, slot, k) {
    const q = this.queue[t], out = this.pl[t * 11 + slot], on = this.bench[t][k]; if (!on || on.gone || out.off || out.sent || this.pens) return false; if ((on.ln === 'gk') !== (slot === 0)) return false;
    if (q.some(x => x.slot === slot || x.k === k)) { this.queue[t] = q.filter(x => x.slot !== slot && x.k !== k); }
    if (this.subsLeft(t) < 1) return false; this.queue[t].push({ slot, k }); return true;
  }
  unsub(t, slot) { this.queue[t] = this.queue[t].filter(x => x.slot !== slot); }
  makeSubs() {
    for (const t of [0, 1]) { for (const { slot, k } of this.queue[t]) {
      const i = t * 11 + slot, out = this.pl[i], on = this.bench[t][k]; if (out.off || out.sent || on.gone) continue;
      const p = { ...on, id: i, i: slot, base: out.base, ln: out.ln, x: out.x, z: out.z, rot: out.rot, puff: 1, stam: 1, fit: 1 }; on.gone = true; out.gone = true; this.pl[i] = p; this.used[t]++; this.lost += CFG.rules.lost.sub;
      if (this.U[t].ctl === out) this.U[t].ctl = p; if (this.ball.last === out) this.ball.last = p; if (this.chase) this.chase = this.chase.map(c => c.map(q => q === out ? p : q)); this.last = null;
      const e = { team: t, out, on: p, min: Math.min(this.cap, Math.floor(this.min) + 1) }; this.subLog.push(e); this.on('sub', e);
    } this.queue[t] = []; }
  }
  /* تعليمات المدرب الآلي للاعبيه: أسرع مهاجم ينتظر المرتدة، والظهيران يتقدمان عند التأخر ويبقيان عند التقدم */
  coachOrders(t, d) {
    const c = this.tac[t], w = {}, L = this.act(t); if (c.style === 'counter' || c.style === 'long') { const f = L.filter(p => p.ln === 'fw').sort((a, b) => b.pace - a.pace)[0]; if (f) w[f.i] = 'wait'; }
    if (d) for (const p of L) if (p.ln === 'df' && Math.abs(p.base[1]) > .6) w[p.i] = d < 0 ? 'up' : 'stay'; c.who = w;
  }
  /* مدرب الخصم: يغيّر أسلوبه حسب النتيجة، ويبدّل المتعبين والمنذرين بعد الدقيقة 55 */
  review() {
    for (const t of [0, 1]) { if (this.hum(t) || this.cfg.solo) continue; const d = this.score[t] - this.score[1 - t], m = this.min, end = this.half > 2 ? 105 : 72;
      if (this.cfg.coach !== false) { const c0 = this.tac0 || (this.tac0 = this.tac.map(c => ({ ...c }))); this.tac[t] = m > end && d < 0 ? { ...c0[t], style: ['keep', 'deep'].includes(c0[t].style) ? 'high' : c0[t].style, press: 2, line: 2 } : m > end && d > 0 ? { ...c0[t], style: c0[t].style === 'long' ? 'long' : 'counter', press: 0, line: 0 } : { ...c0[t] }; this.coachOrders(t, m > end ? Math.sign(d) : 0); }
      if (m < 55 || this.subsLeft(t) < 1 || m < this.revT) continue;
      const tired = this.act(t).filter(p => p.i && !p.sent && !this.queue[t].some(q => q.slot === p.i)).map(p => [p.fit - (p.yel ? .12 : 0), p]).sort((a, b) => a[0] - b[0]);
      let n = 0; for (const [v, p] of tired) { if (n > 1 || v > .75) break; const k = this.bench[t].findIndex((b, j) => !b.gone && b.ln === p.ln && !this.queue[t].some(q => q.k === j)); if (k >= 0 && this.sub(t, p.i, k)) n++; }
      if (n) this.revT = m + 8;
    }
  }
});
