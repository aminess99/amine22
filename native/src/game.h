/* واجهة اللعبة: الملف نفسه للهاتف وللحاسوب. المنصة تعطيها الرزمة والشاشة واللمس والوقت */
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
extern void (*gamePresent)(); /* تعرض ما رُسم الآن: لشاشة التحميل */ bool gameInit(const uint8_t *pak, size_t n, std::string &err);
/* density: كم نقطة شاشة في وحدة CSS */
void gameSize(int w, int h, float density, int left = 0, int right = 0); /* left right: ما تأخذه الكاميرا الأمامية من الجانبين */ void gameFrame(double dt, unsigned target); void gameFree();
enum { T_DOWN, T_MOVE, T_UP, T_CANCEL }; void gameTouch(int act, int id, float x, float y); /* id سالب: كل الأصابع */
extern std::string (*gamePaste)(); extern void (*gameCopy)(const std::string &); /* حافظة الهاتف */ void gameDir(const char *path); /* مجلد الحفظ، قبل gameInit */ int gameFps(); /* حد الإطارات، 0 بلا حد */
bool gameBack(); /* زر الرجوع: false يعني الخروج */ extern bool gameDraw; /* false: محاكاة بلا رسم، للاختبار */ void gameSound(bool on); /* يفتح السماعة أو يسكتها */ void gameStop(); /* قبل إغلاق ملف الرزمة */ void gameBuzz(void (*f)(int ms)); void gameHide(); /* ذهب التطبيق إلى الخلف */
