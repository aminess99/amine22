/* مولّد من animation/RootMotion.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
NDict<Arr<Str>> ROOTC;
NDict<Arr<Str>> ROOTA;
Str Match::rootName(Ref<Ent> p) {
  Arr<Str> L = ROOTC[p->an];
  return (tr(L) ? ({
    Str _1 = L[p->mv];
    isU(_1) ? L[0] : _1;
  })
                : (((p->an == 8.) && tr(p->tk)) ? s_poke : sE));
}
/* يضبط سرعة البداية ليقطع الجسم dist مترات بعد t ثانية: الحارس يصل مع الكرة مهما كان شكل المنحنى*/
Num Match::rootWarp(Str name, Num dist, Num t, Num from) {
  if (isU(from)) from = 0.;
  Arr<Num> a = CFG->root->carry[name];
  Num s = 0.;
  for (Num i = 0.; i < 8.; i++) { s += rootAt(a, from + t * (i + .5) / 8.); }
  return dist / t / (s / 8.) * rootAt(a, from);
}
/* يحرّك الجسم مع المنحنى؛ يعيد true إن كانت الحركة تملك الجسم*/
Bool Match::rootCarry(Ref<Ent> p, Num h) {
  Str n = this->rootName(p);
  if (!tr(n)) { return Bool(false); }
  Arr<Num> a = CFG->root->carry[n];
  Num k = rootAt(a, p->at) / rootAt(a, max_(0., p->at - (((p->an == 3.) && tr(p->slow)) ? h * p->slow : h)));
  p->vx *= k;
  p->vz *= k;
  return Bool(true);
}
/* السرعة المطلوبة أثناء ركلة أو مهارة: [x, z] أو null*/
Arr<Num> Match::rootAim(Ref<Ent> p, Num tx, Num tz) {
  Arr<Str> L = ROOTA[p->an];
  Str n = (tr(L) ? L[p->mv] : sE);
  if (!tr(n)) { return und<Arr<Num>>(); }
  Ref<Root> R = CFG->root;
  Num f = rootAt(R->aim[n], p->at);
  Num s = (tr(R->side[n]) ? rootAt(R->side[n], p->at) * p->side : 0.);
  Num a = (tr(R->ahead[n]) ? rootAt(R->ahead[n], p->at) : 0.);
  Num S = sin_(p->rot);
  Num C = cos_(p->rot);
  return Arr<Num>({tx * f + C * s + S * a, tz * f - S * s + C * a});
}
void init_RootMotion() {
  /* Root motion: الحركة المسجلة تحدد كم يتحرك الجسم وهي تعمل. الأرقام في config/root.json، والحساب نفسه على الهاتف والخادم.
     carry: السرعة تُضرب في نسبة المنحنى بين لحظتين، فلا نحتاج إلى حفظ سرعة البداية ولا إلى إرسالها عبر الشبكة.
     aim: المنحنى يُضرب في السرعة التي يطلبها اللاعب، فيبقى التحكم له أثناء الركلة والمهارة.*/
  ROOTC = NDict<Arr<Str>>::make()
              .put(2., Arr<Str>({s_slide, s_slideb}))
              .put(3., Arr<Str>({s_dive, s_savehi, s_savelo, s_legsave, s_star, s_tip, s_smoth, sE, s_tipb}))
              .put(9., Arr<Str>({s_fall, s_roll, s_slip}))
              .put(4., Arr<Str>({sE, sE, s_dhead}));
  ROOTA = NDict<Arr<Str>>::make()
              .put(1., Arr<Str>({s_pass, s_shot, s_loft, s_pass, s_pass, s_pass, sE, sE, sE, sE, s_pass, s_shot, s_loft, s_pass, s_shot, s_loft}))
              .put(10.,
                   Arr<Str>({s_spin, s_step, s_feint, s_drag, s_double, s_spin, sE, s_fake, s_sole, s_nut, s_elast, s_cruyff, sE, s_step, s_stopgo}));
}
}  // namespace g
