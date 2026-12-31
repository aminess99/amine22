/* مولّد من animation/MotionMatching.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Arr<Num> MMT;
Arr<Num> MMW;
Arr<Arr<Num>> MIRP;
void MotionDB::ctor(Str js, Arr<int16_t> v0) {
  Ref<Rec4> H = fromJ<Ref<Rec4>>(js);
  this->ok = Bool(H->nd == ND);
  if (!tr(this->ok)) { return; }
  Arr<int16_t> v = (this->v = v0);
  Num W = (this->W = H->w);
  Num n = (this->n = v.len() / W);
  this->fps = H->fps;
  this->clips = H->c;
  this->end = arrN<int32_t>(n, 0);
  this->beg = arrN<int32_t>(n, 0);
  this->can = arrN<uint8_t>(n, 0);
  Arr<float> F = (this->F = arrN<float>(2. * n * MMF, 0));
  auto g = [&](Num i, Num k) -> Num { return v[i * W + ND + k] / 1000.; };
  Arr<Num> f = arrN<Num>(MMF, 0);
  {
    auto _1 = H->c;
    for (size_t _2 = 0; _2 < _1.n(); _2++) {
      Ref<Clip> c = _1.v()[_2];
      for (Num i = c->off, e = c->off + c->n - 1.; i <= e; i++) {
        this->end.w(i) = e;
        this->beg.w(i) = c->off;
        this->can.w(i) = ((i < e - 8.) ? 1. : 0.);
        Num vx = g(i, 0.);
        Num vz = g(i, 1.);
        Num a = max_(c->off, i - 1.);
        Num z = min_(e, i + 1.);
        Num q = H->fps / ({
                  Num _3 = z - a;
                  tr(_3) ? _3 : 1.;
                });
        Num yr = g(i, 2.);
        for (Num s = 0.; s < 2.; s++) {
          Num o = 3. + s * 3.;
          Num x = g(i, o);
          Num y = g(i, o + 1.);
          Num w = g(i, o + 2.);
          f.w(s * 3.) = x;
          f.w(s * 3. + 1.) = y;
          f.w(s * 3. + 2.) = w; /* سرعة القدم في العالم بإطار اللاعب */
          f.w(6. + s * 3.) = (g(z, o) - g(a, o)) * q + vx + yr * w;
          f.w(7. + s * 3.) = (g(z, o + 1.) - g(a, o + 1.)) * q;
          f.w(8. + s * 3.) = (g(z, o + 2.) - g(a, o + 2.)) * q + vz - yr * x;
        }
        f.w(12) = vx;
        f.w(13) = vz;
        Num x = 0.;
        Num w = 0.;
        Num r = 0.;
        Num k = 0.;
        for (Num t = 1.; t <= 18.; t++) {
          Num j = min_(e, i + t - 1.);
          Num sn = sin_(r);
          Num cs = cos_(r);
          Num a1 = g(j, 0.);
          Num a2 = g(j, 1.);
          x += (a1 * cs + a2 * sn) / H->fps;
          w += (a2 * cs - a1 * sn) / H->fps;
          r += g(j, 2.) / H->fps;
          if (fmod(t, 6.) == 0.) {
            f.w(14. + k * 2.) = x;
            f.w(15. + k * 2.) = w;
            f.w(20. + k * 2.) = sin_(r);
            f.w(21. + k * 2.) = cos_(r);
            k++;
          }
        }
        for (Num d = 0.; d < MMF; d++) { F.w(i * MMF + d) = f[d] * MMW[d]; } /* المعكوس: يبدّل القدمين ويعكس الجانب */
        for (Num d = 0.; d < MMF; d++) {
          Num s = ((d < 12.) ? ((d < 6.) ? fmod(d + 3., 6.) : 6. + (fmod(d - 3., 6.))) : d);
          Bool neg = ((d < 12.) ? Bool(fmod(d, 3.) == 0.) : Bool(fmod(d, 2.) == 0.));
          F.w((n + i) * MMF + d) = f[s] * (tr(neg) ? -1. : 1.) * MMW[d];
        }
      }
    }
  } /* صناديق من 16 لقطة: ما كان أبعد من الأفضل يُتخطى كله، فيقل الحساب كثيراً */
  this->nb = ceil(2. * n / MMB);
  this->lo = arrN<float>(this->nb * MMF, 0).fill(1000000000.);
  this->hi = arrN<float>(this->nb * MMF, 0).fill(-1000000000.);
  for (Num j = 0.; j < 2. * n; j++) {
    if (!tr(this->can[fmod(j, n)])) { continue; }
    Num b2 = ((Num)i32(j / MMB)) * MMF;
    for (Num d = 0.; d < MMF; d++) {
      Num x = F[j * MMF + d];
      if (x < this->lo[b2 + d]) { this->lo.w(b2 + d) = x; }
      if (x > this->hi[b2 + d]) { this->hi.w(b2 + d) = x; }
    }
  }
  this->best = 0.;
  this->cost = 0.;
  this->last = 0.;
  this->seen = 0.;
}
Num MotionDB::dist(Num j, Arr<Num> q) {
  Arr<float> F = this->F;
  Num o = j * MMF;
  Num c = 0.;
  for (Num d = 0.; d < MMF; d++) {
    Num e = F[o + d] - q[d];
    c += e * e;
  }
  return c;
}
/* أقرب لقطة إلى q. skip: لا يعيد اللقطة الحالية وجيرانها*/
Num MotionDB::pick(Arr<Num> q, Num skip, Num max) {
  if (isU(max)) max = 1000000000.;
  Arr<float> F = this->F;
  Arr<float> lo = this->lo;
  Arr<float> hi = this->hi;
  Num n = this->n;
  Arr<uint8_t> can = this->can;
  Num best = max;
  Num at = -1.;
  this->seen = 0.;
  Num order = this->last;
  for (Num r = -1.; r < this->nb; r++) {
    Num b = ((r < 0.) ? order : r);
    if (r == order) { continue; }
    Num c = 0.;
    Num o = b * MMF;
    for (Num d = 0.; (d < MMF) && (c < best); d++) {
      Num v = q[d];
      Num l = lo[o + d];
      Num h = hi[o + d];
      if (v < l) {
        c += (l - v) * (l - v);
      } else if (v > h) {
        c += (v - h) * (v - h);
      }
    }
    if (c >= best) { continue; }
    for (Num j = b * MMB, e = min_(2. * n, j + MMB); j < e; j++) {
      if (!tr(can[((j < n) ? j : j - n)]) || ((j > skip - 9.) && (j < skip + 9.))) { continue; }
      this->seen++;
      Num s = 0.;
      o = j * MMF;
      for (Num d = 0.; d < MMF; d++) {
        Num x = F[o + d] - q[d];
        s += x * x;
        if (s >= best) { break; }
      }
      if (s < best) {
        best = s;
        at = j;
      }
    }
  }
  if (at >= 0.) { this->last = (Num)i32(at / MMB); }
  this->best = at;
  this->cost = best;
  return at;
}
/* الوضعية عند لقطة كسرية*/
Arr<Num> MotionDB::pose(Num f, Num mir, Arr<Num> o) {
  Num i = floor(f);
  Num w = f - i;
  Num W = this->W;
  Arr<int16_t> v = this->v;
  Num a = i * W;
  Num b = min_(this->end[i], i + 1.) * W;
  for (Num d = 0.; d < ND; d++) {
    Num x = (v[a + d] + (v[b + d] - v[a + d]) * w) / ((d == 5.) ? 1000. : 10.);
    if (tr(mir)) {
      o.w(MIRP[d][0]) = x * MIRP[d][1];
    } else {
      o.w(d) = x;
    }
  }
  return o;
}
Arr<Num> MotionDB::vel(Num f, Num mir, Arr<Num> o) {
  Num i = floor(f) * this->W + ND;
  o.w(0) = this->v[i] / (tr(mir) ? -1000. : 1000.);
  o.w(1) = this->v[i + 1.] / 1000.;
  return o;
}
/* هل القدم s (0 يسار) ثابتة؟*/
Num MotionDB::con(Num f, Num mir, Num s) {
  return (Num)(i32((Num)(i32(this->v[rint_(f) * this->W + ND + 9.]) >> (u32((tr(mir) ? 1. - s : s)) & 31))) & i32(1.));
}
/* المسار المطلوب: يقترب اللاعب من سرعته المرغوبة كنابض، ويلتفت نحو وجهته*/
Arr<Num> mmWish(Ref<MmWish> S, Ref<MmWish2> s, Ref<Ent> ball, Arr<Num> q) {
  Num c = cos_(S->yaw);
  Num n = sin_(S->yaw);
  Bool has = Bool(!isU(s->ws) && !isU(s->ws));
  Num gx = (tr(has) ? s->wx * s->ws : S->vx + S->ax * .15);
  Num gz = (tr(has) ? s->wz * s->ws : S->vz + S->az * .15);
  if (!tr(has) && (S->vx * gx + S->vz * gz < 0.)) { gx = (gz = 0.); }
  if (!tr(std::isfinite(gx + gz))) { gx = (gz = 0.); }
  Num m = max_(hypot_(gx, gz), hypot_(S->vx, S->vz));
  Num k = ((m > 4.3) ? 4.3 / m : 1.);
  Num vx = S->vx * k;
  Num vz = S->vz * k;
  Num gs = hypot_(gx, gz);
  gx *= k;
  gz *= k;
  Num a = S->yaw;
  if ((tr(s->look) && (gs < 5.)) && tr(ball)) {
    a = atan2_(ball->x - s->x, ball->z - s->z);
  } else if (gs > .7) {
    a = atan2_(gx, gz);
  } else {
    a = s->rot;
  }
  Num da = a - S->yaw;
  da = atan2_(sin_(da), cos_(da));
  Num T = .16;
  q.w(12) = vx * c - vz * n;
  q.w(13) = vx * n + vz * c;
  for (Num i = 0.; i < 3.; i++) {
    Num t = MMT[i];
    Num e = exp_(-t / T);
    Num x = gx * t + (vx - gx) * T * (1. - e);
    Num z = gz * t + (vz - gz) * T * (1. - e);
    Num r = da * (1. - exp_(-t / .13));
    q.w(14. + i * 2.) = x * c - z * n;
    q.w(15. + i * 2.) = x * n + z * c;
    q.w(20. + i * 2.) = sin_(r);
    q.w(21. + i * 2.) = cos_(r);
  }
  S->want = gs / k;
  return q;
}
Arr<Num> _mq;
Arr<Num> _mr;
Arr<Num> mmTurn(Arr<Num> o, Arr<Num> a, Arr<Num> b) {
  Num x = a[1] * b[2] - a[2] * b[1];
  Num y = a[2] * b[0] - a[0] * b[2];
  Num z = a[0] * b[1] - a[1] * b[0];
  Num c = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  Num k = 1. / (1. + max_(-.99, c));
  o.w(0) = c + x * x * k;
  o.w(1) = x * y * k - z;
  o.w(2) = x * z * k + y;
  o.w(3) = x * y * k + z;
  o.w(4) = c + y * y * k;
  o.w(5) = y * z * k - x;
  o.w(6) = x * z * k - y;
  o.w(7) = y * z * k + x;
  o.w(8) = c + z * z * k;
  return o;
}
void legIK(Ref<Skeleton> sk, Num k, Num dx, Num dy, Num dz) {
  Dict<Num> I_ = sk->ix;
  Str s = (tr(k) ? s_R : s_L);
  Num h = I_[cat(s_thigh, s)];
  Num n = I_[cat(s_shin, s)];
  Num f = I_[cat(s_foot, s)];
  Num t = I_[cat(s_toe, s)];
  Arr<Arr<Num>> P = sk->P;
  Arr<Arr<Num>> R = sk->R;
  Arr<Num> H = P[h];
  Arr<Num> N = P[n];
  Arr<Num> A = P[f];
  Num ax = A[0] + dx - H[0];
  Num ay = A[1] + dy - H[1];
  Num az = A[2] + dz - H[2];
  Num L1 = hypot_(N[0] - H[0], N[1] - H[1], N[2] - H[2]);
  Num L2 = hypot_(A[0] - N[0], A[1] - N[1], A[2] - N[2]);
  Num d = hypot_(ax, ay, az);
  Num M = (L1 + L2) * .9985;
  if (d > M) {
    Num q = M / d;
    ax *= q;
    ay *= q;
    az *= q;
    d = M;
  }
  if (d < .2) { return; }
  Arr<Num> u = Arr<Num>({ax / d, ay / d, az / d});
  Num a = (L1 * L1 - L2 * L2 + d * d) / (2. * d);
  Num b = sqrt(max_(
      0.,
      L1 * L1 -
          a * a)); /* جهة الركبة من الساق قبل النقل، ثم تدور مع الساق. لو قيست على الاتجاه الجديد لوقعت أحياناً خلفه فتنقلب الركبة إلى الوراء للقطة */
  Num kx = N[0] - H[0];
  Num ky = N[1] - H[1];
  Num kz = N[2] - H[2];
  Num D0 = ({
    Num _4 = hypot_(A[0] - H[0], A[1] - H[1], A[2] - H[2]);
    tr(_4) ? _4 : 1.;
  });
  Arr<Num> u0 = Arr<Num>({(A[0] - H[0]) / D0, (A[1] - H[1]) / D0, (A[2] - H[2]) / D0});
  Num e = kx * u0[0] + ky * u0[1] + kz * u0[2];
  Num qx = kx - e * u0[0];
  Num qy = ky - e * u0[1];
  Num qz = kz - e * u0[2];
  mmTurn(_mq, u0, u);
  Num px = _mq[0] * qx + _mq[1] * qy + _mq[2] * qz;
  Num py = _mq[3] * qx + _mq[4] * qy + _mq[5] * qz;
  Num pz = _mq[6] * qx + _mq[7] * qy + _mq[8] * qz;
  Num l = hypot_(px, py, pz);
  if (l < .012) {
    Arr<Num> m = R[h];
    Num w = m[2] * u[0] + m[5] * u[1] + m[8] * u[2];
    px = m[2] - w * u[0];
    py = m[5] - w * u[1];
    pz = m[8] - w * u[2];
    l = ({
      Num _5 = hypot_(px, py, pz);
      tr(_5) ? _5 : 1.;
    });
  }
  px /= l;
  py /= l;
  pz /= l;
  Num nx = u[0] * a + px * b;
  Num ny = u[1] * a + py * b;
  Num nz = u[2] * a + pz * b;
  Arr<Num> s0 = Arr<Num>({(A[0] - N[0]) / L2, (A[1] - N[1]) / L2, (A[2] - N[2]) / L2});
  Arr<Num> s1 = Arr<Num>({(ax - nx) / L2, (ay - ny) / L2, (az - nz) / L2});
  mul3(_mr, mmTurn(_mq, Arr<Num>({kx / L1, ky / L1, kz / L1}), Arr<Num>({nx / L1, ny / L1, nz / L1})), R[h]);
  R[h].set(_mr);
  mul3(_mr, mmTurn(_mq, s0, s1), R[n]);
  R[n].set(_mr);
  Num ex = H[0] + ax - A[0];
  Num ey = H[1] + ay - A[1];
  Num ez = H[2] + az - A[2];
  N.w(0) = H[0] + nx;
  N.w(1) = H[1] + ny;
  N.w(2) = H[2] + nz;
  A.w(0) += ex;
  A.w(1) += ey;
  A.w(2) += ez;
  P[t].w(0) += ex;
  P[t].w(1) += ey;
  P[t].w(2) += ez;
}
void init_MotionMatching() {
  /* Motion matching: قاعدة لقطات مسجلة، ويُختار منها أقرب لقطة إلى وضع القدمين الآن وإلى المسار المطلوب بعد لحظات.
     الفيزياء تقود المكان دائماً؛ وهذا الملف للعرض فقط ولا يعمل على الخادم. القاعدة: a/motion.bin (tools/football/motion.cjs)*/
  MMT = Arr<Num>({.2, .4, .6});
  /* أوزان المقارنة: القدمان (مكان وسرعة)، سرعة الجسم، المسار بعد .2 و.4 و.6 ث، والاتجاه عندها*/
  MMW = Arr<Num>({6., 5., 6., 6., 5., 6., .42, .25, .42, .42, .25, .42, 1.2, 1.2, 3.2, 3.2, 2.3, 2.3, 1.7, 1.7, 1.2, 1.2, 1.5, 1.5, 1.5, 1.5});
  MIRP = DOF.template map<Arr<Num>>([](Str _, Num d) -> Arr<Num> {
    Arr<Num> p = arrN<Num>(ND).fill(0.);
    p.w(d) = 1.;
    Arr<Num> q = mirrorPose(p);
    Num k = q.findIndex([](Num v) -> Bool { return Bool(v != 0.); });
    return Arr<Num>({k, q[k]});
  });
  /* تثبيت القدم: ساق من عظمتين تُحل مباشرة على المصفوفات، والقدم تبقى حيث وُضعت*/
  _mq = arrN<Num>(9., 0);
  _mr = arrN<Num>(9., 0);
}
}  // namespace g
