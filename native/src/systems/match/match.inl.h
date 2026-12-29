/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
namespace g {
inline Str lineOf(Num i, Arr<Num> f) { return ((i == 0.) ? s_gk : ((f[0] < -.5) ? s_df : ((f[0] < .4) ? s_mf : s_fw))); }
}  // namespace g
