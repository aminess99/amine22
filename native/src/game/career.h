/* ما بين المباريات: ناديك وحفظه، وبطولة الـ16 */
#pragma once
#include "state.h"
namespace Career {
void load(); void sync(); /* يكتب النادي إن تغيّر */ std::string backup(); bool restore(std::string text);
/* مباراة نادٍ: league أو friend. فارغ: ليست مباراة نادٍ */
extern std::string kind; extern Ref<g::Settle2> award; void done(bool quit); struct Opp { Ref<g::Nation> T; bool home; }; Opp rival();
struct Fx : Obj { Num a = 0, b = 0; Arr<Num> s; template <class F> void jf(F f) { f("a", a); f("b", b); f("s", s); } };
struct Cup : Obj { Bool on = false, lost = false; Num me = 0, round = 0; Arr<Arr<Ref<Fx>>> fx; template <class F> void jf(F f) { f("on", on); f("lost", lost); f("me", me); f("round", round); f("fx", fx); } };
extern Ref<Cup> cup; extern bool cupGame; void cupStart(int me); int cupRival(); void cupResult(Num x, Num y); void cupClear();
}
