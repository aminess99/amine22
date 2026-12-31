#include "flow.h"
#include "career.h"
#include "squad.h"
#include "crew.h"
#include "drills.h"
#include "store.h"
#include "../audio/sound.h"
#include "../camera/camera.h"
#include "../cinema/cinema.h"
#include "../cinema/recorder.h"
#include "../controls/controls.h"
#include "../hud/hud.h"
#include "../render/render.h"
#include "../render/show.h"
#include "../ui/menu.h"
#include <functional>
using namespace g;
namespace Game { Ref<Opt> opt; bool playing = false, paused = false; float time = 0; double joy = 0; KitSet kits; Kick kick; bool kickNow() { return kick.on && kick.t > 0 && kick.t < TUNE->cine->kick; } }
using namespace Game;
namespace Flow {
std::string view = "home"; bool crashed = false; static Ref<Nation> lastA, lastB; static Extra ex; static void mark(bool on) { Store::put("run", on ? "1" : "0"); } /* علامة: مباراة جارية */ static std::vector<std::pair<float, std::function<void()>>> todo; static void after(float s, std::function<void()> f) { todo.push_back({s, f}); }
/* ---------- الأقمصة: الضيف يبدل قميصه إن تشابه اللونان ---------- */
static float cd(Str a, Str b) { V3 d = (R::rgb(a.s()) - R::rgb(b.s())) * 255; return len(d); }
static void kitsFor(const Ref<Nation> &A, const Ref<Nation> &B, KitSet &K) {
  auto a = A->home, b = B->home; if (cd(a->a, b->a) < 150) b = cd(a->a, B->away->a) > cd(a->a, B->home->a) ? B->away : B->home; K.k[0] = a; K.k[1] = b; static std::vector<Ref<TK>> G; if (G.empty()) for (auto &c : {std::pair{"#e07a17", "#a9520a"}, {"#17a398", "#0c6f68"}, {"#7b3fb5", "#4f2380"}, {"#c8d11f", "#8a9110"}}) { auto k = mk<TK>(); k->a = k->sh = k->so = c.first; k->b = c.second; k->pat = "half"; k->num = "#ffffff"; G.push_back(k); }
  auto far = [&](const Ref<TK> &k) { return std::min(cd(a->a, k->a), cd(b->a, k->a)); }; auto q = G; std::stable_sort(q.begin(), q.end(), [&](auto &x, auto &y) { return far(x) > far(y); }); K.gk[0] = q[0]; K.gk[1] = q[1];
}
Ref<TK> kitOf(int s) { static KitSet K; static Num a = -1, b = -1; if (a != opt->a || b != opt->b) { a = opt->a; b = opt->b; kitsFor(TEAMS[a], TEAMS[b], K); } return K.k[s]; }
/* أسلوب الخصم حسب نقاط قوته وقوة فريقك */
static Num ov(const Ref<Nation> &t) { return std::round((t->att + t->mid + t->def) / 3.); }
static Ref<TAC0T> rival(const Ref<Nation> &me, const Ref<Nation> &t) { auto T = mk<TAC0T>(); Num d = ov(t) - ov(me); if (d < -5) { T->style = rand_() < .5 ? "counter" : "deep"; T->press = T->line = T->mark = 0; return T; } std::pair<Num, const char *> o[] = {{t->mid - t->att + 2, "keep"}, {t->att - t->mid + 1, "wings"}, {t->def - t->mid + 1, "counter"}, {t->att - t->def, "high"}, {t->def - t->att, "long"}, {2, "balanced"}}; Num best = -1e9; for (auto &q : o) { Num v = q.first + rand_() * 4; if (v > best) { best = v; T->style = q.second; } } T->press = d > 4 ? 2 : 1; T->line = d > 4 ? 2 : 1; T->mark = std::floor(rand_() * 3); return T; }
/* ملعب المضيف: لكل فريق ملعبه */
static int ground(const Ref<Nation> &t) { std::string o = opt->stad.s(); if (o.size() == 1 && o[0] >= '1' && o[0] <= '4') return o[0] - '0'; uint32_t h = 7; for (unsigned char c : isU(t->id) || t->id.s().empty() ? t->n.s() : t->id.s()) h = h * 31 + c; return h % 4 + 1; }
static bool wetDay() { return opt->wx == Str("rain") || (opt->wx == Str("auto") && rand_() < .22); }
/* ---------- الأحداث ---------- */
static void onEvent(Str ev, Ref<Ev> d) {
  const std::string &e = ev.s(); Hud::event(ev, d); Crew::event(e, d);
  if (e == "net") R::netHit(d->sd > 0 ? 1 : -1, d->y, d->z, std::min(1.1, d->vel / 22)); else if (e == "goal") { auto q = d->e_goal; joy = q->team == 0 ? 1 : .5; auto &K = kits.k[(int)q->team]; R::celebrate((int)m->dir[(int)q->team], K->a.s(), K->b.s(), q->team == 0 || !playing); } else if (e == "penRes") joy = d->out == Str("goal") ? .7 : .2; else if (e == "sub") { Squad::dress(false); if (playing) Cinema::sub(d->e_sub); }
  if (!playing) return; Sound::event(ev, d);
  if (e == "cut" && playing && !Cinema::on()) Lens::cover(); if (e == "second") kick = {true, 0}; else if (e == "set") { if (!tr(d->e_set->quick)) Lens::snap(); } else if (e == "pen" || e == "drill") Lens::snap();
  else if (e == "half") after(.9f, [] { if (m->state == Str("half")) { paused = true; Menu::show("half"); Ctl::release(); } });
  else if (e == "pensNext") after(2.1f, [] { m->startShootout(); }); else if (e == "end") { joy = m->get_winner() == 0 ? 1 : 0; after(1.5f, [] { Ctl::release(); Cinema::ending([] { paused = true; Career::done(false); mark(false); Menu::show("end"); Ctl::release(); }); }); }
}
static bool seen = false; /* هذا الهدف أُعيد أو تُعدّ إعادته */
static void build(const Ref<Nation> &A, const Ref<Nation> &B, const Ref<MatchCfg> &C) {
  if (m) { /* المباراة السابقة: سجلاتها تشير إلى بعضها، ففكّها يحرر ذاكرتها */ for (auto &p : m->pl.v()) { p->owner = p->passBy = p->last = p->target = p->assist = p->touchBy = p->mp = p->gave = nullptr; } m->on = nullptr; } auto side = [](const Ref<Nation> &t) { auto q = new Nation(*t); q->refs_ = 0; Ref<Nation> n(q); n->squad = rosterOf(t); return n; }; C->teams = Arr<Ref<Nation>>({side(A), side(B)}); C->on = onEvent; C->lazy = true; R::rain = playing && wetDay() ? 1 : 0; C->wet = R::rain > 0; m = Match::make(C); kitsFor(A, B, kits); R::stadium(ground(A)); R::fans(kits.k[0]->a.s(), kits.k[0]->b.s(), kits.k[1]->a.s(), kits.k[1]->b.s()); Squad::dress(true); todo.clear(); Cinema::reset(); seen = false; Hud::reset(); Ctl::release(); R::snapCloth = true; joy = 0; R::lightMode = !playing ? 1 : opt->light >= 0 ? (int)opt->light : (int)(rand_() * 3); R::quality(opt->high); Lens::snap();
}
void demo() { playing = false; paused = false; Num a = std::floor(rand_() * 16), b; do b = std::floor(rand_() * 16); while (b == a); auto C = mk<MatchCfg>(); C->human = -1; C->half = 300; C->diff = 2; C->forms = Arr<Str>({"4-3-3", "4-4-2"}); build(TEAMS[a], TEAMS[b], C); g::mode = "demo"; m->begin(); }
void begin(const Ref<Nation> &A, const Ref<Nation> &B, Extra x) {
  auto ff = FORMS.keys(); auto C = mk<MatchCfg>(); C->human = 0; C->two = false; C->solo = x.solo; if (!x.drill.empty()) { C->drill = x.drill; C->side = opt->tside; C->far = opt->tfar; } C->shoot = x.shoot; C->cup = x.cup; C->diff = opt->diff; C->half = opt->half; C->forms = Arr<Str>({opt->form, ff[std::floor(rand_() * ff.len())]}); C->assist = opt->assist; C->asw = opt->asw; auto T = mk<TAC0T>(); T->style = opt->style; T->press = opt->press; T->line = opt->line; T->mark = opt->mark; T->who = opt->who; C->tac = Arr<Ref<TAC0T>>({T, rival(A, B)}); C->hand = opt->hand; C->injuries = opt->injuries; if (!x.drill.empty()) { C->injuries = false; C->adv = false; }
  lastA = A; lastB = B; ex = x; Career::award = nullptr; playing = true; paused = false; R::calm(); build(A, B, C); g::mode = "play"; bool big = !x.solo && !x.shoot; Sound::begin(big && tr(opt->intro)); m->begin(); Menu::show(""); mark(true); kick = {big && !tr(opt->intro), 0}; if (big && tr(opt->intro)) Cinema::intro([] { kick = {true, 0}; Sound::kickoff(); }); Hud::toast(x.solo ? Drills::find(x.drill)->hint : x.shoot ? "ركلات الترجيح" : m->teams[0]->n.s() + " ضد " + m->teams[1]->n.s(), 2.2f);
}
void again() { auto A = lastA, B = lastB; begin(A, B, ex); } void menu() { mark(false); crashed = false; demo(); Menu::show("home"); }
void quit() { using namespace Career; bool cup = cupGame; std::string k = kind; if (k == "league") done(true); kind = ""; if (cup) cupResult(0, 3); cupGame = false; menu(); if (cup) Menu::show("cup"); else if (!k.empty()) Menu::show("club"); }
void next() { using namespace Career; bool cup = cupGame; if (cup) { bool w = m->get_winner() == 0, P = !!m->pens; cupResult(m->score[0] + (P && w ? 1 : 0), m->score[1] + (P && !w ? 1 : 0)); } kind = ""; cupGame = false; menu(); Menu::show(cup ? "cup" : "club"); }
void pause() { if (Cinema::on()) { Cinema::skip(); return; } if (!playing || !view.empty() || m->state == Str("end") || m->state == Str("half")) return; paused = true; Menu::show("pause"); Ctl::release(); } void resume() { paused = false; mark(true); Menu::show(""); Ctl::release(); }
void nextHalf() { paused = false; mark(true); Menu::show(""); m->secondHalf(); Lens::snap(); }
void hide() { Ctl::release(); if (Cinema::on() && playing && view.empty()) { paused = true; Menu::show("pause"); } else pause(); mark(false); Career::sync(); } void load() { crashed = Store::get("run") == "1"; if (crashed) { opt->high = 0; mark(false); } Career::load(); demo(); }
void step(float h) {
  Career::sync();
  if (!paused) for (size_t i = 0; i < todo.size();) { if ((todo[i].first -= h) <= 0) { auto f = todo[i].second; todo.erase(todo.begin() + i); f(); } else i++; }
  Str s = m->state; auto after = [] { if (m->state == Str("goaldone")) m->afterGoal(); Lens::snap(); Tape::clear(); seen = false; R::calm(); }; if (s == Str("goaldone") && !paused && !seen) { if (playing && !tr(m->cfg->solo) && !tr(m->cfg->shoot)) { seen = true; Cinema::replay(after); } else after(); } if (!playing) { if (s == Str("half")) m->secondHalf(); if (s == Str("end") && m->st > 2) demo(); } joy = std::max(0., joy - h * .16);
}
}
