#include "music.h"
#include <algorithm>
#include <cmath>
namespace Music {
constexpr int SR = 32000; static std::vector<float> out; static uint32_t sd = 77; static float noise() { sd = sd * 1664525 + 1013904223; return (int32_t)sd / 2147483648.f; }
/* مرشح من الدرجة الثانية. k: 0 يمرر المنخفض، 1 نطاق، 2 العالي */
struct Bq { float b0, b1, b2, a1, a2, x1 = 0, x2 = 0, y1 = 0, y2 = 0; Bq(int k, float f, float q) { float w = 6.2831853f * f / SR, c = std::cos(w), s = std::sin(w), al = s / (2 * q), a0 = 1 + al; if (k == 0) { b1 = 1 - c; b0 = b2 = b1 / 2; } else if (k == 1) { b0 = al; b1 = 0; b2 = -al; } else { b1 = -(1 + c); b0 = b2 = -b1 / 2; } b0 /= a0; b1 /= a0; b2 /= a0; a1 = -2 * c / a0; a2 = (1 - al) / a0; } float run(float x) { float y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2; x2 = x1; x1 = x; y2 = y1; y1 = y; return y; } };
static void add(int i, float v) { out[i % out.size()] += v; } /* الذيل يدور إلى أول اللحن */
static void note(float f, double t, float len, float v, int type, float cut) { Bq b(0, cut, 1); int s = (int)(t * SR), n = (int)(len * SR); double ph = 0; for (int i = 0; i < n; i++) { float q = (float)i / SR, e = q < .008f ? q / .008f * v : v * std::pow(.001f / v, (q - .008f) / (len - .008f)); ph += f / SR; ph -= std::floor(ph); float x = type == 0 ? 4 * std::fabs((float)ph - .5f) - 1 : type == 1 ? 2 * (float)ph - 1 : ph < .5 ? 1.f : -1.f; add(s + i, b.run(x) * e); } }
static void hit(double t, float f, float len, float v, int type) { Bq b(type, f, 1); int s = (int)(t * SR), n = (int)(len * SR); for (int i = 0; i < n; i++) add(s + i, b.run(noise() * 1.6f) * v * std::pow(.001f / v, (float)i / n)); }
static void drum(double t) { int s = (int)(t * SR), n = (int)(.2f * SR); double ph = 0; for (int i = 0; i < n; i++) { float q = (float)i / SR, f = 130 * std::pow(42.f / 130, std::min(1.f, q / .12f)); ph += f / SR; add(s + i, std::sin(6.2831853 * ph) * .5f * std::pow(.002f, q / .2f)); } }
static void step(int i, double t) {
  static const int CH[4][3] = {{0, 3, 7}, {-4, 0, 3}, {3, 7, 10}, {-2, 2, 5}}, L[6][2] = {{0, 12}, {3, 10}, {6, 7}, {8, 10}, {11, 7}, {14, 3}}, M[7][2] = {{0, 7}, {2, 8}, {4, 7}, {7, 3}, {10, 5}, {12, 3}, {14, 0}}; int s = i % 16, bar = i / 16 % 8; const int *C = CH[bar >> 1]; bool full = i >= 64; auto R = [](int n) { return 220 * std::pow(2.f, n / 12.f); };
  if (!s || (s == 6 && full) || s == 10) drum(t); if (s == 4 || s == 12) hit(t, 1700, .12f, .22f, 1); if (full && (s == 3 || s == 7 || s == 14)) hit(t, 3400, .05f, .12f, 1); if (!(s & 1)) hit(t, 7800, .03f, s & 3 ? .05f : .09f, 2);
  if (s == 0 || s == 3 || s == 6 || s == 10 || s == 12) note(R(C[0] - 24), t, .24f, .3f, 0, 700); if (s == 0 || s == 6 || s == 11) for (int k = 0; k < 3; k++) note(R(C[k]), t, .34f, .045f, 1, 1500);
  if (full) { if (bar % 4 < 2) { for (auto &q : L) if (q[0] == s) note(R(q[1] + 12), t, .3f, .085f, 2, 2400); } else for (auto &q : M) if (q[0] == s) note(R(q[1] + 12), t, .3f, .085f, 2, 2400); }
}
std::unique_ptr<Mix::Clip> render() { double q = 60. / 104 / 4; out.assign((size_t)(256 * q * SR), 0); for (int i = 0; i < 256; i++) step(i, i * q); auto c = std::make_unique<Mix::Clip>(); c->rate = SR; c->d.resize(out.size() + 1); for (size_t i = 0; i < out.size(); i++) c->d[i] = (int16_t)(std::clamp(out[i], -1.f, 1.f) * 32000); c->d.back() = c->d[0]; c->b = (int)out.size(); out = {}; return c; }
}
