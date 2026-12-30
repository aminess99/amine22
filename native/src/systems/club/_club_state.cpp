/* مولّد من @club_state.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Dict<Str> LN;
Num clubDirty;
Num today;
Str clubForm;
void init__club_state() {
  /* حالة النادي: الحفظ والتاريخ تعطيهما طبقة التطبيق*/
  LN = Dict<Str>::make().put(s_gk, s698_).put(s_df, s699_).put(s_mf, s700_).put(s_fw, s701_);
  clubDirty = 0.;
  today = 0.;
  clubForm = s205_;
}
}  // namespace g
