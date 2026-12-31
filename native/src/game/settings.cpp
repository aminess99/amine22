/* ملفات الإعدادات القابلة للتعديل: settings داخل الرزمة */
#include "state.h"
#include "../assets/pak.h"
#include "../camera/camera.h"
#include "../controls/controls.h"
#include "../json.h"
#include "../render/render.h"
#include "store.h"
using namespace g;
namespace Game {
J read(const char *n) { File f = pakFile(n); if (!f.p) return {}; J j = parseJ((const char *)f.p, f.n); if (!j.ok) pakErr = std::string("إعدادات غير صالحة: ") + n; return j; }
static void num(const J &j, const char *k, Num &v) { if (const J *q = j.get(k)) if (q->k == J::Num_) v = q->n; } static void list(const J &j, const char *k, Arr<Num> &v) { if (const J *q = j.get(k)) readJ(v, *q); }
void saveOpt() { clubForm = opt->form; Store::write("opt", opt); }
/* شكل الصورة: settings/graphics.json */
static void looks() {
  J j = read("graphics.json"); static const char *N[3] = {"day", "dusk", "night"}; auto f = [](const J &q, const char *k, float &v) { Num n = v; num(q, k, n); v = n; }; auto f3 = [](const J &q, const char *k, float *v) { Arr<Num> a; list(q, k, a); if ((int)a.len() == 3) for (int i = 0; i < 3; i++) v[i] = a[i]; };
  for (int i = 0; i < 3; i++) if (const J *q = j.get(N[i])) { auto &g = R::grades[i]; f(*q, "grass", g.grass); f(*q, "grassSat", g.grassSat); f(*q, "haze", g.haze); f(*q, "beam", g.beam); f(*q, "lampShadow", g.lampShadow); f(*q, "contrast", g.contrast); f(*q, "sat", g.sat); f(*q, "bloom", g.bloom); f(*q, "vignette", g.vignette); f(*q, "sharp", g.sharp); f3(*q, "gain", g.gain); f3(*q, "lift", g.lift); }
  if (const J *q = j.get("rain")) { f(*q, "puddle", R::puddle); f(*q, "wet", R::wetShine); } f(j, "blur", R::blurAmt);
}
void loadSettings() {
  looks();
  { J j = read("camera.json"); if (auto q = j.get("presets")) readJ(Lens::presets, *q); auto U = TUNE->cam; if (auto q = j.get("cam")) { num(*q, "lead", U->lead); num(*q, "ballLead", U->ballLead); num(*q, "toward", U->toward); num(*q, "rush", U->rush); num(*q, "seen", U->seen); num(*q, "crowd", U->crowd); num(*q, "zoomOut", U->zoomOut); num(*q, "zoomIn", U->zoomIn); num(*q, "maxOut", U->maxOut); num(*q, "boxFrom", U->boxFrom); num(*q, "boxFull", U->boxFull); num(*q, "tilt", U->tilt); num(*q, "lift", U->lift); num(*q, "swoop", U->swoop); } if (auto q = j.get("cine")) { Num a = Lens::goalAt, b = Lens::lossAt; num(*q, "goalA", a); num(*q, "loss", b); for (auto &w : {std::pair<const char *, float *>{"freeBack", &Lens::freeBack}, {"freeUp", &Lens::freeUp}, {"freeFov", &Lens::freeFov}, {"freeStay", &Lens::freeStay}}) { Num v = *w.second; num(*q, w.first, v); *w.second = v; } num(*q, "goalB", TUNE->cine->goalB); num(*q, "kick", TUNE->cine->kick); num(*q, "kickRise", TUNE->cine->kickRise); Lens::goalAt = a; Lens::lossAt = b; }
    if (auto q = j.get("blend")) { auto B = U->blend; num(*q, "goalA", B->goalA); num(*q, "goalB", B->goalB); num(*q, "card", B->card); num(*q, "play", B->play); num(*q, "pen", B->pen); Num fr = Lens::freeIn, dp = Lens::dipIn; num(*q, "free", fr); num(*q, "dip", dp); Lens::freeIn = fr; Lens::dipIn = std::max(.02, dp); } if (auto q = j.get("cine")) { auto C = TUNE->cine; num(*q, "kick", C->kick); num(*q, "kickRise", C->kickRise); num(*q, "goalB", C->goalB); num(*q, "end", C->end); } }
  { J j = read("controls.json"); if (auto q = j.get("stick")) { auto S = TUNE->stick; list(*q, "R", S->R); list(*q, "smooth", S->smooth); num(*q, "dead", S->dead); num(*q, "curve", S->curve); } if (auto q = j.get("pad")) { auto P = TUNE->pad; num(*q, "dbl", P->dbl); num(*q, "drag", P->drag); num(*q, "far", P->far); } if (auto q = j.get("charge")) { list(*q, "shoot", TUNE->charge->shoot); list(*q, "pass", TUNE->charge->pass); } if (auto q = j.get("buttons")) Ctl::layout(*q, j.get("area")); }
  { opt = mk<Opt>(); J j = read("match.json"); if (j.k == J::Obj_) readJ(opt, j); Store::read("opt", opt); /* ملف تالف أو من نسخة أخرى: القيم الغريبة تعود إلى الأصل */ auto in = [](Num &v, Num a, Num b, Num d) { if (!(v >= a && v <= b)) v = d; v = std::floor(v); }; auto O = opt; in(O->a, 0, 15, 0); in(O->b, 0, 15, 8); if (O->a == O->b) O->b = std::fmod(O->b + 1, 16); in(O->diff, 0, 3, 1); in(O->half, 60, 600, 120); in(O->light, -1, 2, -1); in(O->assist, 0, 2, 1); in(O->sens, 0, 2, 1); in(O->more, 0, 1, 0); in(O->high, 0, 2, 1); in(O->press, 0, 2, 1); in(O->line, 0, 2, 1); in(O->mark, 0, 2, 1); in(O->bsize, 0, 2, 1); in(O->fps, 0, 240, 60); if (!FORMS.has(O->form)) O->form = "4-3-3"; if (!STYLES.has(O->style)) O->style = "balanced"; if (!O->who) O->who = NDict<Str>::make(); if (!O->pos) O->pos = Dict<Arr<Num>>::make(); if (!O->camc) O->camc = Dict<Num>::make(); clubForm = O->form; }
}
}
