/* اختيار هدف التمريرة */
extend(class {
  lane(ax, az, bx, bz, foes, t) { let m = 9; const dx = bx - ax, dz = bz - az, L = dx * dx + dz * dz || 1; for (const o of foes) { const u = clamp(((o.x - ax) * dx + (o.z - az) * dz) / L, 0, 1); if (u < .04) continue; const d = hyp(ax + dx * u - o.x, az + dz * u - o.z) - u * Math.sqrt(L) / 15 * 2.6; if (d < m) m = d; } return m; }
  /* قيمة أن تكون الكرة هنا لفريقي، من 0 إلى 1: التقدم في الملعب، والقرب من المرمى */
  worth(lx, z) { const d = hyp(PL - lx, z); return .1 + .24 * clamp((lx + PL) / (2 * PL), 0, 1) + .66 * Math.exp(-d / 14) * (1 - .25 * Math.min(1, Math.abs(z) / 34)); }
  /* احتمال نجاح التمريرة: هل يصل مدافع إلى خطها قبل الكرة؟ وكم حول المستلم من مساحة؟ وهل هو مستعد؟ ودقة الممرر والضغط عليه.
     الأرضية تُقطع على طول الطريق، والعالية عند هبوطها فقط */
  /* بأي سرعة يجب أن تصل التمريرة؟ قريبة هادئة، وبعيدة قوية. ومن حوله خصم يحتاجها أسرع، والحر يأخذها على راحته، والمنطلق تسبقه */
  weigh(m, d, near, p = null) { const W = CFG.ball.pass.weight; /* الممرر الماهر يضربها أقوى وأنظف فيربح زميله الوقت، والضعيف تصل كرته ثقيلة */ return (p ? clamp((p.pas - W.mid) * W.skill, -1.6, 2) * clamp(d / 12, .4, 1.2) : 0) + W.near + (W.far - W.near) * smooth01((d - W.from) / W.over) + (near < W.tight ? W.press * (1 - near / W.tight) : near > W.open ? -W.calm : 0) + (m && m.sp > 4.5 ? W.run : 0); }
  passChance(p, m, x, z, high, foes, press) {
    const b = this.ball, dx = x - b.x, dz = z - b.z, L = hyp(dx, dz) || 1, B = CFG.ball.pass, ar = this.weigh(m, L, 4, p), v0 = high ? B.air : Math.min(B.max, rollV(L, ar, 1)), v1 = high ? B.air - 2 : ar; let worst = 9, open = 9, crowd = 0;
    for (const o of foes) {
      const od = hyp(o.x - x, o.z - z); if (od < open) open = od; if (od < 4) crowd++; let u = ((o.x - b.x) * dx + (o.z - b.z) * dz) / (L * L); if (u < .03) continue; u = Math.min(1, high ? Math.max(.86, u) : u);
      const px = b.x + dx * u, pz = b.z + dz * u, l = hyp(o.x + o.vx * .25 - px, o.z + o.vz * .25 - pz); if (l > 9) continue; const fr = CFG.ball.decide.face; if (!high && u * L < 2.8 && l < fr) worst = Math.min(worst, (l - fr) * .8); /* واقف في وجه الكرة عند خروجها: جسمه يسدّها ولا يحتاج رد فعل */ const tb = u * L / (v0 - (v0 - v1) * u * .5) * (high ? 1 : 1 + u * L * B.lag), to = Math.max(0, l - (o.i ? .85 : 1.3)) / 7 + (.34 - o.rea * .18), g = to - tb; if (g < worst) worst = g;
    }
    const lane = 1 / (1 + Math.exp(-(worst + .1) / .16)), room = .72 + .28 * Math.min(1, open / 3.2) - Math.max(0, crowd - 1) * .05, face = m && m.sp > 2.5 ? Math.cos(angd(Math.atan2(m.vx, m.vz), Math.atan2(dx, dz))) * .03 : 0;
    return clamp(lane * room * (1 - Math.max(0, L - 8) * (.0085 + (.85 - p.pas) * .02) - (press < 1.8 ? .1 * (1.6 - p.com) : 0)) * (high ? .9 : 1) + face - Math.max(0, Math.abs(angd(Math.atan2(dx, dz), p.rot)) - CFG.ball.pass.turn.free - .6) * CFG.ball.pass.turn.risk * (press < 3 ? 1 : .4), .02, .98);
  }
  /* هدف التمريرة من ضغطة المستخدم: اتجاه العصا أولاً، ثم أفضل زميل في ذلك الاتجاه: نجاح التمريرة، والمساحة، والمسافة التي تناسب القوة، وموقعه من المرمى. لا يختار الأقرب آلياً */
  pickTarget(p, ax, az, ideal, through, cone) {
    const H = this.hum(p.team) && AST(this.U[p.team].help), pro = H && this.U[p.team].help === 2 && !(this.state === 'set'); if (!cone) cone = H ? pro ? .5 : H.cone : 1.05;
    const s = this.dir[p.team], line = this.offLine(p.team), foes = this.act(1 - p.team), press = this.pressure(p), help = H ? H.lane / 6 : 1; let best = null, bs = 1e9; const a0 = Math.atan2(ax, az), here = this.worth(p.x * s, p.z);
    for (const m of this.act(p.team)) {
      if (m === p) continue; const dx = m.x - p.x, dz = m.z - p.z, d = hyp(dx, dz); if (d < (cone > 3 ? 1.5 : 3) || d > 48) continue;
      const a = Math.abs(angd(Math.atan2(dx, dz), a0)); if (a > cone) continue; const t = d / 16, x = clamp(m.x + m.vx * t, 1 - PL, PL - 1), z = clamp(m.z + m.vz * t, 1 - PW, PW - 1);
      let v = a * 20 + Math.abs(d - ideal) * .38; if (!m.i) v += 14; if (m.x * s > line + .4) v += 12; if (m.call > 0) v -= 2; if (through && m.run > 0 && m.runTo) v -= m.runK === 'decoy' ? 2 : 5; if (through) v -= m.base[0] * 6;
      v += ((1 - this.passChance(p, m, x, z, ideal > 30, foes, press)) * 13 - clamp((this.worth(x * s, z) - here) * 9, -1.5, 2.5)) * help;
      if (v < bs) { bs = v; best = m; }
    }
    /* لا زميل في جهة العصا؟ نوسّع البحث، ثم أقرب زميل مناسب ولو كان خلفه: لا يرسل الكرة إلى الفراغ */ return best || (cone < 3 && !pro ? this.pickTarget(p, ax, az, ideal, through, cone < 1.5 ? 1.75 : 3.2) : null);
  }
  pass(p, ax, az, pow, type, mod = '') { /* type: pass | through | lob. mod: chip بينية فوق الدفاع، power سريعة، one مرّر وانطلق */
    const a = this.aimPass(p, ax, az, pow, type, mod); this.passTo(p, a.m, type, ax, az, a.ideal, a.free, mod, a.spot);
    if (mod !== 'one' && type === 'pass' && a.m && p.i && this.hum(p.team) && this.state === 'play') this.giveGo(p, a.m, CFG.ball.decide.giveGo); /* لاعبك يتحرك بعد التمريرة كزملائه */
    if (mod === 'one' && p.i && this.state === 'play') { const s = this.dir[p.team]; p.run = 2.2; p.runTo = [clamp(Math.min(p.x * s + 15, Math.max(this.offLine(p.team) - .4, p.x * s + 4)) * s, 3 - PL, PL - 3), clamp(p.z + (a.m && a.m.z > p.z ? -3 : 3), -30, 30)]; p.role = 'run'; p.call = 1.4; }
  }
  /* أين ستذهب التمريرة؟ بمساعدة: إلى أفضل زميل. يدوي: إلى النقطة التي تشير إليها بالضبط، والقوة هي المسافة */
  aimPass(p, ax, az, pow, type, mod = '') {
    const ideal = type === 'lob' ? 16 + pow * 28 : 9 + pow * 24, hu = this.hum(p.team);
    if (type === 'through' && hu && this.state === 'play' && this.U[p.team].help !== 2) { const q = this.aimThrough(p, ax, az, pow, ideal + 5, mod === 'chip' || p.thk === 1 ? 1 : p.thk); if (q) return { m: q.m, spot: q.spot, ideal, free: false }; }
    if (!(this.hum(p.team) && this.U[p.team].help === 2) || this.state === 'set') return { m: this.pickTarget(p, ax, az, ideal, type === 'through'), ideal, free: false };
    const x = clamp(p.x + ax * ideal, -PL + .5, PL - .5), z = clamp(p.z + az * ideal, -PW + .5, PW - .5); let m = null, mv = 99; for (const q of this.act(p.team)) { if (q === p || !q.i) continue; const a = Math.abs(angd(Math.atan2(q.x - p.x, q.z - p.z), Math.atan2(ax, az))), v = hyp(q.x - x, q.z - z); if ((a < AST(2).cone || v < 7) && v < mv) { mv = v; m = q; } }
    return { m: mv < 16 ? m : null, ideal, free: true, x, z };
  }
  /* بأي جزء من القدم؟ كعب إلى من خلفه، وخارج القدم القوية بدل الضعيفة وهو يجري، ومقدمة القدم للبعيدة، ورفعة فوق ساق مدافع قريب، وإلا فباطن القدم */
  /* كم متراً من هذه النقطة إلى خط الملعب في اتجاه الكرة؟ */
  roomTo(x, z, dx, dz) { const a = Math.abs(dz) > .01 ? (dz > 0 ? PW - z : z + PW) / Math.abs(dz) : 99, b = Math.abs(dx) > .01 ? (dx > 0 ? PL - x : x + PL) / Math.abs(dx) : 99; return Math.max(0, Math.min(a, b)); }
  /* زمن تدحرج التمريرة: تنزلق وتبطئ أول الطريق، فتحتاج البعيدة أكثر من متوسط السرعتين */
  rollT(d, v0, v1) { return 2 * d / (v0 + v1) * (1 + d * CFG.ball.pass.lag); }
  passStyle(p, dir, far, ft) {
    if (this.state !== 'play' || !p.i) return ''; const S = CFG.ball.pass.style, rel = angd(dir, p.rot), A = Math.abs(rel), foes = this.act(1 - p.team), [, od] = this.near(p.x, p.z, foes), sk = (p.pas + p.dri) / 2;
    if (A > S.heel && far < S.heelFar && sk > S.skill && (od < 3.5 || p.sp > 2.5) && Math.random() < S.heelOdds * (this.hum(p.team) ? 2 : 1)) return 'heel'; if (A > .6 && A < 1.6 && ft !== p.foot && far < S.outFar && (p.sp > 3 || p.wf < .7) && sk > S.skill - .08) return 'out';
    const b = this.ball, dx = Math.sin(dir), dz = Math.cos(dir); if (A < 1.1 && far > 7 && far < S.dinkFar) for (const o of foes) { const u = (o.x - b.x) * dx + (o.z - b.z) * dz, w = Math.abs((o.x - b.x) * dz - (o.z - b.z) * dx); if (u > .7 && u < Math.min(5, far * .55) && w < .55) return 'dink'; }
    return far > S.drive && A < 1.2 ? 'drive' : '';
  }
  /* هل يقف مدافع قريباً من خط التمريرة؟ يعيد جهة الالتفاف حوله: 1 أو -1، أو 0 */
  bendSide(p, dx, dz, d) { const S = CFG.ball.pass.style, b = this.ball; if (d < S.curlMin || d > S.curlMax || p.pas < S.curlSkill) return 0; let s = 0, best = S.curlNear; for (const o of this.act(1 - p.team)) { const u = (o.x - b.x) * dx + (o.z - b.z) * dz; if (u < d * .25 || u > d * .8) continue; const w = (o.x - b.x) * dz - (o.z - b.z) * dx; if (Math.abs(w) < best) { best = Math.abs(w); s = w > 0 ? -1 : 1; } } return s; }
  passTo(p, m, type, ax, az, ideal, free, mod = '', spot = null) {
    const s = this.dir[p.team], b = this.ball; let tx, tz, soon = CFG.ball.pass.arrive;
    const thr = this.state === 'set' && this.sp.type === 'throw';
    if (m && !free) {
      /* نقطة اللقاء: زمن وصول الكرة يحدد مكان الزميل، ومكانه يحدد زمن الوصول. ثلاث جولات تكفي */
      const d0 = hyp(m.x - b.x, m.z - b.z), arr = type === 'through' ? CFG.ball.pass.through + clamp((p.pas - CFG.ball.pass.weight.mid) * CFG.ball.pass.weight.skill, -1.6, 2) * .5 : this.weigh(m, d0, this.pressure(m), p); soon = arr; tx = m.x; tz = m.z;
      for (let k = 0; k < 3; k++) { const d = hyp(tx - b.x, tz - b.z), t = type === 'lob' ? clamp(d / CFG.ball.pass.air, .85, 2.9) : this.rollT(d, Math.min(CFG.ball.pass.max, rollV(d, arr, type === 'through' ? 0 : 1)), arr); tx = m.x + m.vx * t * .95; tz = m.z + m.vz * t * .95; }
      /* إلى القدم البعيدة عن المدافع */
      if (type === 'pass') { const [o, od] = this.near(m.x, m.z, this.act(1 - p.team)); if (o && od < 3) { tx += (m.x - o.x) / (od || 1) * .45; tz += (m.z - o.z) / (od || 1) * .45; } }
      if (spot) { tx = spot.x; tz = spot.z; this.thruRun(m, tx, tz, 2.6); }
      else if (type === 'through') {
        if (m.run > 0 && m.runTo) { const rx = m.runTo[0] - m.x, rz = m.runTo[1] - m.z, l = hyp(rx, rz) || 1, g = clamp(d0 * .42, 5.5, Math.max(6, Math.min(13, l + 2))); tx = m.x + rx / l * g; tz = m.z + rz / l * g; }
        else { const g = clamp(d0 * .32, 5, 10); tx += s * g + (ax || 0) * 2; tz += (az || 0) * 3; }
        tx = clamp(tx, -PL + 2.5, PL - 2.5); m.run = 2; m.runTo = [tx, tz]; m.role = 'run'; m.call = 0; }
      tx = clamp(tx, -PL + 1, PL - 1); tz = clamp(tz, -PW + .8, PW - .8);
    } else { tx = p.x + ax * ideal; tz = p.z + az * ideal; }
    let dx = tx - b.x, dz = tz - b.z, d = hyp(dx, dz) || 1;
    /* الجسم لا يواجه الهدف: التمريرة أقل دقة وأضعف، كتمريرة الكعب */
    const B = CFG.ball.pass.turn, tw = this.state === 'play' && p.i ? Math.max(0, Math.abs(angd(Math.atan2(dx, dz), p.rot)) - B.free) * (p.sty === 'heel' ? .35 : p.sty === 'out' ? .3 : 1) : 0, soft = 1 - Math.min(.3, tw * B.soft);
    /* الخطأ في الجهة وفي القوة معاً: يكبر مع الضغط والتعب والجري السريع واختلال التوازن */ const er = (1.12 - p.pas) * (this.pressure(p) < 1.6 ? 1 + (1.55 - p.com) * .75 : 1) * (1 + CFG.player.fatigue.pass * (1 - p.stam) + CFG.player.puff.pass * this.gasp(p)) * CFG.ball.pass.err * (this.hum(p.team) ? AST(this.U[p.team].help).passErr : 1) * (p.weak ? 1 + (TUNE.foot.pass - 1) * (1.7 - p.wf) / .9 : 1) * (spot ? .7 : 1) * (1 + tw * B.err) * ({ heel: 1.45, out: 1.15, drive: 1.05 }[p.sty] || 1) * (1 + (this.state === 'play' && p.i ? this.offBal(p, '') * CFG.ball.pass.weight.bal + Math.max(0, p.sp - 5.5) * .07 : 0)), e = gauss() * er * (type === 'lob' ? .22 : .16), hvy = 1 + clamp(gauss() * er * (type === 'lob' ? .16 : CFG.ball.pass.weight.err), -.22, .22), c = Math.cos(e), n = Math.sin(e);
    [dx, dz] = [(dx * c - dz * n) / d, (dx * n + dz * c) / d];
    /* التمريرة لا تخرج من الملعب وحدها: نقطتها داخل الخط، وتصل بسرعة تموت قبله إن لم يلحقها أحد */
    const IN = CFG.ball.pass.inside, keep = this.state === 'play' && p.i && !thr && !(free && this.hum(p.team)); let cap = 99, near = 0;
    if (keep) { const ex = b.x + dx * d, ez = b.z + dz * d, ix = clamp(ex, -PL + IN.goal, PL - IN.goal), iz = clamp(ez, -PW + IN.side, PW - IN.side); if (ix !== ex || iz !== ez) { dx = ix - b.x; dz = iz - b.z; d = hyp(dx, dz) || 1; dx /= d; dz /= d; } const room = Math.max(0, this.roomTo(ix, iz, dx, dz) - IN.stop); cap = Math.max(IN.min, Math.sqrt(IN.k * room)); near = clamp(1 - room / IN.lob, 0, 1); }
    /* العرضية من الطرف: مقوسة بحسب القدم. اليمنى تلفها إلى يسار الممرر، واليسرى بالعكس. وlow: أرضية سريعة أمام المرمى */
    const safe = keep && this.hum(p.team); /* لمستخدم لا يرى الخط: لا تخرج وحدها */
    const X = CFG.ball.cross, lx = b.x * s, wing = type === 'lob' && p.i && !thr && Math.abs(b.z) > X.wide && lx > X.deep && tx * s > 33 && Math.abs(tz) < 16;
    if (type === 'lob' && mod === 'low') { const v = Math.min(CFG.ball.pass.max, rollV(d, CFG.ball.pass.arrive) * X.low); this.kick(p, dx * v, rnd(0, .8), dz * v, 'pass', m, v / BR * .6); this.ball.cross = this.ball.kick; return; }
    if (thr) { d = Math.min(d, 24); b.y = 2; const [vx, vy, vz] = loftBall(b, b.x + dx * d, .8, b.z + dz * d, clamp(d / 13, .5, 1.5), -8); this.kick(p, vx, vy, vz, 'lob', m, -8); return; }
    if (type === 'through' && (spot ? spot.k === 2 : mod === 'chip')) { /* تهبط قبل نقطة اللقاء ثم تتدحرج إليها */ const Q = CFG.ball.thru, g = d * hvy * (spot ? Q.land : 1), t = spot ? this.chipTime(g) : clamp(d / 17, .95, 2.5), [vx, vy, vz] = loftBall(b, b.x + dx * g, BR, b.z + dz * g, t, Q.back); p.last_pass = 'chip'; this.kick(p, vx, vy, vz, 'lob', m, Q.back); if (spot && m) this.thruMark(m, tx, tz); return; }
    if (type === 'lob') { d = clamp(d * (keep ? 1 + (hvy - 1) * (1 - near) : hvy), 8, 55); const bk0 = wing ? -X.back : -22, box = m && (PL - tx * s) < 16 && Math.abs(tz) < 14, [vx, vy, vz, bk] = loftIn(b, b.x + dx * d, box && d > 13 ? 1.75 : BR, b.z + dz * d, clamp(d / (wing ? CFG.ball.cross.air : CFG.ball.pass.air), .85, 2.9), bk0, wing ? X.curl * p.side : 0, safe); this.kick(p, vx, vy, vz, 'lob', m, bk, wing ? X.curl * p.side : 0); if (wing) this.ball.cross = this.ball.kick; return; }
    /* شبه مساعدة: القوة التي ضغطتها تسرّع التمريرة أو تبطئها حول القوة المناسبة */
    const mix = !free && m && ideal && !spot && this.hum(p.team) ? AST(this.U[p.team].help).powMix : 0, v = Math.min(CFG.ball.pass.max, rollV(d, spot ? spot.arr : Math.min(cap, free ? CFG.ball.pass.free : soon), spot ? 0 : 1) * soft * (cap < soon && !spot ? Math.min(1.03, hvy) : hvy) * (mod === 'power' ? TUNE.passHard : 1) * (mix > 0 && mix < 1 ? 1 + mix * clamp((ideal - d) / d, -.4, .6) * .45 : 1));
    /* النوع نفسه يغيّر الكرة: الكعب قصير وهادئ، والقوية تنزلق فوق العشب، وخارج القدم والملتفة تنحنيان، والرفعة تعبر فوق الساق ثم تتدحرج */
    const ST = CFG.ball.pass.style, k = p.sty; if (this.state === 'play' && p.i && type === 'pass') {
      if (k === 'dink' && cap > ST.beyond) { const c0 = d * .72, [vx, vy, vz, bk] = loftIn(b, b.x + dx * c0, BR, b.z + dz * c0, clamp(d / 14, .55, 1.7), -ST.dinkBack, 0, safe); p.last_pass = k; this.kick(p, vx, vy, vz, 'pass', m, bk); return; }
      if (k === 'drive' && d > ST.low && cap > ST.beyond) { /* طويلة منخفضة: تطير بارتفاع الصدر ثم تنزلق إلى قدمه */ const g = d * ST.lowLand, [vx, vy, vz, bk] = loftIn(b, b.x + dx * g, BR, b.z + dz * g, g / ST.lowAir, -ST.lowBack, 0, safe); p.last_pass = 'low'; this.kick(p, vx, vy, vz, 'pass', m, bk); return; }
      const bd = this.bendSide(p, dx, dz, d), wy = k === 'out' ? ST.outSpin * p.side : k !== 'heel' && bd ? ST.curl * bd : 0, V = k === 'heel' ? Math.min(v, ST.heelMax) : k === 'drive' ? Math.min(CFG.ball.pass.max, v * 1.04) : v; p.last_pass = k || (wy ? 'curl' : 'inside');
      if (wy) { const e2 = bendAim(b, dx * V, dz * V, wy, d, PSPIN), c2 = Math.cos(e2), n2 = Math.sin(e2); [dx, dz] = [dx * c2 + dz * n2, dz * c2 - dx * n2]; } this.kick(p, dx * V, k === 'drive' ? rnd(.9, 1.9) : 0, dz * V, 'pass', m, V / BR * PSPIN, wy); return;
    } p.last_pass = type;
    if (spot && m) { let ux = dx, uz = dz; if (spot.wy) { const e2 = bendAim(b, dx * v, dz * v, spot.wy, d), c2 = Math.cos(e2), n2 = Math.sin(e2); ux = dx * c2 + dz * n2; uz = dz * c2 - dx * n2; p.last_pass = 'bend'; } this.kick(p, ux * v, 0, uz * v, 'pass', m, v / BR * .75, spot.wy); this.thruMark(m, tx, tz); return; }
    this.kick(p, dx * v, 0, dz * v, 'pass', m, v / BR * PSPIN);
  }
});
