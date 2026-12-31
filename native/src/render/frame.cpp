/* لقطة واحدة: خريطة الظل، ثم المشهد، ثم اللمسة الأخيرة. وتهيئة نظام الرسم كله */
#include "state.h"
#include <EGL/egl.h>
#ifdef __ANDROID__
#include <android/log.h>
#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "safara", __VA_ARGS__)
#else
#include <cstdio>
#define LOG(...) (fprintf(stderr, __VA_ARGS__), fputc('\n', stderr))
#endif
namespace R {
bool project(V3 w, float &x, float &y) { V3 d = w - cam.p; float z = -dot(d, cam.z), f = 1 / std::tan(cam.fov * .00872664626f); if (z < .3f) return false; x = dot(d, cam.x) * f * SH / SW / z * .5f + .5f; y = .5f - dot(d, cam.y) * f / z * .5f; return true; }
void uniforms() {
  /* ظل الشمس حول ما تنظر إليه الكاميرا، مثبتاً على شبكة نقاط الخريطة فلا يرتعش */
  V3 L{U.sunD[0], U.sunD[1], U.sunD[2]}, g = focusAt; g.y = 0; g.x = clampf(g.x, -46, 46); g.z = clampf(g.z, -30, 30); float ex = shadowX, ey = shadowY; V3 sx = norm(cross({0, 1, 0}, L)), sy = cross(L, sx); float px = 2 * ex / 2048, py = 2 * ey / 2048, a = std::floor(dot(g, sx) / px) * px, b = std::floor(dot(g, sy) / py) * py; V3 e = sx * a + sy * b + L * (60 + dot(g, L)); U.SM = mul(ortho(ex, ey, 10, 120), viewOf(e, sx, sy, L));
  U.VP = mul(persp(cam.fov, (float)SW / SH, .3f, 500), viewOf(cam.p, cam.x, cam.y, cam.z)); put4(U.cam, cam.p); U.misc[0] = std::fmod((float)W, 1000.f); U.opt[0] = 1.f / 2048; glBindBuffer(GL_UNIFORM_BUFFER, ubo); glBufferData(GL_UNIFORM_BUFFER, sizeof U, &U, GL_STREAM_DRAW); glBindBufferBase(GL_UNIFORM_BUFFER, 0, ubo);
}
static void scene() {
  envStep(); uniforms(); uploadPlayers();
  glBindFramebuffer(GL_FRAMEBUFFER, shF); glViewport(0, 0, 2048, 2048); glDepthMask(GL_TRUE); glEnable(GL_DEPTH_TEST); glDisable(GL_BLEND); glClear(GL_DEPTH_BUFFER_BIT); glEnable(GL_POLYGON_OFFSET_FILL); glPolygonOffset(1.5f, 2); glDisable(GL_CULL_FACE); drawPlayerShadows(); glUseProgram(pObjD.id); glBindVertexArray(vObj); m4(pObjD, "M", ID); drawProp(POST); drawProp(FLAG); m4(pObjD, "M", ballM()); drawProp(BALL); glDisable(GL_POLYGON_OFFSET_FILL);
  glBindFramebuffer(GL_FRAMEBUFFER, fbo); glViewport(0, 0, RW, RH); glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); bindT(0, shT); glActiveTexture(GL_TEXTURE16); glBindTexture(GL_TEXTURE_CUBE_MAP, tEnv);
  const float ro[5] = {-99, -cam.p.z - 41, cam.p.x - 60, cam.p.z - 41, -cam.p.x - 60}; drawPlayers(); drawGoals(); drawTurf(); drawStadium(ro); glDisable(GL_CULL_FACE); drawBlobs(ro); drawContact(); drawMarks(false); drawNets(); drawBeams(ro); drawHalos(); drawShow(); drawRain(); drawMarks(true); glDisable(GL_BLEND); glDepthMask(GL_TRUE);
  if (implicitMS) { GLenum d = GL_DEPTH_ATTACHMENT; glInvalidateFramebuffer(GL_FRAMEBUFFER, 1, &d); } else { glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fboR); glBlitFramebuffer(0, 0, RW, RH, 0, 0, RW, RH, GL_COLOR_BUFFER_BIT, GL_NEAREST); GLenum d[2] = {GL_COLOR_ATTACHMENT0, GL_DEPTH_ATTACHMENT}; glInvalidateFramebuffer(GL_READ_FRAMEBUFFER, 2, d); }
}
bool init(std::string &err) {
  gerr.clear(); fbo = 0; dirty = true; tqn = tqi = 0; const char *ex = (const char *)glGetString(GL_EXTENSIONS); std::string E = ex ? ex : ""; auto has = [&](const char *s) { return E.find(s) != std::string::npos; }; LOG("%s | %s", glGetString(GL_RENDERER), glGetString(GL_VERSION));
  if (!has("texture_compression_astc")) { err = "هذا الهاتف لا يدعم صور ASTC"; return false; } if (has("texture_filter_anisotropic")) glGetFloatv(0x84FF, &aniso);
  implicitMS = has("GL_EXT_multisampled_render_to_texture"); if (implicitMS) { texMS = (FTMS)eglGetProcAddress("glFramebufferTexture2DMultisampleEXT"); rbMS = (FRSM)eglGetProcAddress("glRenderbufferStorageMultisampleEXT"); implicitMS = texMS && rbMS; }
  timer = has("GL_EXT_disjoint_timer_query"); if (timer) { q64 = (FQ64)eglGetProcAddress("glGetQueryObjectui64vEXT"); if (!q64) timer = false; else glGenQueries(4, tq); }
  vNone = vao(); ubo = buffer(GL_UNIFORM_BUFFER, sizeof U, nullptr, GL_STREAM_DRAW); loadPlayers(); loadStadium(); loadProps(); loadMarks(); loadRain(); loadShow(); loadEnv(); loadContact(); loadBeams(); loadTargets(); glGenTextures(1, &tKit); texL.push_back(tKit); glBindTexture(GL_TEXTURE_2D, tKit); glTexStorage2D(GL_TEXTURE_2D, 9, GL_SRGB8_ALPHA8, 1024, 512 * KITS); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); if (aniso > 1) glTexParameterf(GL_TEXTURE_2D, 0x84FE, std::min(4.f, aniso)); glBindVertexArray(0);
  if (GLenum g = glGetError()) { char b[40]; snprintf(b, sizeof b, " GL 0x%x", g); gerr += b; } if (!pakErr.empty()) gerr += pakErr; err = gerr; return gerr.empty();
}
static double slow = 0; /* ثواني البطء المتراكمة */
void quality(int o) { slow = 0; ql.high = o > 0; ql.level = o == 2 ? 1 : o ? 2 : 0; ql.res = 1; }
void adapt(double dt, int fps) {
  double want = 1. / std::clamp(fps > 0 ? fps : 60, 30, 60); if (dt <= 0 || dt > .25) { slow = 0; return; } /* توقف أو عودة من الخلفية، ليس بطئاً */
  slow = std::clamp(slow + (dt > want * 1.3 ? dt : -dt * 1.5), 0., 3.5); if (slow > 3 && ql.res > .75f) { ql.res *= .86f; slow = 0; LOG("دقة الصورة %.2f", ql.res); }
}
void size(int w, int h) { if (w != SW || h != SH) dirty = true; SW = std::max(1, w); SH = std::max(1, h); }
void frame(float dt, GLuint target) {
  static int hq = -1; static float rs = 1; if (hq != ql.level || rs != ql.res) { hq = ql.level; rs = ql.res; dirty = true; } W += dt; hit.t += dt; st.tris = st.draws = 0; targets(); light(); bool q = timer; if (q) { if (tqn >= 4) { GLuint ok = 0; glGetQueryObjectuiv(tq[tqi], GL_QUERY_RESULT_AVAILABLE, &ok); if (!ok) q = false; else { uint64_t ns = 0; q64(tq[tqi], GL_QUERY_RESULT, &ns); GLint dj = 0; glGetIntegerv(0x8FBB, &dj); if (!dj && ns < 1000000000ull) st.gpu += (ns / 1e6f - st.gpu) * (st.gpu > 0 ? .06f : 1); } } if (q) glBeginQuery(0x88BF, tq[tqi]); }
  scene(); post(target); if (q) { glEndQuery(0x88BF); tqi = (tqi + 1) % 4; tqn++; } clearMarks();
}
void quit() { glDeleteTextures((int)texL.size(), texL.data()); glDeleteBuffers((int)bufL.size(), bufL.data()); glDeleteVertexArrays((int)vaoL.size(), vaoL.data()); for (GLuint p : progL) glDeleteProgram(p); texL.clear(); bufL.clear(); vaoL.clear(); progL.clear(); }
}
