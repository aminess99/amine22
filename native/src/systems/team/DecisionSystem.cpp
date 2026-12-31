/* مولّد من ai/DecisionSystem.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* قرار حامل الكرة: يقدّر قيمة كل خيار بالمقياس نفسه (من 0 إلى 1) ويختار الأعلى.
   تسديدة، أو تمريرة إلى كل زميل، أو بينية، أو عرضية، أو تقدم بالكرة، أو حمايتها، أو إبعادها.
   الصفات تغيّر القرار: الهادئ يخطئ التقدير أقل، وصاحب الرؤية يرى تمريرات أبعد، والمراوغ يثق في نفسه، والسريع يهاجم المساحة.*/
void Match::aiBall(Ref<Ent> p, Num h) {
  if (tr(p->wind)) {
    this->setv(p, sin_(p->dd), cos_(p->dd), p->sp);
    return;
  }
  Num T = p->team;
  Num s = this->dir[T];
  Arr<Ref<Ent>> foes = this->act(1. - T);
  Num dg = hypot_(PL * s - p->x, p->z);
  auto _1 = this->near(p->x, p->z, foes, und<Ref<Ent>>());
  Ref<Ent> no = _1->_0;
  Num nd = _1->_1;
  Num top = this->top(p) * .97;
  p->think -= h;
  p->hold = ({
              Num _2 = p->hold;
              tr(_2) ? _2 : 0.;
            }) +
            h; /* خصم يقترب بسرعة: ينظر الآن ويقرر قبل أن يصل إليه، لا بعد أن يلتصق به */
  Ref<Soon2> S = CFG->ball->decide->soon;
  if (((((p->think > S->react) && (p->hold > S->settle)) && (nd < S->from)) && (this->t - ({
                                                                                  Num _3 = p->soonT;
                                                                                  isU(_3) ? -9. : _3;
                                                                                }) >
                                                                                S->every)) &&
      (this->closing(p, no, nd) > S->v)) {
    p->think = S->react;
    p->soonT = this->t;
  }
  if (p->think <= 0.) {
    Ref<Diff> D = ((this->human < 0.) ? DIFF[2] : this->D);
    p->think = rnd(.16, .32) * D->think * (1.5 - p->rea * .6) * (1. + CFG->player->fatigue->react * (1. - p->stam));
    if (tr(this->decide(p, T, s, foes, dg, no, nd, D))) { return; }
  }
  if (p->shield > 0.) {
    p->shield -= h;
    this->shield(p, no, nd);
    return;
  }
  this->setv(p, sin_(p->dd), cos_(p->dd),
             ((p->boost > 0.) ? top * 1.1
                              : (((nd > 2.2) || (cos_(angd(atan2_(no->x - p->x, no->z - p->z), p->dd)) < .1))
                                     ? top * ((((this->plan(T)->hold > .4) && (nd > 5.)) && (dg > 30.)) ? .8 : 1.)
                                     : 6.6)));
}
/* سرعة اقتراب الخصم منه، م/ث*/
Num Match::closing(Ref<Ent> p, Ref<Ent> o, Num d) { return -((o->x - p->x) * (o->vx - p->vx) + (o->z - p->z) * (o->vz - p->vz)) / max_(d, .3); }
/* مرّر وتحرّك: يهرب من ظهر مدافعه إلى الجهة الخالية ويطلب الكرة ثانية*/
void Match::giveGo(Ref<Ent> p, Ref<Ent> m, Num chance) {
  Num s = this->dir[p->team];
  Num lx = p->x * s;
  if ((((((p->ln == s_df) || (lx < -10.)) || (lx > 42.)) || (p->stam < .4)) || (this->order(p) == s_stay)) || (rand_() > chance)) { return; }
  Num line = this->offLine(p->team);
  Num k = ((m->z > p->z) ? -1. : 1.);
  Arr<Ref<Ent>> foes = this->field(1. - p->team);
  Num x = min_(lx + 13., 48.);
  Num z = p->z;
  Num bv = -9.;
  {
    auto _4 = Arr<Num>({-7., -3.5, 0., 3.5, 7.});
    for (size_t _5 = 0; _5 < _4.n(); _5++) {
      Num dz = _4.v()[_5];
      Num q = clamp(p->z + dz, -30., 30.);
      Num v = min_(8., this->near(x * s, q, foes, und<Ref<Ent>>())->_1) + ((sign_(dz) == k) ? .8 : 0.) - fabs(q) * .04;
      if (v > bv) {
        bv = v;
        z = q;
      }
    }
  }
  p->run = ((lx > line - 2.) ? 1.1 : 1.8);
  p->runK = s_forward;
  p->runTo = Arr<Num>({x * s, z});
  p->call = 1.;
}
Bool Match::decide(Ref<Ent> p, Num T, Num s, Arr<Ref<Ent>> foes, Num dg, Ref<Ent> no, Num nd, Ref<Diff> D) {
  Ref<Plan> K = this->plan(T);
  Ref<Decide> C = CFG->ball->decide;
  Num lx = p->x * s;
  Bool wide = Bool(fabs(p->z) > 14.);
  Num press = ((nd < 1.6) ? 1. : ((nd < 3.) ? .5 : 0.));
  auto noise = [&]() -> Num { return (rand_() + rand_() - 1.) * C->noise * D->think * (1.75 - p->com) * (1. + press); };
  Num risk = C->risk * (1. - K->mind * .35) * (tr(K->keep) ? 1.15 : 1.);
  auto lose = [&](Num x, Num z) -> Num {
    return (this->worth(-x, z) - .08) * risk;
  }; /* في المرتدة لا يلعب التمريرة الآمنة إلى الخلف: يقدّر التقدم، ويثق أقل بالقصيرة، ويسدد أبكر قبل أن يتنظم الدفاع */
  Num rush = (((K->phase == s_counter) || ((K->phase == s_chance) && (this->hasT < C->rush->time))) ? (tr(K->counter) ? 1. : C->rush->other) : 0.);
  Num trust = C->trust->pass * (1. - rush * C->rush->trust);
  Num U = -9.;
  Str act = und<Str>();
  auto see = [&](Num u, Str a) -> void {
    if (u > U) {
      U = u;
      act = a;
    }
  }; /* التسديد */
  Num xg = ((dg < 34.) ? this->xg(p) : 0.);
  if (xg > .018) {
    see((.33 + xg * 2.25 + (p->sho - .78) * .25 + ((K->phase == s_chance) ? .03 : 0.) + ((tr(K->final) && (K->lead < 0.)) ? .05 : 0.) -
         max_(0., dg - C->far) * C->farCost * (1. - rush * C->rush->far)) *
                C->shot +
            noise() * .8,
        s_shot);
  } /* العرضية: من الطرف إلى من دخل المنطقة */
  Ref<Rec> cross = und<Ref<Rec>>();
  if (tr(wide) && (lx > 31.)) {
    Num bv = -9.;
    Num n = 0.;
    {
      auto _6 = this->act(T);
      for (size_t _7 = 0; _7 < _6.n(); _7++) {
        Ref<Ent> q = _6.v()[_7];
        if (((q == p) || (q->x * s < 36.)) || (fabs(q->z) > 13.)) { continue; }
        n++;
        Num o = this->near(q->x, q->z, foes, und<Ref<Ent>>())->_1;
        Num low = this->passChance(p, q, q->x, q->z, Bool(false), foes, nd);
        Num v = min_(5., o) * .5 + low * 1.8 + ((q->call > 0.) ? .7 : 0.) + q->tall * .03 + rnd(0., .8);
        if (v > bv) {
          bv = v;
          cross = ({
            auto _o8 = mk<Rec>();
            _o8->m = q;
            _o8->t = (((low > .62) && (lx > 40.)) ? s_pass : s_lob);
            _o8;
          });
        }
      }
    }
    if (tr(cross)) { see(.475 + min_(3., n) * .04 + (tr(K->wings) ? .09 : (tr(K->keep) ? -.06 : 0.)) + ((lx > 40.) ? .05 : 0.) + noise(), s_cross); }
  } /* التمرير: احتمال النجاح × قيمة المكان الجديد - احتمال القطع × خطر فقدها هناك */
  Num crowd = 0.;
  {
    auto _9 = foes;
    for (size_t _10 = 0; _10 < _9.n(); _10++) {
      Ref<Ent> o = _9.v()[_10];
      if (hypot_(o->x - p->x, o->z - p->z) < 13.) { crowd++; }
    }
  } /* كم خصماً في هذه الجهة؟ إن تجمعوا فالجهة الأخرى أفضل */
  Num line = this->offLine(T);
  Ref<Ent> best = und<Ref<Ent>>();
  Str kind = s_pass;
  Num bp = -9.;
  {
    auto _11 = this->act(T);
    for (size_t _12 = 0; _12 < _11.n(); _12++) {
      Ref<Ent> m = _11.v()[_12];
      if (m == p) { continue; }
      Num d0 = hypot_(m->x - p->x, m->z - p->z);
      if (((d0 < 5.) || (d0 > 30. + p->vis * 18.)) || (m->x * s > line + .1 + (1. - p->vis) * 1.6)) { continue; }
      Num tt = d0 / 14.;
      Num fx = clamp(m->x + m->vx * tt, 1. - PL, PL - 1.);
      Num fz = clamp(m->z + m->vz * tt, 1. - PW, PW - 1.);
      Num open = min_(9., this->near(fx, fz, foes, und<Ref<Ent>>())->_1);
      Num d = hypot_(fx - p->x, fz - p->z);
      Num g0 = this->passChance(p, m, fx, fz, Bool(false), foes, nd);
      Num g = g0 + (1. - g0) * trust;
      Num extra = rush * clamp(fx * s - lx, -12., 18.) * C->rush->fwd + ((m->call > 0.) ? .02 : 0.) +
                  (((m == p->gave) && (fx * s > lx + 3.)) ? .02 : 0.) + (((tr(K->wings) && (fabs(fz) > 19.)) && (fx * s > lx - 8.)) ? .03 : 0.) +
                  min_(.05, open * .007) + clamp(fx * s - lx, -14., 22.) * (K->fwd - .06) * .06 - (tr(m->i) ? 0. : .07);
      Num W = this->worth(fx * s, fz);
      Num v = g * (W + extra) - (1. - g) * lose(fx * s, fz);
      Str k = s_pass;
      if (d > 17.) {
        Num q = this->passChance(p, m, fx, fz, Bool(true), foes, nd) * C->trust->lob;
        Num u = q * (W + extra - .015 + K->long_ * .06 +
                     ((((crowd > 3.) && (open > 6.)) && ((fz - p->z) * sign_(({
                                                           Num _13 = p->z;
                                                           tr(_13) ? _13 : 1.;
                                                         })) <
                                                         -22.))
                          ? C->swap
                          : 0.)) -
                (1. - q) * lose(fx * s, fz) * .75;
        if (u > v) {
          v = u;
          k = s_lob;
        }
      }
      if ((((m->run > 0.) && tr(m->runTo)) && (m->runK != s_back)) && tr(m->i)) {
        Num rx = m->runTo[0] - p->x;
        Num rz = m->runTo[1] - p->z;
        Num rl = ({
          Num _14 = hypot_(rx, rz);
          tr(_14) ? _14 : 1.;
        });
        Ref<PassTo> S = this->throughSpot(p, m, rx / rl, rz / rl, rl, 0.);
        if (tr(S)) {
          Num x = S->x;
          Num z = S->z;
          Num q = 1. / (1. + exp_(-(min_(S->margin, S->lane) + .05) / .2)) * C->trust->through * ((m->runK == s_decoy) ? .8 : 1.);
          Num u = q * (this->worth(x * s, z) + .06 + ((tr(K->counter) && (K->phase == s_counter)) ? .05 : 0.) + (p->vis - .78) * .2) -
                  (1. - q) * lose(x * s, z) * .8 + ((p->cue == m) ? CFG->ball->thru->cueWorth : 0.);
          if (u > v) {
            v = u;
            k = s_through;
          }
        }
      } else if ((((((m->ln != s_df) && (fx * s > lx + 5.)) && (lx > -8.)) && (line < 42.)) && (g > .55)) &&
                 (this->near(clamp(m->x + 9. * s, -50., 50.), m->z, this->field(1. - T), und<Ref<Ent>>())->_1 > 6.)) {
        v += .018;
        k = s_through;
      }
      v += noise();
      if (v > bp) {
        bp = v;
        best = m;
        kind = k;
      }
    }
  } /* لا يستعجل: من استلم بلا ضغط ينظر لحظة. والاستحواذ يمرر أسرع */
  Ref<Soon2> SN = C->soon;
  Num soon = clamp((SN->from - nd) / (SN->from - SN->to), 0., 1.) * clamp(this->closing(p, no, nd) / SN->full, 0., 1.);
  if (tr(best)) {
    see(bp - (tr(press) ? 0. : max_(0., SN->wait - p->hold * .05) * (tr(K->keep) ? .4 : 1.)) +
            max_(((press > .5) ? C->early : 0.), soon * SN->gain * ((p->dri > .85) ? .6 : 1.)) +
            min_(SN->most, max_(0., p->hold - SN->hold) * SN->late) + CFG->player->puff->ai * this->gasp(p),
        s_pass);
  } /* التقدم بالكرة: أفضل اتجاه من تسعة، وفرصة أن يحافظ عليها */
  Num ba = 0.;
  Num bs = -99.;
  Num fo = 9.;
  Num g = atan2_((PL - 3.) * s - p->x, ((dg < 30.) ? 0. : p->z * .7) - p->z);
  Arr<Ref<Ent>> back = this->field(1. - T);
  for (Num k = -4.; k <= 4.; k++) {
    Num a = g + k * .42;
    Num x = p->x + sin_(a) * 5.;
    Num z = p->z + cos_(a) * 5.;
    Num f = min_(6., this->near(x, z, foes, und<Ref<Ent>>())->_1);
    Num v = cos_(k * .42) * 3.4 + f * .55 + min_(6., this->near(p->x + sin_(a) * 10., p->z + cos_(a) * 10., back, und<Ref<Ent>>())->_1) * .22;
    if ((fabs(z) > PW - 1.5) || (fabs(x) > PL - 1.)) { v -= 6.; }
    v -= fabs(angd(a, p->rot)) * .25;
    if (v > bs) {
      bs = v;
      ba = a;
      fo = f;
    }
  }
  Num e = this->edge(no, p);
  Num keep = clamp(.985 - max_(0., 3.2 - nd) * C->keep * exp_(e * 1.4) - max_(0., 3. - fo) * .05, .35, .985);
  Num nx = lx + sin_(ba) * s * 5.5;
  Num nz = p->z + cos_(ba) * 5.5;
  see(keep * (this->worth(nx, nz) + (p->dri - .78) * .12 * ((nd < 4.) ? 1. : .4) + ((fo > 5.) ? (p->pace - .75) * .1 : 0.)) -
          (1. - keep) * lose(lx, p->z) + (((K->hold > .4) && (lx < 20.)) ? -.02 : 0.) + ((K->phase == s_counter) ? (K->fwd - .1) * .35 : 0.),
      s_run); /* حماية الكرة: الخصم خلفه أو بجانبه ولا خيار أفضل. وعند التقدم في آخر الدقائق يحتفظ بها قرب الراية */
  Bool behind = Bool(cos_(angd(atan2_(no->x - p->x, no->z - p->z), g)) < .35);
  if ((nd < 2.4) && tr(behind)) {
    see(.955 * this->worth(lx, p->z) - .05 * lose(lx, p->z) + (p->str + p->bal - 1.5) * .05 - min_(.06, p->hold * .02) +
            ((tr(K->final) && (K->lead > 0.)) ? .05 : 0.),
        s_shield);
  } /* الإبعاد تحت الضغط قرب المرمى */
  if ((lx < -30.) && (nd < 2.2)) {
    see(.1 + (1. - p->com) * .12 + ((lx < -42.) ? .05 : 0.) + (((K->lead > 0.) && tr(K->final)) ? .04 : 0.), s_clear);
  }
  p->dd = ba;
  p->act = act;
  p->util = U;
  if (act == s_shot) {
    Ref<ShotPlan> q = this->shotPlan(p);
    p->hold = 0.;
    this->strike(
        p, 1., atan2_(PL * s - p->x, q->az * 3.3 - p->z),
        [=, this]() mutable -> Num {
          this->shoot(p, q->pow, q->az, und<Str>(), q->mod, und<Num>());
          return und<Num>();
        },
        und<Num>(), 0., q->mod);
    if ((q->mod == s_power) && tr(p->wind)) { p->wind->t += TUNE->shots[s_power]->wind; }
    return Bool(true);
  }
  if (act == s_cross) {
    Ref<Ent> m = cross->m;
    Str t = cross->t;
    p->hold = 0.;
    this->strike(
        p, ((t == s_lob) ? 2. : 0.), atan2_(m->x - p->x, m->z - p->z),
        [=, this]() mutable -> Num {
          this->passTo(p, m, s_lob, und<Num>(), und<Num>(), und<Num>(), Bool(false), ((t == s_pass) ? s_low : sE), und<Ref<PassTo>>());
          return und<Num>();
        },
        und<Num>(), 0., ((t == s_lob) ? s_cross : sE));
    return Bool(true);
  }
  if (act == s_pass) {
    Ref<Ent> m = best;
    Str k = kind;
    Num ax = ((k == s_through) ? ((tr(m->runTo) && (m->run > 0.)) ? m->runTo[0] : m->x + 9. * s) - p->x : m->x - p->x);
    Num az = ((k == s_through) ? ((tr(m->runTo) && (m->run > 0.)) ? m->runTo[1] : m->z) - p->z : m->z - p->z);
    Num l = ({
      Num _15 = hypot_(ax, az);
      tr(_15) ? _15 : 1.;
    });
    p->hold = 0.;
    Ref<Thru> Q = CFG->ball->thru;
    if (((k == s_through) && !(m->run > 0.)) && (p->cue != m)) { /* لم ينطلق بعد: يناديه بعينه، ينطلق، ثم تخرج الكرة */
      p->cue = m;
      this->thruRun(m, m->x + 9. * s, m->z, 1.8);
      p->think = rnd(Q->cue[0], Q->cue[1]);
      return Bool(false);
    }
    p->cue = und<Ref<Ent>>();
    Ref<PassTo> S = ((k == s_through) ? this->throughSpot(p, m, ax / l, az / l, l, 0.) : und<Ref<PassTo>>());
    Num hi = ((tr(S) && (S->k == 2.)) ? 1. : 0.);
    if (tr(S)) { this->thruRun(m, S->x, S->z, 1.); }
    this->strike(
        p, (((k == s_lob) || tr(hi)) ? 2. : 0.), atan2_(ax, az),
        [=, this]() mutable -> Num {
          Ref<PassTo> q = ((k == s_through) ? this->throughSpot(p, m, ax / l, az / l, l, (tr(hi) ? 1. : 2.)) : und<Ref<PassTo>>());
          this->passTo(p, m, k, ax / l, az / l, und<Num>(), Bool(false), sE, ((tr(q) && (q->margin > -.35)) ? q : und<Ref<PassTo>>()));
          m->gave = p;
          this->giveGo(p, m, C->giveGo);
          return und<Num>();
        },
        und<Num>(), (((k == s_pass) || (k == s_lob)) ? l : 0.), k);
    return Bool(true);
  }
  if (act == s_clear) {
    Num q = ((fabs(p->z) > 9.) ? sign_(p->z) * rnd(.1, .8) : rnd(-.7, .7));
    p->hold = 0.;
    this->strike(
        p, ((nd < CFG->ball->clear->near) ? 15. : 2.), atan2_(s, q),
        [=, this]() mutable -> Num {
          this->clear(p, s, q, und<Bool>());
          return und<Num>();
        },
        und<Num>(), und<Num>(), und<Str>());
    return Bool(true);
  }
  if (act == s_shield) {
    p->shield = rnd(.3, .55);
    return Bool(false);
  }
  p->shield = 0.; /* واحد ضد واحد: المراوغ يستعمل مهارته إن كان المدافع أمامه وعلى مسافة مناسبة */
  if ((((nd < 3.) && (nd > 1.)) && !tr(behind)) &&
      (rand_() < (.1 + max_(0., p->dri - .72) * 1.5) * ((lx > -15.) ? 1. : .25) * (((K->phase == s_chance) || tr(wide)) ? 1.3 : 1.))) {
    this->skill(p, sin_(ba), cos_(ba), und<Str>());
  }
  return Bool(false);
}
void init_DecisionSystem() {}
}  // namespace g
