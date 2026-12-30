#include "voice.h"
#include "mixer.h"
#include "sound.h"
#include "../assets/pak.h"
#include "../game/state.h"
#include "../render/render.h"
#include <map>
using namespace g;
namespace Voice {
struct Part { size_t o, n; std::unique_ptr<Mix::Clip> c; bool bad = false; }; static std::map<std::string, std::map<std::string, Part>> banks; static std::map<std::string, Part> *B = nullptr; static std::string lang; static std::map<std::string, int> last; static const int TAG = 7; int said = 0;
static float busy = 0, amb = 9, cry = 6, shT = -99; static int pr_ = 0; static bool far_ = false, hdr = false; static std::string wx; static bool rn(double p) { return Sound::rnd() < p; }
void load() { std::string l = Game::opt->voice.s(); if (l != "ar" && l != "en") { stop(); B = nullptr; lang = ""; return; } if (l == lang) return; stop(); lang = l; auto &b = banks[l]; B = &b; if (!b.empty()) return; File f = pakFile(("voice-" + l + ".bin").c_str()); if (!f.p || f.n < 5) { B = nullptr; return; } uint32_t n; memcpy(&n, f.p, 4); J x = n < f.n ? parseJ((const char *)f.p + 4, n) : J{}; if (x.k == J::Obj_) for (auto &e : x.o) { auto &q = e.second.a; if (q.size() < 2) continue; size_t o = 4 + n + (size_t)q[0].n, k = (size_t)q[1].n; if (o + k <= f.n) { auto &p = b[e.first]; p.o = o; p.n = k; } } }
static std::string pick(const std::string &k) { if (!B) return ""; if (B->count(k)) return k; int n = 0; while (B->count(k + std::to_string(n))) n++; if (!n) return ""; int i = (int)(Sound::rnd() * n); auto it = last.find(k); if (n > 1 && it != last.end() && i == it->second) i = (i + 1) % n; last[k] = i; return k + std::to_string(i); }
/* تُفك الجملة عند أول استعمال ثم تبقى: كلها صغيرة */
static const Mix::Clip *clip(const std::string &k) { auto &p = (*B)[k]; if (!p.c && !p.bad) { File f = pakFile(("voice-" + lang + ".bin").c_str()); p.c = Mix::mp3(f.p + p.o, p.n); p.bad = !p.c; } return p.c.get(); }
void stop() { Mix::stop(TAG); busy = 0; pr_ = 0; Mix::level(Mix::B_SFX, 1, .12f); }
void say(std::vector<std::string> keys, int pr, float delay) {
  if (!B) return; float t = Sound::now(); if (t < busy && pr <= pr_) return; std::vector<const Mix::Clip *> c; for (auto &k : keys) { auto q = pick(k); if (!q.empty()) if (auto x = clip(q)) c.push_back(x); } if (c.empty()) return; stop(); pr_ = pr; float at = delay + .05f; for (auto x : c) { Mix::Play p; p.c = x; p.at = at; p.bus = Mix::B_VOICE; p.tag = TAG; Mix::play(p); at += x->sec() + .02f; } busy = t + at + .25f; said++; Mix::level(Mix::B_SFX, .42f, .12f);
}
static void shout(const char *k, const Ref<Ent> &p) { if (!B) return; auto q = pick(k); if (q.empty()) return; Mix::Play s; s.c = clip(q); s.rate = .94f + std::fmod((float)p->id * 37, 11.f) / 11 * .3f; s.v = .3f; s.hp = 420; s.wet = 1; Mix::play(s); }
bool shotNow() { return Game::time - shT < 4; }
void begin() { stop(); amb = 9; cry = 6; wx = R::rain > 0 ? "rain" : R::lightMode == 1 ? "" : R::lightMode == 2 ? "night" : "day"; if (!tr(m->cfg->solo)) say({tr(m->cfg->shoot) ? "pens" : "start"}, 2, 1.5f); }
void comment(Str ev, const Ref<Ev> &d) {
  const std::string &e = ev.s(); auto nm = [](const Ref<Ent> &p) { return "n:" + p->name.s(); }; auto one = [&](const char *k, int pr, float at = 0) { say({k}, pr, at); };
  if (e == "goal") { auto G = d->e_goal; int mine = 0; for (auto &q : m->goals.v()) mine += q->p == G->p && !tr(q->og); Num df = m->score[G->team] - m->score[1 - G->team]; bool og = tr(G->og); std::vector<std::string> k = og ? std::vector<std::string>{"own"} : std::vector<std::string>{hdr ? "headgoal" : far_ ? "far" : "goal", nm(G->p)}; if (!og && mine == 3) k.push_back("hat"); else if (df == 0) k.push_back("equal"); else if (df == 1) k.push_back("lead"); else if (G->min > 83) k.push_back("late"); return say(k, 9, .25f); }
  if (e == "save") return one("save", 5, .1f); if (e == "punch") return one("punch", 5, .1f); if (e == "spill") return one("spill", 5); if (e == "rush") return one("rush", 5, .2f); if (e == "post") return one("post", 6); if (e == "catch") { if (rn(.35)) one("catch", 2, .3f); return; }
  if (e == "kick") { amb = std::max(amb, 3.f); if (d->kind == Str("shot")) { hdr = false; far_ = std::hypot(52.5 * m->dir[d->p->team] - d->p->x, d->p->z) > 22; shT = Game::time; if (rn(.7)) one("shot", 4); } else if (d->kind == Str("head")) hdr = true; else if (d->p->team == 0 || rn(.6)) { double h = Sound::rnd(); if (d->kind == Str("through") && h < .5) one("through", 3); else if (d->kind == Str("lob") && std::fabs(d->p->z) > 18 && std::fabs(d->p->x) > 28 && h < .6) one("cross", 3); } return; }
  if (e == "dead") { auto i = d->info; if (i && tr(i->offside)) return one("offside", 6, .2f); if (i && tr(i->foul)) { bool pen = d->type == Str("pen"), card = !isU(i->card) && !i->card.s().empty() && i->p; if (!pen && card) return say({i->card == Str("red") ? "red" : "yellow", nm(i->p)}, 7, .3f); return one(pen ? "pen" : "foul", 7, .3f); } if (d->type == Str("corner")) return one("corner", 5, .3f); if (d->type == Str("goalkick") && shotNow()) return one(m->ball->y > 2.4 ? "over" : "wide", 5, .1f); return; }
  if (e == "tackle") { if (rn(.3)) one("tackle", 3); } else if (e == "skill") { if (rn(.5)) one("skill", 3); } else if (e == "sub") say({"sub", nm(d->e_sub->on)}, 4); else if (e == "half") one(m->half == 2 ? "extra" : "half", 8, .4f); else if (e == "second") one("second", 6, .6f); else if (e == "pensNext") one("pens", 8, .5f); else if (e == "penRes") one(d->out == Str("goal") ? "pgoal" : d->out == Str("save") ? "save" : "pmiss", 7, .1f); else if (e == "end") { Num w = m->get_winner(); one(w < 0 ? "draw" : w == 0 ? "win" : "lose", 9, 1.2f); }
}
/* حين يهدأ اللعب: من يحمل الكرة، والطقس، ونداءات الزملاء */
void tick(float h) {
  if (busy > 0 && Sound::now() > busy) { busy = 0; pr_ = 0; Mix::level(Mix::B_SFX, 1, .12f); } if (m->state != Str("play")) return; auto o = m->ball->owner; amb -= h; cry -= h;
  if (cry < 0 && o && o->i) { cry = 5 + Sound::rnd() * 8; Ref<Ent> c; for (auto &p : m->pl.v()) if (p->team == o->team && p != o && !tr(p->off) && p->call > 0) { c = p; break; } if (!c && rn(.4)) for (auto &p : m->pl.v()) if (p->team != o->team && p->ln == Str("df") && !tr(p->off)) { c = p; break; } if (c) shout(c->team == o->team ? "call" : "mark", c); }
  if (amb > 0 || !o) return; amb = 7 + Sound::rnd() * 8; if (!wx.empty()) { say({wx}, 1); wx = ""; return; } bool danger = std::fabs(o->x - 52.5 * m->dir[o->team]) < 24; double r = Sound::rnd(); if (danger && r < .5) say({"chance"}, 2); else if (r < .74) say({"with", "n:" + o->name.s()}, 1); else say({"quiet"}, 1);
}
}
