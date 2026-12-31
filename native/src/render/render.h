/* نظام الرسم: واجهته. يعطيه التطبيق اللاعبين والكرة والكاميرا والعلامات، فيرسم اللقطة */
#pragma once
#include "../mathx.h"
#include <string>
#include <vector>
namespace R {
constexpr int NP = 33, TEAM = 23; /* 22 لاعباً وحكم، ثم حكما الراية والمصورون */
struct Stat { float gpu = 0; int tris = 0, draws = 0, players = 0; }; inline Stat st;
/* level: 0 خفيفة، 1 متوسطة، 2 عالية. high: أي شيء فوق الخفيفة. res: تصغير تلقائي عندما يبطؤ الهاتف */
struct Quality { int high = 1, lod = 130, level = 2; float res = 1; }; inline Quality ql; void quality(int opt); void adapt(double dt, int fps); /* دقة الصورة تنزل درجة إذا بقي الهاتف أبطأ من المطلوب ثلاث ثوان، بحد أقصى درجتان، وتعود مع المباراة التالية */ /* قيمة الإعداد: 0 خفيفة، 2 متوسطة، 1 عالية */
/* شكل الصورة لكل وقت، من settings/graphics.json */
struct Grade { float grass = 1, grassSat = 1, haze = 0, beam = 0, lampShadow = 0, contrast = 0, sat = 1, gain[3] = {1, 1, 1}, lift[3] = {0, 0, 0}, bloom = .13f, vignette = .2f, sharp = .22f; }; inline Grade grades[3]; inline float puddle = .3f, wetShine = .5f, blurAmt = .5f;
inline bool cineBlur = false; /* مشهد أو إعادة: يُسمح بتمويه حركة الكاميرا */
bool init(std::string &err); void stadium(int id); /* 1..4 */ void fans(const std::string &a, const std::string &a2, const std::string &b, const std::string &b2); void size(int w, int h); void frame(float dt, unsigned target); void quit();
/* الكاميرا: موضع ومحاور (يمين، أعلى، خلف) وزاوية بالدرجات */
struct View { V3 p{0, 15, 36}, x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1}; float fov = 31; }; inline View cam;
/* نقطة من الملعب إلى الشاشة (0..1)؛ وتعيد هل هي أمام العدسة */
bool project(V3 w, float &x, float &y); inline V3 focusAt{0, 0, 0}; inline float shadowX = 34, shadowY = 27; inline bool faces = false;
/* الضوء: 0 نهار، 1 غروب، 2 ليل. joy: فرحة المدرج */
inline int lightMode = 1; inline float rain = 0; /* 0 جاف، 1 مطر */ inline float joy = 0; inline float lensGap = 0; /* في اللقطات القريبة: من التصق بالعدسة لا يُرسم */
/* اللاعبون: أوصاف اللاعب (الرأس والرقم والألوان)، ثم وضعيته كل لقطة */
struct Look { int head = 0, kit = 0, num = 0; bool gk = false; float skin[3], id[3], tone = 1, boot[3], shirt[3], build = 0, scale = 1; };
int heads(); const float *headSkin(int h); void dress(int i, const Look &l); void hide(int i);
/* عظام اللاعب: 21 دوراناً (صفوفاً) و21 موضعاً، ثم مكانه على الأرض. mood التعبير، look التفات الرأس */
void pose(int i, const double (*Rm)[9], const double (*P)[3], const M3 *bR, const V3 *bP, V3 root, int mood, float lookDeg, float dt); extern bool snapCloth;
/* الكرة */
inline V3 ball{0, .11f, 0}; void spinBall(V3 axis, float ang); const M3 &ballTurn(); void ballTurn(const M3 &m); void netHit(int side, float y, float z, float amount);
/* الشبكة تتبع الكرة وهي داخلها: تتمدد حيث تضغط الكرة، ثم تعود متذبذبة */
void netBall(V3 b, bool in, float dt);
/* الأقمصة: ستة صفوف بألوانها */
struct Kit { std::string a, b, pat, sh, so, num; }; constexpr int KITS = 6; void paintKits(const Kit k[KITS]); V3 rgb(const std::string &hex); V3 lin(const std::string &hex);
/* العلامات فوق العشب وفوق اللاعبين: مثلثات بألوان. top: لا يحجبها شيء */
struct Mark { float p[3], c[4]; }; void clearMarks(); void markTri(bool top, V3 a, V3 b, V3 c, V3 col, float al); void markRing(bool top, V3 at, V3 u, V3 v, float r0, float r1, V3 col, float al, int seg = 40);
/* لوحة النتيجة في الملعب: صورة يرسمها نظام الواجهة */
unsigned screenFbo(); constexpr int SCRW = 512, SCRH = 224;
}
