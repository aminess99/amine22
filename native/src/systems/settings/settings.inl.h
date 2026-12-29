/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
namespace g {
inline Ref<TK> K(Str a, Str b, Str pat, Str sh, Str so, Str num) {
  return ({
    auto _o1 = mk<TK>();
    _o1->a = a;
    _o1->b = b;
    _o1->pat = pat;
    _o1->sh = sh;
    _o1->so = so;
    _o1->num = num;
    _o1;
  });
}
inline Num ovr(Ref<Nation> t) { return rint_((t->att + t->mid + t->def) / 3.); }
inline Ref<ASTT> AST(Num k) {
  return ({
    Ref<ASTT> _40 = TUNE->assist[k];
    tr(_40) ? _40 : TUNE->assist[1];
  });
}
}  // namespace g
