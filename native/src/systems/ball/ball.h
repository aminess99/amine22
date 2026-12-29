/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "../core/types.h"
namespace g {
inline constexpr Num PL = 52.5;
inline constexpr Num PW = 34.;
inline constexpr Num GW = 3.66;
inline constexpr Num GH = 2.44;
inline constexpr Num BR = .11;
inline constexpr Num GRAV = 9.8;
extern Num ROLL;
extern Num SKID;
extern Ref<ANT> AN;
extern Arr<Num> ANLEN;
extern Arr<Num> SADLEN;
extern Arr<Num> SIGLEN;
extern Arr<Num> HIT;
extern Arr<Num> KLEN;
extern Arr<Num> SLEN;
inline constexpr Num STUMBLE = .8;
extern NDict<Str> SHOTK;
extern Arr<Num> FALLEN;
extern Arr<Num> DIVLEN;
inline constexpr Num DRAG = .0105;
inline constexpr Num MAG = .0042;
inline constexpr Num MU = .42;
extern Ref<POSST> POSS;
extern NDict<Arr<Arr<Num>>> HANDP;
inline void ground(Bool wet);
inline Num clamp(Num v, Num a, Num b);
inline Num rnd(Num a, Num b);
inline Num gauss();
inline Num angd(Num a, Num b);
inline Num smooth01(Num v);
inline Bool shotMv(Num v);
inline Ref<Ent> spinOf(Num vx, Num vz, Num top, Num side);
Num bendAim(Ref<Ent> b, Num vx, Num vz, Num wy, Num d);
inline Num STRIDE(Num v);
void stepBall(Ref<Ent> b, Num h, Ref<StepBall> hooks);
inline Num rollV(Num d, Num ve);
Arr<Num> aimBall(Ref<Ent> b0, Num x, Num y, Num z, Num v, Num top, Num side);
Arr<Num> loftBall(Ref<Ent> b0, Num x, Num y, Num z, Num t, Num top, Num side);
inline Arr<Num> handPath(Num mv, Num u);
}  // namespace g
