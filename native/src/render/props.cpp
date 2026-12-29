/* القوائم والشباك والأعلام ولوحات الإعلان والكرة */
#include "state.h"
#include "shaders.h"
#include "shaders_stadium.h"
namespace R {
void loadProps() {
  { File f = pakFile("props.dat"); if (!f.p) return; Rd r{f.p}; int nv = r.i(), ni = r.i(); r.is(pr, 12); vObj = vao(); buffer(GL_ARRAY_BUFFER, nv * 32, r.p); r.p += nv * 32; for (int i = 0; i < 3; i++) { glEnableVertexAttribArray(i); glVertexAttribPointer(i, i < 2 ? 3 : 2, GL_FLOAT, GL_FALSE, 32, (void *)(intptr_t)(i * 12)); } buffer(GL_ELEMENT_ARRAY_BUFFER, ni * 4, r.p); }
  tBall = tex2D("ball.tex"); tBallN = tex2D("ball_n.tex"); tNet = tex2D("net.tex"); std::string H = S_HEAD, D3 = "#version 300 es\n#define DEPTH\n"; pObj = prog(H + S_OV, H + S_FRAG + S_OF, "obj"); pObjD = prog(D3 + (H + S_OV).substr(16), "#version 300 es\nprecision mediump float;void main(){}", "objD"); units(pObj); units(pObjD); glUseProgram(pObjD.id); glUniform4f(pObjD["uvt"], 1, 1, 0, 0);
}
void m4(const Prog &p, const char *n, const M4 &m) { glUniformMatrix4fv(p[n], 1, GL_FALSE, m.m); }
void drawProp(int k) { glDrawElements(GL_TRIANGLES, pr[k * 2 + 1], GL_UNSIGNED_INT, (void *)(intptr_t)(pr[k * 2] * 4)); tri(pr[k * 2 + 1] / 3); }
M4 ballM() { M4 m = ID; for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) m.m[c * 4 + r] = ballR.m[r * 3 + c]; m.m[12] = ball.x; m.m[13] = ball.y + .015f; m.m[14] = ball.z; return m; }
void spinBall(V3 ax, float a) { ballR = mul(rotAxis(ax, a), ballR); } void netHit(int s, float y, float z, float a) { hit = {s, y, z, a, 0}; }
void drawGoals() {
  static const float L3[3][4] = {{.68f, .68f, .68f, 1}, {.68f, .68f, .68f, 1}, {.68f, .68f, .68f, 1}}; glUseProgram(pObj.id); glBindVertexArray(vObj); GLint uM = pObj["M"], uK = pObj["kind"], uC = pObj["col"], uX = pObj["mat"], uT = pObj["uvt"], uW = pObj["wav"]; glUniformMatrix4fv(uM, 1, GL_FALSE, ID.m); glUniform4f(uT, 1, 1, 0, 0); glUniform1f(uW, 0); bindT(1, tWhite); glUniform1i(uK, 0); V3 pc = hex(0xf3f4f1); glUniform4f(uC, pc.x, pc.y, pc.z, 1); glUniform4f(uX, .35f, .12f, .8f, 0); drawProp(POST); pc = hex(0xc9ced3); glUniform4f(uC, pc.x, pc.y, pc.z, 1); glUniform4f(uX, .45f, .55f, 1, 0); drawProp(STAY); pc = hex(0xe5322d); glUniform1i(uK, 2); glUniform1f(uW, 1); glUniform4f(uC, pc.x, pc.y, pc.z, 1); glUniform4f(uX, .8f, 0, 0, 0); drawProp(FLAG); glUniform1f(uW, 0); glUniform1i(uK, 3); bindT(1, tLed); glUniform4fv(uC, 1, L3[lightMode]); glUniform4f(uT, 1, 1, std::fmod((float)W * .012f, 1.f), 0); drawProp(BOARD);
  glUniform1i(uK, 4); glUniform4f(uT, 1, -1, 0, 1); glUniform4f(uC, 1, 1, 1, 1); glUniform4f(uX, .45f, 0, .55f, 0); bindT(1, tBall); bindT(15, tBallN); M4 bm = ballM(); glUniformMatrix4fv(uM, 1, GL_FALSE, bm.m); drawProp(BALL);
}
void drawNets() { float a = hit.t < 2.2f ? hit.a * std::exp(-hit.t * 2.4f) * (.35f + .65f * std::cos(hit.t * 9)) : 0; glUseProgram(pObj.id); glBindVertexArray(vObj); m4(pObj, "M", ID); glUniform1i(pObj["kind"], 1); glUniform1f(pObj["wav"], 0); glUniform4f(pObj["uvt"], 1, 1, 0, 0); glUniform4f(pObj["col"], 1, 1, 1, .92f); glUniform4f(pObj["nh"], (float)hit.s, hit.y, hit.z, a); bindT(1, tNet); drawProp(NET); glUniform4f(pObj["nh"], 0, 0, 0, 0); }
}
