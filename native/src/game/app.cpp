/* التطبيق: يهيئ الأنظمة، ثم حلقة اللقطة الواحدة: تحكم ← محاكاة ← حركات ← كاميرا ← رسم ← واجهة */
#include "../game.h"
#include "../assets/pak.h"
#include "../camera/camera.h"
#include "../cinema/cinema.h"
#include "../controls/controls.h"
#include "../hud/hud.h"
#include "../render/render.h"
#include "../render/show.h"
#include "../ui/menu.h"
#include "../audio/sound.h"
#include "career.h"
#include "flow.h"
#include "store.h"
#include "squad.h"
#include "crew.h"
#include <GLES3/gl3.h>
#include <random>
using namespace g;
static float dens = 1; static int pw = 1, ph = 1; static bool ready = false; static float boardT = 0;
#ifndef SEEDED
static std::mt19937_64 rng{std::random_device{}()}; static Num rnd() { return (rng() >> 11) * 0x1.0p-53; }
#endif
void (*gamePresent)() = nullptr; bool gameDraw = true; std::string (*gamePaste)() = nullptr; void (*gameCopy)(const std::string &) = nullptr; void gameDir(const char *p) { Store::dir = p ? p : ""; } int gameFps() { return Game::opt ? (int)Game::opt->fps : 60; }
bool gameInit(const uint8_t *p, size_t n, std::string &err) {
  if (!pakOpen(p, n)) { err = pakErr; return false; } if (!Ui::init(err) || !Menu::init(err)) return false;
  if (gamePresent) { std::string was = Flow::view; Flow::view = "load"; glBindFramebuffer(GL_FRAMEBUFFER, 0); glViewport(0, 0, pw, ph); glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); Ui::begin(pw, ph, dens); Menu::draw(0); Ui::end(0); gamePresent(); Flow::view = was; Kit::solid = false; }
  if (!R::init(err)) return false;
  if (!ready) {
#ifndef SEEDED
    rand_ = rnd;
#endif
    initAll(); Game::loadSettings(); if (!pakErr.empty() || !Squad::init(err)) { if (err.empty()) err = pakErr; return false; } ready = true; Sound::init(); Kit::click = [] { Sound::ui(); }; Flow::load(); } else Squad::dress(true);
  boardT = 0; Lens::snap(); return true;
}
void gameSize(int w, int h, float d, int l, int r) { Ui::SL = l / d; Ui::SR = r / d; pw = w; ph = h; dens = d; R::size(w, h); Lens::aspect = (float)w / h; Ui::W = w / d; Ui::H = h / d; }
void gameFrame(double dt, unsigned target) {
  float h = (float)std::min(.05, dt); Game::time += h; g::time = Game::time; bool play = Game::playing && !Game::paused; Sound::tick(h);
  /* شاشة تغطي كل شيء: لا محاكاة ولا رسم خلفها، فترتاح البطارية */
  if (Menu::open() && Kit::solid) { Career::sync(); if (gameDraw) { Ui::begin(pw, ph, dens); Menu::draw(h); Ui::end(target); } return; }
  if (play && !Cinema::on()) { Ctl::pads(); Ctl::input(h); } if (!Game::paused && !Cinema::on()) sim->run(h, Fun<Bool(Num)>([](Num) { return Bool(!Game::paused); })); Flow::step(h); if (Game::playing) Hud::frame(Game::paused ? 0 : h);
  if (!Game::paused) Cinema::step(h); Squad::frame(Game::paused ? 0 : h); Crew::frame(Game::paused ? 0 : h); if (!Lens::hand.on) Hud::marks(); Lens::frame(h, Squad::ball()); R::joy = (float)std::max(Game::joy, m->excite * .22);
  if (Game::playing && !Game::paused) R::adapt(dt, gameFps());
  if (!Game::paused) R::showStep(h); if (!gameDraw) { R::clearMarks(); return; } /* لقطة لا تُرسم: علاماتها لا تتراكم */
  if ((boardT -= h) <= 0) { boardT = .5f; Hud::board(); } Hud::ledGoal();
  R::frame(h, target); Ui::begin(pw, ph, dens); if (Game::playing && !Menu::open()) { if (float d = Lens::dip(); d > .004f && !Lens::hand.on) Ui::rect(0, 0, Ui::W, Ui::H, Ui::rgba(0, d)); if (!Lens::hand.on) Hud::draw(); Cinema::draw(h); } Menu::draw(h); Ui::end(target);
}
void gameTouch(int a, int id, float x, float y) {
  x /= dens; y /= dens; if (id < 0) { if (a != T_DOWN) { Ctl::release(); Kit::cancel(); } return; } if (Menu::open()) { if (Ctl::editTouch(a, id, x, y)) return; if (a == T_DOWN) Kit::down(id, x, y); else if (a == T_MOVE) Kit::move(id, x, y); else if (a == T_UP) Kit::up(id, x, y); else Kit::cancel(); return; }
  if (a == T_DOWN && Cinema::tap()) return; if (a == T_DOWN) { if (Hud::pauseHit(x, y)) Flow::pause(); else Ctl::down(id, x, y); } else if (a == T_MOVE) Ctl::move(id, x, y); else Ctl::up(id, a == T_CANCEL);
}
bool gameBack() { return Menu::back(); } void gameHide() { if (ready) Flow::hide(); } void gameSound(bool on) { if (ready) Sound::active(on); } void gameStop() { Sound::quit(); } void gameBuzz(void (*f)(int)) { Sound::buzz = f; } void gameFree() { Ui::quit(); R::quit(); }
