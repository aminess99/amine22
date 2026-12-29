/* أدوات بطاقة الرسوم */
#pragma once
#include "../assets/pak.h"
#include "../mathx.h"
#include <GLES3/gl3.h>
#include <GLES2/gl2ext.h>
#include <string>
#include <vector>
namespace R {
inline std::vector<GLuint> texL, bufL, vaoL, progL; inline float aniso = 1; inline std::string gerr;
struct Prog { GLuint id = 0; GLint operator[](const char *n) const { return glGetUniformLocation(id, n); } };
GLuint tex2D(const char *name, bool rep = true);
GLuint raw(GLenum f, int w, int h, GLenum F, GLenum T, const void *d, GLenum filt, bool rep = false);
GLuint buffer(GLenum t, size_t n, const void *d, GLenum use = GL_STATIC_DRAW);
GLuint vao();
Prog prog(const std::string &vs, const std::string &fs, const char *name);
void units(const Prog &p); void bindT(int unit, GLuint t);
float s2l(int v); V3 hex(unsigned h);
}
