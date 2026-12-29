/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "../core/types.h"
namespace g {
extern Dict<Str> STYLES;
extern Arr<Str> MARKS;
extern Arr<Str> PRESS;
extern Arr<Str> LINES;
extern Ref<TAC0T> TAC0;
inline constexpr Num SUBS = 5.;
extern Dict<Arr<Str>> ORDERS;
extern Arr<Str> BENCH;
inline Arr<Str> ordersFor(Ref<OrdersFor> p);
}  // namespace g
