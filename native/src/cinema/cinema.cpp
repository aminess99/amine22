/* كل مشهد قائمة لقطات. اللقطة: مدة، وكاميرا تتحرك فيها، وأماكن للاعبين */
#include "cinema.h"
#include "recorder.h"
#include "../camera/camera.h"
#include "../game/career.h"
#include "../game/squad.h"
#include "../json.h"
#include "../render/render.h"
#include "../ui/kit.h"
#include "../ui/paint.h"
using namespace g;
namespace Cinema {
struct Cfg : Obj { Num fly = 3.4, walk = 3.4, line = 3.6, captains = 2.6, wipe = .5, before = 2.1, real = .9, shooter = .26, net = .34, touch = .16, shake = 3.4, party = 4.6, sub = 2.9; template <class F> void jf(F f) { f("fly", fly); f("walk", walk); f("line", line); f("captains", captains); f("wipe", wipe); f("before", before); f("real", real); f("shooter", shooter); f("net", net); f("touch", touch); f("shake", shake); f("party", party); f("sub", sub); } };
static Ref<Cfg> C; static void load() { if (C) return; C = mk<Cfg>(); readJ(C, Game::read("scenes.json")); }
static Kind kind = NONE; static std::function<void()> then_; static float t = 0, all = 0; /* زمن اللقطة وزمن المشهد */ static int cut_ = 0; static bool ending_ = false;
/* المسحة بين مشهدين: عند منتصفها يتبدل ما خلفها */
static float wt = -1; static std::function<void()> wf; static void wipe(std::function<void()> f) { if (wt >= 0) return; wt = 0; wf = std::move(f); }
Kind now() { return kind; } static float ease(float x) { x = clampf(x, 0, 1); return x * x * (3 - 2 * x); } static V3 mix(V3 a, V3 b, float k) { return a + (b - a) * k; }
static void cam(V3 P, V3 L, float fov) { auto &H = Lens::hand; H.on = true; H.P = P; H.L = L; H.fov = fov; }
static void fresh() { Squad::cut(); Lens::snap(); } static void start(Kind k) { load(); kind = k; t = all = 0; cut_ = 0; ending_ = false; fresh(); }
static void stop() { kind = NONE; Lens::hand.on = false; Squad::guest(-1, nullptr); fresh(); auto f = std::move(then_); then_ = nullptr; if (f) f(); }
static void finish() { if (ending_) return; ending_ = true; wipe(stop); }
void reset() { kind = NONE; wt = -1; wf = nullptr; then_ = nullptr; Lens::hand.on = false; ending_ = false; Tape::clear(); }
/* ---------- الإعادة: كل زاوية لها فترة من التسجيل وسرعة ---------- */
struct Angle { char k; float a, b; V3 P, P2, L; float fov; }; static std::vector<Angle> ang; static float rt = 0, tk = 0, tg = 0, side = 1; static int man = 9; static V3 eyeL; 
/* كم مرة يقف لاعب بين العدسة وما تصوّره؟ نختار الجهة الأوضح */
static float blocked(V3 P, float a, float b, int who, bool toBall) { float n = 0; for (int s = 0; s < 10; s++) { float T = a + (b - a) * s / 9; V3 L; if (toBall) L = Tape::ball(T); else if (!Tape::body(T, who, L)) continue; V3 d = L - P; float l = len(d); d = d * (1 / std::max(l, .01f)); for (int i = 0; i < 23; i++) { V3 q; if (i == who || !Tape::body(T, i, q)) continue; V3 w = q - P; float z = dot(w, d); if (z < .3f || z > l - .5f) { if (len(w) < 1) n += 2; continue; } V3 o = w - d * z; o.y *= .3f; if (len(o) < .85f - .3f * z / l /* من يقف أقرب إلى العدسة يغطي أكثر */) n += 1; } } return n; }
static void plan() {
  ang.clear(); tg = Tape::goalAt(); int who = -1; auto G = m->gl; tk = Tape::kickAt(tg - .02f, &who, G && G->p ? (int)G->p->id : -1); if (tg - tk > 3) tk = tg - 1; man = G && G->p ? (int)G->p->id : who; /* المسدد هو المسجل، لا الحارس الذي لمسها أخيراً */ float a0 = Tape::first(), z = Tape::last(); auto T = [&](float v) { return clampf(v, a0, z); };
  V3 S, B = Tape::ball(tg); side = B.x < 0 ? -1 : 1; if (man < 0 || !Tape::body(tk, man, S)) S = Tape::ball(tk); S.y = 0; V3 g{52.5f * side, 1, B.z}, d = g - S; d.y = 0; float D = len(d); d = norm(d); V3 r{-d.z, 0, d.x};
  /* 1: من بداية الهجمة: كاميرا جانبية منخفضة تجري معها. وفي التسديدة البعيدة: من خلف المسدد */
  if (D > 21) ang.push_back({'b', T(tk - (float)C->before), T(tg + .3f), S - d * 7.5f + V3{0, 2.3f, 0}, {}, {}, 36}); else ang.push_back({'s', T(tk - (float)C->before), T(tg + .35f), {}, {}, {}, 33});
  /* 2: المسدد وحده، قريباً من الأرض، والقدم تضرب ببطء */
  { V3 best; float bs = 1e9f; for (float q : {1.f, -1.f}) for (float f : {1.1f, .1f, 2.2f, 3.4f, -1.4f}) { V3 P = S + r * (q * 3.9f) + d * f + V3{0, .75f, 0}; if (std::fabs(P.x) > 56 || std::fabs(P.z) > 37) continue; float v = blocked(P, tk - .62f, tk + .3f, man, false) + std::fabs(f - 1.1f) * .3f + (q * r.z > 0 ? 0 : .25f); if (v < bs) { bs = v; best = P; } } if (bs < 1.9f) /* مدافع يغطيه من كل الجهات: لا نعرضها */ ang.push_back({'f', T(tk - .62f), T(tk + .3f), best, best + d * .9f + V3{0, .12f, 0}, S, 35}); }
  /* 3: من خلف الشبكة، والكرة تأتي إلينا. 4: من جانب القائم على العشب */
  { float zz = B.z > 0 ? -1.f : 1.f; ang.push_back({'n', T(std::max(tk - .1f, tg - .75f)), T(tg + .62f), {side * 57.1f, 1.7f, clampf(B.z + zz * 1.5f, -3.4f, 3.4f)}, {side * 56.7f, 1.45f, clampf(B.z + zz * .9f, -3.4f, 3.4f)}, {}, 52}); V3 P{side * 50.6f, .55f, zz * 6.2f}; if (B.y < 1.15f /* الكرة العالية تضيع هنا أمام الجمهور */ && blocked(P, tg - .42f, tg + .3f, -1, true) < 3) ang.push_back({'p', T(tg - .42f), T(tg + .6f), P, P + V3{side * .5f, .15f, -zz * .5f}, {}, 40}); }
  /* 5: فرحة المسجل وهو يجري نحونا */
  { V3 p, q; if (z > tg + 1.7f && man >= 0 && Tape::body(tg + 1, man, p) && Tape::body(z - .1f, man, q)) { V3 e = q - p; e.y = 0; if (len(e) > 1.5f) { V3 u = norm(e), P = q + u * 4.6f + V3{-u.z, 0, u.x} * 1.3f; P.y = 1.45f; if (std::fabs(P.x) < 57 && std::fabs(P.z) < 38 && blocked(P, tg + 1, z - .1f, man, false) < 3) ang.push_back({'c', tg + 1, z - .05f, P, P, {}, 33}); } } }
  rt = ang[0].a; eyeL = Tape::ball(rt);
}
void replay(std::function<void()> f) { load(); if (!Tape::any() || Tape::goalAt() - Tape::first() < 1) { f(); return; } then_ = std::move(f); wipe([] { start(REPLAY); plan(); }); }
static float speed(const Angle &A) { auto near = [](float x, float w) { return std::exp(-x * x / (w * w)); }; float u = rt; if (A.k == 'f') { float v = C->shooter, k = near(u - tk, .1f); return v + (std::min(v, (float)C->touch) - v) * k; } if (A.k == 'n' || A.k == 'p') { float v = C->net, k = u < tg ? near(u - tg, .12f) : near(u - tg, .4f); return mixf(v * 1.5f, A.k == 'p' ? .22f : v * .55f, k); } if (A.k == 'c') return .5f; return mixf(C->real, .55f, near(u - tk, .16f)); }
static void replayStep(float h) {
  if (cut_ >= (int)ang.size()) { finish(); return; } Angle &A = ang[cut_]; if (h > 0) { float s = speed(A); rt += h * s; } if (rt >= A.b) { if (++cut_ >= (int)ang.size()) { cut_ = (int)ang.size() - 1; rt = A.b; finish(); } else { rt = ang[cut_].a; t = 0; eyeL = Tape::ball(rt); R::snapCloth = true; Lens::snap(); } }
  Angle &B = ang[cut_]; float u = clampf((rt - B.a) / std::max(.01f, B.b - B.a), 0, 1), e = ease(u); V3 b = Tape::ball(rt), L = b, w; bool has = man >= 0 && Tape::body(rt, man, w); if (!has) w = b;
  auto follow = [&](V3 to, float k) { eyeL = t < .02f ? to : mix(eyeL, to, 1 - std::exp(-h * k)); return eyeL; };
  if (B.k == 's') { float s = b.z > 0 ? -1.f : 1.f; static float sd; if (t < .02f) sd = s; V3 c = mix(w, b, .5f); L = follow({c.x + side * 1.2f, .9f, c.z}, 7); cam({L.x - side * 5.5f, 2.5f + u * .5f, L.z + sd * 11.5f}, L, B.fov); }
  else if (B.k == 'b') { L = follow(mix(w, b, rt < tk ? .5f : clampf(.5f + (rt - tk) * 1.4f, 0, 1)) + V3{0, .2f, 0}, 8); V3 d = norm(V3{52.5f * side, 0, 0} - V3{L.x, 0, L.z * .8f}); cam(L - d * 7.2f + V3{0, 1.7f, 0}, L + d * 3.5f, B.fov); }
  else if (B.k == 'f') { float k = clampf((rt - tk) / .3f, 0, 1); V3 c = {w.x, .92f, w.z}; L = follow(mix(c, {b.x, std::max(.5f, b.y), b.z}, k * .45f), 14); cam(mix(B.P, B.P2, u), L, B.fov - 5 * e); }
  else if (B.k == 'c') { L = follow({w.x, 1.2f, w.z}, 12); cam(B.P + V3{0, .1f * u, 0}, L, B.fov); }
  else { V3 mid{52.5f * side, 1, 0}; b = mix(b, mid, rt < tg ? 0 : .22f * clampf((rt - tg) * 4, 0, 1)); L = follow(rt < tg ? b + V3{0, .1f, 0} : V3{b.x, std::max(.55f, b.y), b.z}, B.k == 'n' ? 16 : 13); cam(mix(B.P, B.P2, e), L, B.fov - 6 * e); }
  Tape::show(rt, h * speed(B));
}
bool poses(float h) { if (kind != REPLAY || ang.empty()) return false; replayStep(h); return true; }
/* ---------- التقديم ---------- */
static float lineX(int i) { return i < 11 ? -11.4f + i * .96f : i == 22 ? 0 : 11.4f - (i - 11) * .96f; } static float dur(int k) { return k == 0 ? C->fly : k == 1 ? C->walk : k == 4 ? C->captains : C->line; }
void intro(std::function<void()> f) { then_ = std::move(f); start(INTRO); }
void ending(std::function<void()> f) { then_ = std::move(f); wipe([] { start(END); }); }
static Ref<E_sub> sd; constexpr float SZ = -34; void sub(const Ref<E_sub> &d) { load(); if (d->team != 0 || on() || !(C->sub > 0)) return; sd = d; wipe([] { if (on() || !sd) return; start(SUB); Squad::guest(11, sd->out); }); }
static Ref<Ent> away; Ref<Ent> gaze() { if (kind != INTRO && kind != END && kind != SUB) return nullptr; if (!away) { away = mk<Ent>(); away->x = 0; away->y = 1.6; away->z = 400; away->vx = away->vy = away->vz = 0; } return away; }
/* سجل نظيف لكل لاعب: لا يبقى فيه أثر من اللعب (انحناء، عرج، ميل، شد قميص) */
static void put(int i, float x, float z, float rot, float sp = 0, Num an = 0, int mv = 0, float at = 0) { auto v = sim->vw[i]; v->off = false; v->x = x; v->z = z; v->rot = rot; v->sp = sp; v->ph = 0; v->an = an; v->mv = mv; v->at = at; v->side = 1; v->vx = std::sin(rot) * sp; v->vz = std::cos(rot) * sp; v->cd = v->dive = v->stun = v->foot = v->lean = v->gd = v->call = v->hurt = 0; v->dy = 1; v->look = false; v->roll = nullptr; v->tf = v->ws = v->wx = v->wz = NaN_; }
static int habit(int i) { static const int H[] = {13, 14, 20, 13, 16, 14, 18, 13, 15, 17, 14, 13, 19}; return H[(i * 5 + (int)m->teams[0]->att + (i > 10 ? 3 : 0)) % 13]; }
void place() {
  if (kind == INTRO) { for (int i = 0; i < 23; i++) {
      if (cut_ == 0) { sim->vw[i]->off = true; continue; }
      if (cut_ == 1) { float lead = -9 + t * 1.45f; int k = i % 11; if (i == 22) put(i, 0, lead + 1.7f, 0, 1.45f); else put(i, (i < 11 ? -1.f : 1.f) * (1.05f + .06f * std::sin(k * 2.7f)), lead - (10 - k) * 1.25f - .1f * std::cos(k * 3.1f + i), 0, 1.45f); continue; }
      if (cut_ == 4 && (i == 10 || i == 21)) { put(i, i == 10 ? -.53f : .53f, 5.2f, i == 10 ? 1.5708f : -1.5708f, 0, AN->party, 12, all > 0 ? t * .9f : 0); continue; }
      put(i, lineX(i) + .05f * std::sin(i * 4.1f), 4 + (i == 22 ? .15f : .05f * std::cos(i * 2.3f)), .06f * std::sin(i * 7.3f), 0, AN->party, i == 22 ? 14 : habit(i), all + 3 + i * 1.37f); } return; }
  if (kind == SUB) { for (int i = 0; i < 23; i++) { bool in = i == (int)sd->on->id, out = i == 11; if (!in && !out) { sim->vw[i]->off = true; continue; } float a = std::min(1.f, t / .75f), g = std::max(0.f, t - 2.1f); /* يصل الخارج ماشياً، يتصافحان، ثم يدخل الجديد جرياً */
      if (out) put(i, g * .9f, SZ + .52f + 1.8f * (1 - a) - g * 1.2f, 3.14159f - (g > 0 ? .7f : 0), t < .75f ? 2.4f : g > 0 ? 1.6f : 0, g <= 0 && t > .55f ? AN->party : 0, 12, std::max(0.f, t - .55f)); else put(i, -g * .9f, SZ - .52f + g * 4.2f, 0, g > 0 ? 4.2f : 0, g <= 0 && t > .55f ? AN->party : 0, 12, std::max(0.f, t - .55f)); } return; }
  if (kind != END) return; int w = (int)m->get_winner(); auto cap = [&] { int c = w * 11 + 9; for (auto &q : m->goals.v()) if (q->team == w && !tr(q->og) && !tr(q->p->off)) c = (int)q->p->id; return c; };
  for (int i = 0; i < 23; i++) { auto v = sim->vw[i]; if (i == 22) { put(i, -7, -5, .9f, 0, AN->party, 14, t); continue; } auto p = m->pl[i]; if (tr(p->off)) { v->off = true; continue; } int k = (int)p->i; bool B = p->team > 0;
    if (cut_ == 0) { float c = std::fmod(std::max(0.f, t + .3f - (k % 4) * .16f), 2.4f); put(i, (k - 5) * 1.35f + (k % 3) * .22f, 6 + (B ? .54f : -.54f), B ? 3.14159f : 0, 0, AN->party, 12, c); continue; }
    if (p->team != w || !k) { float a = k * 1.9f + p->team; put(i, std::sin(a) * (9 + k * .8f), -6 + std::cos(a) * 5, a * 2, 0, p->team == w ? AN->party : AN->sad, p->team == w ? 2 : k % 3 == 1 ? 4 : 0, 1 + t + k * .3f); continue; }
    bool c = i == cap(); int q = (k * 7) % 10; float a = q * .628f + .3f, r = c ? 0 : 1.6f + (q % 3) * .64f; static const int MV[] = {0, 5, 2, 3, 6, 10}; put(i, std::sin(a) * r, 6 + std::cos(a) * r, c ? .3f : a + 3.14159f * (q % 2) + .4f, 0, AN->party, c ? 3 : MV[q % 6], t + q * .17f); }
}
static void shots() {
  if (kind == INTRO) { float D = dur(cut_), u = t / D, e = ease(u);
    if (cut_ == 0) cam({-46 + u * 15, 27 - e * 9, 41 - u * 9}, {-8 + u * 7, 0, -5}, 44); else if (cut_ == 1) { float lead = -9 + t * 1.45f; cam({1.9f - u * .7f, 1.35f, lead + 7.4f - u * 1.6f}, {-.1f, 1.18f, lead - 1.2f}, 34); }
    else if (cut_ < 4) { float s = cut_ == 2 ? -1.f : 1.f, x = s * mixf(11.6f, 2.6f, u); cam({x - s * 2.3f, 1.6f, 7.35f}, {x + s * .5f, 1.42f, 4}, 34); } else cam({-1.35f + u * .35f, 1.5f, 8.7f - u * .5f}, {0, 1.28f, 5.1f}, 27);
    return; }
  if (kind == SUB) { cam({4.3f, 1.55f, SZ - .9f + t * .12f}, {0, 1.12f, SZ + .1f}, 34); return; } if (kind != END) return;
  if (cut_ == 0) { cam({-5.6f + t * 1.1f, 1.62f, 2.1f}, {-1.4f + t * 1.1f, 1.1f, 6}, 42); return; } float a = .35f + t * .16f, r = 7.2f + std::min(3.f, t * .22f); cam({std::sin(a) * r, 1.5f + t * .16f, 6 + std::cos(a) * r}, {0, 1.25f, 6}, 38);
}
void step(float h) {
  if (wt >= 0) { float a = wt, half = C ? (float)C->wipe * .5f : .25f; wt += h; if (a < half && wt >= half && wf) { auto f = std::move(wf); wf = nullptr; f(); } if (wt > half * 2) wt = -1; }
  if (kind == NONE) return; if (kind != REPLAY || cut_ || rt > 0) { t += h; all += h; } if (kind == REPLAY) return;
  float D = kind == INTRO ? dur(cut_) : kind == SUB ? (float)C->sub : cut_ == 0 ? (float)C->shake : (float)C->party; int n = kind == INTRO ? 5 : kind == END && m->get_winner() >= 0 ? 2 : 1; if (t > D) { if (cut_ + 1 < n) { cut_++; t = 0; fresh(); if (kind == INTRO && cut_ > 1) R::joy = .5f; } else { t = D; finish(); } } shots();
}
void skip() { if (on()) finish(); } bool tap() { if (!on()) return wt >= 0; if (all > .5f) skip(); return true; }
/* ---------- ما يُكتب فوق المشهد ---------- */
static void plate(float x, float y, float w, float h, float a) { using namespace Ui; skew(x - 4, y, w + 8, h, h * .16f, rgba(0x1a2350, .95f * a), rgba(Kit::INK, .96f * a), 4); skew(x + w - 5, y, 7, h, h * .16f, rgba(0xf23b4c, a), rgba(Kit::WINE, a)); }
static void bars(float k) { using namespace Ui; float b = H * .085f * k; rect(0, 0, W, b, rgba(0)); rect(0, H - b, W, b, rgba(0)); }
void draw(float h) {
  using namespace Ui; if (on()) { bars(kind == REPLAY || kind == INTRO ? 1 : .7f);
    if (kind == INTRO) { auto A = m->teams[0], B = m->teams[1]; float in = clampf(t / .4f, 0, 1), out = clampf((dur(cut_) - t) / .25f, 0, 1), k = 1 - std::pow(1 - in, 3.f), a = std::min(k, out); auto kit = [](int s) { return Game::kits.k[s]; };
      if (cut_ == 0) { float w = std::min(W * .8f, 560.f), x = (W - w) / 2, y = H * .66f + (1 - k) * 20; plate(x, y, w, 64, a); skew(W / 2 - 28, y + 12, 56, 40, 12, rgba(0xf23b4c, a), rgba(Kit::WINE, a), 4); Kit::shirt(x + w - 36, y + 10, 42 * a + 2, kit(0)); Kit::shirt(x + 36, y + 10, 42 * a + 2, kit(1)); text(A->n.s(), x + w - 66, y + 31, TITLE, 30, white(a), RIGHT, w / 2 - 100); text(B->n.s(), x + 66, y + 31, TITLE, 30, white(a), LEFT, w / 2 - 100); text("ضد", x + w / 2, y + 32, TITLE, 24, white(a)); const char *q = Career::cupGame ? "كأس صافرة" : Career::kind == "league" ? "مباراة الدوري" : "مباراة ودية"; text(q, W / 2, y - 18, BOLD, 16, white(a), CENTER, 0, .7f); }
      if (cut_ == 2 || cut_ == 3) { int s = cut_ - 2; auto T = m->teams[s]; float w = 330, x = W - SR - 24 - w * k, y = H * .915f - 74; plate(x, y, w, 58, out); Kit::shirt(x + w - 40, y + 9, 40, kit(s)); text(T->n.s(), x + w - 72, y + 20, TITLE, 26, white(out), RIGHT, 220); float q = text("التشكيلة", x + w - 72, y + 43, BODY, 14, white(.8f * out), RIGHT); text(m->cfg->forms[s].s(), x + w - 78 - q, y + 43, BOLD, 14, white(.9f * out), RIGHT); } }
    if (kind == REPLAY) { float x = W - SR - 22, p = .55f + .45f * std::sin(all * 5); float w = textW("إعادة", TITLE, 22) + 44; plate(x - w, H * .085f + 12, w, 34, .95f); disc(x - 16, H * .085f + 29, 5.5f, rgba(Kit::HOT, p)); text("إعادة", x - 30, H * .085f + 29, TITLE, 22, white(), RIGHT); if (m->gl && m->gl->p) { std::string s = m->gl->p->name.s(); float q = textW(s, BOLD, 16) + 28; plate(SL + 22, H * .915f - 46, q, 34, .95f); text(s, SL + 22 + q / 2, H * .915f - 29, BOLD, 16, white()); } }
    if (kind == SUB) { float w = 330, x = (W - w) / 2, y = H * .93f - 66; plate(x, y, w, 54, 1); text("تبديل", x + w - 16, y + 27, TITLE, 24, rgba(Kit::GOLD), RIGHT); tri(x + 14, y + 20, x + 24, y + 20, x + 19, y + 11, rgba(0x3fd15a)); text(sd->on->name.s(), x + 32, y + 16, BOLD, 15, white(), LEFT, 190); tri(x + 14, y + 35, x + 24, y + 35, x + 19, y + 44, rgba(Kit::HOT)); text(sd->out->name.s(), x + 32, y + 39, BODY, 15, white(.85f), LEFT, 190); }
    if (all > .5f && !ending_) text("المس الشاشة للتخطي", SL + 22, H * .042f, BODY, 12, white(.75f), LEFT); }
  if (wt >= 0) { float T = C ? (float)C->wipe : .5f, u = wt / T, sl = H * .35f; unsigned c[3] = {Kit::HOT, Kit::INK, Kit::GOLD}; for (int i = 2; i >= 0; i--) { float d = i * .07f, p = clampf((u - d) / (1 - .14f), 0, 1), x0, x1, L = W + sl * 2; if (p < .5f) { x1 = W + sl; x0 = x1 - L * ease(p * 2) ; } else { x0 = -sl; x1 = W + sl - L * ease(p * 2 - 1); } if (x1 - x0 < sl * 2) continue; Col q = rgba(c[i]); tri(x0 + sl, 0, x0 + sl, H, x0, H, q); tri(x1, 0, x1 - sl, 0, x1 - sl, H, q); rect(x0 + sl - 1, 0, x1 - x0 - 2 * sl + 2, H, q); } if (u > .2f && u < .8f) text("صافرة", W / 2, H / 2, TITLE, 84, white(clampf(1 - std::fabs(u - .5f) / .3f, 0, 1) * 1.f)); }
}
}
