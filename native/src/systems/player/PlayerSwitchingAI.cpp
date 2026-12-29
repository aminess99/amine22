/* مولّد من ai/PlayerSwitchingAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* اختيار اللاعب الذي يتحكم به المستخدم: الزر والتبديل التلقائي*/
void Match::switchCtl(Bool manual, Num t) {
  if (isU(t)) t = this->human;
  if (t < 0.) { return; }
  Ref<Mine> u = this->U[t];
  Ref<Ent> best = this->nextCtl(t, manual);
  if (!tr(best)) { return; }
  if (tr(manual) && tr(u->ctl)) {
    u->seen = u->seen.filter([&](Tup<Ref<Ent>, Num> q) -> Bool { return Bool((this->t - q->_1 < 1.6) && (this->t >= q->_1)); }).slice(-3.);
    u->seen.push(({
      auto _1 = mk<TupO<Ref<Ent>, Num>>();
      _1->_0 = u->ctl;
      _1->_1 = this->t;
      _1;
    }));
  }
  this->take(t, best);
}
/* من الأنسب الآن؟
     الكرة حرة أو ممررة: من يصل إلى مسارها أولاً، أي من يستطيع اعتراض التمريرة.
     مع خصم: أسرع من يصل إلى نقطة أمامه في طريقه إلى مرمانا، وهو أمامه لا خلفه.
     من هو خارج الشاشة (الكاميرا تتبع الكرة) يتأخر في الترتيب، والضغط المتكرر يمر على التالي.*/
Ref<Ent> Match::nextCtl(Num t, Bool manual) {
  if (isU(manual)) manual = Bool(true);
  Ref<Mine> u = this->U[t];
  Ref<Ent> b = this->ball;
  Num s = this->dir[t];
  Ref<Ent> o = b->owner;
  Ref<Ent> best = und<Ref<Ent>>();
  Num bv = 1000000000.;
  Num gx = 0.;
  Num gz = 0.;
  if (tr(o)) {
    Num l = ({
      Num _2 = hypot_(-PL * s - o->x, o->z);
      tr(_2) ? _2 : 1.;
    });
    gx = (-PL * s - o->x) / l;
    gz = -o->z / l;
  }
  {
    auto _3 = this->act(t);
    for (size_t _4 = 0; _4 < _3.n(); _4++) {
      Ref<Ent> p = _3.v()[_4];
      if (((!tr(p->i) || ((p == u->ctl) && tr(manual))) || (p->stun > .3)) || (p->an == 9.)) { continue; }
      Num db = hypot_(p->x - b->x, p->z - b->z);
      Num v = und<Num>();
      if (tr(o)) {
        Num d = hypot_(p->x - o->x, p->z - o->z);
        Num k = min_(5., d * .4);
        Num ahead = (p->x - o->x) * gx + (p->z - o->z) * gz;
        v = this->eta(p, o->x + o->vx * .35 + gx * k, o->z + o->vz * .35 + gz * k) * 6. + ((ahead < -1.) ? 4. + min_(4., -ahead * .5) : 0.) -
            p->awr * 1.2;
      } else {
        v = (tr(this->path.len()) ? this->meet(p)->t * 7. : db);
      }
      if (db > 24.) { v += (db - 24.) * .5; }
      if (tr(manual)) {
        {
          auto _5 = u->seen;
          for (size_t _6 = 0; _6 < _5.n(); _6++) {
            auto _7 = _5.v()[_6];
            Ref<Ent> q = _7->_0;
            Num w = _7->_1;
            if (((q == p) && (this->t - w < 1.6)) && (this->t >= w)) { v += 40.; }
          }
        }
      }
      if (v < bv) {
        bv = v;
        best = p;
      }
    }
  }
  return best;
}
/* تبديل تلقائي حسب مكان الكرة ومستوى المساعدة. لا ينتزع منك لاعباً تضغط به، واليدوي لا يبدّل في الدفاع أبداً*/
void Match::autoSwitch(Num t) {
  Ref<Ent> b = this->ball;
  Ref<Mine> u = this->U[t];
  u->ctlT += .1;
  if (tr(b->owner) && (b->owner->team == t)) {
    if (u->ctl != b->owner) { this->take(t, b->owner); }
    return;
  }
  Ref<Ent> c = u->ctl;
  if (((tr(c) && !tr(c->off)) && tr(c->i)) && (b->target == c)) { return; }
  Ref<ASTT> A = AST(((u->asw == s_on) ? 0. : ((u->asw == s_half) ? 1. : ((u->asw == s_off) ? 2. : u->help))));
  Bool dead = ({
    Bool _8 = Bool(!tr(c) || tr(c->off));
    tr(_8) ? _8 : Bool(!tr(c->i));
  });
  Bool ours = Bool(!tr(b->owner) && (b->lastTeam == t));
  Num wait = ({
    Num _9 = A->auto_;
    tr(_9) ? _9 : (tr(ours) ? 1.1 : 0.);
  });
  Bool busy =
      Bool(((!tr(dead) && tr(b->owner)) && ((tr(u->inp->press) || tr(u->inp->jock)) || tr(c->tk))) && (hypot_(c->x - b->x, c->z - b->z) < 9.));
  if (!tr(dead) && ((!tr(wait) || (u->ctlT <= wait)) || tr(busy))) { return; }
  Ref<Ent> n = (tr(b->owner) ? this->nextCtl(t, Bool(false)) : this->chase[t][0]);
  if (((tr(n) && tr(n->i)) && (n != c)) &&
      (tr(dead) || (hypot_(c->x - b->x, c->z - b->z) > hypot_(n->x - b->x, n->z - b->z) + (tr(b->owner) ? 5.5 * ({
                                                                                                            Num _10 = A->gap;
                                                                                                            tr(_10) ? _10 : 2.5;
                                                                                                          }) / 2.
                                                                                                        : 2.5)))) {
    this->take(t, n);
  }
}
void init_PlayerSwitchingAI() {}
}  // namespace g
