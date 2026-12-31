/* محرك المباراة: لا يعتمد على الرسم، ويمكن تشغيله في Node للاختبار.
   x على طول الملعب، z على عرضه، y للأعلى. الوحدة متر وثانية. */
const PL = 52.5, PW = 34, GW = 3.66, GH = 2.44, BR = .11, GRAV = 9.8;
/* العشب المبلل: الكرة تنزلق وتتدحرج أسرع. يضبطها محرك المباراة قبل كل خطوة */
/* ROLL تباطؤ الدحرجة: كرة تنزل من منحدر 1 م تتدحرج نحو 5 م، والمطلوب في ملاعب المحترفين 4 إلى 8 */
/* GRIP: العشب يمسك الكرة البطيئة أكثر، فتقف ولا تنساب طويلاً. لا يلمس الكرة السريعة */
let ROLL = 1.2, SKID = 3.6, GRIP = .11, WET = 0; const SLOWV = 9, ground = wet => { WET = wet ? 1 : 0; ROLL = wet ? .88 : 1.2; SKID = wet ? 2.4 : 3.6; GRIP = wet ? .06 : .11; };
const clamp = (v, a, b) => v < a ? a : v > b ? b : v;
const hyp = Math.hypot;
const rnd = (a, b) => a + Math.random() * (b - a);
const gauss = () => (Math.random() + Math.random() + Math.random() - 1.5) * 1.15;
const angd = (a, b) => { let d = (a - b) % (Math.PI * 2); if (d > Math.PI) d -= Math.PI * 2; if (d < -Math.PI) d += Math.PI * 2; return d; };
const smooth01 = v => { v = Math.max(0, Math.min(1, v)); return v * v * (3 - 2 * v); };
const AN = { run: 0, kick: 1, slide: 2, dive: 3, head: 4, party: 5, throwin: 6, hold: 7, poke: 8, fall: 9, spin: 10, sad: 11, cut: 12, hop: 13, bump: 14, knee: 15, punch: 16, card: 17, sig: 18 };
const ANLEN = [0, .5, .95, 1.25, .7, 99, 99, 99, .4, 1.1, .5, 99, .36, .52, .46, 99, .7, 2.7, 99];
/* مدة حركات توقف اللعب: يداه على رأسه، احتجاج، تصفيق، يداه على خصره، يلتقط أنفاسه، يوجّه، يعتذر، يشد جوربه، الحائط */ const SADLEN = [99, 1.9, 1.9, 1.9, 3.4, 3.6, 1.8, 1.5, 2.4, 99, 2.5], SIGLEN = [2.1, 2.4, 1.5, 2.2, 1.7, 2.8];
/* لحظة ملامسة القدم للكرة وطول الحركة: 0 تمريرة بباطن القدم، 1 تسديدة، 2 كرة مرفوعة */
/* 6 طائرة، و7 إلى 9 من يدي الحارس: دحرجة ورمية من فوق الكتف وركلة من اليد */ /* 10 برأس القدم، 11 بخارجها، 12 رابونا، 13 بالكعب، 14 وهو يسقط، 15 إبعاد تحت الضغط */ const HIT = [.13, .2, .18, .13, .12, .15, .16, .36, .4, .5, .14, .18, .19, .13, .19, .15], KLEN = [.44, .64, .58, .46, .42, .52, .62, .85, .9, 1.05, .5, .6, .66, .5, 1.3, .62];
const SLEN = [.52, .56, .46, .5, .42, .52, .5, .46, .46, .44, .5, .56, .54, .78, .54], STUMBLE = .8, SHOTK = { 10: 'toe', 11: 'out', 12: 'rabona', 13: 'heel', 14: 'fall' }, shotMv = v => v === 1 || v > 9 && v < 15;
/* السقوط: 0 إلى 2 عادي، 3 ينهض بسرعة، 4 ينهض ببطء، 5 مصاب يمسك ساقه. والارتماء: 6 عند قدمي المهاجم، 7 ينهض للتصدي الثاني، 8 وهو راجع إلى الوراء */ const FALLEN = [1.1, 1.1, 1.1, .85, 2.1, 4.4], DIVLEN = [1.9, 1.25, 1.25, 1.5, 1.5, 1.25, 1.2, .5, 1.4];

/* ---------- فيزياء الكرة ----------
   سحب الهواء ∝ مربع السرعة، قوة ماغنوس من الدوران (wx, wy, wz)، ارتداد باحتكاك يبادل الدوران والسرعة، انزلاق ثم دحرجة. كرة جوفاء: I = ⅔ m r² */
const DRAG = .0105, MAG = .0042, MU = .42;
const spinOf = (vx, vz, top, side) => { const l = hyp(vx, vz) || 1; return { wx: vz / l * top, wy: side || 0, wz: -vx / l * top }; };
/* تمريرة أرضية بدوران جانبي تنحني في طريقها: نعيد زاوية التصويب التي توصلها إلى الهدف نفسه */
const bendAim = (b, vx, vz, wy, d, top = .75) => { const q = { x: 0, y: BR, z: 0, vx, vy: 0, vz, wx: vz / BR * top, wy, wz: -vx / BR * top }; for (let i = 0; i < 150 && hyp(q.x, q.z) < d && hyp(q.vx, q.vz) > 1; i++) stepBall(q, 1 / 60); return angd(Math.atan2(vx, vz), Math.atan2(q.x, q.z)); };
const STRIDE = v => v < 1.5 ? 1.34 : v < 3.6 ? 1.34 + (v - 1.5) * .552 : v < 5.8 ? 2.5 + (v - 3.6) * .4545 : 3.5 + (Math.min(v, 9) - 5.8) * .375;
function stepBall(b, h, hooks) {
  const n = Math.max(1, Math.ceil(hyp(b.vx, b.vy, b.vz) * h / .12)), k = h / n;
  for (let i = 0; i < n; i++) {
    const air = b.y > BR + .005 || b.vy > 0, v = hyp(b.vx, b.vy, b.vz), { wx, wy, wz } = b;
    if (v > .02) {
      const c = Math.min(.5, (DRAG + (v < 14 ? (14 - v) * .0006 : 0)) * v * k), m = MAG * k, vx = b.vx, vy = b.vy, vz = b.vz;
      b.vx += -vx * c + (wy * vz - (air ? wz * vy : 0)) * m; b.vz += -vz * c + ((air ? wx * vy : 0) - wy * vx) * m; if (air) b.vy += -vy * c + (wz * vx - wx * vz) * m;
      /* كرة قوية بلا دوران تتذبذب */
      if (air && b.knuck && v > 17) { const w = Math.sin(b.x * .55 + b.knuck) * b.knuck2 * k / v; b.vx -= vz * w; b.vz += vx * w; }
    }
    if (air) b.vy -= GRAV * k; else b.y = BR; /* مرفوعة مليمترات: هي على العشب، وإلا انزلقت بلا احتكاك */ b.wy *= 1 - .35 * k;
    b.x += b.vx * k; b.y += b.vy * k; b.z += b.vz * k;
    if (b.y <= BR) {
      b.y = BR; const ux = b.vx + b.wz * BR, uz = b.vz - b.wx * BR, u = hyp(ux, uz);
      if (b.vy < -.9) {
        const e = clamp(.66 - .012 * -b.vy, .4, .62), J = Math.min(MU * (1 + e) * -b.vy, .4 * u), jx = u ? -J * ux / u : 0, jz = u ? -J * uz / u : 0;
        if (hooks) hooks.bounce(); b.vy *= -e; b.vx = (b.vx + jx) * .965; b.vz = (b.vz + jz) * .965; b.wz += 1.5 * jx / BR; b.wx -= 1.5 * jz / BR; b.wy *= .75; b.knuck = 0;
      } else {
        b.vy = 0; b.knuck = 0;
        if (u > .12) { const J = Math.min(SKID * k, .4 * u), jx = -J * ux / u, jz = -J * uz / u; b.vx += jx; b.vz += jz; b.wz += 1.5 * jx / BR; b.wx -= 1.5 * jz / BR; }
        const q = hyp(b.vx, b.vz), d = Math.max(0, q - (ROLL + (q < SLOWV ? (SLOWV - q) * GRIP : 0)) * k); if (q > 0) { b.vx *= d / q; b.vz *= d / q; } if (u <= .12) { b.wz = -b.vx / BR; b.wx = b.vz / BR; } b.wy *= 1 - 1.5 * k;
      }
    }
    if (hooks && hooks.sub(k)) return;
  }
}
/* سرعة تمريرة أرضية تصل بعد d بسرعة ve. الكرة المضروبة تنزلق أولاً فتفقد سرعتها بسرعة، ثم تتدحرج بهدوء.
   نجرّب الفيزياء نفسها مرة واحدة لكل أرضية ولكل دوران (0 بينية تتدحرج من البداية، 1 تمريرة تنزلق)، ونحفظ الجواب في جدول */
const PSPIN = .08, RD = 56, RV = 34, ROLLT = [[], [], [], []];
const rollTab = id => {
  const T = ROLLT[id], top = id > 1 ? PSPIN : .75, S = []; for (let j = 0; j < 58; j++) { const v0 = 1.5 + j * .5, q = { x: 0, y: BR, z: 0, vx: 0, vy: 0, vz: v0, wx: v0 / BR * top, wy: 0, wz: 0 }; let at = 0; const L = []; for (let n = 0; n < 1200 && at <= RD; n++) { const z0 = q.z, w0 = q.vz; stepBall(q, 1 / 60); while (at <= RD && q.z >= at && q.z > z0) { L.push(w0 + (q.vz - w0) * (at - z0) / (q.z - z0)); at++; } if (q.vz < .05) break; } while (L.length <= RD) L.push(0); S.push(L); }
  for (let d = 0; d <= RD; d++) for (let e = 0; e < RV; e++) { const ve = e * .5; let v = 30; for (let j = 0; j < 58; j++) if (S[j][d] >= ve && S[j][d] > 0) { const a = j ? S[j - 1][d] : 0; v = 1.5 + (j ? j - 1 : 0) * .5 + (j && S[j][d] > a ? (ve - a) / (S[j][d] - a) * .5 : 0); break; } T.push(v); }
};
const rollV = (d, ve, pass = 0) => {
  const id = WET + pass * 2, T = ROLLT[id]; if (!T.length) rollTab(id); const a = Math.min(RD - .001, Math.max(0, d)), e = Math.min(RV - 1.001, Math.max(0, ve) * 2), i = Math.floor(a), j = Math.floor(e), u = a - i, w = e - j, k = i * RV + j;
  return (T[k] * (1 - w) + T[k + 1] * w) * (1 - u) + (T[k + RV] * (1 - w) + T[k + RV + 1] * w) * u;
};
/* يحل اتجاه الركلة بالمحاكاة: كرة بسرعة أفقية v تمر بالنقطة (x, y, z) مع حساب السحب والدوران */
function aimBall(b0, x, y, z, v, top, side) {
  const dx = x - b0.x, dz = z - b0.z, d = hyp(dx, dz) || .1, fx = dx / d, fz = dz / d; let t = d / v, vy = (y - b0.y + GRAV * t * t / 2) / t, lat = 0;
  for (let i = 0; i < 7; i++) {
    const vx = fx * v - fz * lat, vz = fz * v + fx * lat, b = { x: b0.x, y: b0.y, z: b0.z, vx, vy, vz, ...spinOf(vx, vz, top, side) }; let T = 0, B = 0; const H = { bounce() { B = 1; }, sub: () => 0 };
    while (T < 4 && (b.x - b0.x) * fx + (b.z - b0.z) * fz < d) { stepBall(b, 1 / 90, H); T += 1 / 90; }
    const el = (b.z - b0.z) * fx - (b.x - b0.x) * fz; lat -= el / T; if (B && y < .35) { vy = Math.min(vy, .5); } else vy += clamp((y - b.y) / T, -4, 4); if (Math.abs(el) < .02 && (B || Math.abs(y - b.y) < .02)) break;
  }
  return [fx * v - fz * lat, vy, fz * v + fx * lat];
}
/* كرة مرفوعة تهبط عند النقطة بارتفاع y بعد زمن t. side: دوران جانبي يقوّسها، ويُصحَّح الاتجاه حتى تصل إلى النقطة نفسها */
function loftBall(b0, x, y, z, t, top, side = 0) {
  const dx = x - b0.x, dz = z - b0.z, d = hyp(dx, dz) || .1, fx = dx / d, fz = dz / d; let v = d / t * 1.1, vy = (y - b0.y + GRAV * t * t / 2) / t, lat = 0;
  for (let i = 0; i < 8; i++) {
    const b = { x: b0.x, y: b0.y, z: b0.z, vx: fx * v - fz * lat, vy, vz: fz * v + fx * lat, ...spinOf(fx, fz, top, side) }; let T = 0, B = 0; const H = { bounce() { B = 1; }, sub: () => B };
    while (T < 5 && !B && (b.vy > 0 || b.y > Math.max(y, BR + .01))) { stepBall(b, 1 / 90, H); T += 1 / 90; }
    const g = (b.x - b0.x) * fx + (b.z - b0.z) * fz; v *= clamp(d / (g || .1), .6, 1.6); vy += clamp((t - T) * GRAV / 2, -3, 3); let el = 0; if (side) { el = (b.z - b0.z) * fx - (b.x - b0.x) * fz; lat -= el / T; } if (Math.abs(g - d) < .1 && Math.abs(t - T) < .03 && Math.abs(el) < .1) break;
  }
  return [fx * v - fz * lat, vy, fz * v + fx * lat];
}
/* هل تبقى الكرة داخل الملعب إن لم يلمسها أحد؟ رحلتها كلها حتى تقف */
function staysIn(b0, vx, vy, vz, top, side) {
  const b = { x: b0.x, y: b0.y, z: b0.z, vx, vy, vz, ...spinOf(vx, vz, top, side) };
  for (let i = 0; i < 600; i++) { stepBall(b, 1 / 60, null); if (Math.abs(b.z) > PW || Math.abs(b.x) > PL) return false; if (b.y < .2 && hyp(b.vx, b.vz) < 1) return true; }
  return true;
}
/* تمريرة عالية لا تخرج وحدها: إن كانت ستخرج تُلعب أعلى وتنزل أقصر قليلاً. الدوران الخلفي له حد: فوقه تطفو الكرة وتبتعد */
function loftIn(b0, x, y, z, t, top, side, keep) {
  const S = CFG.ball.pass.stay; let v = loftBall(b0, x, y, z, t, top, side), k = top;
  for (let i = 1; keep && i <= S.n && !staysIn(b0, v[0], v[1], v[2], k, side); i++) { const f = 1 - S.short * i; k = Math.max(Math.min(top, -S.back), top - S.spin * i); v = loftBall(b0, b0.x + (x - b0.x) * f, y, b0.z + (z - b0.z) * f, Math.min(S.max, t * (1 + S.air * i)), k, side); }
  return [v[0], v[1], v[2], k];
}
