#include "hud.h"
#include "../controls/controls.h"
#include "../render/render.h"
#include "../camera/camera.h"
#include "../render/show.h"
#include "../game/drills.h"
using namespace g; using Game::opt; using namespace Ui;
namespace Hud {
static const unsigned HOT = 0xe5322d, INK = 0x0b1026; constexpr float GOAL = 3; /* مدة شريط الهدف */
/* ---------- رسائل المباراة ---------- */
static struct { std::string s; float t = 0, a = 0; char tone = 0; } ts; static struct { std::string head, name, sub; float t = -1; } big; static struct { bool on = false, sent = false; int team = -1; } dq; static bool pensOn = false;
void reset() { ts = {}; big.t = -1; dq = {}; pensOn = false; }
void toast(std::string s, float sec, char tone) { if (!Game::playing || s.empty()) return; ts.s = s; ts.t = sec; ts.tone = tone; } bool quickFor(int t) { return dq.on && !dq.sent && dq.team == t; } void quickSent() { dq.sent = true; toast("تنفيذ سريع", .7f); }
static std::string li(const std::string &n) { return !n.compare(0, 4, "ال") ? "لل" + n.substr(4) : (uint8_t)n[0] >= 0xD8 ? "ل" + n : "لـ " + n; } static std::string S(Num v) { return numStr(v).s(); }
static const char *setName(Str t) { const std::string &s = t.s(); return s == "throw" ? "رمية تماس" : s == "corner" ? "ركنية" : s == "goalkick" ? "ركلة مرمى" : s == "freekick" ? "ركلة حرة" : "ركلة جزاء!"; }
void event(Str ev, Ref<Ev> d) {
  if (!Game::playing) return; const std::string &e = ev.s();
  if (e == "post") toast("في القائم!"); else if (e == "save") toast("تصدٍّ رائع!"); else if (e == "punch") toast("أبعدها الحارس بقبضته"); else if (e == "spill") toast("أفلتت من الحارس!"); else if (e == "rush") toast("خروج موفق من الحارس"); else if (e == "adv") toast("إتاحة فرصة", 1.1f);
  else if (e == "added") { int n = (int)d->e_added; toast("الوقت بدل الضائع: " + (n == 1 ? std::string("دقيقة واحدة") : n == 2 ? "دقيقتان" : std::to_string(n) + " دقائق"), 2.2f); }
  else if (e == "dead") { dq = {tr(d->quick), false, (int)d->team}; auto i = d->info; bool pen = d->type == Str("pen"); char tone = i && tr(i->card) ? i->card == Str("red") ? 'r' : 'y' : 0;
    if (i && tr(i->late)) toast(std::string("بطاقة ") + (tone == 'r' ? "حمراء" : "صفراء") + " على الخطأ السابق: " + i->p->name.s(), 1.9f, tone); else if (i && tr(i->offside)) toast("تسلل"); else if (i && tr(i->foul)) toast(tone && i->p ? std::string(tone == 'r' ? "بطاقة حمراء: " : "بطاقة صفراء: ") + i->p->name.s() : tr(i->hand) ? std::string("لمسة يد") + (pen ? ": ركلة جزاء!" : "") : pen ? "ركلة جزاء!" : "خطأ", 1.9f, tone); else toast(std::string(setName(d->type)) + " " + li(m->teams[d->team]->n.s()), 1.2f); }
  else if (e == "injury") { std::string n = d->p->name.s(); int t = d->team, k = d->back == d->back ? (int)d->back : -1; if (d->lvl > 1) toast((d->why == Str("muscle") ? "شد عضلي: " : "إصابة: ") + n + (k >= 0 ? t ? "" : ". يدخل " + m->bench[0][k]->name.s() + " عند التوقف" : ". لا تبديلات متبقية"), 2.8f, 'y'); else if (!t) toast(n + " يتألم ويكمل"); }
  else if (e == "drillEnd") { std::string t = Drills::result(m->cfg->drill.s(), d->out.s()); if (tr(d->win) && m->dr->run > 2) t += "  " + S(m->dr->run) + " متتالية"; toast(t, 1.7f, tr(d->win) ? 'y' : 0); }
  else if (e == "soloEnd") { if (tr(d->e_soloEnd)) toast("هدف!"); } else if (e == "sub") { auto q = d->e_sub; toast("تبديل " + m->teams[q->team]->n.s() + ": دخل " + q->on->name.s() + " بدل " + q->out->name.s(), 2.4f); }
  else if (e == "set") dq = {}; else if (e == "goal") { auto q = d->e_goal; ts.t = 0; big = {tr(q->og) ? "هدف عكسي" : "هدف!", q->p->name.s(), "الدقيقة " + S(q->min) + (q->plus > 0 ? "+" + S(q->plus) : "") + (q->assist ? "، صناعة " + q->assist->name.s() : ""), 0}; } else if (e == "goalDone") big.t = -1;
  else if (e == "pensNext") toast("تعادل: إلى ركلات الترجيح", 2.5f); else if (e == "pen") { auto q = d->e_pen; pensOn = tr(q->so) && !tr(m->cfg->drill); if (!tr(m->cfg->drill) || m->dr->n < 1) toast(tr(q->human) ? "وجّه بالعصا، ثم اضغط تسديد" : tr(q->keep) ? "اختر جهة القفز بالأزرار أو بالعصا" : "", 2.6f); } else if (e == "penRes") { if (d->out != Str("save")) toast(d->out == Str("goal") ? "هدف!" : "ضاعت!"); }
}
void frame(float h) { ts.t -= h; ts.a += ((ts.t > 0) - ts.a) * std::min(1.f, h * 14); if (big.t >= 0) big.t += h; }
static bool card() { return m->ref->an == AN->card; } /* لقطة البطاقة: المشهد وحده، بلا أزرار ولا خريطة */
static bool live() { Str s = m->state; return s == Str("play") || s == Str("set") || s == Str("dead"); }
/* ---------- الشاشة ---------- */
std::string clock() { if (m->pens) return "ترجيح"; Num mi = m->get_min(), cap = m->get_cap(), x = std::min(mi, cap); if (mi > cap) return S(cap) + "+" + S(std::ceil(mi - cap)); char b[16]; snprintf(b, sizeof b, "%02d:%02d", (int)x, (int)(std::fmod(x, 1) * 60)); return b; }
static Col kc(int t, bool b = false) { V3 c = R::rgb((b ? Game::kits.k[t]->b : Game::kits.k[t]->a).s()); return {c.x, c.y, c.z, 1}; }
static void radar() {
  bool sm = H <= 480; float w = sm ? 122 : clampf(W * .18f, 116, 168), h = w * 68 / 105, x0 = (W - w) / 2, y0 = H - 8 - h, A = sm ? .55f : .62f, d = m->dir[0] != 0 ? m->dir[0] : 1, u = w / 136; rect(x0, y0, w, h, rgba(0x1f3d22, A)); line(x0, y0, w, h, 0, 1, white(.53f * A)); rect(x0 + w / 2 - .5f, y0, 1, h, white(.53f * A));
  auto P = [&](Num x, Num z, float &X, float &Y) { if (Lens::behind()) { x *= d; z *= d; } X = x0 + (x + 52.5) / 105 * w; Y = y0 + (z + 34) / 68 * h; }; auto me = m->get_ctl();
  for (auto &p : m->pl.v()) { if (tr(p->off)) continue; float X, Y; P(p->x, p->z, X, Y); bool c = p == me, ask = p->team == 0 && p->i && p->call > 0 && !c; float r = (c ? 4 : 2.75f) * u, o = (c || ask ? 1.6f : .6f) * u; disc(X, Y, r + o * .5f, c ? white(A) : ask ? rgba(0xffe94a, A) : rgba(0, .6f * A)); disc(X, Y, r - o * .5f, fade(kc((int)p->team), A)); } float X, Y; P(m->ball->x, m->ball->z, X, Y); disc(X, Y, 2.25f * u, rgba(0xffe94a, A));
}
static bool over(float x, float y, float z, float &X, float &Y) { if (!R::project({x, y, z}, X, Y) || X < -.02f || X > 1.02f || Y < -.02f || Y > 1.02f) return false; X *= W; Y *= H; return true; }
static void tags() {
  auto p = m->get_ctl(); bool on = !Game::kickNow() && p && !tr(p->off) && live(); float X, Y, z = H <= 480 ? 12 : 14;
  if (on && !Lens::aiming()) { auto v = sim->vw[p->id]; if (over(v->x, 2.68f, v->z, X, Y)) { text(p->name.s(), X, Y - 5 - z * .62f, BOLD, z, white(), CENTER, 0, .8f); rect(X - 23, Y - 5, 46, 4, rgba(0, .67f)); rect(X - 23, Y - 5, 46 * clampf(p->stam, 0, 1), 4, rgba(0xffe94a)); /* النَّفَس القصير: لا يظهر إلا حين ينقص، ويحمرّ حين تضعف التمريرة والتسديدة */ if (p->puff < .97) { rect(X - 23, Y, 46, 3, rgba(0, .67f)); rect(X - 23, Y, 46 * clampf(p->puff, 0, 1), 3, m->gasp(p) > 0 ? rgba(HOT) : rgba(0x7fe3ff)); } } if (auto passTo = passMate()) { auto t = sim->vw[passTo->id]; if (over(t->x, 2.62f, t->z, X, Y)) text(passTo->name.s(), X, Y - z * .6f, BOLD, z - 1, white(.95f), CENTER, 0, .8f); } }
  auto ch = Ctl::charging(); if (ch.key < 0) return; bool pen = m->state == Str("pen") || !on || Lens::aiming(); X = W / 2; Y = H * .8f; if (!pen) { auto v = sim->vw[p->id]; if (!over(v->x, -.32f, v->z, X, Y)) return; } rect(X - 46, Y - 4.5f, 92, 9, rgba(0, .73f)); rect(X - 46, Y - 4.5f, 92 * ch.v, 9, ch.cmd == "shoot" && ch.v > .9f ? rgba(HOT) : rgba(0x3fd15a)); const char *n = ch.kind == "curve" ? "مقوسة" : ch.kind == "chip" ? "ساقطة" : ch.kind == "low" ? "أرضية" : ch.kind == "power" ? "قوية" : ch.kind == "one" ? "مرّر وانطلق" : ch.kind == ">lob" ? "عالية" : ""; if (*n) text(Ctl::label(n), X, Y - 15, BOLD, 14, white(), CENTER, 0, .8f);
}
bool pauseHit(float x, float y) { return x > W - SR - 60 && y < 56; }
static void score() {
  if (tr(m->cfg->drill)) { /* التمرين: اسمه، ثم الناجح من المحاولات، ثم آخر سلسلة وأفضلها */
    auto D = m->dr; auto q = Drills::find(m->cfg->drill.s()); std::string a = q ? q->name : "", b = S(D->ok) + " / " + S(D->n), c = "متتالية " + S(D->run) + "، الأفضل " + S(D->best); float wa = textW(a, BOLD, 14) + 26, wb = textW(b, TITLE, 21) + 30, wc = textW(c, BOLD, 13) + 24, x = SL + 14, y = 10, h = 32; shadow(x, y + 3, wa + wb + wc, h, 4, 10, rgba(0, .45f)); skew(x, y, wa + wb + wc, h, 8, rgba(0x1a2350, .96f), rgba(INK, .96f), 3); skew(x + wc, y, wb, h, 8, rgba(0xf23b4c), rgba(0xb0122c)); text(c, x + wc / 2 + 1, y + h / 2, BOLD, 13, white()); text(b, x + wc + wb / 2, y + h / 2, TITLE, 21, white()); text(a, x + wc + wb + wa / 2 - 1, y + h / 2, BOLD, 14, white()); return; }
  if (tr(m->cfg->solo)) { auto p = m->get_ctl(); std::string t = "السرعة " + S(p ? std::round(p->sp * 3.6) : 0) + " كم/س، الأهداف " + S(m->score[0]); float w = textW(t, BOLD, 14) + 24; skew(SL + 12, 10, w, 32, 8, rgba(0x1a2350, .92f), rgba(INK, .92f), 3); text(t, SL + 12 + w / 2, 26, BOLD, 14, white()); return; } if (tr(m->cfg->shoot)) return;
  auto A = m->teams[0], B = m->teams[1]; std::string na = A->n.s(), nb = B->n.s(), sc = S(m->score[0]) + " - " + S(m->score[1]), ck = clock(); float wa = std::max(58.f, textW(na, BOLD, 14) + 20), wb = std::max(58.f, textW(nb, BOLD, 14) + 20), ws = textW(sc, TITLE, 21) + 30, wc = std::max(56.f, textW(ck, BOLD, 14) + 20), x = SL + 14, y = 10, h = 32, k = 8, T = wa + ws + wb + wc; (void)A; (void)B;
  shadow(x, y + 3, T, h, 4, 10, rgba(0, .45f)); skew(x, y, T, h, k, rgba(0x1a2350, .96f), rgba(0x0b1026, .96f), 3); skew(x + 1, y + h - 4, wa - 3, 4, 1, kc(0), kc(0)); skew(x + wa + ws, y + h - 4, wb - 2, 4, 1, kc(1), kc(1)); skew(x + wa, y, ws, h, k, rgba(0xf23b4c), rgba(0xb0122c)); skew(x + wa + ws + wb, y, wc, h, k, white(), rgba(0xd5daec), 3);
  text(na, x + wa / 2 + 1, y + h / 2 - 1, BOLD, 14, white()); x += wa; text(sc, x + ws / 2, y + h / 2, TITLE, 21, white()); x += ws; text(nb, x + wb / 2, y + h / 2 - 1, BOLD, 14, white()); x += wb; text(ck, x + wc / 2, y + h / 2, BOLD, 14, rgba(INK));
}
static void pens() { auto P = m->pens; if (!P || !pensOn) return; int n = std::max(5, (int)std::max(P->r[0].len(), P->r[1].len())); float w = std::max({64.f, textW(m->teams[0]->n.s(), BOLD, 14), textW(m->teams[1]->n.s(), BOLD, 14)}), x = SL + 12, y = tr(m->cfg->shoot) ? 10 : 50; grad(x, y, 20 + w + n * 20, 50, rgba(0x1a2350, .95f), rgba(INK, .95f), 6); for (int t = 0; t < 2; t++) { float Y = y + 15 + t * 20; text(m->teams[t]->n.s(), x + 10, Y, BOLD, 14, white(), LEFT); for (int i = 0; i < n; i++) disc(x + 18 + w + i * 20 + 5, Y, 7.5f, i >= P->r[t].len() ? white(.2f) : P->r[t][i] > 0 ? rgba(0x2fc46b) : rgba(HOT)); } }
void draw() {
  Str s = m->state; bool calm = s == Str("goal") || s == Str("goaldone") || s == Str("end"); score(); pens();
  { float x = W - SR - 52, y = 4; skew(x + 1, y + 5, 42, 34, 8, rgba(0x1a2350, .8f), rgba(INK, .8f), 4); rect(x + 15, y + 14, 5, 16, white()); rect(x + 24, y + 14, 5, 16, white()); }
  if (!calm && !card()) { if (s != Str("pen") && !m->pens && !Lens::aiming()) radar(); tags(); if (!Game::kickNow()) Ctl::draw(); }
  if (ts.a > .02f) { float w = std::min(W * .94f, textW(ts.s, TITLE, 23) + 44), y = card() ? H * .9f - 38 + 14 * (1 - ts.a) : 54 - 14 * (1 - ts.a); /* لا تغطي البطاقة المرفوعة */ bool Y_ = ts.tone == 'y', R_ = ts.tone == 'r'; float X = (W - w) / 2, a = ts.a; Col A = Y_ ? rgba(0xffd968, a) : R_ ? rgba(0xf23b4c, a) : rgba(0x1a2350, .95f * a), B = Y_ ? rgba(0xe0a51f, a) : R_ ? rgba(0xb0122c, a) : rgba(INK, .95f * a); skew(X, y, w, 38, 10, A, B, 4); if (!ts.tone) skew(X + w - 14, y, 9, 38, 10, rgba(0xf23b4c, a), rgba(0xb0122c, a)); text(ts.s, W / 2 - (ts.tone ? 0 : 5), y + 19, TITLE, 22, Y_ ? rgba(INK, a) : white(a), CENTER, w - 40); }
  if (big.t >= 0 && big.t < GOAL) { /* شريط الهدف: صغير في الزاوية، يدخل ويخرج بسرعة ويترك الاحتفال ظاهراً */
    auto out = [](float v) { return 1 - std::pow(1 - clampf(v, 0, 1), 3.f); }; float z = clampf(H * .085f, 28, 52), h = z + 14, k = out(big.t / .35f) * (1 - out((big.t - GOAL + .35f) / .35f)), n = out((big.t - .12f) / .35f), wh = textW(big.head, TITLE, z), wn = std::min(W * .36f, std::max(textW(big.name, TITLE, 21), textW(big.sub, BOLD, 13))), w = wh + wn + 62, x = W - SR - 18 - w * k + (1 - k) * 40, y = H * .95f - h;
    skew(x - 5, y - 4, w, h, h * .25f, rgba(0xf2c14e, k), rgba(0xc98a16, k), 3); skew(x, y, w, h, h * .25f, rgba(0xf23b4c, k), rgba(0x8f1226, k), 3); float X = x + w - 18; X -= text(big.head, X, y + h / 2, TITLE, z, white(k), RIGHT) + 15; skew(X + 3, y + h * .2f, 4, h * .6f, 4, white(.6f * k), white(.6f * k)); text(big.name, X - 6, y + h / 2 - 9, TITLE, 21, white(k * n), RIGHT, W * .36f); text(big.sub, X - 6, y + h / 2 + 13, BOLD, 13, white(.92f * k * n), RIGHT, W * .36f); }
}
void board() { using namespace Ui; begin(R::SCRW, R::SCRH, 1, true); grad(0, 0, 512, 224, rgba(0x141b42), rgba(0x070b1c)); rect(150, 76, 212, 100, rgba(0x8f1226), 10); rect(0, 0, 14, 224, kc(0)); rect(498, 0, 14, 224, kc(1)); std::string a = m->teams[0]->n.s(), b = m->teams[1]->n.s(); text(a, 110, 44, TITLE, 46, white(), CENTER, 180); text(b, 402, 44, TITLE, 46, white(), CENTER, 180); text(S(m->score[0]) + " - " + S(m->score[1]), 256, 128, TITLE, 110, white()); text(clock(), 256, 196, TITLE, 40, rgba(0xffe94a)); end(R::screenFbo()); }
/* بعد الهدف: تترك اللوحات الإعلان وتكتب «هدف» واسم الفريق بلونيه. تُرسم مرة واحدة لكل هدف */
void ledGoal() {
  static float was = -1; float t = R::ledTime(); bool fresh = t >= 0 && (was < 0 || t < was); was = t; if (!fresh || !m->gl) return; int k = (int)m->gl->team; using namespace Ui; begin(R::LEDW, R::LEDH, 1, true); Col a = kc(k), b = kc(k, true); float la = a.r + a.g + a.b, lb = b.r + b.g + b.b; if (std::fabs(la - lb) < .5f) b = la > 1.5f ? rgba(INK) : white(); std::string n = m->teams[k]->n.s(); rect(0, 0, R::LEDW, R::LEDH, a); for (int i = 0; i < 2; i++) { float x = i * 512.f; for (int j = 0; j < 4; j++) skew(x + 6 + j * 18, 0, 9, 64, 22, fade(b, .9f - j * .2f), fade(b, .9f - j * .2f)); text("هدف!", x + 190, 33, TITLE, 58, b); text(n, x + 385, 33, TITLE, 44, b, CENTER, 210); }
  end(R::ledFbo());
}
}
