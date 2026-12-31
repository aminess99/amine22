/* مولّد من gameplay/PlayerController.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* أوامر المستخدم وحركة لاعبه*/
void Match::cmd(Str a, Num pow, Num t, Str mod) {
  if (isU(pow)) pow = .4;
  if (isU(t)) t = this->human;
  if (isU(mod)) mod = sE;
  ground(this->cfg->wet);
  if ((t < 0.) || !tr(this->hum(t))) { return; }
  Ref<Mine> u = this->U[t];
  if (this->state == s_pen) {
    this->penCmd(a, pow, t, mod);
    return;
  }
  Ref<Ent> p = u->ctl;
  Ref<Ent> b = this->ball;
  if (!tr(p)) { return; }
  Bool mine = Bool(((b->owner == p) && (this->state == s_play)) || ((this->state == s_set) && (this->sp->taker == p)));
  if (a == s_quick) {
    if (((this->state == s_dead) && tr(this->pend->quick)) && (this->pend->team == t)) { this->pend->want = Bool(true); }
    return;
  }
  if (a == s_dash) {
    if (this->state == s_play) { this->dash(p); }
    return;
  }
  if (tr(mine)) {
    this->exec(p, a, pow, mod);
    return;
  }
  if (this->state != s_play) { return; }
  if (a == s_switch) {
    this->switchCtl(Bool(true), t);
    return;
  }
  if (((a == s_slide) && !tr(({
         auto _1 = b->owner;
         isU(_1) ? und<Num>() : _1->i;
       }))) &&
      tr(b->owner)) {
    return;
  }
  if (a == s_slide) {
    if ((b->lastTeam != t) || (tr(b->owner) && (b->owner->team != t))) { this->slide(p); }
    return;
  } /* كرة حرة أو عالية قرب مرمانا: «تدخل» يبعدها من أول لمسة */
  if ((a == s_clear) || ((((a == s_tackle) && !tr(b->owner)) && (b->x * this->dir[t] < -22.)) && (hypot_(b->x - p->x, b->z - p->z) < 8.))) {
    if (!tr(b->owner)) {
      u->buf = ({
        auto _o2 = mk<Buf>();
        _o2->a = s_clear;
        _o2->pow = pow;
        _o2->mod = mod;
        _o2->t = .9;
        _o2;
      });
    }
    return;
  }
  if (a == s_tackle) {
    if ((b->lastTeam != t) || (tr(b->owner) && (b->owner->team != t))) { this->tackle(p); }
    return;
  }
  if (tr(Arr<Str>({s_pass, s_through, s_lob, s_shoot}).includes(a))) {
    u->buf = ({
      auto _o3 = mk<Buf>();
      _o3->a = a;
      _o3->pow = pow;
      _o3->mod = mod;
      _o3->t = .9;
      _o3;
    });
  }
}
void Match::exec(Ref<Ent> p, Str a, Num pow, Str mod) {
  if (isU(mod)) mod = sE;
  if (tr(p->wind) || (tr(p->rel) && (p->an == 7.))) { return; }
  Ref<Inp> I_ = this->U[p->team]->inp;
  Num x = I_->x;
  Num z = I_->z;
  Num mag = I_->mag;
  if (mag < .25) {
    x = sin_(((this->state == s_set) ? this->sp->aim : p->rot));
    z = cos_(((this->state == s_set) ? this->sp->aim : p->rot));
  } /* العصا متروكة ووجهه إلى مرماه القريب: اللعبة تخرج إلى الأمام والجانب، لا إلى شبكته */
  {
    Num g = this->dir[p->team];
    if ((((mag < .25) && (this->state == s_play)) && (p->x * g < -PL + 30.)) && (x * g < .25)) {
      x = g * .8;
      z = ((p->z < 0.) ? -.6 : .6);
    } else if ((p->an == 7.) && (x * g < 0.)) {
      x = -x;
    }
  }
  Num l = ({
    Num _4 = hypot_(x, z);
    tr(_4) ? _4 : 1.;
  });
  x /= l;
  z /= l;
  Str set = ((this->state == s_set) ? this->sp->type : sE);
  if (a == s_shoot) {
    Num far = hypot_(PL * this->dir[p->team] - this->ball->x, this->ball->z);
    if ((set == s_throw) || (set == s_kickoff)) {
      this->pass(p, x, z, pow, s_pass, und<Str>());
    } else if (((set == s_goalkick) || (p->an == 7.)) || (far > 42.)) {
      this->strike(
          p, 2., atan2_(x, z),
          [=, this]() mutable -> Num {
            this->pass(p, x, z, .9, s_lob, und<Str>());
            return und<Num>();
          },
          atan2_(x, z), und<Num>(), und<Str>());
    } else {
      Ref<Ent> b = this->ball;
      Num s = this->dir[p->team];
      Num az = ((I_->mag > .25) ? z : und<Num>());
      Bool man = Bool(((this->U[p->team]->help == 2.) && !isU(az)) && (x * s > .12));
      Num aim =
          (tr(man) ? clamp(b->z + z / (x * s) * (PL - b->x * s), -11., 11.) : und<Num>()); /* يدوي: الكرة تذهب حيث تشير العصا، ولو خارج المرمى */
      this->strike(
          p, 1., und<Num>(),
          [=, this]() mutable -> Num {
            this->shoot(p, pow, az, und<Str>(), mod, aim);
            return und<Num>();
          },
          atan2_(PL * s - b->x, ({
                                  Num _5 = aim;
                                  isU(_5) ? (tr(az) ? sign_(az) * 2.6 : 0.) : _5;
                                }) - b->z),
          0., mod);
      if ((mod == s_power) && tr(p->wind)) { p->wind->t += TUNE->shots[s_power]->wind; }
    }
  } else if (a == s_clear) {
    if ((p->an == 7.) || tr(set)) {
      this->strike(
          p, 2., und<Num>(),
          [=, this]() mutable -> Num {
            this->pass(p, x, z, .9, s_lob, und<Str>());
            return und<Num>();
          },
          atan2_(x, z), und<Num>(), und<Str>());
    } else {
      Num s = this->dir[p->team];
      if (I_->mag < .25) {
        x = s;
        z = sign_(({
              Num _6 = p->z;
              tr(_6) ? _6 : 1.;
            })) *
            .45;
      }
      this->strike(
          p, ((this->pressure(p) < CFG->ball->clear->near) ? 15. : 2.), und<Num>(),
          [=, this]() mutable -> Num {
            this->clear(p, x, z, und<Bool>());
            return und<Num>();
          },
          atan2_(x, z), und<Num>(), und<Str>());
    }
  } else if (a == s_skill) {
    this->skill(p, x, z, mod);
  } else if ((((a == s_through) && (this->state == s_play)) && (this->U[p->team]->help != 2.)) && (p->an != 7.)) {
    Ref<AimThrough> q = this->aimThrough(p, x, z, pow, 14. + pow * 24., ((mod == s_chip) ? 1. : 0.));
    Bool hi = Bool(tr(q) && (q->spot->k == 2.));
    p->thk = (tr(hi) ? 1. : 2.);
    if (tr(q)) { this->thruRun(q->m, q->spot->x, q->spot->z, 1.); }
    this->strike(
        p, (tr(hi) ? 2. : 0.), und<Num>(),
        [=, this]() mutable -> Num {
          this->pass(p, x, z, pow, a, mod);
          return und<Num>();
        },
        atan2_(x, z), 0., a);
  } else if (((a == s_pass) || (a == s_through)) || (a == s_lob)) {
    this->strike(
        p, ((a == s_lob) ? 2. : 0.), und<Num>(),
        [=, this]() mutable -> Num {
          this->pass(p, x, z, pow, a, mod);
          return und<Num>();
        },
        atan2_(x, z), (((((a == s_pass) && !tr(mod)) || (a == s_lob)) && !tr(set)) ? ((a == s_lob) ? 16. + pow * 28. : 9. + pow * 24.) : 0.), a);
  }
}
/* اندفاع: قفزة سرعة قصيرة. بالكرة تبتعد عن القدم فيسهل قطعها، وتكلف من اللياقة*/
Bool Match::dash(Ref<Ent> p) {
  Ref<Dash> D = TUNE->dash;
  if ((((((((p->hurt == 2.) || (p->dashCd > 0.)) || (p->stun > 0.)) || (p->stam < D->min)) || (p->an == 2.)) || (p->an == 9.)) || (p->an == 7.)) ||
      tr(p->wind)) {
    return Bool(false);
  }
  p->dash = D->t;
  p->dashCd = D->cd;
  p->puff = max_(0., p->puff - CFG->player->puff->dash);
  p->stam = max_(.25, p->stam - D->stam);
  p->fit = max_(.35, p->fit - D->stam * .12);
  Ref<Inp> I_ = this->U[p->team]->inp;
  Num a = ((I_->mag > .25) ? atan2_(I_->x, I_->z) : p->rot);
  Num v = max_(p->sp, 3.);
  if (fabs(angd(a, p->rot)) < 1.2) {
    p->vx = sin_(a) * v;
    p->vz = cos_(a) * v;
  }
  this->on(s_dash, ({
             auto _7 = mk<Ev>();
             _7->e_dash = p;
             _7;
           }));
  return Bool(true);
}
void Match::userMove(Ref<Ent> p, Num h) {
  Num x = p->wx * p->ws;
  Num z = p->wz * p->ws;
  p->look = Bool(false);
  this->drive(p, h);
  if (p->hand > 0.) {
    Num k = 1. - p->hand / TUNE->hand;
    Num X = x + (p->wx * p->ws - x) * k;
    Num Z = z + (p->wz * p->ws - z) * k;
    p->hand -= h;
    if (this->ball->owner != p) { this->setv(p, X, Z, hypot_(X, Z)); }
  }
}
void Match::drive(Ref<Ent> p, Num h) {
  Ref<Ent> b = this->ball;
  Ref<Inp> I_ = this->U[p->team]->inp;
  Bool mine = Bool(b->owner == p);
  Num top = this->top(p);
  Ref<Sprint> R = TUNE->sprint;
  p->spr = clamp(({
                   Num _8 = p->spr;
                   tr(_8) ? _8 : 0.;
                 }) + (((tr(I_->sprint) || ((p->flow > this->t) && (I_->mag > .6))) && (I_->mag > .15)) ? h / R->up : -h / R->down),
                 0., 1.);
  Num sp = (R->jog + (top - R->jog) * p->spr * (2. - p->spr)) * (tr(mine) ? .94 : 1.) * min_(1., .35 + I_->mag * .75);
  if (p->dash > 0.) { sp = top * TUNE->dash->v; }
  Num auto_ = AST(this->U[p->team]->help)->press;
  if (p->an == 7.) {
    if (tr(p->rel)) {
      p->ws = 0.;
      return;
    }
    p->holdT += h;
    p->ws = 0.;
    if (I_->mag > .25) { p->rot += clamp(angd(atan2_(I_->x, I_->z), p->rot), -6. * h, 6. * h); }
    if (p->holdT > 5.) { this->keepThrow(p); }
    return;
  }
  if (tr(mine)) {
    p->keep = 0.;
    if (p->boost > 0.) { sp = max_(sp, top * 1.12); }
    if (I_->mag > .15) {
      this->setv(p, I_->x, I_->z, sp);
    } else if ((p->boost > 0.) || (p->dash > 0.)) {
      this->setv(p, sin_(p->rot), cos_(p->rot), sp);
    } else {
      p->ws = 0.;
      auto _9 = this->near(p->x, p->z, this->act(1. - p->team), und<Ref<Ent>>());
      Ref<Ent> o = _9->_0;
      Num d = _9->_1;
      p->shield = 0.;
      if (((tr(o) && (d < 2.3)) && !tr(p->an)) && !tr(p->wind)) {
        p->shield = .1;
        this->shield(p, o, d);
      }
    }
    return;
  } /* ترك العصا وخصم قريب: يحمي الكرة بجسمه */
  if (tr(b->owner) && (b->owner->team != p->team)) {
    Ref<Ent> o = b->owner;
    Num od = hypot_(o->x - p->x, o->z - p->z);
    Bool idle = Bool(((I_->mag < .15) && !tr(I_->press)) && (o->an != 7.));
    if (((o->an == 7.) && !tr(I_->jock)) && (I_->mag < .15)) {
      p->ws = 0.;
      return;
    }
    if (tr(p->tk)) {
      this->setv(p, o->x - p->x, o->z - p->z, top * .8);
      return;
    }
    if (tr(I_->jock) || ((tr(idle) && (auto_ == 1.)) && (od < 9.))) {
      this->contain(p, o, I_, top);
      return;
    }
    if (tr(I_->press) || ((tr(idle) && (auto_ == 2.)) && (od < 14.))) {
      Num s = this->dir[p->team];
      Num gx = -PL * s;
      Num d = ({
        Num _10 = hypot_(gx - o->x, o->z);
        tr(_10) ? _10 : 1.;
      });
      Num dd = hypot_(o->x - p->x, o->z - p->z);
      Num k = ((dd > 3.) ? 1.6 : 0.);
      this->setv(p, o->x + o->vx * .3 + (gx - o->x) / d * k + I_->x * .6 - p->x, o->z + o->vz * .3 - o->z / d * k + I_->z * .6 - p->z,
                 top * ((tr(I_->sprint) || (dd > 4.)) ? 1. : .9));
    } else if (I_->mag > .15) {
      this->setv(p, I_->x, I_->z, sp);
    } else if (p->dash > 0.) {
      this->setv(p, sin_(p->rot), cos_(p->rot), sp);
    } else {
      p->ws = 0.;
    }
    return;
  }
  {
    Num x = b->x - p->x;
    Num z = b->z - p->z;
    if (((I_->mag < .15) || (I_->x * x + I_->z * z > CFG->ball->pass->near->away * hypot_(x, z) * I_->mag)) && tr(this->stepIn(p))) { return; }
  }
  Ref<Ent> q = this->meet(p);
  Num dx = q->x - p->x;
  Num dz = q->z - p->z;
  Num d = ({
    Num _11 = hypot_(dx, dz);
    tr(_11) ? _11 : 1.;
  });
  Bool tgt = Bool(b->target == p);
  if (((b->lastTeam == p->team) && !tr(tgt)) && tr(b->target)) {
    if (I_->mag > .15) {
      this->setv(p, I_->x, I_->z, sp);
    } else {
      p->ws = 0.;
    }
    return;
  }
  if ((tr(this->thru()) && (b->thR == p)) && ((I_->mag < .15) || (I_->x * dx + I_->z * dz > 0.))) {
    p->mp = q;
    this->chaseThru(p, top);
    if (I_->mag > .15) { this->setv(p, p->wx * .85 + I_->x * .15, p->wz * .85 + I_->z * .15, p->ws); }
    return;
  }
  if (I_->mag < .15) {
    if (d > .2) {
      this->hunt(p, q, top);
    } else {
      p->ws = 0.;
    }
    return;
  }
  Ref<Near> N = CFG->ball->pass->near;
  Bool near = Bool((b->y < 1.1) && (hypot_(b->x - p->x, b->z - p->z) < N->user));
  Num dot = (I_->x * dx + I_->z * dz) / d / ({
              Num _12 = hypot_(I_->x, I_->z);
              tr(_12) ? _12 : 1.;
            });
  Num k =
      (tr(tgt) ? ((dot > -.5) ? .8 : .3)
               : ((dot > (tr(near) ? N->away : .3)) ? .7
                                                    : 0.)); /* الكرة الحرة القريبة: يذهب إليها ولو كانت العصا في جهة أخرى، إلا إن أبعده اللاعب عمداً */
  this->setv(p, dx / d * k + I_->x * (1. - k), dz / d * k + I_->z * (1. - k), ((k > .6) ? max_(sp, min_(top, d * 3. + 2.)) : sp));
  {
    Ref<Ent> b = this->ball;
    Ref<Chase> C = CFG->team->chase;
    Num ex = b->x - p->x;
    Num ez = b->z - p->z;
    Num e = ({
      Num _13 = hypot_(ex, ez);
      tr(_13) ? _13 : 1.;
    });
    if ((((k > .6) && (e < C->mine)) && (b->y < 1.)) && ((I_->x * ex + I_->z * ez) / e > (tr(near) ? N->away : .3))) { this->hunt(p, q, top); }
  }
}
void Match::strike(Ref<Ent> p, Num mv, Num ang, Fun<Num()> fn, Num dir, Num far, Str kd) {
  if (isU(dir))
    dir = ({
      Num _14 = ang;
      isU(_14) ? p->rot : _14;
    });
  if (isU(far)) far = 0.;
  if (isU(kd)) kd = sE;
  Num ft = ((this->state == s_play) ? this->footFor(p, dir) : p->foot);
  Str sty = (p->sty = (((mv == 0.) && tr(far)) ? this->passStyle(p, dir, far, ft) : sE));
  if (sty == s_out) {
    ft = p->foot;
    p->weak = Bool(false);
  }
  mv = ({
    Num _15 = Dict<Num>::make().put(s_heel, 3.).put(s_out, 4.).put(s_drive, 5.).put(s_dink, 2.)[sty];
    isU(_15) ? mv : _15;
  });
  if (this->state != s_play) {
    p->weak = Bool(false);
  } else if ((mv == 1.) || (mv == 2.)) {
    mv = this->finish(p, dir, mv);
    if ((mv == 11.) || (mv == 12.)) {
      ft = p->foot;
      p->weak = Bool(false);
    }
  }
  Bool back = Bool((sty == s_heel) || (mv == 13.));
  if ((this->state != s_play) || (p->an == 7.)) {
    p->side = ft;
    if ((this->state == s_set) && (this->sp->taker == p)) {
      this->runUp(mv, fn, dir);
    } else if (p->an == 7.) {
      this->release(p, (((mv == 2.) || (mv == 15.)) ? 9. : 7.), dir, fn);
    } else {
      fn();
    }
    return;
  }
  if (tr(p->wind)) { return; }          /* هدف خلفه أو بعيد عن جهته: يحتاج لحظة ليدير جسمه، ثم يضرب */
  Ref<Turn2> T = CFG->ball->pass->turn; /* التحضير: وقت يكفي لترجع الساق ثم تضرب */
  Num d = ({
            Arr<Num> _16({});
            _16.push(.19);
            _16.push(.26);
            _16.push(.24);
            _16.push(.1);
            _16.push(.14);
            _16.push(.2);
            _16.push(und<Num>());
            _16.push(und<Num>());
            _16.push(und<Num>());
            _16.push(und<Num>());
            _16.push(.14);
            _16.push(.22);
            _16.push(.2);
            _16.push(.1);
            _16.push(.2);
            _16.push(.18);
            _16;
          })[mv] *
              ((tr(shotMv(mv)) || !tr(p->i)) ? 1. : 1. - (p->pas - CFG->ball->pass->weight->mid) * CFG->ball->pass->weight->swing) +
          ((tr(p->i) && !tr(back)) ? clamp((fabs(angd(dir, p->rot)) - T->free) * T->wait, 0., T->max) : 0.); /* والماهر رجله أسرع */
  this->anim(p, 1., ft);
  p->mv = mv; /* نوع الضربة، للعرض وحده */
  p->kd = ({
    Num _17 = Dict<Num>::make().put(s_curve, 1.).put(s_low, 2.).put(s_power, 3.).put(s_through, 4.)[kd];
    tr(_17) ? _17 : this->passKind(p, mv, dir, far, kd);
  });
  if (tr(p->roll) && (this->ball->owner == p)) {
    d += clamp((hypot_(this->ball->x - p->x, this->ball->z - p->z) - T->near) * T->step, 0., T->stepMax) * ((mv == 2.) ? 1.5 : 1.);
  } /* الكرة أمامه بخطوة: يصل إليها ثم يضرب */
  Num come = 0.;
  {
    Ref<Control> G = CFG->player->control;
    Ref<Ent> b = this->ball;
    Num vx = b->vx - p->vx;
    Num vz = b->vz - p->vz;
    Num v = hypot_(vx, vz);
    if (((tr(p->i) && (b->owner == p)) && (v > G->wait->v)) && ((b->x - p->x) * vx + (b->z - p->z) * vz < -G->wait->in * v)) { come = 1.; }
    if ((tr(come) && (mv == 0.)) && !tr(p->kd)) { p->kd = 5.; }
    if (tr(come)) { d = min_(d, (tr(shotMv(mv)) ? G->wait->shot : G->wait->pass)); }
  } /* الكرة قادمة بسرعتها: لمسة واحدة، تذهب القدم إليها مباشرة */
  p->at = HIT[mv] - d;
  p->wind = ({
    auto _o18 = mk<Wind>();
    _o18->t = d;
    _o18->fn = fn;
    _o18->w = 0.;
    _o18->c = 0.;
    _o18->come = come;
    _o18;
  });
  if (tr(shotMv(mv))) { this->lunge(p, dir); }
  if ((!tr(back) && (sty != s_out)) && (!isU(ang) || (fabs(angd(dir, p->rot)) > T->free))) {
    p->face = dir;
    p->faceT = d + .2;
  }
}
/* أي تمريرة طويلة؟ للعرض: عرضية من الطرف، تغيير الجهة إلى البعيد، منخفضة سريعة*/
Num Match::passKind(Ref<Ent> p, Num mv, Num dir, Num far, Str kd) {
  if ((this->state != s_play) || !tr(p->i)) { return 0.; }
  Num s = this->dir[p->team];
  Ref<Cross> X = CFG->ball->cross;
  Num G = cos_(angd(dir, atan2_(0., -p->z)));
  if (mv == 5.) { return ((far > CFG->ball->pass->style->low) ? 8. : 0.); }
  if ((mv != 2.) || ((kd != s_lob) && (kd != s_cross))) { return 0.; }
  return (((kd == s_cross) || (((fabs(p->z) > X->wide) && (p->x * s > X->deep)) && (G > .3))) ? 7. : ((far > CFG->ball->pass->style->far) ? 6. : 0.));
}
void Match::windUp(Ref<Ent> p, Num h) {
  Ref<Wind> w = p->wind;
  if ((this->ball->owner != p) || (p->stun > 0.)) {
    p->wind = und<Ref<Wind>>();
    return;
  }
  if ((w->t -= h) <= 0.) {
    p->wind = und<Ref<Wind>>();
    p->wound = Bool(true);
    w->fn();
    p->wound = Bool(false);
    p->sty = sE;
    if ((p->an == 1.) && (p->mv == 14.)) { p->stun = CFG->ball->shot->style[s_fall]->stun; }
  }
}
/* بأي شكل يضرب؟ mv 1 تسديدة، 2 مرفوعة. المرمى خلفه: كعب. مختل التوازن: يسددها وهو يسقط. خصم فوقه أمام المرمى: برأس القدم. والكرة على قدمه الضعيفة:
 * بخارج القوية أو رابونا*/
Num Match::finish(Ref<Ent> p, Num dir, Num mv) {
  Dict<Ref<Style2>> S = CFG->ball->shot->style;
  Num rel = fabs(angd(dir, p->rot));
  Num s = this->dir[p->team];
  Num dg = hypot_(PL * s - p->x, p->z);
  Num nd = this->pressure(p);
  Num r = rand_();
  Bool shot = Bool(mv == 1.);
  if (!tr(p->i)) { return mv; }
  if ((tr(shot) && (rel > S[s_heel]->turn)) && (dg < S[s_heel]->far)) { return 13.; }
  if ((tr(shot) && (this->offBal(p, und<Str>()) > S[s_fall]->bal)) && (r < S[s_fall]->try_)) { return 14.; }
  if (((tr(shot) && (nd < S[s_toe]->near)) && (dg < S[s_toe]->far)) && (r < S[s_toe]->try_)) { return 10.; }
  if (!tr(p->weak) || (rel > .8)) { return mv; }
  if (((tr(shot) && (p->sho > S[s_out]->sho)) && (dg > 7.)) && (r < S[s_out]->try_)) { return 11.; }
  return ((((((p->dri > S[s_rabona]->dri) && (p->wf < S[s_rabona]->wf)) && (p->sp < S[s_rabona]->sp)) && (nd > S[s_rabona]->room)) &&
           (rand_() < S[s_rabona]->try_))
              ? 12.
              : mv);
}
/* القدم المناسبة: القوية عادةً. وإن كانت الكرة ستذهب بعيداً عن اتجاه جسمه ضربها بالقدم التي تفتح تلك الجهة، وإن أغلق خصم جهة القوية أبعد الكرة عنه*/
Num Match::footFor(Ref<Ent> p, Num dir) {
  Ref<Foot> F = TUNE->foot;
  Num rel = angd(dir, p->rot);
  Num f = p->foot;
  if ((fabs(rel) > F->turn) && (fabs(rel) < 2.2)) {
    f = ((rel < 0.) ? -1. : 1.);
  } else {
    auto _19 = this->near(p->x, p->z, this->act(1. - p->team), und<Ref<Ent>>());
    Ref<Ent> o = _19->_0;
    Num d = _19->_1;
    if (tr(o) && (d < F->near)) {
      Num a = angd(atan2_(o->x - p->x, o->z - p->z), p->rot);
      if (((fabs(a) > .5) && (fabs(a) < 2.4)) && (((a < 0.) ? 1. : -1.) == f)) { f = -f; }
    }
  }
  p->weak = Bool(f != p->foot);
  return f;
}
void init_PlayerController() {}
}  // namespace g
