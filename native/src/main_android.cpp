/* مدخل أندرويد: نشاط أصلي بلا Java. حلقة واحدة: لمس، ثم رسم، ثم عرض. */
#include "game.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android/asset_manager.h>
#include <android/configuration.h>
#include <android/input.h>
#include <android/keycodes.h>
#include <android/log.h>
#include <android/native_window.h>
#include <android_native_app_glue.h>
#include <algorithm>
#include <atomic>
#include <dlfcn.h>
#include <time.h>
#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "safara", __VA_ARGS__)
static double now() { timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
struct App { android_app *a; EGLDisplay d = EGL_NO_DISPLAY; EGLSurface s = EGL_NO_SURFACE; EGLContext c = EGL_NO_CONTEXT; AAsset *as = nullptr; const uint8_t *pak = nullptr; size_t n = 0; bool ok = false, focus = false; double last = 0; };
/* رسالة للاعب إن تعذّر التشغيل، بدل شاشة سوداء صامتة */
static void toast(android_app *a, const char *msg) {
  JNIEnv *e; if (a->activity->vm->AttachCurrentThread(&e, nullptr) != JNI_OK) return; jclass L = e->FindClass("android/os/Looper"); jobject cur = e->CallStaticObjectMethod(L, e->GetStaticMethodID(L, "myLooper", "()Landroid/os/Looper;")); if (!cur) e->CallStaticVoidMethod(L, e->GetStaticMethodID(L, "prepare", "()V")); jclass T = e->FindClass("android/widget/Toast"); jobject t = e->CallStaticObjectMethod(T, e->GetStaticMethodID(T, "makeText", "(Landroid/content/Context;Ljava/lang/CharSequence;I)Landroid/widget/Toast;"), a->activity->clazz, e->NewStringUTF(msg), 1); if (t) e->CallVoidMethod(t, e->GetMethodID(T, "show", "()V")); if (e->ExceptionCheck()) e->ExceptionClear();
}
/* إخفاء أزرار النظام: هذا النداء يصل على خيط الواجهة، وهو الوحيد المسموح له بلمس النافذة */
/* فتحة الكاميرا الأمامية (أندرويد 9 وما بعده) */
static std::atomic<int> cutL{0}, cutR{0};
static void insets(ANativeActivity *a) {
  if (a->sdkVersion < 28) return; JNIEnv *e = a->env; auto call = [&](jobject o, const char *n, const char *s) -> jobject { if (!o || e->ExceptionCheck()) return nullptr; jmethodID k = e->GetMethodID(e->GetObjectClass(o), n, s); return k ? e->CallObjectMethod(o, k) : nullptr; };
  jobject c = call(call(call(call(a->clazz, "getWindow", "()Landroid/view/Window;"), "getDecorView", "()Landroid/view/View;"), "getRootWindowInsets", "()Landroid/view/WindowInsets;"), "getDisplayCutout", "()Landroid/view/DisplayCutout;"); if (c && !e->ExceptionCheck()) { jclass k = e->GetObjectClass(c); cutL = e->CallIntMethod(c, e->GetMethodID(k, "getSafeInsetLeft", "()I")); cutR = e->CallIntMethod(c, e->GetMethodID(k, "getSafeInsetRight", "()I")); } else cutL = cutR = 0; if (e->ExceptionCheck()) e->ExceptionClear();
}
static void (*focusWas)(ANativeActivity *, int) = nullptr;
static void onFocus(ANativeActivity *a, int f) {
  if (f) { JNIEnv *e = a->env; jobject w = e->CallObjectMethod(a->clazz, e->GetMethodID(e->GetObjectClass(a->clazz), "getWindow", "()Landroid/view/Window;")); if (w) { jobject v = e->CallObjectMethod(w, e->GetMethodID(e->GetObjectClass(w), "getDecorView", "()Landroid/view/View;")); if (v) e->CallVoidMethod(v, e->GetMethodID(e->GetObjectClass(v), "setSystemUiVisibility", "(I)V"), 0x1706); } if (e->ExceptionCheck()) e->ExceptionClear(); }
  if (f) insets(a);
  if (focusWas) focusWas(a, f);
}
static void term(App &p) { if (p.d == EGL_NO_DISPLAY) return; if (p.ok) gameFree(); p.ok = false; eglMakeCurrent(p.d, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); if (p.c != EGL_NO_CONTEXT) eglDestroyContext(p.d, p.c); if (p.s != EGL_NO_SURFACE) eglDestroySurface(p.d, p.s); eglTerminate(p.d); p.d = EGL_NO_DISPLAY; p.c = EGL_NO_CONTEXT; p.s = EGL_NO_SURFACE; }
static void init(App &p) {
  p.d = eglGetDisplay(EGL_DEFAULT_DISPLAY); eglInitialize(p.d, nullptr, nullptr); const EGLint at[] = {EGL_RENDERABLE_TYPE, 0x40, EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_DEPTH_SIZE, 0, EGL_NONE}, ca[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE}; EGLConfig cf[64], k = nullptr; EGLint n = 0; eglChooseConfig(p.d, at, cf, 64, &n);
  for (int i = 0; i < n && !k; i++) { EGLint r, z, m, al; eglGetConfigAttrib(p.d, cf[i], EGL_RED_SIZE, &r); eglGetConfigAttrib(p.d, cf[i], EGL_DEPTH_SIZE, &z); eglGetConfigAttrib(p.d, cf[i], EGL_SAMPLES, &m); eglGetConfigAttrib(p.d, cf[i], EGL_ALPHA_SIZE, &al); if (r == 8 && !z && !m) k = cf[i]; } if (!k && n) k = cf[0]; if (!k) { toast(p.a, "OpenGL ES 3 غير متوفر"); return; }
  EGLint f; eglGetConfigAttrib(p.d, k, EGL_NATIVE_VISUAL_ID, &f); ANativeWindow_setBuffersGeometry(p.a->window, 0, 0, f);
  /* على شاشات 90 و120 نطلب أعلى سرعة (أندرويد 11 وما بعده) */
  if (void *h = dlopen("libandroid.so", RTLD_NOW)) if (auto fr = (int32_t(*)(ANativeWindow *, float, int8_t))dlsym(h, "ANativeWindow_setFrameRate")) fr(p.a->window, 120.f, 0);
  p.s = eglCreateWindowSurface(p.d, k, p.a->window, nullptr); p.c = eglCreateContext(p.d, k, EGL_NO_CONTEXT, ca); if (p.s == EGL_NO_SURFACE || p.c == EGL_NO_CONTEXT || !eglMakeCurrent(p.d, p.s, p.s, p.c)) { toast(p.a, "تعذّر فتح شاشة الرسم"); term(p); return; } eglSwapInterval(p.d, 1);
  if (!p.pak) { p.as = AAssetManager_open(p.a->activity->assetManager, "game.pak", AASSET_MODE_BUFFER); if (p.as) { p.pak = (const uint8_t *)AAsset_getBuffer(p.as); p.n = AAsset_getLength(p.as); } } std::string e; double t = now(); if (!p.pak || !gameInit(p.pak, p.n, e)) { LOG("خطأ: %s", e.c_str()); std::string m = "تعذّر التشغيل: " + e; if (m.size() > 300) { size_t k = 300; while (k && (m[k] & 0xC0) == 0x80) k--; m.resize(k); } toast(p.a, m.c_str()); term(p); return; } LOG("تحميل %.0f ملي ث", (now() - t) * 1000); p.ok = true; p.last = now();
}
static void cmd(android_app *a, int32_t c) { App &p = *(App *)a->userData; if (c == APP_CMD_INIT_WINDOW && a->window) { term(p); init(p); } else if (c == APP_CMD_TERM_WINDOW) term(p); else if (c == APP_CMD_GAINED_FOCUS) { p.focus = true; p.last = now(); } else if (c == APP_CMD_LOST_FOCUS) { p.focus = false; if (p.ok) gameHide(); } }
static int32_t input(android_app *a, AInputEvent *e) {
  App &p = *(App *)a->userData; if (AInputEvent_getType(e) == AINPUT_EVENT_TYPE_KEY) { if (AKeyEvent_getKeyCode(e) != AKEYCODE_BACK) return 0; if (AKeyEvent_getAction(e) == AKEY_EVENT_ACTION_UP && p.ok && !gameBack()) ANativeActivity_finish(a->activity); return 1; }
  if (AInputEvent_getType(e) != AINPUT_EVENT_TYPE_MOTION || !p.ok) return 0; int32_t A = AMotionEvent_getAction(e), k = A & AMOTION_EVENT_ACTION_MASK; size_t i = (A & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT; auto go = [&](int t, size_t q) { gameTouch(t, AMotionEvent_getPointerId(e, q), AMotionEvent_getX(e, q), AMotionEvent_getY(e, q)); };
  if (k == AMOTION_EVENT_ACTION_DOWN || k == AMOTION_EVENT_ACTION_POINTER_DOWN) go(T_DOWN, i); else if (k == AMOTION_EVENT_ACTION_MOVE) for (size_t q = 0; q < AMotionEvent_getPointerCount(e); q++) go(T_MOVE, q); else if (k == AMOTION_EVENT_ACTION_POINTER_UP) go(T_UP, i); else if (k == AMOTION_EVENT_ACTION_UP) { go(T_UP, i); gameTouch(T_CANCEL, -1, 0, 0); } else if (k == AMOTION_EVENT_ACTION_CANCEL) gameTouch(T_CANCEL, -1, 0, 0); return 1;
}
void android_main(android_app *a) {
  App p; p.a = a; a->userData = &p; a->onAppCmd = cmd; a->onInputEvent = input; focusWas = a->activity->callbacks->onWindowFocusChanged; a->activity->callbacks->onWindowFocusChanged = onFocus; ANativeActivity_setWindowFlags(a->activity, 0x00000480, 0); /* ملء الشاشة + لا تنطفئ */
  while (true) {
    int ev; android_poll_source *src; while (ALooper_pollOnce(p.ok && p.focus ? 0 : -1, nullptr, &ev, (void **)&src) >= 0) { if (src) src->process(a, src); if (a->destroyRequested) { term(p); if (p.as) AAsset_close(p.as); return; } }
    if (!p.ok) continue; EGLint w = 0, h = 0; eglQuerySurface(p.d, p.s, EGL_WIDTH, &w); eglQuerySurface(p.d, p.s, EGL_HEIGHT, &h); if (w < 2 || h < 2) continue; /* الجهتان متساويتان: قلب الهاتف لا يُعلن */ int dn = AConfiguration_getDensity(a->config); gameSize(w, h, dn >= 120 && dn < 1200 ? dn / 160.f : h / 400.f, std::max(+cutL, +cutR), std::max(+cutL, +cutR)); double t = now(), dt = t - p.last; p.last = t; gameFrame(dt, 0);
    if (!eglSwapBuffers(p.d, p.s)) { EGLint e = eglGetError(); LOG("عرض 0x%x", e); if (e == EGL_CONTEXT_LOST) { term(p); if (a->window) init(p); } }
  }
}
