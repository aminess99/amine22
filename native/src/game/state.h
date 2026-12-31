/* حالة اللعبة التي تتشاركها الأنظمة: الإعدادات، ووضع الشاشة، والأقمصة. المباراة نفسها في g::m */
#pragma once
#include "../systems/game.h"
#include "../json.h"
#include <string>
namespace Game {
/* ما يختاره اللاعب. القيم الأولى من settings/match.json */
struct Opt : Obj { Num a = 0, b = 8, diff = 1, half = 120, light = -1, assist = 1, sens = 1, more = 0, high = 1, press = 1, line = 1, mark = 1, bsize = 1, fps = 60, tside = 0, tfar = 0; /* tside tfar: جهة التمرين وبعد ضربته الحرة */ Str cam = "wide", stick = "float", form = "4-3-3", asw = "lvl", style = "balanced", wx = "auto", stad = "auto", voice = "ar", blang = "ar", camBase = "wide"; Bool hand = true, injuries = true, intro = true, mm = true, mute = false, music = true; NDict<Str> who = NDict<Str>::make(); Dict<Arr<Num>> pos = Dict<Arr<Num>>::make(); Dict<Num> camc = Dict<Num>::make();
  template <class F> void jf(F f) { f("a", a); f("b", b); f("diff", diff); f("half", half); f("light", light); f("assist", assist); f("sens", sens); f("more", more); f("high", high); f("press", press); f("line", line); f("mark", mark); f("bsize", bsize); f("fps", fps); f("tside", tside); f("tfar", tfar); f("cam", cam); f("stick", stick); f("form", form); f("asw", asw); f("style", style); f("wx", wx); f("stad", stad); f("voice", voice); f("blang", blang); f("camBase", camBase); f("hand", hand); f("injuries", injuries); f("intro", intro); f("mm", mm); f("mute", mute); f("music", music); f("who", who); f("pos", pos); f("camc", camc); } };
extern Ref<Opt> opt; extern bool playing, paused; extern float time; extern double joy;
struct KitSet { Ref<g::TK> k[2], gk[2]; }; extern KitSet kits;
/* مشاهد قصيرة: كاميرا ركلة البداية */
struct Kick { bool on = false; float t = 0; }; extern Kick kick; bool kickNow();
J read(const char *settings); void loadSettings(); void saveOpt();
}
