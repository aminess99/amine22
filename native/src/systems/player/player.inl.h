/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
namespace g {
inline Fun<Num()> seeded(Num s) {
  return [=]() mutable -> Num {
    s = (Num)i32(s + 1831565813.);
    Num t = imul((Num)(i32(s) ^ i32((Num)(u32(s) >> (u32(15.) & 31)))), (Num)(i32(1.) | i32(s)));
    t = (Num)(i32(t + imul((Num)(i32(t) ^ i32((Num)(u32(t) >> (u32(7.) & 31)))), (Num)(i32(61.) | i32(t)))) ^ i32(t));
    return ((Num)(u32((Num)(i32(t) ^ i32((Num)(u32(t) >> (u32(14.) & 31))))) >> (u32(0.) & 31))) / 4294967296.;
  };
}
inline Num hash(Str s) {
  Num h = 2166136261.;
  {
    auto _1 = strChars(toS(s));
    for (size_t _2 = 0; _2 < _1.n(); _2++) {
      Str c = _1.v()[_2];
      h = imul((Num)(i32(h) ^ i32(c.code(0.))), 16777619.);
    }
  }
  return (Num)(u32(h) >> (u32(0.) & 31));
}
inline Num rating(Str ln, Dict<Num> a) {
  return rint_(((ln == s_gk) ? a[s_gk] * .8 + a[s_pas] * .08 + a[s_pace] * .04 + 7.
                             : ((ln == s_df) ? a[s_def] * .6 + a[s_pace] * .2 + a[s_pas] * .2
                                             : ((ln == s_mf) ? a[s_pas] * .45 + a[s_dri] * .2 + a[s_pace] * .15 + a[s_def] * .2
                                                             : a[s_sho] * .45 + a[s_pace] * .25 + a[s_dri] * .3))));
}
inline Ref<TraitsOf> fixHead(Ref<TraitsOf> p) {
  Ref<FaceOf> L = p->look;
  if (!((tr(({
           Num _8 = L->head;
           _8 == trunc(_8) && !std::isinf(_8);
         })) &&
         (L->head >= 0.)) &&
        (L->head < 32.))) {
    L->dark = Bool(L->tile >= 5.);
    Arr<Num> pool = (tr(L->dark) ? HEADS[s_af] : ({
      Arr<Num> _9 = HEADS[p->reg];
      tr(_9) ? _9 : HEADS[s_eu];
    }));
    L->head = pool[fmod(hash(toS(p->id)), pool.len())];
  }
  return p;
}
inline Num rootAt(Arr<Num> a, Num t) {
  Num x = clamp(t / CFG->root->step, 0., a.len() - 1.);
  Num i = min_(a.len() - 2., floor(x));
  return a[i] + (a[i + 1.] - a[i]) * (x - i);
}
}  // namespace g
