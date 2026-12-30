/* دهّان الأقمصة: يرسم أقمصة الفريقين والحارسين والحكم والمصورين في صورة واحدة بألوان أي فريق */
#include "state.h"
#include <cstdlib>
namespace R {
V3 rgb(const std::string &s) { auto H = [&](char c) { return c <= '9' ? c - '0' : (c | 32) - 'a' + 10; }; if (s.size() == 4) return V3{H(s[1]) * 17 / 255.f, H(s[2]) * 17 / 255.f, H(s[3]) * 17 / 255.f}; if (s.size() < 7) return {1, 1, 1}; return V3{(H(s[1]) * 16 + H(s[2])) / 255.f, (H(s[3]) * 16 + H(s[4])) / 255.f, (H(s[5]) * 16 + H(s[6])) / 255.f}; }
V3 lin(const std::string &s) { V3 c = rgb(s); return {s2l((int)std::lround(c.x * 255)), s2l((int)std::lround(c.y * 255)), s2l((int)std::lround(c.z * 255))}; }
static const int W0 = 1024, H0 = 512, SH_ = 410;
static void row(uint8_t *px, const Kit &k, const uint8_t *S) {
  V3 a = rgb(k.a), b = rgb(k.b); std::vector<V3> q(W0 * H0, a); const float w = W0; auto X = [&](float v) { return v * w; };
  auto rect = [&](float x0, float y0, float x1, float y1, V3 c) { int Y0 = std::max(0, (int)std::floor(y0)), Y1 = std::min(H0, (int)std::ceil(y1)), X0 = std::max(0, (int)std::floor(x0)), X1 = std::min(W0, (int)std::ceil(x1)); for (int y = Y0; y < Y1; y++) { float ky = std::min(y + 1.f, y1) - std::max((float)y, y0); for (int x = X0; x < X1; x++) { float kx = std::min(x + 1.f, x1) - std::max((float)x, x0), t = clampf(kx * ky, 0, 1); V3 &p = q[y * W0 + x]; p = p * (1 - t) + c * t; } } };
  /* الجذع: أمامه وخلفه، كل واحد حول محوره */
  auto body = [&](auto fn) { for (int s = 0; s < 2; s++) { float A = s ? .40f : .0f, B = s ? .715f : .36f, c = X((A + B) / 2), L = X(A), R_ = X(B); fn(X(.33f), [&](float x, float y, float ww, float h) { float x0 = std::max(L, c + x), x1 = std::min(R_, c + x + ww); if (x1 > x0) rect(x0, y, x1, std::min((float)SH_, y + h), b); }, c, L, R_); } };
  auto sleeves = [&] { rect(X(.715f), 0, w, SH_, b); };
  if (k.pat == "stripes") { body([&](float W1, auto r, float, float, float) { for (int i = -4; i < 5; i += 2) r((i - .5f) * W1 / 9, 0, W1 / 9, SH_); }); for (int i = 0; i < 6; i += 2) rect(X(.73f + i * .04f), 0, X(.73f + i * .04f + .026f), SH_, b); }
  if (k.pat == "hoops") body([&](float W1, auto r, float, float, float) { for (int i = 0; i < 4; i++) r(-W1, SH_ * (.2f + i * .22f), 2 * W1, SH_ * .11f); });
  if (k.pat == "half") sleeves(); if (k.pat == "side") { sleeves(); body([&](float W1, auto r, float, float, float) { r(-W1 * .56f, 0, W1 * .14f, SH_); r(W1 * .42f, 0, W1 * .14f, SH_); }); }
  if (k.pat == "chest") body([&](float W1, auto r, float, float, float) { r(-W1, SH_ * .42f, 2 * W1, SH_ * .15f); });
  if (k.pat == "sash") body([&](float W1, auto, float c, float L, float R_) { for (int y = (int)(SH_ * .08f); y < (int)(SH_ * .9f); y++) { float t = (y + .5f - SH_ * .08f) / (SH_ * .82f), l = c + W1 * mixf(-.42f, .20f, t), r = c + W1 * mixf(-.18f, .46f, t); for (int x = (int)std::max(L, l - 1); x < std::min(R_, r + 1); x++) { float v = clampf(x + 1 - l, 0, 1) * clampf(r - x, 0, 1); V3 &p = q[y * W0 + x]; p = p * (1 - v) + b * v; } } });
  /* نسيج القميص: الطيات من القناة الأولى، والحواف الملونة من الثانية */
  for (int i = 0; i < W0 * SH_; i++) { float l = S[i * 2] / 219.f, t = S[i * 2 + 1] / 255.f; V3 &p = q[i]; p = (p * (1 - t) + b * t) * l; }
  auto strip = [&](float A, float B, const std::string &c, float t0, float t1) { rect(0, H0 * A, w, std::min((float)H0, H0 * B + 1), rgb(c)); rect(0, H0 * t0, w, H0 * t1, c == k.b ? a : b); }; strip(.805f, .912f, k.sh, .893f, .912f); strip(.912f, 1, k.so, .926f, .933f); rect(X(.972f), 0, w, SH_, rgb(k.num));
  for (int i = 0; i < W0 * H0; i++) { px[i * 4] = (uint8_t)(clampf(q[i].x, 0, 1) * 255 + .5f); px[i * 4 + 1] = (uint8_t)(clampf(q[i].y, 0, 1) * 255 + .5f); px[i * 4 + 2] = (uint8_t)(clampf(q[i].z, 0, 1) * 255 + .5f); px[i * 4 + 3] = 255; }
}
void paintKits(const Kit k[KITS]) {
  File f = pakFile("shirt.raw"); if (f.n < W0 * SH_ * 2) return; std::vector<uint8_t> px(W0 * H0 * KITS * 4); for (int i = 0; i < KITS; i++) row(&px[i * W0 * H0 * 4], k[i], f.p);
  bindT(6, tKit); glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, W0, H0 * KITS, GL_RGBA, GL_UNSIGNED_BYTE, px.data()); glGenerateMipmap(GL_TEXTURE_2D);
}
}
