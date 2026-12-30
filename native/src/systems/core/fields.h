/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "types.h"
namespace g {
inline Num& dynf_Num(const Ref<Duel>& o, Str k) {
  static Num none;
  if (k == s_patient) return o->patient;
  if (k == s_stand) return o->stand;
  if (k == s_slide) return o->slide;
  if (k == s_rate) return o->rate;
  if (k == s_readUser) return o->readUser;
  if (k == s_rateUser) return o->rateUser;
  if (k == s_ratePress) return o->ratePress;
  if (k == s_rateJockey) return o->rateJockey;
  none = und<Num>();
  return none;
}
}  // namespace g
