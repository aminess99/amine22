/* حالة اللعبة التي تتشاركها الأنظمة: الإعدادات، ووضع الشاشة، والأقمصة. المباراة نفسها في g::m */
#pragma once
#include "../systems/game.h"
#include <string>
namespace Game {
/* ما يختاره اللاعب. القيم الأولى من settings/match.json */
struct Opt : Obj { Num a = 0, b = 8, diff = 1, half = 120, light = 1, assist = 1, sens = 1, more = 0, high = 1; Str cam = "wide", stick = "float", form = "4-3-3", asw = "lvl", style = "balanced"; Bool hand = true, injuries = true;
  template <class F> void jf(F f) { f("a", a); f("b", b); f("diff", diff); f("half", half); f("light", light); f("assist", assist); f("sens", sens); f("more", more); f("high", high); f("cam", cam); f("stick", stick); f("form", form); f("asw", asw); f("style", style); f("hand", hand); f("injuries", injuries); } };
extern Ref<Opt> opt; extern bool playing, paused; extern float time; extern double joy;
struct KitSet { Ref<g::TK> k[2], gk[2]; }; extern KitSet kits;
/* مشاهد قصيرة: كاميرا ركلة البداية */
struct Kick { bool on = false; float t = 0; }; extern Kick kick; bool kickNow();
void loadSettings();
}
