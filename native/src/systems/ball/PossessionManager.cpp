/* مولّد من gameplay/PossessionManager.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Ref<POSST> POSS;
/* how: كيف وصلت إليه؟ receive من زميل، intercept قطعها، tackle افتكها، loose كرة حرة، hold بيدي الحارس*/
void Match::own(Ref<Ent> p, Str how) {
  if (isU(how)) how = s_loose;
  Ref<Ent> b = this->ball;
  Ref<Po> P = this->po;
  Num was = P->team;
  this->shotBy = und<Ref<ShotBy>>();
  b->owner = p;
  p->feet = Bool(false);
  b->last = p;
  b->lastTeam = p->team;
  b->target = und<Ref<Ent>>();
  b->kind = sE;
  if (was != p->team) {
    P->team = p->team;
    P->t = 0.;
    P->seq = 0.;
    P->won = ({
      auto _o2 = mk<Won>();
      _o2->p = p;
      _o2->how = how;
      _o2->at = this->t;
      _o2->x = p->x;
      _o2;
    });
    this->turnover(p, how);
  } else if (how == s_receive) {
    P->seq++;
  }
  P->how = how;
  P->by = p;
  P->at = 0.;
}
void Match::free() { this->ball->owner = und<Ref<Ent>>(); }
void Match::turnover(Ref<Ent> p, Str how) {
  Dict<Arr<Num>> c = ({
    Dict<Arr<Num>> _3 = this->count;
    tr(_3) ? _3
           : (this->count = Dict<Arr<Num>>::make()
                                .put(s_intercept, Arr<Num>({0., 0.}))
                                .put(s_tackle, Arr<Num>({0., 0.}))
                                .put(s_loose, Arr<Num>({0., 0.}))
                                .put(s_receive, Arr<Num>({0., 0.}))
                                .put(s_hold, Arr<Num>({0., 0.})));
  });
  if (tr(c[how])) { c[how].w(p->team)++; }
}
/* تُستدعى مرة واحدة في آخر كل خطوة*/
void Match::possession(Num h) {
  Ref<Ent> b = this->ball;
  Ref<Po> P = this->po;
  Ref<Ent> o = b->owner;
  P->t += h;
  P->at += h;
  P->air = Bool(b->y > .75);
  P->free = Bool(!tr(o));
  Str s = und<Str>();
  if (tr(o)) {
    s = ((((P->at < .35) && (P->how != s_loose)) && (P->how != s_hold))
             ? ((P->how == s_receive) ? s_receive : ((P->how == s_tackle) ? s_tackle : s_intercept))
             : s_control);
  } else if (b->isShot == b->kick) {
    s = s_shot;
  } else if (((b->kind == s_pass) || (b->kind == s_lob)) && tr(b->target)) {
    s = s_pass;
  } else {
    s = (tr(P->air) ? s_air : s_loose);
  }
  if (s != P->s) {
    P->prev = P->s;
    P->s = s;
    P->since = 0.;
  } else {
    P->since += h;
  } /* يستعد للتسديد؟ وكم الكرة بعيدة عن قدمه؟ ومن أقرب لاعب من كل فريق؟ */
  P->ready = Bool(!!((tr(o) && tr(o->wind)) && tr(shotMv(o->mv))));
  P->gap = (tr(o) ? hypot_(b->x - o->x, b->z - o->z) : 0.);
  Num d0 = 1000000000.;
  Num d1 = 1000000000.;
  {
    auto _4 = this->pl;
    for (size_t _5 = 0; _5 < _4.n(); _5++) {
      Ref<Ent> p = _4.v()[_5];
      if (tr(p->off) || (p == o)) { continue; }
      Num d = (p->x - b->x) * (p->x - b->x) + (p->z - b->z) * (p->z - b->z);
      if (tr(p->team)) {
        if (d < d1) {
          d1 = d;
          P->near.w(1) = p;
        }
      } else if (d < d0) {
        d0 = d;
        P->near.w(0) = p;
      }
    }
  }
  P->dist.w(0) = sqrt(d0);
  P->dist.w(1) = sqrt(d1);
}
/* أي فريق في حالة هجوم؟ من معه الكرة، أو من سيصل إليها أولاً إن كانت حرة. كرة مشتركة لا تقلب الفريقين فوراً*/
void Match::holder() {
  Ref<Ent> b = this->ball;
  Ref<Ent> a = this->chase[0][0];
  Ref<Ent> c = this->chase[1][0];
  Num has = (tr(b->owner) ? b->owner->team
                          : ((((b->kind == s_loose) && tr(a)) && tr(c)) ? ((({
                                                                              Num _6 = ({
                                                                                auto _7 = a->mp;
                                                                                isU(_7) ? und<Num>() : _7->t;
                                                                              });
                                                                              isU(_6) ? 9. : _6;
                                                                            }) + ((this->has == 0.) ? -.35 : 0.) <
                                                                            ({
                                                                              Num _8 = ({
                                                                                auto _9 = c->mp;
                                                                                isU(_9) ? und<Num>() : _9->t;
                                                                              });
                                                                              isU(_8) ? 9. : _8;
                                                                            }) + ((this->has == 1.) ? -.35 : 0.))
                                                                               ? 0.
                                                                               : 1.)
                                                                        : b->lastTeam));
  if (has == this->has) {
    this->flip = 0.;
    this->hasT += .1;
    return;
  }
  if ((!tr(b->owner) && (this->has >= 0.)) && ((this->flip = ({
                                                               Num _10 = this->flip;
                                                               tr(_10) ? _10 : 0.;
                                                             }) +
                                                             1.) < 3.)) {
    return;
  }
  this->flip = 0.;
  this->has = has;
  this->hasT = 0.;
  {
    auto _11 = this->pl;
    for (size_t _12 = 0; _12 < _11.n(); _12++) {
      Ref<Ent> p = _11.v()[_12];
      p->run = 0.;
      p->runTo = und<Arr<Num>>();
      p->runK = sE;
      p->call = 0.;
      p->mark = und<Num>();
    }
  }
}
void init_PossessionManager() {
  /* الاستحواذ: جهة واحدة تكتب من يملك الكرة وتقرر حالتها، ويقرأ منها كل نظام آخر.
     owner يتغير هنا فقط: own(p) يعطي الكرة لِلاعب، وfree() يحررها. والحالة po.s تُحسب مرة كل خطوة بعد الفيزياء.*/
  POSS = ({
    auto _o1 = mk<POSST>();
    _o1->CONTROL = s_control;
    _o1->LOOSE = s_loose;
    _o1->AIR = s_air;
    _o1->PASS = s_pass;
    _o1->SHOT = s_shot;
    _o1->RECEIVE = s_receive;
    _o1->TACKLE = s_tackle;
    _o1->INTERCEPT = s_intercept;
    _o1;
  });
}
}  // namespace g
