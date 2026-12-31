/* ما فوق العشب: ظلال التلامس وهالات الكشافات، وعلامات اللعب (الحلقة والسهم وخط التمرير) */
#include "state.h"
#include "shaders.h"
#include "shaders_stadium.h"
namespace R {
struct Bl { float p[4], c[4]; }; static std::vector<Bl> bl; static int nb = 0; static std::vector<Mark> mk[2];
static const char *S_MV = R"(layout(location=0) in vec3 pos;layout(location=1) in vec4 col;out vec4 vC;void main(){vC=col;gl_Position=VP*vec4(pos,1.);})", *S_MF = R"(#version 300 es
precision mediump float;in vec4 vC;out vec4 O;void main(){O=vC;})";
void loadMarks() {
  vBlob = vao(); bBlob = buffer(GL_ARRAY_BUFFER, 64, nullptr, GL_STREAM_DRAW); for (int i = 0; i < 2; i++) { glEnableVertexAttribArray(i); glVertexAttribDivisor(i, 1); } vMark = vao(); bMark = buffer(GL_ARRAY_BUFFER, 64, nullptr, GL_STREAM_DRAW); glEnableVertexAttribArray(0); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Mark), nullptr); glEnableVertexAttribArray(1); glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Mark), (void *)12);
  pBlob = prog(std::string(S_HEAD) + S_BV, std::string(S_HEAD) + S_FRAG + S_BF, "blob"); units(pBlob); pMark = prog(std::string(S_HEAD) + S_MV, S_MF, "mark"); units(pMark);
}
void markTri(bool top, V3 a, V3 b, V3 c, V3 k, float al) { for (V3 v : {a, b, c}) mk[top].push_back({{v.x, v.y, v.z}, {k.x, k.y, k.z, al}}); }
void markRing(bool top, V3 o, V3 u, V3 v, float r0, float r1, V3 k, float al, int n) { for (int i = 0; i < n; i++) { float a = i * 6.2831853f / n, b = (i + 1) * 6.2831853f / n; V3 A = u * std::cos(a) + v * std::sin(a), B = u * std::cos(b) + v * std::sin(b); markTri(top, o + A * r1, o + B * r1, o + B * r0, k, al); if (r0 > 0) markTri(top, o + A * r1, o + B * r0, o + A * r0, k, al); } }
void clearMarks() { mk[0].clear(); mk[1].clear(); }
void drawMarks(bool top) { auto &q = mk[top]; if (q.empty()) return; glUseProgram(pMark.id); glBindVertexArray(vMark); glBindBuffer(GL_ARRAY_BUFFER, bMark); glBufferData(GL_ARRAY_BUFFER, q.size() * sizeof(Mark), q.data(), GL_STREAM_DRAW); if (top) glDisable(GL_DEPTH_TEST); else { glEnable(GL_POLYGON_OFFSET_FILL); glPolygonOffset(-3, -3); } glDrawArrays(GL_TRIANGLES, 0, (int)q.size()); tri((int)q.size() / 3); glEnable(GL_DEPTH_TEST); glDisable(GL_POLYGON_OFFSET_FILL); }
static void at0(int i) { glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 32, (void *)(intptr_t)(i * 32)); glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 32, (void *)(intptr_t)(i * 32 + 16)); }
void drawBlobs(const float *ro) {
  bl.clear(); for (int i = 0; i < NP; i++) if (shown[i] && !ql.high) { bl.push_back({{at[i].x, .022f, at[i].z, .6f}, {0, .063f, 0, .55f}}); /* ظل صغير تحت كل قدم: يشتد وهي على الأرض ويختفي وهي مرفوعة */ static int ft[2] = {-1, -1}; if (ft[0] < 0) { ft[0] = ft[1] = 0; for (int s = 0; s < 2; s++) for (int b = 0; b < NB; b++) if ((s ? bP[b].x > .02f : bP[b].x < -.02f) && (!ft[s] || bP[b].y < bP[ft[s]].y)) ft[s] = b; } V3 d = V3{at[i].x, 0, at[i].z} - cam.p; if (dot(d, d) < 2500) for (int b : ft) { const float *m = bones + (i * TW + b * 3) * 4; float q[3] = {bP[b].x, 0, bP[b].z - .05f}, y = m[4] * q[0] + m[5] * q[1] + m[6] * q[2] + m[7], k = 1 - clampf(y / .16f, 0, 1); if (k > .05f) bl.push_back({{m[0] * q[0] + m[1] * q[1] + m[2] * q[2] + m[3], .021f, m[8] * q[0] + m[9] * q[1] + m[10] * q[2] + m[11], .2f}, {0, .035f, 0, k * .95f}}); } } bl.push_back({{ball.x, .02f, ball.z, .15f + ball.y * .22f}, {.012f, .05f, .022f, std::exp(-ball.y * 3.2f + .35f)}}); nb = (int)bl.size();
  if (LAMP[lightMode] > 0) for (const Lamp &l : lamps) { int s = std::fabs(l.z) - 41 > std::fabs(l.x) - 60 ? (l.z < 0 ? 1 : 3) : l.x > 0 ? 2 : 4; if (l.k < 15 && ro[s] >= roofH[s - 1] - 1.5f) continue; bl.push_back({{l.x, l.y, l.z, -l.k * (rain > 0 ? 1.35f : 1)}, {1, .97f, .9f, LAMP[lightMode]}}); }
  glBindVertexArray(vBlob); glBindBuffer(GL_ARRAY_BUFFER, bBlob); glBufferData(GL_ARRAY_BUFFER, bl.size() * sizeof(Bl), bl.data(), GL_STREAM_DRAW); glUseProgram(pBlob.id); glUniform3f(pBlob["rx"], cam.x.x, cam.x.y, cam.x.z); glUniform3f(pBlob["ry"], cam.y.x, cam.y.y, cam.y.z); glEnable(GL_POLYGON_OFFSET_FILL); glPolygonOffset(-2, -2); at0(0); glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, nb); tri(nb * 2); glDisable(GL_POLYGON_OFFSET_FILL);
}
void drawHalos() { int n = (int)bl.size() - nb; if (!n) return; glUseProgram(pBlob.id); glBindVertexArray(vBlob); glBindBuffer(GL_ARRAY_BUFFER, bBlob); at0(nb); glBlendFunc(GL_ONE, GL_ONE); glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, n); tri(n * 2); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); }
}
