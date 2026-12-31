/* مولّد من ai/BallSeekingAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* من يذهب إلى الكرة الحرة؟ توقع مسارها، وزمن وصول كل لاعب، واحتمال أن يفوز بها.
   واحد فقط من كل فريق يطاردها، والثاني يؤمّن خلفه، والبقية في أدوارهم.*/
Arr<Ref<Ent>> Match::predict() {
  Ref<Ent> b = ({
    auto _o1 = mk<Ent>();
    if (auto _m = this->ball) _o1->copy(*_m);
    _o1->owner = und<Ref<Ent>>();
    _o1;
  });
  Arr<Ref<Ent>> r = Arr<Ref<Ent>>({});
  Num t = 0.;
  for (Num i = 0.; i < 70.; i++) {
    r.push(({
      auto _o2 = mk<Ent>();
      _o2->x = b->x;
      _o2->y = b->y;
      _o2->z = b->z;
      _o2->t = t;
      _o2;
    }));
    stepBall(b, .05, und<Ref<StepBall>>());
    t += .05;
    if ((fabs(b->x) > PL + 3.) || (fabs(b->z) > PW + 3.)) {
      r.push(({
        auto _o3 = mk<Ent>();
        _o3->x = b->x;
        _o3->y = b->y;
        _o3->z = b->z;
        _o3->t = t;
        _o3;
      }));
      break;
    }
  }
  return r;
}
/* زمن وصول اللاعب إلى نقطة: سرعته القصوى وتسارعه، واتجاه جريه الآن. من يجري بعكس الاتجاه يحتاج أن يقف ويستدير*/
Num Match::eta(Ref<Ent> p, Num x, Num z) {
  Num dx = x - p->x;
  Num dz = z - p->z;
  Num d = hypot_(dx, dz);
  if (d < .4) { return 0.; }
  Num v = this->top(p) * .96;
  Ref<Eta> E = CFG->player->accel->eta;
  Num k = .7 + p->acc * .4;
  Num a = E->low * k;
  Num a2 = E->high * k;
  Num vm = min_(E->mid, v);
  Num stun = ((p->stun > 0.) ? p->stun : 0.);
  Num r = clamp((p->vx * dx + p->vz * dz) / d, -v, v);
  Num t = 0.;
  Num e = d; /* مرحلتان كحركته نفسها: خطوات أولى قوية، ثم تسارع بطيء حتى سرعته القصوى */
  if (r < vm) {
    Num q = (vm * vm - r * r) / (2. * a);
    if (e <= q) { return (sqrt(max_(0., r * r + 2. * a * e)) - r) / a + stun; }
    t = (vm - r) / a;
    e -= q;
    r = vm;
  }
  Num q2 = (v * v - r * r) / (2. * a2);
  if (e <= q2) { return t + (sqrt(r * r + 2. * a2 * e) - r) / a2 + stun; }
  return t + (v - r) / a2 + (e - q2) / v + stun;
}
/* أول نقطة على مسار الكرة يصل إليها اللاعب معها أو قبلها*/
Ref<Ent> Match::meet(Ref<Ent> p) {
  if (tr(this->thru()) && (this->ball->thR == p)) {
    Ref<Ent> q = this->meetThru(p);
    if (tr(q)) { return q; }
  }
  Num v = this->top(p);
  Arr<Ref<Ent>> P = this->path;
  Num hi = (tr(p->i) ? 1.9 : 2.3);
  Ref<Ent> last = ({
    Ref<Ent> _4 = P[P.len() - 1.];
    tr(_4) ? _4 : this->ball;
  });
  {
    auto _5 = P;
    for (size_t _6 = 0; _6 < _5.n(); _6++) {
      Ref<Ent> q = _5.v()[_6];
      if (q->y >= hi) { continue; }
      Num d = hypot_(q->x - p->x, q->z - p->z);
      if (d > v * q->t + .55) { continue; }
      if ((d < .55) || (this->eta(p, q->x, q->z) <= q->t + .5 / v)) { return q; }
    }
  }
  return ({
    auto _o7 = mk<Ent>();
    if (auto _m = last) _o7->copy(*_m);
    _o7->t = max_(({
                    Num _8 = last->t;
                    tr(_8) ? _8 : 0.;
                  }),
                  .2) +
             this->eta(p, last->x, last->z);
    _o7;
  });
}
/* كرة ستمر بجانبه بخطوة: يخطو إليها ولا يتركها تعبر. كرة الخصم يقطعها، وكرة زميله الموجهة إلى غيره يأخذها إن كان صاحبها بعيداً*/
Bool Match::stepIn(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  Ref<Near> N = CFG->ball->pass->near;
  Num v2 = b->vx * b->vx + b->vz * b->vz;
  if ((((((((((tr(b->owner) || !tr(p->i)) || (b->y > 1.1)) || (v2 < 4.)) || (b->isShot == b->kick)) || (b->target == p)) || (b->last == p)) ||
         (p->stun > 0.)) ||
        (tr(p->an) && (p->an != 12.))) ||
       (p->tried == b->kick)) ||
      (tr(this->thru()) && (b->lastTeam == p->team))) {
    return Bool(false);
  }
  Bool mate = Bool(b->lastTeam == p->team);
  Num dx = b->x - p->x;
  Num dz = b->z - p->z;
  Num t = -(dx * b->vx + dz * b->vz) / v2;
  if ((t < .04) || (t > N->t)) { return Bool(false); }
  Num sx = dx + b->vx * t;
  Num sz = dz + b->vz * t;
  Num m = hypot_(sx, sz);
  if (((m < N->min) || (m > (tr(mate) ? N->mate : N->max))) || (m - N->reach > t * N->v)) { return Bool(false); }
  if (tr(mate)) {
    Ref<Ent> q = b->target;
    if (tr(q) && ((hypot_(q->x - p->x - sx, q->z - p->z - sz) < N->far) || (({
                                                                              Num _9 = b->t0;
                                                                              tr(_9) ? _9 : 0.;
                                                                            }) * sqrt(v2) <
                                                                            N->from))) {
      return Bool(false);
    }
  } else if (tr(this->blind(p))) {
    return Bool(false);
  }
  p->look = Bool(true);
  this->setv(p, sx, sz, min_(this->top(p), max_(2.2, (m - .25) / t)));
  return Bool(true);
}
/* احتمال الفوز بها أمام أسرع خصم: فارق الزمن، وفي الهواء الطول والقوة أيضاً*/
Num Match::chance(Ref<Ent> p, Ref<Ent> foe) {
  if ((!tr(foe) || !tr(foe->mp)) || !tr(p->mp)) { return 1.; }
  Ref<Air> A = CFG->duel->air;
  Bool hi = Bool(p->mp->y > 1.2);
  Num k = (tr(hi) ? (p->tall - foe->tall) * A->height + (p->str - foe->str) * A->str : (p->str - foe->str) * .25 + (p->agg - foe->agg) * .15);
  return 1. / (1. + exp_(-(foe->mp->t - p->mp->t + k) / CFG->team->chase->logit));
}
void Match::seek() {
  Ref<Ent> b = this->ball;
  this->chase = Arr<Num>({0., 1.}).template map<Arr<Ref<Ent>>>([&](Num t) -> Arr<Ref<Ent>> {
    Ref<Ent> best = und<Ref<Ent>>();
    Num bt = 1000000000.;
    Ref<Ent> sec = und<Ref<Ent>>();
    Num s2 = 1000000000.;
    {
      auto _10 = this->act(t);
      for (size_t _11 = 0; _11 < _10.n(); _11++) {
        Ref<Ent> p = _10.v()[_11];
        if ((p->stun > .5) || (!tr(p->i) && (tr(b->owner) || !tr(this->keeperZone(p, b))))) { continue; }
        Num v = und<Num>();
        if (tr(b->owner)) {
          Num s = this->dir[t];
          Ref<Ent> o = b->owner;
          Num d = hypot_(p->x - b->x, p->z - b->z);
          v = this->eta(p, o->x + o->vx * .3, o->z + o->vz * .3) + ((p->x * s > b->x * s + .5) ? .5 : 0.) +
              (((p->ln == s_df) && (d > 9.)) ? .4 : 0.) - (p->awr + p->agg - 1.4) * .25 -
              ((this->order(p) == s_press) ? CFG->team->orders->press : (((this->order(p) == s_wait) && (d > 6.)) ? -1.5 : 0.)) -
              ((tr(this->last) && (this->last[t] == p)) ? .25 : 0.);
        } else {
          p->mp = this->meet(p);
          v = p->mp->t - ((tr(this->last) && (this->last[t] == p)) ? .12 : 0.);
          if (b->target == p) {
            v -= 1.5;
          } else if (((b->kind == s_pass) && (b->lastTeam != t)) && tr(this->blind(p))) {
            v += 1.4;
          }
        }
        if (v < bt) {
          s2 = bt;
          sec = best;
          bt = v;
          best = p;
        } else if (v < s2) {
          s2 = v;
          sec = p;
        }
      }
    }
    return Arr<Ref<Ent>>({best, sec});
  });
  this->last = Arr<Ref<Ent>>({this->chase[0][0], this->chase[1][0]});
  {
    auto _12 = Arr<Num>({0., 1.});
    for (size_t _13 = 0; _13 < _12.n(); _13++) {
      Num t = _12.v()[_13];
      Ref<Ent> p = this->chase[t][0];
      if (tr(p)) { p->win = (tr(b->owner) ? 0. : this->chance(p, this->chase[1. - t][0])); }
    }
  }
}
/* زمن رد الفعل البشري: لا يعرف اللاعب بركلة جديدة إلا بعد لحظة تحددها صفته وصعوبة الخصم*/
Bool Match::blind(Ref<Ent> p) {
  Ref<Reaction> R = CFG->player->reaction;
  Num k = ((tr(this->hum(p->team)) || (this->human < 0.)) ? .85 : this->D->react * 3.4);
  return Bool(({
                Num _14 = this->ball->t0;
                tr(_14) ? _14 : 0.;
              }) < (R->slow - (R->slow - R->fast) * p->rea) * (1. + CFG->player->fatigue->react * (1. - p->stam)) * k);
}
void init_BallSeekingAI() {}
}  // namespace g
