/* مسجّل اللقطات: يحفظ وضعية كل لاعب والكرة كما رُسمت في آخر ثوانٍ، ليعيدها بأي سرعة ومن أي زاوية */
#pragma once
#include "../mathx.h"
namespace Tape {
void clear(); void man(int i, const double (*R)[9], const double (*P)[3], V3 root, int mood, float look); void push(float h, V3 ball, bool net, int kick, int last); /* يغلق اللقطة */
bool any(); float first(), last(); /* زمن أول لقطة محفوظة وآخرها */
float goalAt(); /* أول لحظة دخلت فيها الكرة الشبكة */ float kickAt(float t, int *who = nullptr, int by = -1); /* آخر ركلة قبلها ومن ركلها */
V3 ball(float t); bool body(float t, int i, V3 &p); /* وسط جسم اللاعب */ void show(float t, float h); /* يرسم اللقطة */
}
