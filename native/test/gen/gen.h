/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "../../src/js.h"
namespace tmx {
inline const Str sE{""};

inline constexpr Num T_P1 = 1.5707963267341256;
inline constexpr Num T_P2 = 6.077100506303966e-11;
inline constexpr Num T_P3 = 2.0222662487959506e-21;
inline Num ks(Num x);
inline Num kc(Num x);
inline Num t_sin(Num x);
inline Num t_cos(Num x);
inline Num t_tan(Num x);
inline Num t_atan(Num x);
inline Num t_atan2(Num y, Num x);
Num t_exp(Num x);
inline Num t_log(Num x);
Num t_pow(Num a, Num b);
inline Num t_asin(Num x);
inline Num t_acos(Num x);
inline Num ks(Num x) {
  Num z = x * x;
  return x + x * z *
                 (-.16666666666666632 +
                  z * (.00833333333332249 +
                       z * (-.0001984126982985795 + z * (.0000027557313707070068 + z * (-2.5050760253406863e-8 + z * 1.58969099521155e-10)))));
}
inline Num kc(Num x) {
  Num z = x * x;
  return 1. - (.5 * z -
               z * z *
                   (.0416666666666666 +
                    z * (-.001388888888887411 +
                         z * (.00002480158728947673 + z * (-2.7557314351390663e-7 + z * (2.087572321298175e-9 + z * (-1.1359647557788195e-11)))))));
}
inline Num t_sin(Num x) {
  if (!((x > -1000000000000000.) && (x < 1000000000000000.))) { return NaN_; }
  Num k = floor(x * .6366197723675814 + .5);
  Num r = x - k * T_P1 - k * T_P2 - k * T_P3;
  Num q = k - floor(k / 4.) * 4.;
  return ((q == 0.) ? ks(r) : ((q == 1.) ? kc(r) : ((q == 2.) ? -ks(r) : -kc(r))));
}
inline Num t_cos(Num x) {
  if (!((x > -1000000000000000.) && (x < 1000000000000000.))) { return NaN_; }
  Num k = floor(x * .6366197723675814 + .5);
  Num r = x - k * T_P1 - k * T_P2 - k * T_P3;
  Num q = k - floor(k / 4.) * 4.;
  return ((q == 0.) ? kc(r) : ((q == 1.) ? -ks(r) : ((q == 2.) ? -kc(r) : ks(r))));
}
inline Num t_tan(Num x) { return t_sin(x) / t_cos(x); }
inline Num t_atan(Num x) {
  if (x != x) { return x; }
  Num a = ((x < 0.) ? -x : x);
  Num b = 0.;
  Num s = 1.;
  if (a > 1.) {
    a = 1. / a;
    b = 1.5707963267948966;
    s = -1.;
  }
  Num h = 0.;
  if (a > .41421356237309503) {
    a = (a - 1.) / (a + 1.);
    h = .7853981633974483;
  }
  Num z = a * a;
  Num p = 0.;
  for (Num k = 45.; k >= 1.; (void)(k -= 2.)) { p = 1. / k - z * p; }
  Num r = b + s * (h + a * p);
  return ((x < 0.) ? -r : r);
}
inline Num t_atan2(Num y, Num x) {
  if ((x != x) || (y != y)) { return NaN_; }
  if (x > 0.) { return t_atan(y / x); }
  if (x < 0.) { return ((y >= 0.) ? t_atan(y / x) + 3.141592653589793 : t_atan(y / x) - 3.141592653589793); }
  return ((y > 0.) ? 1.5707963267948966 : ((y < 0.) ? -1.5707963267948966 : 0.));
}
inline Num t_log(Num x) {
  if ((x != x) || (x < 0.)) { return NaN_; }
  if (x == 0.) { return -INFINITY; }
  if (x == INFINITY) { return x; }
  Num k = 0.;
  Num m = x;
  while (m > 1.4142135623730951) {
    m /= 2.;
    k++;
  }
  while (m < .7071067811865476) {
    m *= 2.;
    k--;
  }
  Num s = (m - 1.) / (m + 1.);
  Num z = s * s;
  Num p = 0.;
  for (Num i = 27.; i >= 1.; (void)(i -= 2.)) { p = 1. / i + z * p; }
  return k * .6931471805599453 + 2. * s * p;
}
inline Num t_asin(Num x) { return t_atan2(x, sqrt((1. - x) * (1. + x))); }
inline Num t_acos(Num x) { return t_atan2(sqrt((1. - x) * (1. + x)), x); }
void init_tmath();
inline void initAll() { init_tmath(); }
}  // namespace tmx
