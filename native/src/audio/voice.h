/* المعلق ونداءات اللاعبين: مقاطع مسجلة بلغتين (voice-ar.bin و voice-en.bin) */
#pragma once
#include "../systems/game.h"
#include <string>
#include <vector>
namespace Voice {
void load(); void stop(); void tick(float h); void comment(Str e, const Ref<g::Ev> &d); void begin();
void say(std::vector<std::string> keys, int pr = 1, float delay = 0); /* الأهم يقاطع الأقل أهمية */ bool shotNow(); extern int said, cuts, hard; extern void (*heard)(const std::string &); /* للفحص */
}
