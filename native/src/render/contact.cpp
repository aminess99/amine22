/* ظلمة التلامس تحت اللاعب، وظلال الكشافات الأخرى في الليل والغروب */
#include "state.h"
#include "shaders.h"
#include "shaders_contact.h"
namespace R {
static Prog pAO; static GLuint vAO, bAO; static std::vector<float> ins;
void loadContact() {
  pAO = prog(std::string(S_HEAD) + S_AV, std::string(S_HEAD) + S_FRAG + S_AF, "contact"); units(pAO); vAO = vao(); bAO = buffer(GL_ARRAY_BUFFER, 64, nullptr, GL_STREAM_DRAW); glEnableVertexAttribArray(0); glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, nullptr); glVertexAttribDivisor(0, 1);
  /* قدم، ركبة، حوض، قدم، ركبة، صدر، رأس، مرفق، يد، مرفق، يد */ static const int B[11] = {15, 14, 0, 19, 18, 2, 4, 7, 8, 11, 12}; float J[44]; for (int i = 0; i < 11; i++) { V3 p = bP[B[i]]; if (i == 0 || i == 3) p.z += .05f, p.y -= .02f; if (i == 5) p.y += .15f; if (i == 6) p.y += .1f; J[i * 4] = p.x; J[i * 4 + 1] = p.y; J[i * 4 + 2] = p.z; J[i * 4 + 3] = B[i]; } glUniform4fv(pAO["J"], 11, J);
  V3 L[3] = {norm({.62f, .8f, .5f}), norm({.62f, .8f, -.5f}), norm({-.62f, .8f, -.5f})}; glUniform3fv(pAO["ld"], 3, &L[0].x);
}
void drawContact() {
  if (!ql.high) return; ins.clear(); float am = grades[lightMode].lampShadow; for (int i = 0; i < NP; i++) if (shown[i]) { V3 d = at[i] - cam.p; float z = -dot(d, cam.z); if (z < -2 || z > 90) continue; ins.push_back(i); ins.push_back(-1); if (am > 0) for (int k = 0; k < (ql.level > 1 ? 3 : 1); k++) { ins.push_back(i); ins.push_back(k); } }
  if (ins.empty()) return; glUseProgram(pAO.id); glUniform1f(pAO["amt"], am); glBindVertexArray(vAO); glBindBuffer(GL_ARRAY_BUFFER, bAO); glBufferData(GL_ARRAY_BUFFER, ins.size() * 4, ins.data(), GL_STREAM_DRAW); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE); glEnable(GL_POLYGON_OFFSET_FILL); glPolygonOffset(-1, -1); int n = (int)ins.size() / 2; glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, n); tri(n * 2); glDisable(GL_POLYGON_OFFSET_FILL);
}
}
