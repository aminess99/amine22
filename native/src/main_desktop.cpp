/* تشغيل على الحاسوب بلا شاشة، للفحص:  ./demo game.pak مخرج عرض ارتفاع أمر...
   act:اسم زر قائمة | t:ثوانٍ (بلا رسم) | shot:اسم | set:خيار=قيمة | bot:ثوانٍ يلعب وحده باللمس | full مباراة كاملة حتى النهاية | fuzz:لقطات | bench | seed:رقم | key:زر,ثوانٍ | stick:س,ص */
#include "game.h"
#include "camera/camera.h"
#include "controls/controls.h"
#include "game/flow.h"
#include "render/render.h"
#include "ui/menu.h"
#include "ui/paint.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <chrono>
#include <cstdio>
#include <vector>
using namespace g; static uint32_t sd = 1; static Num srnd() { sd += 0x6D2B79F5; uint32_t t = sd; t = (t ^ t >> 15) * (t | 1); t ^= t + (t ^ t >> 7) * (t | 61); return ((t ^ t >> 14) >> 0) / 4294967296.; }
static GLuint fb; static int w, h; static float D; static double now() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static void frame(bool draw, double dt = 1 / 60.) { gameDraw = draw; gameFrame(dt, fb); if (draw) if (GLenum e = glGetError()) { printf("GL 0x%x\n", e); exit(1); } }
static bool tie = false; /* للاختبار: التعادل دائماً، فنصل إلى الإضافي والترجيح */
static void touch(int a, int id, float x, float y) { gameTouch(a, id, x * D, y * D); } static std::string clip;
/* لاعب آلي يستعمل اللمس كما يستعمله الإصبع: يجري نحو المرمى، يمرر عند الضغط ويسدد قرب المرمى، ويدافع بالضغط */
static void bot(float &hold, int &key) {
  if (tie && Game::playing) m->score = Arr<Num>({0., 0.}); static bool st = false; auto p = m->get_ctl(); if (!Game::playing || Menu::open()) { if (Flow::view == "half") { frame(true); Menu::act("second"); } st = false; return; } if (!st) { touch(T_DOWN, 1, 150, Ui::H - 110); st = true; }
  if (p) { float d = m->dir[0], tx = 52 * d, tz = 0; auto b = m->ball; bool mine = b->owner == p; if (!mine) { tx = b->x; tz = b->z; } float x = tx - p->x, z = tz - p->z, l = std::hypot(x, z) + .01f; x /= l; z /= l; if (Lens::behind()) { float X = z * d, Y = -x * d; x = X; z = Y; } touch(T_MOVE, 1, 150 + x * 50, Ui::H - 110 + z * 50);
    if (hold > 0) { if ((hold -= 1 / 60.f) <= 0) { touch(T_UP, 2, 0, 0); key = -1; } } else { using namespace Ctl; float X, Y, dg = std::hypot(52.5 * d - p->x, p->z); int k = -1; float t = .2f; Str s = m->state; double r = srnd(); if (s == Str("pen")) { if (r < .03) { k = set == &KEEP ? (srnd() < .5 ? PASS : SPRINT) : SHOOT; t = .35f; } } else if (s == Str("set")) { if (r < .02) { k = where(SHOOT, X, Y) && srnd() < .6 ? SHOOT : PASS; t = .3f; } } else if (mine) { if (dg < 24) { if (r < .08) { k = SHOOT; t = .2f + srnd() * .3f; } } else if (r < .012) k = srnd() < .7 ? PASS : srnd() < .5 ? THROUGH : LOB; } else if (set == &DEF && r < .03) { k = l < 2.2 ? SHOOT : PASS; t = l < 2.2 ? .05f : .8f; } if (k >= 0 && where(k, X, Y)) { touch(T_DOWN, 2, X, Y); hold = t; key = k; } } }
}
int main(int c, char **v) {
  EGLDisplay d = eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr); eglInitialize(d, nullptr, nullptr); eglBindAPI(EGL_OPENGL_ES_API); EGLint a[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_NONE}, ca[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE}; EGLConfig cf; EGLint n; eglChooseConfig(d, a, &cf, 1, &n); EGLContext x = eglCreateContext(d, cf, nullptr, ca); if (!eglMakeCurrent(d, nullptr, nullptr, x)) return 1;
  FILE *f = fopen(v[1], "rb"); if (!f) return 1; fseek(f, 0, SEEK_END); std::vector<uint8_t> pk(ftell(f)); rewind(f); if (fread(pk.data(), 1, pk.size(), f) != pk.size()) return 1; fclose(f); std::string e; if (auto q = getenv("SAVE")) gameDir(q); gameCopy = [](const std::string &s) { clip = s; }; gamePaste = [] { return clip; }; double t0 = now(); if (!gameInit(pk.data(), pk.size(), e)) { fprintf(stderr, "%s\n", e.c_str()); return 1; } printf("تحميل %.0f ملي ث\n", now() - t0);
  w = atoi(v[3]); h = atoi(v[4]); D = h / 400.f; GLuint t; glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t); glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, w, h); glGenFramebuffers(1, &fb); glBindFramebuffer(GL_FRAMEBUFFER, fb); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t, 0); gameSize(w, h, D); rand_ = srnd; float hold = 0; int key = -1;
  auto say = [&](const char *q) { printf("%s %s %d:%s %s-%s أهداف %d تسديد %s-%s تمرير %s-%s\n", q, m->state.s().c_str(), (int)m->half, numStr(std::floor(m->get_min())).s().c_str(), numStr(m->score[0]).s().c_str(), numStr(m->score[1]).s().c_str(), (int)m->goals.len(), numStr(m->stats[0]->shots).s().c_str(), numStr(m->stats[1]->shots).s().c_str(), numStr(m->stats[0]->pass).s().c_str(), numStr(m->stats[1]->pass).s().c_str()); fflush(stdout); };
  for (int i = 5; i < c; i++) {
    std::string s = v[i], q; size_t k = s.find(':'); if (k != std::string::npos) { q = s.substr(k + 1); s.resize(k); } float N = atof(q.c_str());
    if (s == "seed") { sd = (uint32_t)N; } else if (s == "act") { frame(true); Menu::act(q.c_str()); } else if (s == "back") gameBack(); else if (s == "has") { frame(true); printf("شاشة %s\n", Flow::view.c_str()); } else if (s == "wait") { for (int j = 0; j < N * 60; j++) frame(true); } else if (s == "tap") { float X, Y; sscanf(q.c_str(), "%f,%f", &X, &Y); frame(true); touch(T_DOWN, 5, X, Y); frame(true); touch(T_UP, 5, X, Y); } else if (s == "drag") { float X, Y, X1, Y1; sscanf(q.c_str(), "%f,%f,%f,%f", &X, &Y, &X1, &Y1); frame(true); touch(T_DOWN, 5, X, Y); for (int j = 1; j <= 12; j++) { touch(T_MOVE, 5, X + (X1 - X) * j / 12, Y + (Y1 - Y) * j / 12); frame(true); } for (int j = 0; j < 12; j++) { touch(T_MOVE, 5, X1, Y1); frame(true); } touch(T_UP, 5, X1, Y1); } else if (s == "t") { for (int j = 0; j < N * 60; j++) frame(false); }
    else if (s == "set") { size_t z = q.find('='); std::string K = q.substr(0, z), V = q.substr(z + 1); auto o = Game::opt; Num X = atof(V.c_str()); if (K == "tie") tie = X > 0; if (K == "a") o->a = X; if (K == "b") o->b = X; if (K == "diff") o->diff = X; if (K == "half") o->half = X; if (K == "light") { o->light = X; R::lightMode = X; } if (K == "more") o->more = X; if (K == "cam") o->cam = V; if (K == "high") { o->high = X; R::ql.high = X > 0; } if (K == "assist") o->assist = X; if (K == "blang") o->blang = V; }
    else if (s == "stick") { float X, Y; sscanf(q.c_str(), "%f,%f", &X, &Y); touch(T_DOWN, 1, 150, Ui::H - 110); touch(T_MOVE, 1, 150 + X * 50, Ui::H - 110 + Y * 50); } else if (s == "key") { int K; float T, X, Y; sscanf(q.c_str(), "%d,%f", &K, &T); if (Ctl::where(K, X, Y)) touch(T_DOWN, 2, X, Y); for (int j = 0; j < T * 60; j++) frame(false); } else if (s == "lift") touch(T_UP, 2, 0, 0);
    else if (s == "until") { int j = 0; for (; j < 60 * 1200 && !(m->state == Str(q)); j++) { bot(hold, key); frame(false); } say("وصل"); } else if (s == "bot") { for (int j = 0; j < N * 60; j++) { bot(hold, key); frame(false); } say("لعب"); }
    else if (s == "full") { int j = 0; for (; j < 60 * 1500 && Flow::view != "end"; j++) { bot(hold, key); frame(false); } say(Flow::view == "end" ? "انتهت" : "لم تنته!"); if (m->pens) printf("ترجيح %d-%d\n", (int)m->pens->s[0], (int)m->pens->s[1]); if (Flow::view != "end") return 1; }
    else if (s == "bench") { double T = now(); for (int j = 0; j < 1800; j++) { bot(hold, key); frame(false); } printf("معالج: %.3f ملي ث للقطة (محاكاة وذكاء وحركات)\n", (now() - T) / 1800); }
    else if (s == "fuzz") { bool dn[4] = {}; for (int j = 0; j < N; j++) { for (int g = 0; g < 4; g++) if (srnd() < .25) { float X = srnd() * w, Y = srnd() * h; if (!dn[g]) { gameTouch(T_DOWN, g, X, Y); dn[g] = true; } else if (srnd() < .6) gameTouch(T_MOVE, g, X, Y); else { gameTouch(T_UP, g, X, Y); dn[g] = false; } } if (j % 97 == 0) gameTouch(T_CANCEL, -1, 0, 0); if (j % 211 == 0) gameBack(); if (j % 331 == 0) gameHide(); if (j % 61 == 0) gameSize(w + (j % 3) * 8, h, D); if (j == int(N / 2)) { gameFree(); if (!gameInit(pk.data(), pk.size(), e)) return 1; rand_ = srnd; } frame(j % 60 == 0 || (Menu::open() && j % 6 == 0), srnd() < .05 ? .4 : srnd() * .05); } gameSize(w, h, D); puts("اللمس العشوائي سليم"); }
    else if (s == "shot") { frame(true); frame(true); std::vector<uint8_t> p(w * h * 4); glBindFramebuffer(GL_FRAMEBUFFER, fb); glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, p.data()); FILE *o = fopen((std::string(v[2]) + q + ".ppm").c_str(), "wb"); fprintf(o, "P6 %d %d 255\n", w, h); for (int y = h - 1; y >= 0; y--) for (int X = 0; X < w; X++) fwrite(&p[(y * w + X) * 4], 1, 3, o); fclose(o); printf("%s: مثلثات %d رسمات %d لاعبون %d\n", q.c_str(), R::st.tris, R::st.draws, R::st.players); say(q.c_str()); } else { fprintf(stderr, "أمر مجهول %s\n", v[i]); return 1; }
  }
  gameFree(); return glGetError() != 0;
}
