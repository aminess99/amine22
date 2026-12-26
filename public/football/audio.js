/* الصوت مولد بالكامل داخل المتصفح */
const Sound = {
  on: true, ctx: null,
  start() { if (this.ctx) { this.ctx.resume(); return; } try {
    const c = this.ctx = new (window.AudioContext || webkitAudioContext)(), m = this.m = c.createGain(); m.gain.value = this.on ? .8 : 0; m.connect(c.destination);
    const b = this.nb = c.createBuffer(1, c.sampleRate * 4, c.sampleRate), d = b.getChannelData(0); let l = 0; for (let i = 0; i < d.length; i++) { l = l * .97 + (Math.random() * 2 - 1) * .03; d[i] = l * 9; } for (let i = 0; i < 4000; i++) { const k = i / 4000; d[i] = d[i] * k + d[d.length - 4000 + i] * (1 - k); }
    const mk = (f, q, g) => { const s = c.createBufferSource(); s.buffer = b; s.loop = true; s.loopEnd = 4 - 4000 / c.sampleRate; s.playbackRate.value = .9 + Math.random() * .3; const bp = c.createBiquadFilter(); bp.type = 'bandpass'; bp.frequency.value = f; bp.Q.value = q; const v = c.createGain(); v.gain.value = g; s.connect(bp); bp.connect(v); v.connect(m); s.start(); return v; };
    this.low = mk(420, .7, .1); this.hi = mk(1050, 1, .03); this.roar = mk(720, .5, 0);
  } catch (e) { this.ctx = null; } },
  mute(v) { this.on = !v; if (this.m) this.m.gain.setTargetAtTime(v ? 0 : .8, this.ctx.currentTime, .05); },
  crowd(e) { if (!this.ctx) return; const t = this.ctx.currentTime; this.low.gain.setTargetAtTime(.1 + e * .16, t, .4); this.hi.gain.setTargetAtTime(.03 + e * .13, t, .4); },
  cheer(v, len) { if (!this.ctx) return; const t = this.ctx.currentTime, g = this.roar.gain; g.cancelScheduledValues(t); g.setTargetAtTime(v, t, .09); g.setTargetAtTime(0, t + len, len * .45); },
  tone(f, f2, len, v, type = 'sine', at = 0) { if (!this.ctx) return; const c = this.ctx, t = c.currentTime + at, o = c.createOscillator(), g = c.createGain(); o.type = type; o.frequency.setValueAtTime(f, t); o.frequency.exponentialRampToValueAtTime(f2, t + len); g.gain.setValueAtTime(v, t); g.gain.exponentialRampToValueAtTime(.001, t + len); o.connect(g); g.connect(this.m); o.start(t); o.stop(t + len + .02); },
  kick(p) { const v = Math.min(1, p / 26); this.tone(150 + 60 * v, 48, .13, .35 + v * .5); this.tone(900, 300, .03, .1 * v + .03, 'triangle'); },
  post() { this.tone(820, 760, .7, .35, 'triangle'); this.tone(1630, 1600, .4, .12); }, bounce(v) { this.tone(120, 60, .08, Math.min(.25, v * .03)); },
  whistle(n) { if (!this.ctx) return; for (let i = 0; i < n; i++) { const c = this.ctx, t = c.currentTime + i * .42, L = i === n - 1 && n > 1 ? .8 : .28, o = c.createOscillator(), l = c.createOscillator(), lg = c.createGain(), g = c.createGain(); o.frequency.value = 2850; l.frequency.value = 38; lg.gain.value = 170; l.connect(lg); lg.connect(o.frequency); g.gain.setValueAtTime(0, t); g.gain.linearRampToValueAtTime(.13, t + .02); g.gain.setValueAtTime(.13, t + L - .05); g.gain.linearRampToValueAtTime(0, t + L); o.connect(g); g.connect(this.m); o.start(t); l.start(t); o.stop(t + L); l.stop(t + L); } },
  ui() { this.tone(520, 760, .06, .12, 'triangle'); },
};
