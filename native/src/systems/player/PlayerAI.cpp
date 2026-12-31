/* مولّد من ai/PlayerAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* سلوك لاعب لا يملك الكرة: ينفذ دوره بحركة طبيعية*/
void Match::aiOff(Ref<Ent> p, Num h) {
  Ref<Ent> b = this->ball;
  Num T = p->team;
  Num s = this->dir[T];
  Arr<Ref<Ent>> ch = (tr(this->chase) ? this->chase[T] : Arr<Ref<Ent>>({}));
  Ref<Ent> own = b->owner;
  Num top = this->top(p);
  Bool attacking = (tr(own) ? Bool(own->team == T) : Bool((b->lastTeam == T) && (b->kind != s_loose)));
  if (!tr(own)) {
    Bool late = Bool(((b->kind == s_pass) && (b->lastTeam != T)) && tr(this->blind(p)));
    if (!tr(late) &&
        (((b->target == p) || ((ch[0] == p) && !((tr(attacking) && tr(b->target)) && (b->target->team == T)))) || ((ch[0] == p) && (b->t0 > 1.6)))) {
      /* لا أمل في السباق ولا أحد يغطي: يقف بين الكرة والمرمى بدل أن يركض خلفها */ /* يفهم الكرة قبل وصولها: إن كانت ستصل إلى قدمه بدأ خطوته في اتجاه
                                                                                      لعبه التالي، بدل أن يركض نحوها ثم يستدير */
      if (tr(this->thru()) && (b->thR == p)) {
        this->chaseThru(p, top);
        return;
      }
      Ref<Reaction> R = CFG->player->reaction;
      if (((b->target == p) && (b->y < 1.)) && !tr(p->an)) {
        Num dx = b->x - p->x;
        Num dz = b->z - p->z;
        Num v2 = b->vx * b->vx + b->vz * b->vz;
        Num t = -(dx * b->vx + dz * b->vz) / ({
          Num _1 = v2;
          tr(_1) ? _1 : 1.;
        }); /* خصم قربه: يقطع الطريق إلى الكرة بخطوات سريعة ويسبقه إليها، بدل أن ينتظرها أو يخطو بعيداً عنها */
        Num sx = dx + b->vx * t;
        Num sz = dz + b->vz * t;
        if ((((v2 > 9.) && (t > R->last)) && (hypot_(sx, sz) < R->side)) && (this->pressure(p) < R->shy)) {
          Num w = ({
            Num _2 = sqrt(v2);
            tr(_2) ? _2 : 1.;
          });
          Num g = R->pull / max_(t, .25);
          this->setv(p, -b->vx / w * R->come + sx * g, -b->vz / w * R->come + sz * g, min_(top, R->come));
          p->look = Bool(true);
          return;
        }
        if ((((v2 > 9.) && (t > 0.)) && (t < R->turn)) && (hypot_(dx + b->vx * t, dz + b->vz * t) < R->near)) {
          Num near = this->pressure(p);
          Num a = this->nextWay(p, Bool(false), near);
          this->setv(p, sin_(a), cos_(a), R->step * ((near < 2.5) ? 1.3 : 1.));
          return;
        }
      }
      Ref<Ent> q = ({
        Ref<Ent> _3 = p->mp;
        tr(_3) ? _3 : b;
      });
      Ref<Ent> o = this->chase[1. - T][0];
      p->look = Bool(false);
      if ((((((b->target != p) && (p->win < CFG->team->chase->giveUp)) && tr(o)) && tr(o->mp)) && (b->isShot != b->kick)) && (q->x * s < 30.)) {
        Num g = -PL * s;
        Num l = ({
          Num _4 = hypot_(g - o->mp->x, o->mp->z);
          tr(_4) ? _4 : 1.;
        });
        p->look = Bool(true);
        this->go(p, o->mp->x + (g - o->mp->x) / l * 2.6, o->mp->z - o->mp->z / l * 2.6, top, .2);
        return;
      }
      this->hunt(p, q, top);
      return;
    } /* كرة ردّها الحارس: المدافع الثاني يندفع إليها أيضاً من جهة المرمى، ولا يقف يتفرج */
    if (((((((ch[1] == p) && tr(p->mp)) && (b->kind == s_loose)) && (this->t - ({
                                                                       Num _5 = b->reb;
                                                                       isU(_5) ? -9. : _5;
                                                                     }) <
                                                                     CFG->keeper->block->rush)) &&
          (this->t - ({
             Num _6 = b->reb;
             isU(_6) ? -9. : _6;
           }) >
           .16)) &&
         (p->mp->x * s < -PL + 24.)) &&
        (p->mp->t < 2.4)) {
      p->look = Bool(false);
      Num g = -PL * s;
      Num l = ({
        Num _7 = hypot_(g - p->mp->x, p->mp->z);
        tr(_7) ? _7 : 1.;
      });
      this->go(p, p->mp->x + (g - p->mp->x) / l * .9, p->mp->z - p->mp->z / l * .9, top, .1);
      return;
    }
    if (((tr(this->thru()) && (b->lastTeam != T)) && (p->ln == s_df)) && tr(this->coverThru(p, top, Bool(ch[1] == p)))) { return; }
    if (tr(this->stepIn(p))) { return; }
  } else if (own->team != T) {
    Bool userT = this->hum(T);
    Ref<Ent> ctl = this->U[T]->ctl;
    Bool press = Bool((ch[0] == p) || ((ch[1] == p) && (ch[0] == ctl)));
    if (tr(press) && !(own->an == 7.)) {
      if ((((p == ch[0]) && !isU(p->sx)) && !tr(userT)) && (hypot_(own->x - p->x, own->z - p->z) > 7.)) {
        p->look = Bool(false);
        this->go(p, p->sx + own->vx * .4, p->sz + own->vz * .4, top, .2);
        return;
      } /* من بعيد: يقترب من زاوية الظل */
      Ref<Plan> KP = this->plan(T);
      Bool delay = Bool((this->tm[T]->mode == s_delay) && !tr(this->inBox(own, T)));
      Num gx = -PL * s;
      Num d = ({
        Num _8 = hypot_(gx - own->x, own->z);
        tr(_8) ? _8 : 1.;
      });
      Num dd = hypot_(own->x - p->x, own->z - p->z);
      Bool far =
          Bool(tr(userT) && ((((this->U[T]->help == 0.) || !tr(ctl)) || (hypot_(ctl->x - b->x, ctl->z - b->z) > 9.)) || tr(this->inBox(own, T))));
      Bool cv = Bool(tr(ch[1]) && (hypot_(ch[1]->x - own->x, ch[1]->z - own->z) < 7.));
      Bool tr_ = this->tm[T]->trig;
      Num K = (tr(userT) ? 1. : this->D->think) * clamp(1. - KP->press * .45, .5, 1.7) * (1.35 - p->agg * .5);
      Num hold = ((((KP->press < -.6) && (b->x * s > 6.)) && !tr(this->inBox(own, T))) ? 5. : 0.);
      p->duel = ({
                  Num _9 = p->duel;
                  tr(_9) ? _9 : 0.;
                }) -
                h;
      if (p->duel < -(tr(tr_) ? .3 : (tr(cv) ? .8 : 1.5)) * K - ({ Num _10 = p->wait; tr(_10) ? _10 : 0.; })) {
        p->duel = (tr(tr_) ? rnd(.8, 1.3) : rnd(.5, .9));
        p->wait = rnd(0., .4) * K;
      }
      Num jock = min_(2.4, this->D->press);
      Ref<Press> P = CFG->team->press;
      Bool soft = Bool((((!tr(tr_) && !tr(this->inBox(own, T))) && (own->x * s > -25.)) && (this->t - ({
                                                                                              Num _11 = own->got;
                                                                                              tr(_11) ? _11 : 0.;
                                                                                            }) <
                                                                                            P->settle)) &&
                       (this->hasT > P->counter));
      Num gap = (tr(userT) ? (tr(this->U[T]->inp->double_) ? 0. : (tr(far) ? ((p->duel > 0.) ? 0. : 1.7) : 4.2))
                           : ((dd > jock + 1.4) ? jock : ((p->duel > 0.) ? 0. : max_(1.1, jock * .75))) + (tr(delay) ? 1.6 : 0.) +
                                 ((tr(userT) && tr(this->get_inp()->double_)) ? 0. : hold));
      p->look = Bool(dd < 7.);
      if ((((((!tr(userT) && (dd < 2.4)) && (dd > 1.2)) && (own->sp > 5.)) && !tr(delay)) && (rand_() < h * .3 * p->agg * this->D->tack)) &&
          !tr(this->inBox(own, T))) {
        this->slide(p);
      } /* حامل واقف يحمي الكرة بظهره: لا يدفعه من الخلف، بل يلتف حوله إلى جهة الكرة ويمد قدمه */
      if ((((((!tr(userT) && !tr(delay)) && tr(this->hum(own->team))) && (own->sp < 1.6)) && (dd < 3.)) && (this->t - ({
                                                                                                              Num _12 = own->shAt;
                                                                                                              tr(_12) ? _12 : 0.;
                                                                                                            }) <
                                                                                                            .2)) &&
          (this->t - ({
             Num _13 = own->sh0;
             tr(_13) ? _13 : 0.;
           }) >
           .7)) {
        Num ox = b->x - own->x;
        Num oz = b->z - own->z;
        Num l = ({
          Num _14 = hypot_(ox, oz);
          tr(_14) ? _14 : 1.;
        });
        Num sd = (((p->x - own->x) * oz - (p->z - own->z) * ox > 0.) ? 1. : -1.);
        Num wr = (((p->x - own->x) * ox + (p->z - own->z) * oz < 0.) ? 1.05 : .3);
        this->go(p, b->x + oz / l * sd * wr, b->z - ox / l * sd * wr, top * .62, .05);
        return;
      } /* حامل مسرع نحو مرمانا: يبدأ التراجع معه قبل أن يصل، بحسب قراءته للعب. من يندفع إليه يفوته */
      Ref<Contain> N = CFG->duel->contain;
      Bool on = Bool((((own->sp > N->sprint) && (dd > 1.)) && (((gx - own->x) * own->vx - own->z * own->vz) / d > N->sprint * .7)) &&
                     (p->x * s < own->x * s));
      Num lead = (tr(on) ? clamp(dd / N->per * ((tr(userT) || (this->human < 0.)) ? 1. : this->D->read), N->min, N->max) : N->min);
      if (tr(on) && !tr(userT)) { gap = max_(gap, ((p->duel > 0.) ? N->gap * .5 : N->gap)); }
      this->go(p, own->x + own->vx * lead + (gx - own->x) / d * gap, own->z + own->vz * lead - own->z / d * gap,
               ((tr(soft) && (dd > 3.)) ? top * P->calm : top), .1);
      return;
    }
  } else {
    p->look = Bool(false);
  }
  Bool run = Bool((((p->role == s_run) || (p->role == s_decoy)) || (p->role == s_drop)) && (p->run > 0.));
  Bool stick = Bool(((p->role == s_mark) && !isU(p->mark)) && (this->order(p) == s_man));
  Num q =
      min_(1., h * ((tr(run) || tr(stick))
                        ? 20.
                        : (((((((p->role == s_mark) || (p->role == s_cover)) || (p->role == s_box)) || (p->role == s_lane)) || (p->role == s_sup)) ||
                            (p->role == s_back))
                               ? 7.
                               : ((p->ln == s_df) ? 5. : 3.))));
  p->qx = (isU(p->qx) ? p->tx : p->qx + (p->tx - p->qx) * q);
  p->qz = (isU(p->qz) ? p->tz : p->qz + (p->tz - p->qz) * q); /* مراقَب عن قرب: خطوتان نحو الكرة تجرّان مدافعه، ثم ينطلق خلفه */
  if ((tr(run) && (p->fake > 0.)) && tr(own)) {
    p->fake -= h;
    Ref<Fake> F = CFG->team->runs->fake;
    p->look = Bool(false);
    this->setv(p, own->x - p->x, own->z - p->z, F->v);
    return;
  }
  Num x = p->qx;
  Num z = p->qz;
  if ((tr(run) && tr(own)) && (own->team == T)) { /* رفع قدمه للبينية: ينطلق الآن، بشرط ألا يسبق الخط لحظة خروج الكرة */
    Bool go = Bool(tr(own->wind) && (own->kd == 4.));
    Num lim = this->offLine(T) - (tr(go) ? .05 : .35) + (tr(go) ? 0. : ({
                Num _15 = p->slack;
                tr(_15) ? _15 : 0.;
              })); /* توقيت الجري بشري: قد يسبق الخط قليلاً */
    if (tr(go) ? ((p->x + p->vx * own->wind->t) * s > lim) : (!tr(own->wind) && (x * s > lim))) {
      x = lim * s; /* ينتظر وهو يجري بمحاذاة الخط، لا واقفاً */
      if (((fabs(p->x - x) < 2.5) && (p->runK != s_back)) && (fabs(z - p->z) < 3.)) {
        z = clamp(p->z + ({
                           Num _16 = sign_(z - p->z);
                           tr(_16) ? _16 : 1.;
                         }) * 4.,
                  -30., 30.);
      }
    }
  }
  if (tr(stick)) {
    Ref<Ent> o = this->pl[p->mark];
    x += o->vx * .3;
    z += o->vz * .3;
  } /* رقابة لصيقة: يتحرك معه لا خلفه */
  p->look = ({
    Bool _17 = Bool(tr(own) && (own->team != T));
    tr(_17) ? _17 : Bool(!tr(own) && !tr(attacking));
  }); /* لا يزاحم حامل الكرة ولا من يجري إليها: يبقى على مسافة تفتح التمرير، والمدافع الزائد يحمي المساحة */
  Ref<Crowd> F = CFG->team->crowd;
  Ref<Ent> c = ({
    Ref<Ent> _18 = own;
    tr(_18) ? _18 : ((tr(ch[0]) && (ch[0] != p)) ? ch[0] : und<Ref<Ent>>());
  });
  if ((((((tr(c) && (c != p)) && (p->role != s_cover)) && (p->role != s_over)) && (p->role != s_under)) && !tr(run)) && !(b->target == p)) {
    Num R = ((tr(own) && (own->team != T)) ? ((p->role == s_mark) ? 0. : F->def) : F->att);
    Num ex = x - c->x;
    Num ez = z - c->z;
    Num e = hypot_(ex, ez);
    if (e < R) {
      Arr<Num> g = ((e > .3) ? Arr<Num>({ex / e, ez / e})
                             : ((hypot_(p->x - c->x, p->z - c->z) > .3)
                                    ? Arr<Num>({(p->x - c->x) / hypot_(p->x - c->x, p->z - c->z), (p->z - c->z) / hypot_(p->x - c->x, p->z - c->z)})
                                    : Arr<Num>({-s, 0.})));
      x = clamp(c->x + g[0] * R, -PL + 1., PL - 1.);
      z = clamp(c->z + g[1] * R, -PW + 1., PW - 1.);
    }
  }
  Num d = hypot_(x - p->x, z - p->z);
  Bool sup = Bool((p->role == s_sup) || (p->role == s_back));
  Ref<Effort> E = CFG->team->effort;
  if (tr(p->rest) ? (d < (tr(sup) ? CFG->team->support->wake : E->wake)) : (d < (tr(sup) ? .5 : .7))) {
    p->rest = Bool(true);
    p->ws = 0.;
    return;
  }
  p->rest = Bool(false);
  if (((tr(c) && (c != p)) && (c->team == T)) && (hypot_(p->x - c->x, p->z - c->z) < F->leave)) {
    this->setv(p, x - p->x, z - p->z, min_(top * .92, 2. + d * 1.6));
    return;
  } /* قريب جداً من زميله: يبتعد بسرعة ويفتح له التمرير */
  Num v = min_(
      top * ((tr(run) || tr(stick)) ? 1. : p->tv),
      1. + d * ((tr(run) || tr(stick))
                    ? 3.
                    : ((p->tv > .9)
                           ? 1.5
                           : ((p->ln == s_df)
                                  ? 1.9
                                  : (tr(sup) ? CFG->team->support->pace
                                             : .85))))); /* الكرة تجاوزته نحو مرماه: يعود خلفها بأقصى سرعته. وما لم يكن مستعجلاً يمشي أو يهرول، ويسرع
                                                            كلما ابتعد عن مكانه أو اقتربت الكرة. مقيس من مباريات حقيقية: اللاعب يمشي نصف الوقت */
  if (((((tr(own) && (own->team != T)) && (p->ln != s_fw)) && ((p->x - b->x) * s > 1.)) && ((x - p->x) * s < -1.5)) && (b->x * s < E->back)) {
    v = max_(v, min_(top, 1. + d * 2.));
  } else if ((!tr(run) && !tr(stick)) && (p->tv < .95)) {
    v = min_(v, clamp(E->walk + (d - E->free) * E->k, E->walk, E->run) +
                    (1. - clamp((hypot_(p->x - b->x, p->z - b->z) - E->near) / (E->far - E->near), 0., 1.)) * E->plus);
  }
  this->setv(p, x - p->x, z - p->z, v);
}
void init_PlayerAI() {}
}  // namespace g
