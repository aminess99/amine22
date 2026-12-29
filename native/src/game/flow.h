/* مدير سير المباراة: يبدأها، ويستقبل أحداثها، وينقلها من شوط إلى شوط */
#pragma once
#include "state.h"
namespace Flow {
enum Screen { NONE, HOME, QUICK, OPTIONS, PAUSE, HALF, END }; extern Screen screen;
void demo(); void start(); void quit(); void pause(); void resume(); void nextHalf(); void step(float h); /* مؤقتات */ void whistle();
Ref<g::TK> kitOf(int side); /* قميص الفريقين المختارين في القائمة */
}
