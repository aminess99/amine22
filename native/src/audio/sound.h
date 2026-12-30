/* أصوات الملعب: ماذا يُسمع عند كل حدث. المازج في mixer، والمعلق في voice، وموسيقى القوائم في music */
#pragma once
#include "../systems/game.h"
#include <string>
namespace Sound {
bool init(); /* يقرأ الحزمة ويبدأ فكها على خيط جانبي */ void quit(); /* ينتظر الفك ويسكت السماعة */ bool ready(); void active(bool on);
void tick(float h); /* كل لقطة: الجمهور والهتاف والتعليق والموسيقى */ float now();
void event(Str e, const Ref<g::Ev> &d); /* حدث من المباراة */
void begin(bool scene); /* بداية مباراة. scene: يسبقها تقديم */ void kickoff(); /* صافرة البداية وهدير الافتتاح */
void whistle(int n, bool start = false); void ui(); void settings(); /* بعد تغيير خيارات الصوت */
void cheer(float v, float len); void clap(float v); void miss(float v); void boo(float v); void open();
double rnd(); extern void (*buzz)(int ms);
}
