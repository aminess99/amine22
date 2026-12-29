/* التطبيق: يهيئ الأنظمة، ثم حلقة اللقطة الواحدة: تحكم ← محاكاة ← حركات ← كاميرا ← رسم ← واجهة */
#include "../game.h"
#include "../assets/pak.h"
#include "../camera/camera.h"
#include "../controls/controls.h"
#include "../hud/hud.h"
#include "../render/render.h"
#include "../ui/menu.h"
#include "flow.h"
#include "squad.h"
#include <random>
using namespace g;
static float dens = 1; static int pw = 1, ph = 1; static bool ready = false; static float boardT = 0;
#ifndef SEEDED
static std::mt19937_64 rng{std::random_device{}()}; static Num rnd() { return (rng() >> 11) * 0x1.0p-53; }
#endif
bool gameDraw = true;
bool gameInit(const uint8_t *p, size_t n, std::string &err) {
  if (!pakOpen(p, n)) { err = pakErr; return false; } if (!R::init(err) || !Ui::init(err)) return false;
  if (!ready) {
#ifndef SEEDED
    rand_ = rnd;
#endif
    initAll(); Game::loadSettings(); if (!pakErr.empty() || !Squad::init(err)) { if (err.empty()) err = pakErr; return false; } ready = true; Flow::demo(); } else Squad::dress(true);
  boardT = 0; Lens::snap(); return true;
}
void gameSize(int w, int h, float d, int l, int r) { Ui::SL = l / d; Ui::SR = r / d; pw = w; ph = h; dens = d; R::size(w, h); Lens::aspect = (float)w / h; Ui::W = w / d; Ui::H = h / d; }
void gameFrame(double dt, unsigned target) {
  float h = (float)std::min(.05, dt); Game::time += h; g::time = Game::time; bool play = Game::playing && !Game::paused;
  if (play) { Ctl::pads(); Ctl::input(h); } if (!Game::paused) sim->run(h, Fun<Bool(Num)>([](Num) { return Bool(!Game::paused); })); Flow::step(h); if (Game::playing) Hud::frame(Game::paused ? 0 : h);
  Squad::frame(Game::paused ? 0 : h); Hud::marks(); Lens::frame(h, Squad::ball()); R::joy = (float)std::max(Game::joy, m->excite * .22);
  if (!gameDraw) return;
  if ((boardT -= h) <= 0) { boardT = .5f; Hud::board(); }
  R::frame(h, target); Ui::begin(pw, ph, dens); if (Game::playing && Flow::screen == Flow::NONE) Hud::draw(); Menu::draw(); Ui::end(target);
}
void gameTouch(int a, int id, float x, float y) {
  x /= dens; y /= dens; if (id < 0) { if (a != T_DOWN) Ctl::release(); return; } if (Menu::open()) { if (a == T_DOWN) Menu::down(x, y); else if (a == T_MOVE) Menu::move(x, y); else if (a == T_UP) Menu::up(x, y); return; }
  if (a == T_DOWN) { if (Hud::pauseHit(x, y)) Flow::pause(); else Ctl::down(id, x, y); } else if (a == T_MOVE) Ctl::move(id, x, y); else Ctl::up(id, a == T_CANCEL);
}
bool gameBack() { return Menu::back(); } void gameHide() { if (ready) { Ctl::release(); Flow::pause(); } } void gameFree() { Ui::quit(); R::quit(); }
