/* الدفاع الجماعي: خط واحد يتقدم ويتراجع معاً، ومراقبة الخطرين، وإغلاق المساحات. الضغط نفسه في PressingAI */
extend(class {
  defend(t, s, c, all, foes) {
    const K = this.plan(t), T = this.tm[t], G = CFG.team.line, b = this.ball, own = b.owner, lx = c.x * s, gx = -PL * s, left = new Set(all), D = this.human < 0 || this.hum(t), loose = D ? 1 : this.D.loose;
    const nd = own ? this.near(c.x, c.z, all)[1] : 5, facing = own ? Math.cos(angd(own.rot, s > 0 ? -Math.PI / 2 : Math.PI / 2)) > .1 : true, put = (p, x, z, v, role) => { this.put(p, x, z, v, role); left.delete(p); }, O = CFG.team.orders, od = new Map(all.map(p => [p, this.order(p)]));
    /* من ينتظر المرتدة لا يعود: يقف عند آخر مدافعيهم، جاهزاً للانطلاق */
    for (const p of all) if (od.get(p) === 'wait' && this.chase[t][0] !== p) { p.mark = null; put(p, Math.max(Math.min(this.offLine(t) - 1.5, lx + O.wait), -8), clamp(p.base[1] * 18 + c.z * .25, -26, 26), .7, 'zone'); }
    /* خط الدفاع يصعد إذا أدار حامل الكرة ظهره، ويتراجع إذا كان حراً ووجهه للمرمى */
    let L = lx * G.k - G.back + (own && !facing ? G.step : 0) - (own && facing && nd > 4.5 ? G.drop : 0); L = clamp(Math.min(L + K.line, lx - 1.5), G.min, G.max + K.line); T.L += (L - T.L) * .4; L = T.L;
    const back3 = all.filter(p => p.ln === 'df').length < 4, zone = p => { const [bx, bz] = p.base; if (p.ln === 'df' || back3 && Math.abs(bz) > .8 && lx < -14) return [L + (Math.abs(bz) < .4 ? -.8 : 0), clamp(bz * 20 + c.z * .42, -30, 30)]; if (p.ln === 'mf') return [Math.min(L + 11 + (bx + .25) * 13, Math.max(lx + 5, L + 7)), clamp(bz * 21 + c.z * .45, -30, 30)]; return [Math.max(clamp(bx * 23 + lx * .55 - 8 + K.press * 6, lx - 13, 34), K.counter && p.ln === 'fw' ? 2 : -99), clamp(bz * 21 + c.z * .4, -28, 28)]; };
    this.pressing(t, s, c, all, foes, put, left, L); const lost = T.mode === 'counter';
    /* المراقبة: كل خصم خطير له مدافع واحد. منطقة: يبقى أقرب إلى مكانه. رجل لرجل: يلتصق به */
    const th = foes.filter(o => o.i && o !== c && o.x * s < L + 27).sort((x, y) => x.x * s + Math.abs(x.z) * .25 - (y.x * s + Math.abs(y.z) * .25));
    for (const o of th) {
      const ox = o.x * s; let w = null, wv = 13.5; for (const p of left) { if (p.ln === 'fw' && !lost) continue; const z = zone(p); let v = hyp(z[0] - ox, z[1] - o.z) * .6 + hyp(p.x - o.x, p.z - o.z) * .45; if (p.mark === o.id) v -= od.get(p) === 'man' ? 9 : 3; if (od.get(p) === 'man') v -= 2; if (p.ln === 'mf' && ox < L + 5) v += 3; if (p.ln === 'df' && ox > L + 13) v += 6; if (v < wv) { wv = v; w = p; } }
      if (!w) continue; w.mark = o.id; const l = hyp(gx - o.x, o.z) || 1, m0 = hyp(b.x - o.x, b.z - o.z) || 1, box = ox < -33, away = o.vx * s < -5.6, man = od.get(w) === 'man', k = man ? 1 : (lost ? 1 : box ? 1.1 : 2.7) * loose / K.tight, m = lost ? 1.4 : .7, z = zone(w); let W = Math.min(.97, (box || away ? .92 : (ox < L + 7 ? .62 : .38) * K.tight) / Math.sqrt(loose)); if (lost && hyp(o.x - c.x, o.z - c.z) < 16) W = .95; if (man) W = Math.max(W, O.tight);
      let x = z[0] + ((o.x + (gx - o.x) / l * k + (b.x - o.x) / m0 * m) * s - z[0]) * W, zz = z[1] + (o.z - o.z / l * k + (b.z - o.z) / m0 * m - z[1]) * W; if (w.ln === 'df' && !away && !box) x = Math.max(x, L - 1.2); if (w.ln === 'df' && away) x = Math.min(x, ox - .8); put(w, x, zz, box || away || lost || man ? .96 : .7 + K.press * .16, 'mark');
    }
    /* البقية في أماكنهم بالتشكيل، متقاربين، يميل كل منهم إلى خط التمرير القريب منه */
    for (const p of [...left]) {
      p.mark = null; let [x, z] = zone(p); if (p.ln === 'mf' && own) { let g = null, gv = 99; for (const o of th) { const v = o.x * s + Math.abs(o.z) * .3, d = hyp(p.x - o.x, p.z - o.z); if (d < 16 && v < gv) { gv = v; g = o; } } if (g) { const u = .62; x = x * .5 + (c.x + (g.x - c.x) * u) * s * .5; z = z * .5 + (c.z + (g.z - c.z) * u) * .5; x = Math.max(x, L + 3); } }
      put(p, x, z, (p.ln === 'fw' ? .66 : .74) + K.press * (lx > -15 ? .18 : .06), 'zone');
    }
  }
});
