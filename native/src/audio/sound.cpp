#include "sound.h"
#include "mixer.h"
#include "music.h"
#include "voice.h"
#include "../assets/pak.h"
#include "../cinema/cinema.h"
#include "../game/state.h"
#include "../render/render.h"
#include <atomic>
#include <map>
#include <thread>
using namespace g; using Mix::Play; using Wave = Mix::Clip;
namespace Sound {
void (*buzz)(int) = nullptr; static uint32_t sd = 20260101; double rnd() { sd = sd * 1664525 + 1013904223; return sd / 4294967296.; }
static std::map<std::string, std::unique_ptr<Wave>> S; static std::unique_ptr<Wave> song; static std::atomic<bool> done{false}; static std::thread &job = *new std::thread; static bool started = false, film = false; static float T = 0, chT = 0; static int chN = 0; static std::map<std::string, int> last; float now() { return T; }
static struct { float master = .72f, sfx = 1, voice = 1.6f, music = .5f, duck = .42f, calm = 1.6f, hot = 1.4f, verb = .5f, ch0 = 22, ch1 = 48; } K;
/* ---------- أصوات مولّدة: قفاز، نقرة، تدخل، مطر ---------- */
struct Gen { std::vector<float> d; int sr = 32000; Gen(float sec) : d((size_t)(sec * 32000)) {} void tone(float f, float f2, float len, float v, bool tri = false) { double p = 0; for (int i = 0; i < (int)(len * sr) && i < (int)d.size(); i++) { float q = i / (len * sr); p += f * std::pow(f2 / f, q) / sr; float x = tri ? 4 * std::fabs((float)(p - std::floor(p)) - .5f) - 1 : (float)std::sin(6.2831853 * p); d[i] += x * v * std::pow(.001f / v, q); } }
  void thud(float f, float len, float v) { float a = 1 - std::exp(-6.2832f * f / sr), y = 0, z = 0; for (int i = 0; i < (int)(len * sr) && i < (int)d.size(); i++) { y += ((float)rnd() * 3.2f - 1.6f - y) * a; z += (y - z) * a; d[i] += z * v * std::pow(.001f / v, i / (len * sr)); } }
  std::unique_ptr<Wave> clip() { auto c = std::make_unique<Wave>(); c->rate = (float)sr; for (float x : d) c->d.push_back((int16_t)(clampf(x, -1, 1) * 32000)); c->b = c->frames(); return c; } };
static std::unique_ptr<Wave> rain() { auto c = std::make_unique<Wave>(); c->ch = 2; c->rate = 32000; int n = 32000 * 4, f = 4000; std::vector<float> d[2]; for (auto &q : d) { q.resize(n + f); float lo = 0, br = 0, b2 = 0; for (float &x : q) { float w = (float)rnd() * 2 - 1; lo += (w - lo) * .4f; br += (w - br) * .16f; b2 += (br - b2) * .02f; x = (w - lo) * .5f + (br - b2) * 1.1f; if (rnd() < .0009) x += (float)rnd() * .8f; } for (int i = 0; i < f; i++) { float k = i / (float)f; q[i] = q[i] * k + q[n + i] * (1 - k); } } for (int i = 0; i < n; i++) for (auto &q : d) c->d.push_back((int16_t)(clampf(q[i], -1, 1) * 30000)); c->b = c->frames(); return c; }
bool init() {
  if (started) return true; started = true; J j = Game::read("sound.json"); auto G = [&](const char *k, float &v) { if (const J *q = j.get(k)) if (q->k == J::Num_) v = (float)q->n; }; G("master", K.master); G("sfx", K.sfx); G("voice", K.voice); G("music", K.music); G("duck", K.duck); G("crowdCalm", K.calm); G("crowdHot", K.hot); G("reverb", K.verb); if (const J *q = j.get("chantEvery")) { Arr<Num> a; readJ(a, *q); if (a.len() == 2) { K.ch0 = a[0]; K.ch1 = a[1]; } }
  { Gen g(.08f); g.tone(210, 90, .07f, .3f); g.thud(1500, .07f, .4f); S["glove"] = g.clip(); } { Gen g(.07f); g.tone(520, 760, .06f, .5f, true); S["ui"] = g.clip(); } { Gen g(.11f); g.tone(110, 50, .1f, .9f); g.thud(420, .05f, .3f); S["tackle"] = g.clip(); } { Gen g(.1f); g.tone(76, 42, .09f, .9f); g.thud(300, .05f, .2f); S["bump"] = g.clip(); } /* طبقات تحت التسجيل: ثقل القدم على الكرة، ورأس، ولمسة استلام */ for (int i = 1; i <= 4; i++) { Gen g(.13f); float f = 74 + 17.f * i; g.tone(f * 1.5f, f * .6f, .11f, .8f); g.thud(260 + 90.f * i, .05f, .35f); S["body" + std::to_string(i)] = g.clip(); } for (int i = 1; i <= 3; i++) { Gen g(.09f); g.tone(230 + 26.f * i, 120, .06f, .6f); g.thud(900 + 160.f * i, .05f, .4f); S["nod" + std::to_string(i)] = g.clip(); } for (int i = 1; i <= 3; i++) { Gen g(.07f); g.tone(150 + 24.f * i, 90, .05f, .45f); g.thud(700 + 130.f * i, .045f, .5f); S["tap" + std::to_string(i)] = g.clip(); } S["rain"] = rain();
  File f = pakFile("sfx.bin"); struct It { std::string k; const uint8_t *p; size_t n; float a, b; }; std::vector<It> L; if (f.p && f.n > 4) { uint32_t n; memcpy(&n, f.p, 4); J x = n < f.n ? parseJ((const char *)f.p + 4, n) : J{}; if (x.k == J::Obj_) for (auto &e : x.o) { auto &q = e.second.a; if (q.size() < 2) continue; size_t o = 4 + n + (size_t)q[0].n, l = (size_t)q[1].n; if (o + l <= f.n) { S[e.first]; L.push_back({e.first, f.p + o, l, q.size() > 3 ? (float)q[2].n : 0, q.size() > 3 ? (float)q[3].n : 0}); } } }
  job = std::thread([L] { for (auto &e : L) { auto c = Mix::mp3(e.p, e.n); if (c && e.b > 0) { c->a = (int)(e.a * c->rate); c->b = std::min(c->frames(), (int)(e.b * c->rate)); } S.find(e.k)->second = std::move(c); } song = Music::render(); done = true; });
#ifdef SEEDED
  job.join();
#endif
  Voice::load(); settings(); return true;
}
void quit() { if (job.joinable()) job.join(); Mix::active(false); } bool ready() { return done; }
void active(bool on) { if (!started) return; if (on && !Mix::open()) return; Mix::active(on); }
static const Wave *get(const std::string &k) { if (!done && k != "ui" && k != "glove") return nullptr; auto i = S.find(k); return i == S.end() ? nullptr : i->second.get(); }
static void src(const std::string &k, Play p) { p.c = get(k); if (p.c) Mix::play(p); }
static void any(const std::string &k, int n, Play p) { int i = 1 + (int)(rnd() * n); int &l = last[k]; if (i == l) i = i % n + 1; l = i; src(k + std::to_string(i), p); }
static void surge(float v, float len) { Play p; p.v = 1.5f * v; p.off = 1 + rnd() * 5; p.len = len; p.att = .16f; src("excited", p); }
void clap(float v) { Play p; p.v = 1.4f * v; p.at = .15f; any("clap", 2, p); } void boo(float v) { Play p; p.v = 1.3f * v; p.at = .25f; any("boo", 2, p); } void miss(float v) { Play p; p.v = 1.5f * v; any("miss", 3, p); surge(v * .5f, .8f); } void open() { Play p; p.v = 1.3f; src("kickoff", p); }
void cheer(float v, float len) { if (v > .6f) { Play p; p.v = std::min(1.1f, v); any("goal", 2, p); clap(v * .5f); chT = std::min(chT, T + len + 4); } else surge(v, len); }
/* كل ركلة طبقتان: تسجيل الجلد وثقل القدم. القوة تغيّر الشدة والعمق، والدرجة تختلف ±8% فلا تتشابه ركلتان */
static void kick(float w, bool head) {
  float v = std::min(1.f, w / 28), r = .92f + rnd() * .16f; if (head) { Play p; p.v = .3f + .35f * v; p.rate = r; any("nod", 3, p); p.v = .12f + .2f * v; any("light", 3, p); return; }
  Play p; p.rate = r * (1.05f - .1f * v); p.wet = .05f + .28f * v * v; p.v = .28f + .6f * v; any(v > .6f ? "strong" : "light", 3, p); if (v > .36f && v < .66f) { p.v = .2f * v; p.rate = r * 1.04f; any(v > .6f ? "light" : "strong", 3, p); } /* المتوسطة مزيج منهما */
  Play b; b.v = .1f + .62f * v * v; b.rate = .9f + rnd() * .2f - .1f * v; b.wet = .1f * v; any("body", 4, b);
}
static void glove() { Play p; p.v = 1; p.wet = .25f; src("glove", p); } static void soft(const char *k, float v) { Play p; p.v = v; p.rate = .92f + rnd() * .16f; src(k, p); }
void whistle(int n, bool start) { Play p; p.v = .34f; p.wet = .16f; src(start ? "start" : n == 2 ? "half" : n > 2 ? "full" : "foul", p); } void ui() { Play p; p.v = .22f; src("ui", p); }
void settings() { auto &o = Game::opt; Mix::master(tr(o->mute) ? 0 : K.master); Voice::load(); Mix::level(Mix::B_VOICE, K.voice, .02f); }
void begin(bool scene) { film = scene; chN = 0; chT = T + 14; Voice::begin(); if (!scene && (tr(m->cfg->solo) || tr(m->cfg->shoot))) whistle(1); } void kickoff() { film = false; whistle(1, true); open(); }
static void bz(int ms) { if (buzz) buzz(ms); }
void event(Str ev, const Ref<Ev> &d) {
  const std::string &e = ev.s(); if (!tr(m->cfg->solo)) Voice::comment(ev, d);
  if (e == "touch") { Play p; p.v = .1f + rnd() * .06f; p.rate = .9f + rnd() * .2f; any("tap", 3, p); } else if (e == "kick") { kick(d->pow, d->kind == Str("head")); bool sh = d->kind == Str("shot"); if (d->p->team == 0) bz(sh ? 25 : 8); if (sh) cheer(.12f, .8f); } else if (e == "bounce") { float v = d->e_bounce; if (!(v > 0)) v = 3; Play p; p.v = std::min(.5f, v * .06f); p.rate = .9f + rnd() * .2f; any("bounce", 3, p); } else if (e == "post") { Play p; p.v = .95f; p.rate = .97f + rnd() * .06f; p.wet = .35f; any("post", 3, p); miss(1); }
  else if (e == "whistle") whistle((int)d->e_whistle); else if (e == "tackle") soft("tackle", .35f); else if (e == "bump") soft("bump", std::min(.3f, (float)(d->e_bump > 0 ? d->e_bump : 3) * .04f)); else if (e == "save") { glove(); cheer(.38f, 1.2f); if (d->e_save && d->e_save->team == 0) clap(.7f); else miss(.7f); }
  else if (e == "net") { Play p; p.v = .6f; p.wet = .1f; any("net", 2, p); } else if (e == "catch") glove(); else if (e == "punch") { glove(); cheer(.2f, .8f); } else if (e == "spill") { glove(); cheer(.45f, 1.2f); } else if (e == "rush") cheer(.25f, .9f); else if (e == "adv") cheer(.15f, .7f);
  else if (e == "dead") { auto i = d->info; if (i && (tr(i->late) || tr(i->offside))) whistle(1); else if (i && tr(i->foul)) { whistle(1); if (i->p) boo(!isU(i->card) && !i->card.s().empty() ? 1 : i->p->team != 0 ? .6f : .3f); else cheer(.2f, .9f); bz(40); } else if (d->type == Str("goalkick") && Voice::shotNow()) miss(.85f); }
  else if (e == "injury") { if (d->lvl > 1) miss(.35f); } else if (e == "sub") clap(d->e_sub->team != 0 ? .25f : .55f); else if (e == "set") { if (d->e_set && d->e_set->type == Str("kickoff") && m->st == 0 && !film) { whistle(1, true); if (m->t < 1) open(); } }
  else if (e == "goal") { whistle(1); if (d->e_goal->team == 0) cheer(1.1f, 4.5f); else { cheer(.5f, 4.5f); miss(.6f); } bz(120); } else if (e == "soloEnd") { if (tr(d->e_soloEnd)) { whistle(1); cheer(.61f, 2); } } else if (e == "drillEnd") { bool def = m->cfg->drill == Str("defend"), g = d->out == Str("goal"); if (m->pens) {} else if (g) { whistle(1); if (def) miss(.6f); else cheer(.61f, 2); } else if (tr(d->win)) clap(.6f); else if (d->out == Str("foul") || d->out == Str("offside")) whistle(1); else miss(.6f); } else if (e == "pen") whistle(1); else if (e == "penRes") { if (d->out == Str("goal")) cheer(.7f, 1.6f); else miss(.9f); bz(50); }
  else if (e == "end") { Num w = m->get_winner(); cheer(w == 0 ? 1 : .61f, 4); if (w == 1) boo(.7f); }
}
static bool loops = false, duck = false; static float mu = -1;
void tick(float h) {
  T += h; if (!started || !done) return; if (!loops) { loops = true; Mix::level(Mix::B_SFX, K.sfx, .1f); for (float p : {-.75f, .75f}) { for (int k = 0; k < 2; k++) { Play q; q.v = .72f; q.pan = p; q.loop = true; q.off = (p + 1) * 2.3f; q.bus = k ? Mix::B_HOT : Mix::B_CALM; src(k ? "excited" : "calm", q); } } Play r; r.loop = true; r.bus = Mix::B_RAIN; src("rain", r); Play s; s.c = song.get(); s.loop = true; s.bus = Mix::B_MUSIC; Mix::play(s); }
  float e = Game::paused ? 0 : (float)std::max(m ? (double)m->excite : 0., Game::joy), k = Game::playing ? Game::paused ? .4f : 1 : .14f; Mix::level(Mix::B_CALM, K.calm * (1 - e * .25f) * k * .62f, .5f); Mix::level(Mix::B_HOT, (.16f + e * K.hot) * k * .62f, .6f); Mix::level(Mix::B_RAIN, R::rain * .16f * k, .6f);
  bool go = !Game::playing && tr(Game::opt->music); if (go != (mu > 0)) { mu = go; Mix::level(Mix::B_MUSIC, go ? K.music : 0, go ? .4f : .15f); } if (Game::playing && !Game::paused && !tr(m->cfg->solo)) { Voice::tick(h); if (T > chT) { chT = T + K.ch0 + rnd() * (K.ch1 - K.ch0) - e * 10; int c = chN++ % 3; for (int p = 0; p < 2; p++) { Play q; q.v = .95f * (.5f + e * .5f); q.at = .1f + p * 6.72f; q.pan = c != 1 ? (c - 1) * .4f : 0; src("chant" + std::to_string(c + 1), q); } } }
}
}
