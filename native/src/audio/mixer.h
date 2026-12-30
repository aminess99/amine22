/* المازج: يجمع كل الأصوات ويرسلها إلى السماعة. يعمل على خيط الصوت وحده، والأوامر تصله عبر طابور بلا أقفال */
#pragma once
#include <cstdint>
#include <memory>
#include <vector>
namespace Mix {
constexpr int RATE = 48000;
/* مقطع في الذاكرة: 16 بت. a..b منطقة التكرار بالعينات */
struct Clip { std::vector<int16_t> d; int ch = 1; float rate = 32000; int a = 0, b = 0; float sec() const { return ch ? d.size() / ch / rate : 0; } int frames() const { return (int)d.size() / ch; } };
std::unique_ptr<Clip> mp3(const uint8_t *p, size_t n); /* يفك مقطعاً. فارغ إن كان تالفاً */
/* المجموعات: لكل منها شدة تتغير بنعومة */
enum Bus { B_SFX, B_VOICE, B_MUSIC, B_CALM, B_HOT, B_RAIN, BUSES };
void level(Bus b, float v, float tau); /* tau: ثوانٍ */ void master(float v);
struct Play { const Clip *c = nullptr; float v = 1, rate = 1, pan = 0, at = 0, wet = 0, off = 0, len = 0, att = 0; bool loop = false; Bus bus = B_SFX; float hp = 0; int tag = 0; };
void play(const Play &p); void stop(int tag); /* يسكت كل ما يحمل العلامة بتلاشٍ قصير */ void clear();
void fill(float *out, int frames); /* خيط الصوت، أو الفحص بلا سماعة */
bool open(); void close(); void active(bool on); /* الجهاز */ int voices();
}
