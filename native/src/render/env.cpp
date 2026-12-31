/* خريطة الانعكاس: ست صور للملعب من وسطه (سماء ومدرج وكشافات وعشب) بمدى ضوء واسع. تُصوَّر مرة واحدة حين يتغير الملعب أو الوقت أو الطقس، فلا تكلف شيئاً أثناء اللعب */
#include "state.h"
namespace R {
constexpr int ES = 128; static GLuint fb, rb, dummy;
static GLuint cube(int s, int lv) { GLuint t; glGenTextures(1, &t); texL.push_back(t); glActiveTexture(GL_TEXTURE16); glBindTexture(GL_TEXTURE_CUBE_MAP, t); glTexStorage2D(GL_TEXTURE_CUBE_MAP, lv, GL_RGB10_A2, s, s); glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, lv > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST); glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR); return t; }
static int key = -1;
void loadEnv() {
  key = -1; dummy = cube(1, 1); uint32_t z = 0; for (int i = 0; i < 6; i++) glTexSubImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, 0, 0, 1, 1, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV, &z); tEnv = cube(ES, 8);
  glGenFramebuffers(1, &fb); glGenRenderbuffers(1, &rb); glBindRenderbuffer(GL_RENDERBUFFER, rb); glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, ES, ES); glBindFramebuffer(GL_FRAMEBUFFER, fb); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rb);
}
void envStep() {
  int k = stadiumNow + lightMode * 8 + (rain > 0) * 32 + fansNow * 64; if (k == key) return; key = k; View keep = cam; int sw = SW, sh = SH; float ow = U.opt[3]; SW = SH = ES; U.opt[3] = 1;
  static const V3 X[6] = {{0, 0, -1}, {0, 0, 1}, {1, 0, 0}, {1, 0, 0}, {1, 0, 0}, {-1, 0, 0}}, Y[6] = {{0, -1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}, {0, -1, 0}, {0, -1, 0}}; const float ro[5] = {-99, -99, -99, -99, -99};
  bindT(0, shT); glActiveTexture(GL_TEXTURE16); glBindTexture(GL_TEXTURE_CUBE_MAP, dummy); glBindFramebuffer(GL_FRAMEBUFFER, fb); glViewport(0, 0, ES, ES);
  for (int f = 0; f < 6; f++) { cam.p = {0, 2, 0}; cam.x = X[f]; cam.y = Y[f]; cam.z = cross(X[f], Y[f]); cam.fov = 90; uniforms(); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + f, tEnv, 0); glDisable(GL_BLEND); glDepthMask(GL_TRUE); glEnable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); drawTurf(); drawStadium(ro); }
  glDisable(GL_BLEND); glDepthMask(GL_TRUE); glDisable(GL_CULL_FACE); glActiveTexture(GL_TEXTURE16); glBindTexture(GL_TEXTURE_CUBE_MAP, tEnv); glGenerateMipmap(GL_TEXTURE_CUBE_MAP); cam = keep; SW = sw; SH = sh; U.opt[3] = ow;
}
}
