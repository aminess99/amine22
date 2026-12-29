/* صورة الرسم بتنعيم الحواف، ثم التوهج واللمسة الأخيرة */
#include "state.h"
#include "shaders_post.h"
namespace R {
void loadTargets() {
  pPick = prog(S_QV, S_PICK, "pick"); pBlur = prog(S_QV, S_BLUR, "blur"); pLast = prog(S_QV, S_LAST, "last");
  shT = raw(GL_DEPTH_COMPONENT24, 2048, 2048, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL); glGenFramebuffers(1, &shF); glBindFramebuffer(GL_FRAMEBUFFER, shF); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shT, 0); GLenum none = GL_NONE; glDrawBuffers(1, &none); glReadBuffer(GL_NONE);
}
void targets() {
  if (!dirty) return; dirty = false; if (fbo) { glDeleteFramebuffers(1, &fbo); glDeleteFramebuffers(1, &fboR); glDeleteFramebuffers(2, blF); glDeleteTextures(1, &scT); glDeleteTextures(2, blT); glDeleteRenderbuffers(1, &rbC); glDeleteRenderbuffers(1, &rbD); rbC = 0; }
  float s = ql.high ? 1.f : .7f; int big = std::max(SW, SH), cap = ql.high ? 2560 : 1600; if (big * s > cap) s = (float)cap / big; RW = std::max(16, (int)(SW * s)) & ~1; RH = std::max(16, (int)(SH * s)) & ~1; auto T2 = [](GLenum f, int w, int h) { GLuint t; glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t); glTexStorage2D(GL_TEXTURE_2D, 1, f, w, h); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); return t; };
  GLint ms = 4; glGetIntegerv(GL_MAX_SAMPLES, &ms); ms = std::min(4, ms); glActiveTexture(GL_TEXTURE0); scT = T2(GL_RGBA8, RW, RH); glGenFramebuffers(1, &fbo); glGenFramebuffers(1, &fboR); glGenRenderbuffers(1, &rbD); glBindRenderbuffer(GL_RENDERBUFFER, rbD);
  if (implicitMS) { rbMS(GL_RENDERBUFFER, ms, GL_DEPTH_COMPONENT24, RW, RH); glBindFramebuffer(GL_FRAMEBUFFER, fbo); texMS(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, scT, 0, ms); }
  else { glRenderbufferStorageMultisample(GL_RENDERBUFFER, ms, GL_DEPTH_COMPONENT24, RW, RH); glGenRenderbuffers(1, &rbC); glBindRenderbuffer(GL_RENDERBUFFER, rbC); glRenderbufferStorageMultisample(GL_RENDERBUFFER, ms, GL_RGBA8, RW, RH); glBindFramebuffer(GL_FRAMEBUFFER, fboR); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, scT, 0); glBindFramebuffer(GL_FRAMEBUFFER, fbo); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, rbC); }
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbD); GLenum r = glCheckFramebufferStatus(GL_FRAMEBUFFER); if (r != GL_FRAMEBUFFER_COMPLETE) { if (implicitMS) { implicitMS = false; dirty = true; targets(); return; } gerr = "صورة الرسم " + std::to_string(r); }
  glGenFramebuffers(2, blF); for (int i = 0; i < 2; i++) { blT[i] = T2(GL_RGBA8, std::max(1, RW / 4), std::max(1, RH / 4)); glBindFramebuffer(GL_FRAMEBUFFER, blF[i]); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, blT[i], 0); }
}
void post(GLuint target) {
  glDisable(GL_DEPTH_TEST); glBindVertexArray(vNone); int bw = std::max(1, RW / 4), bh = std::max(1, RH / 4); auto pass = [&](const Prog &p, GLuint src, GLuint f, float x, float y) { glBindFramebuffer(GL_FRAMEBUFFER, f); glUseProgram(p.id); bindT(0, src); glUniform1i(p["src"], 0); glUniform2f(p["px"], x, y); glDrawArrays(GL_TRIANGLES, 0, 3); };
  glViewport(0, 0, bw, bh); pass(pPick, scT, blF[0], 1.f / RW, 1.f / RH); for (int i = 0; i < 2; i++) { pass(pBlur, blT[0], blF[1], 1.f / bw, 0); pass(pBlur, blT[1], blF[0], 0, 1.f / bh); }
  static const float A[3] = {.13f, .3f, .42f}; glViewport(0, 0, SW, SH); bindT(1, blT[0]); glUseProgram(pLast.id); glUniform1i(pLast["blo"], 1); glUniform1f(pLast["amt"], A[lightMode]); pass(pLast, scT, target, 1.f / RW, 1.f / RH);
}
}
