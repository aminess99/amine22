#include "mixer.h"
#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_ENCODING
#define MA_NO_FLAC
#define MA_NO_WAV
#define MA_NO_ENGINE
#define MA_NO_NODE_GRAPH
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_GENERATION
#include "../../third_party/miniaudio/miniaudio.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
namespace Mix {
std::unique_ptr<Clip> mp3(const uint8_t *p, size_t n) {
  ma_decoder_config k = ma_decoder_config_init(ma_format_s16, 0, 0); k.encodingFormat = ma_encoding_format_mp3; ma_decoder d; if (ma_decoder_init_memory(p, n, &k, &d) != MA_SUCCESS) return nullptr; auto c = std::make_unique<Clip>(); c->ch = d.outputChannels; c->rate = (float)d.outputSampleRate; if (c->ch < 1 || c->ch > 2 || !(c->rate > 0)) { ma_decoder_uninit(&d); return nullptr; }
  std::vector<int16_t> b(4096 * c->ch); while (true) { ma_uint64 g = 0; ma_decoder_read_pcm_frames(&d, b.data(), 4096, &g); if (!g) break; c->d.insert(c->d.end(), b.begin(), b.begin() + g * c->ch); } ma_decoder_uninit(&d); if (c->d.empty()) return nullptr; c->b = c->frames(); return c;
}
/* ---------- الطابور: خيط اللعبة يكتب، وخيط الصوت يقرأ ---------- */
struct Cmd { int k = 0; /* 0 تشغيل، 1 إسكات علامة، 2 إسكات الكل */ Play p; }; static constexpr unsigned QN = 256; static Cmd Q[QN]; static std::atomic<unsigned> qw{0}, qr{0}; static bool push(const Cmd &c) { unsigned w = qw.load(std::memory_order_relaxed); if (w - qr.load(std::memory_order_acquire) >= QN) return false; Q[w % QN] = c; qw.store(w + 1, std::memory_order_release); return true; }
void play(const Play &p) { if (p.c && p.c->frames() > 2 && p.v > 0) push({0, p}); } void stop(int t) { Cmd c; c.k = 1; c.p.tag = t; push(c); } void clear() { Cmd c; c.k = 2; push(c); }
static std::atomic<float> want[BUSES], tau_[BUSES], mast{.72f}; static float now_[BUSES], mnow = 0; void level(Bus b, float v, float t) { want[b] = v; tau_[b] = std::max(.005f, t); } void master(float v) { mast = v; }
/* ---------- الأصوات الجارية ---------- */
struct Voice { bool on = false; Play p; double pos = 0, step = 1; float env = 1, l = 1, r = 1, t = 0, hx = 0, hy = 0; int wait = 0; bool dying = false; }; static Voice V[64]; static std::atomic<int> alive{0}; int voices() { return alive; }
/* ---------- صدى الملعب: أربع حلقات تأخير متقاطعة بعد مهلة 45 ملي ثانية ---------- */
static struct Verb { std::vector<float> pre, d[4]; int pi = 0, i[4] = {}; float lp[4] = {}; Verb() { pre.assign(2160, 0); const int N[4] = {2411, 3089, 3671, 4337}; for (int k = 0; k < 4; k++) d[k].assign(N[k], 0); }
  void run(float x, float &L, float &R) { float y = pre[pi]; pre[pi] = x; pi = (pi + 1) % (int)pre.size(); float o[4], s = 0; for (int k = 0; k < 4; k++) { o[k] = d[k][i[k]]; s += o[k]; } s *= .5f; for (int k = 0; k < 4; k++) { float f = (o[k] - s) * -.78f; lp[k] += (f - lp[k]) * .45f; d[k][i[k]] = y * .5f + lp[k] + 1e-18f; i[k] = (i[k] + 1) % (int)d[k].size(); } L = o[0] + o[2] * .7f; R = o[1] + o[3] * .7f; } } vb;
static float envC = 0; /* ضاغط بسيط: يمنع الهدير من تجاوز السقف */
static void take() {
  unsigned r = qr.load(std::memory_order_relaxed), w = qw.load(std::memory_order_acquire); for (; r != w; r++) { Cmd &c = Q[r % QN]; if (c.k == 2) { for (auto &v : V) v.dying = true; continue; } if (c.k == 1) { for (auto &v : V) if (v.on && v.p.tag == c.p.tag) v.dying = true; continue; }
    Voice *b = nullptr; for (auto &v : V) if (!v.on) { b = &v; break; } if (!b) continue; Voice v; v.on = true; v.p = c.p; v.step = c.p.c->rate * c.p.rate / RATE; v.pos = c.p.off * c.p.c->rate; if (c.p.loop) v.pos += c.p.c->a; v.wait = (int)(c.p.at * RATE); float a = (c.p.pan + 1) * .785398f; v.l = std::cos(a) * 1.41421f; v.r = std::sin(a) * 1.41421f; if (c.p.pan == 0) v.l = v.r = 1; v.env = 1; *b = v; }
  qr.store(r, std::memory_order_release);
}
void fill(float *out, int n) {
  take(); static float send[1024], bl[1024], br[1024]; for (int o = 0; o < n; o += 1024) { int N = std::min(1024, n - o); memset(send, 0, N * 4); memset(bl, 0, N * 4); memset(br, 0, N * 4); float g0[BUSES], g1[BUSES]; for (int b = 0; b < BUSES; b++) { g0[b] = now_[b]; now_[b] += (want[b].load() - now_[b]) * (1 - std::exp(-N / (RATE * std::max(.005f, tau_[b].load())))); g1[b] = now_[b]; }
    int cnt = 0; for (auto &v : V) { if (!v.on) continue; cnt++; const Clip &c = *v.p.c; const int F = c.frames(), end = v.p.loop ? c.b : F; const int16_t *d = c.d.data(); /* مدرجات الجمهور تخضع أيضاً لخفض الصوت أثناء التعليق */ int b = v.p.bus; bool cr = b == B_CALM || b == B_HOT || b == B_RAIN; float k0 = g0[b] * (cr ? g0[B_SFX] : 1), k1 = g1[b] * (cr ? g1[B_SFX] : 1), hc = v.p.hp > 0 ? std::exp(-6.2832f * v.p.hp / RATE) : 0;
      for (int i = 0; i < N; i++) { if (v.wait > 0) { if (v.dying) { v.on = false; break; } v.wait--; continue; } int a = (int)v.pos; if (a + 1 >= end) { if (!v.p.loop) { v.on = false; break; } v.pos -= c.b - c.a; a = std::max(0, (int)v.pos); } float f = (float)(v.pos - a), x, y; int a1 = std::min(a + 1, F - 1); if (c.ch == 2) { x = d[a * 2] + (d[a1 * 2] - d[a * 2]) * f; y = d[a * 2 + 1] + (d[a1 * 2 + 1] - d[a * 2 + 1]) * f; } else x = y = d[a] + (d[a1] - d[a]) * f; v.pos += v.step; v.t += 1.f / RATE;
        if (hc > 0) { float z = hc * (v.hy + x - v.hx); v.hx = x; v.hy = z; x = y = z; } float e = v.p.v / 32768; if (v.p.att > 0 && v.t < v.p.att) e *= v.t / v.p.att; if (v.p.len > 0 && v.t > v.p.len) { e *= std::exp(-(v.t - v.p.len) / (v.p.len * .3f)); if (v.t > v.p.len * 2.6f) v.on = false; } if (v.dying) { v.env -= 1.f / ((v.p.bus == B_VOICE ? .08f : .04f) * RATE); if (v.env <= 0) { v.on = false; break; } } e *= v.env * (k0 + (k1 - k0) * i / N); bl[i] += x * v.l * e; br[i] += y * v.r * e; if (v.p.wet > 0) send[i] += (x + y) * .5f * e * v.p.wet; if (!v.on) break; } }
    alive = cnt; float m0 = mnow; mnow += (mast.load() - mnow) * std::min(1.f, N / (RATE * .05f)); for (int i = 0; i < N; i++) { float L, R; vb.run(send[i], L, R); float m = m0 + (mnow - m0) * i / N; L = (bl[i] + L * .5f) * m; R = (br[i] + R * .5f) * m;
      float p = std::max(std::fabs(L), std::fabs(R)); envC += (p - envC) * (p > envC ? .010f : .00009f); float g = envC > .2f ? std::pow(envC / .2f, -.875f * std::min(1.f, (envC - .2f) / .25f)) : 1; L *= g * 1.9f; R *= g * 1.9f; auto sat = [](float x) { return x > .8f ? .8f + .2f * std::tanh((x - .8f) * 5) : x < -.8f ? -.8f + .2f * std::tanh((x + .8f) * 5) : x; }; out[(o + i) * 2] = sat(L); out[(o + i) * 2 + 1] = sat(R); } }
}
/* ---------- السماعة ---------- */
static ma_device dev; static bool ok = false; static std::atomic<bool> run_{false};
static void cb(ma_device *, void *o, const void *, ma_uint32 n) { if (run_) fill((float *)o, (int)n); else memset(o, 0, n * 8); }
bool open() { if (ok) return true; ma_device_config c = ma_device_config_init(ma_device_type_playback); c.playback.format = ma_format_f32; c.playback.channels = 2; c.sampleRate = RATE; c.dataCallback = cb; c.performanceProfile = ma_performance_profile_low_latency; c.aaudio.usage = ma_aaudio_usage_game; c.opensl.streamType = ma_opensl_stream_type_media; if (ma_device_init(nullptr, &c, &dev) != MA_SUCCESS) return false; return ok = true; }
void active(bool on) { if (!ok) return; run_ = on; if (on) { if (ma_device_start(&dev) != MA_SUCCESS) { /* الجهاز تغيّر أثناء الغياب: يُعاد فتحه */ ma_device_uninit(&dev); ok = false; if (open()) ma_device_start(&dev); } } else ma_device_stop(&dev); } void close() { if (ok) ma_device_uninit(&dev); ok = false; run_ = false; }
}
