/* مولّد من ai/DribblingAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Arr<Ref<SKILLST>> SKILLS;
Ref<COMBOT> COMBO;
/* ربط المهارات: متى تبدأ التالية من طول الأولى، وكم تزيد صعوبتها، وكم يزيد ارتباك المدافع*/
/* الجسم بين الخصم والكرة، بخطوات صغيرة*/
/* من يترك العصا يحمي الكرة: خطوة أو خطوتان بعيداً عن خصمه ثم يثبت في مكانه، ولا يتراجع إلى مرماه. وكلما طالت الوقفة ضعفت الحماية*/
void Match::shield(Ref<Ent> p, Ref<Ent> o, Num d) {
  Num a = atan2_(p->x - o->x, p->z - o->z);
  Num k = 1.;
  Bool turn = Bool(true); /* قرب مرماه لا يدير وجهه إلى الشبكة ولا يتراجع إليها: ينحرف بمحاذاة خط المرمى بعيداً عن الخصم */
  {
    Num g = this->dir[p->team];
    if (((p->x * g < -PL + 16.) && (fabs(p->z) < 20.)) && (sin_(a) * g < .15)) {
      Num e = ((fabs(p->z) > 2.5) ? sign_(p->z) : ({
        Num _17 = sign_(p->z - o->z);
        tr(_17) ? _17 : 1.;
      }));
      a = atan2_(g * .25, e);
    }
  }
  if (tr(this->hum(p->team))) {
    if ((this->t - ({ Num _18 = p->shAt; tr(_18) ? _18 : 0.; }) > .5) || (this->t < ({ Num _19 = p->shAt; tr(_19) ? _19 : 0.; }))) {
      p->sh0 = this->t;
    }
    p->shAt = this->t;
    Num w = this->t - ({
              Num _20 = p->sh0;
              tr(_20) ? _20 : 0.;
            });
    k = clamp(1.3 - w * 1.6, 0., 1.);
    if (w > 1.6) {
      p->shield = 0.;
      turn = Bool(w < 2.);
    }
  }
  if (tr(turn)) {
    p->face = p->rot + clamp(angd(a, p->rot), -2.4, 2.4);
    p->faceT = .12;
  }
  if ((d < 1.9) && (k > 0.)) {
    this->setv(p, sin_(a), cos_(a), (1.5 + p->str * .8) * k);
  } else {
    p->ws = 0.;
  }
}
/* مكان الكرة أثناء المهارة: [أمام اللاعب، إلى جانبه]*/
Arr<Num> Match::skillBall(Ref<Ent> p, Num k, Num w) {
  Num u = min_(1., p->at / SLEN[k]);
  {
    auto _21 = k;
    int _22 = -1;
    if (_21 == 0.) _22 = 0;
    else if (_21 == 5.) _22 = 1;
    else if (_21 == 2.) _22 = 2;
    else if (_21 == 3.) _22 = 3;
    else if (_21 == 4.) _22 = 4;
    else if (_21 == 7.) _22 = 5;
    else if (_21 == 8.) _22 = 6;
    else if (_21 == 10.) _22 = 7;
    else if (_21 == 11.) _22 = 8;
    else if (_21 == 13.) _22 = 9;
    else if (_21 == 14.) _22 = 10;
    if (_22 < 0) _22 = 11;
    switch (_22) {
      case 0: {
      }
        [[fallthrough]];
      case 1: {
        return Arr<Num>({.42, 0.});
      }
      case 2: {
        return Arr<Num>({.45, p->side * .4 * w});
      }
      case 3: {
        return Arr<Num>({.5 - .62 * w, 0.});
      }
      case 4: {
        return Arr<Num>({.42 + .1 * u, p->side * ((u < .4) ? -.28 * u / .4 : -.28 + .7 * smooth01((u - .4) / .4) * (1. - smooth01((u - .8) / .2)))});
      }
      case 5: {
        return Arr<Num>({.5, .1 * p->side});
      }
      case 6: {
        return Arr<Num>({.38, p->side * (-.2 + .46 * smooth01(u))});
      }
      case 7: {
        return Arr<Num>(
            {.46, p->side * ((u < .42) ? -.4 * smooth01(u / .42) : -.4 + .8 * smooth01((u - .42) / .28) - .3 * smooth01((u - .75) / .25))});
      }
      case 8: {
        return Arr<Num>({.5 - .72 * smooth01((u - .28) / .3) + .62 * smooth01((u - .68) / .3), p->side * .14 * w});
      }
      case 9: {
        return Arr<Num>({.46, 0.});
      }
      case 10: {
        return Arr<Num>({.44 - .1 * sin_(min_(1., u / .6) * M_PI), -.08 * p->side});
      }
      case 11: {
        return Arr<Num>({.42, -.1});
      }
    }
  }
  return und<Arr<Num>>();
}
/* أي مهارة تناسب الموقف؟ rel: الاتجاه المطلوب بالنسبة إلى جسمه*/
Num Match::pickSkill(Ref<Ent> p, Num rel, Num d, Bool flick) {
  Num A = fabs(rel);
  Bool quick = Bool(p->sp > 3.6);
  if (A > 2.1) { return (((p->dri > .7) && (rand_() < .5)) ? 11. : 3.); }
  if (A > 1.05) { return ((tr(quick) && (p->dri > .72)) ? 5. : (!tr(quick) ? 8. : ((d < 2.) ? 4. : 2.))); }
  if (A > .4) { return ((((d < 2.3) && (p->dri > .82)) && (rand_() < .5)) ? 10. : (((d < 2.) && (p->dri > .7)) ? 4. : 2.)); }
  if (((((d > .8) && (d < 1.8)) && (p->dri > .82)) && (p->sp < 4.8)) && (rand_() < (tr(flick) ? .4 : .22))) { return 12.; }
  if ((((d > 1.2) && (d < 3.4)) && (p->sp > 4.4)) && (rand_() < .28)) { return 14.; }
  if ((((d > .8) && (d < 1.9)) && (p->dri > .74)) && (tr(flick) || (rand_() < .12))) { return 9.; }
  if (d > 6.) { return ((p->sp > 3.) ? 1. : 2.); }
  if ((((tr(flick) && (d > 1.7)) && (d < 3.4)) && (p->dri > .8)) && (p->sp > 3.)) { return 6.; }
  if (((d < 1.9) && tr(quick)) && (p->dri > .72)) { return 0.; }
  if (((p->x * this->dir[p->team] > 28.) && (d > 1.8)) && (rand_() < .35)) { return 7.; }
  if ((((p->dri > .87) && tr(quick)) && (d < 3.)) && (rand_() < .07)) { return 6.; }
  return ((((p->dri > .74) && (d > 1.6)) && (rand_() < .4)) ? 13. : 1.);
}
/* mod: '' حسب الموقف، f b l r سحبة بالنسبة إلى اتجاه الجري، أو اسم مهارة من القائمة*/
void Match::skill(Ref<Ent> p, Num x, Num z, Str mod) {
  if (isU(mod)) mod = sE;
  if (((p->an == 7.) || tr(p->wind)) || (this->ball->owner != p)) { return; }
  Bool link = Bool((p->an == 10.) && (p->skillCd > 0.)); /* مهارة ثانية أثناء الأولى: تُحفظ وتبدأ حين تقترب الأولى من نهايتها */
  if (p->skillCd > 0.) {
    if (!tr(link) || (({
                        Num _23 = p->combo;
                        tr(_23) ? _23 : 1.;
                      }) >= COMBO->max)) {
      return;
    }
    if (p->at < COMBO->at * SLEN[p->mv]) {
      p->nextSkill = ({
        auto _o24 = mk<NextSkill>();
        _o24->x = x;
        _o24->z = z;
        _o24->mod = mod;
        _o24;
      });
      return;
    }
  }
  p->combo = (tr(link) ? ({
                           Num _25 = p->combo;
                           tr(_25) ? _25 : 1.;
                         }) + 1.
                       : 1.);
  p->nextSkill = und<Ref<NextSkill>>();
  Num prevMv = (tr(link) ? p->mv : -1.);
  Dict<Num> F = Dict<Num>::make().put(s_f, 0.).put(s_b, M_PI).put(s_l, 1.35).put(s_r, -1.35);
  Num rel = (F.has(mod) ? F[mod] : (isU(x) ? 0. : angd(atan2_(x, z), p->rot)));
  Num A = fabs(rel);
  auto _26 = this->near(p->x, p->z, this->field(1. - p->team), und<Ref<Ent>>());
  Ref<Ent> o = _26->_0;
  Num d = _26->_1;
  Num named = SKILLS.findIndex([&](Ref<SKILLST> q) -> Bool { return Bool(q->k == mod); });
  Num pickd = ((named >= 0.) ? named : this->pickSkill(p, rel, (tr(o) ? d : 9.), Bool(mod == s_f)));
  Num front0 = (tr(o) ? cos_(angd(atan2_(o->x - p->x, o->z - p->z), p->rot)) : 0.);
  Num mv0 = (((pickd == prevMv) && (named < 0.)) ? ((pickd == 2.) ? 4. : 2.) : pickd);
  Num mv = (((mv0 == 9.) && !(((tr(o) && tr(o->i)) && (d < 2.3)) && (front0 > .6))) ? 1. : mv0);
  Ref<SKILLST> K = SKILLS[mv];
  p->skillCd = 1.9;
  this->anim(p, 10.,
             (((A > .2) && (A < 2.9))
                  ? sign_(rel)
                  : ((tr(o) && (d < 3.)) ? ((angd(atan2_(o->x - p->x, o->z - p->z), p->rot) > 0.) ? -1. : 1.) : ((rand_() < .5) ? 1. : -1.))));
  p->mv = mv;
  p->last_skill = K->k;
  p->boost = ((mv == 14.) ? 1. : .6);
  if (p->combo > 1.) {
    p->stam = max_(.25, p->stam - COMBO->stam);
  } /* التنفيذ: المهارة الصعبة على لاعب أضعف منها قد تفلت منه، خاصة وهو مسرع أو متعب */
  Num fail = clamp((K->req - p->dri) * 1.6 + ((p->sp > 7.) ? .06 : 0.) + (1. - p->stam) * .06 + CFG->player->puff->skill * this->gasp(p) +
                       (.7 - p->bal) * .15 + (p->combo - 1.) * COMBO->fail * (1.6 - p->dri),
                   0., .5);
  Num S = sin_(p->rot);
  Num C = cos_(p->rot);
  Ref<Ent> b = this->ball;
  if (((((mv == 3.) || (mv == 5.)) || (mv == 2.)) || (mv == 8.)) || (mv == 11.)) {
    p->face = p->rot + rel;
    p->faceT = .35;
  }
  if (mv == 5.) {
    Num a = p->rot + rel * .8;
    Num v = max_(3., p->sp * .85);
    p->vx = sin_(a) * v;
    p->vz = cos_(a) * v;
  }
  if (rand_() < fail) {
    this->free();
    ({
      auto _27 = b;
      _27->kind = s_loose;
      _27->passBy = und<Ref<Ent>>();
      _27->flags = und<SetK<Num>>();
      _27->vx = p->vx * .7 + rnd(-2., 2.);
      _27->vz = p->vz * .7 + rnd(-2., 2.);
      _27->vy = 0.;
      _27->last = p;
      _27->lastTeam = p->team;
      _27->target = und<Ref<Ent>>();
      _27;
    });
    b->kick++;
    p->cd = .35;
    p->boost = 0.;
    this->path = this->predict();
    this->pathAge = 0.;
    this->tick = 0.;
    this->on(s_skill, ({
               auto _o29 = mk<Ev>();
               _o29->p = p;
               _o29->k = K->k;
               _o29->win = Bool(false);
               _o29->fail = Bool(true);
               _o29;
             }));
    return;
  }
  if ((mv == 6.) || (mv == 12.)) {
    Num v = ((mv == 12.) ? max_(3.4, p->sp * .9) : max_(5.2, p->sp + .8));
    this->free();
    ({
      auto _30 = b;
      _30->kind = s_loose;
      _30->passBy = und<Ref<Ent>>();
      _30->flags = und<SetK<Num>>();
      _30->vx = S * v;
      _30->vz = C * v;
      _30->vy = ((mv == 12.) ? 6.3 : 6.1);
      _30->y = .3;
      _30->wx = 0.;
      _30->wy = 0.;
      _30->wz = 0.;
      _30->last = p;
      _30->lastTeam = p->team;
      _30->target = p;
      _30;
    });
    b->kick++;
    b->touchBy = p;
    p->cd = .42;
    this->path = this->predict();
    this->pathAge = 0.;
    this->tick = 0.;
  } /* هل خُدع المدافع؟ الفارق بينهما، والمسافة والتوقيت، والسرعة، واندفاع المدافع أو تأنيه */
  Bool win = Bool(false);
  if (tr(o) && (d < 3.6)) {
    Num front = cos_(angd(atan2_(o->x - p->x, o->z - p->z), p->rot));
    Num time = (((d >= K->win[0]) && (d <= K->win[1])) ? .12 : -1.1);
    Num calm = (((tr(o->look) && !tr(o->tk)) && (o->sp < 3.)) ? -.35 : 0.);
    Num dive = (((tr(o->tk) || (o->duel > 0.)) || (o->sp > 5.)) ? .5 : 0.);
    Num foot = ((p->side == p->foot) ? .12 : -.12 * (1.7 - p->wf));
    win =
        Bool((front > -.2) &&
             (rand_() < 1. / (1. + exp_(-(K->base + (p->combo - 1.) * COMBO->win + time + calm + dive + foot +
                                          ((p->dri - (o->def + o->awr) / 2.) * 3.4 + (p->bal - o->bal) * 1.2 + clamp(p->sp - 2.5, -1., 3.) * .1))))));
    if ((tr(win) && (o->an != 9.)) && (o->an != 2.)) { /* من هو على الأرض يبقى عليها حتى ينهض */
      o->tk = und<Ref<Tk>>();
      o->stun = rnd(.5, .75);
      this->anim(o, (((((mv == 2.) || (mv == 4.)) || (mv == 10.)) || (mv == 13.)) ? 14. : 8.), -p->side);
    }
  } /* بين القدمين: الكرة تمر من تحت المدافع واللاعب يلحق بها من جانبه. وإن قرأها المدافع أغلق ساقيه وبقيت عنده */
  if (mv == 9.) {
    Num a = atan2_(o->x + o->vx * .1 - p->x, o->z + o->vz * .1 - p->z);
    Num v = max_(6.4, p->sp + 2.6);
    if (!tr(win)) {
      this->on(s_skill, ({
                 auto _o32 = mk<Ev>();
                 _o32->p = p;
                 _o32->k = K->k;
                 _o32->win = win;
                 _o32;
               }));
      this->steal(o, p, .6);
      return;
    }
    this->free();
    ({
      auto _33 = b;
      _33->kind = s_loose;
      _33->passBy = und<Ref<Ent>>();
      _33->flags = und<SetK<Num>>();
      _33->vx = sin_(a) * v;
      _33->vz = cos_(a) * v;
      _33->vy = 0.;
      _33->last = p;
      _33->lastTeam = p->team;
      _33->target = p;
      if (auto _m = spinOf(sin_(a), cos_(a), v / BR, 0.)) _33->merge(*_m);
      _33;
    });
    b->kick++;
    b->touchBy = p;
    p->cd = .28;
    o->cd = .55;
    o->nut = b->kick; /* ساقاه مفتوحتان: لا ترتد عنه */
    this->path = this->predict();
    this->pathAge = 0.;
    this->tick = 0.;
  } /* لاعب ماهر من الذكاء يصل مهارة بأخرى إن لم يُخدع المدافع بعد */
  if ((((((((!tr(win) && tr(o)) && (d < 2.8)) && (mv != 6.)) && (mv != 9.)) && (mv != 12.)) && !tr(this->hum(p->team))) && (p->combo < COMBO->max)) &&
      (rand_() < (p->dri - .74) * 1.6)) {
    p->nextSkill = ({
      auto _o34 = mk<NextSkill>();
      _o34->x = sin_(p->rot - p->side * .8);
      _o34->z = cos_(p->rot - p->side * .8);
      _o34->mod = sE;
      _o34;
    });
  }
  this->on(s_skill, ({
             auto _o36 = mk<Ev>();
             _o36->p = p;
             _o36->k = K->k;
             _o36->win = win;
             _o36->n = p->combo;
             _o36;
           }));
}
void init_DribblingAI() {
  /* المراوغة: حماية الكرة، والمهارات الخمس عشرة، وربط مهارتين أو ثلاث. لكل مهارة مسار للكرة، ومسافة مناسبة من المدافع، ومستوى تحتاجه، وأثر في
   * الحركة.*/
  /* win: أفضل مسافة إلى المدافع. req: المهارة اللازمة لتنفيذها بلا خطأ. base: سهولة خداع المدافع بها*/
  SKILLS = Arr<Ref<SKILLST>>({({
                                auto _o1 = mk<SKILLST>();
                                _o1->k = s_marseille;
                                _o1->n = s460_;
                                _o1->win = Arr<Num>({1.1, 2.1});
                                _o1->req = .74;
                                _o1->base = .15;
                                _o1;
                              }),
                              ({
                                auto _o2 = mk<SKILLST>();
                                _o2->k = s_stepover;
                                _o2->n = s462_;
                                _o2->win = Arr<Num>({1.6, 3.});
                                _o2->req = .62;
                                _o2->base = -.1;
                                _o2;
                              }),
                              ({
                                auto _o3 = mk<SKILLST>();
                                _o3->k = s_bodyfeint;
                                _o3->n = s464_;
                                _o3->win = Arr<Num>({1.5, 2.8});
                                _o3->req = .55;
                                _o3->base = -.05;
                                _o3;
                              }),
                              ({
                                auto _o4 = mk<SKILLST>();
                                _o4->k = s_dragback;
                                _o4->n = s466_;
                                _o4->win = Arr<Num>({.9, 2.2});
                                _o4->req = .6;
                                _o4->base = .1;
                                _o4;
                              }),
                              ({
                                auto _o5 = mk<SKILLST>();
                                _o5->k = s_doubletouch;
                                _o5->n = s468_;
                                _o5->win = Arr<Num>({1., 1.9});
                                _o5->req = .72;
                                _o5->base = .2;
                                _o5;
                              }),
                              ({
                                auto _o6 = mk<SKILLST>();
                                _o6->k = s_roulette;
                                _o6->n = s470_;
                                _o6->win = Arr<Num>({1., 2.2});
                                _o6->req = .78;
                                _o6->base = .15;
                                _o6;
                              }),
                              ({
                                auto _o7 = mk<SKILLST>();
                                _o7->k = s_rainbow;
                                _o7->n = s472_;
                                _o7->win = Arr<Num>({1.5, 3.});
                                _o7->req = .86;
                                _o7->base = .35;
                                _o7;
                              }),
                              ({
                                auto _o8 = mk<SKILLST>();
                                _o8->k = s_feint;
                                _o8->n = s473_;
                                _o8->win = Arr<Num>({1.4, 3.6});
                                _o8->req = .6;
                                _o8->base = .05;
                                _o8;
                              }),
                              ({
                                auto _o9 = mk<SKILLST>();
                                _o9->k = s_ballroll;
                                _o9->n = s475_;
                                _o9->win = Arr<Num>({1., 2.3});
                                _o9->req = .58;
                                _o9->base = 0.;
                                _o9;
                              }),
                              ({
                                auto _o10 = mk<SKILLST>();
                                _o10->k = s_nutmeg;
                                _o10->n = s477_;
                                _o10->win = Arr<Num>({.85, 1.9});
                                _o10->req = .76;
                                _o10->base = -.15;
                                _o10;
                              }),
                              ({
                                auto _o11 = mk<SKILLST>();
                                _o11->k = s_elastico;
                                _o11->n = s479_;
                                _o11->win = Arr<Num>({1., 2.3});
                                _o11->req = .84;
                                _o11->base = .28;
                                _o11;
                              }),
                              ({
                                auto _o12 = mk<SKILLST>();
                                _o12->k = s_cruyff;
                                _o12->n = s480_;
                                _o12->win = Arr<Num>({.9, 2.4});
                                _o12->req = .72;
                                _o12->base = .2;
                                _o12;
                              }),
                              ({
                                auto _o13 = mk<SKILLST>();
                                _o13->k = s_sombrero;
                                _o13->n = s482_;
                                _o13->win = Arr<Num>({.9, 2.});
                                _o13->req = .86;
                                _o13->base = .2;
                                _o13;
                              }),
                              ({
                                auto _o14 = mk<SKILLST>();
                                _o14->k = s_doublestep;
                                _o14->n = s484_;
                                _o14->win = Arr<Num>({1.7, 3.2});
                                _o14->req = .74;
                                _o14->base = .05;
                                _o14;
                              }),
                              ({
                                auto _o15 = mk<SKILLST>();
                                _o15->k = s_stopgo;
                                _o15->n = s485_;
                                _o15->win = Arr<Num>({1.2, 3.});
                                _o15->req = .66;
                                _o15->base = .05;
                                _o15;
                              })});
  COMBO = ({
    auto _o16 = mk<COMBOT>();
    _o16->max = 3.;
    _o16->at = .6;
    _o16->fail = .07;
    _o16->win = .3;
    _o16->stam = .012;
    _o16;
  });
}
}  // namespace g
