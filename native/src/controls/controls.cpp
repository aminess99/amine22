#include "controls.h"
#include "../camera/camera.h"
#include "../hud/hud.h"
#include "../json.h"
#include "../ui/paint.h"
#include <map>
using namespace g; using Game::opt;
namespace Ctl {
static struct Place { float r = 0, b = 0, s = 0, f = 0; } pl[KEYS]; static float areaR = 10, areaB = 8; static const char *KN[KEYS] = {"shoot", "pass", "through", "lob", "sprint", "skill", "dash"};
void layout(const J &j, const J *ar) { auto n = [](const J *o, const char *k, float &v) { if (o) if (auto q = o->get(k)) v = (float)q->n; }; for (int k = 0; k < KEYS; k++) { auto o = j.get(KN[k]); n(o, "right", pl[k].r); n(o, "bottom", pl[k].b); n(o, "size", pl[k].s); n(o, "font", pl[k].f); } n(ar, "right", areaR); n(ar, "bottom", areaB); }
float padScale() { return clampf(Ui::H / 400, .84f, 1.55f); }
static void centre(int k, float &x, float &y, float &r) { float s = padScale(); const Place &p = pl[k]; x = Ui::W - Ui::SR - areaR - (p.r + p.s / 2) * s; y = Ui::H - areaB - (p.b + p.s / 2) * s; r = p.s / 2 * s * (opt->bsize == 0 ? .85f : opt->bsize == 2 ? 1.15f : 1); if (opt->pos.has(KN[k])) { auto q = opt->pos[KN[k]]; if (q && q.len() == 3) { float a = q[0], b = q[1], c = q[2]; if (a == a && b == b && c == c) { r *= clampf(c, .7f, 1.6f); x = clampf(x + a * Ui::W, r, Ui::W - r); y = clampf(y + b * Ui::H, r, Ui::H - r); } } } }
const char *label(const char *n) { if (opt->blang == Str("en")) for (auto &e : EN) if (!strcmp(e.first, n)) return e.second; return n; }
/* t: منذ متى مضغوط (سالب: مرفوع). x y ox oy: الإصبع ومكان لمسه. f: السحبة الفورية نُفذت */
struct Hold { float t = -1, x = 0, y = 0, ox = 0, oy = 0; bool drag = false, used = false; char show = 0; }; static Hold hd[KEYS]; static std::map<int, int> pid; const Set *set = &NONE; static struct { int x = 0, y = 0; } kd; static float tapT = -9;
static struct { int id = -1; float ox = 0, oy = 0, x = 0, y = 0; } st; static float sfx = 0, sfy = 0, rawX = 0, rawY = 0;
const char *act(int k) { return set->b[k].cmd; } bool attackSet() { return set == &ATT || set == &OWN; } static bool shown(int k) { const Btn &b = set->b[k]; return b.name && (!b.more || opt->more); }
static bool noDef() { return tr(m->cfg->solo) && !(m->cfg->drill == Str("defend")); } /* تدريب هجومي: أزرار الهجوم دائماً */
static bool attacking() { auto b = m->ball; if (noDef()) return true; return b->owner ? b->owner->team == 0 : b->lastTeam == 0; }
static bool ownThird() { if (noDef()) return false; Num x = m->ball->x * (m->dir[0] != 0 ? m->dir[0] : 1); return x < (set == &OWN ? -21 : -25); }
static const Set *setPad(Str t, Num team) { if (team != 0) return &WAIT; if (t == Str("freekick")) return std::hypot(52.5 * m->dir[0] - m->ball->x, m->ball->z) > 38 ? &FAR_ : &FREE; return t == Str("corner") ? &CORNER : t == Str("throw") ? &THROW : &FAR_; }
static const Set *padFor() {
  Str s = m->state; if (s == Str("pen")) { auto Q = m->pen; return !Q || Q->ph == Str("fly") || Q->ph == Str("done") ? &NONE : tr(Q->human) ? &PEN : tr(Q->keep) ? &KEEP : &NONE; }
  if (s == Str("set") && m->sp) return setPad(m->sp->type, m->sp->team); if (s == Str("dead")) return Hud::quickFor(0) ? &QUICK : &NONE; if (s != Str("play")) return &NONE; if (!attacking()) return &DEF;
  /* لا يتبدل معنى الزر وإصبعك عليه */
  const Set *own = ownThird() ? &OWN : &ATT; if (own != set && attackSet()) for (int k = 0; k < KEYS; k++) if (k != SPRINT && hd[k].t >= 0) return set; return own;
}
/* عند فقد الكرة يبقى الإصبع نافعاً: «تمرير» يصير ضغطاً. وعند كسبها تُلغى الضغطة حتى لا تمرر دون قصد */
void pads() {
  const Set *s = padFor(); if (s == set) return; set = s; kd = {}; for (int k = 0; k < KEYS; k++) { Hold &q = hd[k]; bool plus = s->b[k].cmd[0] == '+'; if (q.t >= 0 && k != SPRINT && !((s == &DEF || s == &WAIT) && plus)) q.t = -1; q.used = false; q.show = 0; q.ox = q.x; q.oy = q.y; } for (auto &e : pid) if (hd[e.second].t < 0 && s->b[e.second].cmd[0] == '+') hd[e.second].t = 0;
}
static char dirOf(const Hold &d) { float D = TUNE->pad->drag, X = d.x - d.ox, Y = d.y - d.oy, x = std::fabs(X), y = std::fabs(Y); return x < D && y < D ? 0 : x > y ? X > 0 ? 'r' : 'l' : Y < 0 ? 'u' : Y > TUNE->pad->far ? 'D' : 'd'; }
static const char *flick(int k) { const Hold &q = hd[k]; if (!q.drag) return ""; char d = dirOf(q); if (!d) return ""; const char *low = ""; for (auto &e : set->b[k].sw) { if (e.first == d) return e.second; if (d == 'D' && e.first == 'd') low = e.second; } return low; }
/* سحبة المهارة: اتجاهها على الشاشة يصير اتجاهاً بالنسبة إلى جري اللاعب: أمام أو خلف أو يمين أو يسار */
static const char *skillWay(char c) { auto p = m->get_ctl(); if (!p) return ""; float X = c == 'l' ? -1 : c == 'r' ? 1 : 0, Y = c == 'u' ? -1 : c == 'd' || c == 'D' ? 1 : 0, d = m->dir[0] != 0 ? m->dir[0] : 1, a = ::angd(Lens::behind() ? std::atan2(-Y * d, X * d) : std::atan2(X, Y), (float)p->rot), A = std::fabs(a); return A < .7f ? "f" : A > 2.3f ? "b" : a > 0 ? "l" : "r"; }
static float power(int k) { auto C = !strcmp(act(k), "shoot~") ? TUNE->charge->shoot : TUNE->charge->pass; return clampf((float)(C[0] + hd[k].t / C[1]), 0, 1); }
void press(int k) {
  if (hd[k].t >= 0 || !shown(k)) return; const char *a = act(k); if (!*a) return; hd[k].t = 0; size_t n = strlen(a);
  if (a[0] == 'k') { if (a[1] == 'h') kd.y = kd.y ? 0 : -1; else { int x = a[1] == 'r' ? 1 : -1; kd.x = kd.x == x ? 0 : x; } } else if (a[0] != '+' && a[n - 1] != '~') { m->cmd(a, NaN_, NaN_, Str()); if (!strcmp(a, "quick")) Hud::quickSent(); }
  if (k == SPRINT && a[0] == '+') { if (Game::time - tapT < TUNE->pad->dbl) { m->cmd("dash", NaN_, NaN_, Str()); tapT = -9; } else tapT = Game::time; } /* لمستان على الاندفاع: انطلاقة */
}
void lift(int k) { Hold &q = hd[k]; if (q.t < 0) { q.drag = false; return; } std::string a = act(k), w = flick(k); float v = a.size() && a.back() == '~' ? power(k) : 0; q.t = -1; q.drag = false; q.show = 0; if (a.size() && a.back() == '~') { if (w[0] == '>') m->cmd(w.substr(1), v, NaN_, Str()); else m->cmd(a.substr(0, a.size() - 1), v, NaN_, Str(w)); } }
static void dragged(int k) { Hold &q = hd[k]; if (q.t < 0 || !q.drag) return; const char *w = flick(k); char d = *w ? dirOf(q) : 0; q.show = d == 'D' ? 'd' : d; if (w[0] == '!') { if (!q.used) m->cmd(w + 1, .4, NaN_, !strcmp(w, "!skill") ? skillWay(d) : ""); q.used = k != SPRINT; q.ox = q.x; q.oy = q.y; q.show = 0; } }
void swipe(int k, char d) { Hold &q = hd[k]; q.drag = true; float n = d == 'D' ? 90 : 40; q.x = q.ox + (d == 'l' ? -n : d == 'r' ? n : 0); q.y = q.oy + (d == 'u' ? -n : d == 'd' || d == 'D' ? n : 0); dragged(k); }
Charge charging() { for (int k : {SHOOT, PASS, LOB, THROUGH}) { std::string a = act(k); if (hd[k].t < 0 || a.empty() || a.back() != '~') continue; std::string w = flick(k); return {k, power(k), w[0] == '>' ? w.substr(1) : a.substr(0, a.size() - 1), w}; } return {}; }
bool where(int k, float &x, float &y) { float r; centre(k, x, y, r); return shown(k); }
static void home(float &x, float &y) { float k = std::max(1.f, padScale()); x = Ui::SL + 104 * k; y = Ui::H - 98 * k; }
bool down(int id, float x, float y) {
  int best = -1; float bd = 1.12f; for (int k = 0; k < KEYS; k++) if (shown(k)) { float cx, cy, r; centre(k, cx, cy, r); float d = std::hypot(x - cx, y - cy) / r; if (d < bd) { bd = d; best = k; } }
  if (best >= 0) { if (hd[best].t >= 0) return true; pid[id] = best; hd[best] = {-1, x, y, x, y, true, false, 0}; press(best); return true; }
  if (st.id >= 0 || x > Ui::W * .56f) return false; st.id = id; if (opt->stick == Str("fixed")) home(st.ox, st.oy); else { st.ox = std::max(70.f, x); st.oy = clampf(y, 80, Ui::H - 68); } st.x = st.y = 0; return true;
}
void move(int id, float X, float Y) {
  if (id == st.id && id >= 0) { float R = TUNE->stick->R[opt->sens] * std::max(1.f, padScale()), x = (X - st.ox) / R, y = (Y - st.oy) / R, l = std::hypot(x, y); if (l > 1) { if (l > 1.5f && opt->stick == Str("float")) { st.ox += (x - x / l * 1.5f) * R; st.oy += (y - y / l * 1.5f) * R; } x /= l; y /= l; } st.x = x; st.y = y; return; }
  auto it = pid.find(id); if (it != pid.end()) { hd[it->second].x = X; hd[it->second].y = Y; dragged(it->second); }
}
void up(int id, bool cancel) { if (id == st.id) { st.id = -1; st.x = st.y = 0; return; } auto it = pid.find(id); if (it == pid.end()) return; int k = it->second; pid.erase(it); if (cancel) hd[k].t = -1; lift(k); }
void release() { for (Hold &q : hd) q = {}; pid.clear(); st = {}; } void stick(float x, float y) { st.x = x; st.y = y; }
/* العصا: منطقة ميتة، ومنحنى يجعل المشي سهلاً، وتنعيم قصير للاتجاه لا يؤخر الانعطاف الحاد */
static void shape(float x, float y, float h) { auto S = TUNE->stick; float l = std::hypot(x, y), g = l < S->dead ? 0 : std::pow(std::min(1.f, (float)((l - S->dead) / (1 - S->dead))), (float)S->curve) / l, X = x * g, Y = y * g; bool back = X * sfx + Y * sfy < 0 || g == 0; float k = back ? 1 : 1 - std::exp(-h / (float)S->smooth[opt->sens] * (1 + 1.6f * std::min(1.f, std::hypot(X - sfx, Y - sfy)))); sfx += (X - sfx) * k; sfy += (Y - sfy) * k; }
void input(float h) {
  float x = st.x, y = st.y; if (set == &KEEP && std::hypot(x, y) < .35f) { x = kd.x; y = kd.y; } rawX = x; rawY = y; auto I = m->get_inp(); float d = m->dir[0] != 0 ? m->dir[0] : 1; shape(x, y, h); x = sfx; y = sfy; I->sx = x; I->sy = y; I->mag = std::min(1.f, std::hypot(x, y)); { float X, Z; Lens::stick(x, y, X, Z); I->x = X; I->z = Z; }
  for (Hold &q : hd) if (q.t >= 0) q.t += h; auto on = [](const char *n) { for (int k = 0; k < KEYS; k++) if (hd[k].t >= 0 && (!strcmp(act(k), n) || !strcmp(flick(k), n))) return true; return false; }; I->sprint = on("+sprint"); I->press = on("+press"); I->double_ = on("+double"); I->jock = on("+jock");
}
/* ---------- الرسم ---------- */
static bool ed = false; static int sel = SHOOT; static struct { int id = -1; float x = 0, y = 0, a = 0, b = 0; } dr;
void edit(bool on) { if (on == ed) return; ed = on; dr.id = -1; static Set few = ATT; few.b[LOB] = DEF.b[LOB]; set = !on ? &NONE : opt->more ? &ATT : &few; }
static Arr<Num> place(int k) { if (opt->pos.has(KN[k])) { auto q = opt->pos[KN[k]]; if (q && q.len() == 3) return q; } auto q = Arr<Num>({0., 0., 1.}); opt->pos.w(KN[k]) = q; return q; }
bool editTouch(int a, int id, float x, float y) {
  if (!ed) return false; if (a == 0) { if (y < 52 || dr.id >= 0) return false; for (int k = 0; k < KEYS; k++) if (shown(k)) { float X, Y, r; centre(k, X, Y, r); if (std::hypot(x - X, y - Y) < r) { sel = k; auto p = place(k); dr = {id, x, y, (float)p[0], (float)p[1]}; } } return true; } if (dr.id < 0 || id != dr.id) return false;
  if (a == 1) { auto p = place(sel); p.w(0) = 0; p.w(1) = 0; float X, Y, r, z = p[2]; const Place &q = pl[sel]; float s = padScale(); X = Ui::W - Ui::SR - areaR - (q.r + q.s / 2) * s; Y = Ui::H - areaB - (q.b + q.s / 2) * s; r = q.s / 2 * s * z; p.w(0) = clampf(X + dr.a * Ui::W + x - dr.x, r + 4, Ui::W - r - 4) / Ui::W - X / Ui::W; p.w(1) = clampf(Y + dr.b * Ui::H + y - dr.y, 60 + r, Ui::H - r - 4) / Ui::H - Y / Ui::H; } else { dr.id = -1; Game::saveOpt(); } return true;
}
void editSize(float f) { auto p = place(sel); p.w(2) = std::clamp(p[2] * f, .7, 1.6); Game::saveOpt(); }
void draw() {
  using namespace Ui; const float s0 = padScale(); float s = s0; Charge ch = charging(); auto p = m->get_ctl();
  for (int k = 0; k < KEYS; k++) { if (!shown(k)) continue; float x, y, r; centre(k, x, y, r); s = r / (pl[k].s / 2); const Btn &b = set->b[k]; if (ed && k == sel) circle(x, y, r + 11, 3, rgba(0xffe94a)); bool dn = hd[k].t >= 0; if (dn) r *= .93f; bool cool = p && attackSet() && ((k == DASH && (p->dashCd > 0 || p->stam < TUNE->dash->min)) || (k == SKILL && p->skillCd > 0)); cool |= p && k == SPRINT && b.cmd[0] == '+' && p->stam < TUNE->dash->min; float A = cool ? .5f : 1; bool lock = b.cmd[0] == 'k' && ((b.cmd[1] == 'h' && kd.y < 0) || (b.cmd[1] == 'l' && kd.x < 0) || (b.cmd[1] == 'r' && kd.x > 0));
    circle(x, y, r + 5 * s, 5 * s, lock ? white(A) : rgba(0x123817, .3f * A)); grad(x - r, y - r, r * 2, r * 2, rgba(0x46925a, .5f * A), rgba(0x005c14, .54f * A), r); circle(x, y, r, 1, rgba(0x0f4218, .55f * A)); float q = r * .78f; grad(x - q, y - q, q * 2, q * 2, dn ? rgba(0x7cc58b, .94f * A) : rgba(0x4f9d61, .5f * A), dn ? rgba(0x2b9c4c, .94f * A) : rgba(0x0c7a31, .54f * A), q); circle(x, y, q, 1, rgba(0x0f4218, .45f * A));
    if (dn) dial(x, y, r + 6 * s, 5 * s, ch.key == k ? ch.v : 0, white(), white(.22f));
    if (k != SPRINT) for (auto &e : b.sw) { if (e.first == 'D') continue; float e1 = 5 * s, h1 = 7 * s, o = r * 1.03f, a = A; if (hd[k].show) { if (hd[k].show == e.first) { e1 *= 1.7f; h1 *= 1.7f; } else a *= .35f; } if (e.first == 'u') tri(x, y - o, x - e1, y - o + h1, x + e1, y - o + h1, white(a)); if (e.first == 'd') tri(x, y + o, x + e1, y + o - h1, x - e1, y + o - h1, white(a)); if (e.first == 'l') tri(x - o, y, x - o + h1, y + e1, x - o + h1, y - e1, white(a)); if (e.first == 'r') tri(x + o, y, x + o - h1, y - e1, x + o - h1, y + e1, white(a)); }
    float f = pl[k].f * s; std::string t = label(b.name); if (t.size() > (t[0] > 0 ? 7u : 12u)) f *= .82f; size_t sp = t.find(' '); if (sp != std::string::npos) { text(t.substr(0, sp), x, y - f * .55f, BOLD, f, white(A), CENTER, r * 1.56f, .3f); text(t.substr(sp + 1), x, y + f * .55f, BOLD, f, white(A), CENTER, r * 1.56f, .3f); } else text(t, x, y, BOLD, f, white(A), CENTER, r * 1.56f, .3f); }
  s = s0; float hx, hy; home(hx, hy); if (st.id >= 0) { hx = st.ox; hy = st.oy; } float K = std::max(1.f, s), A = st.id >= 0 ? 1 : .55f; disc(hx, hy, 64 * K, white(.17f * A)); circle(hx, hy, 64 * K, 2, white(.5f * A)); disc(hx + rawX * 46 * K, hy + rawY * 46 * K, 28 * K, white(.85f * A));
}
}
