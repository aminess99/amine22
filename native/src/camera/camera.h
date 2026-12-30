/* نظام الكاميرا: مخرج يختار اللقطة، وعدسة تنتقل بينها بنعومة. الأرقام في settings/camera.json */
#pragma once
#include "../game/state.h"
#include "../mathx.h"
namespace Lens {
/* نوع كاميرا: ارتفاع وبعد وميل وعدسة وتكبير وتتبع ونعومة، واقتراب عند المرمى */
struct Pre : Obj { Str n, view; Num h = 15.5, d = 31, a = 7, fov = 31, zoom = 1, follow = 6, smooth = .35, box = .2, spread = 1, pan = 0, track = .82;
  template <class F> void jf(F f) { f("n", n); f("view", view); f("h", h); f("d", d); f("a", a); f("fov", fov); f("zoom", zoom); f("follow", follow); f("smooth", smooth); f("box", box); f("spread", spread); f("pan", pan); f("track", track); } };
extern Dict<Ref<Pre>> presets; const Pre &cfg(); bool behind(); /* الكاميرا خلف الهجوم: العصا تدور معها */
void snap(); void frame(float h, const Ref<g::Ent> &ball); /* تكتب R::cam */ float focusDist(); extern float aspect;
/* عدسة يدوية للفحص والإعادة: إن كانت on حلّت محل المخرج */
struct Manual { bool on = false; V3 P, L; float fov = 32; }; extern Manual hand; void cover(); float dip(); /* كم أُعتمت الشاشة بين لقطتين */ extern float dipIn, freeIn, goalAt, lossAt, freeBack, freeUp, freeFov, freeStay; bool aiming(); /* الضربة الحرة القريبة: الكاميرا خلف المنفّذ */ void stick(float x, float y, float &X, float &Z); /* اتجاه العصا على الملعب كما تراه الكاميرا */ /* متى تقترب بعد الهدف من المسجل، ثم من الفريق الآخر */
}
