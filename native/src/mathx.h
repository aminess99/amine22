#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>
struct V3 { float x = 0, y = 0, z = 0; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float k) { return {a.x * k, a.y * k, a.z * k}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) { float l = len(a); return l > 1e-9f ? a * (1 / l) : V3{0, 1, 0}; }
inline float clampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; }
inline float mixf(float a, float b, float k) { return a + (b - a) * k; }
inline float angd(float a, float b) { float d = a - b; return std::atan2(std::sin(d), std::cos(d)); }
struct Q4 { float x = 0, y = 0, z = 0, w = 1; };
inline Q4 nlerp(Q4 a, Q4 b, float k) { float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w, s = d < 0 ? -k : k, r = 1 - k; Q4 q{a.x * r + b.x * s, a.y * r + b.y * s, a.z * r + b.z * s, a.w * r + b.w * s}; float l = 1 / std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w); return {q.x * l, q.y * l, q.z * l, q.w * l}; }
/* مصفوفة 3×3 مرتبة صفوفاً */
struct M3 { float m[9]; };
inline M3 toM3(Q4 q) { float x = q.x, y = q.y, z = q.z, w = q.w; return {{1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y), 2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x), 2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y)}}; }
inline M3 mul(const M3 &a, const M3 &b) { M3 o; for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) o.m[r * 3 + c] = a.m[r * 3] * b.m[c] + a.m[r * 3 + 1] * b.m[3 + c] + a.m[r * 3 + 2] * b.m[6 + c]; return o; }
inline V3 mul(const M3 &a, V3 v) { return {a.m[0] * v.x + a.m[1] * v.y + a.m[2] * v.z, a.m[3] * v.x + a.m[4] * v.y + a.m[5] * v.z, a.m[6] * v.x + a.m[7] * v.y + a.m[8] * v.z}; }
inline M3 rotY(float a) { float c = std::cos(a), s = std::sin(a); return {{c, 0, s, 0, 1, 0, -s, 0, c}}; }
inline M3 rotAxis(V3 u, float a) { float s = std::sin(a / 2); return toM3({u.x * s, u.y * s, u.z * s, std::cos(a / 2)}); }
/* مصفوفة 4×4 مرتبة أعمدة، كما يريدها GL */
struct M4 { float m[16]; };
inline M4 mul(const M4 &a, const M4 &b) { M4 o; for (int c = 0; c < 4; c++) for (int r = 0; r < 4; r++) { float s = 0; for (int k = 0; k < 4; k++) s += a.m[k * 4 + r] * b.m[c * 4 + k]; o.m[c * 4 + r] = s; } return o; }
inline M4 persp(float fovDeg, float asp, float n, float f) { float t = 1 / std::tan(fovDeg * 0.00872664626f); return {{t / asp, 0, 0, 0, 0, t, 0, 0, 0, 0, (f + n) / (n - f), -1, 0, 0, 2 * f * n / (n - f), 0}}; }
inline M4 ortho(float r, float t, float n, float f) { return {{1 / r, 0, 0, 0, 0, 1 / t, 0, 0, 0, 0, -2 / (f - n), 0, 0, 0, -(f + n) / (f - n), 1}}; }
/* R: محاور الكاميرا (يمين، أعلى، خلف) */
inline M4 viewOf(V3 p, V3 x, V3 y, V3 z) { return {{x.x, y.x, z.x, 0, x.y, y.y, z.y, 0, x.z, y.z, z.z, 0, -dot(x, p), -dot(y, p), -dot(z, p), 1}}; }
