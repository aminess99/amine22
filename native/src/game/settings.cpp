/* ملفات الإعدادات القابلة للتعديل: settings داخل الرزمة */
#include "state.h"
#include "../assets/pak.h"
#include "../camera/camera.h"
#include "../controls/controls.h"
#include "../json.h"
using namespace g;
namespace Game {
static J read(const char *n) { File f = pakFile(n); if (!f.p) return {}; J j = parseJ((const char *)f.p, f.n); if (!j.ok) pakErr = std::string("إعدادات غير صالحة: ") + n; return j; }
static void num(const J &j, const char *k, Num &v) { if (const J *q = j.get(k)) if (q->k == J::Num_) v = q->n; } static void list(const J &j, const char *k, Arr<Num> &v) { if (const J *q = j.get(k)) readJ(v, *q); }
void loadSettings() {
  { J j = read("camera.json"); if (auto q = j.get("presets")) readJ(Lens::presets, *q); auto U = TUNE->cam; if (auto q = j.get("cam")) { num(*q, "lead", U->lead); num(*q, "ballLead", U->ballLead); num(*q, "toward", U->toward); num(*q, "rush", U->rush); num(*q, "seen", U->seen); num(*q, "crowd", U->crowd); num(*q, "zoomOut", U->zoomOut); num(*q, "zoomIn", U->zoomIn); num(*q, "maxOut", U->maxOut); num(*q, "boxFrom", U->boxFrom); num(*q, "boxFull", U->boxFull); num(*q, "tilt", U->tilt); num(*q, "lift", U->lift); num(*q, "swoop", U->swoop); }
    if (auto q = j.get("blend")) { auto B = U->blend; num(*q, "goalA", B->goalA); num(*q, "goalB", B->goalB); num(*q, "card", B->card); num(*q, "play", B->play); num(*q, "pen", B->pen); } if (auto q = j.get("cine")) { auto C = TUNE->cine; num(*q, "kick", C->kick); num(*q, "kickRise", C->kickRise); num(*q, "goalB", C->goalB); num(*q, "end", C->end); } }
  { J j = read("controls.json"); if (auto q = j.get("stick")) { auto S = TUNE->stick; list(*q, "R", S->R); list(*q, "smooth", S->smooth); num(*q, "dead", S->dead); num(*q, "curve", S->curve); } if (auto q = j.get("pad")) { auto P = TUNE->pad; num(*q, "dbl", P->dbl); num(*q, "drag", P->drag); num(*q, "far", P->far); } if (auto q = j.get("charge")) { list(*q, "shoot", TUNE->charge->shoot); list(*q, "pass", TUNE->charge->pass); } if (auto q = j.get("buttons")) Ctl::layout(*q, j.get("area")); }
  { opt = mk<Opt>(); J j = read("match.json"); if (j.k == J::Obj_) readJ(opt, j); }
}
}
