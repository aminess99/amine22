/* مدير سير المباراة: يبدأها، ويستقبل أحداثها، وينقلها من شوط إلى شوط، ويعيدك إلى القائمة الصحيحة */
#pragma once
#include "state.h"
namespace Flow {
struct Extra { bool solo = false, shoot = false, cup = false; std::string drill; }; /* تدريب (وdrill نوع التمرين)، ركلات ترجيح، لا بد من فائز */
extern std::string view; /* اسم الشاشة المفتوحة. فارغ: اللعب */ extern bool crashed; /* توقفت اللعبة وسط مباراة في المرة السابقة */
void load(); void demo(); void begin(const Ref<g::Nation> &A, const Ref<g::Nation> &B, Extra x); void again(); void menu(); /* نهاية المباراة إلى البداية */
void quit(); /* انسحاب */ void next(); /* بعد مباراة نادٍ أو بطولة */ void pause(); void resume(); void nextHalf(); void step(float h); /* مؤقتات */ void hide();
Ref<g::TK> kitOf(int side); /* قميص الفريقين المختارين في القائمة */
}
