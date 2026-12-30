#include "recorder.h"
#include "../game/squad.h"
#include "../render/render.h"
#include <vector>
namespace Tape {
struct Bone { int16_t q[4], p[3]; }; struct Man { bool on = false; uint8_t mood = 0; float look = 0; V3 at; Bone b[21]; }; struct Fr { float t = 0; Man m[R::TEAM]; V3 ball; Q4 spin; bool net = false; int kick = 0, last = -1; };
constexpr int CAP = 600; constexpr float STEP = 1 / 62.f; /* نحو عشر ثوانٍ */ static std::vector<Fr> ring; static int head = 0, n = 0; static float clk = 0, due = 0; static Fr cur;
static Fr &at(int i) { return ring[(head + i) % CAP]; }
void clear() { head = n = 0; clk = due = 0; } bool any() { return n > 30; } float first() { return n ? at(0).t : 0; } float last() { return n ? at(n - 1).t : 0; }
static Q4 quat(const double *a) { double t = a[0] + a[4] + a[8], s; Q4 q; if (t > 0) { s = std::sqrt(t + 1) * 2; q = {float((a[7] - a[5]) / s), float((a[2] - a[6]) / s), float((a[3] - a[1]) / s), float(s / 4)}; } else if (a[0] > a[4] && a[0] > a[8]) { s = std::sqrt(1 + a[0] - a[4] - a[8]) * 2; q = {float(s / 4), float((a[1] + a[3]) / s), float((a[2] + a[6]) / s), float((a[7] - a[5]) / s)}; } else if (a[4] > a[8]) { s = std::sqrt(1 + a[4] - a[0] - a[8]) * 2; q = {float((a[1] + a[3]) / s), float(s / 4), float((a[5] + a[7]) / s), float((a[2] - a[6]) / s)}; } else { s = std::sqrt(1 + a[8] - a[0] - a[4]) * 2; q = {float((a[2] + a[6]) / s), float((a[5] + a[7]) / s), float(s / 4), float((a[3] - a[1]) / s)}; } return q; }
static int16_t pack(float v, float k) { return (int16_t)std::lround(clampf(v * k, -32767, 32767)); }
void man(int i, const double (*Rm)[9], const double (*P)[3], V3 root, int mood, float look) { Man &m = cur.m[i]; m.on = true; m.mood = mood; m.look = look; m.at = root; for (int b = 0; b < 21; b++) { Q4 q = quat(Rm[b]); m.b[b] = {{pack(q.x, 32000), pack(q.y, 32000), pack(q.z, 32000), pack(q.w, 32000)}, {pack(P[b][0], 8000), pack(P[b][1], 8000), pack(P[b][2], 8000)}}; } }
void push(float h, V3 ball, bool net, int kick, int who) {
  clk += h; if (clk >= due) { due = std::max(due + STEP, clk); if (ring.empty()) ring.resize(CAP); cur.t = clk; cur.ball = ball; cur.net = net; cur.kick = kick; cur.last = who; double a[9]; for (int k = 0; k < 9; k++) a[k] = R::ballTurn().m[k]; cur.spin = quat(a); if (n < CAP) at(n++) = cur; else { ring[head] = cur; head = (head + 1) % CAP; } } for (auto &m : cur.m) m.on = false;
}
float goalAt() { int i = n - 1; while (i >= 0 && !at(i).net) i--; while (i > 0 && at(i - 1).net) i--; return i < 0 ? last() : at(i).t; }
/* متى بدأت آخر لمسة قبل t؟ وby: آخر لمسة لهذا اللاعب، ولو مسّها الحارس بعده */
float kickAt(float t, int *who, int by) { int i = n - 1; while (i > 0 && at(i).t > t) i--; if (by >= 0) { int j = i; while (j > 0 && at(j).last != by) j--; if (at(j).last == by) i = j; } if (who) *who = at(i).last; while (i > 0 && at(i - 1).kick == at(i).kick) i--; return at(i).t; }
/* اللقطتان حول الزمن t ونسبة ما بينهما */
static float find(float t, int &a, int &b) { int lo = 0, hi = n - 1; while (hi - lo > 1) { int c = (lo + hi) / 2; (at(c).t <= t ? lo : hi) = c; } a = lo; b = hi; float d = at(b).t - at(a).t; return d > 1e-5f ? clampf((t - at(a).t) / d, 0, 1) : 0; }
static V3 mix(V3 a, V3 b, float k) { return a + (b - a) * k; }
V3 ball(float t) { int a, b; float k = find(t, a, b); return mix(at(a).ball, at(b).ball, k); }
bool body(float t, int i, V3 &p) { int a, b; float k = find(t, a, b); const Man &A = at(a).m[i], &B = at(b).m[i]; if (!A.on || !B.on) return false; auto c = [](const Man &m) { return m.at + V3{m.b[0].p[0] / 8000.f, m.b[0].p[1] / 8000.f, m.b[0].p[2] / 8000.f}; }; p = mix(c(A), c(B), k); return true; }
void show(float t, float h) {
  int a, b; float k = find(t, a, b); const Fr &A = at(a), &B = at(b);
  for (int i = 0; i < R::TEAM; i++) { const Man &x = A.m[i], &y = B.m[i]; if (!x.on || !y.on) { R::hide(i); continue; } double Rm[21][9], P[21][3];
    for (int j = 0; j < 21; j++) { auto q = [](const Bone &o) { return Q4{o.q[0] / 32000.f, o.q[1] / 32000.f, o.q[2] / 32000.f, o.q[3] / 32000.f}; }; M3 r = toM3(nlerp(q(x.b[j]), q(y.b[j]), k)); for (int e = 0; e < 9; e++) Rm[j][e] = r.m[e]; for (int e = 0; e < 3; e++) P[j][e] = (x.b[j].p[e] + (y.b[j].p[e] - x.b[j].p[e]) * k) / 8000.; }
    bool far = len(x.at - y.at) > 1.5f; Squad::draw(i, Rm, P, far ? y.at : mix(x.at, y.at, k), y.mood, mixf(x.look, y.look, k), h); }
  R::ballTurn(toM3(nlerp(A.spin, B.spin, k))); R::ball = mix(A.ball, B.ball, k); R::netBall(R::ball, B.net, h); R::snapCloth = false;
}
}
