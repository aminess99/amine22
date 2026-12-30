/* طاقم خط التماس: حكما الراية يتبعان خط التسلل، والمصورون خلف المرميين. عرض فقط: لا يلمسون المباراة */
#pragma once
#include "state.h"
namespace Crew {
void dress(); void event(const std::string &e, const Ref<g::Ev> &d); void frame(float h);
}
