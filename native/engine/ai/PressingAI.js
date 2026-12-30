/* الضغط على حامل الكرة: متى؟ ومن يضغط؟ ومن يغطي خلفه؟ ومن يغلق التمرير؟ ومن يحمي المساحة؟ ومتى يتراجع الفريق؟
   أربعة أدوار فقط تتحرك مع الكرة، والبقية يحفظون التشكيل. */
extend(class {
  pressing(t, s, c, all, foes, put, left, L) {
    const K = this.plan(t), T = this.tm[t], P = CFG.team.press, b = this.ball, own = b.owner, lx = c.x * s, gx = -PL * s, pr = this.chase[t][0], cov = this.chase[t][1], l = hyp(gx - c.x, c.z) || 1, ux = (gx - c.x) / l, uz = -c.z / l;
    const facing = own ? Math.cos(angd(own.rot, s > 0 ? -Math.PI / 2 : Math.PI / 2)) > .1 : true, lost = this.hasT < K.hunt && lx > P.counterZone;
    /* مهاجموهم أكثر من مدافعينا خلف الكرة؟ نتراجع ونؤخر بدل أن نندفع */
    let up = 0, dn = 0; for (const o of foes) if (o.i && o.x * s < lx + 4) up++; for (const p of all) if (p.x * s < lx - 1) dn++;
    T.mode = lost && K.press > -1.2 ? 'counter' : up > dn + 1 && lx < 8 ? 'delay' : K.press > .4 && lx > -14 ? 'high' : lx < -30 ? 'box' : 'block';
    /* هل يستحق الأمر الضغط الآن؟ على الخط، أو ظهره للمرمى، أو لمسة ثقيلة، أو فقدنا الكرة للتو، أو تعليمات المدرب */
    T.trig = !!own && T.mode !== 'delay' && (Math.abs(c.z) > 26 || !facing || this.po.gap > 1.05 || this.po.s === 'receive' && this.po.at < .3 || T.mode === 'counter' || lx < -34 || pr && this.order(pr) === 'press' || T.mode === 'high');
    /* أخطر من يمكنه الاستلام الآن: زميل متقدم وخط التمرير إليه مفتوح */
    const on = !!own || !!b.target && b.target.team !== t; let out = null, ov = -1; if (on) for (const o of foes) { if (!o.i || o === c) continue; const d = hyp(o.x - c.x, o.z - c.z); if (d < 5 || d > 30) continue; const v = this.worth(-o.x * s, o.z) + Math.min(1.5, this.lane(c.x, c.z, o.x, o.z, all)) * .08 - d * .004 + (o.run > 0 ? .08 : 0); if (v > ov) { ov = v; out = o; } } T.out = out;
    /* 1. الضاغط يقترب من زاوية تحجب هذا الزميل بظله، لا من خط مستقيم */
    if (pr) { let x = c.x + ux * 1.5, z = c.z + uz * 1.5; if (out && hyp(pr.x - c.x, pr.z - c.z) > 2.5) { const d = hyp(out.x - c.x, out.z - c.z) || 1; x += (out.x - c.x) / d * P.shadow; z += (out.z - c.z) / d * P.shadow; } put(pr, x * s, z, 1, 'press'); pr.sx = x; pr.sz = z; }
    if (!on) return; const pr0 = cov ? cov.awr : .75;
    /* 2. المغطي خلف الضاغط من جهة العمق */
    if (cov && left.has(cov)) { const k = lx < -34 ? P.coverBox : P.cover; put(cov, (c.x + ux * k) * s, c.z + uz * k - Math.sign(c.z) * 1.4, .95, 'cover'); }
    /* 3. من يقف في خط التمرير إلى الأخطر */
    /* يقرأ اللعب أولاً: بعد كل تمريرة يحتاج لحظة قبل أن يغلق الخط، والأذكى دفاعياً أسرع */ if (out && left.size > 4 && (lost || lx < -28 || !own || this.t - (own.got || 0) > P.read * (1.5 - pr0))) { const u = P.lane, x = c.x + (out.x - c.x) * u, z = c.z + (out.z - c.z) * u; let w = null, wd = 9; for (const p of left) { if (p.ln === 'df' && p.x * s < L + 3) continue; const d = this.eta(p, x, z) * 6 - (p.role === 'lane' ? 1.5 : 0) - p.awr; if (d < wd) { wd = d; w = p; } } if (w) put(w, Math.max(x * s, L + 2), z, .92, 'lane'); }
    /* 4. حارس المساحة أمام قلبي الدفاع */
    if (lx < 22) { const x = Math.min(L + P.guard, lx - 2), z = clamp(c.z * .4, -11, 11); let w = null, wd = 20; for (const p of left) { if (p.ln !== 'mf') continue; const d = hyp(p.x * s - x, p.z - z) + (p.base[0] + .4) * 9 - (p.role === 'guard' ? 3 : 0); if (d < wd) { wd = d; w = p; } } if (w) put(w, x, z, .85, 'guard'); }
  }
});
