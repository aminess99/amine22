/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
namespace g {
inline Str lineOf(Num i, Arr<Num> f) { return ((i == 0.) ? s_gk : ((f[0] < -.5) ? s_df : ((f[0] < .4) ? s_mf : s_fw))); }
inline Arr<Num> throwPath(Num u) {
  Num i = 0.;
  while ((i < THROWP.len() - 2.) && (THROWP[i + 1.][0] <= u)) { i++; }
  Arr<Num> a = THROWP[i];
  Arr<Num> b = THROWP[i + 1.];
  Num q = clamp((u - a[0]) / (b[0] - a[0]), 0., 1.);
  Num w = q * q * (3. - 2. * q) * .5 + q * .5;
  return Arr<Num>({a[1] + (b[1] - a[1]) * w, a[2] + (b[2] - a[2]) * w});
}
}  // namespace g
