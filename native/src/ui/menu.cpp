#include "menu.h"
#include "../controls/controls.h"
#include "../game/career.h"
#include "../game/flow.h"
#include "../render/render.h"
#include "../assets/pak.h"
#include <map>
using namespace g; using namespace Kit; using Game::opt;
namespace Menu {
std::string ret; static std::map<std::string, void (*)()> &all() { static std::map<std::string, void (*)()> r; return r; } Reg::Reg(const char *n, void (*f)()) { all()[n] = f; } bool init(std::string &err) { if (Kit::init()) return true; err = pakErr; return false; }
bool open() { return !Flow::view.empty(); } void show(const std::string &v) { solid = false; typingEnd(); cancel(); if (v != Flow::view) scrollTo("body", 0); Flow::view = v; Ctl::edit(v == "pad"); }
void draw(float h) { begin(h); if (open()) { auto it = all().find(Flow::view); if (it != all().end()) it->second(); } finish(); }
void act(const char *n) { Kit::act(n); }
bool back() {
  using namespace Flow; if (typing()) { typingEnd(); return true; } const std::string &v = view; if (v.empty()) { pause(); return true; } if (v == "pause") { resume(); return true; } if (v == "half" || v == "end" || v == "load") return true; if (v == "home") return false; if (v == "squad") { show(ret); return true; } if (v == "pad" || v == "camset") { show("opts"); return true; }
  for (const char *c : {"roster", "market", "league", "profile", "scout", "friendPick"}) if (v == c) { show("club"); return true; } if (v == "restore") { show(club ? "profile" : "clubNew"); return true; } show(Game::playing ? "pause" : "home"); return true;
}
/* ---------- أجزاء مشتركة ---------- */
void cell(Grid &g, const std::string &t, const std::vector<O> &o, const std::string &id, std::function<void(int)> f) { float X, Y, w; w = g.cw(); g.at(segH(w, o), X, Y, w); seg(X, Y, w, t, o, id, [f](int i) { f(i); Game::saveOpt(); }); }
void diffHalf(Grid &g, bool half) { cell(g, "الصعوبة", pick<Num>(opt->diff, {{"سهل", 0}, {"عادي", 1}, {"صعب", 2}, {"أسطوري", 3}}), "diff", [](int i) { opt->diff = i; }); if (half) cell(g, "مدة المباراة", pick<Num>(opt->half, {{"4 دقائق", 120}, {"6 دقائق", 180}, {"10 دقائق", 300}}), "half", [](int i) { opt->half = i == 0 ? 120 : i == 1 ? 180 : 300; }); }
void env(Grid &g) { cell(g, "وقت المباراة", pick<Num>(opt->light, {{"متنوع", -1}, {"نهار", 0}, {"غروب", 1}, {"ليل", 2}}), "light", [](int i) { opt->light = i - 1; if (!Game::playing && i) R::lightMode = i - 1; });
  cell(g, "الطقس", pick<Str>(opt->wx, {{"متنوع", "auto"}, {"صافٍ", "clear"}, {"مطر", "rain"}}), "wx", [](int i) { const char *K[] = {"auto", "clear", "rain"}; opt->wx = K[i]; if (!Game::playing) R::rain = i == 2; });
  cell(g, "الملعب", pick<Str>(opt->stad, {{"ملعب المضيف", "auto"}, {"الملعب الكبير", "1"}, {"الحي القديم", "2"}, {"ملعب الساحل", "3"}, {"الليلة الزرقاء", "4"}}), "stad", [](int i) { opt->stad = i ? std::to_string(i) : std::string("auto"); if (!Game::playing && i) R::stadium(i); }); }
static void tac(std::function<void(const Ref<TAC0T> &)> f) { if (!Game::playing || !m->tac) return; auto o = mk<TAC0T>(); f(o); m->setTac(0, o); }
float tactics(Grid &g) {
  { auto ks = FORMS.keys(); std::vector<O> o; for (Str k : ks.v()) o.push_back({k.s(), k == opt->form}); cell(g, "خطتك", o, "form", [ks](int i) { opt->form = ks[i]; opt->who = NDict<Str>::make(); if (Game::playing) { m->setForm(0, opt->form); tac([](auto &t) { t->who = NDict<Str>::make(); }); } }); }
  { auto ks = STYLES.keys(); std::vector<O> o; for (Str k : ks.v()) o.push_back({STYLES[k].s(), k == opt->style}); cell(g, "الأسلوب", o, "style", [ks](int i) { opt->style = ks[i]; tac([](auto &t) { t->style = opt->style; }); }); }
  auto L = [&](const char *t, const Arr<Str> &n, Num Game::Opt::*f, Num TAC0T::*q, const char *id) { std::vector<O> o; for (int i = 0; i < n.len(); i++) o.push_back({n[i].s(), (*opt).*f == i}); cell(g, t, o, id, [f, q](int i) { (*opt).*f = i; tac([&](auto &t) { (*t).*q = i; }); }); };
  L("الضغط", PRESS, &Game::Opt::press, &TAC0T::press, "press"); L("خط الدفاع", LINES, &Game::Opt::line, &TAC0T::line, "line"); L("الرقابة", MARKS, &Game::Opt::mark, &TAC0T::mark, "mark"); return g.bottom();
}
float result(float x, float y, float w, const std::string &title) {
  float Y = y; if (!title.empty()) { cap(title, x + w, Y + 20, 27, w); Y += 38; } bool sh = tr(m->cfg->shoot); auto P = m->pens; bool ov = P && tr(P->over); std::string sc = sh && P ? S(P->s[1]) + " - " + S(P->s[0]) : S(m->score[1]) + " - " + S(m->score[0]); float c = x + w / 2; for (int t = 0; t < 2; t++) { float X = t ? x + w * .16f : x + w * .84f; shirt(X, Y - 2, 50, Game::kits.k[t]); text(m->teams[t]->n.s(), X, Y + 56, TITLE, 21, rgba(TXT), CENTER, w * .31f); } text(sc, c, Y + 26, TITLE, 50, white()); if (ov && !sh) text("بركلات الترجيح " + S(P->s[1]) + " - " + S(P->s[0]), c, Y + 56, BODY, 13, rgba(TXT)); Y += 70;
  float b = Y; for (int t = 0; t < 2; t++) { float q = Y; for (auto &g : m->goals.v()) if (g->team == t) { text(g->p->name.s() + (tr(g->og) ? " (في مرماه) " : " ") + S(g->min) + (g->plus > 0 ? "+" + S(g->plus) : ""), t ? x : x + w, q + 9, BODY, 13, rgba(TXT), t ? LEFT : RIGHT, w * .48f); q += 19; } b = std::max(b, q); } return b - y;
}
float stats(float x, float y, float w, float) {
  auto a = m->stats[0], b = m->stats[1]; Num tp = a->poss + b->poss; if (!(tp > 0)) tp = 1; Num pa = std::round(a->poss / tp * 100); auto ac = [](const Ref<g::Stat> &s) { return s->pass > 0 ? std::round(std::min(1., s->ok / s->pass) * 100) : 0.; }; struct Row { const char *n; Num a, b; const char *u; } R_[] = {{"الاستحواذ", pa, 100 - pa, "%"}, {"التسديدات", a->shots, b->shots, ""}, {"على المرمى", a->on, b->on, ""}, {"دقة التمرير", ac(a), ac(b), "%"}, {"التصديات", a->save, b->save, ""}, {"الأخطاء", a->foul, b->foul, ""}, {"الركنيات", a->corner, b->corner, ""}};
  float Y = y; for (auto &r : R_) { text(S(r.a) + r.u, x + w, Y + 9, BOLD, 14, rgba(TXT), RIGHT); text(r.n, x + w / 2, Y + 9, BODY, 14, rgba(TXT)); text(S(r.b) + r.u, x, Y + 9, BOLD, 14, rgba(TXT), LEFT); bar(x, Y + 20, w, 6, r.a + r.b > 0 ? r.a / (r.a + r.b) : .5, HOT, 0x4a5a9a); Y += 31; } return Y - y;
}
}
