/* أدوات بطاقة الرسوم: صور وذاكرة وبرامج */
#include "gl.h"
#include <cstdio>
namespace R {
GLuint tex2D(const char *name, bool rep) {
  File f = pakFile(name); if (!f.p) return 0; int h[8]; memcpy(h, f.p, 32); GLuint t; glGenTextures(1, &t); texL.push_back(t); glBindTexture(GL_TEXTURE_2D, t); int w = h[0], H = h[1], b = h[3]; GLenum F = (h[4] ? 0x93D0 : 0x93B0) + (b == 4 ? 0 : b == 5 ? 2 : 4); glTexStorage2D(GL_TEXTURE_2D, h[2], F, w, H);
  const uint8_t *p = f.p + 32; for (int l = 0; l < h[2]; l++) { int n = ((w + b - 1) / b) * ((H + b - 1) / b) * 16; glCompressedTexSubImage2D(GL_TEXTURE_2D, l, 0, 0, w, H, F, n, p); p += n; w = std::max(1, w / 2); H = std::max(1, H / 2); }
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); GLenum W = rep ? GL_REPEAT : GL_CLAMP_TO_EDGE; glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, W); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, W); if (aniso > 1) glTexParameterf(GL_TEXTURE_2D, 0x84FE, std::min(aniso, 8.f)); return t;
}
GLuint raw(GLenum f, int w, int h, GLenum F, GLenum T, const void *d, GLenum filt, bool rep) { GLuint t; glGenTextures(1, &t); texL.push_back(t); glBindTexture(GL_TEXTURE_2D, t); glTexStorage2D(GL_TEXTURE_2D, 1, f, w, h); if (d) glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, F, T, d); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filt); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filt); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, rep ? GL_REPEAT : GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, rep ? GL_REPEAT : GL_CLAMP_TO_EDGE); return t; }
GLuint buffer(GLenum t, size_t n, const void *d, GLenum use) { GLuint b; glGenBuffers(1, &b); bufL.push_back(b); glBindBuffer(t, b); glBufferData(t, n, d, use); return b; }
GLuint vao() { GLuint v; glGenVertexArrays(1, &v); vaoL.push_back(v); glBindVertexArray(v); return v; }
Prog prog(const std::string &vs, const std::string &fs, const char *name) {
#ifdef DUMP_SHADERS
  for (int k = 0; k < 2; k++) if (FILE *f = fopen((std::string(DUMP_SHADERS) + name + (k ? ".frag" : ".vert")).c_str(), "w")) { fputs((k ? fs : vs).c_str(), f); fclose(f); }
#endif
  GLuint p = glCreateProgram(); progL.push_back(p); const std::string *src[2] = {&vs, &fs}; for (int k = 0; k < 2; k++) { GLuint s = glCreateShader(k ? GL_FRAGMENT_SHADER : GL_VERTEX_SHADER); const char *c = src[k]->c_str(); glShaderSource(s, 1, &c, nullptr); glCompileShader(s); GLint ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok); if (!ok) { char L[2048] = ""; glGetShaderInfoLog(s, sizeof L, nullptr, L); gerr = std::string("برنامج ") + name + (k ? " fs: " : " vs: ") + L; } glAttachShader(p, s); glDeleteShader(s); }
  glLinkProgram(p); GLint ok; glGetProgramiv(p, GL_LINK_STATUS, &ok); if (!ok && gerr.empty()) { char L[2048] = ""; glGetProgramInfoLog(p, sizeof L, nullptr, L); gerr = std::string("ربط ") + name + ": " + L; } GLuint u = glGetUniformBlockIndex(p, "Frame"); if (u != GL_INVALID_INDEX) glUniformBlockBinding(p, u, 0); return {p};
}
/* رقم وحدة الصورة ثابت لكل اسم */
void units(const Prog &p) { static const char *N[] = {"shm", "map", "bt", "mt", "skin", "skinN", "kit", "dig", "det", "detN", "gt", "tn", "gl2", "plight", "dtl", "nmap", "env"}; glUseProgram(p.id); for (int i = 0; i < 17; i++) { GLint l = p[N[i]]; if (l >= 0) glUniform1i(l, i); } }
void bindT(int u, GLuint t) { glActiveTexture(GL_TEXTURE0 + u); glBindTexture(GL_TEXTURE_2D, t); }
float s2l(int v) { float c = v / 255.f; return c <= .04045f ? c / 12.92f : std::pow((c + .055f) / 1.055f, 2.4f); }
V3 hex(unsigned h) { return {s2l(h >> 16 & 255), s2l(h >> 8 & 255), s2l(h & 255)}; }
}
