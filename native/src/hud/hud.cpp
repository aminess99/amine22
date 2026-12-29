#include "hud.h"
#include "../controls/controls.h"
#include "../render/render.h"
#include "../camera/camera.h"
using namespace g; using Game::opt; using namespace Ui;
namespace Hud {
static const unsigned HOT = 0xe5322d, INK = 0x0b1026;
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
  else if (e == "soloEnd") { if (tr(d->e_soloEnd)) toast("هدف!"); } else if (e == "sub") { auto q = d->e_sub; toast("تبديل " + m->teams[q->team]->n.s() + ": دخل " + q->on->name.s() + " بدل " + q->out->name.s(), 2.4f); }
  else if (e == "set") dq = {}; else if (e == "goal") { auto q = d->e_goal; ts.t = 0; big = {tr(q->og) ? "هدف عكسي" : "هدف!", q->p->name.s(), "الدقيقة " + S(q->min) + (q->plus > 0 ? "+" + S(q->plus) : "") + (q->assist ? "، صناعة " + q->assist->name.s() : ""), 0}; } else if (e == "goalDone") big.t = -1;
  else if (e == "pensNext") toast("تعادل: إلى ركلات الترجيح", 2.5f); else if (e == "pen") { auto q = d->e_pen; pensOn = tr(q->so); toast(tr(q->human) ? "وجّه بالعصا، ثم اضغط تسديد" : tr(q->keep) ? "اختر جهة القفز بالأزرار أو بالعصا" : "", 2.6f); } else if (e == "penRes") { if (d->out != Str("save")) toast(d->out == Str("goal") ? "هدف!" : "ضاعت!"); }
}
void frame(float h) { ts.t -= h; ts.a += ((ts.t > 0) - ts.a) * std::min(1.f, h * 14); if (big.t >= 0) big.t += h; }
/* ---------- العلامات في الملعب ---------- */
static Ref<Ent> passTo; static struct { Ref<Ent> p, nx; float x = 0, z = 0, fx = 0, fz = 0, t0 = 0, t = 1; int n = 0; } mk;
static bool live() { Str s = m->state; return s == Str("play") || s == Str("set") || s == Str("dead"); } static V3 C(unsigned h) { Col c = rgba(h); return {c.r, c.g, c.b}; }
static void turned(float x, float z, float rot, const std::vector<V3> &q, V3 col, float a) { float s = std::sin(rot), c = std::cos(rot); auto P = [&](V3 v) { return V3{x + v.x * c + v.z * s, v.y, z - v.x * s + v.z * c}; }; for (size_t i = 0; i + 2 < q.size(); i += 3) R::markTri(false, P(q[i]), P(q[i + 1]), P(q[i + 2]), col, a); }
/* مثلث يواجه الكاميرا فوق اللاعب، بإطار داكن */
static void arrow(float x, float y, float z, unsigned col, float k) { auto T = [&](float s, float dy, V3 c, float a) { V3 o = V3{x, y, z} + R::cam.y * (dy * k); R::markTri(true, o + R::cam.x * (-.27f * s) + R::cam.y * (.34f * s), o + R::cam.y * (-.12f * s), o + R::cam.x * (.27f * s) + R::cam.y * (.34f * s), c, a); }; T(1.28f * k, -.035f, C(INK), .75f); T(k, 0, C(col), 1); }
static void ground(float x, float z, float r, V3 c, float a) { R::markRing(false, {x, .03f, z}, {1, 0, 0}, {0, 0, 1}, r, r + .13f, c, a); }
static void lane(float x, float z, float rot, float l) { turned(x, z, rot, {{-.2f, .035f, .04f * l}, {.2f, .035f, .04f * l}, {.2f, .035f, l}, {-.2f, .035f, .04f * l}, {.2f, .035f, l}, {-.2f, .035f, l}}, {1, 1, 1}, .34f); }
void marks() {
  passTo = nullptr; if (!Game::playing || Game::kickNow()) return; auto p = m->get_ctl(); Str st = m->state;
  if (st == Str("pen")) { auto Q = m->pen; if (Q && tr(Q->human) && Q->ph != Str("fly") && Q->ph != Str("done")) { float s = Q->s; V3 o{52.5f * s, (float)Q->ay, (float)(Q->az * Q->s)}; R::markRing(true, o, {0, 0, 1}, {0, 1, 0}, .24f, .34f, C(0xffe94a), 1, 28); R::markRing(true, o, {0, 0, 1}, {0, 1, 0}, 0, .07f, C(0xff3b30), 1, 16); } return; }
  if (!p || tr(p->off) || !live() || m->ref->an == AN->card) return; auto v = sim->vw[p->id]; float time = Game::time;
  /* عند التبديل تنزلق العلامة إلى اللاعب الجديد بدل أن تقفز */
  if (mk.p != p) { mk.fx = mk.x; mk.fz = mk.z; mk.t = mk.p && st == Str("play") && std::hypot(mk.fx - v->x, mk.fz - v->z) < 45 ? 0 : 1; mk.t0 = time; mk.p = p; } if (mk.t < 1) mk.t = std::min(1.f, (time - mk.t0) / .18f); float e = 1 - std::pow(1 - mk.t, 3.f), X = v->x + (mk.t < 1 ? (mk.fx - v->x) * (1 - e) : 0), Z = v->z + (mk.t < 1 ? (mk.fz - v->z) * (1 - e) : 0); mk.x = X; mk.z = Z;
  ground(X, Z, .78f, {1, 1, 1}, .72f); arrow(X, 2.2f + std::sin(time * 5) * .05f, Z, 0x10bdf0, 1.2f);
  if (st == Str("set") && m->sp && m->sp->team == 0) { std::vector<V3> q; for (int i = 0; i < 5; i++) { q = {}; float z0 = 1.6f + i * 1.12f; for (float s : {-1.f, 1.f}) { V3 a{s * .25f, .04f, z0}, b{0, .04f, z0 + .69f}, c{0, .04f, z0 + .41f}, d{s * .25f, .04f, z0 - .28f}; q.insert(q.end(), {a, b, c, a, c, d}); } turned(m->ball->x, m->ball->z, m->sp->aim, q, {1, 1, 1}, .6f * (1 - i * .17f)); } }
  auto I = m->get_inp(); auto b = sim->vb;
  if (st == Str("play") && m->ball->owner == p && p->i) { float ax = I->mag > .25 ? I->x : std::sin(p->rot), az = I->mag > .25 ? I->z : std::cos(p->rot), l = std::hypot(ax, az); if (l == 0) l = 1; auto ch = Ctl::charging(); bool k = ch.key >= 0 && ch.cmd != "shoot"; auto A = m->aimPass(p, ax / l, az / l, k ? ch.v : .15, k ? ch.cmd : std::string("pass"), ch.key >= 0 ? ch.kind : std::string()); float bx = b->x, bz = b->z;
    if (A && tr(A->free)) { /* يدوي: الخط يشير إلى حيث ستذهب الكرة */ float dx = A->x - bx, dz = A->z - bz; lane(bx, bz, std::atan2(dx, dz), std::hypot(dx, dz)); ground(A->x, A->z, .6f, C(HOT), .95f); }
    else if (A && A->m) { passTo = A->m; auto t = sim->vw[A->m->id]; float tx = t->x, tz = t->z, gx = tx, gz = tz; if (A->spot) { gx = A->spot->x; gz = A->spot->z; } /* البينية: الحلقة والخط على المساحة التي اختارها التحليل */ ground(gx, gz, .6f, C(HOT), .95f); lane(bx, bz, std::atan2(gx - bx, gz - bz), std::max(.1f, std::hypot(gx - bx, gz - bz) - .7f));
      if (t->sp > 2.5) { std::vector<V3> q; for (float o : {0.f, .42f, .84f}) for (float s : {-1.f, 1.f}) { V3 a{s * .34f, .04f, o}, B{0, .04f, o + .4f}, c{0, .04f, o + .66f}, d{s * .34f, .04f, o + .26f}; q.insert(q.end(), {a, B, c, a, c, d}); } turned(tx + std::sin((float)t->rot) * 1.6f, tz + std::cos((float)t->rot) * 1.6f, t->rot, q, C(0x17c7c4), .95f); } arrow(tx, 2.2f, tz, 0xffe94a, .9f); } }
  /* في الدفاع: حلقة زرقاء تحت من سيستلم التحكم عند ضغط «تبديل» */
  if (st == Str("play") && Ctl::set == &Ctl::DEF) { if (mk.n-- <= 0) { mk.n = 6; mk.nx = m->nextCtl(0, true); } auto q = mk.nx; if (q && q != p && !tr(q->off)) { auto w = sim->vw[q->id]; ground(w->x, w->z, .6f, C(0x58c7ff), .95f); } }
}
/* ---------- الشاشة ---------- */
std::string clock() { if (m->pens) return "ترجيح"; Num mi = m->get_min(), cap = m->get_cap(), x = std::min(mi, cap); if (mi > cap) return S(cap) + "+" + S(std::ceil(mi - cap)); char b[16]; snprintf(b, sizeof b, "%02d:%02d", (int)x, (int)(std::fmod(x, 1) * 60)); return b; }
static Col kc(int t, bool b = false) { V3 c = R::rgb((b ? Game::kits.k[t]->b : Game::kits.k[t]->a).s()); return {c.x, c.y, c.z, 1}; }
static void radar() {
  bool sm = H <= 480; float w = sm ? 136 : clampf(W * .21f, 130, 190), h = w * 68 / 105, x0 = (W - w) / 2, y0 = H - 8 - h, A = sm ? .75f : .88f, d = m->dir[0] != 0 ? m->dir[0] : 1, u = w / 136; rect(x0, y0, w, h, rgba(0x1f3d22, A)); line(x0, y0, w, h, 0, 1, white(.53f * A)); rect(x0 + w / 2 - .5f, y0, 1, h, white(.53f * A));
  auto P = [&](Num x, Num z, float &X, float &Y) { if (Lens::behind()) { x *= d; z *= d; } X = x0 + (x + 52.5) / 105 * w; Y = y0 + (z + 34) / 68 * h; }; auto me = m->get_ctl();
  for (auto &p : m->pl.v()) { if (tr(p->off)) continue; float X, Y; P(p->x, p->z, X, Y); bool c = p == me, ask = p->team == 0 && p->i && p->call > 0 && !c; float r = (c ? 4 : 2.75f) * u, o = (c || ask ? 1.6f : .6f) * u; disc(X, Y, r + o * .5f, c ? white(A) : ask ? rgba(0xffe94a, A) : rgba(0, .6f * A)); disc(X, Y, r - o * .5f, fade(kc((int)p->team), A)); } float X, Y; P(m->ball->x, m->ball->z, X, Y); disc(X, Y, 2.25f * u, rgba(0xffe94a, A));
}
static bool over(float x, float y, float z, float &X, float &Y) { if (!R::project({x, y, z}, X, Y) || X < -.02f || X > 1.02f || Y < -.02f || Y > 1.02f) return false; X *= W; Y *= H; return true; }
static void tags() {
  auto p = m->get_ctl(); bool on = !Game::kickNow() && p && !tr(p->off) && live(); float X, Y, z = H <= 480 ? 12 : 14;
  if (on) { auto v = sim->vw[p->id]; if (over(v->x, 2.68f, v->z, X, Y)) { text(p->name.s(), X, Y - 5 - z * .62f, BOLD, z, white(), CENTER, 0, .8f); rect(X - 23, Y - 5, 46, 4, rgba(0, .67f)); rect(X - 23, Y - 5, 46 * clampf(p->stam, 0, 1), 4, rgba(0xffe94a)); } if (passTo) { auto t = sim->vw[passTo->id]; if (over(t->x, 2.62f, t->z, X, Y)) text(passTo->name.s(), X, Y - z * .6f, BOLD, z - 1, white(.95f), CENTER, 0, .8f); } }
  auto ch = Ctl::charging(); if (ch.key < 0) return; bool pen = m->state == Str("pen") || !on; X = W / 2; Y = H * .8f; if (!pen) { auto v = sim->vw[p->id]; if (!over(v->x, -.32f, v->z, X, Y)) return; } rect(X - 46, Y - 4.5f, 92, 9, rgba(0, .73f)); rect(X - 46, Y - 4.5f, 92 * ch.v, 9, ch.cmd == "shoot" && ch.v > .9f ? rgba(HOT) : rgba(0x3fd15a)); const char *n = ch.kind == "curve" ? "مقوسة" : ch.kind == "chip" ? "ساقطة" : ch.kind == "low" ? "أرضية" : ch.kind == "power" ? "قوية" : ch.kind == "one" ? "مرّر وانطلق" : ch.kind == ">lob" ? "عالية" : ""; if (*n) text(Ctl::label(n), X, Y - 15, BOLD, 14, white(), CENTER, 0, .8f);
}
bool pauseHit(float x, float y) { return x > W - SR - 60 && y < 56; }
static void score() {
  if (tr(m->cfg->solo)) { auto p = m->get_ctl(); std::string t = "السرعة " + S(p ? std::round(p->sp * 3.6) : 0) + " كم/س، الأهداف " + S(m->score[0]); float w = textW(t, BOLD, 14) + 24; skew(SL + 12, 10, w, 32, 8, rgba(0x1a2350, .92f), rgba(INK, .92f), 3); text(t, SL + 12 + w / 2, 26, BOLD, 14, white()); return; } if (tr(m->cfg->shoot)) return;
  auto A = m->teams[0], B = m->teams[1]; std::string na = A->n.s(), nb = B->n.s(), sc = S(m->score[0]) + " - " + S(m->score[1]), ck = clock(); float wa = std::max(58.f, textW(na, BOLD, 14) + 20), wb = std::max(58.f, textW(nb, BOLD, 14) + 20), ws = textW(sc, TITLE, 21) + 30, wc = std::max(56.f, textW(ck, BOLD, 14) + 20), x = SL + 14, y = 10, h = 32, k = 8, T = wa + ws + wb + wc; (void)A; (void)B;
  shadow(x, y + 3, T, h, 4, 10, rgba(0, .45f)); skew(x, y, T, h, k, rgba(0x1a2350, .96f), rgba(0x0b1026, .96f), 3); skew(x + 1, y + h - 4, wa - 3, 4, 1, kc(0), kc(0)); skew(x + wa + ws, y + h - 4, wb - 2, 4, 1, kc(1), kc(1)); skew(x + wa, y, ws, h, k, rgba(0xf23b4c), rgba(0xb0122c)); skew(x + wa + ws + wb, y, wc, h, k, white(), rgba(0xd5daec), 3);
  text(na, x + wa / 2 + 1, y + h / 2 - 1, BOLD, 14, white()); x += wa; text(sc, x + ws / 2, y + h / 2, TITLE, 21, white()); x += ws; text(nb, x + wb / 2, y + h / 2 - 1, BOLD, 14, white()); x += wb; text(ck, x + wc / 2, y + h / 2, BOLD, 14, rgba(INK));
}
static void pens() { auto P = m->pens; if (!P || !pensOn) return; int n = std::max(5, (int)std::max(P->r[0].len(), P->r[1].len())); float w = std::max({64.f, textW(m->teams[0]->n.s(), BOLD, 14), textW(m->teams[1]->n.s(), BOLD, 14)}), x = SL + 12, y = tr(m->cfg->shoot) ? 10 : 50; grad(x, y, 20 + w + n * 20, 50, rgba(0x1a2350, .95f), rgba(INK, .95f), 6); for (int t = 0; t < 2; t++) { float Y = y + 15 + t * 20; text(m->teams[t]->n.s(), x + 10, Y, BOLD, 14, white(), LEFT); for (int i = 0; i < n; i++) disc(x + 18 + w + i * 20 + 5, Y, 7.5f, i >= P->r[t].len() ? white(.2f) : P->r[t][i] > 0 ? rgba(0x2fc46b) : rgba(HOT)); } }
void draw() {
  Str s = m->state; bool calm = s == Str("goal") || s == Str("goaldone") || s == Str("end"); score(); pens();
  { float x = W - SR - 52, y = 4; skew(x + 1, y + 5, 42, 34, 8, rgba(0x1a2350, .8f), rgba(INK, .8f), 4); rect(x + 15, y + 14, 5, 16, white()); rect(x + 24, y + 14, 5, 16, white()); }
  if (!calm) { if (s != Str("pen") && !m->pens) radar(); tags(); if (!Game::kickNow()) Ctl::draw(); }
  if (ts.a > .02f) { float w = std::min(W * .94f, textW(ts.s, TITLE, 23) + 44), y = 54 - 14 * (1 - ts.a); bool Y_ = ts.tone == 'y', R_ = ts.tone == 'r'; float X = (W - w) / 2, a = ts.a; Col A = Y_ ? rgba(0xffd968, a) : R_ ? rgba(0xf23b4c, a) : rgba(0x1a2350, .95f * a), B = Y_ ? rgba(0xe0a51f, a) : R_ ? rgba(0xb0122c, a) : rgba(INK, .95f * a); skew(X, y, w, 38, 10, A, B, 4); if (!ts.tone) skew(X + w - 14, y, 9, 38, 10, rgba(0xf23b4c, a), rgba(0xb0122c, a)); text(ts.s, W / 2 - (ts.tone ? 0 : 5), y + 19, TITLE, 22, Y_ ? rgba(INK, a) : white(a), CENTER, w - 40); }
  if (big.t >= 0) { float z = clampf(H * .15f, 50, 96), h = z + 20, y = H * .97f - h, t = clampf(big.t / .35f, 0, 1), x = W * (1 - (1 - std::pow(1 - t, 3.f))); float e = clampf((big.t - .12f) / .35f, 0, 1), x1 = W * (1 - (1 - std::pow(1 - e, 3.f))); skew(x + W * .02f, y - 8, W * 1.1f, h, h * .3f, rgba(0xf2c14e), rgba(0xc98a16)); skew(x1 + W * .04f, y, W * 1.1f, h, h * .3f, rgba(0xf23b4c), rgba(0x8f1226)); float X = x1 + W * .94f; X -= text(big.head, X, y + h / 2, TITLE, z, white(), RIGHT) + 26; skew(X + 6, y + h * .2f, 5, h * .6f, 6, white(.6f), white(.6f)); text(big.name, X, y + h / 2 - 14, TITLE, 30, white(), RIGHT, W * .5f); text(big.sub, X, y + h / 2 + 18, BOLD, 17, white(.92f), RIGHT, W * .5f); }
}
void board() { using namespace Ui; begin(R::SCRW, R::SCRH, 1, true); grad(0, 0, 512, 224, rgba(0x141b42), rgba(0x070b1c)); rect(150, 76, 212, 100, rgba(0x8f1226), 10); rect(0, 0, 14, 224, kc(0)); rect(498, 0, 14, 224, kc(1)); std::string a = m->teams[0]->n.s(), b = m->teams[1]->n.s(); text(a, 110, 44, TITLE, 46, white(), CENTER, 180); text(b, 402, 44, TITLE, 46, white(), CENTER, 180); text(S(m->score[0]) + " - " + S(m->score[1]), 256, 128, TITLE, 110, white()); text(clock(), 256, 196, TITLE, 40, rgba(0xffe94a)); end(R::screenFbo()); }
}
