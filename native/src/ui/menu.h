/* القوائم: كل شاشة دالة في src/ui/screens تسجل نفسها باسمها */
#pragma once
#include "kit.h"
namespace Menu {
struct Reg { Reg(const char *name, void (*draw)()); }; bool init(std::string &err);
void draw(float h); bool open(); void act(const char *id); bool back(); void show(const std::string &v); /* مع صوت وتنظيف */
extern std::string ret; /* الشاشة التي فُتحت منها التشكيلة أو الإعدادات */
float stats(float x, float y, float w, float h); float result(float x, float y, float w, const std::string &title); /* رأس النتيجة، وجدول الإحصاءات */
float tactics(Kit::Grid &g); /* الخطة والأسلوب والضغط والخط والرقابة */ void cell(Kit::Grid &g, const std::string &title, const std::vector<Kit::O> &o, const std::string &id, std::function<void(int)> f); void diffHalf(Kit::Grid &g, bool half); void env(Kit::Grid &g);
}
