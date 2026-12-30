/* كل شرارة تُحسب في بطاقة الرسوم من رقمها وعمرها: لا ذاكرة ولا حساب على المعالج */
#include "show.h"
#include "state.h"
#include "shaders.h"
namespace R {
/* kind 0: زهرة تنفجر. 1: نافورة شرر. 2: ومضات (مواضعها في pt) */
static const char *S_FV = R"(uniform vec4 at,col,alt;uniform float age,seed,px;uniform int kind;uniform vec4 pt[8];out vec4 vC;
void main(){int id=gl_VertexID;if(kind==2){vec4 q=pt[id];vC=vec4(1.,1.,1.,q.w>0.?1.:0.);gl_Position=VP*vec4(q.xyz,1.);gl_PointSize=clamp(q.w*620./gl_Position.w,1.,90.)*px;return;}
int k=id&3;float n=float(id>>2)+1.;vec3 r=fract(sin(vec3(n*12.9898+seed,n*78.233+seed*1.7,n*39.425+seed*2.3))*vec3(43758.55,22578.15,19642.35));float a=age-float(k)*.02;vec3 p;float s,w;
if(kind==0){if(age<0.){p=at.xyz+vec3(sin(age*9.+seed)*.3,(age-float(k)*.012-r.x*.05)*34.,0.);s=.55;w=smoothstep(-.8,-.6,age)*.5;}
else{a=max(a,0.);float z=r.x*2.-1.,f=r.y*6.2832,q=sqrt(1.-z*z),v=at.w*(.72+.28*r.z);vec3 d=vec3(q*cos(f),z,q*sin(f));p=at.xyz+d*v*(1.-exp(-2.4*a))/2.4;p.y-=2.1*a*a;w=pow(max(0.,1.-a/(1.35+r.z*.5)),.75)*(1.-float(k)*.2)*(a>.7?.55+.45*step(.4,fract(r.x*7.+age*11.)):1.)*1.35;s=1.9-float(k)*.3+2.6*exp(-a*14.);}}
else{float L=.95+r.z*.35,f=fract(age/L+r.x),t=max(0.,f*L-float(k)*.022);float g=step(f*L,age);p=at.xyz+vec3((r.y-.5)*2.6*t,at.w*(.8+.2*r.z)*t-5.2*t*t,(r.x-.5)*2.6*t);w=g*(1.-f)*(1.-float(k)*.22)*(1.-smoothstep(2.6,3.4,age));s=.95;}
vC=vec4(mix(col.rgb,alt.rgb,step(.62,r.z)),w);if(k==0)vC.rgb=mix(vC.rgb,vec3(1.),.22);gl_Position=VP*vec4(p,1.);gl_PointSize=clamp(s*330./gl_Position.w,2.5,30.)*px;})";
static const char *S_FF = R"(#version 300 es
precision mediump float;in vec4 vC;out vec4 O;void main(){float d=length(gl_PointCoord-.5)*2.;if(d>1.||vC.a<=.003)discard;float c=1.-d,k=1.-smoothstep(.15,.5,d),i=min(1.,(c*c*.8+k*1.2)*vC.a);O=vec4(min(vec3(1.),vC.rgb*i*1.25+vec3(k*vC.a*.12)),i*.9);})";
static Prog pFire; static float clk = -1; static V3 spot[16]; /* أين تنفجر كل زهرة: يُحسب عند إطلاقها */ static int sd = 1; static bool big_ = false; static V3 ca, cb; static GLuint tLedG, fbLedG; static float fl[8][4]; static int fn = 0;
void loadShow() {
  pFire = prog(std::string(S_HEAD) + S_FV, S_FF, "fire"); tLedG = raw(GL_RGBA8, LEDW, LEDH, GL_RGBA, GL_UNSIGNED_BYTE, nullptr, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); glGenFramebuffers(1, &fbLedG); glBindFramebuffer(GL_FRAMEBUFFER, fbLedG); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tLedG, 0); clk = -1; fn = 0;
}
unsigned ledFbo() { return fbLedG; } float ledTime() { return clk; } void showStep(float h) { if (clk >= 0) clk += h; }
static V3 lively(V3 c) { float m = std::max(c.x, std::max(c.y, c.z)); if (m < .25f) return {1, .82f, .35f}; return c * (1 / m); } /* فريق بقميص داكن: ذهبي */
void celebrate(int side, const std::string &a, const std::string &b, bool full) { clk = 0; for (V3 &p : spot) p.y = -1; sd = side < 0 ? -1 : 1; ca = lively(rgb(a)); cb = lively(rgb(b)); big_ = full; } void calm() { clk = -1; }
void flash(V3 at, float s) { if (fn < 8) { fl[fn][0] = at.x; fl[fn][1] = at.y; fl[fn][2] = at.z; fl[fn++][3] = s; } }
/* صورة اللوحات الآن وسطوعها وسرعتها */
bool ledNow(GLuint &tex, float *k, float &u, float &scroll) { float t = ledTime(); if (t < 0) { tex = tLed; u = 1; scroll = std::fmod((float)W * .012f, 1.f); return false; } tex = tLedG; u = 2; scroll = std::fmod((float)W * .06f, 1.f); float q = t < 3.2f ? (std::fmod(t, .36f) < .18f ? 1.55f : .5f) : 1.05f + .3f * std::sin(t * 5); for (int i = 0; i < 3; i++) k[i] *= q; return true; }
/* مكان تراه الكاميرا الآن: على حدود الملعب، في النصف الأعلى من الصورة. u من اليسار إلى اليمين، v من وسط الصورة إلى أعلاها */
static V3 skyAt(float u, float v) {
  float f = std::tan(cam.fov * .00872664626f), as = f * SW / SH; V3 d = norm(cam.z * -1.f + cam.x * (u * .85f * as) + cam.y * ((.2f + v * .62f) * f)), h{d.x, 0, d.z}; float l = len(h); h = h * (1 / std::max(l, .01f)); float D = 90; if (std::fabs(h.x) > .01f) D = std::min(D, ((h.x > 0 ? 55.f : -55.f) - cam.p.x) / h.x); if (std::fabs(h.z) > .01f) D = std::min(D, ((h.z > 0 ? 36.f : -36.f) - cam.p.z) / h.z); D = std::max(D, 26.f);
  V3 p = cam.p + d * (D / std::max(l, .2f)); p.y = clampf(p.y, 5, 24); return p;
}
void drawShow() {
  float t = ledTime(); if (t < 0 && !fn) return; glUseProgram(pFire.id); glBindVertexArray(vNone); glEnable(GL_BLEND); glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE); glUniform1f(pFire["px"], RH / 720.f); GLint uA = pFire["at"], uC = pFire["col"], uL = pFire["alt"], uG = pFire["age"], uS = pFire["seed"], uK = pFire["kind"];
  if (fn) { glUniform1i(uK, 2); glUniform4fv(pFire["pt"], 8, fl[0]); glDrawArrays(GL_POINTS, 0, fn); st.draws++; fn = 0; }
  if (t >= 0 && t < 9) { const V3 gold{1, .78f, .3f}, pal[4] = {ca, gold, cb, {1, 1, 1}}; auto one = [&](int kind, V3 p, float v, float age, float seed, V3 a, V3 b, int n) { glUniform1i(uK, kind); glUniform4f(uA, p.x, p.y, p.z, v); glUniform4f(uC, a.x, a.y, a.z, 1); glUniform4f(uL, b.x, b.y, b.z, 1); glUniform1f(uG, age); glUniform1f(uS, seed); glDrawArrays(GL_POINTS, 0, n * 4); st.draws++; };
    /* نوافير على جانبي المرمى */ if (t < 3.4f) for (int i = 0; i < (big_ ? 6 : 4); i++) { float z = (i & 1 ? -1.f : 1.f) * (11 + (i >> 1) * 7.f); one(1, {sd * 57.4f, .9f, z}, big_ ? 13.f : 10.f, t - .12f * (i >> 1), i * 3.7f, i % 4 < 2 ? ca : gold, gold, ql.high ? 110 : 50); }
    /* زهرات فوق المدرج البعيد وخلف المرمى */ int n = big_ ? 15 : 8; for (int i = 0; i < n; i++) { float b = .9f + i * (big_ ? .42f : .6f), age = t - b; if (age < -.75f || age > 1.9f) continue; auto r = [&](float k) { float x = std::sin(i * k + sd * 1.3f) * 4375.85f; return x - std::floor(x); }; V3 &p = spot[i]; if (p.y < 0) p = skyAt(r(3.1f) * 2 - 1, r(5.3f)); one(0, p, 11 + r(9.1f) * 8, age, i * 5.13f, pal[i % 4], pal[(i + 1) % 4], ql.high ? 170 : 80); } }
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}
}
