/* الفريقان على الشاشة: من سجلات المباراة ونظام الحركات إلى نظام الرسم */
#pragma once
#include "state.h"
#include "../mathx.h"
namespace Squad {
bool init(std::string &err); void dress(bool kitsToo); void frame(float h); /* يحسب الوضعيات ويعطيها للرسم */ Ref<g::Ent> ball();
void draw(int i, const double (*Rm)[9], const double (*P)[3], V3 root, int mood, float look, float h); void cut(); /* لقطة جديدة: لا انتقال من الوضعية السابقة */ void guest(int slot, const Ref<g::Ent> &p); /* لاعب خرج من المباراة يُرسم في هذا المكان. slot سالب: لا أحد */
}
