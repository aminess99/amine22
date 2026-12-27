/* التكتيك والتشكيلة: أسلوب اللعب، الضغط، خط الدفاع، تغيير الخطة أثناء المباراة، والتبديلات */
const STYLES = { balanced: 'متوازن', keep: 'استحواذ', counter: 'مرتدات', wings: 'الأطراف' }, PRESS = ['هادئ', 'عادي', 'عالٍ'], LINES = ['متأخر', 'عادي', 'متقدم'];
const TAC0 = { style: 'balanced', press: 1, line: 1 }, SUBS = 5, BENCH = ['gk', 'df', 'df', 'mf', 'mf', 'fw', 'fw'];
extend(class {
  initTactics() {
    this.tac = [0, 1].map(t => ({ ...TAC0, ...(this.cfg.tac && this.cfg.tac[t]) })); this.queue = [[], []]; this.used = [0, 0]; this.subLog = []; this.revT = 0;
    this.bench = [0, 1].map(t => BENCH.map((ln, k) => this.makePlayer(t, ln === 'gk' ? 0 : k, 11 + k, ln)));
  }
  /* ما تعنيه تعليمات الفريق لعقل الفريق وللاعب الكرة */
  plan(t) {
    const c = this.tac[t], P = this.plans || (this.plans = []); let p = P[t]; if (p && p.k === c.style + c.press + c.line) return p;
    p = P[t] = { k: c.style + c.press + c.line, keep: c.style === 'keep', counter: c.style === 'counter', wings: c.style === 'wings', press: c.press - 1, line: (c.line - 1) * 7, fwd: { keep: .05, counter: .12 }[c.style] || .085, runs: { keep: 1.5, counter: .6 }[c.style] || 1 }; return p;
  }
  setForm(t, name) {
    if (!FORMATIONS[name]) return; this.cfg.forms[t] = name; const f = FORMATIONS[name];
    for (const p of this.pl) if (p.team === t) { p.base = f[p.i]; p.ln = lineOf(p.i, f[p.i]); }
  }
  setTac(t, o) { Object.assign(this.tac[t], o); }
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
      const p = { ...on, id: i, i: slot, base: out.base, ln: out.ln, x: out.x, z: out.z, rot: out.rot, stam: 1, fit: 1 }; on.gone = true; out.gone = true; this.pl[i] = p; this.used[t]++;
      if (this.U[t].ctl === out) this.U[t].ctl = p; if (this.ball.last === out) this.ball.last = p; if (this.chase) this.chase = this.chase.map(c => c.map(q => q === out ? p : q)); this.last = null;
      const e = { team: t, out, on: p, min: Math.min(this.cap, Math.floor(this.min) + 1) }; this.subLog.push(e); this.on('sub', e);
    } this.queue[t] = []; }
  }
  /* مدرب الخصم: يغيّر أسلوبه حسب النتيجة، ويبدّل المتعبين والمنذرين بعد الدقيقة 55 */
  review() {
    for (const t of [0, 1]) { if (this.hum(t) || this.cfg.solo) continue; const d = this.score[t] - this.score[1 - t], m = this.min, end = this.half > 2 ? 105 : 72;
      if (this.cfg.coach !== false) { const c0 = this.tac0 || (this.tac0 = this.tac.map(c => ({ ...c }))); this.tac[t] = m > end && d < 0 ? { style: c0[t].style === 'keep' ? 'balanced' : c0[t].style, press: 2, line: 2 } : m > end && d > 0 ? { style: 'counter', press: 0, line: 0 } : { ...c0[t] }; }
      if (m < 55 || this.subsLeft(t) < 1 || m < this.revT) continue;
      const tired = this.act(t).filter(p => p.i && !p.sent && !this.queue[t].some(q => q.slot === p.i)).map(p => [p.fit - (p.yel ? .12 : 0), p]).sort((a, b) => a[0] - b[0]);
      let n = 0; for (const [v, p] of tired) { if (n > 1 || v > .75) break; const k = this.bench[t].findIndex((b, j) => !b.gone && b.ln === p.ln && !this.queue[t].some(q => q.k === j)); if (k >= 0 && this.sub(t, p.i, k)) n++; }
      if (n) this.revT = m + 8;
    }
  }
});
