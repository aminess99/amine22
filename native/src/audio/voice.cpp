#include "voice.h"
#include "mixer.h"
#include "sound.h"
#include "../assets/pak.h"
#include "../cinema/cinema.h"
#include "../game/state.h"
#include "../render/render.h"
#include <map>
using namespace g;
namespace Voice {
struct Part { size_t o, n; std::unique_ptr<Mix::Clip> c; bool bad = false; }; static std::map<std::string, std::map<std::string, Part>> banks; static std::map<std::string, Part> *B = nullptr; static std::string lang; static std::map<std::string, unsigned> last; static const int TAG = 7; int said = 0; void (*heard)(const std::string &) = nullptr;
/* الجملة التي تُقال الآن: مقاطعها ومتى بدأ كل منها. وجملة أهم تنتظر نهاية الكلمة ثم تدخل */ struct Line { std::vector<std::pair<const Mix::Clip *, float>> c; }; static Line cur; static struct { bool on = false; std::vector<const Mix::Clip *> c; int pr = 0; float at = 0, gap = 0; } next_; int cuts = 0, hard = 0;
static float busy = 0, amb = 9, cry = 6, shT = -99; static int pr_ = 0; static bool far_ = false, hdr = false; static std::string wx; static bool trail[2], recap = false; static int poT = -1; static float poX = 0, poAt = 0; static bool rn(double p) { return Sound::rnd() < p; }
void load() { std::string l = Game::opt->voice.s(); if (l != "ar" && l != "en") { stop(); B = nullptr; lang = ""; return; } if (l == lang) return; stop(); lang = l; auto &b = banks[l]; B = &b; if (!b.empty()) return; File f = pakFile(("voice-" + l + ".bin").c_str()); if (!f.p || f.n < 5) { B = nullptr; return; } uint32_t n; memcpy(&n, f.p, 4); J x = n < f.n ? parseJ((const char *)f.p + 4, n) : J{}; if (x.k == J::Obj_) for (auto &e : x.o) { auto &q = e.second.a; if (q.size() < 2) continue; size_t o = 4 + n + (size_t)q[0].n, k = (size_t)q[1].n; if (o + k <= f.n) { auto &p = b[e.first]; p.o = o; p.n = k; } } }
/* "أ|ب": إن غاب أ من هذه اللغة فالبديل ب. ولا تتكرر صيغة قبل أن تُقال أخواتها */
static std::string pick(const std::string &q) {
  if (!B) return ""; for (size_t a = 0; a <= q.size();) { size_t e = std::min(q.find('|', a), q.size()); std::string k = q.substr(a, e - a); a = e + 1; if (B->count(k)) return k; int n = 0; while (B->count(k + std::to_string(n))) n++; if (!n) continue; unsigned &u = last[k], all = (1u << n) - 1; if ((u & all) == all) u = n > 1 ? 1u << (u >> 24) : 0; int i = (int)(Sound::rnd() * n); while (u >> i & 1) i = (i + 1) % n; u = (u & 0xffffffu) | 1u << i | (unsigned)i << 24; return k + std::to_string(i); } return "";
}
static bool has(const std::string &k) { return B && (B->count(k) || B->count(k + "0")); }
/* تُفك الجملة عند أول استعمال ثم تبقى: كلها صغيرة */
static const Mix::Clip *clip(const std::string &k) { auto &p = (*B)[k]; if (!p.c && !p.bad) { File f = pakFile(("voice-" + lang + ".bin").c_str()); p.c = Mix::mp3(f.p + p.o, p.n); p.bad = !p.c; } return p.c.get(); }
/* متى تنتهي الكلمة الجارية؟ أول لحظة هادئة في التسجيل خلال W ثانية. ولو لم توجد فأهدأ لحظة */
static float wordEnd(float t, float W) {
  for (auto &[c, t0] : cur.c) {
    float u = t - t0; if (u < 0) { if (&c == &cur.c[0].first) return 0; return 0; } if (u >= c->sec()) continue; int w = (int)(c->rate * .02f), ch = c->ch, F = c->frames(), a = (int)(u * c->rate); auto rms = [&](int i) { double s = 0; int n = 0; for (int j = i; j < i + w && j < F; j += 2, n++) { double v = c->d[(size_t)j * ch]; s += v * v; } return n ? std::sqrt(s / n) : 0; };
    double top = 0; for (int i = 0; i < F; i += w * 2) top = std::max(top, rms(i)); double lo = 1e9; float best = 0; for (int i = a; i < F && (i - a) / c->rate < W; i += w) { double r = rms(i); if (r < top * .1) return (i - a) / c->rate + .01f; if (r < lo) { lo = r; best = (i - a) / c->rate; } } if (F / c->rate - u < W) return F / c->rate - u; hard++; return best;
  } return 0;
}
void stop() { Mix::stop(TAG); busy = 0; pr_ = 0; next_.on = false; cur.c.clear(); Mix::level(Mix::B_SFX, 1, .12f); }
static void start(const std::vector<const Mix::Clip *> &c, int pr, float at) { stop(); pr_ = pr; float t = Sound::now(); for (auto x : c) { Mix::Play p; p.c = x; p.at = at; p.bus = Mix::B_VOICE; p.tag = TAG; Mix::play(p); cur.c.push_back({x, t + at}); at += x->sec() + .02f; } busy = t + at + .25f; Mix::level(Mix::B_SFX, .42f, .12f); }
void say(std::vector<std::string> keys, int pr, float delay) {
  if (!B) return; float t = Sound::now(); if (t < busy && pr <= pr_) return; std::vector<const Mix::Clip *> c; for (auto &k : keys) { auto q = pick(k); if (!q.empty()) if (auto x = clip(q)) c.push_back(x); } if (c.empty()) return; if (t < busy && !cur.c.empty()) { /* يكمل كلمته أولاً، ثم الجملة الأهم */ float e = wordEnd(t, pr >= 9 ? .4f : .7f); cuts++; next_.on = true; next_.c = c; next_.pr = pr; next_.at = t + e; next_.gap = std::max(.04f, delay - e); pr_ = pr; busy = std::max(busy, t + e + .1f); } else start(c, pr, delay + .05f); said++; if (heard) { std::string q; for (auto &k : keys) q += k + " "; heard(q); }
}
static void shout(const char *k, const Ref<Ent> &p) { if (!B) return; auto q = pick(k); if (q.empty()) return; Mix::Play s; s.c = clip(q); s.rate = .94f + std::fmod((float)p->id * 37, 11.f) / 11 * .3f; s.v = .3f; s.hp = 420; s.wet = 1; Mix::play(s); }
bool shotNow() { return Game::time - shT < 4; }
void begin() { stop(); amb = 7; cry = 6; trail[0] = trail[1] = recap = false; poT = -1; wx = R::rain > 0 ? "rain" : R::lightMode == 1 ? "" : R::lightMode == 2 ? "night" : "day"; if (!tr(m->cfg->solo)) say({tr(m->cfg->shoot) ? "pens" : "start"}, 2, 1.5f); }
void comment(Str ev, const Ref<Ev> &d) {
  const std::string &e = ev.s(); auto nm = [](const Ref<Ent> &p) { return "n:" + p->name.s(); }; auto one = [&](const char *k, int pr, float at = 0) { say({k}, pr, at); };
  if (e == "goal") {
    auto G = d->e_goal; int mine = 0; for (auto &q : m->goals.v()) mine += q->p == G->p && !tr(q->og); bool og = tr(G->og); double df = m->score[G->team] - m->score[1 - G->team], sum = m->score[0] + m->score[1]; std::vector<std::string> k;
    if (og) k = {"own"}; else if (has("g:" + G->p->name.s())) k = {"g:" + G->p->name.s()}; else k = {"goal", nm(G->p)}; if (!og && hdr) k.push_back("headgoal"); else if (!og && far_) k.push_back("far");
    k.push_back(!og && mine == 3 ? "hat" : G->min > 83 && df >= 0 && df < 2 ? "late" : df == 0 ? "equal" : sum == 1 ? "opener|lead" : df == 1 ? trail[(int)G->team] ? "comeback|lead" : "lead" : df < 0 ? "back" : !og && mine == 2 ? "brace" : df >= 4 ? "rout" : "more"); if (df > 0) trail[1 - (int)G->team] = true; recap = !og; return say(k, 9, .2f);
  }
  if (e == "save") return one("save", 5, .1f); if (e == "punch") return one("punch", 5, .1f); if (e == "spill") return one("spill", 5); if (e == "rush") return one("rush", 5, .2f); if (e == "post") return one("post", 6); if (e == "catch") { if (rn(.35)) one("catch", 2, .3f); return; }
  if (e == "kick") { amb = std::max(amb, 3.f); if (d->kind == Str("shot")) { hdr = false; far_ = std::hypot(52.5 * m->dir[d->p->team] - d->p->x, d->p->z) > 22; shT = Game::time; if (rn(.75)) { std::string k = "s:" + d->p->name.s(); say({has(k) && rn(.6) ? k : "shot"}, 4); } } else if (d->kind == Str("head")) hdr = true; else if (d->p->team == 0 || rn(.6)) { double h = Sound::rnd(); if (d->kind == Str("through") && h < .5) one("through", 3); else if (d->kind == Str("lob") && std::fabs(d->p->z) > 18 && std::fabs(d->p->x) > 28 && h < .6) one("cross", 3); } return; }
  if (e == "dead") { auto i = d->info; if (i && tr(i->offside)) return one("offside", 6, .2f); if (i && tr(i->foul)) { bool pen = d->type == Str("pen"), card = !isU(i->card) && !i->card.s().empty() && i->p; if (!pen && card) return say({i->card == Str("red") ? "red" : "yellow", nm(i->p)}, 7, .3f); return one(pen ? "pen" : "foul", 7, .3f); } if (d->type == Str("corner")) return one("corner", 5, .3f); if (d->type == Str("goalkick") && shotNow()) return one(m->ball->y > 2.4 ? "over" : "wide", 5, .1f); return; }
  if (e == "added") one("added", 3, .4f); else if (e == "tackle") { if (rn(.4)) one("tackle", 3); } else if (e == "skill") { if (rn(.5)) one("skill", 3); } else if (e == "sub") say({"sub", nm(d->e_sub->on)}, 4); else if (e == "half") one(m->half == 2 ? "extra" : "half", 8, .4f); else if (e == "second") one("second", 6, .6f); else if (e == "pensNext") one("pens", 8, .5f); else if (e == "penRes") one(d->out == Str("goal") ? "pgoal" : d->out == Str("save") ? "save" : "pmiss", 7, .1f); else if (e == "end") { Num w = m->get_winner(); one(w < 0 ? "draw" : w == 0 ? "win" : "lose", 9, 1.2f); }
}
/* حين يهدأ اللعب: من يحمل الكرة، والطقس، ونداءات الزملاء */
void tick(float h) {
  if (next_.on && Sound::now() >= next_.at) { auto c = next_.c; start(c, next_.pr, next_.gap); }
  if (busy > 0 && Sound::now() > busy) { busy = 0; pr_ = 0; Mix::level(Mix::B_SFX, 1, .12f); } if (recap && Cinema::now() == Cinema::REPLAY && !busy) { recap = false; say({"replay"}, 3, .5f); } if (m->state != Str("play")) return; recap = false; auto o = m->ball->owner; amb -= h; cry -= h;
  if (cry < 0 && o && o->i) { cry = 5 + Sound::rnd() * 8; Ref<Ent> c; for (auto &p : m->pl.v()) if (p->team == o->team && p != o && !tr(p->off) && p->call > 0) { c = p; break; } if (!c && rn(.4)) for (auto &p : m->pl.v()) if (p->team != o->team && p->ln == Str("df") && !tr(p->off)) { c = p; break; } if (c) shout(c->team == o->team ? "call" : "mark", c); }
  if (!o) return; float x = o->x * m->dir[o->team]; if (o->team != poT) { poT = (int)o->team; poX = x; poAt = Game::time; } else if (poX > -90 && Game::time - poAt < 5.5f && x - poX > 26 && x > 8) { poX = -99; if (rn(.7)) { amb = 4; say({"counter"}, 2); return; } }
  /* هجمة قريبة من المرمى: لا طقس ولا كلام عام، بل ما يجري في الملعب */ bool hot = x > 14 || shotNow() || m->excite > .45; if (amb > 0) return; amb = 4.5f + Sound::rnd() * 5.5; if (!wx.empty() && !hot && x < 5) { say({wx}, 1); wx = ""; return; } const std::string &n = o->name.s(); double r = Sound::rnd(), df = m->score[0] - m->score[1], t = m->get_min(); bool named = has("a:" + n);
  if (x > 26 && r < .62) { if (named && r < .34 && o->sp > 3.5) say({"r:" + n}, 2); else say({"chance"}, 2); return; } if (r < .66) { if (named) say({(rn(.5) ? "a:" : "b:") + n}, 1); else say({"with", "n:" + n}, 1); return; }
  if (hot) { amb = 1.5f; return; } say({t > 84 && std::fabs(df) < 2 && rn(.6) ? "endgame|quiet" : t > 65 && df != 0 && rn(.4) ? "losing|quiet" : t > 25 && m->score[0] + m->score[1] == 0 && rn(.35) ? "tight|quiet" : "quiet"}, 1);
}
}
