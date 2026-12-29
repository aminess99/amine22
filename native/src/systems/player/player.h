/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "../core/types.h"
namespace g {
extern Arr<Str> ABIL;
extern Ref<ABNT> ABN;
extern Arr<Str> LINEUP;
inline constexpr Num AXES = 14.;
extern Dict<Arr<Num>> HEADS;
inline constexpr Num HEAD_REF = 11.;
extern Ref<TRAITST> TRAITS;
extern Dict<Arr<Ref<TraitsOf>>> _ros;
extern Ref<REFEREET> REFEREE;
extern NDict<Arr<Str>> ROOTC;
extern NDict<Arr<Str>> ROOTA;
extern Arr<Ref<SKILLST>> SKILLS;
extern Ref<COMBOT> COMBO;
inline Fun<Num()> seeded(Num s);
inline Num hash(Str s);
Dict<Num> abilities(Str ln, Ref<Nation> T, Fun<Num()> r, Num less);
Dict<Num> traitsOf(Ref<TraitsOf> man);
inline Num rating(Str ln, Dict<Num> a);
Ref<FaceOf> faceOf(Num seed, Str reg, Str ln);
inline Ref<TraitsOf> fixHead(Ref<TraitsOf> p);
Ref<TraitsOf> makeMan(Num seed, Str name, Str ln, Ref<Nation> T, Num less);
Arr<Ref<TraitsOf>> rosterOf(Ref<Nation> T);
inline Num rootAt(Arr<Num> a, Num t);
}  // namespace g
