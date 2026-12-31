/* مولّد من physics/PlayerCollision.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* حركة الأجسام وتصادمها*/
/* حارس مستلقٍ على العشب: جسمه طويل، لا نقطة. من يصل إليه يلتف حوله ولا يدوس عليه*/
void Match::aroundKeeper(Ref<Ent> k, Num h) { /* الحارس والكرة في يديه: الخصم يتراجع عنه ولا يلتصق به */
  if (((!tr(k->off) && (k->an == 7.)) && (this->ball->owner == k)) && (k->holdT > .2)) {
    Num W = CFG->player->contact->keeper;
    {
      auto _1 = this->pl;
      for (size_t _2 = 0; _2 < _1.n(); _2++) {
        Ref<Ent> q = _1.v()[_2];
        if ((((q->team == k->team) || tr(q->off)) || (q->an == 9.)) || (q->an == 2.)) { continue; }
        Num dx = q->x - k->x;
        Num dz = q->z - k->z;
        Num d = ({
          Num _3 = hypot_(dx, dz);
          tr(_3) ? _3 : .01;
        });
        if (d >= W) { continue; }
        Num nx = dx / d;
        Num nz = dz / d;
        Num out = min_(W - d, 2.4 * h);
        Num vn = q->vx * nx + q->vz * nz;
        q->x += nx * out;
        q->z += nz * out;
        if (vn < 0.) {
          q->vx -= nx * vn;
          q->vz -= nz * vn;
        }
      }
    }
  }
}
/* تصادم الأجسام: دفع متبادل حسب الكتلة، والالتحام القوي يُفقد التوازن*/
void Match::bodies(Num h) {
  Ref<Ent> b = this->ball;
  Arr<Ref<Ent>> L = this->pl;
  this->aroundKeeper(L[0], h);
  this->aroundKeeper(L[11], h);
  this->tumble(h);
  for (Num i = 0.; i < 22.; i++) {
    Ref<Ent> p = L[i];
    if (tr(p->off)) { continue; }
    for (Num j = i + 1.; j < 22.; j++) {
      Ref<Ent> q = L[j];
      if (tr(q->off)) { continue; }
      Num dx = q->x - p->x;
      Num dz = q->z - p->z;
      if ((((dx > 2.4) || (dx < -2.4)) || (dz > 2.4)) || (dz < -2.4)) { continue; }
      Num d = ({
        Num _4 = hypot_(dx, dz);
        tr(_4) ? _4 : .01;
      });
      if ((d < CFG->duel->battle->reach) && (p->team != q->team)) { this->battle(p, q, dx / d, dz / d, d, h); }
      if (d > CFG->player->contact->gap) {
        Num lg = CFG->player->contact->gap + max_(this->legRoom(p, dx, dz, d), this->legRoom(q, -dx, -dz, d));
        if (d < lg) {
          Num w = min_(lg - d, CFG->player->contact->legV * h) / d;
          Num wp = (tr(p->an) ? .25 : .75);
          p->x -= dx * w * wp;
          p->z -= dz * w * wp;
          q->x += dx * w * (1. - wp);
          q->z += dz * w * (1. - wp);
        }
        if (d < 2.4) { this->avoid(p, q, dx, dz, h); }
        continue;
      }
      Num nx = dx / d;
      Num nz = dz / d;
      Bool dn = Bool((((p->an == 9.) || (q->an == 9.)) || (p->an == 2.)) || (q->an == 2.));
      Bool hp = Bool(p->an == 7.);
      Bool hq = Bool(q->an == 7.);
      Num pm = (tr(hp) ? 900. : p->mass);
      Num qm = (tr(hq) ? 900. : q->mass);
      Num M = pm + qm;
      Num k = (CFG->player->contact->gap - d) * (tr(dn) ? .25 : .55);
      p->x -= nx * k * qm / M;
      p->z -= nz * k * qm / M;
      q->x += nx * k * pm / M;
      q->z += nz * k * pm / M;
      if (tr(dn)) { continue; } /* الحارس والكرة في يديه لا يُدفع */
      Num vn = (q->vx - p->vx) * nx + (q->vz - p->vz) * nz;
      if (vn >= 0.) { continue; }
      Num J = -vn * CFG->player->contact->push * pm * qm / M; /* الدفعة تتوزع على بضع خطوات: الجسم ليّن، ولا يقف فجأة */
      p->vx -= nx * J / pm;
      p->vz -= nz * J / pm;
      q->vx += nx * J / qm;
      q->vz += nz * J / qm;
      if ((vn > -3.4) || (p->team == q->team)) { continue; }
      if (vn < -4.6) {
        this->on(s_bump, ({
                   auto _5 = mk<Ev>();
                   _5->e_bump = -vn;
                   _5;
                 }));
      }
      {
        auto _6 = Arr<Tup<Ref<Ent>, Ref<Ent>, Num>>({({
                                                       auto _8 = mk<TupO<Ref<Ent>, Ref<Ent>, Num>>();
                                                       _8->_0 = p;
                                                       _8->_1 = q;
                                                       _8->_2 = 1.;
                                                       _8;
                                                     }),
                                                     ({
                                                       auto _9 = mk<TupO<Ref<Ent>, Ref<Ent>, Num>>();
                                                       _9->_0 = q;
                                                       _9->_1 = p;
                                                       _9->_2 = -1.;
                                                       _9;
                                                     })});
        for (size_t _7 = 0; _7 < _6.n(); _7++) {
          auto _10 = _6.v()[_7];
          Ref<Ent> a = _10->_0;
          Ref<Ent> o = _10->_1;
          Num sg = _10->_2;
          if (((tr(a->an) || (a->stun > 0.)) || !tr(a->i)) || tr(o->tk)) { continue; } /* من يتدخل على الكرة يُحكم على تدخله وحده، لا على دفعته */
          Num hit = -vn * o->mass / a->mass * (1. + (o->str - a->str) * CFG->duel->shoulder->str + (o->bal - a->bal) * .4) *
                    ((b->owner == a) ? .85 : 1.) * ((a->shield > 0.) ? .8 : 1.) * rnd(.7, 1.2);
          if (hit > 2.5) { a->jolt = this->t; }
          if (hit < CFG->duel->shoulder->min) {
            continue;
          } /* دفعة عادية: يهتز. أقوى من توازنه: يتعثر ويحاول اللحاق بنفسه. أقوى بكثير: يسقط بلا خطأ */
          Ref<Stumble> U = CFG->duel->stumble;
          Num side = ({
            Num _11 = sign_(cos_(a->rot) * nx * sg - sin_(a->rot) * nz * sg);
            tr(_11) ? _11 : 1.;
          });
          Num firm = hit - (a->bal - .75) * U->bal + (1. - a->stam) * .8;
          Bool down = Bool((firm > U->fall) && (a->sp > 1.5));
          if (tr(down)) {
            this->drop(a, o);
            this->downed(a, 1.);
            this->knock(a, CFG->rules->injury->fall);
            this->on(s_stumble, ({
                       auto _o13 = mk<Ev>();
                       _o13->p = a;
                       _o13->down = down;
                       _o13;
                     }));
          } else {
            this->anim(a, 14., side);
            a->stun = .3;
            if ((firm > U->min) && (a->sp > 2.)) {
              a->mv = 5.;
              a->stun = U->stun;
              this->on(s_stumble, ({
                         auto _o15 = mk<Ev>();
                         _o15->p = a;
                         _o15->down = down;
                         _o15;
                       }));
            }
          }
          if (b->owner == a) {
            Bool back = Bool(cos_(angd(atan2_(nx * sg, nz * sg), a->rot)) < -.55);
            if (((tr(back) && (hit > 5.4)) && (this->state == s_play)) && (rand_() < CFG->duel->shoulder->foul * (.4 + o->agg * .8))) {
              this->foul(o, a);
              return;
            }
            if (rand_() < CFG->duel->shoulder->lose + (.75 - a->bal)) {
              this->free();
              b->kind = s_loose;
              b->passBy = und<Ref<Ent>>();
              b->flags = und<SetK<Num>>();
              b->kick++;
              b->target = und<Ref<Ent>>();
              b->vx = a->vx * .8 + rnd(-2., 2.);
              b->vz = a->vz * .8 + rnd(-2., 2.);
              a->cd = .35;
              this->path = this->predict();
              this->pathAge = 0.;
              this->tick = 0.;
            }
          }
        }
      }
    }
  }
}
/* كتف بكتف: اثنان يجريان جنباً إلى جنب على الكرة. الأقوى والأثبت يزيح الآخر قليلاً قليلاً ويبطئه، ويهز توازنه*/
Num Match::brawn(Ref<Ent> a) {
  Ref<Battle> W = CFG->duel->battle;
  return a->str * W->str + a->bal * W->bal + (a->mass - 75.) * W->mass + a->stam * W->stam;
}
void Match::battle(Ref<Ent> p, Ref<Ent> q, Num nx, Num nz, Num d, Num h) {
  Ref<Battle> W = CFG->duel->battle;
  Ref<Ent> b = this->ball;
  Ref<Ent> o = b->owner;
  Arr<Arr<Ref<Ent>>> F = this->chase;
  auto hot = [&](Ref<Ent> a) -> Bool { return Bool((a == o) || (tr(F) && (F[a->team][0] == a))); };
  if (((((this->state != s_play) || !tr(p->i)) || !tr(q->i)) || !tr(hot(p))) || !tr(hot(q))) { return; }
  if ((((((((tr(p->an) && (p->an != 12.)) || (tr(q->an) && (q->an != 12.))) || (p->stun > 0.)) || (q->stun > 0.)) || tr(p->tk)) || tr(q->tk)) ||
       (p->sp < W->from)) ||
      (q->sp < W->from)) {
    return;
  }
  Num al = (p->vx * q->vx + p->vz * q->vz) / (p->sp * q->sp);
  Num side = fabs(nx * p->vz - nz * p->vx) / p->sp;
  if (((al > .7) && (side < .75)) && ((p == o) || (q == o))) { this->grab(((p == o) ? q : p), o, h); }
  if (((al < .5) || (side < .45)) || (hypot_(b->x - p->x, b->z - p->z) > W->ball)) { return; }
  auto pow = [&](Ref<Ent> a) -> Num { return this->brawn(a) + ((a->shield > 0.) ? .1 : 0.) + ((a == o) ? W->owner : 0.); };
  Num e = clamp(pow(p) - pow(q), -.6, .6);
  Num k = min_(1., (W->reach - d) / .25) * side;
  Num f = W->push * k * h; /* e موجب: p أقوى */
  Num vp = f * (.35 - e);
  Num vq = f * (.35 + e);
  p->vx -= nx * vp;
  p->vz -= nz * vp;
  q->vx += nx * vq;
  q->vz += nz * vq;
  Ref<Ent> lo = ((e > 0.) ? q : p);
  Num sl = 1. - min_(.5, fabs(e)) * W->slow * k * h;
  lo->vx *= sl;
  lo->vz *= sl;
  {
    auto _16 = Arr<Tup<Ref<Ent>, Num>>({({
                                          auto _18 = mk<TupO<Ref<Ent>, Num>>();
                                          _18->_0 = p;
                                          _18->_1 = 1.;
                                          _18;
                                        }),
                                        ({
                                          auto _19 = mk<TupO<Ref<Ent>, Num>>();
                                          _19->_0 = q;
                                          _19->_1 = -1.;
                                          _19;
                                        })});
    for (size_t _17 = 0; _17 < _16.n(); _17++) {
      auto _20 = _16.v()[_17];
      Ref<Ent> a = _20->_0;
      Num g = _20->_1;
      Num L = ({
        Num _21 = sign_(cos_(a->rot) * nx * g - sin_(a->rot) * nz * g);
        tr(_21) ? _21 : 1.;
      });
      a->lean = clamp(({
                        Num _22 = a->lean;
                        tr(_22) ? _22 : 0.;
                      }) + L * h * 7.,
                      -1., 1.);
      a->leanT = this->t;
    }
  }
  if (((fabs(e) > .12) && (lo == o)) && (rand_() < h * W->jolt * fabs(e))) { lo->jolt = this->t; }
}
/* يلاحقه من الخلف وهو يجري بالكرة: يمد يده ويشد قميصه لحظة، فيبطئ قليلاً. وقد يراه الحكم*/
void Match::grab(Ref<Ent> c, Ref<Ent> a, Num h) {
  Ref<Pull> P = CFG->duel->pull;
  Num f = ((c->x - a->x) * a->vx + (c->z - a->z) * a->vz) / a->sp;
  if ((f > -.25) || (a->sp < P->from)) { return; }
  if (!(c->pull > this->t)) {
    if ((({
           Num _23 = c->pullN;
           tr(_23) ? _23 : 0.;
         }) > this->t) ||
        (rand_() > h * P->rate * (.4 + c->agg))) {
      return;
    }
    c->pull = this->t + P->t;
    c->pullN = this->t + P->rest;
    c->pullF = ((rand_() < P->foul * (.4 + c->agg)) ? this->t + P->t * .7 : 0.);
    if (tr(this->plP)) { this->plP->gd = 0.; }
    this->plP = c;
    c->gd = ((cos_(c->rot) * (a->x - c->x) - sin_(c->rot) * (a->z - c->z) > 0.) ? 1. : -1.);
  }
  Num k = 1. - P->hold * h;
  a->vx *= k;
  a->vz *= k;
  if (tr(c->pullF) && (this->t > c->pullF)) {
    c->pullF = 0.;
    this->foul(c, a);
  }
}
/* يتفادى الاصطدام قبل وقوعه: ينحرف كل منهما قليلاً إلى جهته. لا يعمل بين المتنافسين على الكرة، ولا على لاعبك أنت*/
void Match::avoid(Ref<Ent> p, Ref<Ent> q, Num dx, Num dz, Num h) {
  Ref<Contact> C = CFG->player->contact;
  Num vx = q->vx - p->vx;
  Num vz = q->vz - p->vz;
  Num vv = vx * vx + vz * vz;
  if (vv < 2.2) { return; }
  Num t = -(dx * vx + dz * vz) / vv;
  if ((t <= 0.) || (t > C->ahead)) { return; }
  Num mx = dx + vx * t;
  Num mz = dz + vz * t;
  Num miss = hypot_(mx, mz);
  if (miss > C->room) { return; }
  Ref<Ent> b = this->ball;
  Ref<Ent> o = b->owner;
  Arr<Arr<Ref<Ent>>> F = this->chase;
  auto first = [&](Ref<Ent> a) -> Bool { return Bool((a == o) || (tr(F) && ((F[0][0] == a) || (F[1][0] == a)))); };
  if (((p->team != q->team) && tr(first(p))) && tr(first(q))) { return; }
  if (miss < .06) {
    Num v = sqrt(vv);
    mx = -vz / v;
    mz = vx / v;
  } else {
    mx /= miss;
    mz /= miss;
  }
  Num k = C->steer * (1. - miss / C->room * .6) * (1. - t / C->ahead * .5) * h;
  {
    auto _24 = Arr<Tup<Ref<Ent>, Ref<Ent>, Num>>({({
                                                    auto _26 = mk<TupO<Ref<Ent>, Ref<Ent>, Num>>();
                                                    _26->_0 = p;
                                                    _26->_1 = q;
                                                    _26->_2 = -1.;
                                                    _26;
                                                  }),
                                                  ({
                                                    auto _27 = mk<TupO<Ref<Ent>, Ref<Ent>, Num>>();
                                                    _27->_0 = q;
                                                    _27->_1 = p;
                                                    _27->_2 = 1.;
                                                    _27;
                                                  })});
    for (size_t _25 = 0; _25 < _24.n(); _25++) {
      auto _28 = _24.v()[_25];
      Ref<Ent> a = _28->_0;
      Ref<Ent> c = _28->_1;
      Num g = _28->_2;
      if ((((((tr(a->an) || (a->stun > 0.)) || tr(a->tk)) || !tr(a->i)) || (a == o)) || ((a == this->U[a->team]->ctl) && tr(this->hum(a->team)))) ||
          (a->sp < 1.)) {
        continue;
      }
      Num w = ((tr(first(a)) && !tr(first(c))) ? .3 : 1.);
      a->vx += mx * k * g * w;
      a->vz += mz * k * g * w;
    }
  }
}
/* اللعب متوقف: لا أحد يقف في مكان غيره. يتباعدان بهدوء، ومن على العشب أو من سينفّذ الركلة لا يتحرك*/
void Match::apart(Num h) {
  Ref<Idle> G = CFG->player->contact->idle;
  auto still = [&](Ref<Ent> p) -> Bool {
    return ({
      Bool _29 = ({
        Bool _30 = Bool(((((p->an == 9.) || (p->an == 15.)) || (p->an == 3.)) || (p->an == 7.)) || tr(p->wall));
        tr(_30) ? _30 : Bool((p->an == 11.) && (p->mv == 9.));
      });
      tr(_29) ? _29 : Bool(tr(this->sp) && (p == this->sp->taker));
    });
  };
  auto low = [&](Ref<Ent> p) -> Bool { return Bool(((p->an == 9.) || (p->an == 15.)) || (p->an == 3.)); };
  for (Num i = 0.; i < 22.; i++) {
    Ref<Ent> p = this->pl[i];
    if (tr(p->off)) { continue; }
    for (Num j = i + 1.; j < 22.; j++) {
      Ref<Ent> q = this->pl[j];
      if (tr(q->off)) { continue; }
      Num dx = q->x - p->x;
      Num dz = q->z - p->z;
      Num R = ((tr(low(p)) || tr(low(q))) ? G->low : G->room);
      if ((((dx > R) || (dx < -R)) || (dz > R)) || (dz < -R)) { continue; }
      Num d = hypot_(dx, dz);
      Bool a = still(p);
      Bool b = still(q);
      if ((d >= R) || (tr(a) && tr(b))) { continue; }
      Num nx = ((d > .02) ? dx / d : sin_(p->id * 2.4));
      Num nz = ((d > .02) ? dz / d : cos_(p->id * 2.4));
      Num k = min_(R - d, G->v * h);
      Num w = (tr(a) ? 0. : (tr(b) ? 1. : .5));
      p->x -= nx * k * w;
      p->z -= nz * k * w;
      q->x += nx * k * (1. - w);
      q->z += nz * k * (1. - w);
      Num vn = (q->vx - p->vx) * nx + (q->vz - p->vz) * nz;
      if (vn < 0.) {
        p->vx += nx * vn * w;
        p->vz += nz * vn * w;
        q->vx -= nx * vn * (1. - w);
        q->vz -= nz * vn * (1. - w);
      }
    }
  }
}
/* الكرة الحرة تتدحرج بعيداً عنه: يجري أسرع منها حتى يلمسها، لا بسرعتها خلفها*/
void Match::hunt(Ref<Ent> p, Ref<Ent> q, Num v) {
  Ref<Ent> b = this->ball;
  Num dx = b->x - p->x;
  Num dz = b->z - p->z;
  Num d = hypot_(dx, dz);
  Ref<Chase> C = CFG->team->chase;
  if ((((tr(b->owner) || (b->y > 1.)) || (d > C->hunt)) || (d < .05)) || (b->vx * dx + b->vz * dz < 0.)) {
    this->go(p, q->x, q->z, v, .12);
    return;
  }
  Num x = dx / d * C->close + b->vx;
  Num z = dz / d * C->close + b->vz;
  this->setv(p, x, z, min_(v, hypot_(x, z)));
}
void Match::setv(Ref<Ent> p, Num x, Num z, Num s) {
  Num l = hypot_(x, z);
  if (l < .001) {
    p->ws = 0.;
    return;
  }
  p->wx = x / l;
  p->wz = z / l;
  p->ws = s;
}
void Match::go(Ref<Ent> p, Num x, Num z, Num s, Num tol) {
  if (isU(tol)) tol = .4;
  Num dx = x - p->x;
  Num dz = z - p->z;
  Num d = hypot_(dx, dz);
  if (d < tol) {
    p->ws = 0.;
  } else {
    this->setv(p, dx, dz, min_(s, d * 2.2 + .6));
  }
}
/* النَّفَس القصير: جري سريع بالكرة أو خلف حاملها يقطعه في ثوانٍ، والهدوء يعيده. من انقطع نفسه تضعف تمريرته وتسديدته حتى يسترد أنفاسه*/
Num Match::gasp(Ref<Ent> p) {
  Ref<Puff> F = CFG->player->puff;
  return (tr(this->cfg->solo) ? 0. : clamp((F->low - p->puff) / F->low, 0., 1.));
}
void Match::breath(Ref<Ent> p, Num h) {
  Ref<Puff> F = CFG->player->puff;
  Ref<Ent> o = this->ball->owner;
  Bool mine = Bool(o == p);
  Ref<Mine> U = this->U[p->team];
  Bool hunt = Bool((tr(o) && (o->team != p->team)) && (((p == U->ctl) && tr(this->hum(p->team))) ? tr(U->inp->press) : (p->role == s_press)));
  if ((p->sp > F->v) && (tr(mine) || tr(hunt))) {
    p->puff = max_(0., p->puff - h * (tr(mine) ? 1. : F->chase) / (F->t * (.4 + .6 * p->stam)));
  } else {
    p->puff = min_(1., p->puff + h / F->back);
  }
}
void Match::move(Ref<Ent> p, Num h) {
  if (tr(p->lean) && (this->t - p->leanT > .08)) {
    p->lean *= exp_(-7. * h);
    if (fabs(p->lean) < .02) { p->lean = 0.; }
  }
  if (tr(p->an)) {
    p->at += (((p->an == 3.) && tr(p->slow)) ? h * p->slow : h);
    Num L = ((p->an == 1.)
                 ? KLEN[p->mv]
                 : ((p->an == 10.)
                        ? SLEN[p->mv]
                        : (((p->an == 14.) && (p->mv == 5.))
                               ? STUMBLE
                               : ((p->an == 11.)
                                      ? SADLEN[p->mv]
                                      : (((p->an == 4.) && (p->mv == 2.))
                                             ? 1.65
                                             : (((p->an == 4.) && (p->mv == 4.))
                                                    ? 1.5
                                                    : (((p->an == 4.) && (p->mv == 5.))
                                                           ? .84
                                                           : ((p->an == 9.)
                                                                  ? FALLEN[p->mv]
                                                                  : ((p->an == 3.)
                                                                         ? DIVLEN[p->mv]
                                                                         : (((p->an == 8.) && tr(p->mv))
                                                                                ? .52
                                                                                : (((p->an == 13.) && tr(p->mv)) ? .72 : ANLEN[p->an])))))))))));
    if (p->at > L) {
      p->an = 0.;
      p->at = 0.;
      if (tr(p->dive)) { p->dive = und<Ref<Dive>>(); }
    }
  }
  if ((!tr(p->an) && (p->tripAt > this->t - .7)) && (this->state == s_play)) { this->trips(p, p, 3.); }
  p->cutCd = ({
               Num _31 = p->cutCd;
               tr(_31) ? _31 : 0.;
             }) -
             h;
  Num tx = p->wx * p->ws;
  Num tz = p->wz * p->ws;
  Num acc = 16.;
  Num gain = 0.;
  Num v0 = hypot_(p->vx, p->vz);
  Num top = 8.6;
  Bool user = Bool(p == this->U[p->team]->ctl); /* الكرة تدحرجت أبعد من قدمه: يصل إليها أولاً ثم يغيّر اتجاهه أو يبطئ */
  Bool wd = Bool(((tr(p->i) && tr(p->wind)) && !tr(p->wind->come)) && (this->state == s_play)); /* وقبل الركلة: يلحق كرته أولاً */
  if ((tr(p->roll) || tr(wd)) && (this->ball->owner == p)) {
    Ref<Dribble> D = CFG->player->dribble;
    Ref<Ent> b = this->ball;
    Num rx = b->x - p->x;
    Num rz = b->z - p->z;
    Num g = hypot_(rx, rz);
    Num q = clamp((g - (tr(wd) ? CFG->player->control->plant : D->chase)) / .3, 0., 1.);
    if (q > 0.) {
      Num v = max_(p->ws, min_(top, hypot_(b->vx, b->vz) + 1.2));
      Num al = ((p->ws > .5) ? max_(0., (rx * p->wx + rz * p->wz) / g) : 0.);
      Num k = q * (((al > .94) && (p->ws > hypot_(b->vx, b->vz) - .5)) ? 0. : 1.) * D->fetch;
      tx += (rx / g * v - tx) * k;
      tz += (rz / g * v - tz) * k;
    }
  }
  if ((((p->an == 4.) && ((p->mv == 2.) || (p->mv == 4.))) && (p->at > .42)) && !(p->stun > 0.)) {
    p->stun = ((p->mv == 2.) ? 1.6 : 1.45) - p->at;
  } /* ارتمى برأسه: يحتاج أن ينهض */
  Bool owned = Bool(tr(p->an) && tr(this->rootCarry(p, h)));
  Arr<Num> aim = (((tr(p->an) && !tr(owned)) && (p->stun <= 0.)) ? this->rootAim(p, tx, tz) : und<Arr<Num>>());
  if (tr(owned)) {
    tx = p->vx;
    tz = p->vz;
  } else if (p->an == 15.) {
    tx = (tz = 0.);
    acc = 4.2;
  } else if ((p->an == 14.) && (p->mv == 5.)) {
    Num k = p->at / STUMBLE;
    tx = p->vx * .8 + tx * .25 * k;
    tz = p->vz * .8 + tz * .25 * k;
    acc = 7.;
  } else if (((((p->an == 8.) && tr(p->mv)) && !tr(p->tk)) && (p->at > .05)) &&
             (p->at < .4)) { /* خطوات متعثرة: يحمله اندفاعه ولا يقدر على تغيير اتجاهه */
    Ref<Lunge> L = CFG->duel->lunge;
    tx *= L->keep;
    tz *= L->keep;
    acc = L->acc;
  } else if (((p->stun > 0.) || (p->an == 9.)) || (p->an == 3.)) { /* مدّ ساقه: قدمه الأخرى مغروسة فيبطئ جسمه معها */
    tx *= .15;
    tz *= .15;
    acc = 11.;
  } else if ((((p->an == 4.) && (p->mv != 1.)) && (p->at > CFG->player->air->from)) && (p->at < CFG->player->air->end)) {
    Ref<Air2> A = CFG->player->air;
    if (p->at < A->to) {
      acc = A->acc;
    } else {
      tx *= A->land;
      tz *= A->land;
      acc = 20.;
    }
  } else if (tr(aim)) { /* في الهواء لا يغيّر اتجاهه، وعند الهبوط تمتص ركبتاه السرعة */
    {
      tx = aim[0];
      tz = aim[1];
    }
    acc = CFG->player->accel->root;
  } else {
    Num dot = tx * p->vx + tz * p->vz;
    Num turn = (((v0 > .5) && (p->ws > .5)) ? fabs(angd(atan2_(tx, tz), atan2_(p->vx, p->vz))) : 0.);
    Ref<Accel> A = CFG->player->accel;
    if (p->an == 12.) {
      acc = A->cut * (tr(user) ? 1.15 : 1.);
    } else if ((dot > 0.) && (p->ws > v0)) {
      acc = (tr(user) ? A->user : A->ai) * (1. - A->fade * min_(1., v0 / top)) * (1. + (p->acc - .77) * A->skill) *
            (1. - CFG->player->fatigue->acc * (1. - p->stam));
    } else {
      acc = (tr(user) ? CFG->player->brake->user : CFG->player->brake->ai);
      if (p->ws < .3) { acc *= CFG->root->stop->base - CFG->root->stop->fade * v0 / top; }
    }
    if (p->dash > 0.) { acc *= TUNE->dash->acc; }
    if (turn > A->turnFrom) {
      acc = max_(acc, (tr(user) ? A->turnUser : A->turnAi) * (.55 + .45 * min_(1., turn)) * (1. + (p->acc - .77) * A->skill + (p->bal - .75) * .3) *
                          (1. - CFG->player->fatigue->acc * (1. - p->stam)) * (1. - A->heavy * clamp((v0 - 4.) / 3.5, 0., 1.)));
    } /* وزن الجسم: الكبح والانعطاف القوي يبدآن بغرس القدم، فتزيد قوتهما في عُشر ثانية ولا تظهر كاملة فوراً */
    {
      Bool hard = Bool((v0 > 3.2) && ((turn > .6) || (p->ws < v0 - 1.5)));
      p->pl0 = (tr(hard) ? min_(1., ({
                                      Num _32 = p->pl0;
                                      tr(_32) ? _32 : 0.;
                                    }) + h / A->plantT)
                         : max_(0., ({
                                      Num _33 = p->pl0;
                                      tr(_33) ? _33 : 0.;
                                    }) - h * 6.));
      if (tr(hard)) { acc *= A->plant0 + (1. - A->plant0) * p->pl0; }
    } /* تسارع حقيقي: الخطوات الأولى قوية، ثم يزيد ببطء حتى السرعة القصوى. لا يقفز إليها في نصف ثانية */
    if (tr(p->i) && (this->state == s_play)) {
      Ref<Late2> Q = A->late;
      Num f = smooth01((v0 - Q->from) / (Q->to - Q->from));
      Num g0 = (tr(user) ? A->user : A->ai) * (1. - A->fade * min_(1., v0 / top));
      Num g1 = (tr(user) ? Q->user : Q->ai) * (1. + (p->acc - .77) * Q->skill);
      gain = (g0 + (g1 - g0) * f) * (1. - CFG->player->fatigue->acc * (1. - p->stam)) * (((p->dash > 0.) || (p->boost > 0.)) ? Q->boost : 1.);
    }
    p->tu = ((turn > 1.45) ? ({
                               Num _34 = p->tu;
                               tr(_34) ? _34 : 0.;
                             }) + h
                           : 0.);
    if (((((p->tu > (tr(user) ? .02 : .09)) && (v0 > (tr(user) ? 4.1 : 4.7))) && (p->ws > 2.8)) && !tr(p->an)) && (p->cutCd <= 0.)) {
      this->anim(p, 12., sign_(angd(atan2_(tx, tz), atan2_(p->vx, p->vz))));
      p->cutCd = (tr(user) ? .7 : 1.5);
    }
  }
  Num dx = tx - p->vx;
  Num dz = tz - p->vz;
  Num d = hypot_(dx, dz);
  Num k = min_(1., acc * h / ({
                     Num _35 = d;
                     tr(_35) ? _35 : 1.;
                   }));
  p->vx += dx * k;
  p->vz += dz * k;
  if (tr(gain)) {
    Num v1 = hypot_(p->vx, p->vz);
    Num m = v0 + gain * h;
    if (v1 > m) {
      p->vx *= m / v1;
      p->vz *= m / v1;
    }
  }
  p->x += p->vx * h;
  p->z += p->vz * h;
  p->x = clamp(p->x, -PL - 3., PL + 3.);
  p->z = clamp(p->z, -PW - 3., PW + 3.);
  p->sp = hypot_(p->vx, p->vz);
  p->ph += p->sp * h * 6.2832 / STRIDE(p->sp) / clamp((p->sp - .25) / .9, .55, 1.);
  if (((((p->an != 2.) && (p->an != 3.)) && (p->an != 9.)) && (p->an != 15.)) && !((p->an == 4.) && ((p->mv == 2.) || (p->mv == 4.)))) {
    Ref<Ent> b = this->ball;
    Num tb = atan2_(b->x - p->x, b->z - p->z);
    p->faceT = ({
                 Num _36 = p->faceT;
                 tr(_36) ? _36 : 0.;
               }) -
               h;
    Num a = ((p->faceT > 0.) ? p->face
                             : (((tr(p->look) && (p->sp < 5.)) && (p->ws < 5.2))
                                    ? tb
                                    : ((p->sp > .7) ? (((p->an == 12.) && tr(p->ws)) ? atan2_(tx, tz) : atan2_(p->vx, p->vz)) : tb)));
    if ((p->faceT > 0.) || !((p->sp <= .7) && (b->owner == p))) {
      Num e = angd(a, p->rot);
      Ref<Turn> T = CFG->player->turn;
      Num m = (((p->an == 12.) || (p->faceT > 0.)) ? T->fast : T->normal) * h;
      p->rot += clamp(e * min_(1., T->gain * h), -m, m);
    }
  } /* fit: لياقة المباراة، تنقص بالجري ولا تعود إلا في الاستراحة. stam: نَفَس اللاعب الآن، وسقفه fit */
  if (tr(p->i) && (this->state == s_play)) { this->breath(p, h); }
  if ((this->state == s_play) && !tr(this->online)) { this->strain(p, h); }
  if ((this->state == s_play) && !tr(this->cfg->solo)) {
    p->fit = max_(.35, p->fit - (tr(p->i) ? .62 : .15) * (1.8 - p->sta) * p->sp * p->sp / 49. * h / this->cfg->half);
  }
  p->stam = clamp(p->stam + ((p->sp > 6.4) ? -.022 : ((p->sp < 4.) ? .012 : .002)) * h, .25, p->fit);
}
void init_PlayerCollision() {}
}  // namespace g
