/* Root motion: الحركة المسجلة تحدد كم يتحرك الجسم وهي تعمل. الأرقام في config/root.json، والحساب نفسه على الهاتف والخادم.
   carry: السرعة تُضرب في نسبة المنحنى بين لحظتين، فلا نحتاج إلى حفظ سرعة البداية ولا إلى إرسالها عبر الشبكة.
   aim: المنحنى يُضرب في السرعة التي يطلبها اللاعب، فيبقى التحكم له أثناء الركلة والمهارة. */
const ROOTC = { [AN.slide]: ['slide', 'slideb'], [AN.dive]: ['dive', 'savehi', 'savelo', 'legsave', 'star', 'tip', 'smoth', '', 'tipb'], [AN.fall]: ['fall', 'roll', 'slip'], [AN.head]: ['', '', 'dhead'] }, ROOTA = { [AN.kick]: ['pass', 'shot', 'loft', 'pass', 'pass', 'pass', '', '', '', '', 'pass', 'shot', 'loft', 'pass', 'shot', 'loft'], [AN.spin]: ['spin', 'step', 'feint', 'drag', 'double', 'spin', '', 'fake', 'sole', 'nut', 'elast', 'cruyff', '', 'step', 'stopgo'] };
const rootAt = (a, t) => { const x = clamp(t / CFG.root.step, 0, a.length - 1), i = Math.min(a.length - 2, Math.floor(x)); return a[i] + (a[i + 1] - a[i]) * (x - i); };
extend(class {
  rootName(p) { const L = ROOTC[p.an]; return L ? L[p.mv] ?? L[0] : p.an === AN.poke && p.tk ? 'poke' : ''; }
  /* يضبط سرعة البداية ليقطع الجسم dist مترات بعد t ثانية: الحارس يصل مع الكرة مهما كان شكل المنحنى */
  rootWarp(name, dist, t, from = 0) { const a = CFG.root.carry[name]; let s = 0; for (let i = 0; i < 8; i++) s += rootAt(a, from + t * (i + .5) / 8); return dist / t / (s / 8) * rootAt(a, from); }
  /* يحرّك الجسم مع المنحنى؛ يعيد true إن كانت الحركة تملك الجسم */
  rootCarry(p, h) { const n = this.rootName(p); if (!n) return false; const a = CFG.root.carry[n], k = rootAt(a, p.at) / rootAt(a, Math.max(0, p.at - (p.an === AN.dive && p.slow ? h * p.slow : h))); p.vx *= k; p.vz *= k; return true; }
  /* السرعة المطلوبة أثناء ركلة أو مهارة: [x, z] أو null */
  rootAim(p, tx, tz) {
    const L = ROOTA[p.an], n = L && L[p.mv]; if (!n) return null; const R = CFG.root, f = rootAt(R.aim[n], p.at), s = R.side[n] ? rootAt(R.side[n], p.at) * p.side : 0, a = R.ahead[n] ? rootAt(R.ahead[n], p.at) : 0, S = Math.sin(p.rot), C = Math.cos(p.rot);
    return [tx * f + C * s + S * a, tz * f - S * s + C * a];
  }
});
