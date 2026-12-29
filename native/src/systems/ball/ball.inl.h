/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
namespace g {
inline void ground(Bool wet) {
  ROLL = (tr(wet) ? .88 : 1.2);
  SKID = (tr(wet) ? 2.4 : 3.6);
}
inline Num clamp(Num v, Num a, Num b) { return ((v < a) ? a : ((v > b) ? b : v)); }
inline Num rnd(Num a, Num b) { return a + rand_() * (b - a); }
inline Num gauss() { return (rand_() + rand_() + rand_() - 1.5) * 1.15; }
inline Num angd(Num a, Num b) {
  Num d = fmod(a - b, M_PI * 2.);
  if (d > M_PI) { d -= M_PI * 2.; }
  if (d < -M_PI) { d += M_PI * 2.; }
  return d;
}
inline Num smooth01(Num v) {
  v = max_(0., min_(1., v));
  return v * v * (3. - 2. * v);
}
inline Bool shotMv(Num v) { return Bool((v == 1.) || ((v > 9.) && (v < 15.))); }
inline Ref<Ent> spinOf(Num vx, Num vz, Num top, Num side) {
  Num l = ({
    Num _2 = hypot_(vx, vz);
    tr(_2) ? _2 : 1.;
  });
  return ({
    auto _o3 = mk<Ent>();
    _o3->wx = vz / l * top;
    _o3->wy = ({
      Num _4 = side;
      tr(_4) ? _4 : 0.;
    });
    _o3->wz = -vx / l * top;
    _o3;
  });
}
inline Num STRIDE(Num v) {
  return ((v < 1.5) ? 1.34 : ((v < 3.6) ? 1.34 + (v - 1.5) * .552 : ((v < 5.8) ? 2.5 + (v - 3.6) * .4545 : 3.5 + (min_(v, 9.) - 5.8) * .375)));
}
inline Num rollV(Num d, Num ve) {
  Num c = .0145;
  Num a = ROLL / c;
  return sqrt((ve * ve + a) * exp_(2. * c * d) - a);
}
inline Arr<Num> handPath(Num mv, Num u) {
  Arr<Arr<Num>> K = HANDP[mv];
  Num i = 0.;
  while ((i < K.len() - 2.) && (K[i + 1.][0] <= u)) { i++; }
  Arr<Num> a = K[i];
  Arr<Num> b = K[i + 1.];
  Num q = clamp((u - a[0]) / (b[0] - a[0]), 0., 1.);
  Num w = ((i == K.len() - 2.) ? q : q * q * (3. - 2. * q));
  return Arr<Num>({1., 2., 3.}).template map<Num>([&](Num j) -> Num { return a[j] + (b[j] - a[j]) * w; });
}
}  // namespace g
