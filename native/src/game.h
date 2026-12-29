/* واجهة اللعبة: الملف نفسه للهاتف وللحاسوب. المنصة تعطيها الرزمة والشاشة واللمس والوقت */
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
bool gameInit(const uint8_t *pak, size_t n, std::string &err);
/* density: كم نقطة شاشة في وحدة CSS */
void gameSize(int w, int h, float density, int left = 0, int right = 0); /* left right: ما تأخذه الكاميرا الأمامية من الجانبين */ void gameFrame(double dt, unsigned target); void gameFree();
enum { T_DOWN, T_MOVE, T_UP, T_CANCEL }; void gameTouch(int act, int id, float x, float y); /* id سالب: كل الأصابع */
bool gameBack(); /* زر الرجوع: false يعني الخروج */ extern bool gameDraw; /* false: محاكاة بلا رسم، للاختبار */ void gameHide(); /* ذهب التطبيق إلى الخلف */
