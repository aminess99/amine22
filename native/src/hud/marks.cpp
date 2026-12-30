/* العلامات في الملعب: حلقة اللاعب، وخط التمرير حسب نوعه، وأسهم من يجري إلى مساحة */
#include "../camera/camera.h"
#include "hud.h"
#include "../controls/controls.h"
#include "../render/render.h"
using namespace g; using namespace Ui;
namespace Hud {
static const unsigned HOT = 0xe5322d, INK = 0x0b1026, BLUE = 0x2ea6ff;
static Ref<Ent> passTo; static struct { Ref<Ent> p, nx; float x = 0, z = 0, fx = 0, fz = 0, t0 = 0, t = 1; int n = 0; } mk;
Ref<Ent> passMate() { return passTo; }
static bool live() { Str s = m->state; return s == Str("play") || s == Str("set") || s == Str("dead"); } static V3 C(unsigned h) { Col c = rgba(h); return {c.r, c.g, c.b}; }
static void turned(float x, float z, float rot, const std::vector<V3> &q, V3 col, float a) { float s = std::sin(rot), c = std::cos(rot); auto P = [&](V3 v) { return V3{x + v.x * c + v.z * s, v.y, z - v.x * s + v.z * c}; }; for (size_t i = 0; i + 2 < q.size(); i += 3) R::markTri(false, P(q[i]), P(q[i + 1]), P(q[i + 2]), col, a); }
/* مثلث يواجه الكاميرا فوق اللاعب، بإطار داكن */
static void arrow(float x, float y, float z, unsigned col, float k) { auto T = [&](float s, float dy, V3 c, float a) { V3 o = V3{x, y, z} + R::cam.y * (dy * k); R::markTri(true, o + R::cam.x * (-.27f * s) + R::cam.y * (.34f * s), o + R::cam.y * (-.12f * s), o + R::cam.x * (.27f * s) + R::cam.y * (.34f * s), c, a); }; T(1.28f * k, -.035f, C(INK), .75f); T(k, 0, C(col), 1); }
static void ground(float x, float z, float r, V3 c, float a) { R::markRing(false, {x, .03f, z}, {1, 0, 0}, {0, 0, 1}, r, r + .13f, c, a); }
/* تمريرة عادية: خط واحد. بينية: خطان ورأس سهم. عالية: قوس في الهواء وعلامة سقوط */
static void strip(float x, float z, float rot, float l, float o, float w, float a) { turned(x, z, rot, {{o - w, .035f, .04f * l}, {o + w, .035f, .04f * l}, {o + w, .035f, l}, {o - w, .035f, .04f * l}, {o + w, .035f, l}, {o - w, .035f, l}}, {1, 1, 1}, a); }
static void lane2(float x, float z, float rot, float l) { for (float s : {-1.f, 1.f}) strip(x, z, rot, l - .55f, s * .21f, .085f, .5f); turned(x, z, rot, {{-.46f, .036f, l - .6f}, {.46f, .036f, l - .6f}, {0, .036f, l + .05f}}, {1, 1, 1}, .62f); }
static void arc(float x, float z, float gx, float gz) { float l = std::hypot(gx - x, gz - z), H = clampf(l * .17f, 1.2f, 6.5f); const int N = 26; auto P = [&](float u) { return V3{x + (gx - x) * u, .12f + 4 * H * u * (1 - u), z + (gz - z) * u}; }; for (int i = 0; i < N; i++) { if (i % 2) continue; float u = i / (float)N, v = (i + 1.25f) / N; V3 a = P(u), b = P(std::min(1.f, v)), n = norm(cross(b - a, R::cam.p - a)) * (.07f + .05f * u); float al = .35f + .45f * u; R::markTri(false, a - n, a + n, b + n, {1, 1, 1}, al); R::markTri(false, a - n, b + n, b - n, {1, 1, 1}, al); }
  float q = std::fmod(Game::time * 1.1f, 1.f); ground(gx, gz, .28f, {1, 1, 1}, .9f); ground(gx, gz, 1.05f, {1, 1, 1}, .8f); ground(gx, gz, .35f + q * .7f, {1, 1, 1}, .7f * (1 - q)); for (int k = 0; k < 4; k++) turned(gx, gz, k * 1.5708f + .785f, {{-.13f, .036f, 1.32f}, {.13f, .036f, 1.32f}, {0, .036f, 1.02f}}, {1, 1, 1}, .85f); }
/* أسهم زرقاء على العشب أمام من يجري: تتحرك مع اتجاه جريه */
static void chevrons(float x, float z, float rot, unsigned c, float a) { float f = std::fmod(Game::time * 1.6f, 1.f); for (int i = 0; i < 3; i++) { float o = i * .52f, k = a * (.45f + .55f * std::max(0.f, 1 - std::fabs(f * 3 - i - .5f))); std::vector<V3> q; for (float s : {-1.f, 1.f}) { V3 A{s * .4f, .04f, o}, B{0, .04f, o + .42f}, D{0, .04f, o + .7f}, E{s * .4f, .04f, o + .28f}; q.insert(q.end(), {A, B, D, A, D, E}); } turned(x + std::sin(rot) * 1.3f, z + std::cos(rot) * 1.3f, rot, q, C(c), k); } }
static void lane(float x, float z, float rot, float l) { turned(x, z, rot, {{-.2f, .035f, .04f * l}, {.2f, .035f, .04f * l}, {.2f, .035f, l}, {-.2f, .035f, .04f * l}, {.2f, .035f, l}, {-.2f, .035f, l}}, {1, 1, 1}, .34f); }
void marks() {
  passTo = nullptr; if (!Game::playing || Game::kickNow()) return; auto p = m->get_ctl(); Str st = m->state;
  if (st == Str("pen")) { auto Q = m->pen; if (Q && tr(Q->human) && Q->ph != Str("fly") && Q->ph != Str("done")) { float s = Q->s; V3 o{52.5f * s, (float)Q->ay, (float)(Q->az * Q->s)}; R::markRing(true, o, {0, 0, 1}, {0, 1, 0}, .24f, .34f, C(0xffe94a), 1, 28); R::markRing(true, o, {0, 0, 1}, {0, 1, 0}, 0, .07f, C(0xff3b30), 1, 16); } return; }
  if (!p || tr(p->off) || !live() || m->ref->an == AN->card) return; auto v = sim->vw[p->id]; float time = Game::time;
  /* عند التبديل تنزلق العلامة إلى اللاعب الجديد بدل أن تقفز */
  if (mk.p != p) { mk.fx = mk.x; mk.fz = mk.z; mk.t = mk.p && st == Str("play") && std::hypot(mk.fx - v->x, mk.fz - v->z) < 45 ? 0 : 1; mk.t0 = time; mk.p = p; } if (mk.t < 1) mk.t = std::min(1.f, (time - mk.t0) / .18f); float e = 1 - std::pow(1 - mk.t, 3.f), X = v->x + (mk.t < 1 ? (mk.fx - v->x) * (1 - e) : 0), Z = v->z + (mk.t < 1 ? (mk.fz - v->z) * (1 - e) : 0); mk.x = X; mk.z = Z;
  static float sprint = 0; { bool on = st == Str("play") && (p->dash > 0 || (tr(m->get_inp()->sprint) && p->sp > 3.5)); sprint += ((on ? 1 : 0) - sprint) * .2f; V3 w{1, 1, 1}, c = w + (C(BLUE) - w) * sprint; ground(X, Z, .78f, c, .72f + .2f * sprint); if (sprint > .05f) { ground(X, Z, .95f, c, .4f * sprint); ground(X, Z, 1.12f, c, .16f * sprint); } } if (!Lens::aiming()) arrow(X, 2.2f + std::sin(time * 5) * .05f, Z, 0x10bdf0, 1.2f);
  if (st == Str("set") && m->sp && m->sp->team == 0) { std::vector<V3> q; int n = Lens::aiming() ? 9 : 5; for (int i = 0; i < n; i++) { q = {}; float z0 = 1.6f + i * 1.12f; for (float s : {-1.f, 1.f}) { V3 a{s * .25f, .04f, z0}, b{0, .04f, z0 + .69f}, c{0, .04f, z0 + .41f}, d{s * .25f, .04f, z0 - .28f}; q.insert(q.end(), {a, b, c, a, c, d}); } turned(m->ball->x, m->ball->z, m->sp->aim, q, {1, 1, 1}, .6f * (1 - i * .85f / n)); }
    /* عمود التصويب: أين تعبر الكرة خط المرمى */
    if (Lens::aiming()) { float a = m->sp->aim, gx = 52.5f * (float)m->dir[0] - (float)m->ball->x, sn = std::sin(a), D = gx * sn > 0 ? std::min(gx / sn, 60.f) : 60; for (int i = 0; i < 2; i++) { float w = i ? .05f : .24f; V3 A{-w, .02f, D}, B{w, .02f, D}, T{w, 2.44f, D}, K{-w, 2.44f, D}; turned(m->ball->x, m->ball->z, m->sp->aim, {A, B, T, A, T, K}, i ? V3{1, 1, 1} : C(0x10bdf0), i ? .9f : .45f); } } }
  auto I = m->get_inp(); auto b = sim->vb;
  if (st == Str("play") && m->ball->owner == p && p->i) { float ax = I->mag > .25 ? I->x : std::sin(p->rot), az = I->mag > .25 ? I->z : std::cos(p->rot), l = std::hypot(ax, az); if (l == 0) l = 1; auto ch = Ctl::charging(); bool k = ch.key >= 0 && ch.cmd != "shoot"; auto A = m->aimPass(p, ax / l, az / l, k ? ch.v : .15, k ? ch.cmd : std::string("pass"), ch.key >= 0 ? ch.kind : std::string()); float bx = b->x, bz = b->z; std::string how = k ? ch.cmd : "pass"; bool high = how == "lob" ? ch.kind != "low" : how == "through" && ch.kind == "chip"; auto draw = [&](float x0, float z0, float x1, float z1, float gap) { float l = std::hypot(x1 - x0, z1 - z0), a = std::atan2(x1 - x0, z1 - z0); if (high) { arc(x0, z0, x1, z1); return; } ground(x1, z1, .6f, C(HOT), .95f); l = std::max(.1f, l - gap); if (how == "through") lane2(x0, z0, a, l); else lane(x0, z0, a, l); };
    if (A && tr(A->free)) { /* يدوي: الخط يشير إلى حيث ستذهب الكرة */ float dx = A->x - bx, dz = A->z - bz; draw(bx, bz, (float)A->x, (float)A->z, 0); }
    else if (A && A->m) { passTo = A->m; auto t = sim->vw[A->m->id]; float tx = t->x, tz = t->z, gx = tx, gz = tz; if (A->spot) { gx = A->spot->x; gz = A->spot->z; } /* البينية: الحلقة والخط على المساحة التي اختارها التحليل */ draw(bx, bz, gx, gz, .7f);
      arrow(tx, 2.2f, tz, 0xffe94a, .9f); } }
  /* الكرة معنا: كل زميل يجري إلى مساحة جيدة تسبقه أسهم زرقاء */
  if (st == Str("play") && m->ball->lastTeam == 0 && (!m->ball->owner || m->ball->owner->team == 0)) { static float glow[11] = {}; float s = m->dir[0]; for (int i = 1; i < 11; i++) { auto q = m->pl[i]; auto w = sim->vw[i]; bool good = !tr(q->off) && q != p && !(q->an > 0) && w->sp > 3.4 && (q->run > 0 || q->call > 0 || q == passTo) && w->vx * s > -1.5; glow[i] += ((good ? 1 : 0) - glow[i]) * .12f; if (glow[i] > .06f && !tr(q->off)) chevrons((float)w->x, (float)w->z, std::atan2((float)w->vx, (float)w->vz), q == passTo ? 0x17c7c4 : BLUE, .9f * glow[i]); } }
  /* في الدفاع: حلقة زرقاء تحت من سيستلم التحكم عند ضغط «تبديل» */
  if (st == Str("play") && Ctl::set == &Ctl::DEF) { if (mk.n-- <= 0) { mk.n = 6; mk.nx = m->nextCtl(0, true); } auto q = mk.nx; if (q && q != p && !tr(q->off)) { auto w = sim->vw[q->id]; ground(w->x, w->z, .6f, C(0x58c7ff), .95f); } }
}
}
