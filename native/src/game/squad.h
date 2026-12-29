/* الفريقان على الشاشة: من سجلات المباراة ونظام الحركات إلى نظام الرسم */
#pragma once
#include "state.h"
namespace Squad {
bool init(std::string &err); void dress(bool kitsToo); void frame(float h); /* يحسب الوضعيات ويعطيها للرسم */ Ref<g::Ent> ball();
}
