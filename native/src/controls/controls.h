/* نظام التحكم: لمس الأزرار والعصا إلى أوامر المباراة. الأماكن والأرقام في settings/controls.json */
#pragma once
#include "../game/state.h"
#include "pads.h"
struct J;
namespace Ctl {
void layout(const J &buttons, const J *area);
extern const Set *set; const char *act(int key); bool attackSet();
void pads(); void input(float h); void release();
/* بوحدات الشاشة. down تعيد: هل أخذها زر أو عصا */
bool down(int id, float x, float y); void move(int id, float x, float y); void up(int id, bool cancel);
/* للوحة المفاتيح على الحاسوب وللاختبار */
void stick(float x, float y); void press(int key); void lift(int key); void swipe(int key, char dir);
struct Charge { int key = -1; float v = 0; std::string cmd, kind; }; Charge charging();
void draw(); float padScale(); bool where(int key, float &x, float &y); /* مركز زر ظاهر */ const char *label(const char *n); /* الاسم باللغة المختارة */
/* ترتيب الأزرار: كل زر يُسحب إلى مكانه، ويُحفظ كنسبة من الشاشة */
void edit(bool on); bool editTouch(int act, int id, float x, float y); void editSize(float f);
}
