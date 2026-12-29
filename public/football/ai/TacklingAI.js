/* المواجهة وافتكاك الكرة */
extend(class {
  /* من الأقوى في هذه المواجهة؟ موجب: المدافع o. الوعي الدفاعي والقوة والتوازن والسرعة والتعب ووضع الجسم */
  edge(o, p) { const W = CFG.duel.weights; return W.def * ((o.def + o.awr) / 2 - p.dri) + W.str * (o.str - p.str) + W.bal * (o.bal - p.bal) + W.speed * clamp((o.sp - p.sp) / 9, -.5, .5) * .5 + W.tired * (o.stam - p.stam) * .5 - (p.boost > 0 ? W.body : 0); }
  /* احتمال نجاح الافتكاك: ما سبق مع زاوية التدخل، وتوقيته: أسهل حين تبتعد الكرة عن القدم */
  duel(o, p, kind = 'stand') { const W = CFG.duel.weights, f = Math.cos(angd(Math.atan2(o.x - p.x, o.z - p.z), p.rot)); return 1 / (1 + Math.exp(-(CFG.duel[kind] + 3 * this.edge(o, p) + W.angle * (f > .2 ? .9 : f > -.4 ? .2 : -1.1) + W.timing * clamp((this.po.gap - .5) * 2.2, -.4, 1.2) + (p.dash > 0 ? .45 : 0) - (p.shield > 0 ? .5 : 0)))); }
  /* إبعاد الكرة عن الخطر: بعيداً وعالياً، والدقة لا تهم */
  clear(p, x, z, head = false) {
    const b = this.ball, s = this.dir[p.team], C = CFG.ball.clear; if (x * s < .15) x = .15 * s; const e = gauss() * .22 * (1.5 - p.com), a = Math.atan2(x, z) + e, d = head ? rnd(13, 19) : rnd(C.min, C.max) * (.8 + p.str * .25), X = clamp(b.x + Math.sin(a) * d, 2 - PL, PL - 2), Z = b.z + Math.cos(a) * d;
    const [vx, vy, vz] = loftBall(b, X, BR, Z, head ? 1.35 : C.t, head ? 0 : -16); this.kick(p, vx, vy, vz, head ? 'head' : 'clear', null, head ? 0 : -16); this.on('clear', p);
  }
  /* مدافع قريب أمام المسدد يرمي جسمه في خط التسديدة */
  brave(p, z) {
    const B = CFG.duel.brave, b = this.ball, s = this.dir[p.team], dx = PL * s - b.x, dz = z - b.z, L = hyp(dx, dz) || 1, fx = dx / L, fz = dz / L;
    for (const o of this.field(1 - p.team)) {
      if (o.an || o.stun > 0 || o.tk) continue; const u = (o.x - b.x) * fx + (o.z - b.z) * fz; if (u < .9 || u > B.far) continue; const w = (o.x - b.x) * -fz + (o.z - b.z) * fx, k = Math.abs(w); if (k > B.side || Math.random() > B.base + (o.awr - .6) * B.awr + (o.agg - .7) * .3 - (1 - o.stam) * .15) continue;
      this.anim(o, AN.poke, w > 0 === Math.cos(o.rot) * -fz - Math.sin(o.rot) * fx > 0 ? -1 : 1); o.mv = k < .55 ? 1 : 2; o.blk = b.kick; const v = Math.min(3.4, k * 5) * Math.sign(w || 1); o.vx = o.vx * .4 + fz * v; o.vz = o.vz * .4 - fx * v; return;
    }
  }
  /* تراجع واحتواء: يبقى بين حامل الكرة والمرمى ووجهه للكرة. وإن كان بعيداً عنه وقف في خط التمرير إلى أخطر خصم */
  contain(p, o, I, top) {
    const J = TUNE.jockey, s = this.dir[p.team], gx = -PL * s, d = hyp(gx - o.x, o.z) || 1, dd = hyp(o.x - p.x, o.z - p.z), ax = (gx - o.x) / d, az = -o.z / d; p.look = true;
    if (dd < J.near) { const k = J.gap, x = o.x + o.vx * .36 + ax * k + I.x * .9, z = o.z + o.vz * .36 + az * k + I.z * .9, e = hyp(x - p.x, z - p.z); this.go(p, x, z, dd > J.gap + 3 || o.sp > top * J.v ? top : Math.max(top * J.v, Math.min(top, o.sp + e)), .12); return; }
    let r = null, rv = 1e9; for (const q of this.act(1 - p.team)) { if (q === o || !q.i) continue; const dx = q.x - o.x, dz = q.z - o.z, L = hyp(dx, dz); if (L < 6 || L > 34) continue; const u = clamp(((p.x - o.x) * dx + (p.z - o.z) * dz) / (L * L), .3, .8), v = hyp(o.x + dx * u - p.x, o.z + dz * u - p.z) + (q.x * s) * .12 - (I.mag > .25 ? (dx * I.x + dz * I.z) / L * 3 : 0); if (v < rv) { rv = v; r = [o.x + dx * u, o.z + dz * u]; } }
    if (r) this.go(p, r[0], r[1], top * .92, .25); else this.go(p, o.x + ax * 8, o.z + az * 8, top * .9, .4);
  }
  /* تدخل مباشر وهو واقف: خطوة نحو الكرة ثم حكم. الفشل يترك المدافع خلف اللعب لحظة */
  tackle(p) {
    const T = TUNE.tackle, b = this.ball, d = hyp(b.x - p.x, b.z - p.z); if (p.tkCd > 0 || p.tk || p.stun > 0 || p.an === AN.slide || p.an === AN.fall) return false;
    if (d > T.far) return this.dash(p); /* بعيد عن الكرة: يندفع ليصل أولاً */
    const a = Math.atan2(b.x + b.vx * T.t - p.x, b.z + b.vz * T.t - p.z), v = Math.min(6.5, 2.4 + d * 2.1), w = this.rootWarp('poke', T.t, T.t); p.vx = (p.vx * .4 + Math.sin(a) * v) * w; p.vz = (p.vz * .4 + Math.cos(a) * v) * w; this.anim(p, AN.poke); p.face = a; p.faceT = .35; p.tk = { t: T.t }; p.tkCd = T.cd; return true;
  }
  tackleHit(p, h) {
    if ((p.tk.t -= h) > 0) return; p.tk = null; const T = TUNE.tackle, b = this.ball, o = b.owner; if (!o || o.team === p.team || o.an === AN.hold || p.stun > 0) return;
    if (hyp(b.x - p.x, b.z - p.z) > T.reach) { p.stun = T.miss; return; } const f = Math.cos(angd(Math.atan2(p.x - o.x, p.z - o.z), o.rot)), hu = this.hum(p.team);
    const ch = clamp(this.duel(p, o) + (hu ? [.1, .03, -.02][this.U[p.team].help] : 0), .05, .94);
    if (Math.random() < ch) { this.steal(p, o, .72); return; } if (Math.random() < (f < -.4 ? T.foul : CFG.duel.foul.side * (.5 + p.agg * .7))) { this.foul(p, o); return; } p.stun = T.miss;
  }
  steal(o, p, keep) {
    const b = this.ball; p.cd = .75; p.stun = .38; this.on('tackle', o); b.last = o; b.lastTeam = o.team; b.passBy = null; b.flags = null; b.kick++;
    if (Math.random() < keep) this.gain(o, 'tackle'); else { this.free(); b.kind = 'loose'; const a = Math.atan2(b.x - o.x, b.z - o.z) + rnd(-.9, .9), v = rnd(3, 7); b.vx = Math.sin(a) * v; b.vz = Math.cos(a) * v; o.cd = .15; this.path = this.predict(); this.tick = 0; }
  }
  slide(p) {
    const late = p.tkCd > TUNE.tackle.cd - .35 && p.an !== AN.fall; /* سحبة على «تدخل»: يتحول التدخل الواقف إلى انزلاق */
    if (p.stun > 0 && !late || p.an === AN.slide) return; if (late) { p.stun = 0; p.tk = null; } const b = this.ball; let a = p.rot; if (hyp(b.x - p.x, b.z - p.z) < 5) a = Math.atan2(b.x + b.vx * .15 - p.x, b.z + b.vz * .15 - p.z);
    this.anim(p, AN.slide); p.rot = a; p.vx = Math.sin(a) * 9.2; p.vz = Math.cos(a) * 9.2; p.slid = false; this.on('slide');
  }
  slideHit(p) {
    const b = this.ball; if (p.slid || p.at > .5) return; const o = b.owner, at = (x, z) => hyp(x - p.x - Math.sin(p.rot) * .6, z - p.z - Math.cos(p.rot) * .6); let d = at(b.x, b.z);
    if (this.past && d > .85 && d < 2.2) { const g = this.past(p.team); if (g && g.o === o && g.y < .7) d = Math.min(d, at(g.x, g.z)); } /* أونلاين: نحكم بما كان على شاشة المنزلق */
    if (d < .85 && b.y < .7 && (!o || o.team !== p.team && o.an !== AN.hold)) {
      p.slid = true; if (o && o.i && !o.an && o.hopT !== b.kick && Math.random() < (o.boost > 0 ? .75 : clamp(.36 + (o.dri + o.rea - p.def - p.awr) * .5, .08, .7))) { o.hopT = b.kick; this.anim(o, AN.hop); return; } const clean = o ? Math.random() < clamp(.86 + this.edge(p, o) * .3, .55, .97) * (Math.abs(angd(p.rot, o.rot)) < .8 ? .55 : 1) : true;
      if (clean) { if (o) { o.stun = .6; o.cd = .8; this.drop(o, p); this.knock(o, CFG.rules.injury.fall); } this.free(); b.last = p; b.lastTeam = p.team; b.kind = 'loose'; b.passBy = null; b.flags = null; b.kick++; b.target = null; const v = rnd(5, 9); b.vx = Math.sin(p.rot) * v; b.vz = Math.cos(p.rot) * v; b.vy = rnd(0, 2); p.cd = .5; this.path = this.predict(); this.on('tackle', p); return; }
      this.foul(p, o); return;
    }
    for (const q of this.act(1 - p.team)) if (hyp(q.x - p.x, q.z - p.z) < .62 && q.an !== AN.fall) { p.slid = true; if (Math.random() < .8) this.foul(p, q); return; }
  }
});
