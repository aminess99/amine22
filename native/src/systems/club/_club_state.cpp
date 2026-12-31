/* مولّد من @club_state.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Dict<Str> LN;
Num clubDirty;
Num today;
Str clubForm;
void init__club_state() {
  /* حالة النادي: الحفظ والتاريخ تعطيهما طبقة التطبيق*/
  LN = Dict<Str>::make().put(s_gk, s721_).put(s_df, s722_).put(s_mf, s723_).put(s_fw, s724_);
  clubDirty = 0.;
  today = 0.;
  clubForm = s205_;
}
}  // namespace g
