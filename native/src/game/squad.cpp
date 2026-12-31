#include "squad.h"
#include "crew.h"
#include "../assets/body.h"
#include "../assets/pak.h"
#include "../camera/camera.h"
#include "../cinema/cinema.h"
#include "../cinema/recorder.h"
#include "../render/render.h"
using namespace g;
namespace Squad {
static Ref<Animator> an; static std::vector<M3> bR; static std::vector<V3> bP; static Ref<Ent> bv; static float ft = 0;
static Bytes bytes(const char *n) { File f = pakFile(n); return f.p ? Bytes(f.p, f.p + f.n) : Bytes(); } Ref<Ent> ball() { return bv; }
void shape(int i, int v) { auto S = an->st[i]; S->vc = v - 1; S->vb = ""; } /* للفحص: الشكل القادم لحركة اللاعب */
bool init(std::string &err) {
  if (an) return true; Bytes h = bytes("human.bin"), a = bytes("moves.bin"), b = bytes("motion.bin"); if (h.empty() || a.empty() || b.empty()) { err = pakErr; return false; } an = Animator::make(bodyOf(h, a, b)); auto s = an->sk; bR.resize(21); bP.resize(21); for (int k = 0; k < 21; k++) { for (int e = 0; e < 9; e++) bR[k].m[e] = (float)s->bR[k][e]; bP[k] = {(float)s->bP[k][0], (float)s->bP[k][1], (float)s->bP[k][2]}; } return true;
}
static int gs = -1; static Ref<Ent> gp;
void draw(int i, const double (*Rm)[9], const double (*P)[3], V3 root, int mood, float look, float h) { R::pose(i, Rm, P, bR.data(), bP.data(), root, mood, look, h); } void cut() { for (auto &s : an->st.v()) s->t = -9; R::snapCloth = true; } void guest(int s, const Ref<Ent> &p) { gs = s; gp = p; dress(false); }
void dress(bool all) {
  auto kit = [](const Ref<TK> &k) { return R::Kit{k->a.s(), k->b.s(), k->pat.s(), k->sh.s(), k->so.s(), k->num.s()}; }; auto &K = Game::kits; R::Kit q[R::KITS] = {kit(K.k[0]), kit(K.gk[0]), kit(K.k[1]), kit(K.gk[1]), {"#1c1c22", "#e8e14a", "side", "#18181c", "#18181c", "#fff"}, {"#f0761c", "#262b36", "half", "#262b36", "#1b1f28", "#fff"}}; if (all) R::paintKits(q);
  for (int i = 0; i < R::TEAM; i++) { auto p = i < 22 ? i == gs ? gp : m->pl[i] : Ref<Ent>(); auto fill = [&](auto L) { R::Look o; o.head = (int)L->head % R::heads(); o.kit = p ? (int)p->team * 2 + (p->i ? 0 : 1) : 4; o.num = p ? (int)p->num : 0; o.gk = p && !p->i; const float *s = R::headSkin(o.head); V3 b = R::lin(L->boot.s()), a = R::lin(q[o.kit].a); o.tone = L->tone; for (int k = 0; k < 3; k++) { o.skin[k] = s[k] * o.tone; o.id[k] = 1 + (float)L->id[4 + k] * (k == 0 ? .035f : k == 1 ? .03f : .025f); o.boot[k] = (&b.x)[k]; o.shirt[k] = (&a.x)[k]; } o.build = L->build * .009; o.scale = L->h / 171.7; R::dress(i, o); }; if (p) fill(p->look3); else fill(REFEREE); }
  Crew::dress(); for (auto &s : an->st.v()) s->t = -9; ft = 0;
}
static V3 headAt[R::NP]; V3 head(int s) { return headAt[s]; }
void extra(int i, const Ref<MmWish2> &v, float k, float h, V3 &hand, V3 &dir) {
  an->hot.w(i) = 0; float y = an->pose(i, v, Game::time, k); double Rm[21][9], P[21][3]; auto s = an->sk; for (int b = 0; b < 21; b++) { memcpy(Rm[b], s->R[b].v().data(), 72); memcpy(P[b], s->P[b].v().data(), 24); } V3 at{(float)v->x, y, (float)v->z}; draw(i, Rm, P, at, 0, 0, h);
  auto J = [&](const char *n) { int b = s->ix[Str(n)]; return at + V3{(float)P[b][0], (float)P[b][1], (float)P[b][2]} * k; }; hand = J("handR"); dir = norm(hand - J("foreR")); hand = hand + dir * .07f; headAt[i] = J("head");
}
/* من يستعمل مطابقة الحركات الآن: اللاعب الذي تتحكم به، ثم الأقرب إلى الكرة */
static void focus(int own, int n) { if (Game::time < ft && Game::time > ft - 1) return; ft = Game::time + .25f; std::vector<std::pair<float, int>> d; for (int i = 0; i < 23; i++) { auto v = sim->vw[i]; d.push_back({i == own ? -1 : tr(v->off) ? 1e9f : (float)(std::pow(v->x - bv->x, 2) + std::pow(v->z - bv->z, 2)), i}); an->hot.w(i) = 0; } std::sort(d.begin(), d.end()); for (int k = 0; k < std::min(n, 23); k++) an->hot.w(d[k].second) = 1; }
static void card(const Ref<MmWish2> &s, float y) { if (s->an != AN->card) return; float t = s->at; bool two = s->mv > 0, red = two && t > 1.6f; if (!(two ? (t > .4f && t < 1.2f) || (t > 1.7f && t < 2.95f) : t > .32f && t < 2.2f)) return; auto I = an->sk->ix; auto P = an->sk->P[I[Str("handL")]], E = an->sk->P[I[Str("foreL")]]; V3 p{(float)P[0], (float)P[1], (float)P[2]}, d = norm(p - V3{(float)E[0], (float)E[1], (float)E[2]}), c = V3{(float)s->x, y, (float)s->z} + p + d * .17f + V3{0, .03f, 0}, u{std::cos((float)s->rot) * .0425f, 0, -std::sin((float)s->rot) * .0425f}, v{0, .06f, 0}, k = red ? V3{.85f, .12f, .12f} : V3{.97f, .83f, .09f}; R::markTri(false, c - u - v, c + u - v, c + u + v, k, 1); R::markTri(false, c - u - v, c + u + v, c - u + v, k, 1); }
void frame(float h) {
  if (Cinema::poses(h)) return; bv = sim->view(false); if (Cinema::on()) Cinema::place(); auto far = Cinema::gaze(); bool rec = Game::playing && !Cinema::on() && h > 0 && m->state != Str("goaldone") && m->state != Str("end") && !(m->state == Str("goal") && m->st > 2.2); an->ball = far ? far : bv; an->own = bv->owner ? bv->owner->id : -1.; an->calm = m->state == Str("play") || m->state == Str("pen") ? 0. : 1.; auto ctl = m->get_ctl(); focus(ctl ? (int)ctl->id : -1, !tr(Game::opt->mm) ? 0 : Game::opt->high > 0 ? 23 : 8);
  for (int i = 0; i < 23; i++) { auto v = sim->vw[i]; if (tr(v->off) || (tr(v->ref) && m->pens)) { R::hide(i); continue; } Num L = i < 22 ? (i == gs ? gp : m->pl[i])->look3->h : REFEREE->h; float k = L / 171.7, y = an->pose(i, v, Game::time, k); double Rm[21][9], P[21][3]; auto s = an->sk; for (int b = 0; b < 21; b++) { memcpy(Rm[b], s->R[b].v().data(), 72); memcpy(P[b], s->P[b].v().data(), 24); } V3 at{(float)v->x, y, (float)v->z}; int mood = (int)moodOf(m, i < 22 ? m->pl[i] : m->ref, Game::time); float lk = an->st[i]->look == an->st[i]->look ? (float)an->st[i]->look : 0; draw(i, Rm, P, at, mood, lk, h); if (rec) Tape::man(i, Rm, P, at, mood, lk); if (i == 22) card(v, y); } R::snapCloth = false;
  /* دوران الكرة: من لفّها إن كانت حرة، أو من تدحرجها */
  V3 n{(float)bv->x, (float)bv->y, (float)bv->z}, d = n - R::ball; d.y = 0; float l = len(d), w = !bv->owner && bv->wx == bv->wx ? std::sqrt(bv->wx * bv->wx + bv->wy * bv->wy + bv->wz * bv->wz) : 0; if (w > .5f) R::spinBall({(float)bv->wx / w, (float)bv->wy / w, (float)bv->wz / w}, std::min(.9f, w * h)); else if (l > 1e-4f && l < 3) R::spinBall({d.z / l, 0, -d.x / l}, l / .125f * .6f); R::ball = n; R::netBall(n, tr(m->ball->inNet), h); if (rec) Tape::push(h, n, tr(m->ball->inNet), (int)m->ball->kick, m->ball->last ? (int)m->ball->last->id : -1);
}
}
