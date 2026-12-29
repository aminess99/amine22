#include "paint.h"
#include "text.h"
#include "../render/gl.h"
namespace Ui {
float SL = 0, SR = 0, W = 800, H = 360; static float dp = 1; static int PW = 1, PH = 1; static bool lin_ = false;
struct V { float p[2], t[2], c[4], b[4], k; }; static std::vector<V> v; static GLuint va = 0, vb = 0, pr = 0; static GLint uS, uT, uF;
static const char *VS = R"(#version 300 es
layout(location=0) in vec2 p;layout(location=1) in vec2 t;layout(location=2) in vec4 c;layout(location=3) in vec4 b;layout(location=4) in float k;uniform vec2 scr;uniform float fl;out vec2 vT;out vec4 vC;out vec4 vB;flat out float vK;void main(){vT=t;vC=c;vB=b;vK=k;gl_Position=vec4(p/scr*2.-1.,0.,1.);gl_Position.y*=fl;})";
/* k: 0 حرف، 1 مستطيل مستدير (b.w نعومة الحافة)، 2 إطار (b.w سماكته)، 3 حلقة تمتلئ، 4 مثلث */
static const char *FS = R"(#version 300 es
precision highp float;in vec2 vT;in vec4 vC,vB;flat in float vK;out vec4 O;uniform sampler2D ui;
float box(vec2 q,vec3 b){vec2 d=abs(q)-b.xy+b.z;return length(max(d,0.))+min(max(d.x,d.y),0.)-b.z;}
void main(){float a;vec4 c=vC;if(vK<.5)a=texture(ui,vT).r;else if(vK<1.5){float d=box(vT,vB.xyz);a=vB.w>1.?smoothstep(vB.w,-vB.w*.6,d):clamp(.5-d,0.,1.);}else if(vK<2.5){float d=box(vT,vB.xyz);a=clamp(.5-max(d,-d-vB.w),0.,1.);}
else if(vK<3.5){float l=length(vT);a=clamp(.5-max(l-vB.x,vB.y-l),0.,1.);float t=fract(atan(vT.x,-vT.y)*.1591549+1.);if(t>vB.z)c.a*=vB.w;}else{vec3 w=fwidth(vB.xyz),q=vB.xyz/max(w,vec3(1e-6));a=clamp(min(q.x,min(q.y,q.z))+.5,0.,1.);}
O=vec4(c.rgb,c.a*a);})";
Col rgba(unsigned h, float a) { return {(h >> 16 & 255) / 255.f, (h >> 8 & 255) / 255.f, (h & 255) / 255.f, a}; }
bool init(std::string &err) { va = R::vao(); vb = R::buffer(GL_ARRAY_BUFFER, 64, nullptr, GL_STREAM_DRAW); int o = 0, n[5] = {2, 2, 4, 4, 1}; for (int i = 0; i < 5; i++) { glEnableVertexAttribArray(i); glVertexAttribPointer(i, n[i], GL_FLOAT, GL_FALSE, sizeof(V), (void *)(intptr_t)(o * 4)); o += n[i]; } glBindVertexArray(0); R::gerr.clear(); pr = R::prog(VS, FS, "ui").id; uS = glGetUniformLocation(pr, "scr"); uT = glGetUniformLocation(pr, "ui"); uF = glGetUniformLocation(pr, "fl"); if (!R::gerr.empty()) { err = R::gerr; return false; } return Text::init(err); }
void quit() { Text::quit(); }
void begin(int pw, int ph, float d, bool board) { PW = pw; PH = ph; dp = d; W = pw / d; H = ph / d; lin_ = board; v.clear(); }
static Col cv(Col c) { if (lin_) for (float *q : {&c.r, &c.g, &c.b}) *q = R::s2l((int)(*q * 255 + .5f)); return c; }
static void flush() { if (v.empty()) return; glUseProgram(pr); glUniform1i(uT, 0); glUniform2f(uS, (float)PW, (float)PH); glUniform1f(uF, lin_ ? 1.f : -1.f); glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, Text::tex()); glBindVertexArray(va); glBindBuffer(GL_ARRAY_BUFFER, vb); glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(V), v.data(), GL_STREAM_DRAW); glDrawArrays(GL_TRIANGLES, 0, (int)v.size()); v.clear(); }
void end(unsigned target) { glBindFramebuffer(GL_FRAMEBUFFER, target); glViewport(0, 0, PW, PH); glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glEnable(GL_BLEND); glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA); flush(); glDisable(GL_BLEND); glBindVertexArray(0); }
/* مستطيل بالنقاط مع هامش للحافة الناعمة */
static void quad(float x, float y, float w, float h, float m, Col a, Col b, const float q[4], float k) { x *= dp; y *= dp; w *= dp; h *= dp; a = cv(a); b = cv(b); float X[2] = {x - m, x + w + m}, Y[2] = {y - m, y + h + m}; static const int I[6] = {0, 1, 2, 2, 1, 3}; for (int i : I) { int s = i & 1, t = i >> 1; Col c = t ? b : a; v.push_back({{X[s], Y[t]}, {X[s] - x - w / 2, Y[t] - y - h / 2}, {c.r, c.g, c.b, c.a}, {q[0], q[1], q[2], q[3]}, k}); } }
void grad(float x, float y, float w, float h, Col a, Col b, float r) { float q[4] = {w * dp / 2, h * dp / 2, std::min({r * dp, w * dp / 2, h * dp / 2}), 0}; quad(x, y, w, h, 1, a, b, q, 1); } void rect(float x, float y, float w, float h, Col c, float r) { grad(x, y, w, h, c, c, r); }
void line(float x, float y, float w, float h, float r, float t, Col c) { float q[4] = {w * dp / 2, h * dp / 2, std::min({r * dp, w * dp / 2, h * dp / 2}), t * dp}; quad(x, y, w, h, 1, c, c, q, 2); } void shadow(float x, float y, float w, float h, float r, float bl, Col c) { float q[4] = {w * dp / 2, h * dp / 2, std::min({r * dp, w * dp / 2, h * dp / 2}), std::max(1.01f, bl * dp)}; quad(x, y, w, h, bl * dp + 1, c, c, q, 1); }
void dial(float x, float y, float r, float t, float f, Col c, Col rest) { float q[4] = {r * dp, (r - t) * dp, f, rest.a / std::max(.001f, c.a)}; quad(x - r, y - r, r * 2, r * 2, 1, c, c, q, 3); }
void tri(float x0, float y0, float x1, float y1, float x2, float y2, Col c) { c = cv(c); float X[3] = {x0, x1, x2}, Y[3] = {y0, y1, y2}; for (int i = 0; i < 3; i++) v.push_back({{X[i] * dp, Y[i] * dp}, {0, 0}, {c.r, c.g, c.b, c.a}, {(float)(i == 0), (float)(i == 1), (float)(i == 2), 0}, 4}); }
float textW(std::string_view s, Font f, float z) { return Text::shape(s, f).w * z; }
float text(std::string_view s, float x, float y, Font f, float z, Col c, Al al, float mx, float sh) {
  const Text::Line &L = Text::shape(s, f); float w = L.w * z; if (mx > 0 && w > mx) { z *= mx / w; w = mx; } float as, de; Text::metrics(f, as, de); int px = std::max(4, (int)std::lround(z * dp)); float X = (al == CENTER ? x - w / 2 : al == RIGHT ? x - w : x) * dp, Y = std::round((y + (as - de) * z / 2) * dp);
  auto pass = [&](float dx, float dy, Col k) { k = cv(k); for (auto &g : L.g) { const Text::G *q = Text::glyph(g.font, g.id, px); if (!q) return false; if (!q->w) continue; float gx = std::round(X + g.x * z * dp) + q->ox + dx, gy = Y + g.y * z * dp + q->oy + dy, A = 1.f / Text::AT; static const int I[6] = {0, 1, 2, 2, 1, 3}; for (int i : I) { int s1 = i & 1, t1 = i >> 1; v.push_back({{gx + s1 * q->w, gy + t1 * q->h}, {(q->x + s1 * q->w) * A, (q->y + t1 * q->h) * A}, {k.r, k.g, k.b, k.a}, {0, 0, 0, 0}, 0}); } } return true; };
  size_t at = v.size(); auto all = [&] { if (sh > 0) { Col k{0, 0, 0, c.a * sh}; float d = std::max(1.f, dp); for (auto &o : {std::pair<float, float>{-d, 0}, {d, 0}, {0, -d}, {0, d * 1.6f}}) if (!pass(o.first, o.second, k)) return false; } return pass(0, 0, c); };
  if (!all()) { /* امتلأت لوحة الحروف: تُفرّغ ويُعاد الرسم في اللقطة القادمة */ v.resize(at); Text::clear(); all(); } return w;
}
}
