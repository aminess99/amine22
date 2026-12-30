/* طبقات الجسم فوق الحركات: كلها للعرض، لا تغيّر المحرك.
   swing: رجوع الساق قبل الضربة وتكملتها بعدها. push: هبوط الحارس ودفعه قبل أن يطير. alive: تنفس وحركات صغيرة لمن يقف */
const s01 = v => { v = Math.max(0, Math.min(1, v)); return v * v * (3 - 2 * v); };
/* لكل ركلة: قبل اللمسة [فخذ، ركبة، كاحل، لفّ الحوض، فتح الذراع، قبل اللمسة بكم يبلغ أقصاه]، وبعدها [فخذ، ركبة، لفّ الحوض، متى القمة، متى تنتهي] */
const BACK = { 0: [-32, 58, 2, 16, 38, .07], 1: [-42, 100, -30, 24, 72, .09], 2: [-40, 92, -22, 20, 66, .095], 4: [-30, 62, -16, 8, 36, .07], 5: [-38, 88, -26, 19, 54, .085], 10: [-26, 74, -10, 10, 40, .075], 11: [-34, 94, -24, 14, 58, .09], 14: [-34, 98, -26, 18, 66, .09], 15: [-34, 94, -24, 16, 58, .085] };
const THRU = { 0: [44, 16, 16, .1, .3], 1: [84, 12, 27, .12, .38], 2: [78, 12, 22, .13, .38], 4: [38, 22, -12, .09, .28], 5: [64, 12, 20, .11, .34], 10: [46, 14, 12, .09, .28], 11: [66, 16, -14, .12, .34], 15: [74, 14, 20, .12, .36] };
/* e: الزمن من لمسة الكرة (سالب قبلها)، k0: كم دام التحضير كله */
function swing(o, mv, side, e, k0) {
  const B = BACK[mv], T = THRU[mv], h = side < 0 ? 'L' : 'R', q = side < 0 ? 'R' : 'L', g = side < 0 ? -1 : 1, F = DI['f' + h], K = DI['k' + h], A = DI['n' + h];
  if (B && k0 > .07 && e < -.012) { const pk = Math.min(B[5], k0 * .5), w = s01((e + k0) / Math.max(.03, k0 - pk)) * (1 - s01((e + pk) / (pk - .012)));
    if (w > .004) { o[F] += (B[0] - o[F]) * w; o[K] += (B[1] - o[K]) * w; o[A] += (B[2] - o[A]) * w; o[DI.hy] += (-g * B[3] - o[DI.hy]) * w * .8; o[DI.sy] += (g * B[3] * 1.25 - o[DI.sy]) * w * .8; o[DI['aB' + q]] += Math.max(0, B[4] - o[DI['aB' + q]]) * w; o[DI['aF' + h]] += Math.min(0, -B[4] * .55 - o[DI['aF' + h]]) * w; } }
  if (T && e > 0 && e < T[4]) { const w = s01(e / T[3]) * (1 - s01((e - T[3] - .03) / (T[4] - T[3] - .03)));
    if (w > .004) { const d = Math.max(0, T[0] - o[F]), r = Math.min(1, d / 14); o[F] += d * w; o[K] += (T[1] - o[K]) * w * r; o[DI.hy] += (g * T[2] - o[DI.hy]) * w * r * .7; o[DI.sy] += (-g * T[2] * 1.1 - o[DI.sy]) * w * r * .7; o[DI['aF' + q]] += Math.min(0, -T[0] * .4 - o[DI['aF' + q]]) * w * r; o[DI['aF' + h]] += Math.max(0, T[0] * .4 - o[DI['aF' + h]]) * w * r; } }
}
/* الارتماء: يثني ركبتيه وينزل، ثم يدفع بالساق البعيدة عاد يطير. t: كم مضى منذ بدأ، at0: من أين بدأت الحركة، low: كرة أرضية (ينزل ولا يقفز) */
function loadUp(o, t, at0, side) {
  const T = .19, w = s01(t / .06) * (1 - s01((t - .09) / (T - .09))) * Math.max(0, 1 - at0 / .32); if (w < .004) return; const n = side > 0 ? 'R' : 'L', f = side > 0 ? 'L' : 'R';
  o[DI.lift] *= 1 - w; o[DI.hz] *= 1 - .75 * w; o[DI.sz] *= 1 - .5 * w;
  for (const [d, v] of [['f' + n, 62], ['k' + n, 92], ['n' + n, 26], ['b' + n, 24], ['f' + f, 52], ['k' + f, 84], ['n' + f, 28], ['b' + f, 18], ['aF' + n, 30], ['aF' + f, 26], ['aB' + n, 34], ['aB' + f, 30], ['e' + n, 58], ['e' + f, 58]]) o[DI[d]] += (v - o[DI[d]]) * w; o[DI.hx] += (22 - o[DI.hx]) * w; o[DI.sx] += (20 - o[DI.sx]) * w; o[DI.nx] += (-20 - o[DI.nx]) * w;
}
/* من يقف حي: يتنفس، ينقل وزنه، ينظر حوله، ويفعل شيئاً صغيراً كل بضع ثوانٍ. busy: الكرة قريبة فلا يفعل إلا الخطوات الصغيرة. sad: حركة حزن كاملة لا نغيّر ذراعيها */
function alive(o, time, i, w, busy, sad) {
  const u = time * 1.75 + i * 2.1, b = Math.sin(u), c = Math.sin(time * .93 + i * 1.3), k = Math.sin(time * .61 + i * 4.7);
  o[DI.sx] += (1.6 * b + (sad ? 2 * k : 0)) * w; o[DI.aBL] += (2.2 * b + 2 * c) * w; o[DI.aBR] += (2.2 * b - 2 * c) * w; o[DI.aFL] += 5 * k * w; o[DI.aFR] -= 5 * c * w; o[DI.nx] -= .8 * b * w;
  o[DI.hz] += 2.4 * c * w; o[DI.sz] -= 2.6 * c * w; o[DI.hy] += 4 * k * w; o[DI.sy] -= 3 * k * w; o[DI.kL] += 7 * Math.max(0, c) * w; o[DI.fL] += 4 * Math.max(0, c) * w; o[DI.kR] += 7 * Math.max(0, -c) * w; o[DI.fR] += 4 * Math.max(0, -c) * w; if (sad) o[DI.ny] += 9 * Math.sin(time * 1.9 + i) * w;
  const P = 2.6 + i * 7 % 5 * .35, x = (time + i * 1.37) / P, n = Math.floor(x), t = (x - n) * P, r = (n * 7 + i * 5) % 11, L = [1.7, 1.5, 1.9, 1.2, 1.6, 1.4][r % 6]; if (t > L) return; const q = s01(t / .28) * (1 - s01((t - L + .32) / .32)) * w; if (q < .004) return;
  /* خطوات صغيرة في مكانه: القدمان بالتناوب */
  if (busy || sad || r % 6 === 0) { const a = Math.sin(t * 13) * (sad ? .5 : 1), l = Math.max(0, a), m = Math.max(0, -a); o[DI.fL] += 20 * l * q; o[DI.kL] += 42 * l * q; o[DI.nL] += 10 * l * q; o[DI.fR] += 20 * m * q; o[DI.kR] += 42 * m * q; o[DI.nR] += 10 * m * q; o[DI.hz] += 3 * (l - m) * q; if (!sad) { o[DI.aFL] += (18 - 26 * l) * q; o[DI.aFR] += (18 - 26 * m) * q; o[DI.eL] += 34 * q; o[DI.eR] += 34 * q; } return; }
  const h = (n + i) % 2 ? 'L' : 'R', g = h === 'L' ? 1 : -1, to = (d, v) => { o[DI[d]] += (v - o[DI[d]]) * q; };
  if (r % 6 === 1) { o[DI.ny] += 38 * g * Math.sin(t / L * 6.2832) * q; o[DI.sy] += 12 * g * Math.sin(t / L * 6.2832) * q; } /* ينظر خلفه يميناً ويساراً */
  else if (r % 6 === 2) { /* يداه على خصره */ for (const e of ['L', 'R']) { to('aF' + e, -16); to('aB' + e, 46); to('aT' + e, 46); to('e' + e, 98); } o[DI.sx] += 5 * q; }
  else if (r % 6 === 3) { to('aF' + h, 88 + 8 * Math.sin(t * 9)); to('aB' + h, 22); to('e' + h, 14); o[DI.sy] -= 10 * g * q; o[DI.ny] += 16 * g * q; } /* يوجّه زميله */
  else if (r % 6 === 4) { to('aF' + h, 92); to('aB' + h, 12); to('aT' + h, 42); to('e' + h, 126); o[DI.nx] += 8 * q; } /* يمسح جبينه */
  else { const z = 14 * Math.sin(t * 16); for (const e of ['L', 'R']) { to('aB' + e, 20 + z * (e === 'L' ? 1 : -1)); to('e' + e, 20); } } /* يرخي كتفيه */
}
