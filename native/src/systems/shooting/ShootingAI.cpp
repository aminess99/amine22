/* مولّد من ai/ShootingAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* التسديد والرأس*/
/* mod: '' عادية، power قوية، curve مقوسة، chip ساقطة. aim: نقطة z على خط المرمى (يدوي)*/
void Match::shoot(Ref<Ent> p, Num pow, Num az, Str kind, Str mod, Num aim) {
  if (isU(mod)) mod = sE;
  Num s = this->dir[p->team];
  Ref<Ent> b = this->ball;
  Num gx = PL * s;
  Num d = hypot_(gx - b->x, b->z);
  Ref<Ent> gk = this->gkOf(1. - p->team);
  Bool human = this->hum(p->team);
  Num hp = this->U[p->team]->help;
  Ref<First> fst = ((((((((kind != s_head) && (mod != s_volley)) && (mod != s_half)) && (this->state == s_play)) && (this->po->by == p)) &&
                      (this->po->how == s_receive)) &&
                     (this->po->at < .3))
                        ? CFG->ball->shot->first
                        : und<Ref<First>>());
  Ref<Shots> M = ((mod == s_volley) ? CFG->ball->shot->volley : ((mod == s_half) ? CFG->ball->shot->half : ({
    Ref<Shots> _1 = TUNE->shots[mod];
    tr(_1) ? _1 : und<Ref<Shots>>();
  })));
  if (((tr(human) && (hp == 0.)) && (kind != s_head)) && !tr(M)) { pow = min_(pow, .86); }
  Num z = (!isU(aim) ? aim
                     : ((!isU(az) && (fabs(az) > .2)) ? ((tr(human) && (hp == 0.)) ? sign_(az) * 2.95 : az * 3.35)
                                                      : ((gk->z > b->z * .1) ? -1. : 1.) * 2.7));
  Num y = ((mod == s_low)
               ? .12 + pow * .22
               : ((mod == s_power)
                      ? .3 + pow * 1.35
                      : .25 + pow_(pow, 1.5) *
                                  2.05)); /* الجسم المائل عن الهدف والجري والتعب والضغط والقوة الزائدة: كلها تقلل الدقة، والأول يقلل السرعة أيضاً */
  Ref<Style2> F = (((tr(p->wound) && (p->an == 1.)) && (kind != s_head)) ? CFG->ball->shot->style[SHOTK[p->mv]] : und<Ref<Style2>>());
  Num off0 = (((kind == s_head) || (this->state == s_set)) ? 0. : fabs(angd(atan2_(gx - b->x, z - b->z), p->rot)) / M_PI);
  Num off = (((p->mv == 13.) && tr(F)) ? 1. - off0 : off0);
  Num run = ((kind == s_head) ? 0. : p->sp / 9.);
  Num e = (.65 + d * .085) * (1.5 - p->sho) * ((this->pressure(p) < 1.4) ? 1.45 + (.78 - p->com) * .9 : 1.) *
          (.82 + 2.6 * pow_(max_(0., pow - .45), 1.7)) * ((tr(p->weak) && (kind != s_head)) ? 1. + (TUNE->foot->err - 1.) * (1.7 - p->wf) / .9 : 1.) *
          CFG->ball->shot->err *
          (1. + off * (((p->side < 0.) == (angd(atan2_(gx - b->x, z - b->z), p->rot) < 0.)) ? 1.25 : 1.6) + run * .22 + (1. - p->stam) * .35 +
           ((kind == s_head) ? 0. : CFG->player->puff->shot * this->gasp(p))) *
          (tr(human) ? AST(hp)->shotErr : ((this->human < 0.) ? .95 : this->D->err)) * (tr(M) ? M->err : 1.) * (tr(fst) ? fst->err : 1.) *
          (tr(F) ? F->err : 1.) * (1. + this->offBal(p, kind));
  Ref<Shot> Q = CFG->ball->shot;
  Num v = ((kind == s_head) ? Q->head + Q->headPower * pow : (Q->base + Q->power * pow) * (.86 + .16 * p->sho)) * (1. - off * .42) *
          (tr(M) ? M->v : 1.) * (tr(fst) ? fst->v : 1.) * (tr(F) ? F->v : 1.) *
          ((tr(p->weak) && (kind != s_head)) ? 1. - (1. - TUNE->foot->v) * (1.7 - p->wf) / .9
                                             : 1.); /* قوة متوسطة: لف جانبي حول الحارس. قوة عالية: دوران أمامي يهبط بالكرة، أو كرة بلا دوران */
  Bool placed = Bool((kind != s_head) && ((mod == s_curve) || ((!tr(mod) && (pow < .72)) && (d > 9.))));
  Bool hard = Bool((kind != s_head) && ((mod == s_power) || (!tr(mod) && (pow > .72))));
  Bool knuck = Bool((tr(hard) && (d > 19.)) && (rand_() < .3)); /* خارج القدم: الكرة تلف إلى الجهة الأخرى */
  Num side = ((kind == s_head) ? 0.
                               : ((tr(F) && tr(F->side)) ? -p->side * F->side
                                                         : -clamp(-z / 3.4 + b->z / 16., -1., 1.) * s *
                                                               ((mod == s_curve) ? M->side : (tr(placed) ? 66. : 18.)) * (tr(knuck) ? 0. : 1.)));
  Num top = ((kind == s_head) ? 0. : ((mod == s_low) ? 24. : (tr(hard) ? (tr(knuck) ? 0. : 26.) : ((y < .5) ? 20. : -6.))));
  y = max_(.12, y + ((pow > .92) ? rnd(0., 1.2) : 0.));
  auto _2 = ((mod == s_chip) ? loftBall(b, gx, 1.15, z, clamp(d / 12., .95, 1.9), -14., und<Num>()) : aimBall(b, gx, y, z, v, top, side));
  Num vx = _2[0];
  Num vy = _2[1];
  Num vz = _2[2]; /* نقطة ملامسة القدم للكرة: hx يميناً ويساراً، hy فوق مركزها أو تحته. البعد عن المركز يغيّر الاتجاه والارتفاع واللف معاً، ويضيّع جزءاً من
                     القوة */
  Ref<Contact2> C = Q->contact;
  Num hx = gauss();
  Num hy = gauss();
  Num ea = hx * e / d;
  Num eu = -hy * e * .55 / d;
  Num c = cos_(ea);
  Num n = sin_(ea);
  Num loss = ((kind == s_head) ? 1. : 1. - C->loss * min_(1.5, hx * hx + hy * hy) * min_(1.4, e));
  {
    auto _3 = (vx * c - vz * n) * loss;
    auto _4 = (vx * n + vz * c) * loss;
    vx = _3;
    vz = _4;
  }
  vy = max_(.25, vy + eu * v);
  p->hit = ({
    auto _o5 = mk<Hit>();
    _o5->x = hx;
    _o5->y = hy;
    _o5->first = Bool(!!tr(fst));
    _o5;
  });
  this->lastShooter = p;
  this->stats[p->team]->shots++;
  this->kick(p, vx, vy, vz, ({
               Str _6 = kind;
               tr(_6) ? _6 : s_shot;
             }),
             und<Ref<Ent>>(), top + (((kind == s_head) || tr(knuck)) ? 0. : hy * C->top),
             side - (((kind == s_head) || tr(knuck)) ? 0. : hx * C->side));
  if (tr(knuck)) {
    b->knuck = rnd(.1, 6.2);
    b->knuck2 = rnd(3., 6.);
  }
  b->isShot = b->kick;
  b->mod = mod;
  this->path = this->predict();
  Ref<Ent> on = this->path.find([&](Ref<Ent> q) -> Bool { return Bool(q->x * s >= PL); });
  b->shotOn = Bool((!!tr(on) && (fabs(on->z) < GW)) && (on->y < GH));
  if (tr(b->shotOn)) { this->stats[p->team]->on++; }
  this->shotBy = ({
    auto _o7 = mk<ShotBy>();
    _o7->p = p;
    _o7->on = b->shotOn;
    _o7->t = this->t;
    _o7;
  });
  this->sight(gk, p);
  if ((this->state == s_play) && (kind != s_head)) { this->brave(p, z); }
}
/* كم هو غير متوازن لحظة التسديد؟ دوران حاد للتو، أو دفعة خصم، أو كرة بعيدة عن قدمه. صفة التوازن تخفف ذلك*/
Num Match::offBal(Ref<Ent> p, Str kind) {
  if ((kind == s_head) || (this->state != s_play)) { return 0.; }
  Ref<Bal> B = CFG->ball->shot->bal;
  Num j = max_(0., 1. - (this->t - ({
                           Num _8 = p->jolt;
                           isU(_8) ? -9. : _8;
                         })) /
                            B->time);
  return (min_(1.6, ({
                 Num _9 = p->sway;
                 tr(_9) ? _9 : 0.;
               })) *
              B->sway +
          j * B->jolt + clamp(this->po->gap - .75, 0., .6) * B->gap) *
         (1.75 - p->bal);
}
/* احتمال الهدف من هنا الآن: زاوية المرمى المفتوحة، والمسافة، ومن يقف في الطريق، ومكان الحارس، والضغط، والقدم، والمهارة*/
Num Match::xg(Ref<Ent> p) {
  Num s = this->dir[p->team];
  Num dx = PL - p->x * s;
  Num z = p->z;
  Num d = hypot_(dx, z);
  Arr<Ref<Ent>> foes = this->act(1. - p->team);
  Ref<Ent> gk = this->gkOf(1. - p->team);
  if ((d > 36.) || (dx < .3)) { return 0.; }
  Num th = atan2_(2. * GW * dx, dx * dx + z * z - GW * GW);
  Num q = .62 * pow_(((th < 0.) ? th + M_PI : th), 2.1);
  Num wall = 1.;
  {
    auto _10 = foes;
    for (size_t _11 = 0; _11 < _10.n(); _11++) {
      Ref<Ent> o = _10.v()[_11];
      if (!tr(o->i)) { continue; }
      Num u = (o->x * s - p->x * s) / dx;
      if ((u < .04) || (u > .97)) { continue; }
      Num e = fabs(o->z - z * (1. - u));
      Num w = GW * u + .55;
      if (e < w) { wall *= 1. - .5 * (1. - e / w * .5) * ((u < .5) ? 1. : .7); }
    }
  }
  Num nd = this->near(p->x, p->z, foes, und<Ref<Ent>>())->_1;
  Num rel = fabs(angd(atan2_(PL * s - p->x, -z), p->rot));
  if (tr(gk) && !tr(gk->off)) {
    Num u = (gk->x * s - p->x * s) / dx;
    Num e = fabs(gk->z - z * (1. - clamp(u, 0., 1.)));
    if ((u < 0.) || (e > GW + 1.)) {
      q *= 2.1;
    } else if ((dx * (1. - u) > 6.) && (d > 13.)) {
      q *= 1.35;
    }
  }
  return clamp(q * wall * ((nd < 1.4) ? .72 : ((nd < 2.4) ? .9 : 1.)) * (.45 + .7 * p->sho) * ((rel > 1.3) ? .55 : ((rel > .7) ? .82 : 1.)), 0., .85);
}
/* كيف يسدد؟ ساقطة إن تقدم الحارس، ومقوسة للزاوية البعيدة، وأرضية في الزحام القريب، وقوية من بعيد. ثم يختار الزاوية الأبعد عن الحارس والأقل إغلاقاً*/
Ref<ShotPlan> Match::shotPlan(Ref<Ent> p) {
  Num s = this->dir[p->team];
  Ref<Ent> gk = this->gkOf(1. - p->team);
  Arr<Ref<Ent>> foes = this->act(1. - p->team);
  Num d = hypot_(PL * s - p->x, p->z);
  Num out = PL - gk->x * s;
  Num nd = this->near(p->x, p->z, foes, und<Ref<Ent>>())->_1;
  Num z = 0.;
  Num bv = -9.;
  {
    auto _12 = Arr<Num>({-3., -2.2, 2.2, 3.});
    for (size_t _13 = 0; _13 < _12.n(); _13++) {
      Num q = _12.v()[_13];
      Num v = fabs(q - (gk->z + (q - gk->z) * .1)) * .5 +
              clamp(this->lane(p->x, p->z, PL * s, q, this->field(1. - p->team), und<Num>()), -1., 1.4) * 1.1 + rnd(0., .9 * (1.7 - p->com)) -
              ((fabs(q) > 2.5) ? .25 : 0.);
      if (v > bv) {
        bv = v;
        z = q;
      }
    }
  }
  Bool far = Bool(sign_(z) != sign_(({
                    Num _14 = p->z;
                    tr(_14) ? _14 : z;
                  })));
  Str mod = (((((out > 5.5) && (d > 11.)) && (d < 30.)) && (nd > 1.6))
                 ? s_chip
                 : ((d > 21.) ? (((p->sho > .8) && (rand_() < .55)) ? s_power : s_curve)
                              : ((d < 13.) ? (((nd < 2.) || (rand_() < .45)) ? s_low : sE)
                                           : ((tr(far) && (rand_() < .55)) ? s_curve : ((rand_() < .3) ? s_low : sE)))));
  return ({
    auto _o15 = mk<ShotPlan>();
    _o15->mod = mod;
    _o15->az = z / 3.35;
    _o15->pow = clamp(((mod == s_chip) ? .4 : ((mod == s_low) ? .42 : .38)) + d * .012 + rnd(-.09, .12) * (1.6 - p->com), .28, .9);
    _o15;
  });
}
void Match::header(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  Num s = this->dir[p->team];
  Num dg = hypot_(PL * s - p->x, p->z);
  if (((({
          auto _16 = this->U[p->team]->buf;
          isU(_16) ? und<Str>() : _16->a;
        }) == s_clear) &&
       (p == this->U[p->team]->ctl)) &&
      tr(this->hum(p->team))) {
    this->U[p->team]->buf = und<Ref<Buf>>();
    if (p->an != 4.) {
      this->anim(p, 4., und<Num>());
      p->at = .22;
    }
    Ref<Inp> I_ = this->U[p->team]->inp;
    this->clear(p, ((I_->mag > .25) ? I_->x : s), ((I_->mag > .25) ? I_->z : rnd(-.7, .7)), Bool(true));
    return;
  }
  if ((tr(b->flags) && tr(b->flags.has(p->id))) && (b->lastTeam == p->team)) {
    this->gain(p, und<Str>(), und<Str>());
    return;
  }
  p->tried = b->kick;
  if ((p->an != 4.) || (p->at > .5)) {
    this->anim(p, 4., und<Num>());
    p->at = .22;
  }
  Ref<Mine> u = this->U[p->team];
  Bool human = Bool(tr(this->hum(p->team)) && (p == u->ctl));
  Ref<Buf> q = u->buf;
  Ref<Inp> I_ = u->inp;
  if (tr(human)) { u->buf = und<Ref<Buf>>(); }
  if (tr(b->passBy) && (b->passBy->team == p->team)) {
    this->stats[p->team]->ok++;
    p->assist = b->passBy;
  }
  if ((dg < 17.) && ((!tr(human) || !tr(q)) || (q->a == s_shoot))) {
    this->shoot(p, ((tr(human) && tr(q)) ? clamp(q->pow, .3, .8) : rnd(.3, .7)), ((tr(human) && (I_->mag > .25)) ? I_->z : rnd(-.9, .9)), s_head,
                und<Str>(), und<Num>());
    return;
  } /* لا أحد قريب ولا أمر منتظر: يهدّئها برأسه لنفسه */
  if ((((!tr(q) && (b->isShot != b->kick)) && (p->x * s > -30.)) && (this->pressure(p) > 3.)) && (hypot_(b->vx, b->vz) < 17.)) {
    this->gain(p, ((tr(b->passBy) && (b->passBy->team == p->team)) ? s_receive : s_loose), s_head);
    return;
  }
  Num ax = s;
  Num az = rnd(-.8, .8);
  if (tr(human) && (I_->mag > .25)) {
    ax = I_->x;
    az = I_->z;
  }
  Ref<Ent> m = this->pickTarget(p, ax, az, 11., und<Bool>(), und<Num>());
  Num d = (tr(m) ? hypot_(m->x - b->x, m->z - b->z) : 13.);
  Num l = hypot_(ax, az);
  Num t = clamp(d / 12., .5, 1.3);
  if (tr(m)) {
    ax = (m->x - b->x) / d;
    az = (m->z - b->z) / d;
  } else {
    ax /= l;
    az /= l;
  }
  this->kick(p, ax * d / t, (GRAV * t * t / 2. - b->y + .2) / t, az * d / t, s_head, m, und<Num>(), und<Num>());
}
void init_ShootingAI() {}
}  // namespace g
