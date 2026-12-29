#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
/* واجهة اللعبة: الملف نفسه للهاتف وللحاسوب. المنصة تعطيها الرزمة والشاشة واللمس والوقت */
struct Opts { int cam = 0, copies = 1, light = 1, high = 1, play = 0, draw = 1; };
bool gameInit(const uint8_t *pak, size_t n, std::string &err);
void gameSize(int w, int h);
void gameFrame(double dt, unsigned target);
/* cpu: زمن عمل المعالج في اللقطة الماضية، بالملي ثانية */
void gameCpu(double ms);
enum { T_DOWN, T_MOVE, T_UP };
void gameTouch(int act, int id, float x, float y);
void gameFree();
Opts &gameOpts();
void gameSeek(float sec);
struct Stat { float fps, low, cpu, gpu; int tris, draws, players; };
Stat gameStat();
int gameGoals();
void gameDbg();
