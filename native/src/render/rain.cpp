/* المطر: خيوط حول الكاميرا ورذاذ على العشب. كله في بطاقة الرسوم بلا ذاكرة: كل قطرة تُحسب من رقمها */
#include "state.h"
#include "shaders.h"
#include "shaders_rain.h"
namespace R {
static Prog pRain, pDrop;
void loadRain() { std::string H = S_HEAD; pRain = prog(H + S_RV, H + S_RF, "rain"); pDrop = prog(H + S_DV, H + S_DF, "drops"); }
void drawRain() {
  if (rain <= 0) return; glBindVertexArray(vNone); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
  int k = ql.high ? 420 : 180; glUseProgram(pDrop.id); glUniform2f(pDrop["o"], cam.p.x - cam.z.x * 26, cam.p.z - cam.z.z * 26); glUniform1f(pDrop["px"], RH / 720.f); glDrawArrays(GL_POINTS, 0, k); st.draws++;
  int n = ql.high ? 1700 : 700; glUseProgram(pRain.id); glUniform3f(pRain["rx"], cam.x.x, cam.x.y, cam.x.z); glUniform1f(pRain["wd"], 1.3f * 2 * std::tan(cam.fov * .00872664626f) / RH); glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, n); tri(n * 2);
}
}
