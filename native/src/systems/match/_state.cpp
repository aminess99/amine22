/* مولّد من @state.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Ref<Match> m;
Num rep;
Str mode;
Num time;
void linkView() {
  m = linkMatch(und<Fun<void(Str, Ref<Ev>)>>());
  moodOf(m, m->pl[0], 0.);
  feel(m->pl[0], 1., 1.);
  Ref<LoadBody> h = loadBody(sE, sE, arrN<int16_t>(1., 0), sE, arrN<int16_t>(1., 0));
  Ref<Animator> A = Animator::make(h);
  Ref<Ent> b = sim->view(Bool(false));
  sim->run(0., [&](Num S) -> Bool { return Bool(S > 0.); });
  A->ball = b;
  A->own = (tr(b->owner) ? b->owner->id : -1.);
  A->pose(0., sim->vw[0], 0., 1.);
}
void init__state() {
  /* حالة العرض المشتركة*/
  m = und<Ref<Match>>();
  rep = und<Num>();
  mode = s_demo;
  time = 0.;
}
}  // namespace g
