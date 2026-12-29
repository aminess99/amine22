/* مولّد من faces.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Ref<MOODT> MOOD;
Arr<Arr<Num>> MOODW;
Num moodOf(Ref<Match> m, Ref<Ent> p, Num time) {
  if (tr(p->ref)) { return 0.; }
  auto won = [&](Num t) -> Bool { return Bool(t == p->team); };
  Num talk = sin_(time * 2.1 + p->id * 2.3);
  if ((m->state == s_goal) || (m->state == s_goaldone)) {
    Ref<Goal> g = m->gl;
    if (!tr(won(g->team))) { return ((m->st > .25) ? 4. : 5.); }
    return ((p == g->p) ? ((talk > -.45) ? 2. : 1.) : ((talk > .1) ? 2. : 1.));
  }
  if ((m->state == s_end) && (m->get_winner() >= 0.)) { return (tr(won(m->get_winner())) ? ((talk > .3) ? 2. : 1.) : 4.); }
  if (tr(p->emo) && (p->emo->t > time)) { return p->emo->v; }
  if ((((((p->an == 9.) || (p->an == 14.)) || (p->an == 2.)) || (p->an == 3.)) || (p->an == 4.)) || ((p->an == 1.) && tr(shotMv(p->mv)))) {
    return 3.;
  }
  if (p->call > 0.) { return 2.; }
  return (((p->stam < .5) && (p->sp < 4.)) ? 7. : ((((p->sp > 7.2) && (talk > .2)) || (p->stam < .4)) ? 3. : 0.));
}
void init_faces() {
  /* تعابير الوجه: أي شعور يظهر على اللاعب، حسب ما يحدث في المباراة*/
  MOOD = ({
    auto _o1 = mk<MOODT>();
    _o1->none = 0.;
    _o1->joy = 1.;
    _o1->shout = 2.;
    _o1->effort = 3.;
    _o1->sad = 4.;
    _o1->wow = 5.;
    _o1->angry = 6.;
    _o1->tired = 7.;
    _o1;
  });
  /* أوزان التعابير الثمانية: رمش، ابتسامة، صراخ، جهد، حزن، دهشة، غضب، تعب*/
  MOODW = Arr<Arr<Num>>({Arr<Num>({0., .06, 0., 0., 0., 0., 0., 0.}), Arr<Num>({0., 1., .1, 0., 0., .1, 0., 0.}),
                         Arr<Num>({0., .3, 1., 0., 0., .2, 0., 0.}), Arr<Num>({0., 0., .1, 1., 0., 0., 0., 0.}),
                         Arr<Num>({0., 0., 0., 0., 1., 0., 0., .25}), Arr<Num>({0., 0., .2, 0., .15, 1., 0., 0.}),
                         Arr<Num>({0., 0., .12, .1, 0., 0., 1., 0.}), Arr<Num>({0., 0., .1, .1, 0., 0., 0., 1.})});
}
}  // namespace g
