/* التعليق الصوتي ونداءات اللاعبين: مقاطع مسجلة مسبقاً بلغتين. a/voice-ar.bin و a/voice-en.bin */
const Voice = {
  lang: '', idx: null, bin: null, busy: 0, pr: 0, src: null, last: {}, amb: 0, seq: 0, log: [],
  load() { const l = opt.voice; if (l === 'off') { this.stop(); return; } if (this.lang === l) return; this.lang = l; this.idx = null; fetch(`a/voice-${l}.bin`).then(r => r.ok ? r.arrayBuffer() : Promise.reject()).then(b => { if (this.lang !== l) return; const n = new DataView(b).getUint32(0, true); this.idx = JSON.parse(new TextDecoder().decode(new Uint8Array(b, 4, n))); this.bin = b; this.at = 4 + n; }).catch(() => { this.lang = ''; }); },
  pick(k) { if (this.idx[k]) return k; let n = 0; while (this.idx[k + n]) n++; if (!n) return ''; let i = Math.random() * n | 0; if (n > 1 && i === this.last[k]) i = (i + 1) % n; this.last[k] = i; return k + i; },
  clip(k) { const [o, n] = this.idx[k]; return new Promise((ok, no) => Sound.ctx.decodeAudioData(this.bin.slice(this.at + o, this.at + o + n), ok, no)); },
  stop() { this.seq++; try { this.src?.stop(); } catch { } this.src = null; this.busy = this.pr = 0; Sound.duck(false); },
  /* الجملة الأهم تقاطع الأقل أهمية، والمتساوية تُترك */
  async say(keys, pr = 1, delay = 0) {
    if (opt.voice === 'off' || !this.idx || !Sound.ctx || !Sound.on) return; const now = Sound.ctx.currentTime; if (now < this.busy && pr <= this.pr) return; this.stop(); const id = this.seq, ks = keys.map(k => this.pick(k)).filter(Boolean); if (!ks.length) return; this.pr = pr; this.busy = now + 3 + delay; this.log.push(ks.join('+')); if (this.log.length > 200) this.log.shift();
    try { const B = await Promise.all(ks.map(k => this.clip(k))); if (id !== this.seq) return; let t = Math.max(Sound.ctx.currentTime + .02, now + delay); const end = t + B.reduce((a, b) => a + b.duration + .02, 0); this.busy = end + .25; Sound.duck(true); for (let i = 0; i < B.length; i++) { const s = Sound.ctx.createBufferSource(); s.buffer = B[i]; s.connect(Sound.vo); s.start(t); t += B[i].duration + .02; this.src = s; if (i === B.length - 1) s.onended = () => { if (id === this.seq) { Sound.duck(false); this.pr = 0; } }; } } catch { this.busy = 0; }
  },
  /* نداء لاعب من أرض الملعب: أخفض، وبطبقة صوت مختلفة لكل لاعب */
  async shout(k, p) { if (opt.voice === 'off' || !this.idx || !Sound.ctx || !Sound.on) return; const q = this.pick(k); if (!q) return; try { const b = await this.clip(q), c = Sound.ctx, s = c.createBufferSource(), g = c.createGain(), f = c.createBiquadFilter(); s.buffer = b; s.playbackRate.value = .94 + (p.id * 37 % 11) / 11 * .3; f.type = 'highpass'; f.frequency.value = 420; g.gain.value = .3; s.connect(f); f.connect(g); g.connect(Sound.m); g.connect(Sound.rv); s.start(); } catch { } },
};
/* ماذا يقول المعلق عند كل حدث */
function comment(e, d) {
  const v = Voice, nm = p => 'n:' + p.name;
  if (e === 'begin') { v.log = []; v.amb = 9; v.say(m.pens ? ['pens'] : ['start'], 2, .9); v.t2 = m.env ? m.env.rain ? 'rain' : m.env.light === 'dusk' ? '' : m.env.light : ''; return; }
  if (e === 'goal') { const g = m.goals, mine = g.filter(q => q.p === d.p && !q.og).length, S = m.score, df = S[d.team] - S[1 - d.team], k = d.og ? ['own'] : [m.ball.hdr ? 'headgoal' : v.far ? 'far' : 'goal', nm(d.p)]; if (!d.og && mine === 3) k.push('hat'); else if (df === 0) k.push('equal'); else if (df === 1) k.push('lead'); else if (d.min > 83) k.push('late'); v.say(k, 9, .25); return; }
  if (e === 'save') return v.say(['save'], 5, .1); if (e === 'punch') return v.say(['punch'], 5, .1); if (e === 'spill') return v.say(['spill'], 5); if (e === 'rush') return v.say(['rush'], 5, .2); if (e === 'post') return v.say(['post'], 6);
  if (e === 'catch') { if (Math.random() < .35) v.say(['catch'], 2, .3); return; }
  if (e === 'kick') { v.amb = Math.max(v.amb, 3); if (d.kind === 'shot') { m.ball.hdr = false; v.far = Math.hypot(PL * m.dir[d.p.team] - d.p.x, d.p.z) > 22; v.sh = time; if (Math.random() < .7) v.say(['shot'], 4); } else if (d.kind === 'head') m.ball.hdr = true; else if (d.p.team === 0 || Math.random() < .6) { const h = Math.random(); if (d.kind === 'through' && h < .5) v.say(['through'], 3); else if (d.kind === 'lob' && Math.abs(d.p.z) > 18 && Math.abs(d.p.x) > 28 && h < .6) v.say(['cross'], 3); } return; }
  if (e === 'dead') { const i = d.info; if (i?.offside) return v.say(['offside'], 6, .2); if (i?.foul) return v.say(d.type === 'pen' ? ['pen'] : i.card ? [i.card === 'red' ? 'red' : 'yellow', nm(i.p)] : ['foul'], 7, .3); if (d.type === 'corner') return v.say(['corner'], 5, .3); if (d.type === 'goalkick' && time - (v.sh ?? -9) < 4) return v.say([m.ball.y > 2.4 ? 'over' : 'wide'], 5, .1); return; }
  if (e === 'tackle') { if (Math.random() < .3) v.say(['tackle'], 3); return; } if (e === 'skill') { if (Math.random() < .5) v.say(['skill'], 3); return; } if (e === 'sub') return v.say(['sub', nm(d.on)], 4); if (e === 'half') return v.say([m.half === 2 ? 'extra' : 'half'], 8, .4); if (e === 'second') return v.say(['second'], 6, .6); if (e === 'pensNext') return v.say(['pens'], 8, .5);
  if (e === 'pen' && !d.so) return; if (e === 'penRes') return v.say([d.out === 'goal' ? 'pgoal' : d.out === 'save' ? 'save' : 'pmiss'], 7, .1); if (e === 'replay') return v.say(['replay'], 3, .3); if (e === 'end') return v.say([m.winner < 0 ? 'draw' : m.winner === 0 ? 'win' : 'lose'], 9, 1.2);
}
/* حين يهدأ اللعب: من يحمل الكرة، والطقس، ونداءات الزملاء */
function commentTick(h) {
  if (m.state !== 'play') return; const v = Voice, o = m.ball.owner; v.amb -= h; v.cry = (v.cry ?? 6) - h;
  if (v.cry < 0 && o && o.i) { v.cry = 5 + Math.random() * 8; const c = m.pl.find(p => p.team === o.team && p !== o && !p.off && p.call > 0) || (Math.random() < .4 ? m.pl.find(p => p.team !== o.team && p.ln === 'df' && !p.off) : null); if (c) v.shout(c.team === o.team ? 'call' : 'mark', c); }
  if (v.amb > 0 || !o) return; v.amb = 7 + Math.random() * 8; if (v.t2) { v.say([v.t2], 1); v.t2 = ''; return; } const danger = Math.abs(o.x - PL * m.dir[o.team]) < 24, r = Math.random(); if (danger && r < .5) v.say(['chance'], 2); else if (r < .74) v.say(['with', 'n:' + o.name], 1); else v.say(['quiet'], 1);
}
