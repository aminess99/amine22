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
        p->kd = 0.;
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
  p->got = this->t;
  Ref<Ent> b = this->ball;
  if ((b->thK == b->kick) && (b->thR == p)) { p->flow = this->t + CFG->ball->thru->flow; } /* أخذ البينية وهو يجري: يكمل بسرعته */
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
  Ref<Touch3> C = CFG->player->touch;
  Num y = b->y;
  Str k = ({
    Str _11 = part;
    tr(_11) ? _11 : ((y > .95) ? s_chest : ((y > .5) ? s_thigh : s_foot));
  });
  Num away = 0.;
  Num dir = p->rot;
  Num err = C->err * .5;
  if (((tr(p->i) && (how != s_tackle)) && (b->touchBy != p)) && !tr(u->buf)) {
    Num rx = b->vx - p->vx;
    Num rz = b->vz - p->vz;
    Num rv = hypot_(rx, rz) + fabs(b->vy) * .6;
    Num near = this->pressure(p);
    dir = this->nextWay(p, hu, near); /* القدم القوية ما أمكن، والأخرى إن جاءت الكرة بعيدة في جهتها أو ضاق الوقت */
    Num rel = angd(atan2_(b->x - p->x, b->z - p->z), p->rot);
    Num R = fabs(rel);
    Num R0 = angd(dir, p->rot);
    Num A = fabs(R0);
    Ref<Ways> Y = C->ways;
    Num way =
        (((((k != s_foot) || tr(p->an)) || (p->sp > Y->sp)) || (rv < Y->v))
             ? 0.
             : ((A > Y->half)
                    ? 2.
                    : ((A > Y->open) ? (((near < Y->near) || (A < Y->side)) ? 3. : 1.)
                                     : (((((near > Y->calm) && (rv < Y->sole)) && (p->sp < 2.4)) && (fmod(this->ball->kick, 2.) == 0.)) ? 4. : 0.))));
    Num foot = ((tr(way) && (way < 4.))
                    ? ((R0 > 0.) ? -1. : 1.)
                    : ((((((k == s_foot) && (R > .5)) && (R < 2.6)) && (((rel < 0.) ? -1. : 1.) != p->foot)) && ((near < 2.) || (R > 1.15)))
                           ? -p->foot
                           : p->foot)); /* كيف يستلم؟ حسب الجهة التي سيلعب إليها: يدور معها، أو يفتح وركه، أو يدفعها بخارج قدمه، أو يوقفها بأسفلها */
    p->weak = Bool((k == s_foot) && (foot != p->foot));
    if (k == s_foot) { p->tf = foot; }
    err = C->err * pow_(2., (C->mid - p->dri) * C->skill) * (.5 + rv / C->fast) * (1. + CFG->player->fatigue->touch * (1. - p->stam)) *
          ((p->sp > 6.) ? C->running : 1.) * ((near < 1.8) ? C->pressed + (.78 - p->com) * .8 : 1.) *
          (tr(p->weak) ? 1. + (C->weak - 1.) * (1.7 - p->wf) / .9 : 1.) * ({
            Num _12 = Dict<Num>::make().put(s_chest, C->chest).put(s_thigh, C->thigh).put(s_head, C->head)[k];
            tr(_12) ? _12 : 1.;
          }) *
          (tr(hu) ? C->human : 1.) * (1. + this->shaken(p));
    Bool run = Bool((p->sp > 4.5) || (p->ws > 4.5));
    away = .1 + fabs(gauss()) * err;
    p->touch = ({
      auto _o13 = mk<Touch>();
      _o13->k = k;
      _o13->q = ((k != s_foot) ? k : (tr(run) ? s_running : (((near < 2.4) || (p->dri > .84)) ? s_controlled : s_normal)));
      _o13->foot = foot;
      _o13->weak = p->weak;
      _o13;
    });
    if (k != s_foot) {
      p->tch = ({
        auto _o14 = mk<Rolls>();
        _o14->t = C->time;
        _o14->a = dir;
        _o14->d = away;
        _o14->k = k;
        _o14->vy = 0.;
        _o14;
      });
    }
    if (!tr(p->an) && (k != s_foot)) {
      this->anim(p, 14., und<Num>());
      p->mv = ((k == s_chest) ? 1. : ((k == s_thigh) ? 2. : 3.));
    } else if (!tr(p->an) && (tr(way) || ((p->sp < 2.4) && (rv > C->trap)))) {
      this->anim(p, 14., foot);
      p->mv = 4.;
      p->kd = way;
    }
    this->on(s_touch, ({
               auto _15 = mk<Ev>();
               _15->e_touch = p;
               _15;
             }));
  }
  b->touchBy = und<Ref<Ent>>();
  p->fst = und<Ref<Fst>>();
  Bool ft = Bool(((p->i > 0.) && (y <= .5)) && (this->state == s_play));
  p->cush = ((tr(p->i) && !tr(ft)) ? ({
    auto _o16 = mk<Cush>();
    _o16->t = 0.;
    _o16->vx = b->vx;
    _o16->vz = b->vz;
    _o16;
  })
                                   : und<Ref<Cush>>());
  this->own(p, how);
  p->cat_ = und<Ref<Cat>>();
  if (tr(ft)) {
    Num f = ({
      Num _17 = p->tf;
      tr(_17) ? _17 : p->foot;
    });
    Num vx = b->vx - p->vx;
    Num vz = b->vz - p->vz; /* ما زالت قادمة إلى قدمه: تكمل طريقها، وتلمسها القدم حين تصل */
    if ((hypot_(vx, vz) > C->catch_->v) && (how != s_tackle)) {
      p->cat_ = ({
        auto _o18 = mk<Cat>();
        _o18->t = 0.;
        _o18->a = dir;
        _o18->e = err;
        _o18->f = f;
        _o18->how = how;
        _o18;
      });
      p->roll = und<Ref<Soon>>();
      p->fst = und<Ref<Fst>>();
    } else {
      this->firstTouch(p, dir, err, f, how);
    }
  } else {
    b->vx = 0.;
    b->vz = 0.;
  }
  b->vy = 0.;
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
                   auto _19 = mk<Ev>();
                   _19->e_first = p;
                   _19;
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
  auto _20 = this->near(p->x, p->z, this->act(1. - p->team), und<Ref<Ent>>());
  Ref<Ent> o = _20->_0;
  Num g = atan2_(s * 18., -p->z * .35);
  if (near > 5.) { return g; }
  Num f = atan2_(p->x - o->x, p->z - o->z);
  Num e = angd(f, g);
  return g + clamp(e, -1.5, 1.5) * clamp((5. - near) / 3.5, 0., 1.);
}
/* ارتجّ للتو من التحام؟ من 1 إلى 0*/
Num Match::shaken(Ref<Ent> p) {
  Num j = ((isU(p->jolt) || isU(p->jolt)) ? -9. : p->jolt);
  return clamp(1. - (this->t - j) / CFG->player->touch->shaken, 0., 1.);
}
/* اللمسة الأولى: القدم تمتص سرعة الكرة لحظة ثم تدفعها بسرعة حقيقية، وبعدها لا يحركها إلا العشب حتى اللمسة التالية.
     يجري: يدفعها أمامه حيث سيصل بعد خطوة. واقف: يوقفها قريباً. err: خطأ اللمسة في الجهة وفي القوة، فالسيئة تبتعد وقد تضيع*/
void Match::firstTouch(Ref<Ent> p, Num dir, Num err, Num foot, Str how) {
  Ref<Ent> b = this->ball;
  Ref<Touch3> C = CFG->player->touch;
  Ref<Dribble> D = CFG->player->dribble;
  Num W = C->absorb;
  Num want = ((p->ws > 1.) ? min_(p->ws, max_(2.6, p->sp + 1.2)) : 0.);
  Num dx = sin_(dir);
  Num dz = cos_(dir);
  Num T = (tr(want) ? C->run : C->settle);
  Num bx = b->x + (b->vx - p->vx) / W;
  Num bz = b->z + (b->vz - p->vz) / W; /* أين سيكون بعد T؟ */
  Num ex = dx * want - p->vx;
  Num ez = dz * want - p->vz;
  Num e = ({
    Num _21 = hypot_(ex, ez);
    tr(_21) ? _21 : 1.;
  });
  Num A = D->acc;
  Num ta = min_(T, e / A);
  Num m = A * (ta * T - ta * ta / 2.) / e;
  Num r = D->ahead + (tr(want) ? C->ahead * min_(1., want / 7.) : 0.);
  Num X = p->x + p->vx * T + ex * m + dx * r;
  Num Z = p->z + p->vz * T + ez * m + dz * r;
  Num vx = (X - bx) / T;
  Num vz = (Z - bz) / T;
  Num v0 = ({
    Num _22 = hypot_(vx, vz);
    tr(_22) ? _22 : .01;
  });
  Num v = min_(v0, max_(((p->an == 12.) ? 0. : want), min_(p->sp, 5.)) + C->gain);
  Num g = fabs(gauss()) * err;
  Num V = min_(C->top, v + D->drag * T / 2. + min_(C->wild, g * C->pop));
  Num a = atan2_(vx, vz) + gauss() * err * C->side; /* لا تسبقه بأكثر مما يلحقه */
  vx = sin_(a) * V;
  vz = cos_(a) * V;
  if ((tr(p->touch) && (g * C->pop > C->heavy)) && (how != s_tackle)) { p->touch->q = s_heavy; }
  p->fst = ({
    auto _o23 = mk<Fst>();
    _o23->t = 0.;
    _o23->vx = vx;
    _o23->vz = vz;
    _o23;
  });
  p->roll = ({
    auto _o24 = mk<Soon>();
    _o24->t = 0.;
    _o24->n = T;
    _o24->s = und<Num>();
    _o24->f = foot;
    _o24->w = 1.;
    _o24->due = 0.;
    _o24->a = dir;
    _o24->e = err;
    _o24->k = 0.;
    _o24;
  });
  p->tf = -foot;
}
/* هل الكرة حرة بين اللمسات الآن؟ دائماً ما دامت على العشب عند لاعب ميدان. المهارة والركلة والاستلام بالصدر تتولاها حركاتها*/
Bool Match::rolls(Ref<Ent> p, Num sk, Ref<Rolls> T) {
  Ref<Cush> C = p->cush;
  return Bool((((((p->i > 0.) && (this->state == s_play)) && (sk < 0.)) && !tr(p->wind)) && !tr(T)) &&
              !(tr(C) && (C->t < CFG->player->control->cushion)));
}
/* المراوغة لمسة بلمسة: القدم تدفع الكرة عند خطوتها، ثم تتدحرج الكرة وحدها وتبطئ حتى يلحق بها. لا شيء يشدها بين اللمستين*/
void Match::dribble(Ref<Ent> p, Num h) { /* قدمه في طريقها إلى الكرة وهي أبعد من مدى ساقه بشبر: يخطو إليها */
  {
    Ref<Step> G = CFG->player->touch->step;
    Ref<Ent> b = this->ball;
    Num x = b->x - p->x;
    Num z = b->z - p->z;
    Num g = hypot_(x, z);
    if ((((tr(p->cat_) || tr(p->fst)) || (tr(p->roll) && (p->roll->due > 0.))) && (g > G->at)) && !(p->stun > 0.)) {
      Num v = min_(G->v, (g - G->at) * G->k);
      p->stp = min_(v, ({
                         Num _25 = p->stp;
                         tr(_25) ? _25 : 0.;
                       }) + G->a * h);
      Num s = p->stp * h / g;
      p->x += x * s;
      p->z += z * s;
    } else {
      p->stp = 0.;
    }
  }
  Ref<Cat> Q = p->cat_;
  if (tr(Q)) {
    Ref<Ent> b = this->ball;
    Ref<Catch> C = CFG->player->touch->catch_;
    Num x = b->x - p->x - sin_(p->rot) * C->at;
    Num z = b->z - p->z - cos_(p->rot) * C->at;
    Num vx = b->vx - p->vx;
    Num vz = b->vz - p->vz;
    if (((Q->t += h) < C->max) && (x * vx + z * vz < -C->near * hypot_(vx, vz))) {
      Num v = hypot_(b->vx, b->vz);
      Num k = ((v > .01) ? max_(0., v - CFG->player->dribble->drag * h) / v : 0.);
      b->vx *= k;
      b->vz *= k;
      b->x += b->vx * h;
      b->z += b->vz * h;
      return;
    }
    p->cat_ = und<Ref<Cat>>();
    this->firstTouch(p, Q->a, Q->e, Q->f, Q->how);
  }
  if ((((p->an == 14.) && (p->mv == 4.)) && (p->at > (tr(p->kd) ? .26 : .1))) && (p->sp > (tr(p->kd) ? 3.4 : 2.8))) {
    p->an = 0.;
    p->at = 0.;
  } /* أوقفها ثم انطلق: لا تبقى حركة الوقوف */
  Ref<Ent> b = this->ball;
  Ref<Dribble> D = CFG->player->dribble;
  Ref<Soon> R = ({
    Ref<Soon> _26 = p->roll;
    tr(_26) ? _26 : (p->roll = ({
                       auto _o27 = mk<Soon>();
                       _o27->t = 9.;
                       _o27->n = 0.;
                       _o27->s = und<Num>();
                       _o27->due = 0.;
                       _o27;
                     }));
  });
  R->t += h;
  Ref<Fst> F = p->fst;
  if (tr(F)) { /* الامتصاص */
    Num u = 1. - exp_(-CFG->player->touch->absorb * h);
    b->vx += (F->vx - b->vx) * u;
    b->vz += (F->vz - b->vz) * u;
    if ((F->t += h) > CFG->player->touch->hold) {
      b->vx = F->vx;
      b->vz = F->vz;
      p->fst = und<Ref<Fst>>();
    }
  } /* غيّر وجهته والكرة ما زالت عند قدمه: يعيد توجيهها معه، ولا تذهب حيث كان يريد قبل أن تصله */
  if (((((tr(R->w) && !isU(R->a)) && (R->k < CFG->player->touch->again)) && (R->t < CFG->player->touch->steer)) && (p->stun <= 0.)) && (p->ws > 1.)) {
    Num a = atan2_(p->wx, p->wz);
    if ((fabs(angd(a, R->a)) > .4) && (hypot_(b->x - p->x, b->z - p->z) < CFG->player->touch->near)) {
      Num lt = (b->x - p->x) * cos_(p->rot) - (b->z - p->z) * sin_(p->rot);
      Num q = ((fabs(lt) > D->sideFoot) ? ((lt > 0.) ? -1. : 1.) : ((R->due > 0.) ? p->tf : R->f));
      if (!(R->due > 0.)) {
        R->due = CFG->player->touch->turnIn;
        p->tf = q;
      }
      R->due -= h;
      if (R->due > 0.) {
        Num v = hypot_(b->vx, b->vz);
        Num k = ((v > .01) ? max_(0., v - D->drag * h) / v : 0.);
        b->vx *= k;
        b->vz *= k;
        b->x += b->vx * h;
        b->z += b->vz * h;
        return;
      }
      R->f = q;
      Num k = R->k + 1.;
      Num e = R->e;
      this->firstTouch(p, a, e, R->f, s_again);
      p->roll->k = k;
      return;
    }
  }
  {
    Num v = hypot_(b->vx, b->vz);
    Num k = ((v > .01) ? max_(0., v - D->drag * h) / v : 0.);
    b->vx *= k;
    b->vz *= k;
    b->x += b->vx * h;
    b->z += b->vz * h;
  } /* الخطوة التي ستقع بعد أن تصل القدم إلى الكرة */
  Num lead = ((R->due > 0.) ? R->due : D->lift);
  Num c = floor((p->ph / 6.2832 + lead * p->sp / STRIDE(max_(1.5, p->sp)) - .42) * 2.);
  Bool step = Bool(!isU(R->s) && (c != R->s));
  R->s = c;
  Num sl = (b->x - p->x) * cos_(p->rot) - (b->z - p->z) * sin_(p->rot);
  Num foot0 = ((fabs(sl) > D->sideFoot) ? ((sl > 0.) ? -1. : 1.) : (tr((Num)(i32(c) & i32(1.))) ? -1. : 1.));
  Bool go = Bool(p->ws > 1.);
  Num dx = (tr(go) ? p->wx : sin_(p->rot));
  Num dz = (tr(go) ? p->wz : cos_(p->rot));
  Num rx = b->x - p->x;
  Num rz = b->z - p->z;
  Num gap = hypot_(rx, rz);
  Num f = rx * dx + rz * dz;
  Num bv = hypot_(b->vx, b->vz);
  Num want = (tr(go) ? p->ws : 0.); /* كرة على جنب: القدم التي في جهتها */
  if ((gap > D->lose) && ((gap > D->lost) || (this->near(b->x, b->z, this->act(1. - p->team), und<Ref<Ent>>())->_1 < gap + D->free))) {
    this->free();
    ({
      auto _28 = b;
      _28->kind = s_loose;
      _28->passBy = und<Ref<Ent>>();
      _28->flags = und<SetK<Num>>();
      _28->last = p;
      _28->lastTeam = p->team;
      _28->target = p;
      _28;
    });
    b->kick++;
    b->touchBy = p;
    p->roll = und<Ref<Soon>>();
    this->path = this->predict();
    this->pathAge = 0.;
    this->tick = 0.;
    return;
  } /* لمسة طويلة: الكرة لمن يصل أولاً */
  Num turn = ((bv > .6) ? fabs(angd(atan2_(dx, dz), atan2_(b->vx, b->vz))) : 9.);
  Bool off = Bool((turn > D->turn) || (bv > want + D->over));
  Bool near = Bool((gap < .3) || ((f < D->under) && (gap < D->reach)));
  if (((tr(p->fst) || (p->stun > 0.)) || ((tr(p->an) && (p->an != 12.)) && !((p->an == 14.) && (p->mv == 4.)))) || (tr(R->w) && (R->t < R->n * .6))) {
    return;
  }
  R->w = 0.;
  if (!tr(go)) { /* واقف: الكرة ساكنة على العشب، ولا يلمسها إلا إذا ابتعدت عن المكان المناسب أو دار جسمه عنها */
    Ref<Still> S = D->still;
    Num ox = p->x + dx * S->at - b->x;
    Num oz = p->z + dz * S->at - b->z;
    Num od = hypot_(ox, oz);
    if (((R->t < S->rest) || (gap > D->reach)) || ((od < S->free) && (bv < S->v))) {
      R->due = 0.;
      return;
    }
    Num lf = ((rx * cos_(p->rot) - rz * sin_(p->rot) > 0.) ? -1. : 1.);
    if (tr(this->soon(p, R, lf, h))) { return; }
    Num V = min_(S->max, od / S->t + D->drag * S->t / 2.);
    b->vx = p->vx * .5 + ox / ({
                           Num _29 = od;
                           tr(_29) ? _29 : 1.;
                         }) * V;
    b->vz = p->vz * .5 + oz / ({
                           Num _30 = od;
                           tr(_30) ? _30 : 1.;
                         }) * V;
    R->t = 0.;
    R->due = 0.;
    R->n = S->t;
    R->f = lf;
    p->tf = lf;
    p->tapT = this->t;
    return;
  }
  if ((gap > D->reach + .25) ||
      !(((R->due > 0.) || (tr(near) && (R->t > .1))) ||
        ((gap < D->reach) && ((tr(step) && (tr(off) || (R->t > R->n - .06 - D->lift))) || ((tr(off) && (p->an == 12.)) && (R->t > .12)))))) {
    R->due = 0.;
    return;
  }
  if (tr(this->soon(p, R, ((R->due > 0.) ? p->tf : foot0), h))) { return; }
  Num foot = p->tf;
      /* القدم تحتاج لحظة لتصل، ومتى بدأت أكملت */ /* أين سيكون بعد T ثانية وهو يتجه حيث يريد؟ هناك تلاقيه الكرة، أمام القدم التي ستلمس */
  Num wx = dx * want;
  Num wz = dz * want;
  Num ex = wx - p->vx;
  Num ez = wz - p->vz;
  Num e = ({
    Num _31 = hypot_(ex, ez);
    tr(_31) ? _31 : 1.;
  });
  Num sp = max_(1.5, p->sp);
  Num P = STRIDE(sp) / sp / 2.;
  auto _32 = this->near(b->x, b->z, this->act(1. - p->team), und<Ref<Ent>>());
  Ref<Ent> o = _32->_0;
  Num od = _32->_1;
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
    Num _33 = hypot_(vx, vz);
    tr(_33) ? _33 : .01;
  });
  Num bad = D->err * (1.3 - p->dri) * (1. + this->shaken(p) * D->shaken) * (1. + max_(0., sp - 6.) * .35) * (1. + (1. - p->stam) * .4);
  Num V = min_(D->max, (v + D->drag * T / 2.) * (1. + gauss() * bad));
  Num a = atan2_(vx, vz) + gauss() * bad * .5;
  b->vx = sin_(a) * V;
  b->vz = cos_(a) * V;
  if (p->dash > 0.) {
    b->vx *= D->dash;
    b->vz *= D->dash;
  }
  R->t = 0.;
  R->due = 0.;
  R->n = T;
  R->f = foot;
  p->tf = next;
  p->tapT = this->t;
  p->taps = ({
              Num _34 = p->taps;
              tr(_34) ? _34 : 0.;
            }) +
            1.;
}
/* القدم في طريقها إلى الكرة: تصل بعد لحظة، ثم تلمس*/
Bool Match::soon(Ref<Ent> p, Ref<Soon> R, Num foot, Num h) {
  if (!(R->due > 0.)) {
    R->due = CFG->player->dribble->lift;
    p->tf = foot;
    return Bool(true);
  }
  R->due -= h;
  return Bool(R->due > 0.);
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
      auto _35 = handPath(p->mv, 1. - max_(0., R->t) / HIT[p->mv + 3.]);
      Num fw = _35[0];
      Num y = _35[1];
      Num sd = _35[2];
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
    Num f = (tr(p->grab) ? min_(1., ((p->grab->t += h)) / ((p->mv == 3.) ? .3 + clamp((p->grab->y - .95) * .5, 0., .28) : CFG->keeper->gather)) : 1.);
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
      b->y += p->grab->y * (1. - ((p->mv == 3.) ? f * f : g)); /* أمسكها طائراً: تسقط معه كما يسقط جسمه */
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
    auto _36 = this->near(p->x, p->z, this->act(1. - p->team), und<Ref<Ent>>());
    Ref<Ent> o = _36->_0;
    Num d = _36->_1;
    Num a = (tr(o) ? angd(atan2_(o->x - p->x, o->z - p->z), p->rot) : 0.);
    Num turn = ((p->ws > 1.) ? angd(atan2_(p->wx, p->wz), p->rot) : 0.);
    p->tf = ((((d < 2.6) && (fabs(a) > .35)) && (fabs(a) < 2.6)) ? ((a > 0.) ? -1. : 1.) : ((fabs(turn) > .3) ? ((turn > 0.) ? -1. : 1.) : p->foot));
  }
  p->ts = ({
            Num _37 = p->ts;
            tr(_37) ? _37 : 0.;
          }) +
          (p->tf - ({
             Num _38 = p->ts;
             tr(_38) ? _38 : 0.;
           })) *
              min_(1., h * 7.);
  Ref<Rolls> T = p->tch;
  if ((tr(T) && ((T->t -= h) <= 0.)) && (b->y < .2)) { p->tch = und<Ref<Rolls>>(); } /* من الصدر أو الفخذ: تبقى له حتى تنزل إلى العشب */
  Num tq = ((tr(T) && (T->t > 0.)) ? sin_(min_(1., 1. - T->t / CFG->player->touch->time) * M_PI) * T->d : 0.);
  if (tr(h)) {
    Num a = ((p->sp > 1.) ? atan2_(p->vx, p->vz) : p->rot);
    p->sway = ({
                Num _39 = p->sway;
                tr(_39) ? _39 : 0.;
              }) * exp_(-h / .35) +
              fabs(angd(a, ({
                          Num _40 = p->swA;
                          isU(_40) ? a : _40;
                        })));
    p->swA = a;
  } /* كم غيّر اتجاهه للتو */
  Num heavy = 1. + (.82 - p->dri) * G->loose + ((p->sp > 6.2) ? .12 : 0.);
  auto _41 = ((sk >= 0.) ? this->skillBall(p, sk, w)
                         : (tr(p->wind) ? Arr<Num>({(((p->an == 1.) && ((p->mv == 3.) || (p->mv == 13.))) ? G->heel : G->plant),
                                                    (((p->an == 1.) && (p->mv == 12.)) ? .16 : -.12) * p->side})
                                        : Arr<Num>({.4 + G->front * min_(4., p->sp) + (G->push + G->perSpeed * p->sp) * push * heavy +
                                                        ((p->dash > 0.) ? .25 * push : 0.),
                                                    -.1 * p->ts})));
  Num r = _41[0];
  Num sd = _41[1];
  Num k = min_(1., h * (tr(p->wind) ? G->step : ((p->sp > 3.) ? G->lagRun : G->lag)) * (.72 + .36 * p->dri));
  Num S = sin_(p->rot);
  Num C = cos_(p->rot); /* قبل الركلة تقع قدم الارتكاز بجانب الكرة، فتصير في مدى الساق */
  Num qx = (tr(tq) ? sin_(T->a) * tq : 0.);
  Num qz = (tr(tq) ? cos_(T->a) * tq : 0.);
  Num X = p->x + S * r + C * sd + qx;
  Num Z = p->z + C * r - S * sd + qz;
  if ((tr(h) && tr(p->roll)) && !tr(this->rolls(p, sk, T))) {
    p->roll = und<Ref<Soon>>();
    if (!tr(p->wind)) {
      p->cush = ({
        auto _o42 = mk<Cush>();
        _o42->t = 0.;
        _o42->vx = b->vx;
        _o42->vz = b->vz;
        _o42;
      });
    }
  }
  Ref<Cush> U =
      p->cush; /* أول لحظات الاستلام: القدم تمتص سرعة الكرة، فتبطئ في بضعة إطارات بدل أن تقف في إطار واحد. نابض مخمّد يبدأ بسرعة الكرة نفسها */
  if (tr(h) && tr(this->rolls(p, sk, T))) {
    this->dribble(p, h);
    if (b->owner != p) { return; }
  } else if (((tr(h) && tr(p->wind)) && tr(p->i)) &&
             (this->state == s_play)) { /* قبل الركلة: الكرة تتدحرج وحدها، واللاعب يضبط خطوته الأخيرة ليضع قدم الارتكاز بجانبها */
    Ref<Dribble> D = CFG->player->dribble;
    Num v = hypot_(b->vx, b->vz);
    Num q = ((v > .01) ? max_(0., v - D->drag * h) / v : 0.);
    Num t = max_(.04, p->wind->t);
    {
      Num cx = b->vx - p->vx;
      Num cz = b->vz - p->vz;
      Num cv = hypot_(cx, cz); /* قادمة بسرعتها: تتدحرج حتى تصل إلى القدم، ثم تلاقيها */
      if (tr(p->wind->come) && ((b->x - p->x - S * r) * cx + (b->z - p->z - C * r) * cz > -G->wait->at * cv)) { p->wind->c = 1.; }
    }
    if (!tr(p->wind->c)) {
      b->vx *= q;
      b->vz *= q;
      b->x += b->vx * h;
      b->z += b->vz * h;
    }
    p->cush = und<Ref<Cush>>();
    p->fst = und<Ref<Fst>>();
    p->cat_ = und<Ref<Cat>>();
    p->roll = und<Ref<Soon>>(); /* مكان الوقوف حسب الاتجاه الذي سيواجهه لحظة الضرب */
    Num fr = ((p->faceT > 0.) ? p->rot + clamp(angd(p->face, p->rot), -G->plantTurn * t, G->plantTurn * t) : p->rot);
    Num fs = sin_(fr);
    Num fc = cos_(fr);
    Num ex = b->x + b->vx * t * .8 - p->x - fs * r - fc * sd - p->vx * t;
    Num ez = b->z + b->vz * t * .8 - p->z - fc * r + fs * sd - p->vz * t;
    Num e = ({
      Num _43 = hypot_(ex, ez);
      tr(_43) ? _43 : 1.;
    });
    Num s = (tr(p->wind->c) ? 0. : min_(e / t, G->adjust) * h);
    p->x += ex / e * s;
    p->z += ez / e * s; /* لعب من لمسة واحدة والكرة قادمة بسرعتها: تستقبلها القدم لحظة ثم تضربها، ولا تعبر من تحته */
    if (tr(p->wind->c)) {
      Num w = G->wait->absorb;
      Num E = exp_(-w * h);
      Num tx = p->x + fs * r + fc * sd;
      Num tz = p->z + fc * r - fs * sd;
      Num ax = b->x - tx;
      Num az = b->z - tz;
      Num cx = b->vx - p->vx + w * ax;
      Num cz = b->vz - p->vz + w * az;
      b->x = tx + (ax + cx * h) * E;
      b->z = tz + (az + cz * h) * E;
      b->vx = p->vx + (cx * (1. - w * h) - w * ax) * E;
      b->vz = p->vz + (cz * (1. - w * h) - w * az) * E;
    } /* لن يصل في وقته؟ تتأخر الضربة قليلاً حتى تصير الكرة في مدى ساقه */
    Num ow = e - G->adjust * t - G->wait->near;
    if ((!tr(p->wind->c) && (ow > 0.)) && (p->wind->w < G->wait->max)) {
      Num q = h * clamp(ow * G->wait->k, 0., G->wait->slow);
      p->wind->w += q;
      p->wind->t += q;
      p->at -= q;
    }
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
    if (tr(T) && tr(p->i)) { /* على صدره أو فخذه: لا تمر خلال جسمه */
      Num B = CFG->player->touch->body;
      Num f = (b->x - p->x) * S + (b->z - p->z) * C;
      Num vf = (U->vx - p->vx) * S + (U->vz - p->vz) * C;
      if (f < B) {
        b->x += S * (B - f);
        b->z += C * (B - f);
        if (vf < 0.) {
          U->vx -= S * vf;
          U->vz -= C * vf;
        }
      }
    }
  } else if (((((tr(h) && tr(T)) && (T->k != s_foot)) && tr(p->i)) && !tr(p->wind)) && (sk < 0.)) { /* تسقط بوزنها أمامه */
    p->cush = und<Ref<Cush>>();
    T->vy -= GRAV * h;
    b->y = max_(BR, b->y + T->vy * h);
    b->x += b->vx * h;
    b->z += b->vz * h;
    Num g = min_(1., h * 7.);
    b->vx += (p->vx - b->vx) * g;
    b->vz += (p->vz - b->vz) * g;
    if (b->y <= BR + .01) {
      p->tch = und<Ref<Rolls>>();
      p->roll = ({
        auto _o44 = mk<Soon>();
        _o44->t = .3;
        _o44->n = .3;
        _o44->s = und<Num>();
        _o44->f = ({
          Num _45 = p->tf;
          tr(_45) ? _45 : p->foot;
        });
        _o44->w = 0.;
        _o44->due = 0.;
        _o44;
      });
    }
  } else {
    if (tr(h)) { p->cush = und<Ref<Cush>>(); }
    if (tr(h) && (sk >= 0.)) {
      b->x += p->vx * h;
      b->z += p->vz * h;
    } /* في المهارة تسير الكرة معه، ولا تلحقه متأخرة */
    b->x += (X - b->x) * k;
    b->z += (Z - b->z) * k;
  }
  if (!(((((tr(h) && tr(T)) && (T->k != s_foot)) && tr(p->i)) && !tr(p->wind)) && (sk < 0.))) { b->y += (BR - b->y) * min_(1., h * 12.); }
  if (tr(h)) {
    if ((!tr(p->roll) && !((tr(T) && (p->tch == T)) && !tr(p->cush))) && !((tr(p->wind) && tr(p->i)) && (this->state == s_play))) {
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
    auto _46 = this->act(1. - p->team);
    for (size_t _47 = 0; _47 < _46.n(); _47++) {
      Ref<Ent> o = _46.v()[_47];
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
      if (this->human < 0.) { rate = DU->rate * (((o->duel > 0.) || (front > 1.)) ? 1. : DU->patient); }
      if (hypot_(o->x - p->x, o->z - p->z) < DU->battle->reach) {
        rate *= exp_(clamp(this->brawn(o) - this->brawn(p), -.4, .4) * DU->battle->win);
      } /* جسم على جسم: الأقوى يأخذها */
      rate *= exp_(this->edge(o, p) * 1.7) * clamp(exp_((this->po->gap - DU->tight->gap) * DU->tight->k), DU->tight->min,
                                                   DU->tight->max); /* الكرة ملتصقة بالقدم: صعبة. لمسة ثقيلة: هذه لحظة المدافع */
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
