/* التدريب: ثمانية تمارين، لكل منها رسم صغير لنصف الملعب، ثم الجهة والبعد والصعوبة */
#include "../menu.h"
#include "../../game/career.h"
#include "../../game/drills.h"
#include "../../game/flow.h"
using namespace g; using namespace Kit; using Game::opt; using Menu::cell; using Menu::show;
/* نصف ملعب والمرمى في أعلاه. u من اليسار إلى اليمين وv من المرمى إلى الوسط، من 0 إلى 1 */
static void plan(const std::string &id, float x, float y, float w, float h) {
  grad(x, y, w, h, rgba(0x2f7d3a), rgba(0x23612d), 6); Col L = white(.5f); float t = 1.2f; auto P = [&](float u, float v, float &X, float &Y) { X = x + u * w; Y = y + 5 + v * (h - 8); }; auto box = [&](float a, float d) { float X, Y; P(.5f - a, 0, X, Y); line(X, Y, a * 2 * w, d * (h - 8), 0, t, L); }; rect(x + 3, y + 5, w - 6, t, L); box(.3f, .36f); box(.14f, .14f); { float X, Y; P(.5f, 0, X, Y); rect(X - w * .06f, Y - 3, w * .12f, 3, white()); }
  float r = std::max(2.2f, h * .035f); auto dot = [&](float u, float v, Col c) { float X, Y; P(u, v, X, Y); disc(X, Y, r + 1, rgba(0, .45f)); disc(X, Y, r, c); }; Col A = rgba(GOLD), B = rgba(HOT), W_ = white(); auto way = [&](float u0, float v0, float u1, float v1, float bend, Col c) { for (int i = 1; i < 12; i++) { float k = i / 12.f, X, Y; P(u0 + (u1 - u0) * k + bend * 4 * k * (1 - k), v0 + (v1 - v0) * k, X, Y); disc(X, Y, r * .38f, c); } };
  if (id == "freekick") { for (int i = 0; i < 4; i++) dot(.5f + i * .045f, .46f, B); dot(.5f, .03f, B); way(.62f, .72f, .44f, .02f, .16f, W_); dot(.66f, .8f, A); dot(.62f, .72f, W_); }
  else if (id == "corner") { way(.97f, .03f, .5f, .17f, 0, W_); dot(.56f, .22f, A); dot(.42f, .26f, A); dot(.5f, .24f, B); dot(.36f, .2f, B); dot(.5f, .03f, B); dot(.97f, .03f, W_); }
  else if (id == "pen") { dot(.5f, .03f, B); way(.5f, .24f, .45f, .01f, 0, W_); dot(.5f, .24f, W_); dot(.53f, .38f, A); }
  else if (id == "keep") { way(.5f, .24f, .45f, .01f, 0, W_); dot(.46f, .04f, A); dot(.5f, .24f, W_); dot(.53f, .38f, B); }
  else if (id == "duel") { dot(.5f, .06f, B); way(.6f, .62f, .55f, .02f, 0, W_); dot(.6f, .66f, A); dot(.58f, .6f, W_); dot(.5f, .86f, B); dot(.7f, .9f, B); }
  else if (id == "dribble") { way(.5f, .9f, .5f, .3f, .22f, W_); dot(.5f, .66f, B); dot(.44f, .42f, B); dot(.5f, .04f, B); dot(.5f, .92f, A); dot(.53f, .87f, W_); }
  else if (id == "defend") { dot(.5f, .04f, A); dot(.45f, .36f, A); dot(.52f, .58f, A); way(.55f, .85f, .53f, .62f, 0, W_); dot(.56f, .9f, B); dot(.54f, .84f, W_); }
  else { way(.4f, .8f, .55f, .02f, .1f, W_); dot(.38f, .85f, A); dot(.4f, .78f, W_); }
}
static void start(const char *id) { Career::cupGame = false; Career::kind = ""; Flow::Extra x; x.solo = true; x.drill = id; Flow::begin(TEAMS[opt->a], TEAMS[opt->b], x); }
static void train() {
  float y0 = header("التدريب", [] { show("home"); }), mg = margin(), w = W - 2 * mg, y = Kit::scroll("body", mg, y0, w, H - y0), gp = 8; int n = w > 560 ? 4 : 2, rows = 8 / n; float c = (w - gp * (n - 1)) / n, h = clampf((H - y0 - 104 - gp * rows) / rows, 100, 170); y += 4;
  for (int i = 0; i < 8; i++) { auto &D = Drills::LIST[i]; float X = mg + w - c - (i % n) * (c + gp), Y = y + (i / n) * (h + gp), pw = std::min(c * .42f, h * .95f); const char *id = D.id; bool d = hit(X, Y, c, h, std::string("drill_") + id, [id] { start(id); }); rect(X, Y, c, h, pane(d), 8); line(X, Y, c, h, 8, d ? 2 : 1, d ? rgba(GOLD) : white(.16f)); rect(X + c - 26, Y + h - 3, 18, 3, rgba(HOT)); plan(id, X + 8, Y + 8, pw, h - 16); float tw = c - pw - 28, r = X + c - 10; float a = para(D.name, 0, 0, tw, 18, white(), TITLE, RIGHT, false), b = para(D.sub, 0, 0, tw, 12.5f, white(), BODY, RIGHT, false), t = Y + (h - a - b - 4) / 2; para(D.name, r - tw, t, tw, 18, white(), TITLE); para(D.sub, r - tw, t + a + 4, tw, 12.5f, rgba(TXT, .82f)); }
  Grid g(mg, y + rows * (h + gp) + 26, w, 230, 24, 12); cell(g, "الجهة", pick<Num>(opt->tside, {{"متنوعة", 0}, {"يسار", 1}, {"وسط", 2}, {"يمين", 3}}), "tside", [](int i) { opt->tside = i; }); cell(g, "بعد الضربة الحرة", pick<Num>(opt->tfar, {{"متنوع", 0}, {"قريب", 1}, {"متوسط", 2}, {"بعيد", 3}}), "tfar", [](int i) { opt->tfar = i; }); Menu::diffHalf(g, false); Kit::scrollEnd(g.bottom() + 16);
}
static Menu::Reg r1("train", train);
