/* مولّد من ai/PressingAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* الضغط على حامل الكرة: متى؟ ومن يضغط؟ ومن يغطي خلفه؟ ومن يغلق التمرير؟ ومن يحمي المساحة؟ ومتى يتراجع الفريق؟
   أربعة أدوار فقط تتحرك مع الكرة، والبقية يحفظون التشكيل.*/
void Match::pressing(Num t, Num s, Ref<Ent> c, Arr<Ref<Ent>> all, Arr<Ref<Ent>> foes, Fun<void(Ref<Ent>, Num, Num, Num, Str)> put,
                     SetK<Ref<Ent>> left, Num L) {
  Ref<Plan> K = this->plan(t);
  Ref<TeamMind> T = this->tm[t];
  Ref<Press> P = CFG->team->press;
  Ref<Ent> b = this->ball;
  Ref<Ent> own = b->owner;
  Num lx = c->x * s;
  Num gx = -PL * s;
  Ref<Ent> pr = this->chase[t][0];
  Ref<Ent> cov = this->chase[t][1];
  Num l = ({
    Num _1 = hypot_(gx - c->x, c->z);
    tr(_1) ? _1 : 1.;
  });
  Num ux = (gx - c->x) / l;
  Num uz = -c->z / l;
  Bool facing = (tr(own) ? Bool(cos_(angd(own->rot, ((s > 0.) ? -M_PI / 2. : M_PI / 2.))) > .1) : Bool(true));
  Bool lost = Bool((this->hasT < K->hunt) && (lx > P->counterZone)); /* مهاجموهم أكثر من مدافعينا خلف الكرة؟ نتراجع ونؤخر بدل أن نندفع */
  Num up = 0.;
  Num dn = 0.;
  {
    auto _2 = foes;
    for (size_t _3 = 0; _3 < _2.n(); _3++) {
      Ref<Ent> o = _2.v()[_3];
      if (tr(o->i) && (o->x * s < lx + 4.)) { up++; }
    }
  }
  {
    auto _4 = all;
    for (size_t _5 = 0; _5 < _4.n(); _5++) {
      Ref<Ent> p = _4.v()[_5];
      if (p->x * s < lx - 1.) { dn++; }
    }
  }
  T->mode =
      ((tr(lost) && (K->press > -1.2))
           ? s_counter
           : (((up > dn + 1.) && (lx < 8.))
                  ? s_delay
                  : (((K->press > .4) && (lx > -14.)) ? s_high
                                                      : ((lx < -30.) ? s_box : s_block)))); /* هل يستحق الأمر الضغط الآن؟ على الخط، أو ظهره للمرمى، أو
                                                                                               لمسة ثقيلة، أو فقدنا الكرة للتو، أو تعليمات المدرب */
  T->trig = Bool((!!tr(own) && (T->mode != s_delay)) &&
                 ((((((((fabs(c->z) > 26.) || !tr(facing)) || (this->po->gap > 1.05)) || ((this->po->s == s_receive) && (this->po->at < .3))) ||
                     (T->mode == s_counter)) ||
                    (lx < -34.)) ||
                   (tr(pr) && (this->order(pr) == s_press))) ||
                  (T->mode == s_high))); /* أخطر من يمكنه الاستلام الآن: زميل متقدم وخط التمرير إليه مفتوح */
  Bool on = Bool(!!tr(own) || (!!tr(b->target) && (b->target->team != t)));
  Ref<Ent> out = und<Ref<Ent>>();
  Num ov = -1.;
  if (tr(on)) {
    {
      auto _6 = foes;
      for (size_t _7 = 0; _7 < _6.n(); _7++) {
        Ref<Ent> o = _6.v()[_7];
        if (!tr(o->i) || (o == c)) { continue; }
        Num d = hypot_(o->x - c->x, o->z - c->z);
        if ((d < 5.) || (d > 30.)) { continue; }
        Num v = this->worth(-o->x * s, o->z) + min_(1.5, this->lane(c->x, c->z, o->x, o->z, all, und<Num>())) * .08 - d * .004 +
                ((o->run > 0.) ? .08 : 0.);
        if (v > ov) {
          ov = v;
          out = o;
        }
      }
    }
  }
  T->out = out; /* 1. الضاغط يقترب من زاوية تحجب هذا الزميل بظله، لا من خط مستقيم */
  if (tr(pr)) {
    Num x = c->x + ux * 1.5;
    Num z = c->z + uz * 1.5;
    if (tr(out) && (hypot_(pr->x - c->x, pr->z - c->z) > 2.5)) {
      Num d = ({
        Num _8 = hypot_(out->x - c->x, out->z - c->z);
        tr(_8) ? _8 : 1.;
      });
      x += (out->x - c->x) / d * P->shadow;
      z += (out->z - c->z) / d * P->shadow;
    }
    put(pr, x * s, z, 1., s_press);
    pr->sx = x;
    pr->sz = z;
  }
  if (!tr(on)) { return; }
  Num pr0 = (tr(cov) ? cov->awr : .75); /* 2. المغطي خلف الضاغط من جهة العمق */
  if (tr(cov) && tr(left.has(cov))) {
    Num k = ((lx < -34.) ? P->coverBox : P->cover);
    put(cov, (c->x + ux * k) * s, c->z + uz * k - sign_(c->z) * 1.4, .95, s_cover);
  } /* 3. من يقف في خط التمرير إلى الأخطر */ /* يقرأ اللعب أولاً: بعد كل تمريرة يحتاج لحظة قبل أن يغلق الخط، والأذكى دفاعياً أسرع */
  if ((tr(out) && (left.size() > 4.)) && (((tr(lost) || (lx < -28.)) || !tr(own)) || (this->t - ({
                                                                                        Num _9 = own->got;
                                                                                        tr(_9) ? _9 : 0.;
                                                                                      }) >
                                                                                      P->read * (1.5 - pr0)))) {
    Num u = P->lane;
    Num x = c->x + (out->x - c->x) * u;
    Num z = c->z + (out->z - c->z) * u;
    Ref<Ent> w = und<Ref<Ent>>();
    Num wd = 9.;
    {
      auto _10 = left.arr();
      for (size_t _11 = 0; _11 < _10.n(); _11++) {
        Ref<Ent> p = _10.v()[_11];
        if ((p->ln == s_df) && (p->x * s < L + 3.)) { continue; }
        Num d = this->eta(p, x, z) * 6. - ((p->role == s_lane) ? 1.5 : 0.) - p->awr;
        if (d < wd) {
          wd = d;
          w = p;
        }
      }
    }
    if (tr(w)) { put(w, max_(x * s, L + 2.), z, .92, s_lane); }
  } /* 4. حارس المساحة أمام قلبي الدفاع */
  if (lx < 22.) {
    Num x = min_(L + P->guard, lx - 2.);
    Num z = clamp(c->z * .4, -11., 11.);
    Ref<Ent> w = und<Ref<Ent>>();
    Num wd = 20.;
    {
      auto _12 = left.arr();
      for (size_t _13 = 0; _13 < _12.n(); _13++) {
        Ref<Ent> p = _12.v()[_13];
        if (p->ln != s_mf) { continue; }
        Num d = hypot_(p->x * s - x, p->z - z) + (p->base[0] + .4) * 9. - ((p->role == s_guard) ? 3. : 0.);
        if (d < wd) {
          wd = d;
          w = p;
        }
      }
    }
    if (tr(w)) { put(w, x, z, .85, s_guard); }
  }
}
void init_PressingAI() {}
}  // namespace g
