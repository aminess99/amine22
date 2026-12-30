/* قطع الواجهة: أزرار واختيارات وقوائم تُسحب وفقرات وحقول كتابة. كل الشاشات تُبنى منها */
#pragma once
#include "paint.h"
#include "../systems/game.h"
#include <functional>
#include <string>
#include <vector>
namespace Kit {
using namespace Ui; using Act = std::function<void()>; using std::string;
enum : unsigned { RED = 0xc9211d, HOT = 0xe5322d, WINE = 0x8f1226, INK = 0x0b1026, NAVY = 0x141b38, RULE = 0x303a62, TXT = 0xf3f4fa, SUB = 0xaab3d0, GRASS = 0x1f9d55, GOLD = 0xf2c14e, ALT = 0x2c3764 };
/* لوحة شبه شفافة فوق الخلفية. d: الإصبع عليها */ inline Col pane(bool d = false) { return d ? rgba(0x33407a, .95f) : rgba(0x18204a, .8f); }
/* الصور: خلفية الشاشات، والبداية، والتحميل، وأربع مشاهد، والأيقونات (صفوف الورقة: كرة درع كأس مرمى، قمع كتاب ترس لاعبون، انتقال منصة عدسة أعمدة، هدية تقويم كاميرا صافرة) */
enum Art { A_BG, A_HERO, A_LOAD, A_TILES, A_CARDS, A_ICONS, ARTS }; enum Ico { I_BALL, I_CLUB, I_CUP, I_GOAL, I_CONE, I_BOOK, I_GEAR, I_MEN, I_SWAP, I_RANK, I_LENS, I_STAT, I_GIFT, I_DATE, I_CAM, I_WHISTLE };
/* صورة تملأ المستطيل دون مط. fx fy: أي جزء منها يبقى. part: ربع من صورة المشاهد */
void cover(Art a, float x, float y, float w, float h, float fx = .5f, float fy = .5f, Col c = {}, int part = -1); void icon(int i, float cx, float cy, float s, Col c); unsigned artTex(Art a); void backdrop(float dim = .35f);
/* عنوان داخل الصفحة بشريط أحمر مائل. وصفيحة نافذة */
void cap(const string &t, float xr, float y, float size = 22, float max = 0); void sheet(float x, float y, float w, float h);
string S(Num v); string nf(Num v); /* 12,500 */ string li(const string &n); /* لام الجر */ Col hx(Str s, float a = 1);
/* بداية لقطة ونهايتها: h زمنها */
extern bool solid; /* آخر لقطة غطت الشاشة كلها */ void begin(float h); void finish();
bool hit(float x, float y, float w, float h, const string &id, Act f); /* true: الإصبع عليه */
void cta(float x, float y, float w, float h, const string &t, unsigned bg, const string &id, Act f, float size = 0, bool off = false, Num coins = -1); float ctaH();
struct O { string n; bool on; }; /* صفوف اختيار من اليمين إلى اليسار. تعيد الارتفاع */
float segH(float w, const std::vector<O> &o); float seg(float x, float y, float w, const string &title, const std::vector<O> &o, const string &id, std::function<void(int)> f);
template <class T> std::vector<O> pick(const T &v, std::initializer_list<std::pair<const char *, T>> o) { std::vector<O> r; for (auto &e : o) r.push_back({e.first, e.second == v}); return r; }
float para(const string &t, float x, float y, float w, float size, Col c, Font f = BODY, Al al = RIGHT, bool draw = true); /* فقرة تلتف. تعيد الارتفاع */
float margin(); float header(const string &t, Act back, Num coins = -1); /* تعيد y ما تحت العنوان */ void money(float xRight, float yMid, Num n, float size, Col c, float *w = nullptr);
/* منطقة تُسحب: تعيد إزاحة y. scrollEnd: آخر ما رُسم فيها */
float scroll(const string &id, float x, float y, float w, float h); void scrollEnd(float bottom); void scrollTo(const string &id, float v);
/* شبكة تملأ العرض: أعمدة لا يقل عرضها عن min، من اليمين */
struct Grid { float x, y, w, gx, gy; int n, i = 0; float row = 0; Grid(float x, float y, float w, float min, float gx, float gy, int maxCols = 9); void at(float h, float &X, float &Y, float &cw); float cw() const { return (w - gx * (n - 1)) / n; } float bottom() const { return y + row; } };
void bar(float x, float y, float w, float h, float frac, unsigned c, unsigned bg = RULE); /* يمتلئ من اليمين */ void slider(float x, float y, float w, Num v, Num a, Num b, Num step, const string &id, std::function<void(Num)> f);
void shirt(float cx, float y, float size, const Ref<g::TK> &k); void face(const Ref<g::TraitsOf> &p, float x, float y, float size, Col bg); bool init();
/* حقل كتابة: لوحة حروف داخل اللعبة */
void input(float x, float y, float w, float h, string &v, const string &hint, int max, const string &id); bool typing(); void typingEnd();
extern void (*click)(); void msg(const string &s); /* رسالة قصيرة أعلى الشاشة */
void down(int id, float x, float y); void move(int id, float x, float y); void up(int id, float x, float y); void cancel(); bool act(const string &id);
}
