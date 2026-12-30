/* نظام شاشة المباراة: النتيجة والوقت والخريطة وأسماء اللاعبين والعلامات والرسائل */
#pragma once
#include "../game/state.h"
#include "../ui/paint.h"
namespace Hud {
void reset(); void event(Str e, Ref<g::Ev> d); /* رسائل أحداث المباراة */ void frame(float h);
void toast(std::string s, float sec = 1.5f, char tone = 0); /* tone: y أصفر، r أحمر */
void marks(); Ref<g::Ent> passMate(); /* من ستصله التمريرة الآن */ void draw(); void board(); /* لوحة الملعب */ void ledGoal(); /* لوحات الإعلان بعد هدف */ std::string clock();
/* خطأ يمكن تنفيذه بسرعة لفريق team */ bool quickFor(int team); void quickSent();
bool pauseHit(float x, float y);
}
