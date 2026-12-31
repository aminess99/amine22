/* الملعب: العشب والمدرجات والمتفرجون والسماء */
#include "state.h"
#include <algorithm>
#include "shaders.h"
#include "shaders_stadium.h"
namespace R {
/* المتفرجون مجموعات حول الملعب: ما لا تراه الكاميرا لا يُرسم */
struct Bay { int i0, n; V3 c; float r; }; static std::vector<Bay> bays; constexpr int BAYS = 24, SEAT = 36;
static const float *seat(const uint8_t *p, int i) { return (const float *)(p + i * SEAT); }
static std::vector<uint8_t> sortSeats(const uint8_t *p, int n) {
  std::vector<int> id[BAYS]; for (int i = 0; i < n; i++) { const float *q = seat(p, i); id[std::min(BAYS - 1, (int)((std::atan2(q[2] / 41, q[0] / 60) / 6.2831853f + .5f) * BAYS))].push_back(i); }
  std::vector<uint8_t> o; o.reserve(n * SEAT); bays.clear();
  for (auto &v : id) { if (v.empty()) continue; V3 a{1e9f, 1e9f, 1e9f}, b{-1e9f, -1e9f, -1e9f}; Bay y{(int)(o.size() / SEAT), (int)v.size()}; for (int i : v) { const float *q = seat(p, i); a = {std::min(a.x, q[0]), std::min(a.y, q[1]), std::min(a.z, q[2])}; b = {std::max(b.x, q[0]), std::max(b.y, q[1]), std::max(b.z, q[2])}; o.insert(o.end(), p + i * SEAT, p + (i + 1) * SEAT); } y.c = (a + b) * .5f; V3 d = b - y.c; y.r = std::sqrt(dot(d, d)) + 2; bays.push_back(y); }
  return o;
}
static bool seen(const Bay &b) { V3 d = b.c - cam.p; float z = -dot(d, cam.z), f = std::tan(cam.fov * .00872664626f), g = f * SW / SH; return z > -b.r && std::fabs(dot(d, cam.x)) < z * g + b.r * std::sqrt(1 + g * g) && std::fabs(dot(d, cam.y)) < z * f + b.r * std::sqrt(1 + f * f); }
static void seatsAt(int i0) { static const int o[4] = {0, 12, 28, 32}; for (int i = 0; i < 4; i++) glVertexAttribPointer(i, i ? 4 : 3, i < 2 ? GL_FLOAT : GL_UNSIGNED_BYTE, i > 1, SEAT, (void *)(intptr_t)(i0 * SEAT + o[i])); }
static void drawCrowd() { glBindVertexArray(vCrowd); glBindBuffer(GL_ARRAY_BUFFER, bCrowd); for (size_t k = 0; k < bays.size(); k++) { if (!seen(bays[k])) continue; int i0 = bays[k].i0, n = bays[k].n; while (k + 1 < bays.size() && seen(bays[k + 1])) n += bays[++k].n; seatsAt(i0); glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, n); tri(n * 2); } }
int stadiumNow = 0, fansNow = 0; static int cur = 0; static std::vector<GLuint> own, ownB; static GLuint ownV[2];
/* يحمّل ملعباً مكان السابق ويحرر ذاكرة السابق */
void stadium(int id) {
  if (id == cur) return; File f = pakFile(("stadium" + std::to_string(id) + ".dat").c_str()); if (!f.p) return; if (cur) { glDeleteTextures((int)own.size(), own.data()); glDeleteBuffers((int)ownB.size(), ownB.data()); glDeleteVertexArrays(2, ownV); auto rm = [](std::vector<GLuint> &a, GLuint v) { a.erase(std::remove(a.begin(), a.end(), v), a.end()); }; for (GLuint t : own) rm(texL, t); for (GLuint b : ownB) rm(bufL, b); for (GLuint v : ownV) rm(vaoL, v); } cur = id; stadiumNow = id; size_t t0 = texL.size(), b0 = bufL.size();
  { Rd r{f.p}; mats.assign(r.i(), {}); for (Mat &m : mats) { m.name = r.s(); std::string t = r.s(); m.fl = r.i(); m.dt = r.i(); r.fs(m.col, 3); m.rough = r.f(); m.metal = r.f(); m.dk = r.f(); m.bump = r.f(); m.tex = t.empty() ? tWhite : tex2D((t + ".tex").c_str()); } grps.assign(r.i(), {}); for (Grp &g : grps) { g.m = r.i(); g.roof = r.i(); g.i0 = r.i(); g.n = r.i(); } int nv = r.i(), ni = r.i(); vSta = vao(); buffer(GL_ARRAY_BUFFER, nv * 24, r.p); r.p += nv * 24; glEnableVertexAttribArray(0); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 24, nullptr); glEnableVertexAttribArray(1); glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 24, (void *)12); glEnableVertexAttribArray(2); glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, 24, (void *)20); buffer(GL_ELEMENT_ARRAY_BUFFER, ni * 4, r.p); r.p += ni * 4; r.fs(roofH, 4); pat = r.i(); lamps.assign(r.i(), {}); for (Lamp &l : lamps) r.fs(&l.x, 4);
    nCrowd = r.i(); auto sorted = sortSeats(r.p, nCrowd); vCrowd = vao(); bCrowd = buffer(GL_ARRAY_BUFFER, nCrowd * SEAT, sorted.data()); for (int i = 0; i < 4; i++) { glEnableVertexAttribArray(i); glVertexAttribDivisor(i, 1); } seatsAt(0); }
  tPl = tex2D(("plight" + std::to_string(id) + ".tex").c_str(), false); own.assign(texL.begin() + t0, texL.end()); ownB.assign(bufL.begin() + b0, bufL.end()); ownV[0] = vSta; ownV[1] = vCrowd; glBindVertexArray(0);
}
void fans(const std::string &a, const std::string &a2, const std::string &b, const std::string &b2) { int i = 1; for (auto *s : {&a, &a2, &b, &b2}) fan[i++] = lin(*s); fansNow++; }
void loadStadium() {
  tWhite = raw(GL_RGBA8, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, "\xff\xff\xff\xff", GL_NEAREST); int id = cur ? cur : 1; cur = 0; stadium(id);
  { uint8_t d[64 * 64]; float g[64]; unsigned s = 9; for (float &v : g) { s = s * 1664525 + 1013904223; v = (s >> 8 & 65535) / 65535.f; } for (int j = 0; j < 64; j++) for (int i = 0; i < 64; i++) { float u = i / 8.f, v = j / 8.f; int a = (int)u, b = (int)v; float F = u - a, K = v - b; F = F * F * (3 - 2 * F); K = K * K * (3 - 2 * K); auto A = [&](int x, int y) { return g[(x & 7) + (y & 7) * 8]; }; d[j * 64 + i] = (uint8_t)(255 * mixf(mixf(A(a, b), A(a + 1, b), F), mixf(A(a, b + 1), A(a + 1, b + 1), F), K)); } glPixelStorei(GL_UNPACK_ALIGNMENT, 1); tNoise = raw(GL_R8, 64, 64, GL_RED, GL_UNSIGNED_BYTE, d, GL_LINEAR, true); glPixelStorei(GL_UNPACK_ALIGNMENT, 4); }
  tTurf = tex2D("turf.tex"); tTurfN = tex2D("turf_n.tex"); tCon = tex2D("conc_n.tex"); tMet = tex2D("metal_n.tex"); tCr = tex2D("crowd.tex", false); tLed = tex2D("led.tex"); tSky[0] = tex2D("sky_day.tex"); tSky[1] = tex2D("sky_dusk.tex"); tSky[2] = tex2D("sky_night.tex"); tSky[3] = tex2D("sky_day_r.tex"); tSky[4] = tex2D("sky_dusk_r.tex"); tSky[5] = tex2D("sky_night_r.tex");
  tScr = raw(GL_RGBA8, SCRW, SCRH, GL_RGBA, GL_UNSIGNED_BYTE, nullptr, GL_LINEAR); glGenFramebuffers(1, &fbScr); glBindFramebuffer(GL_FRAMEBUFFER, fbScr); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tScr, 0);
  std::string H = S_HEAD, F = H + S_FRAG, D2 = "#version 300 es\n#define GLOW\n"; auto def = [](const std::string &d, const std::string &s) { return d + s.substr(16); };
  pTurf = prog(H + S_TV, F + S_TF, "turf"); pSta = prog(H + S_SV, F + S_SF, "stadium"); pGlow = prog(H + S_SV, def(D2, F + S_SF), "glow"); pCrowd = prog(H + S_CV, F + S_CF, "crowd"); pSky = prog(H + S_KV, F + S_KF, "sky"); for (const Prog *p : {&pTurf, &pSta, &pGlow, &pCrowd, &pSky}) units(*p);
}
unsigned screenFbo() { return fbScr; }
void drawTurf() { glUseProgram(pTurf.id); glBindVertexArray(vNone); bindT(10, tTurf); bindT(11, tTurfN); bindT(12, tNoise); bindT(13, tPl); glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); tri(2); }
/* ro: ارتفاع الكاميرا فوق كل جهة؛ سقف الجهة التي تقف الكاميرا فوقها لا يُرسم */
void drawStadium(const float *ro) {
  glBindVertexArray(vSta); static const unsigned GC[3][6] = {{0xd9dde2, 0xcfcfcf, 0xffffff, 0xdfe9f2, 0xa9a49c, 0xe9eff5}, {0xfff4dc, 0xffffff, 0xffffff, 0xb99aa0, 0xffffff, 0xa87a80}, {0xffffff, 0xffffff, 0xffffff, 0x3a4058, 0xffffff, 0x2a3352}}; static const char *GN[6] = {"lamp", "led", "screen", "skylight", "boxes", "horizon"};
  for (int pass = 0; pass < 3; pass++) { const Prog &p = pass == 1 ? pGlow : pSta; glUseProgram(p.id); GLint c = p["col"], m = p["mat"], d = p["dk"], u = p["cut"], v = p["uvt"]; if (pass == 2) { glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE); }
    for (const Grp &g : grps) { const Mat &q = mats[g.m]; int cls = q.fl & 1 ? 1 : q.fl & 8 ? 2 : 0; if (cls != pass || (g.roof && ro[g.roof] >= roofH[g.roof - 1] - 1.5f)) continue; float s = STAND[lightMode], wr = rain > 0 ? .6f : 1; bindT(1, q.tex); if (q.dt) bindT(14, q.dt == 1 ? tCon : tMet); if (q.fl & 4) glDisable(GL_CULL_FACE); else glEnable(GL_CULL_FACE); glUniform1f(u, q.fl & 2 ? .4f : -1); glUniform4f(v, 1, 1, 0, 0);
      if (pass == 1) { int k = 0; while (k < 5 && q.name != GN[k]) k++; V3 h = hex(k == 5 && lightMode == 0 && rain > 0 ? 0xaab2ba : GC[lightMode][k]); glUniform4f(c, h.x, h.y, h.z, k == 5 || k == 2 ? 0 : 1); glUniform4f(m, k == 0 ? 3 + 9 * LAMP[lightMode] : 1, 0, 0, 0); if (k == 1) { float q[3] = {h.x, h.y, h.z}, us, sc; GLuint tx; ledNow(tx, q, us, sc); bindT(1, tx); glUniform4f(c, q[0], q[1], q[2], 1); glUniform4f(v, -24.f / 34 * us, 1, -sc, 0); } if (k == 2) bindT(1, tScr); } else { glUniform4f(c, q.col[0] * s, q.col[1] * s, q.col[2] * s, q.fl & 8 ? .45f : 1); glUniform4f(m, q.rough * wr, q.metal, q.fl & 32 ? .12f : .8f, q.fl & 16 ? 3.2f : 0); glUniform4f(d, q.dk, q.bump, q.dt == 1 ? 1.19f : 2.4f, q.dt == 1 ? 1 : .16f); }
      glDrawElements(GL_TRIANGLES, g.n, GL_UNSIGNED_INT, (void *)(intptr_t)(g.i0 * 4)); tri(g.n / 3); }
    if (pass == 1) { glDisable(GL_CULL_FACE); glUseProgram(pCrowd.id); glUniform1f(pCrowd["amb"], STAND[lightMode]); glUniform3fv(pCrowd["fan"], 5, &fan[0].x); bindT(1, tCr); drawCrowd(); glUseProgram(pSky.id); glBindVertexArray(vNone); bindT(1, tSky[lightMode + (rain > 0 ? 3 : 0)]); float f = std::tan(cam.fov * .00872664626f), as = f * SW / SH; static const float SKYM[6] = {2, 2, .12f, 1, 1, .12f}; glUniform1f(pSky["sm"], SKYM[lightMode + (rain > 0 ? 3 : 0)]); glUniform3f(pSky["rx"], cam.x.x * as, cam.x.y * as, cam.x.z * as); glUniform3f(pSky["ry"], cam.y.x * f, cam.y.y * f, cam.y.z * f); glUniform3f(pSky["rz"], cam.z.x, cam.z.y, cam.z.z); glDepthFunc(GL_LEQUAL); glDepthMask(GL_FALSE); glDrawArrays(GL_TRIANGLES, 0, 3); tri(1); glDepthMask(GL_TRUE); glDepthFunc(GL_LESS); glBindVertexArray(vSta); } }
}
}
