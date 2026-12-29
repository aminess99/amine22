/* نظام الواجهة: فرشاة. أشكال ونصوص عربية على الشاشة بوحدات CSS (ليست نقاط الشاشة) */
#pragma once
#include "../mathx.h"
#include <string>
#include <string_view>
namespace Ui {
struct Col { float r = 1, g = 1, b = 1, a = 1; };
Col rgba(unsigned hex, float a = 1); inline Col fade(Col c, float k) { c.a *= k; return c; } inline Col white(float a = 1) { return {1, 1, 1, a}; }
enum Font { TITLE, BODY, BOLD, FONTS }; enum Al { LEFT, CENTER, RIGHT };
bool init(std::string &err); void quit();
/* الشاشة بالنقاط، وكم نقطة في كل وحدة. board: رسم على لوحة الملعب بألوان خطية */
void begin(int pw, int ph, float dpr, bool board = false); void end(unsigned target);
extern float SL, SR, W, H;
void rect(float x, float y, float w, float h, Col c, float radius = 0); void grad(float x, float y, float w, float h, Col top, Col bottom, float radius = 0);
/* قص ما يُرسم بعده على مستطيل. وصورة: u0 v0 u1 v1 جزء منها */
void clip(float x, float y, float w, float h); void unclip(); void image(unsigned tex, float x, float y, float w, float h, float u0, float v0, float u1, float v1, Col c = {});
/* متوازي أضلاع مائل k (وحدة) من أسفله إلى أعلاه، بزوايا مستديرة r */
void skew(float x, float y, float w, float h, float k, Col top, Col bottom, float r = 0); void gradX(float x, float y, float w, float h, Col left, Col right);
void line(float x, float y, float w, float h, float radius, float thick, Col c); void shadow(float x, float y, float w, float h, float radius, float blur, Col c);
inline void disc(float x, float y, float r, Col c) { rect(x - r, y - r, r * 2, r * 2, c, r); } inline void circle(float x, float y, float r, float thick, Col c) { line(x - r, y - r, r * 2, r * 2, r, thick, c); }
/* حلقة تمتلئ مع عقارب الساعة من الأعلى */
void dial(float x, float y, float r, float thick, float frac, Col full, Col rest); void tri(float x0, float y0, float x1, float y1, float x2, float y2, Col c);
/* y وسط السطر. max: يصغر الخط إن زاد العرض عليه. shade: ظل داكن حول الحروف */
float textW(std::string_view s, Font f, float size); float text(std::string_view s, float x, float y, Font f, float size, Col c, Al al = CENTER, float max = 0, float shade = 0);
}
