/* 1. playShot كاميرا اللعب: نقطة تركيز مخمّدة تتبع حامل الكرة، وتكبير حسب المرمى وانتشار اللعب
   2. shotOf   أي لقطة الآن: لعب، بداية، ركلة، احتفال، بطاقة، خلفية القائمة
   3. frame    الانتقال: الموضع خطي والدوران كروي */
#include "camera.h"
#include "../json.h"
#include "../render/render.h"
using namespace g; using Game::opt;
namespace Lens {
Dict<Ref<Pre>> presets; static Ref<MmWish2> seen(const Ref<Ent> &p) { return sim->vw[p->id]; } float aspect = 2; const float RAD_ = .0174532925f;
/* المخصصة: كاميرا أصلية مع الأرقام التي غيّرها اللاعب */
static const Pre &custom() { static Pre C; C = *presets[presets.has(opt->camBase) ? opt->camBase : Str("wide")]; auto T = TUNE->cam->sliders; auto v = [&](const char *k, Num &o, auto q) { if (!opt->camc.has(k)) return; Num x = opt->camc[k]; if (x == x) o = std::clamp(x, q->_0, q->_1); }; v("h", C.h, T->h); v("d", C.d, T->d); v("a", C.a, T->a); v("fov", C.fov, T->fov); v("zoom", C.zoom, T->zoom); v("follow", C.follow, T->follow); v("smooth", C.smooth, T->smooth); return C; }
const Pre &cfg() { if (opt->cam == Str("custom")) return custom(); return *(presets.has(opt->cam) ? presets[opt->cam] : presets[Str("wide")]); } bool behind() { return cfg().view == Str("goal"); }
static float ease(float x) { x = clampf(x, 0, 1); return x * x * x * (x * (x * 6 - 15) + 10); } static float cl(float v, float a, float b) { return clampf(v, a, b); }
/* نابض حرج التخميد: يصل بلا اهتزاز ولا تجاوز */
struct Sp { float x = 0, v = 0; }; static float spring(Sp &s, float to, float T, float h) { float w = 2 / std::max(.02f, T), x = w * h, e = 1 / (1 + x + .48f * x * x + .235f * x * x * x), d = s.x - to, t = (s.v + w * d) * h; s.v = (s.v - w * t) * e; s.x = to + (d + t) * e; return s.x; }
static struct { float ax = 0, az = 0; Sp x, z, s{1, 0}, q, l, c; } fo;
/* دوران الكاميرا من محاورها وإليها */
static Q4 look(V3 p, V3 l) { V3 z = norm(p - l), x = norm(cross({0, 1, 0}, z)), y = cross(z, x); float a = x.x, b = y.x, c = z.x, d = x.y, e = y.y, f = z.y, g = x.z, h = y.z, i = z.z, t = a + e + i, s; if (t > 0) { s = .5f / std::sqrt(t + 1); return {(h - f) * s, (c - g) * s, (d - b) * s, .25f / s}; } if (a > e && a > i) { s = 2 * std::sqrt(1 + a - e - i); return {.25f * s, (b + d) / s, (c + g) / s, (h - f) / s}; } if (e > i) { s = 2 * std::sqrt(1 + e - a - i); return {(b + d) / s, .25f * s, (f + h) / s, (c - g) / s}; } s = 2 * std::sqrt(1 + i - a - e); return {(c + g) / s, (f + h) / s, .25f * s, (d - b) / s}; }
static Q4 slerp(Q4 a, Q4 b, float k) { float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; if (d < 0) { b = {-b.x, -b.y, -b.z, -b.w}; d = -d; } if (d > .9995f) return nlerp(a, b, k); float t = std::acos(d), s = std::sin(t), p = std::sin((1 - k) * t) / s, q = std::sin(k * t) / s; return {a.x * p + b.x * q, a.y * p + b.y * q, a.z * p + b.z * q, a.w * p + b.w * q}; }
static V3 lerp(V3 a, V3 b, float k) { return a + (b - a) * k; } static float dist(V3 a, V3 b) { return len(a - b); }
/* أبعد مكان تقف فيه الكاميرا بهذا الارتفاع دون أن تدخل المدرج، مع اقتراب ناعم من الحد */
static float standR(float y) { return y < 14.8f ? std::max(0.f, (y - 3.4f) / .76f) : std::min(26.f, 15 + (y - 14.8f) / .78f); } static float soft(float x, float m, float k = 7) { return x < m - k ? x : m - k * std::exp(-(x - m + k) / k); }
static V3 clearOf(V3 P) { const float hx = 60, hz = 41, R = 10; float r = standR(P.y) - .4f, z = P.z < 0 ? -1.f : 1.f, x = P.x < 0 ? -1.f : 1.f, X = std::fabs(P.x) - hx + R, Z = std::fabs(P.z) - hz + R; if (X > 0 && Z > 0) { float l = std::hypot(X, Z), k = soft(l, R + r) / l; P.x = x * (hx - R + X * k); P.z = z * (hz - R + Z * k); } else { P.z = z * soft(std::fabs(P.z), hz + r); P.x = x * soft(std::fabs(P.x), hx + r); } P.y = cl(P.y, 1.2f, 31); return P; }
static float segDist2(V3 o, V3 d, V3 a, V3 b) { V3 u = b - a, w = o - a; float B = dot(d, u), C = dot(u, u), D = dot(d, w), E = dot(u, w), k = C - B * B, t = k > 1e-6f ? cl((E - B * D) / k, 0, 1) : 0, s = std::max(0.f, B * t - D); V3 q = o + d * s - (a + u * t); return dot(q, q); }
/* هل يقف لاعب بين العدسة والكرة وهو قريب منها؟ شعاع ضد كبسولة كل لاعب */
static bool hidden(V3 P, const Ref<Ent> &b) {
  V3 d{(float)b->x - P.x, (float)std::max(.2, b->y) - P.y, (float)b->z - P.z}; float L = len(d); d = d * (1 / std::max(L, .001f)); for (auto &p : sim->vw.v()) { if (tr(p->off) || isU(p->id) || (b->owner && b->owner->id == p->id)) continue; float dx = p->x - P.x, dz = p->z - P.z; if (dx * dx + dz * dz > 256 || std::hypot(p->x - b->x, p->z - b->z) < 1.2) continue; if (segDist2(P, d, {(float)p->x, .2f, (float)p->z}, {(float)p->x, 1.75f, (float)p->z}) < .2f && std::hypot(dx, dz) < L) return true; } return false;
}
struct Shot { std::string key; V3 P, L; float fov = 32, k = 0; }; static Shot play_;
static void playShot(float h, const Ref<Ent> &b, bool snap) {
  const Pre &C = cfg(); auto U = TUNE->cam; auto o = m->ball->owner; bool goal = behind(); float d = m->dir[0] ? (float)m->dir[0] : 1, tx, tz, bx = b->x, bz = b->z;
  if (o) { auto p = seen(o); float s = m->dir[o->team]; tx = p->x * .7 + bx * .3 + (goal ? 0 : s * U->lead * std::min(1., .45 + p->sp / 12)); tz = p->z * .7 + bz * .3; }
  else { auto z0 = [](Num v) { return v == v ? (float)v : 0.f; }; tx = bx + cl(z0(b->vx) * U->ballLead, -7, 7); tz = bz + cl(z0(b->vz) * U->ballLead * .5, -3, 3); /* تمريرة في الطريق: تميل الكاميرا نحو من سيستلمها */ auto T = m->ball->target ? m->ball->target : m->get_ctl() && m->ball->lastTeam == 0 ? m->get_ctl() : Ref<Ent>(); if (T && !tr(T->off) && m->state == Str("play")) { auto p = seen(T); tx += cl((p->x - bx) * U->toward, -9, 9); tz += cl((p->z - bz) * U->toward, -10, 10); } }
  bool drill = m->cfg->drill == Str("corner") && m->state == Str("set"); if (drill) { tx = (bx > 0 ? 1 : -1) * 41.f; tz = bz * (bz > 0 ? .8f : .45f); } /* تمرين الركنية: المنفّذ وزملاؤه أمام المرمى في صورة واحدة */
  tx = cl(tx, -47, 47); tz = cl(tz, -33, 33);
  /* انتشار اللعب: هل يظهر حامل الكرة ومن حوله؟ */
  float asp = aspect, fov = C.fov * RAD_, Rr = std::hypot(C.h, C.d) / C.zoom, half = std::tan(fov / 2) * asp * Rr, c = goal ? fo.z.x : fo.x.x, need = std::fabs((goal ? bz : bx) - c) + 4, corner = m->state == Str("set") && m->sp && m->sp->type == Str("corner") ? 2 : 0; std::vector<std::pair<float, float>> near;
  for (auto &p : sim->vw.v()) { if (tr(p->off) || tr(p->ref) || isU(p->id)) continue; float e = std::hypot(p->x - bx, p->z - bz), K = goal ? p->z : p->x; if ((m->get_ctl() && p->id == m->get_ctl()->id && e < 34) || (m->ball->target && m->ball->target->id == p->id)) need = std::max(need, std::fabs(K - c) + 3); else if (e < 24) near.push_back({e, std::fabs(K - c)}); }
  std::sort(near.begin(), near.end()); for (int i = 0; i < std::min((int)U->crowd, (int)near.size()); i++) need = std::max(need, near[i].second + 2.5f);
  float q0 = cl((std::fabs(tx) - U->boxFrom) / (U->boxFull - U->boxFrom), 0, 1) * (1 - .45f * cl((std::fabs(tz) - 16) / 16, 0, 1)), sp = cl(need / (U->seen * half), .92f, U->maxOut), S0 = 1 + (sp - 1) * C.spread; if (!o && b->y > 3) S0 = std::max(S0, 1 + .12f * (float)C.spread); S0 = std::max(S0 * (1 - (float)C.box * q0), .62f); if (drill) S0 = bz > 0 ? 1.22f : 1.16f;
  if (snap) { fo.ax = tx; fo.az = tz; fo.x = {tx}; fo.z = {tz}; fo.s = {S0}; fo.q = {q0}; fo.l = {}; fo.c = {corner}; }
  else { float T = 2 / C.follow, a = 1 - std::exp(-h / (.015f + (float)C.smooth * .3f)); fo.ax += (tx - fo.ax) * a; fo.az += (tz - fo.az) * a; spring(fo.x, fo.ax, T, h); spring(fo.z, fo.az, T * 1.15f, h); spring(fo.s, S0, (S0 > fo.s.x ? U->zoomOut : U->zoomIn) * (.7 + C.smooth), h); spring(fo.q, q0, .9f, h); spring(fo.c, corner, .8f, h); }
  float fx = fo.x.x, fz = fo.z.x, S = fo.s.x, D = C.d * S / C.zoom, H = C.h * std::pow(S, .85f) / C.zoom, set = fo.c.x, f = fov; V3 P, L;
  if (goal) { float w = std::sin(C.a * RAD_) * .7f; P = {fx - d * D, H + set, fz * ((float)C.track - .04f) + fz * w}; L = {fx + d * D * .3f, 0, fz * ((float)C.track + .04f)}; }
  else { float w = cl(fx / 45, -1, 1), an = C.a * RAD_ * w * std::sqrt(std::fabs(w)), lo = std::max(0.f, fz - 4), z = fz * C.track + lo * lo / (lo + 9) * (1 - C.track) * 1.5f, x = fx * (1 - C.pan), far = fx * C.pan; P = {x - std::sin(an) * D, H + set, z + std::cos(an) * D}; L = {fx + std::sin(an) * D * .1f, 0, z - (float)U->tilt * D}; if (C.pan > 0) f = 2 * std::atan(std::tan(f / 2) * std::pow(std::hypot(D, H) / std::sqrt(D * D + H * H + far * far), .75f)); }
  { V3 q{fx, 0, L.z}; float D0 = dist(P, q); P = clearOf(P); f = 2 * std::atan(std::tan(f / 2) * std::pow(std::max(1.f, D0 / dist(P, q)), .6f)); } float hid = m->state == Str("play") && hidden(P, b) ? 1 : 0; spring(fo.l, hid * U->lift, .55f, h); if (fo.l.x > .01f) P.y += fo.l.x; play_ = {"play", P, L, f / RAD_, 0};
}
static std::string dipK; static float dipT = 0, dip_ = 0; float dipIn = .16f, freeIn = .9f; float dip() { return dip_ * dip_ * (3 - 2 * dip_); }
/* قبل ترتيب اللاعبين لضربة ثابتة بلحظة: تعتيم يكتمل عند الترتيب ثم ينفتح على اللقطة الجديدة */ static float cover_ = 0; void cover() { cover_ = .7f; }
static bool snap_ = true, has_ = false; static bool party = false; static Sp partyS;
static struct { std::string key; float t = 1, dur = 0, fov = 32; V3 tp, tl, vp; Q4 q; struct { V3 p, v, c; Q4 q; float fov = 32, d = 30, a0 = 0, R0 = 0, turn = 0; } F; } rig; static V3 cp, cL;
void snap() { snap_ = true; } float focusDist() { return dist(cp, cL); }
Manual hand; float goalAt = 2, lossAt = 4.1f, freeBack = 6.2f, freeUp = 2.5f, freeFov = 40, freeStay = 1.1f;
/* الضربة الحرة القريبة لفريقك: من خلف المنفّذ نحو المرمى، وتبقى لحظة بعد التسديد لترى الكرة فوق الحائط */
static struct { bool on = false; float t = 0; V3 b, d; } fk;
bool aiming() { return fk.on; }
void stick(float x, float y, float &X, float &Z) { if (fk.on) { V3 r = R::cam.x, f = R::cam.z * -1.f; float l = std::max(.01f, std::hypot(f.x, f.z)); X = r.x * x - f.x / l * y; Z = r.z * x - f.z / l * y; return; } float d = m->dir[0] != 0 ? (float)m->dir[0] : 1; if (behind()) { X = -y * d; Z = x * d; } else { X = x; Z = y; } }
static bool freeShot(float h) { Str s = m->state; auto S = m->sp; if (s == Str("set") && S && S->type == Str("freekick") && S->team == 0 && tr(m->hum(0)) && !tr(S->quick)) { float gx = 52.5f * (float)m->dir[0] - (float)m->ball->x, gz = -(float)m->ball->z, D = std::hypot(gx, gz); if (D < 38) { float a = S->aim; fk = {true, 0, {(float)m->ball->x, 0, (float)m->ball->z}, {std::sin(a), D, std::cos(a)}}; return true; } }
  if (fk.on) { fk.t += h; if (s != Str("play") || fk.t > freeStay || m->ball->owner) fk.on = false; } return fk.on; }
/* من أي جهة نصوّر المسجل حتى لا يمر زميل أمام العدسة؟ يعيد زاوية تُضاف إلى واجهته: أوضح جهة بعد نصف ثانية، ولا تتغير إلا لأفضل بوضوح */
static struct { float to = 0, wait = 0; Sp s; } side;
static float clearness(const Ref<Ent> &v, float px, float pz, float a, float r, float ahead) {
  V3 T{px + (float)v->vx * ahead, 1.3f, pz + (float)v->vz * ahead}, E{T.x + std::sin(a) * r, 1.6f, T.z + std::cos(a) * r}, d = (T - E) * (1 / dist(T, E)); float c = 1.6f;
  for (auto &q : m->pl.v()) { if (tr(q->off) || q == v) continue; auto w = seen(q); float x = (float)w->x + (float)q->vx * ahead, z = (float)w->z + (float)q->vz * ahead, hug = std::hypot(x - T.x, z - T.z); if (hug < 1.1f) continue; float e = std::hypot(x - E.x, z - E.z), g = std::sqrt(segDist2(E, d, {x, .2f, z}, {x, 1.75f, z})); if (dot(V3{x - E.x, 0, z - E.z}, d) < std::hypot(T.x - E.x, T.z - E.z)) c = std::min(c, g); c = std::min(c, e * .42f); } return c;
}
static float openSide(const Ref<Ent> &v, float px, float pz, float A, float r, float base, float h, bool fresh) {
  auto worth = [&](float o) { float a = A + o, c = std::min(clearness(v, px, pz, a, r, 0), std::min(clearness(v, px, pz, a, r, .5f), clearness(v, px, pz, a, r, 1.1f) + .25f)); if (std::fabs(px + std::sin(a) * r) > 57 || std::fabs(pz + std::cos(a) * r) > 38) c -= .5f; return c - std::fabs(o - base) * .3f; };
  if (fresh) { side.to = base; side.wait = 0; } if ((side.wait -= h) <= 0) { float best = worth(side.to) + (fresh ? 0 : .3f), to = side.to; for (float o : {.32f, -.32f, .7f, -.7f, 1.1f, -1.1f, 1.5f, -1.5f}) { float w = worth(o); if (w > best) { best = w; to = o; } } side.wait = to != side.to ? .8f : .15f; side.to = to; }
  if (fresh) side.s = {side.to}; return spring(side.s, side.to, .55f, h);
}
static Shot shotOf(float h, const Ref<Ent> &b) {
  if (hand.on) return {"hand", hand.P, hand.L, hand.fov, 0};
  if (!Game::playing) { float a = Game::time * .05f + 1; V3 P{std::sin(a) * 36, 9 + std::sin(Game::time * .07f) * 3, std::cos(a) * 25}, L{(float)b->x * .55f, 1, (float)b->z * .5f}, f = norm(L - P); L = L + norm({-f.z, 0, f.x}) * -9.f; return {"demo", P, L, 40, 1.2f}; }
  const Str st = m->state; if (st == Str("pen") || (m->pens && st != Str("end"))) if (auto Q = m->pen) { float s = Q->s, u = 41.5f * s; return {"pen", tr(Q->keep) ? V3{u - 7.5f * s, 2.6f, 0} : V3{u - 6.6f * s, 2.3f, -.5f * s}, {52.5f * s, 1.35f, 0}, 36, 8}; }
  /* الفريق الذي تلقى الهدف: وجه من لا يصدّق ما رآه */
  if ((st == Str("goal") && m->st > lossAt && m->gl) || (st == Str("goaldone") && rig.key == "loss")) { int t = 1 - (int)m->gl->team; static int pick = -1, pg = -1; if (pick < 0 || pg != (int)m->goals.len() || rig.key != "loss") { /* من يُرى وجهه بوضوح ولا يقف أحد أمامه */ pg = (int)m->goals.len(); float bs = -1; for (int i = 1; i < 11; i++) { int c = t * 11 + i; if (tr(m->pl[c]->off)) continue; auto p = seen(m->pl[c]); float a = (float)p->rot + .42f; V3 F{(float)p->x, 1.4f, (float)p->z}, E = F + V3{std::sin(a) * 4.1f, .2f, std::cos(a) * 4.1f}, d = (F - E) * (1 / 4.1f); float v = 3; for (auto &q : sim->vw.v()) if (!tr(q->off) && !isU(q->id) && (int)q->id != c) { float dx = q->x - p->x, dz = q->z - p->z; if (dx * dx + dz * dz < 36) v = std::min(v, std::sqrt(segDist2(E, d, {(float)q->x, .2f, (float)q->z}, {(float)q->x, 1.75f, (float)q->z})) + (std::hypot(dx, dz) > 4.5f && dot(V3{(float)dx, 0, (float)dz}, d) > 0 ? 2.f : 0.f)); } if (i == 2 + (int)m->goals.len() % 3) v += .8f; else if (p->an == AN->sad) v += .4f; if (std::fabs(E.x) > 56 || std::fabs(E.z) > 37) v -= 2; if (v > bs) { bs = v; pick = c; } } } int k = std::max(pick, 0); if (!tr(m->pl[k]->off)) { auto p = seen(m->pl[k]); float u = std::max(0.f, (float)m->st - lossAt), a = (float)p->rot + .42f - u * .1f, r = 4.1f - u * .35f; return {"loss", {(float)p->x + std::sin(a) * r, 1.62f, (float)p->z + std::cos(a) * r}, {(float)p->x, 1.38f, (float)p->z}, 33, 7}; } }
  if ((st == Str("goal") && m->st > goalAt) || (st == Str("goaldone") && !rig.key.compare(0, 4, "goal"))) { /* أمام وجه المسجل، ثم تبتعد لترى الفريق والمدرج */
    auto v = m->gl->p; auto p = seen(v); float to = 1.2f * std::sin((float)p->rot); bool fresh = !party; if (fresh) { partyS = {to}; party = true; } float A = spring(partyS, to, .5f, h), px = p->x, pz = p->z; if (m->st < TUNE->cine->goalB && st == Str("goal")) { float r = 5.6f, a = A + openSide(v, px, pz, A, r, .32f, h, fresh); return {"goalA", {px + std::sin(a) * r + (float)v->vx * .25f, 1.75f, pz + std::cos(a) * r + (float)v->vz * .25f}, {px, 1.42f, pz}, 34, 6}; } float r = 8.4f, a = A - (float)m->st * .06f + openSide(v, px, pz, A - (float)m->st * .06f, r, -.35f, h, fresh); return {"goalB", {px + std::sin(a) * r, 2.7f, pz + std::cos(a) * r}, {px, 1.5f, pz}, 38, 4}; } party = false;
  if (m->ref->an == AN->card) { auto r = m->ref; float a = r->rot + .75, q = 4.6f, x = r->x, z = r->z, o = r->rot; return {"card", {x + std::sin(a) * q, 1.7f, z + std::cos(a) * q}, {x + std::sin(o) * .7f, 1.35f, z + std::cos(o) * .7f}, 34, 6}; }
  if (freeShot(h)) { V3 d{fk.d.x, 0, fk.d.z}, r{-d.z, 0, d.x}, P = fk.b - d * freeBack + r * 1.25f; P.y = freeUp; V3 L = fk.b + d * fk.d.y; L.y = .6f; return {"free", P, L, freeFov, 7}; }
  if (Game::kick.on) { if (st == Str("set") && m->sp && m->sp->type == Str("kickoff")) { Game::kick.t += h; if (Game::kick.t <= TUNE->cine->kick) { float s = m->dir[m->sp->team], t = Game::kick.t; return {"kick", {(-6.2f + t * .35f) * s, 1.9f + t * .12f, 4.4f}, {3 * s, 1.1f, -1.2f}, 38, 9}; } Game::kick.on = false; } else if (st == Str("play")) Game::kick.on = false; }
  return play_;
}
void frame(float h, const Ref<Ent> &b) {
  if (Game::playing) playShot(h, b, snap_ || !has_); Shot s = shotOf(h, b); auto &r = rig; auto &F = r.F; auto blend = [](const std::string &k) { auto B = TUNE->cam->blend; return (float)(k == "goalA" ? B->goalA : k == "goalB" ? B->goalB : k == "card" ? B->card : k == "play" ? B->play : k == "pen" ? B->pen : k == "free" ? freeIn : 0.); };
  /* لقطة بعيدة لا يصلها طيران ناعم (الفريق الآخر، البطاقة): تعتيم قصير ثم اللقطة الجديدة، بدل قطع مفاجئ */
  bool soft = has_ && !snap_ && s.key != r.key && (s.key == "loss" || s.key == "card" || (r.key == "card" && s.key == "play")); if (soft) { if (dipK != s.key) { dipK = s.key; dipT = 0; } dipT += h; dip_ = clampf(dipT / dipIn, 0, 1); if (dipT < dipIn) { s = {r.key, r.tp, r.tl, r.fov, 0}; } } else { dipK = ""; if (cover_ > 0 && snap_) { cover_ = 0; dip_ = 1; } else if (cover_ > 0) { cover_ -= h; dip_ = std::min(1.f, dip_ + h / .27f); } else dip_ = snap_ ? 0 : std::max(0.f, dip_ - h / (dipIn * 1.8f)); }
  /* لقطة جديدة: قطع إذا كان المشهد قد تغيّر، وإلا انتقال ناعم من حيث نحن */
  if (s.key != r.key || snap_) {
    float bl = blend(s.key), dur = snap_ || !has_ || s.key == "card" || r.key == "card" /* البطاقة قطع مباشر، لا طيران فوق عشب فارغ */ ? 0 : r.key == "kick" && s.key == "play" ? (float)TUNE->cine->kickRise : bl > 0 ? cl(dist(cp, s.P) / TUNE->cam->swoop, bl, 1.8f) : 0; if (r.key == "demo" || s.key == "demo") dur = 0; r.tp = s.P; r.tl = s.L;
    if (dur > 0) { F.p = cp; F.q = r.q; F.fov = r.fov; F.v = r.vp; float l = len(F.v); if (l > 45) F.v = F.v * (45 / l); F.d = dist(cp, cL); F.c = s.L; F.a0 = std::atan2(cp.x - s.L.x, cp.z - s.L.z); F.R0 = std::hypot(cp.x - s.L.x, cp.z - s.L.z); F.turn = ::angd(std::atan2(s.P.x - s.L.x, s.P.z - s.L.z), F.a0); } r.dur = dur; r.t = 0; r.key = s.key; snap_ = false;
  } else if (s.k > 0) { float q = 1 - std::exp(-h * s.k); r.tp = lerp(r.tp, s.P, q); r.tl = lerp(r.tl, s.L, q); } else { r.tp = s.P; r.tl = s.L; }
  if (!has_) { cp = r.tp; cL = r.tl; has_ = true; } V3 last = cp; Q4 q = look(r.tp, r.tl); r.t += h * (m->state == Str("play") && s.key == "play" ? (float)TUNE->cam->rush : 1); float D = dist(r.tp, r.tl);
  if (r.t < r.dur) { float e = ease(r.t / r.dur), g = r.t * std::max(0.f, 1 - r.t / r.dur);
    if (s.key == "goalA") { /* تدور حول المسجل وعينها عليه، بدل خط مستقيم يمر على مرمى فارغ */
      V3 L = r.tl; float a1 = std::atan2(r.tp.x - L.x, r.tp.z - L.z), R1 = std::hypot(r.tp.x - L.x, r.tp.z - L.z); F.turn += ::angd(a1 - F.a0, F.turn); float a = F.a0 + F.turn * e, Rr = F.R0 + (R1 - F.R0) * e, w = g * (1 - e); cp = {F.c.x + (L.x - F.c.x) * e + std::sin(a) * Rr + F.v.x * w, F.p.y + (r.tp.y - F.p.y) * e + F.v.y * w, F.c.z + (L.z - F.c.z) * e + std::cos(a) * Rr + F.v.z * w}; cp = lerp(cp, clearOf(cp), 1 - e); r.q = slerp(F.q, look(cp, L), ease(r.t / r.dur * 1.6f)); }
    else { cp = lerp(F.p + F.v * g, r.tp, e); r.q = slerp(F.q, q, e); }
    r.fov = F.fov + (s.fov - F.fov) * e; M3 M = toM3(r.q); cL = cp - V3{M.m[2], M.m[5], M.m[8]} * (F.d + (D - F.d) * e); }
  else { cp = r.tp; cL = r.tl; r.q = q; r.fov = s.fov; }
  if (h > 1e-4f) r.vp = (cp - last) * (1 / h); M3 M = toM3(r.q); R::cam = {cp, {M.m[0], M.m[3], M.m[6]}, {M.m[1], M.m[4], M.m[7]}, {M.m[2], M.m[5], M.m[8]}, r.fov};
  /* خريطة الظل: في اللعب حول الكرة، وفي اللقطات القريبة حول المشهد */
  bool wide = s.key == "play" || s.key == "demo"; R::lensGap = s.key == "goalA" || s.key == "goalB" || s.key == "loss" || s.key == "card" ? 1.35f : 0; R::cineBlur = !wide; R::focusAt = wide ? V3{cl(b->x, -44, 44), 0, cl(b->z, -28, 28)} : cL; R::shadowX = wide ? 34 : 22; R::shadowY = wide ? 27 : 18; R::faces = dist(cp, cL) * std::tan(r.fov * .00873f) < 6.5f;
}
}
