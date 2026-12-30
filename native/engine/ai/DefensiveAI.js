/* الدفاع الجماعي: خط واحد يتقدم ويتراجع معاً، ومراقبة الخطرين، وإغلاق المساحات. الضغط نفسه في PressingAI */
extend(class {
  defend(t, s, c, all, foes) {
    const K = this.plan(t), T = this.tm[t], G = CFG.team.line, b = this.ball, own = b.owner, lx = c.x * s, gx = -PL * s, left = new Set(all), D = this.human < 0 || this.hum(t), loose = D ? 1 : this.D.loose;
    const nd = own ? this.near(c.x, c.z, all)[1] : 5, facing = own ? Math.cos(angd(own.rot, s > 0 ? -Math.PI / 2 : Math.PI / 2)) > .1 : true, put = (p, x, z, v, role) => { this.put(p, x, z, v, role); left.delete(p); }, O = CFG.team.orders, od = new Map(all.map(p => [p, this.order(p)]));
    /* من ينتظر المرتدة لا يعود: يقف عند آخر مدافعيهم، جاهزاً للانطلاق */
    for (const p of all) if (od.get(p) === 'wait' && this.chase[t][0] !== p) { p.mark = null; put(p, Math.max(Math.min(this.offLine(t) - 1.5, lx + O.wait), -8), clamp(p.base[1] * 18 + c.z * .25, -26, 26), .7, 'zone'); }
    /* خط الدفاع يصعد إذا أدار حامل الكرة ظهره، ويتراجع إذا كان حراً ووجهه للمرمى */
    let L = lx * G.k - G.back + (own && !facing ? G.step : 0) - (own && facing && nd > 4.5 ? G.drop : 0); L = clamp(Math.min(L + K.line, lx - 1.5), G.min, G.max + K.line); T.L += (L - T.L) * .4; L = T.L;
    const back3 = all.filter(p => p.ln === 'df').length < 4, zone = p => { const [bx, bz] = p.base; if (p.ln === 'df' || back3 && Math.abs(bz) > .8 && lx < -14) return [L + (Math.abs(bz) < .4 ? -.8 : 0), clamp(bz * 20 + c.z * .42, -30, 30)]; if (p.ln === 'mf') return [Math.min(L + 11 + (bx + .25) * 13, Math.max(lx + 5, L + 7)), clamp(bz * 21 + c.z * .45, -30, 30)]; /* الجناح يعود خلف الكرة ويغلق جهته، ورأس الحربة يبقى أعلى */ const back = Math.abs(bz) > .45 && !K.counter && lx < G.trackFrom + Math.min(0, K.press) * 14; return [back ? clamp(lx - G.track, L + 9, 34) : Math.max(clamp(bx * 23 + lx * .55 - 8 + K.press * 6, lx - 13, 34), K.counter && p.ln === 'fw' ? 2 : -99), clamp(bz * (back ? 24 : 21) + c.z * .4, -28, 28)]; };
    /* يتعلم أثناء المباراة: من أي جهة يهاجمون؟ ومن أخطرهم؟ فتميل الكتلة إلى تلك الجهة ويُراقَب ذلك اللاعب عن قرب */
    const A = CFG.team.adapt, H = T.thr || (T.thr = {}), smart = !this.hum(t); if (own && lx < A.from && own.id !== T.seen) { T.seen = own.id; T.bias = (T.bias || 0) + (clamp(c.z * s / 22, -1, 1) - (T.bias || 0)) * A.learn; H[own.id] = (H[own.id] || 0) + (Math.abs(c.z) < 20 && lx < -28 ? 2 : 1); let sum = 0, mx = 0, id = -1; for (const k in H) { sum += H[k]; if (H[k] > mx) { mx = H[k]; id = +k; } } T.star = mx >= A.need && mx > sum * A.share ? id : -1; }
    this.pressing(t, s, c, all, foes, put, left, L); const lost = T.mode === 'counter', bz = smart ? (T.bias || 0) * s * A.shift * this.D.read : 0 /* الجهة بالنسبة إلى اتجاه اللعب، فلا تنقلب بعد الشوط */;
    /* المراقبة: كل خصم خطير له مدافع واحد. منطقة: يبقى أقرب إلى مكانه. رجل لرجل: يلتصق به */
    const th = foes.filter(o => o.i && o !== c && o.x * s < L + 27).sort((x, y) => x.x * s + Math.abs(x.z) * .25 - (y.x * s + Math.abs(y.z) * .25));
    for (const o of th) {
      const ox = o.x * s; let w = null, wv = 13.5; for (const p of left) { if (p.ln === 'fw' && !lost) continue; const z = zone(p); let v = hyp(z[0] - ox, z[1] - o.z) * .6 + hyp(p.x - o.x, p.z - o.z) * .45; if (p.mark === o.id) v -= od.get(p) === 'man' ? 9 : 3; if (od.get(p) === 'man') v -= 2; if (p.ln === 'mf' && ox < L + 5) v += ox < -33 ? 0 : 3; if (ox < -33 && Math.abs(o.z) < 16) v -= 5; if (p.ln === 'df' && ox > L + 13) v += 6; if (v < wv) { wv = v; w = p; } }
      if (!w) continue; w.mark = o.id; const l = hyp(gx - o.x, o.z) || 1, m0 = hyp(b.x - o.x, b.z - o.z) || 1, box = ox < -33, away = o.vx * s < -5.6, man = od.get(w) === 'man', star = smart && o.id === T.star, k = man ? 1 : (lost ? 1 : box ? 1.1 : star ? 1.7 : 2.7) * loose / K.tight, m = lost ? 1.4 : .7, z = zone(w); let W = Math.min(.97, (box || away ? .92 : (ox < L + 7 ? .62 : .38) * K.tight) / Math.sqrt(loose)); if (lost && hyp(o.x - c.x, o.z - c.z) < 16) W = .95; if (man) W = Math.max(W, O.tight); else if (star) W = Math.max(W, A.tight);
      let x = z[0] + ((o.x + (gx - o.x) / l * k + (b.x - o.x) / m0 * m) * s - z[0]) * W, zz = z[1] + (o.z - o.z / l * k + (b.z - o.z) / m0 * m - z[1]) * W; if (w.ln === 'df' && !away && !box) x = clamp(x, L - G.flat, L + G.out); if (w.ln === 'df' && away) x = Math.min(x, ox - .8); put(w, x, zz, box || away || lost || man ? .96 : .7 + K.press * .16, 'mark');
    }
    /* البقية في أماكنهم بالتشكيل، متقاربين، يميل كل منهم إلى خط التمرير القريب منه */
    for (const p of [...left]) {
      p.mark = null; let [x, z] = zone(p); z = clamp(z + bz, -31, 31); if (p.ln === 'mf' && own) { let g = null, gv = 99; for (const o of th) { const v = o.x * s + Math.abs(o.z) * .3, d = hyp(p.x - o.x, p.z - o.z); if (d < 16 && v < gv) { gv = v; g = o; } } if (g) { const u = .62, k = CFG.team.press.tilt; x = x * (1 - k) + (c.x + (g.x - c.x) * u) * s * k; z = z * (1 - k) + (c.z + (g.z - c.z) * u) * k; x = Math.max(x, L + 3); } }
      const far = p.ln === 'fw' ? p.x * s > lx + 1 && x < lx + 1 : p.ln === 'df' && Math.abs(p.x * s - x) > 2; put(p, x, z, far ? G.hurry + Math.min(0, K.press) * .28 /* الفريق الهادئ يعود دون عجلة فلا يستهلك لياقته */ : (p.ln === 'fw' ? .66 : .74) + K.press * (lx > -15 ? .18 : .06), 'zone');
    }
  }
});
