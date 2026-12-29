/* المشاهد: تقديم الفريقين، وإعادة الأهداف، والتبديل، وما بعد الصافرة. عرض فقط: لا تغيّر حالة المباراة */
#pragma once
#include "../game/state.h"
#include <functional>
namespace Cinema {
enum Kind { NONE, INTRO, REPLAY, SUB, END }; Kind now(); inline bool on() { return now() != NONE; }
void intro(std::function<void()> then); void replay(std::function<void()> then); /* false في any: لا لقطات */ void ending(std::function<void()> then); void sub(const Ref<g::E_sub> &d);
void step(float h); void skip(); void reset(); bool tap(); /* لمسة الشاشة: تخطٍّ */ void draw(float h);
bool poses(float h); /* true: رسمت اللاعبين بنفسها (إعادة) */ void place(); /* أماكن اللاعبين في التقديم والنهاية */ Ref<g::Ent> gaze(); /* إلى أين ينظرون. فارغ: الكرة */
}
