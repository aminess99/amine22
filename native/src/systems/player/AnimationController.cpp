/* مولّد من animation/AnimationController.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* آلة حالات الحركة في المحرك: الحركة الحالية وزمنها وجهتها*/
void Match::anim(Ref<Ent> p, Num a, Num side) {
  p->an = a;
  p->at = 0.;
  p->mv = 0.;
  if (a == 1.) {
    p->side = ({
      Num _1 = ({
        Num _2 = side;
        tr(_2) ? _2 : p->foot;
      });
      tr(_1) ? _1 : 1.;
    });
  }
  if (a != 1.) { p->wind = und<Ref<Wind>>(); }
  if (tr(side)) { p->side = side; }
}
/* وقفات تتبع الموقف: حامل الكرة يحميها بظهره، والحارس يتجمع قبل التسديدة، والحائط يقفز معها*/
void Match::stance(Num h) {
  Ref<Ent> b = this->ball;
  Ref<Ent> o = b->owner;
  Bool play = Bool(this->state == s_play);
  if (tr(this->gdP) && (this->gdP != o)) {
    this->gdP->gd = 0.;
    this->gdP = und<Ref<Ent>>();
  }
  if (tr(o) && tr(o->i)) {
    auto _3 = this->near(o->x, o->z, this->act(1. - o->team), und<Ref<Ent>>());
    Ref<Ent> n = _3->_0;
    Num d = _3->_1;
    Num a = (tr(n) ? angd(atan2_(n->x - o->x, n->z - o->z), o->rot) : 0.);
    o->gd = (((((tr(play) && (d < 1.9)) && (fabs(a) > 1.5)) && (o->sp < 4.)) && !tr(o->an)) ? ((a > 0.) ? 1. : -1.) : 0.);
    this->gdP = o;
  }
  if (tr(this->plP) && !((this->plP->pull > this->t) && (this->plP->sp > 1.))) {
    this->plP->gd = 0.;
    this->plP = und<Ref<Ent>>();
  }
  {
    auto _4 = Arr<Num>({0., 1.});
    for (size_t _5 = 0; _5 < _4.n(); _5++) {
      Num t = _4.v()[_5];
      Ref<Ent> g = this->gkOf(t);
      if (!tr(g)) { continue; }
      g->setT = max_(0., ({
                           Num _6 = g->setT;
                           tr(_6) ? _6 : 0.;
                         }) - h);
      if ((((((tr(play) && tr(o)) && (o->team != t)) && tr(o->wind)) && (o->an == 1.)) && tr(shotMv(o->mv))) &&
          (hypot_(o->x - g->x, o->z - g->z) < 32.)) {
        g->setT = .25;
      }
    }
  }
  if (tr(play) && (this->st < 1.5)) {
    if (b->isShot == b->kick) {
      {
        auto _7 = this->pl;
        for (size_t _8 = 0; _8 < _7.n(); _8++) {
          Ref<Ent> p = _7.v()[_8];
          if (tr(p->wl) && ((p->wl -= h * 9.) <= 0.)) {
            p->wl = 0.;
            if (!tr(p->an) && !(p->stun > 0.)) {
              this->anim(p, 13., und<Num>());
              p->mv = 1.;
            }
          }
        }
      }
    }
  } else if (tr(play)) {
    {
      auto _9 = this->pl;
      for (size_t _10 = 0; _10 < _9.n(); _10++) {
        Ref<Ent> p = _9.v()[_10];
        p->wl = 0.;
      }
    }
  }
}
/* رد فعل يظهر والكرة ميتة: 1 يداه على رأسه، 2 يحتج، 3 يصفق، 4 يداه على خصره، 5 يلتقط أنفاسه، 6 يوجّه، 7 يعتذر، 8 يشد جوربه*/
void Match::react(Ref<Ent> p, Num mv) {
  if ((((!tr(p) || tr(p->off)) || tr(p->an)) || !tr(p->i)) || (p->stun > 0.)) { return; }
  this->anim(p, 11., und<Num>());
  p->mv = mv;
}
/* سقوط: من يركض يتعثر ويتدحرج، ومن يُضرب من أمامه يسقط على ظهره*/
void Match::drop(Ref<Ent> p, Ref<Ent> by) {
  this->anim(p, 9., und<Num>());
  Num f = (tr(by) ? sin_(p->rot) * (by->x - p->x) + cos_(p->rot) * (by->z - p->z) : 0.);
  p->side = ((rand_() < .5) ? 1. : -1.);
  p->mv = ((p->sp > 3.2) ? 1. : ((f > .25) ? 2. : 0.)); /* كيف ينهض؟ متعب أو متألم: ببطء. والكرة قريبة وهو متوازن: يدفع بيديه ويقفز على قدميه */
  Ref<Rise> R = CFG->duel->rise;
  Ref<Ent> b = this->ball;
  if (((p->mv != 1.) && (tr(p->hurt) || (p->stam < R->slow))) || ((p->mv == 1.) && (p->stam < R->slow * .8))) {
    p->mv = 4.;
  } else if ((hypot_(b->x - p->x, b->z - p->z) < R->near) && (rand_() < R->quick * (.4 + p->bal * .8) * ((p->mv == 1.) ? .6 : 1.))) {
    p->mv = 3.;
  }
}
/* كم يبقى خارج اللعب بعد السقوط: من نهض بسرعة يعود أسرع*/
void Match::downed(Ref<Ent> p, Num s) { p->stun = ((p->mv == 3.) ? min_(s, CFG->duel->rise->stun) : ((p->mv == 4.) ? max_(s, FALLEN[4] - .2) : s)); }
void init_AnimationController() {}
}  // namespace g
