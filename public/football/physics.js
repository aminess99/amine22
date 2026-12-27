/* محرك المباراة: لا يعتمد على الرسم، ويمكن تشغيله في Node للاختبار.
   x على طول الملعب، z على عرضه، y للأعلى. الوحدة متر وثانية. */
const PL = 52.5, PW = 34, GW = 3.66, GH = 2.44, BR = .11, GRAV = 9.8;
/* العشب المبلل: الكرة تنزلق وتتدحرج أسرع. يضبطها محرك المباراة قبل كل خطوة */
let ROLL = 2.4, SKID = 3.6; const ground = wet => { ROLL = wet ? 1.9 : 2.4; SKID = wet ? 2.4 : 3.6; };
const clamp = (v, a, b) => v < a ? a : v > b ? b : v;
const hyp = Math.hypot;
const rnd = (a, b) => a + Math.random() * (b - a);
const gauss = () => (Math.random() + Math.random() + Math.random() - 1.5) * 1.15;
const angd = (a, b) => { let d = (a - b) % (Math.PI * 2); if (d > Math.PI) d -= Math.PI * 2; if (d < -Math.PI) d += Math.PI * 2; return d; };
const smooth01 = v => { v = Math.max(0, Math.min(1, v)); return v * v * (3 - 2 * v); };
const AN = { run: 0, kick: 1, slide: 2, dive: 3, head: 4, party: 5, throwin: 6, hold: 7, poke: 8, fall: 9, spin: 10, sad: 11, cut: 12, hop: 13, bump: 14, knee: 15, punch: 16, card: 17 };
const ANLEN = [0, .5, .95, 1.25, .7, 99, 99, 99, .4, 1.1, .5, 99, .36, .52, .46, 99, .7, 2.7];
/* لحظة ملامسة القدم للكرة وطول الحركة: 0 تمريرة بباطن القدم، 1 تسديدة، 2 كرة مرفوعة */
const HIT = [.13, .2, .18], KLEN = [.44, .64, .58], SLEN = [.52, .56, .46, .5];
const DIFF = [
  { n: 'سهل', spd: .9, react: .42, tack: .45, think: 1.7, err: 1.7, press: 3.2, loose: 2 },
  { n: 'عادي', spd: .96, react: .35, tack: .7, think: 1.3, err: 1.3, press: 2.3, loose: 1.65 },
  { n: 'صعب', spd: 1, react: .25, tack: 1, think: 1, err: 1, press: 1.4, loose: 1.15 },
  { n: 'أسطوري', spd: 1.035, react: .17, tack: 1.25, think: .75, err: .8, press: 1, loose: 1 },
];

/* ---------- فيزياء الكرة ----------
   سحب الهواء ∝ مربع السرعة، قوة ماغنوس من الدوران (wx, wy, wz)، ارتداد باحتكاك يبادل الدوران والسرعة، انزلاق ثم دحرجة. كرة جوفاء: I = ⅔ m r² */
const DRAG = .0105, MAG = .0042, MU = .42;
const spinOf = (vx, vz, top, side) => { const l = hyp(vx, vz) || 1; return { wx: vz / l * top, wy: side || 0, wz: -vx / l * top }; };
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
    if (air) b.vy -= GRAV * k; b.wy *= 1 - .35 * k;
    b.x += b.vx * k; b.y += b.vy * k; b.z += b.vz * k;
    if (b.y <= BR) {
      b.y = BR; const ux = b.vx + b.wz * BR, uz = b.vz - b.wx * BR, u = hyp(ux, uz);
      if (b.vy < -.9) {
        const e = clamp(.66 - .012 * -b.vy, .4, .62), J = Math.min(MU * (1 + e) * -b.vy, .4 * u), jx = u ? -J * ux / u : 0, jz = u ? -J * uz / u : 0;
        if (hooks) hooks.bounce(); b.vy *= -e; b.vx = (b.vx + jx) * .965; b.vz = (b.vz + jz) * .965; b.wz += 1.5 * jx / BR; b.wx -= 1.5 * jz / BR; b.wy *= .75; b.knuck = 0;
      } else {
        b.vy = 0; b.knuck = 0;
        if (u > .12) { const J = Math.min(SKID * k, .4 * u), jx = -J * ux / u, jz = -J * uz / u; b.vx += jx; b.vz += jz; b.wz += 1.5 * jx / BR; b.wx -= 1.5 * jz / BR; }
        const q = hyp(b.vx, b.vz), d = Math.max(0, q - ROLL * k); if (q > 0) { b.vx *= d / q; b.vz *= d / q; } if (u <= .12) { b.wz = -b.vx / BR; b.wx = b.vz / BR; } b.wy *= 1 - 1.5 * k;
      }
    }
    if (hooks && hooks.sub(k)) return;
  }
}
/* سرعة تمريرة أرضية تصل بعد d بسرعة ve */
const rollV = (d, ve) => { const c = .0145, a = ROLL / c; return Math.sqrt((ve * ve + a) * Math.exp(2 * c * d) - a); };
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
/* كرة مرفوعة تهبط عند النقطة بارتفاع y بعد زمن t */
function loftBall(b0, x, y, z, t, top) {
  const dx = x - b0.x, dz = z - b0.z, d = hyp(dx, dz) || .1, fx = dx / d, fz = dz / d; let v = d / t * 1.1, vy = (y - b0.y + GRAV * t * t / 2) / t;
  for (let i = 0; i < 8; i++) {
    const b = { x: b0.x, y: b0.y, z: b0.z, vx: fx * v, vy, vz: fz * v, ...spinOf(fx, fz, top, 0) }; let T = 0, B = 0; const H = { bounce() { B = 1; }, sub: () => B };
    while (T < 5 && !B && (b.vy > 0 || b.y > Math.max(y, BR + .01))) { stepBall(b, 1 / 90, H); T += 1 / 90; }
    const g = (b.x - b0.x) * fx + (b.z - b0.z) * fz; v *= clamp(d / (g || .1), .6, 1.6); vy += clamp((t - T) * GRAV / 2, -3, 3); if (Math.abs(g - d) < .1 && Math.abs(t - T) < .03) break;
  }
  return [fx * v, vy, fz * v];
}
