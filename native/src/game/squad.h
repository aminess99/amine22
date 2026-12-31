/* الفريقان على الشاشة: من سجلات المباراة ونظام الحركات إلى نظام الرسم */
#pragma once
#include "state.h"
#include "../mathx.h"
namespace Squad {
void shape(int i, int v); bool init(std::string &err); void dress(bool kitsToo); void frame(float h); /* يحسب الوضعيات ويعطيها للرسم */ Ref<g::Ent> ball();
void draw(int i, const double (*Rm)[9], const double (*P)[3], V3 root, int mood, float look, float h); void cut(); /* لقطة جديدة: لا انتقال من الوضعية السابقة */ /* شخص خارج المباراة (راية، مصور): يحسب وضعيته ويرسمه، ويعيد يده اليمنى واتجاه ساعده */ void extra(int slot, const Ref<g::MmWish2> &v, float scale, float h, V3 &hand, V3 &dir); V3 head(int slot);
void guest(int slot, const Ref<g::Ent> &p); /* لاعب خرج من المباراة يُرسم في هذا المكان. slot سالب: لا أحد */
}
