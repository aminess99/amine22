/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "../core/types.h"
namespace g {
extern Arr<Ref<Nation>> TEAMS;
extern Dict<Arr<Str>> NAMES;
extern Dict<Arr<Str>> SKIN;
extern Dict<Arr<Str>> HAIR;
extern Dict<Arr<Arr<Num>>> FORMS;
extern Arr<Num> NUMS;
extern Ref<CFGT> CFG;
extern Arr<Ref<Diff>> DIFF;
extern Ref<TUNET> TUNE;
inline Ref<TK> K(Str a, Str b, Str pat, Str sh, Str so, Str num);
inline Num ovr(Ref<Nation> t);
inline Ref<ASTT> AST(Num k);
}  // namespace g
