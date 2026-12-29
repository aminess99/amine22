/* نظام النصوص: وصل الحروف العربية وترتيب الاتجاه، ثم صور الحروف في لوحة واحدة */
#pragma once
#include "paint.h"
#include <vector>
namespace Text {
struct G { int x, y, w, h; float ox, oy; }; /* مكان الحرف في اللوحة، وإزاحته */
struct Item { uint16_t font, id; float x, y; }; struct Line { std::vector<Item> g; float w = 0; };
bool init(std::string &err); void quit(); unsigned tex(); constexpr int AT = 1024;
const Line &shape(std::string_view s, int font); /* بحجم 1000 */
const G *glyph(int font, int id, int px); /* فارغ: امتلأت اللوحة */ void clear(); void metrics(int font, float &asc, float &desc);
}
