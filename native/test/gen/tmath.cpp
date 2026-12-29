/* مولّد من tmath.js بأداة native/jsc: لا تعدّله هنا */
#include "gen.h"
namespace tmx {
Num t_exp(Num x) {
  if (x != x) { return x; }
  if (x > 709.) { return INFINITY; }
  if (x < -745.) { return 0.; }
  Num k = floor(x * 1.4426950408889634 + .5);
  Num r = x - k * .6931471803691238 - k * 1.9082149292705877e-10;
  Num p = 1.;
  for (Num i = 14.; i >= 1.; i--) { p = 1. + r * p / i; }
  Num m = 1.;
  Num b = ((k < 0.) ? .5 : 2.);
  Num n = ((k < 0.) ? -k : k);
  while (n > 0.) {
    if (fmod(n, 2.) == 1.) { m *= b; }
    b *= b;
    n = floor(n / 2.);
  }
  return p * m;
}
Num t_pow(Num a, Num b) {
  if (b == 0.) { return 1.; }
  if (a == 1.) { return 1.; }
  if (b == 2.) { return a * a; }
  if (b == .5) { return sqrt(a); }
  if (a == 0.) { return ((b > 0.) ? 0. : INFINITY); }
  Num n = floor(b);
  if (((n == b) && (b > 0.)) && (b < 64.)) {
    Num r = 1.;
    for (Num i = 0.; i < b; i++) { r *= a; }
    return r;
  }
  if (a < 0.) {
    if (n != b) { return NaN_; }
    Num r = t_exp(b * t_log(-a));
    return ((fmod(n, 2.) == 0.) ? r : -r);
  }
  return t_exp(b * t_log(a));
}
void init_tmath() {}
}  // namespace tmx
