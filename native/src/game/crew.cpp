#include "crew.h"
#include "squad.h"
#include "../cinema/cinema.h"
#include "../render/render.h"
#include "../render/show.h"
using namespace g;
namespace Crew {
constexpr int LINES = 2, SHOTS = R::NP - R::TEAM - LINES; constexpr float EDGE = 35.4f;
static struct Line { Ref<MmWish2> v; float x = 0, vx = 0, rot = 0, up = -1, hold = 0; int mv = 0; float aim = 0; bool on = false; } ln[LINES];
static struct Photo { Ref<MmWish2> v; float next = 0; } ph[SHOTS]; static int tick = 0;
static float rnd01() { static uint32_t s = 77; s = s * 1664525u + 1013904223u; return (s >> 8) / 16777216.f; }
static Ref<MmWish2> blank() { auto v = mk<MmWish2>(); v->x = v->z = v->rot = v->sp = v->ph = v->an = v->mv = v->at = v->vx = v->vz = v->cd = v->dive = v->stun = v->foot = v->lean = v->gd = v->call = v->hurt = 0; v->side = 1; v->dy = 1; v->i = 5; v->team = 0; v->look = v->off = v->ref = false; return v; }
void dress() {
  for (int k = 0; k < LINES + SHOTS; k++) { R::Look o; bool f = k < LINES; o.head = (k * 5 + 7) % R::heads(); o.kit = f ? 4 : 5; o.num = 0; const float *s = R::headSkin(o.head); V3 b = R::lin(f ? "#101010" : "#2b2f38"), a = R::lin(f ? "#1c1c22" : "#c85a12"); o.tone = 1; for (int e = 0; e < 3; e++) { o.skin[e] = s[e]; o.id[e] = 1; o.boot[e] = (&b.x)[e]; o.shirt[e] = (&a.x)[e]; } o.build = f ? 0 : .01f * (k % 4 - 1); o.scale = 1.02f + .012f * (k % 5); R::dress(R::TEAM + k, o); }
  for (int k = 0; k < LINES; k++) { ln[k] = {}; ln[k].v = blank(); ln[k].v->id = R::TEAM + k; ln[k].x = k ? -25 : 25; ln[k].rot = k ? 3.14159f : 0; }
  for (int k = 0; k < SHOTS; k++) { auto v = ph[k].v = blank(); int s = k & 1 ? -1 : 1, q = k >> 1; v->id = R::TEAM + LINES + k; v->x = s * (56.3 + .25 * (q & 1)); v->z = (q & 1 ? -1 : 1) * (9.5 + (q >> 1) * 5.5 + (k % 3) * .7); v->rot = std::atan2(-v->x * .8, -v->z * .3); v->an = AN->party; v->mv = 21; }
}
void event(const std::string &e, const Ref<Ev> &d) {
  if (e == "dead" && !tr(m->cfg->solo)) { auto L = &ln[m->ball->x > 0 ? 0 : 1]; auto i = d->info; float s = m->dir[(int)d->team]; if (i && tr(i->offside)) { L->up = 0; L->hold = 2.6f; L->mv = 4; L->aim = L == ln ? 0 : 3.14159f; } else if (d->type == Str("throw")) { L->up = 0; L->hold = 1.5f; L->mv = 3; L->aim = std::atan2(s, L == ln ? .35f : -.35f); } else if (d->type == Str("corner") || d->type == Str("goalkick")) { L->up = 0; L->hold = 1.3f; L->mv = 3; L->aim = std::atan2(m->ball->x > 0 ? .8f : -.8f, L == ln ? .6f : -.6f); } }
}
/* الراية: عصا وقماشها مربعان أحمر وأصفر، تتموج مع الحركة */
static void flag(V3 h, V3 d, float sp) {
  V3 a = h + d * -.06f, b = h + d * .5f, s = norm(cross(d, V3{0, 1, 0}) + V3{.001f, 0, 0}); V3 w = norm(cross(s, d)); auto quad = [](V3 p, V3 q, V3 r, V3 t, V3 c) { R::markTri(false, p, q, r, c, 1); R::markTri(false, p, r, t, c, 1); }; float l = R::lightMode == 2 ? .8f : .92f; quad(a + s * .008f, b + s * .008f, b - s * .008f, a - s * .008f, V3{.12f, .12f, .13f}); quad(a + w * .008f, b + w * .008f, b - w * .008f, a - w * .008f, V3{.16f, .16f, .17f});
  V3 D = std::fabs(d.y) > .5f ? norm(V3{s.x, -.12f, s.z}) : V3{0, -1, 0}; auto P = [&](float u, float v) { return h + d * (.18f + .31f * v) + D * (.34f * u) + s * (std::sin(Game::time * (6 + sp) + u * 5) * .035f * u); }; for (int i = 0; i < 4; i++) for (int j = 0; j < 2; j++) quad(P(i / 4.f, j / 2.f), P((i + 1) / 4.f, j / 2.f), P((i + 1) / 4.f, (j + 1) / 2.f), P(i / 4.f, (j + 1) / 2.f), ((i > 1) ^ (j > 0) ? V3{.98f, .82f, .1f} : V3{.9f, .13f, .1f}) * l);
}
static void camera(V3 p, float rot) {
  V3 f{std::sin(rot), 0, std::cos(rot)}, r{f.z, 0, -f.x}, u{0, 1, 0}; auto box = [&](V3 c, float a, float b, float d, V3 k) { V3 X = r * a, Y = u * b, Z = f * d; auto q = [&](V3 n, V3 s, V3 t, float l) { R::markTri(false, c + n - s - t, c + n + s - t, c + n + s + t, k * l, 1); R::markTri(false, c + n - s - t, c + n + s + t, c + n - s + t, k * l, 1); }; q(Z, X, Y, .8f); q(Z * -1.f, X, Y, .6f); q(X, Z, Y, .7f); q(X * -1.f, Z, Y, .7f); q(Y, X, Z, 1.3f); q(Y * -1.f, X, Z, .4f); }; box(p, .075f, .055f, .04f, {.07f, .07f, .08f}); box(p + f * .12f, .042f, .042f, .1f, R::ql.high && ((int)(rot * 100) & 1) ? V3{.75f, .74f, .7f} : V3{.09f, .09f, .1f}); }
static void line(Line &L, int k, float h) {
  int s = k ? -1 : 1; bool hide = tr(m->cfg->solo) || tr(m->cfg->shoot) || m->pens || (Cinema::on() && Cinema::now() != Cinema::REPLAY); if (hide) { R::hide(R::TEAM + k); L.on = false; return; }
  /* خط التسلل: ثاني آخر مدافع أو الكرة، أيهما أقرب إلى خط المرمى */
  float a = -99, b = -99, to; for (auto &p : m->pl.v()) if (!tr(p->off) && m->dir[(int)p->team] == -s) { float x = p->x * s; if (x > a) { b = a; a = x; } else b = std::max(b, x); } to = clampf(std::max(b, (float)m->ball->x * s), 0, 52); if (m->state == Str("goal") || m->state == Str("goaldone")) to = std::max(6.f, 40 - (float)m->st * 6);
  bool busy = L.up >= 0; float e = to * s - L.x, want = busy ? 0 : std::fabs(e) < .35f ? 0 : clampf(e * 1.9f, -7.2f, 7.2f); L.vx += clampf(want - L.vx, -9 * h, 9 * h); if (!L.on) { L.x = to * s; L.vx = 0; L.on = true; } L.x += L.vx * h; float sp = std::fabs(L.vx), face = busy ? L.aim : sp > 3 ? (L.vx > 0 ? 1.5708f : -1.5708f) : k ? 3.14159f : 0, d = std::remainder(face - L.rot, 6.2831853f); L.rot += clampf(d, -7 * h, 7 * h);
  auto v = L.v; v->x = L.x; v->z = k ? EDGE : -EDGE; v->rot = L.rot; v->sp = sp; v->vx = L.vx; v->vz = 0; v->ws = sp; v->wx = L.vx < 0 ? -1 : 1; v->wz = 0; v->ph = v->ph + sp * h * 6.2832f / (1.1f + sp * .28f); if (busy) { L.up += h; v->an = AN->sig; v->mv = L.mv; v->at = std::min(L.up, L.up > L.hold ? 1.2f + (L.up - L.hold) : L.mv == 4 ? 1.2f : 1.5f); if (L.up > L.hold + .8f) L.up = -1; } else { v->an = v->at = 0; }
  V3 hand, dir; Squad::extra(R::TEAM + k, v, 1.03f, h, hand, dir); flag(hand, dir, sp);
}
void frame(float h) {
  tick++; for (int k = 0; k < LINES; k++) line(ln[k], k, h);
  Str st = m->state; bool hot = st == Str("goal") || st == Str("goaldone"); float near = std::max(0.f, (float)std::fabs(m->ball->x) - 34) / 18; int show = R::ql.high ? SHOTS : SHOTS / 2;
  for (int k = 0; k < SHOTS; k++) { auto &P = ph[k]; auto v = P.v; int slot = R::TEAM + LINES + k; if (k >= show || tr(m->cfg->solo)) { R::hide(slot); continue; }
    /* يوجّه عدسته إلى الكرة. وضعيته تُحسب كل أربع لقطات: لا يتحرك إلا قليلاً */
    static V3 at[SHOTS]; auto g = m->gl; bool who = hot && g && g->p; float tx = who ? (float)g->p->x : (float)m->ball->x, tz = who ? (float)g->p->z : (float)m->ball->z, a = std::atan2(tx - (float)v->x, tz - (float)v->z), d = std::remainder(a - (float)v->rot, 6.2831853f); v->rot = v->rot + clampf(d, -1.6f * h, 1.6f * h); v->at = Game::time + k * 1.7;
    if (h > 0 && ((tick + k) & 3) == 0) { V3 hand, dir; Squad::extra(slot, v, 1, h * 4, hand, dir); V3 f{std::sin((float)v->rot), 0, std::cos((float)v->rot)}; at[k] = Squad::head(slot) + f * .19f + V3{0, .06f, 0}; }
    if (at[k].y > .1f) camera(at[k], (float)v->rot); if (h > 0 && (P.next -= h) < 0) { P.next = hot ? .18f + rnd01() * 1.1f : near > .3f ? 1.2f + rnd01() * 4 : 5 + rnd01() * 12; if (at[k].y > .1f && (hot || near > .3f)) R::flash(at[k] + V3{0, .1f, 0}, hot ? 1.1f : .7f); } }
}
}
