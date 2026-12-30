/* Motion matching: قاعدة لقطات مسجلة، ويُختار منها أقرب لقطة إلى وضع القدمين الآن وإلى المسار المطلوب بعد لحظات.
   الفيزياء تقود المكان دائماً؛ وهذا الملف للعرض فقط ولا يعمل على الخادم. القاعدة: a/motion.bin (tools/football/motion.cjs) */
const MMT = [.2, .4, .6], MMF = 26, MMB = 16;
/* أوزان المقارنة: القدمان (مكان وسرعة)، سرعة الجسم، المسار بعد .2 و.4 و.6 ث، والاتجاه عندها */
const MMW = [6, 5, 6, 6, 5, 6, .42, .25, .42, .42, .25, .42, 1.2, 1.2, 3.2, 3.2, 2.3, 2.3, 1.7, 1.7, 1.2, 1.2, 1.5, 1.5, 1.5, 1.5];
const MIRP = DOF.map((_, d) => { const p = new Array(ND).fill(0); p[d] = 1; const q = mirrorPose(p); const k = q.findIndex(v => v); return [k, q[k]]; });
class MotionDB {
  constructor(b) {
    const h0 = new DataView(b).getUint32(0, true), H = JSON.parse(new TextDecoder().decode(new Uint8Array(b, 4, h0))); this.ok = H.nd === ND; if (!this.ok) return;
    const v = this.v = new Int16Array(b, 4 + h0), W = this.W = H.w, n = this.n = v.length / W; this.fps = H.fps; this.clips = H.c; this.end = new Int32Array(n); this.beg = new Int32Array(n); this.can = new Uint8Array(n); const F = this.F = new Float32Array(2 * n * MMF), g = (i, k) => v[i * W + ND + k] / 1000, f = new Float64Array(MMF);
    for (const c of H.c) for (let i = c.off, e = c.off + c.n - 1; i <= e; i++) {
      this.end[i] = e; this.beg[i] = c.off; this.can[i] = i < e - 8 ? 1 : 0; const vx = g(i, 0), vz = g(i, 1), a = Math.max(c.off, i - 1), z = Math.min(e, i + 1), q = H.fps / (z - a || 1), yr = g(i, 2);
      for (let s = 0; s < 2; s++) { const o = 3 + s * 3, x = g(i, o), y = g(i, o + 1), w = g(i, o + 2); f[s * 3] = x; f[s * 3 + 1] = y; f[s * 3 + 2] = w; /* سرعة القدم في العالم بإطار اللاعب */ f[6 + s * 3] = (g(z, o) - g(a, o)) * q + vx + yr * w; f[7 + s * 3] = (g(z, o + 1) - g(a, o + 1)) * q; f[8 + s * 3] = (g(z, o + 2) - g(a, o + 2)) * q + vz - yr * x; }
      f[12] = vx; f[13] = vz; let x = 0, w = 0, r = 0, k = 0; for (let t = 1; t <= 18; t++) { const j = Math.min(e, i + t - 1), sn = Math.sin(r), cs = Math.cos(r), a1 = g(j, 0), a2 = g(j, 1); x += (a1 * cs + a2 * sn) / H.fps; w += (a2 * cs - a1 * sn) / H.fps; r += g(j, 2) / H.fps; if (t % 6 === 0) { f[14 + k * 2] = x; f[15 + k * 2] = w; f[20 + k * 2] = Math.sin(r); f[21 + k * 2] = Math.cos(r); k++; } }
      for (let d = 0; d < MMF; d++) F[i * MMF + d] = f[d] * MMW[d]; /* المعكوس: يبدّل القدمين ويعكس الجانب */
      for (let d = 0; d < MMF; d++) { const s = d < 12 ? d < 6 ? (d + 3) % 6 : 6 + (d - 3) % 6 : d, neg = d < 12 ? d % 3 === 0 : d % 2 === 0; F[(n + i) * MMF + d] = f[s] * (neg ? -1 : 1) * MMW[d]; }
    }
    /* صناديق من 16 لقطة: ما كان أبعد من الأفضل يُتخطى كله، فيقل الحساب كثيراً */
    this.nb = Math.ceil(2 * n / MMB); this.lo = new Float32Array(this.nb * MMF).fill(1e9); this.hi = new Float32Array(this.nb * MMF).fill(-1e9); for (let j = 0; j < 2 * n; j++) { if (!this.can[j % n]) continue; const b2 = (j / MMB | 0) * MMF; for (let d = 0; d < MMF; d++) { const x = F[j * MMF + d]; if (x < this.lo[b2 + d]) this.lo[b2 + d] = x; if (x > this.hi[b2 + d]) this.hi[b2 + d] = x; } }
    this.best = 0; this.cost = 0; this.last = 0; this.seen = 0;
  }
  dist(j, q) { const F = this.F, o = j * MMF; let c = 0; for (let d = 0; d < MMF; d++) { const e = F[o + d] - q[d]; c += e * e; } return c; }
  /* أقرب لقطة إلى q. skip: لا يعيد اللقطة الحالية وجيرانها */
  find(q, skip, max = 1e9) {
    const { F, lo, hi, n, can } = this; let best = max, at = -1; this.seen = 0; const order = this.last;
    for (let r = -1; r < this.nb; r++) {
      const b = r < 0 ? order : r; if (r === order) continue; let c = 0, o = b * MMF; for (let d = 0; d < MMF && c < best; d++) { const v = q[d], l = lo[o + d], h = hi[o + d]; if (v < l) c += (l - v) * (l - v); else if (v > h) c += (v - h) * (v - h); } if (c >= best) continue;
      for (let j = b * MMB, e = Math.min(2 * n, j + MMB); j < e; j++) { if (!can[j < n ? j : j - n] || j > skip - 9 && j < skip + 9) continue; this.seen++; let s = 0; o = j * MMF; for (let d = 0; d < MMF; d++) { const x = F[o + d] - q[d]; s += x * x; if (s >= best) break; } if (s < best) { best = s; at = j; } }
    }
    if (at >= 0) this.last = at / MMB | 0; this.best = at; this.cost = best; return at;
  }
  /* الوضعية عند لقطة كسرية */
  pose(f, mir, o) { const i = Math.floor(f), w = f - i, W = this.W, v = this.v, a = i * W, b = Math.min(this.end[i], i + 1) * W; for (let d = 0; d < ND; d++) { const x = (v[a + d] + (v[b + d] - v[a + d]) * w) / (d === DI.lift ? 1000 : 10); if (mir) o[MIRP[d][0]] = x * MIRP[d][1]; else o[d] = x; } return o; }
  vel(f, mir, o) { const i = Math.floor(f) * this.W + ND; o[0] = this.v[i] / (mir ? -1000 : 1000); o[1] = this.v[i + 1] / 1000; return o; }
  /* هل القدم s (0 يسار) ثابتة؟ */
  con(f, mir, s) { return this.v[Math.round(f) * this.W + ND + 9] >> (mir ? 1 - s : s) & 1; }
}
/* المسار المطلوب: يقترب اللاعب من سرعته المرغوبة كنابض، ويلتفت نحو وجهته */
function mmWish(S, s, ball, q) {
  const c = Math.cos(S.yaw), n = Math.sin(S.yaw), has = s.ws !== undefined && s.ws !== null; let gx = has ? s.wx * s.ws : S.vx + S.ax * .15, gz = has ? s.wz * s.ws : S.vz + S.az * .15; if (!has && S.vx * gx + S.vz * gz < 0) gx = gz = 0; if (!isFinite(gx + gz)) gx = gz = 0;
  const m = Math.max(Math.hypot(gx, gz), Math.hypot(S.vx, S.vz)), k = m > 4.3 ? 4.3 / m : 1, vx = S.vx * k, vz = S.vz * k, gs = Math.hypot(gx, gz); gx *= k; gz *= k;
  let a = S.yaw; if (s.look && gs < 5 && ball) a = Math.atan2(ball.x - s.x, ball.z - s.z); else if (gs > .7) a = Math.atan2(gx, gz); else a = s.rot; let da = a - S.yaw; da = Math.atan2(Math.sin(da), Math.cos(da)); const T = .16;
  q[12] = vx * c - vz * n; q[13] = vx * n + vz * c; for (let i = 0; i < 3; i++) { const t = MMT[i], e = Math.exp(-t / T), x = gx * t + (vx - gx) * T * (1 - e), z = gz * t + (vz - gz) * T * (1 - e), r = da * (1 - Math.exp(-t / .13)); q[14 + i * 2] = x * c - z * n; q[15 + i * 2] = x * n + z * c; q[20 + i * 2] = Math.sin(r); q[21 + i * 2] = Math.cos(r); }
  S.want = gs / k; return q;
}
/* تثبيت القدم: ساق من عظمتين تُحل مباشرة على المصفوفات، والقدم تبقى حيث وُضعت */
const _mq = new Float64Array(9), _mr = new Float64Array(9);
/* تدوير يأخذ الاتجاه a إلى b (متجهات وحدة) */
const mmTurn = (o, a, b) => { const x = a[1] * b[2] - a[2] * b[1], y = a[2] * b[0] - a[0] * b[2], z = a[0] * b[1] - a[1] * b[0], c = a[0] * b[0] + a[1] * b[1] + a[2] * b[2], k = 1 / (1 + Math.max(-.99, c)); o[0] = c + x * x * k; o[1] = x * y * k - z; o[2] = x * z * k + y; o[3] = x * y * k + z; o[4] = c + y * y * k; o[5] = y * z * k - x; o[6] = x * z * k - y; o[7] = y * z * k + x; o[8] = c + z * z * k; return o; };
function legIK(sk, k, dx, dy, dz) {
  const I = sk.ix, s = k ? 'R' : 'L', h = I['thigh' + s], n = I['shin' + s], f = I['foot' + s], t = I['toe' + s], { P, R } = sk, H = P[h], N = P[n], A = P[f]; let ax = A[0] + dx - H[0], ay = A[1] + dy - H[1], az = A[2] + dz - H[2]; const L1 = Math.hypot(N[0] - H[0], N[1] - H[1], N[2] - H[2]), L2 = Math.hypot(A[0] - N[0], A[1] - N[1], A[2] - N[2]); let d = Math.hypot(ax, ay, az); const M = (L1 + L2) * .9985; if (d > M) { const q = M / d; ax *= q; ay *= q; az *= q; d = M; } if (d < .2) return;
  const u = [ax / d, ay / d, az / d], a = (L1 * L1 - L2 * L2 + d * d) / (2 * d), b = Math.sqrt(Math.max(0, L1 * L1 - a * a)); /* جهة الركبة من الساق قبل النقل، ثم تدور مع الساق. لو قيست على الاتجاه الجديد لوقعت أحياناً خلفه فتنقلب الركبة إلى الوراء للقطة */ const kx = N[0] - H[0], ky = N[1] - H[1], kz = N[2] - H[2], D0 = Math.hypot(A[0] - H[0], A[1] - H[1], A[2] - H[2]) || 1, u0 = [(A[0] - H[0]) / D0, (A[1] - H[1]) / D0, (A[2] - H[2]) / D0], e = kx * u0[0] + ky * u0[1] + kz * u0[2], qx = kx - e * u0[0], qy = ky - e * u0[1], qz = kz - e * u0[2]; mmTurn(_mq, u0, u); let px = _mq[0] * qx + _mq[1] * qy + _mq[2] * qz, py = _mq[3] * qx + _mq[4] * qy + _mq[5] * qz, pz = _mq[6] * qx + _mq[7] * qy + _mq[8] * qz, l = Math.hypot(px, py, pz); if (l < .012) { const m = R[h]; const w = m[2] * u[0] + m[5] * u[1] + m[8] * u[2]; px = m[2] - w * u[0]; py = m[5] - w * u[1]; pz = m[8] - w * u[2]; l = Math.hypot(px, py, pz) || 1; } px /= l; py /= l; pz /= l;
  const nx = u[0] * a + px * b, ny = u[1] * a + py * b, nz = u[2] * a + pz * b, s0 = [(A[0] - N[0]) / L2, (A[1] - N[1]) / L2, (A[2] - N[2]) / L2], s1 = [(ax - nx) / L2, (ay - ny) / L2, (az - nz) / L2];
  mul3(_mr, mmTurn(_mq, [kx / L1, ky / L1, kz / L1], [nx / L1, ny / L1, nz / L1]), R[h]); R[h].set(_mr); mul3(_mr, mmTurn(_mq, s0, s1), R[n]); R[n].set(_mr); const ex = H[0] + ax - A[0], ey = H[1] + ay - A[1], ez = H[2] + az - A[2]; N[0] = H[0] + nx; N[1] = H[1] + ny; N[2] = H[2] + nz; A[0] += ex; A[1] += ey; A[2] += ez; P[t][0] += ex; P[t][1] += ey; P[t][2] += ez;
}
if (typeof module !== 'undefined') module.exports = { MotionDB, mmWish, legIK };
