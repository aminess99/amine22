/* مولّد من gameplay/BallController.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
NDict<Arr<Arr<Num>>> HANDP;
void Match::kick(Ref<Ent> p, Num vx, Num vy, Num vz, Str kind, Ref<Ent> target, Num top, Num side) {
  if (isU(top)) top = 0.;
  if (isU(side)) side = 0.;
  Ref<Ent> b = this->ball;
  this->free();
  b->safeG = (((p->an == 7.) || tr(p->hands)) ? ({
    auto _o1 = mk<SafeG>();
    _o1->k = b->kick + 1.;
    _o1->t = this->t + CFG->keeper->safe;
    _o1->team = p->team;
    _o1;
  })
                                              : und<Ref<SafeG>>());
  p->hands = Bool(false); /* تخرج من يدي الحارس: لا يحق لخصم أن يعترضها فوراً */ /* رمية التماس تنطلق من فوق الخط وإلى داخل الملعب، ولو صوّب اللاعب على
                                                                                   امتداد الخط: وإلا احتُسبت خارجة لحظة رميها */
  if ((this->state == s_set) && (this->sp->type == s_throw)) {
    Num s = ({
      Num _2 = sign_(b->z);
      tr(_2) ? _2 : 1.;
    });
    Num v = hypot_(vx, vz);
    Num n = v * CFG->rules->throwIn;
    b->z = s * min_(PW, fabs(b->z));
    if (vz * (-s) < n) {
      vz = -s * n;
      vx = ({
             Num _3 = sign_(vx);
             tr(_3) ? _3 : 1.;
           }) *
           sqrt(v * v - n * n);
    }
  }
  b->vx = vx;
  b->vy = vy;
  b->vz = vz;
  ({
    auto _4 = b;
    if (auto _m = spinOf(vx, vz, top, side)) _4->merge(*_m);
    _4;
  });
  b->knuck = 0.;
  b->kind = kind;
  b->target = ({
    Ref<Ent> _5 = target;
    tr(_5) ? _5 : und<Ref<Ent>>();
  });
  b->last = p;
  b->lastTeam = p->team;
  b->kick++;
  b->t0 = 0.;
  p->cd = .45;
  p->holdT = 0.;
  b->shotOn = Bool(false);
  if (kind != s_head) {
    if ((tr(this->sp) && (this->sp->type == s_throw)) && (this->state == s_set)) {
      this->anim(p, 6., und<Num>());
      p->at = 98. + CFG->rules->throw_->whip;
      p->rot = atan2_(vx, vz);
    } else {
      if (!tr(p->wound)) {
        p->sty = sE;
        this->anim(p, 1., und<Num>());
        p->mv = ((kind == s_shot) ? 1. : (((kind == s_lob) || (kind == s_clear)) ? 2. : 0.));
        p->at = HIT[p->mv];
      }
      if (this->state == s_set) { p->rot = atan2_(vx, vz); }
      if (p->sty != s_heel) {
        p->face = atan2_(vx, vz);
        p->faceT = .22;
      }
    }
  }
  Num s = this->dir[p->team];
  Num line = this->offLine(p->team);
  Bool free = Bool(((this->state == s_set) && tr(this->sp)) && tr(Arr<Str>({s_throw, s_corner, s_goalkick}).includes(this->sp->type)));
  b->flags = (tr(free) ? und<SetK<Num>>()
                       : SetK<Num>::of(this->act(p->team)
                                           .filter([&](Ref<Ent> q) -> Bool { return Bool((q != p) && (q->x * s > line + .25)); })
                                           .template map<Num>([&](Ref<Ent> q) -> Num { return q->id; })));
  if ((kind == s_pass) || (kind == s_lob)) {
    this->stats[p->team]->pass++;
    b->passBy = p;
  } else {
    b->passBy = und<Ref<Ent>>();
  }
  if (this->state == s_set) {
    this->setState(s_play);
    this->on(s_restart, ({
               auto _6 = mk<Ev>();
               _6->e_restart = this->sp->type;
               _6;
             }));
    this->sp = und<Ref<SetPiece>>();
  }
  if ((tr(target) && tr(target->i)) && tr(this->hum(p->team))) { this->take(p->team, target); }
  p->feet = Bool(false);
  this->path = this->predict();
  this->on(s_kick, ({
             auto _o8 = mk<Ev>();
             _o8->p = p;
             _o8->kind = kind;
             _o8->pow = hypot_(vx, vz);
             _o8;
           }));
}
/* تمريرة مقصودة من زميل بالقدم: لا يحق للحارس أن يمسكها بيديه*/
Bool Match::backPass(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  return Bool(((((!tr(p->i) && (b->lastTeam == p->team)) && !!tr(b->last)) && (b->last != p)) && !!tr(b->last->i)) &&
              ((b->kind == s_pass) || (b->kind == s_lob)));
}
/* الاستلام: يحدد جزء الجسم من ارتفاع الكرة، والقدم من جهتها، وجودة اللمسة من المهارة والسرعة والضغط، ثم يوجه الكرة إلى الحركة التالية*/
void Match::gain(Ref<Ent> p, Str by, Str part) {
  Ref<Ent> b = this->ball;
  Ref<Ent> prev = b->passBy;
  Str how = ({
    Str _9 = by;
    tr(_9) ? _9
           : ((((b->lastTeam != p->team) && (b->kind != s_loose)) && (b->kind != sE))
                  ? s_intercept
                  : (((tr(prev) && (prev->team == p->team)) && (prev != p)) ? s_receive : s_loose));
  });
  if ((tr(b->flags) && tr(b->flags.has(p->id))) && (b->lastTeam == p->team)) {
    this->stats[p->team]->off++;
    this->dead(s_freekick, 1. - p->team, clamp(p->x, -50., 50.), clamp(p->z, -32., 32.), ({
                 auto _o10 = mk<Info>();
                 _o10->offside = Bool(true);
                 _o10->p = p;
                 _o10;
               }));
    return;
  }
  if ((tr(prev) && (prev->team == p->team)) && (prev != p)) { this->stats[p->team]->ok++; }
  b->passBy = und<Ref<Ent>>();
  b->flags = und<SetK<Num>>();
  if (tr(prev) && (prev->team == p->team)) {
    p->assist = prev;
  } else {
    p->assist = und<Ref<Ent>>();
  }
  Ref<Mine> u = this->U[p->team];
  Bool hu = this->hum(p->team);
  Ref<Touch2> C = CFG->player->touch;
  Num y = b->y;
  Str k = ({
    Str _11 = part;
    tr(_11) ? _11 : ((y > .95) ? s_chest : ((y > .5) ? s_thigh : s_foot));
  });
  Num away = 0.;
  Num dir = p->rot;
  if (((tr(p->i) && (how != s_tackle)) && (b->touchBy != p)) && !tr(u->buf)) {
    Num rx = b->vx - p->vx;
    Num rz = b->vz - p->vz;
    Num rv = hypot_(rx, rz) + fabs(b->vy) * .6;
    Num near = this->pressure(p);
    dir = this->nextWay(p, hu, near); /* القدم القوية ما أمكن، والأخرى إن جاءت الكرة بعيدة في جهتها أو ضاق الوقت */
    Num rel = angd(atan2_(b->x - p->x, b->z - p->z), p->rot);
    Num R = fabs(rel);
    Num foot =
        ((((((k == s_foot) && (R > .5)) && (R < 2.6)) && (((rel < 0.) ? -1. : 1.) != p->foot)) && ((near < 2.) || (R > 1.15))) ? -p->foot : p->foot);
    p->weak = Bool((k == s_foot) && (foot != p->foot));
    if (k == s_foot) { p->tf = foot; }
    Num bad = clamp((rv - C->free) * C->rate, 0., C->max) * (1.75 - p->dri) * (1. + CFG->player->fatigue->touch * (1. - p->stam)) *
              ((p->sp > 6.) ? C->running : 1.) * ((near < 1.8) ? C->pressed + (.78 - p->com) * .8 : 1.) *
              (tr(p->weak) ? 1. + (C->weak - 1.) * (1.7 - p->wf) / .9 : 1.) * ({
                Num _12 = Dict<Num>::make().put(s_chest, C->chest).put(s_thigh, C->thigh).put(s_head, C->head)[k];
                tr(_12) ? _12 : 1.;
              }) *
              (tr(hu) ? C->human : 1.);
    if (rand_() < bad) { /* لمسة ثقيلة: تفلت وتبقى قريبة */
      Num a = atan2_(b->vx * .35 + p->vx + rnd(-1.5, 1.5), b->vz * .35 + p->vz + rnd(-1.5, 1.5));
      Num v = p->sp * .9 + rnd(1.6, 3.4);
      b->vx = sin_(a) * v;
      b->vz = cos_(a) * v;
      b->vy = max_(0., rnd(-1., 1.4));
      ({
        auto _13 = b;
        if (auto _m = spinOf(b->vx, b->vz, v / BR, 0.)) _13->merge(*_m);
        _13;
      });
      this->free();
      b->last = p;
      b->lastTeam = p->team;
      b->kind = s_loose;
      b->target = p;
      b->touchBy = p;
      b->kick++;
      p->cd = .22;
      this->path = this->predict();
      this->pathAge = 0.;
      p->touch = ({
        auto _o14 = mk<Touch>();
        _o14->k = k;
        _o14->q = s_heavy;
        _o14->foot = foot;
        _o14->weak = p->weak;
        _o14;
      });
      this->on(s_touch, ({
                 auto _15 = mk<Ev>();
                 _15->e_touch = p;
                 _15;
               }));
      return;
    }
    Bool run = Bool((p->sp > 4.5) || (p->ws > 4.5));
    away = ((k == s_foot) ? (tr(run) ? C->away : ((near < 2.2) ? .1 : .28)) * (1.25 - p->dri * .4) : .1);
    p->touch = ({
      auto _o16 = mk<Touch>();
      _o16->k = k;
      _o16->q = ((k != s_foot) ? k : (tr(run) ? s_running : (((near < 2.4) || (p->dri > .84)) ? s_controlled : s_normal)));
      _o16->foot = foot;
      _o16->weak = p->weak;
      _o16;
    });
    p->tch = ({
      auto _o17 = mk<Rolls>();
      _o17->t = C->time;
      _o17->a = dir;
      _o17->d = away;
      _o17->k = k;
      _o17;
    });
    if (!tr(p->an) && (k != s_foot)) {
      this->anim(p, 14., und<Num>());
      p->mv = ((k == s_chest) ? 1. : ((k == s_thigh) ? 2. : 3.));
    } else if ((!tr(p->an) && (p->sp < 2.4)) && (rv > 6.)) {
      this->anim(p, 14., foot);
      p->mv = 4.;
    }
    this->on(s_touch, ({
               auto _18 = mk<Ev>();
               _18->e_touch = p;
               _18;
             }));
  }
  b->touchBy = und<Ref<Ent>>();
  p->cush = ((tr(p->i) && (how != s_tackle)) ? ({
    auto _o19 = mk<Cush>();
    _o19->t = 0.;
    _o19->vx = b->vx;
    _o19->vz = b->vz;
    _o19;
  })
                                             : und<Ref<Cush>>());
  this->own(p, how);
  b->vx = (b->vy = (b->vz = 0.));
  p->think = ((((!tr(hu) && (how == s_receive)) && (b->y < .5)) && (rand_() < CFG->ball->pass->oneTouch + (p->pas - .75)))
                  ? .01
                  : rnd(.1, .3) * (tr(hu) ? 1. : this->D->think));
  p->keep = 0.;
  p->hold = 0.;
  p->shield = 0.;
  p->safe = (tr(hu) ? .7 : .35);
  if (!tr(hu) && tr(p->i)) { p->dd = dir; }
  if (tr(hu)) {
    this->take(p->team, p);
    if (tr(u->buf)) {
      Ref<Buf> q = u->buf;
      u->buf = und<Ref<Buf>>();
      this->carry(0.);
      if (q->a == s_shoot) {
        this->on(s_first, ({
                   auto _20 = mk<Ev>();
                   _20->e_first = p;
                   _20;
                 }));
      }
      this->exec(p, q->a, q->pow, q->mod);
    }
  }
}
/* إلى أين يوجه لمسته الأولى؟ المستخدم: عصاه. الذكاء: إلى الأمام بعيداً عن أقرب خصم*/
Num Match::nextWay(Ref<Ent> p, Bool hu, Num near) {
  Ref<Inp> I_ = this->U[p->team]->inp;
  if (tr(hu)) { return ((I_->mag > .2) ? atan2_(I_->x, I_->z) : p->rot); }
  Num s = this->dir[p->team];
  auto _21 = this->near(p->x, p->z, this->act(1. - p->team), und<Ref<Ent>>());
  Ref<Ent> o = _21->_0;
  Num g = atan2_(s * 18., -p->z * .35);
  if (near > 5.) { return g; }
  Num f = atan2_(p->x - o->x, p->z - o->z);
  Num e = angd(f, g);
  return g + clamp(e, -1.5, 1.5) * clamp((5. - near) / 3.5, 0., 1.);
}
/* هل الكرة حرة بين اللمسات الآن؟ أثناء الجري العادي فقط. في المهارة والركلة والاستلام والوقوف تتولاها القدم مباشرة*/
Bool Match::rolls(Ref<Ent> p, Num sk, Ref<Rolls> T) {
  Ref<Cush> C = p->cush;
  return Bool(((((((((p->i > 0.) && (this->state == s_play)) && (sk < 0.)) && !tr(p->wind)) && !tr(T)) && (p->stun <= 0.)) &&
                (!tr(p->an) || (p->an == 12.))) &&
               (p->sp > (tr(p->roll) ? .7 : 1.) * CFG->player->dribble->from)) &&
              !(tr(C) && (C->t < CFG->player->control->cushion)));
}
/* المراوغة لمسة بلمسة: القدم تدفع الكرة عند خطوتها، ثم تتدحرج الكرة وحدها وتبطئ حتى يلحق بها. لا شيء يشدها بين اللمستين*/
void Match::dribble(Ref<Ent> p, Num h) {
  Ref<Ent> b = this->ball;
  Ref<Dribble> D = CFG->player->dribble;
  Ref<Roll> R = ({
    Ref<Roll> _22 = p->roll;
    tr(_22) ? _22 : (p->roll = ({
                       auto _o23 = mk<Roll>();
                       _o23->t = 9.;
                       _o23->n = 0.;
                       _o23->s = und<Num>();
                       _o23;
                     }));
  });
  R->t += h;
  {
    Num v = hypot_(b->vx, b->vz);
    Num k = ((v > .01) ? max_(0., v - D->drag * h) / v : 0.);
    b->vx *= k;
    b->vz *= k;
    b->x += b->vx * h;
    b->z += b->vz * h;
  }
  Num c = floor((p->ph / 6.2832 - .42) * 2.);
  Bool step = Bool(!isU(R->s) && (c != R->s));
  R->s = c;
  Num foot = (tr((Num)(i32(c) & i32(1.))) ? -1. : 1.);
  Bool go = Bool(p->ws > 1.);
  Num dx = (tr(go) ? p->wx : sin_(p->rot));
  Num dz = (tr(go) ? p->wz : cos_(p->rot));
  Num rx = b->x - p->x;
  Num rz = b->z - p->z;
  Num gap = hypot_(rx, rz);
  Num f = rx * dx + rz * dz;
  Num bv = hypot_(b->vx, b->vz);
  Num want = (tr(go) ? p->ws : 0.);
  if (gap > D->lose) {
    this->free();
    ({
      auto _24 = b;
      _24->kind = s_loose;
      _24->passBy = und<Ref<Ent>>();
      _24->flags = und<SetK<Num>>();
      _24->last = p;
      _24->lastTeam = p->team;
      _24->target = p;
      _24;
    });
    b->kick++;
    b->touchBy = p;
    p->roll = und<Ref<Roll>>();
    this->path = this->predict();
    this->pathAge = 0.;
    this->tick = 0.;
    return;
  } /* لمسة طويلة: الكرة لمن يصل أولاً */
  Num turn = ((bv > .6) ? fabs(angd(atan2_(dx, dz), atan2_(b->vx, b->vz))) : 9.);
  Bool off = Bool((turn > D->turn) || (bv > want + D->over));
  Bool near = Bool((gap < .3) || ((f < D->under) && (gap < D->reach)));
  if (!((tr(near) && (R->t > .1)) ||
        ((gap < D->reach) && ((tr(step) && (tr(off) || (R->t > R->n - .06))) || ((tr(off) && (p->an == 12.)) && (R->t > .12)))))) {
    return;
  } /* أين سيكون بعد T ثانية وهو يتجه حيث يريد؟ هناك تلاقيه الكرة، أمام القدم التي ستلمس */
  Num wx = dx * want;
  Num wz = dz * want;
  Num ex = wx - p->vx;
  Num ez = wz - p->vz;
  Num e = ({
    Num _25 = hypot_(ex, ez);
    tr(_25) ? _25 : 1.;
  });
  Num sp = max_(1.5, p->sp);
  Num P = STRIDE(sp) / sp / 2.;
  auto _26 = this->near(b->x, b->z, this->act(1. - p->team), und<Ref<Ent>>());
  Ref<Ent> o = _26->_0;
  Num od = _26->_1;
  Num tight = ((tr(o) && (od < D->press)) ? D->tight : 1.);
  Num n = max_(1., rint_((D->time + D->perSpeed * max_(0., sp - 3.)) * tight * (1.24 - .3 * p->dri) / P));
  Num T = n * P;
  Num A = D->acc;
  Num ta = min_(T, e / A);
  Num m = A * (ta * T - ta * ta / 2.) / e;
  Num next = (tr((Num)(i32(n) & i32(1.))) ? -foot : foot);
  Num sd = .1 * next + ((tight < 1.) ? .12 * (-sign_(angd(atan2_(o->x - p->x, o->z - p->z), atan2_(dx, dz)))) : 0.);
  Num r = D->ahead + D->reachPer * sp;
  Num X = p->x + p->vx * T + ex * m + dx * r - dz * (-sd);
  Num Z = p->z + p->vz * T + ez * m + dz * r - dx * sd;
  Num vx = (X - b->x) / T;
  Num vz = (Z - b->z) / T;
  Num v = ({
    Num _27 = hypot_(vx, vz);
    tr(_27) ? _27 : .01;
  });
  Num bad = D->err * (1.3 - p->dri) * (1. + max_(0., sp - 6.) * .35) * (1. + (1. - p->stam) * .4);
  Num V = min_(D->max, (v + D->drag * T / 2.) * (1. + gauss() * bad));
  Num a = atan2_(vx, vz) + gauss() * bad * .5;
  b->vx = sin_(a) * V;
  b->vz = cos_(a) * V;
  if (p->dash > 0.) {
    b->vx *= D->dash;
    b->vz *= D->dash;
  }
  R->t = 0.;
  R->n = T;
  R->f = foot;
  p->tf = next;
  p->tapT = this->t;
  p->taps = ({
              Num _28 = p->taps;
              tr(_28) ? _28 : 0.;
            }) +
            1.;
}
void Match::carry(Num h) {
  Ref<Ent> b = this->ball;
  Ref<Ent> p = b->owner;
  Num px = b->x;
  Num pz = b->z;
  if (p->an == 7.) {
    Num X = PL - CFG->keeper->inside; /* الكرة في يديه لا تعبر خط المرمى، ولو دفعه أحد أو أمسكها واقفاً عليه: يخطو إلى الملعب */
    if (fabs(p->x) > X) {
      Num s = sign_(p->x);
      if (p->vx * s > 0.) { p->vx = 0.; }
      p->x -= s * min_(fabs(p->x) - X, 2.4 * h);
    }
    if (tr(p->rel) && (p->mv > 3.)) {
      Ref<Rel> R = p->rel;
      Num e = angd(R->dir, p->rot);
      p->rot += clamp(e, -9. * h, 9. * h);
      auto _29 = handPath(p->mv, 1. - max_(0., R->t) / HIT[p->mv + 3.]);
      Num fw = _29[0];
      Num y = _29[1];
      Num sd = _29[2];
      Num S = sin_(p->rot);
      Num C = cos_(p->rot);
      Num k = ((p->side < 0.) ? 1. : -1.);
      b->x = clamp(p->x + S * fw + C * sd * k, .2 - PL, PL - .2);
      b->z = p->z + C * fw - S * sd * k;
      b->y = y;
      b->vx = p->vx;
      b->vz = p->vz;
      b->vy = 0.;
      if ((R->t -= h) <= 0.) {
        p->rel = und<Ref<Rel>>();
        R->fn();
      }
      return;
    }
    Num f = (tr(p->grab) ? min_(1., ((p->grab->t += h)) / ((p->mv == 3.) ? .3 : CFG->keeper->gather)) : 1.);
    Num g = f * f * (3. - 2. * f); /* يسحبها من حيث أمسكها إلى صدره، ولا تقفز */
    Bool deep = Bool(p->mv == 7.);
    Num ly = (((p->mv == 3.) || tr(deep)) ? 1. - smooth01((p->at - (tr(deep) ? .5 : 1.35)) / .6) : 0.);
    Num fw = .34 + (tr(deep) ? .42 : ((p->mv == 3.) ? .12 * smooth01(p->at / .3) : 0.)) * ly +
             ((p->mv == 1.) ? .4 * smooth01(p->at / .22) * (1. - smooth01((p->at - .45) / .4)) : 0.);
    b->x = p->x + sin_(p->rot) * fw;
    b->z = p->z + cos_(p->rot) * fw; /* طريق اليدين كما في التسجيلات: من الأرض إلى الصدر، ومن فوق الرأس إليه، وعلى العشب حتى ينهض */
    b->y = (tr(deep)
                ? 1.12 - .94 * ly
                : ((p->mv == 3.)
                       ? .3 + .82 * smooth01((p->at - 1.35) / .6)
                       : ((p->mv == 1.) ? .3 + .56 * smooth01((p->at - .06) / .36) + .26 * smooth01((p->at - 1.) / .35)
                                        : ((p->mv == 2.) ? 1.95 - 1.15 * smooth01((p->at - .06) / .42) + .32 * smooth01((p->at - .6) / .5) : 1.12))));
    if (f < 1.) {
      b->x += p->grab->x * (1. - g);
      b->y += p->grab->y * (1. - g);
      b->z += p->grab->z * (1. - g);
    } else {
      p->grab = und<Ref<Grab>>();
    }
    b->x = clamp(b->x, .2 - PL, PL - .2);
    b->vx = p->vx;
    b->vz = p->vz;
    b->vy = 0.;
    return;
  }
  if ((!tr(p->i) && tr(this->inBox(p, p->team))) && !tr(p->feet)) {
    this->hold(p, und<Num>());
    return;
  }
  if ((tr(p->nextSkill) && (p->an == 10.)) && (p->at >= COMBO->at * SLEN[p->mv])) {
    Ref<NextSkill> n = p->nextSkill;
    p->nextSkill = und<Ref<NextSkill>>();
    this->skill(p, n->x, n->z, n->mod);
    if (b->owner != p) { return; }
  } /* القدم المختارة هي التي تلمس: اليسرى بعد اليمنى بنصف خطوة */
  Num u = fmod((fmod(p->ph / 6.2832 - ((p->tf < 0.) ? .92 : .42), 1.)) + 1., 1.);
  Num push = sin_(M_PI * pow_(u, .62));
  Num sk = ((p->an == 10.) ? p->mv : -1.);
  Num w = ((sk < 0.) ? 0. : sin_(min_(1., p->at / SLEN[sk]) * M_PI));
  Ref<Control> G = CFG->player->control; /* القدم التي تلمس الكرة: تتغير مع اتجاه الدوران، وتبعد الكرة عن أقرب خصم */
  if ((u < .08) || isU(p->tf)) {
    auto _30 = this->near(p->x, p->z, this->act(1. - p->team), und<Ref<Ent>>());
    Ref<Ent> o = _30->_0;
    Num d = _30->_1;
    Num a = (tr(o) ? angd(atan2_(o->x - p->x, o->z - p->z), p->rot) : 0.);
    Num turn = ((p->ws > 1.) ? angd(atan2_(p->wx, p->wz), p->rot) : 0.);
    p->tf = ((((d < 2.6) && (fabs(a) > .35)) && (fabs(a) < 2.6)) ? ((a > 0.) ? -1. : 1.) : ((fabs(turn) > .3) ? ((turn > 0.) ? -1. : 1.) : p->foot));
  }
  p->ts = ({
            Num _31 = p->ts;
            tr(_31) ? _31 : 0.;
          }) +
          (p->tf - ({
             Num _32 = p->ts;
             tr(_32) ? _32 : 0.;
           })) *
              min_(1., h * 7.);
  Ref<Rolls> T = p->tch;
  if (tr(T) && ((T->t -= h) <= 0.)) { p->tch = und<Ref<Rolls>>(); }
  Num tq = ((tr(T) && (T->t > 0.)) ? sin_(min_(1., 1. - T->t / CFG->player->touch->time) * M_PI) * T->d : 0.);
  if (tr(h)) {
    Num a = ((p->sp > 1.) ? atan2_(p->vx, p->vz) : p->rot);
    p->sway = ({
                Num _33 = p->sway;
                tr(_33) ? _33 : 0.;
              }) * exp_(-h / .35) +
              fabs(angd(a, ({
                          Num _34 = p->swA;
                          isU(_34) ? a : _34;
                        })));
    p->swA = a;
  } /* كم غيّر اتجاهه للتو */
  Num heavy = 1. + (.82 - p->dri) * G->loose + ((p->sp > 6.2) ? .12 : 0.);
  auto _35 = ((sk >= 0.) ? this->skillBall(p, sk, w)
                         : (tr(p->wind) ? Arr<Num>({(((p->an == 1.) && ((p->mv == 3.) || (p->mv == 13.))) ? G->heel : G->plant),
                                                    (((p->an == 1.) && (p->mv == 12.)) ? .16 : -.12) * p->side})
                                        : Arr<Num>({.4 + G->front * min_(4., p->sp) + (G->push + G->perSpeed * p->sp) * push * heavy +
                                                        ((p->dash > 0.) ? .25 * push : 0.),
                                                    -.1 * p->ts})));
  Num r = _35[0];
  Num sd = _35[1];
  Num k = min_(1., h * (tr(p->wind) ? G->step : ((p->sp > 3.) ? G->lagRun : G->lag)) * (.72 + .36 * p->dri));
  Num S = sin_(p->rot);
  Num C = cos_(p->rot); /* قبل الركلة تقع قدم الارتكاز بجانب الكرة، فتصير في مدى الساق */
  Num qx = (tr(tq) ? sin_(T->a) * tq : 0.);
  Num qz = (tr(tq) ? cos_(T->a) * tq : 0.);
  Num X = p->x + S * r + C * sd + qx;
  Num Z = p->z + C * r - S * sd + qz;
  if ((tr(h) && tr(p->roll)) && !tr(this->rolls(p, sk, T))) {
    p->roll = und<Ref<Roll>>();
    if (!tr(p->wind)) {
      p->cush = ({
        auto _o36 = mk<Cush>();
        _o36->t = 0.;
        _o36->vx = b->vx;
        _o36->vz = b->vz;
        _o36;
      });
    }
  }
  Ref<Cush> U =
      p->cush; /* أول لحظات الاستلام: القدم تمتص سرعة الكرة، فتبطئ في بضعة إطارات بدل أن تقف في إطار واحد. نابض مخمّد يبدأ بسرعة الكرة نفسها */
  if (tr(h) && tr(this->rolls(p, sk, T))) {
    this->dribble(p, h);
    if (b->owner != p) { return; }
  } else if ((((tr(U) && tr(h)) && (U->t < G->cushion)) && !tr(p->wind)) && (sk < 0.)) {
    Num w = G->absorb;
    Num E = exp_(-w * h);
    Num ax = b->x - X;
    Num az = b->z - Z;
    Num ux = U->vx - p->vx;
    Num uz = U->vz - p->vz;
    Num cx = ux + w * ax;
    Num cz = uz + w * az;
    U->t += h;
    b->x = X + (ax + cx * h) * E;
    b->z = Z + (az + cz * h) * E;
    U->vx = p->vx + (ux - w * cx * h) * E;
    U->vz = p->vz + (uz - w * cz * h) * E;
  } else {
    if (tr(h)) { p->cush = und<Ref<Cush>>(); }
    b->x += (X - b->x) * k;
    b->z += (Z - b->z) * k;
  }
  b->y += (BR - b->y) * min_(1., h * ((tr(T) && (T->k != s_foot)) ? 6.5 : 12.));
  if (tr(h)) {
    if (!tr(p->roll)) {
      b->vx = (b->x - px) / h;
      b->vz = (b->z - pz) / h;
    }
    b->wz = -b->vx / BR;
    b->wx = b->vz / BR;
  }
  b->vy = 0.;
  b->wy = 0.;
  p->safe -= h;
  if (tr(this->lines(und<Num>()))) { return; }
  {
    auto _37 = this->act(1. - p->team);
    for (size_t _38 = 0; _38 < _37.n(); _38++) {
      Ref<Ent> o = _37.v()[_38];
      if (((o->stun > 0.) || (o->cd > 0.)) || (o->an == 2.)) { continue; }
      Num d = hypot_(o->x - b->x, o->z - b->z);
      if (d > G->steal) { continue; }
      if (!tr(o->i)) {
        if (tr(this->inBox(b, o->team)) && (rand_() < h * 5.5 * o->gk)) {
          p->stun = .5;
          p->cd = .7;
          this->hold(o, und<Num>());
          this->stats[o->team]->save++;
          return;
        }
        continue;
      }
      Ref<Duel> DU = CFG->duel;
      Ref<Front> F = DU->front;
      Num face = cos_(angd(atan2_(o->x - p->x, o->z - p->z), p->rot));
      Num front = (((((face > .6) && (p->sp > F->sprint)) && !(p->boost > 0.)) && (p->sway < F->turn))
                       ? min_(F->max, 1. + (p->sp - F->sprint) * F->k)
                       : 1.); /* يجري مستقيماً في وجه مدافع: الكرة تصل إلى المدافع أولاً */
      Bool hu = this->hum(o->team);
      Bool user = Bool(tr(hu) && (o == this->U[o->team]->ctl));
      Num rate = (tr(user) ? (tr(this->U[o->team]->inp->press) ? DU->ratePress : (tr(this->U[o->team]->inp->jock) ? DU->rateJockey : DU->rateUser))
                           : (tr(hu) ? 1.3 : DU->rate * this->D->tack * (((o->duel > 0.) || (front > 1.)) ? 1. : .4)));
      if (this->human < 0.) { rate = DU->rate; }
      rate *= exp_(this->edge(o, p) * 1.7) * (1. + clamp(this->po->gap - .55, -.2, .8) * DU->weights->timing);
      rate *= front;
      if (face < -.2) { rate *= .3; }
      if (p->sp > 6.5) { rate *= 1.15; }
      if ((p->shield > 0.) && (face < .3)) { rate *= clamp(1.35 - p->str, .3, .8); }
      if (p->boost > 0.) { rate *= .25; }
      if (p->dash > 0.) { rate *= TUNE->dash->loose; }
      if (p->safe > 0.) { rate *= .2; }
      if (p->an == 13.) { continue; }
      if (((face < -.4) && tr(p->i)) && (rand_() < h * DU->foul->back * (.4 + o->agg * .8))) {
        this->foul(o, p);
        return;
      }
      if ((((((face >= -.4) && tr(p->i)) && !tr(user)) && (p->sp > 3.)) && (hypot_(o->x - p->x, o->z - p->z) < DU->foul->reach)) &&
          (rand_() < h * DU->foul->near * (.4 + o->agg * .8))) {
        this->foul(o, p);
        return;
      } /* يمسكه أو يدوس قدمه وهو يزاحمه */
      if (rand_() < rate * h) {
        this->anim(o, 8., und<Num>());
        this->steal(o, p, .62);
        return;
      }
    }
  }
}
void init_BallController() {
  /* الكرة مع اللاعب: الركل والاستلام والحمل*/
  /* طريق الكرة وهي تغادر يدي الحارس: [أمامه، الارتفاع، إلى جهة يده] عند كل جزء من الحركة*/
  HANDP = NDict<Arr<Arr<Num>>>::make()
              .put(4., Arr<Arr<Num>>({Arr<Num>({0., .34, 1.12, 0.}), Arr<Num>({.28, -.1, .85, .28}), Arr<Num>({.55, -.28, .42, .41}),
                                      Arr<Num>({.7, -.08, .2, .45}), Arr<Num>({.84, .24, .13, .38}), Arr<Num>({1., .58, .14, .3})}))
              .put(5., Arr<Arr<Num>>({Arr<Num>({0., .34, 1.12, 0.}), Arr<Num>({.25, -.25, .95, .1}), Arr<Num>({.5, -.72, 1.2, .02}),
                                      Arr<Num>({.62, -.55, 1.5, .15}), Arr<Num>({.75, -.1, 1.74, .35}), Arr<Num>({.88, .5, 1.76, .32}),
                                      Arr<Num>({1., .92, 1.5, .1})}))
              .put(6., Arr<Arr<Num>>({Arr<Num>({0., .34, 1.12, 0.}), Arr<Num>({.3, .46, 1.04, .02}), Arr<Num>({.56, .58, 1., .06}),
                                      Arr<Num>({.8, .72, .8, .1}), Arr<Num>({1., .82, .46, .12})}));
}
}  // namespace g
