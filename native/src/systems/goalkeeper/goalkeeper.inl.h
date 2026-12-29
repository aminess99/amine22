/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
namespace g {
inline Ref<DIVET> diveOf(Num mv, Num y) {
  return (tr(mv) ? DIVE[mv] : ({
    auto _o10 = mk<DIVET>();
    _o10->ext = .97 - .2 * clamp((y - 1.2) / .9, 0., 1.);
    _o10->at = .36 + .14 * clamp((.8 - y) / .5, 0., 1.);
    _o10;
  }));
}
}  // namespace g
