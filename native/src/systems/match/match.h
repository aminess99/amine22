/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "../core/types.h"
namespace g {
extern Dict<Arr<Arr<Num>>> FORMATIONS;
extern Arr<Num> NUMBERS;
inline Str lineOf(Num i, Arr<Num> f);
Ref<Match> linkMatch(Fun<void(Str, Ref<Ev>)> on);
}  // namespace g
