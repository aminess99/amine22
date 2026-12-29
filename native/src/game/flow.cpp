#include "flow.h"
#include "squad.h"
#include "../camera/camera.h"
#include "../controls/controls.h"
#include "../hud/hud.h"
#include "../render/render.h"
#include <functional>
using namespace g;
namespace Game { Ref<Opt> opt; bool playing = false, paused = false; float time = 0; double joy = 0; KitSet kits; Kick kick; bool kickNow() { return kick.on && kick.t > 0 && kick.t < TUNE->cine->kick; } }
using namespace Game;
namespace Flow {
Screen screen = HOME; static std::vector<std::pair<float, std::function<void()>>> todo; static void after(float s, std::function<void()> f) { todo.push_back({s, f}); }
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
/* ---------- الأحداث ---------- */
static void onEvent(Str ev, Ref<Ev> d) {
  const std::string &e = ev.s(); Hud::event(ev, d);
  if (e == "net") R::netHit(d->sd > 0 ? 1 : -1, d->y, d->z, std::min(1.1, d->vel / 22)); else if (e == "goal") joy = d->e_goal->team == 0 ? 1 : .5; else if (e == "penRes") joy = d->out == Str("goal") ? .7 : .2; else if (e == "sub") Squad::dress(false);
  if (!playing) return;
  if (e == "second") kick = {true, 0}; else if (e == "set") { if (!tr(d->e_set->quick)) Lens::snap(); } else if (e == "pen") Lens::snap();
  else if (e == "half") after(.9f, [] { if (m->state == Str("half")) { paused = true; screen = HALF; Ctl::release(); } });
  else if (e == "pensNext") after(2.1f, [] { m->startShootout(); }); else if (e == "end") { joy = m->get_winner() == 0 ? 1 : 0; after(4.5f, [] { paused = true; screen = END; Ctl::release(); }); }
}
static void build(Num a, Num b, const Ref<MatchCfg> &C) {
  auto A = TEAMS[a], B = TEAMS[b]; if (m) { /* المباراة السابقة: سجلاتها تشير إلى بعضها، ففكّها يحرر ذاكرتها */ for (auto &p : m->pl.v()) { p->owner = p->passBy = p->last = p->target = p->assist = p->touchBy = p->mp = p->gave = nullptr; } m->on = nullptr; } auto side = [](const Ref<Nation> &t) { auto q = new Nation(*t); q->refs_ = 0; Ref<Nation> n(q); n->squad = rosterOf(t); return n; }; C->teams = Arr<Ref<Nation>>({side(A), side(B)}); C->on = onEvent; C->lazy = true; m = Match::make(C); kitsFor(A, B, kits); Squad::dress(true); todo.clear(); Hud::reset(); Ctl::release(); R::snapCloth = true; joy = 0; R::lightMode = (int)opt->light; R::ql.high = opt->high > 0; Lens::snap();
}
void demo() { playing = false; paused = false; Num a = std::floor(rand_() * 16), b; do b = std::floor(rand_() * 16); while (b == a); auto C = mk<MatchCfg>(); C->human = -1; C->half = 300; C->diff = 2; C->forms = Arr<Str>({"4-3-3", "4-4-2"}); build(a, b, C); g::mode = "demo"; m->begin(); }
void start() {
  auto ff = FORMS.keys(); auto C = mk<MatchCfg>(); C->human = 0; C->two = false; C->diff = opt->diff; C->half = opt->half; C->forms = Arr<Str>({opt->form, ff[std::floor(rand_() * ff.len())]}); C->assist = opt->assist; C->asw = opt->asw; auto T = mk<TAC0T>(); T->style = opt->style; T->press = T->line = T->mark = 1; T->who = NDict<Str>::make(); C->tac = Arr<Ref<TAC0T>>({T, rival(TEAMS[opt->a], TEAMS[opt->b])}); C->hand = opt->hand; C->injuries = opt->injuries; C->cup = true;
  playing = true; paused = false; build(opt->a, opt->b, C); g::mode = "play"; m->begin(); screen = NONE; kick = {true, 0}; Hud::toast(m->teams[0]->n.s() + " ضد " + m->teams[1]->n.s(), 2.2f);
}
void quit() { demo(); screen = HOME; } void pause() { if (!playing || screen != NONE || m->state == Str("end") || m->state == Str("half")) return; paused = true; screen = PAUSE; Ctl::release(); } void resume() { paused = false; screen = NONE; Ctl::release(); }
void nextHalf() { paused = false; screen = NONE; m->secondHalf(); Lens::snap(); }
void step(float h) {
  if (!paused) for (size_t i = 0; i < todo.size();) { if ((todo[i].first -= h) <= 0) { auto f = todo[i].second; todo.erase(todo.begin() + i); f(); } else i++; }
  Str s = m->state; if (s == Str("goaldone") && !paused) { m->afterGoal(); Lens::snap(); } if (!playing) { if (s == Str("half")) m->secondHalf(); if (s == Str("end") && m->st > 2) demo(); } joy = std::max(0., joy - h * .16);
}
}
