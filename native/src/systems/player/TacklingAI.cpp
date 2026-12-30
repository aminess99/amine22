/* مولّد من ai/TacklingAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* المواجهة وافتكاك الكرة*/
/* من الأقوى في هذه المواجهة؟ موجب: المدافع o. الوعي الدفاعي والقوة والتوازن والسرعة والتعب ووضع الجسم*/
Num Match::edge(Ref<Ent> o, Ref<Ent> p) {
  Ref<Weights> W = CFG->duel->weights;
  return W->def * ((o->def + o->awr) / 2. - p->dri) + W->str * (o->str - p->str) + W->bal * (o->bal - p->bal) +
         W->speed * clamp((o->sp - p->sp) / 9., -.5, .5) * .5 + W->tired * (o->stam - p->stam) * .5 - ((p->boost > 0.) ? W->body : 0.);
}
/* احتمال نجاح الافتكاك: ما سبق مع زاوية التدخل، وتوقيته: أسهل حين تبتعد الكرة عن القدم*/
Num Match::duel(Ref<Ent> o, Ref<Ent> p, Str kind) {
  if (isU(kind)) kind = s_stand;
  Ref<Weights> W = CFG->duel->weights;
  Num f = cos_(angd(atan2_(o->x - p->x, o->z - p->z), p->rot));
  return 1. / (1. + exp_(-(dynf_Num(CFG->duel, kind) + 3. * this->edge(o, p) + W->angle * ((f > .2) ? .9 : ((f > -.4) ? .2 : -1.1)) +
                           W->timing * clamp((this->po->gap - .5) * 2.2, -.4, 1.2) + ((p->dash > 0.) ? .45 : 0.) - ((p->shield > 0.) ? .5 : 0.))));
}
/* إبعاد الكرة عن الخطر: بعيداً وعالياً، والدقة لا تهم*/
void Match::clear(Ref<Ent> p, Num x, Num z, Bool head) {
  if (isU(head)) head = Bool(false);
  Ref<Ent> b = this->ball;
  Num s = this->dir[p->team];
  Ref<Clear> C = CFG->ball->clear;
  if (x * s < .15) { x = .15 * s; }
  Num e = gauss() * .22 * (1.5 - p->com);
  Num a = atan2_(x, z) + e;
  Num d = (tr(head) ? rnd(13., 19.) : rnd(C->min, C->max) * (.8 + p->str * .25));
  Num X = clamp(b->x + sin_(a) * d, 2. - PL, PL - 2.);
  Num Z = b->z + cos_(a) * d;
  auto _1 = loftBall(b, X, BR, Z, (tr(head) ? 1.35 : C->t), (tr(head) ? 0. : -16.), und<Num>());
  Num vx = _1[0];
  Num vy = _1[1];
  Num vz = _1[2];
  this->kick(p, vx, vy, vz, (tr(head) ? s_head : s_clear), und<Ref<Ent>>(), (tr(head) ? 0. : -16.), und<Num>());
  this->on(s_clear, ({
             auto _2 = mk<Ev>();
             _2->e_clear = p;
             _2;
           }));
}
/* مدافع قريب أمام المسدد يرمي جسمه في خط التسديدة*/
void Match::brave(Ref<Ent> p, Num z) {
  Ref<Brave> B = CFG->duel->brave;
  Ref<Ent> b = this->ball;
  Num s = this->dir[p->team];
  Num dx = PL * s - b->x;
  Num dz = z - b->z;
  Num L = ({
    Num _3 = hypot_(dx, dz);
    tr(_3) ? _3 : 1.;
  });
  Num fx = dx / L;
  Num fz = dz / L;
  {
    auto _4 = this->field(1. - p->team);
    for (size_t _5 = 0; _5 < _4.n(); _5++) {
      Ref<Ent> o = _4.v()[_5];
      if ((tr(o->an) || (o->stun > 0.)) || tr(o->tk)) { continue; }
      Num u = (o->x - b->x) * fx + (o->z - b->z) * fz;
      if ((u < .9) || (u > B->far)) { continue; }
      Num w = (o->x - b->x) * (-fz) + (o->z - b->z) * fx;
      Num k = fabs(w);
      if ((k > B->side) || (rand_() > B->base + (o->awr - .6) * B->awr + (o->agg - .7) * .3 - (1. - o->stam) * .15)) {
        continue;
      } /* بعيد عن الخط قليلاً: ينزلق وساقاه تسدّانه */
      if (((u > B->slide->far) && (k > .35)) && (rand_() < .5)) {
        this->slideIn(o, fx, fz, w);
        return;
      }
      this->anim(o, 8., (((w > 0.) == (cos_(o->rot) * (-fz) - sin_(o->rot) * fx > 0.)) ? -1. : 1.));
      o->mv = ((k < .55) ? 1. : 2.);
      o->blk = b->kick;
      Num v = min_(3.4, k * 5.) * sign_(({
                Num _6 = w;
                tr(_6) ? _6 : 1.;
              }));
      o->vx = o->vx * .4 + fz * v;
      o->vz = o->vz * .4 - fx * v;
      return;
    }
  }
}
/* رأى المسدد يرفع ساقه: مدافع إلى جانب الخط ينزلق قبل أن تخرج الكرة*/
void Match::lunge(Ref<Ent> p, Num dir) {
  Ref<Slide> G = CFG->duel->brave->slide;
  Ref<Ent> b = this->ball;
  Num fx = sin_(dir);
  Num fz = cos_(dir);
  {
    auto _7 = this->field(1. - p->team);
    for (size_t _8 = 0; _8 < _7.n(); _8++) {
      Ref<Ent> o = _7.v()[_8];
      if (((tr(o->an) || (o->stun > 0.)) || tr(o->tk)) || ((o == this->U[o->team]->ctl) && tr(this->hum(o->team)))) { continue; }
      Num u = (o->x - b->x) * fx + (o->z - b->z) * fz;
      Num w = (o->x - b->x) * (-fz) + (o->z - b->z) * fx;
      Num k = fabs(w);
      if (((((u < 1.2) || (u > G->max)) || (k < .5)) || (k > G->side)) || (rand_() > G->try_ * (.3 + o->awr * .6 + o->agg * .3))) { continue; }
      this->slideIn(o, fx, fz, w);
      return;
    }
  }
}
void Match::slideIn(Ref<Ent> o, Num fx, Num fz, Num w) {
  Num g = ({
    Num _9 = sign_(w);
    tr(_9) ? _9 : 1.;
  });
  Num V = min_(CFG->duel->brave->slide->v, 1.6 + fabs(w) * 3.4);
  this->anim(o, 2., und<Num>());
  o->mv = 1.;
  o->blk = this->ball->kick;
  o->slid = Bool(false);
  o->rot = atan2_(fz * g, -fx * g);
  o->side = g;
  o->vx = fz * g * V;
  o->vz = -fx * g * V;
  this->on(s_slide, nullptr);
}
/* انزلق أمام التسديدة وساقاه ممدودتان في خطها: هل عبرت الكرة من فوقهما هذه الخطوة؟*/
void Match::slideBlock(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  if ((tr(b->owner) || (b->last == p)) || (b->y > .75)) { return; }
  Num S = sin_(p->rot);
  Num C = cos_(p->rot);
  Num dx = b->x - p->x;
  Num dz = b->z - p->z;
  Num al = dx * S + dz * C;
  Num w = dx * C - dz * S;
  Num w0 = w - (b->vx * C - b->vz * S) / 60.;
  if (((al < -.35) || (al > 1.15)) || ((fabs(w) > .34) && (w * w0 > 0.))) { return; }
  p->slid = Bool(true);
  this->deflect(p);
}
/* تراجع واحتواء: يبقى بين حامل الكرة والمرمى ووجهه للكرة. وإن كان بعيداً عنه وقف في خط التمرير إلى أخطر خصم*/
void Match::contain(Ref<Ent> p, Ref<Ent> o, Ref<Inp> I_, Num top) {
  Ref<Jockey> J = TUNE->jockey;
  Num s = this->dir[p->team];
  Num gx = -PL * s;
  Num d = ({
    Num _11 = hypot_(gx - o->x, o->z);
    tr(_11) ? _11 : 1.;
  });
  Num dd = hypot_(o->x - p->x, o->z - p->z);
  Num ax = (gx - o->x) / d;
  Num az = -o->z / d;
  p->look = Bool(true);
  if (dd < J->near) {
    Num k = J->gap;
    Num x = o->x + o->vx * .36 + ax * k + I_->x * .9;
    Num z = o->z + o->vz * .36 + az * k + I_->z * .9;
    Num e = hypot_(x - p->x, z - p->z);
    this->go(p, x, z, (((dd > J->gap + 3.) || (o->sp > top * J->v)) ? top : max_(top * J->v, min_(top, o->sp + e))), .12);
    return;
  }
  Arr<Num> r = und<Arr<Num>>();
  Num rv = 1000000000.;
  {
    auto _12 = this->act(1. - p->team);
    for (size_t _13 = 0; _13 < _12.n(); _13++) {
      Ref<Ent> q = _12.v()[_13];
      if ((q == o) || !tr(q->i)) { continue; }
      Num dx = q->x - o->x;
      Num dz = q->z - o->z;
      Num L = hypot_(dx, dz);
      if ((L < 6.) || (L > 34.)) { continue; }
      Num u = clamp(((p->x - o->x) * dx + (p->z - o->z) * dz) / (L * L), .3, .8);
      Num v = hypot_(o->x + dx * u - p->x, o->z + dz * u - p->z) + q->x * s * .12 - ((I_->mag > .25) ? (dx * I_->x + dz * I_->z) / L * 3. : 0.);
      if (v < rv) {
        rv = v;
        r = Arr<Num>({o->x + dx * u, o->z + dz * u});
      }
    }
  }
  if (tr(r)) {
    this->go(p, r[0], r[1], top * .92, .25);
  } else {
    this->go(p, o->x + ax * 8., o->z + az * 8., top * .9, .4);
  }
}
/* تدخل مباشر وهو واقف: خطوة نحو الكرة ثم حكم. الفشل يترك المدافع خلف اللعب لحظة*/
Bool Match::tackle(Ref<Ent> p) {
  Ref<Tackle> T = TUNE->tackle;
  Ref<Ent> b = this->ball;
  Num d = hypot_(b->x - p->x, b->z - p->z);
  if (((((p->tkCd > 0.) || tr(p->tk)) || (p->stun > 0.)) || (p->an == 2.)) || (p->an == 9.)) { return Bool(false); }
  if (d > T->far) { return this->dash(p); } /* بعيد عن الكرة: يندفع ليصل أولاً */
  Num a = atan2_(b->x + b->vx * T->t - p->x, b->z + b->vz * T->t - p->z);
  Num v = min_(6.5, 2.4 + d * 2.1);
  Num w = this->rootWarp(s_poke, T->t, T->t, und<Num>());
  p->vx = (p->vx * .4 + sin_(a) * v) * w;
  p->vz = (p->vz * .4 + cos_(a) * v) * w;
  this->anim(p, 8., und<Num>());
  p->face = a;
  p->faceT = .35;
  p->tk = ({
    auto _o14 = mk<Tk>();
    _o14->t = T->t;
    _o14;
  });
  p->tkCd = T->cd;
  return Bool(true);
}
void Match::tackleHit(Ref<Ent> p, Num h) {
  if ((p->tk->t -= h) > 0.) { return; }
  p->tk = und<Ref<Tk>>();
  Num late = .8 + min_(.7, p->sp * .1); /* من اندفع بسرعة وأخطأ يبقى خلف اللعب أطول */
  Ref<Tackle> T = TUNE->tackle;
  Ref<Ent> b = this->ball;
  Ref<Ent> o = b->owner;
  if (((!tr(o) || (o->team == p->team)) || (o->an == 7.)) || (p->stun > 0.)) { return; }
  if (hypot_(b->x - p->x, b->z - p->z) > T->reach) {
    p->stun = T->miss * late;
    return;
  }
  Num f = cos_(angd(atan2_(p->x - o->x, p->z - o->z), o->rot));
  Bool hu = this->hum(p->team);
  Num ch = clamp(this->duel(p, o, und<Str>()) + (tr(hu) ? Arr<Num>({.1, .03, -.02})[this->U[p->team]->help] : 0.), .05, .94);
  if (rand_() < ch) {
    this->steal(p, o, .72);
    return;
  }
  if (rand_() < ((f < -.4) ? T->foul : CFG->duel->foul->side * (.5 + p->agg * .7))) {
    this->foul(p, o);
    return;
  }
  p->stun = T->miss * late;
}
void Match::steal(Ref<Ent> o, Ref<Ent> p, Num keep) {
  Ref<Ent> b = this->ball;
  p->cd = .75;
  p->stun = .38;
  this->on(s_tackle, ({
             auto _15 = mk<Ev>();
             _15->e_tackle = o;
             _15;
           }));
  b->last = o;
  b->lastTeam = o->team;
  b->passBy = und<Ref<Ent>>();
  b->flags = und<SetK<Num>>();
  b->kick++;
  if (rand_() < keep) {
    this->gain(o, s_tackle, und<Str>());
  } else {
    this->free();
    b->kind = s_loose;
    Num a = atan2_(b->x - o->x, b->z - o->z) + rnd(-.9, .9);
    Num v = rnd(3., 7.);
    b->vx = sin_(a) * v;
    b->vz = cos_(a) * v;
    o->cd = .15;
    this->path = this->predict();
    this->tick = 0.;
  }
}
void Match::slide(Ref<Ent> p) {
  Bool late = Bool((p->tkCd > TUNE->tackle->cd - .35) && (p->an != 9.)); /* سحبة على «تدخل»: يتحول التدخل الواقف إلى انزلاق */
  if (((p->stun > 0.) && !tr(late)) || (p->an == 2.)) { return; }
  if (tr(late)) {
    p->stun = 0.;
    p->tk = und<Ref<Tk>>();
  }
  Ref<Ent> b = this->ball;
  Num a = p->rot;
  if (hypot_(b->x - p->x, b->z - p->z) < 5.) { a = atan2_(b->x + b->vx * .15 - p->x, b->z + b->vz * .15 - p->z); }
  Num v0 = ((p->sp > 2.5) ? angd(a, atan2_(p->vx, p->vz)) : 0.);
  this->anim(p, 2., und<Num>());
  p->rot = (p->sa = a);
  if ((fabs(v0) > .5) && (fabs(v0) < 2.4)) {
    p->mv = 2.;
    p->side = ((v0 > 0.) ? 1. : -1.);
    p->rot = a - p->side * .5;
  } /* الكرة إلى جانبه: ساقه تلتف عليها وجسمه منحرف عن طريقه */
  p->vx = sin_(a) * 9.2;
  p->vz = cos_(a) * 9.2;
  p->slid = Bool(false);
  this->on(s_slide, nullptr);
}
void Match::slideHit(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  if (tr(p->slid) || (p->at > .5)) { return; }
  if (p->mv == 1.) {
    this->slideBlock(p);
    return;
  }
  Ref<Ent> o = b->owner;
  Num sa = ({
    Num _17 = p->sa;
    isU(_17) ? p->rot : _17;
  });
  auto at = [&](Num x, Num z) -> Num { return hypot_(x - p->x - sin_(sa) * .6, z - p->z - cos_(sa) * .6); };
  Num d = at(b->x, b->z);
  if ((false && (d > .85)) && (d < 2.2)) {} /* أونلاين: نحكم بما كان على شاشة المنزلق */
  if (((d < .85) && (b->y < .7)) && (!tr(o) || ((o->team != p->team) && (o->an != 7.)))) {
    p->slid = Bool(true);
    if ((((tr(o) && tr(o->i)) && !tr(o->an)) && (o->hopT != b->kick)) &&
        (rand_() < ((o->boost > 0.) ? .75 : clamp(.36 + (o->dri + o->rea - p->def - p->awr) * .5, .08, .7)))) {
      o->hopT = b->kick;
      this->anim(o, 13., und<Num>());
      return;
    }
    Bool clean = (tr(o) ? Bool(rand_() < clamp(.86 + this->edge(p, o) * .3, .55, .97) * ((fabs(angd(sa, o->rot)) < .8) ? .55 : 1.)) : Bool(true));
    if (tr(clean)) {
      if (tr(o)) {
        o->cd = .8;
        this->drop(o, p);
        this->downed(o, .6);
        this->knock(o, CFG->rules->injury->fall);
      }
      this->free();
      b->last = p;
      b->lastTeam = p->team;
      b->kind = s_loose;
      b->passBy = und<Ref<Ent>>();
      b->flags = und<SetK<Num>>();
      b->kick++;
      b->target = und<Ref<Ent>>();
      Num v = rnd(5., 9.);
      b->vx = sin_(sa) * v;
      b->vz = cos_(sa) * v;
      b->vy = rnd(0., 2.);
      p->cd = .5;
      this->path = this->predict();
      this->on(s_tackle, ({
                 auto _18 = mk<Ev>();
                 _18->e_tackle = p;
                 _18;
               }));
      return;
    }
    this->foul(p, o);
    return;
  }
  {
    auto _19 = this->act(1. - p->team);
    for (size_t _20 = 0; _20 < _19.n(); _20++) {
      Ref<Ent> q = _19.v()[_20];
      if ((hypot_(q->x - p->x, q->z - p->z) < .62) && (q->an != 9.)) {
        p->slid = Bool(true);
        if (rand_() < .8) { this->foul(p, q); }
        return;
      }
    }
  }
}
void init_TacklingAI() {}
}  // namespace g
