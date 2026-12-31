/* مولّد من gameplay/MatchRules.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Arr<Arr<Num>> THROWP;
Num Match::offLine(Num t) { /* خط التسلل للفريق المهاجم t بإحداثياته المحلية */
  Num s = this->dir[t];
  Arr<Num> xs = this->act(1. - t).template map<Num>([&](Ref<Ent> p) -> Num { return p->x * s; }).sort([&](Num a, Num b) -> Num { return b - a; });
  return max_(({
                Num _1 = xs[1];
                isU(_1) ? 0. : _1;
              }),
              this->ball->x * s, 0.);
}
void Match::kickoff(Num team) {
  this->resetBall(0., 0.);
  this->review();
  this->makeSubs();
  {
    auto _2 = this->pl;
    for (size_t _3 = 0; _3 < _2.n(); _3++) {
      Ref<Ent> p = _2.v()[_3];
      if (!tr(p->off)) {
        Num s = this->dir[p->team];
        auto _4 = p->base;
        Num bx = _4[0];
        Num bz = _4[1];
        this->place(p, (tr(p->i) ? min_(-1.5, bx * 24. - 13.) * s : -50. * s), bz * 25., ((s > 0.) ? M_PI / 2. : -M_PI / 2.));
        if ((p->team != team) && (hypot_(p->x, p->z) < 10.)) { p->x = -10. * s; }
      }
    }
  }
  Arr<Ref<Ent>> a = this->act(team);
  Ref<Ent> k = a[a.len() - 2.];
  Ref<Ent> m = a[a.len() - 3.];
  Num s = this->dir[team];
  this->place(k, -.6 * s, 0., ((s > 0.) ? M_PI / 2. : -M_PI / 2.));
  this->place(m, -7. * s, 5., 0.);
  this->beginSet(s_kickoff, team, k);
}
void Match::beginSet(Str type, Num team, Ref<Ent> taker) {
  this->sp = ({
    auto _o5 = mk<SetPiece>();
    _o5->type = type;
    _o5->team = team;
    _o5->taker = taker;
    _o5->wait = ((type == s_kickoff) ? CFG->rules->kickoff : rnd(1.1, 1.9));
    _o5->aim = ((this->dir[team] > 0.) ? M_PI / 2. : -M_PI / 2.);
    _o5->quick = Bool((((type != s_kickoff) && !!tr(this->pend)) && !!tr(this->pend->want)) && (this->state == s_dead));
    _o5;
  });
  this->ball->lastTeam = team;
  this->setState(s_set);
  {
    auto _6 = this->U;
    for (size_t _7 = 0; _7 < _6.n(); _7++) {
      Ref<Mine> u = _6.v()[_7];
      u->buf = und<Ref<Buf>>();
    }
  }
  {
    auto _8 = Arr<Num>({0., 1.});
    for (size_t _9 = 0; _9 < _8.n(); _9++) {
      Num t = _8.v()[_9];
      if (tr(this->hum(t))) {
        this->U[t]->ctl = ((t == team) ? taker : this->near(this->ball->x, this->ball->z, this->field(t), und<Ref<Ent>>())->_0);
      }
    }
  }
  this->on(s_set, ({
             auto _10 = mk<Ev>();
             _10->e_set = this->sp;
             _10;
           }));
}
void Match::dead(Str type, Num team, Num x, Num z, Ref<Info> info) {
  if (tr(this->cfg->drill)) {
    this->drillDead(team, info);
    return;
  }
  if (this->state != s_play) { return; } /* بطاقة تأجلت لأن اللعب استمر: تُرفع عند أول توقف */
  this->adv = und<Ref<Adv>>();
  Ref<Late> L = ((tr(this->late) && !(tr(info) && tr(info->card))) ? this->late.shift() : und<Ref<Late>>());
  if (tr(L)) {
    info = ({
      auto _o11 = mk<Info>();
      if (auto _m = info) _o11->copy(*_m);
      _o11->card = L->card;
      _o11->p = L->p;
      _o11->late = Bool(true);
      _o11;
    });
  }
  Ref<Lost> D = CFG->rules->lost;
  this->lost += ((tr(info) && tr(info->card)) ? D->card : 0.) + ((type == s_pen) ? D->pen : ((tr(info) && tr(info->foul)) ? D->foul : 0.));
  Num dg = hypot_(PL * this->dir[team] - x, z);
  Bool hurt = this->pl.some([&](Ref<Ent> p) -> Bool {
    return Bool(((p->hurt == 2.) && !tr(p->off)) && tr(this->queue[p->team].some([&](Ref<Queue> q) -> Bool { return Bool(q->slot == p->i); })));
  });
  Bool quick = Bool(((!tr(hurt) && !(tr(info) && tr(info->card))) &&
                     (this->near(x, z, ((type == s_goalkick) ? Arr<Ref<Ent>>({this->gkOf(team)}) : this->field(team)), und<Ref<Ent>>())->_1 <
                      CFG->rules->quick->near)) &&
                    (((type == s_throw) || (type == s_goalkick)) || ((type == s_freekick) && (dg > CFG->rules->quick->far))));
  this->pend = ({
    auto _o12 = mk<Pend>();
    _o12->type = type;
    _o12->team = team;
    _o12->x = x;
    _o12->z = z;
    _o12->card = (tr(info) ? info->card : sE);
    _o12->p = (tr(info) ? info->p : und<Ref<Ent>>());
    _o12->quick = quick;
    _o12->hurt = hurt;
    _o12->want = Bool(false);
    _o12->slow = Bool(false);
    _o12;
  });
  this->setState(s_dead);
  this->free();
  this->ball->target = und<Ref<Ent>>();
  this->cut = Bool(false);
  this->feelings(type, team, info);
  if (tr(quick) && !tr(this->hum(team))) {
    Ref<Quick> Q = CFG->rules->quick;
    Ref<Plan> K = this->plan(team);
    this->pend->want = Bool(rand_() < Q->ai + (tr(K->counter) ? Q->counter : 0.) + K->mind * Q->mind);
  }
  this->signal(
      ((type == s_pen) ? 1. : ((type == s_corner) ? 4. : ((tr(info) && tr(info->offside)) ? 5. : ((tr(info) && tr(info->foul)) ? 0. : -1.)))),
      ((type == s_corner) ? atan2_(x - this->ref->x, z - this->ref->z)
                          : ((type == s_pen) ? atan2_(this->dir[team] * (PL - 11.) - this->ref->x, -this->ref->z) : this->dir[team] * M_PI / 2.)));
  this->on(s_dead, ({
             auto _o14 = mk<Ev>();
             _o14->type = type;
             _o14->team = team;
             _o14->info = info;
             _o14->quick = quick;
             _o14;
           }));
}
/* من ضيّع الفرصة يضع يديه على رأسه ويصفق له أقرب زميل، ومن احتُسب عليه خطأ أو تسلل يحتج أحياناً*/
void Match::feelings(Str type, Num team, Ref<Info> info) {
  Arr<Tup<Ref<Ent>, Num, Num>> L = (this->pend->re = Arr<Tup<Ref<Ent>, Num, Num>>({}));
  Ref<ShotBy> S = this->shotBy;
  if ((tr(info) && (tr(info->foul) || tr(info->offside))) && !tr(info->card)) {
    Ref<Ent> q = ({
      Ref<Ent> _15 = info->p;
      tr(_15) ? _15 : this->ball->last;
    });
    if (tr(q) && (rand_() < .55)) {
      L.push(({
        auto _16 = mk<TupO<Ref<Ent>, Num, Num>>();
        _16->_0 = q;
        _16->_1 = 2.;
        _16->_2 = .35;
        _16;
      }));
    }
  } else if ((tr(S) && (this->t - S->t < 3.)) && ((type == s_goalkick) || (type == s_corner))) {
    L.push(({
      auto _17 = mk<TupO<Ref<Ent>, Num, Num>>();
      _17->_0 = S->p;
      _17->_1 = 1.;
      _17->_2 = .12;
      _17;
    }));
    Ref<Ent> m = this->near(S->p->x, S->p->z, this->field(S->p->team), S->p)->_0;
    if (tr(m)) {
      L.push(({
        auto _18 = mk<TupO<Ref<Ent>, Num, Num>>();
        _18->_0 = m;
        _18->_1 = 3.;
        _18->_2 = .45;
        _18;
      }));
    }
    if (tr(S->saved) || tr(S->on)) {
      Ref<Ent> g = this->near(PL * (-this->dir[1. - S->p->team]), 0., this->field(1. - S->p->team), und<Ref<Ent>>())->_0;
      if (tr(g)) {
        L.push(({
          auto _19 = mk<TupO<Ref<Ent>, Num, Num>>();
          _19->_0 = g;
          _19->_1 = 3.;
          _19->_2 = .5;
          _19;
        }));
      }
    }
  } else if ((type == s_throw) || (type == s_goalkick)) {
    Ref<Ent> q = this->ball->last;
    if (((tr(q) && tr(q->i)) && (q->team != team)) && (rand_() < .5)) {
      L.push(({
        auto _20 = mk<TupO<Ref<Ent>, Num, Num>>();
        _20->_0 = q;
        _20->_1 = 7.;
        _20->_2 = .3;
        _20;
      }));
    }
  }
  this->rest(L, .3);
}
/* من هو بعيد عن الكرة وهي متوقفة: المتعب يلتقط أنفاسه، والمدافع يوجّه، والبقية يداه على خصره أو يشد جوربه. والمستخدم لا يُمس*/
void Match::rest(Arr<Tup<Ref<Ent>, Num, Num>> L, Num t0) {
  Ref<Ent> b = this->ball;
  Arr<Ref<Ent>> F = this->pl.filter([&](Ref<Ent> p) -> Bool {
    return Bool(((((((tr(p->i) && !tr(p->off)) && !tr(p->an)) && !(p->stun > 0.)) && (p != this->U[p->team]->ctl)) &&
                  !(tr(this->sp) && (p == this->sp->taker))) &&
                 (hypot_(p->x - b->x, p->z - b->z) > 14.)) &&
                !tr(L.some([&](Tup<Ref<Ent>, Num, Num> q) -> Bool { return Bool(q->_0 == p); })));
  });
  Num n = (Num)i32(2. + rand_() * 2.4);
  while ((n-- > 0.) && tr(F.len())) {
    Ref<Ent> p = F.splice((Num)i32(rand_() * F.len()), 1.)[0];
    Num r = rand_();
    Num mv = (((p->stam < .5) && (r < .7)) ? 5. : (((p->ln == s_df) && (r < .5)) ? 6. : ((r < .74) ? 4. : ((r < .88) ? 8. : 5.))));
    L.push(({
      auto _21 = mk<TupO<Ref<Ent>, Num, Num>>();
      _21->_0 = p;
      _21->_1 = mv;
      _21->_2 = t0 + rand_() * .7;
      _21;
    }));
  }
}
/* إشارة الحكم*/
void Match::signal(Num mv, Num aim) {
  Ref<Ent> r = this->ref;
  if (((mv < 0.) || (r->an == 17.)) || tr(this->cfg->solo)) { return; }
  r->an = 18.;
  r->at = 0.;
  r->mv = mv;
  r->aim = aim;
}
/* التنفيذ السريع: أقرب لاعب يجري إلى مكان الكرة ويلعبها فوراً، والبقية يكملون من أماكنهم بلا ترتيب ولا حائط*/
Bool Match::hurry(Num h) {
  Ref<Pend> P = this->pend;
  Ref<Quick> Q = CFG->rules->quick;
  Arr<Ref<Ent>> L = ((P->type == s_goalkick) ? Arr<Ref<Ent>>({this->gkOf(P->team)}) : this->field(P->team).filter([&](Ref<Ent> q) -> Bool {
    return Bool(q->an != 9.);
  })); /* الساقط لا ينفّذ وهو على العشب */
  if (!tr(P->want) || (this->st < Q->min)) { return Bool(false); }
  auto _23 = (tr(P->by) ? ({
    auto _22 = mk<TupO<Ref<Ent>, Num>>();
    _22->_0 = P->by;
    _22->_1 = hypot_(P->by->x - P->x, P->by->z - P->z);
    _22;
  })
                        : this->near(P->x, P->z, L, und<Ref<Ent>>()));
  Ref<Ent> p = _23->_0;
  Num d = _23->_1;
  if (((!tr(p) || tr(p->off)) || (d > Q->near)) || (p->stun > .4)) {
    P->want = Bool(false);
    return Bool(false);
  }
  P->by = p;
  if (d > Q->at) {
    this->go(p, P->x, P->z, this->top(p), .3);
    return Bool(true);
  }
  Num s = this->dir[P->team];
  Bool thr = Bool(P->type == s_throw);
  this->resetBall(P->x, P->z);
  this->ball->lastTeam = P->team;
  this->ref->an = 0.;
  {
    auto _24 = this->pl;
    for (size_t _25 = 0; _25 < _24.n(); _25++) {
      Ref<Ent> q = _24.v()[_25];
      q->tk = und<Ref<Tk>>();
      q->wind = und<Ref<Wind>>();
      q->nextSkill = und<Ref<NextSkill>>();
      if ((((q->an == 2.) || (q->an == 1.)) || (q->an == 10.)) || (q->an == 11.)) { q->an = 0.; }
    }
  }
  this->place(p, (tr(thr) ? P->x : P->x - s * .9), (tr(thr) ? sign_(P->z) * 34.25 : P->z), und<Num>());
  this->beginSet(P->type, P->team, p);
  this->sp->quick = Bool(true);
  this->sp->wait = Q->wait;
  this->on(s_quick, ({
             auto _26 = mk<Ev>();
             _26->e_quick = p;
             _26;
           }));
  return Bool(true);
}
/* البطاقة: الحكم أمام المخالف يرفعها*/
void Match::showCard() {
  auto _27 = this->pend;
  Ref<Ent> p = _27->p;
  Str card = _27->card;
  Ref<Ent> r = this->ref;
  Num a = atan2_(({
                   Num _28 = -p->x;
                   tr(_28) ? _28 : .1;
                 }),
                 30. - p->z);
  Num dx = sin_(a);
  Num dz = cos_(a);
  this->pend->card = und<Str>();
  {
    auto _29 = Arr<Ref<Ent>>({p, r});
    for (size_t _30 = 0; _30 < _29.n(); _30++) {
      Ref<Ent> q = _29.v()[_30];
      q->vx = (q->vz = (q->sp = 0.));
      q->at = 0.;
    }
  }
  p->an = 0.;
  p->stun = 0.;
  p->rot = (p->face = a);
  p->faceT = 9.;
  r->x = p->x + dx * 1.7;
  r->z = p->z + dz * 1.7;
  r->rot = atan2_(-dx, -dz);
  r->an = 17.;
  r->mv = ((card == s_red) ? 1. : 0.); /* من يقف قربهما يبتعد إلى الخلف حتى لا يحجب المشهد */
  Num mx = p->x + dx * .85;
  Num mz = p->z + dz * .85;
  Num ca = r->rot + .75;
  {
    auto _31 = this->pl;
    for (size_t _32 = 0; _32 < _31.n(); _32++) {
      Ref<Ent> q = _31.v()[_32];
      if ((q == p) || tr(q->off)) { continue; }
      Num d = hypot_(q->x - mx, q->z - mz);
      if (d > 7.) { continue; }
      Num e = (tr(d) ? atan2_(q->x - mx, q->z - mz) : 0.);
      if (cos_(e - ca) > -.2) { e = ca + M_PI + ((fmod(q->id, 5.)) - 2.) * .35; }
      q->x = mx + sin_(e) * (5. + (fmod(q->id, 3.)));
      q->z = mz + cos_(e) * (5. + (fmod(q->id, 3.)));
      q->vx = (q->vz = 0.);
      q->an = 0.;
    }
  }
}
void Match::arrange() {
  this->ref->an = 0.;
  if (tr(this->pend->p)) { this->pend->p->faceT = 0.; }
  auto _33 = this->pend;
  Str type = _33->type;
  Num team = _33->team;
  Num x = _33->x;
  Num z = _33->z;
  Num s = this->dir[team];
  Num o = 1. - team;
  this->resetBall(x, z);
  this->review();
  this->makeSubs();
  if (type == s_pen) {
    this->startPen(team, Bool(false));
    return;
  }
  this->ball->lastTeam = team;
  {
    auto _34 = this->pl;
    for (size_t _35 = 0; _35 < _34.n(); _35++) {
      Ref<Ent> p = _34.v()[_35];
      if (!tr(p->off)) {
        auto _36 = this->anchor(p, Bool(p->team == team));
        Num ax = _36[0];
        Num az = _36[1];
        this->place(p, (tr(p->i) ? ax : -this->dir[p->team] * 50.5), (tr(p->i) ? az : 0.), und<Num>());
      }
    }
  }
  Num line = this->offLine(team);
  {
    auto _37 = this->act(team);
    for (size_t _38 = 0; _38 < _37.n(); _38++) {
      Ref<Ent> p = _37.v()[_38];
      if (tr(p->i) && (p->x * s > line - .6)) { p->x = (line - .6) * s; }
    }
  }
  Ref<Ent> taker = und<Ref<Ent>>();
  Arr<Ref<Ent>> mine = this->act(team);
  Arr<Ref<Ent>> foes = this->act(o);
  if (type == s_goalkick) {
    taker = mine[0];
    this->place(taker, x - s, z, und<Num>());
    {
      auto _39 = foes;
      for (size_t _40 = 0; _40 < _39.n(); _40++) {
        Ref<Ent> p = _39.v()[_40];
        if (p->x * s < -34.) { p->x = -34. * s; }
      }
    }
  } else if (type == s_throw) {
    taker = this->near(x, z, mine.slice(1.), und<Ref<Ent>>())->_0;
    this->place(taker, x, sign_(z) * 34.25, und<Num>());
  } else if (type == s_corner) {
    taker = ({
      Ref<Ent> _41 = mine.filter([&](Ref<Ent> p) -> Bool { return Bool(p->ln == s_mf); }).sort([&](Ref<Ent> a, Ref<Ent> b) -> Num {
        return b->pas - a->pas;
      })[0];
      tr(_41) ? _41 : mine[1];
    });
    Arr<Arr<Num>> spots = Arr<Arr<Num>>(
        {Arr<Num>({44., 0.}), Arr<Num>({46., -4.}), Arr<Num>({46., 4.}), Arr<Num>({42., 6.}), Arr<Num>({41., -6.}), Arr<Num>({36., 2.})});
    Num k = 0.;
    Arr<Ref<Ent>> order = mine.filter([&](Ref<Ent> p) -> Bool { return Bool(tr(p->i) && (p != taker)); }).sort([&](Ref<Ent> a, Ref<Ent> b) -> Num {
      return ({
        Num _42 = b->base[0] - a->base[0];
        tr(_42) ? _42 : 0.;
      });
    });
    Arr<Ref<Ent>> tall = order.filter([&](Ref<Ent> p) -> Bool { return Bool(p->ln == s_fw); })
                             .cat(order.filter([&](Ref<Ent> p) -> Bool { return Bool((p->i == 2.) || (p->i == 3.)); }))
                             .cat(order.filter([&](Ref<Ent> p) -> Bool { return Bool(p->ln == s_mf); }));
    {
      auto _43 = tall.slice(0., 6.);
      for (size_t _44 = 0; _44 < _43.n(); _44++) {
        Ref<Ent> p = _43.v()[_44];
        Arr<Num> q = spots[k++];
        this->place(p, (q[0] + rnd(-1., 1.)) * s, q[1] + rnd(-1., 1.), und<Num>());
      }
    }
    Arr<Ref<Ent>> df = foes.slice(1.);
    k = 0.;
    {
      auto _45 = df.slice(0., 7.);
      for (size_t _46 = 0; _46 < _45.n(); _46++) {
        Ref<Ent> p = _45.v()[_46];
        Arr<Num> q = spots[fmod(k, 6.)];
        this->place(p, (q[0] + 1.7) * s, q[1] + ((k > 5.) ? -4. : .6), und<Num>());
        k++;
      }
    }
    this->place(foes[0], 51.6 * s, 0., und<Num>());
    this->place(taker, x + .7 * s, z + sign_(z) * .5, und<Num>());
  } else {
    Num dg = hypot_(PL * s - x, z);
    taker = mine.slice(1.).sort(
        [&](Ref<Ent> a, Ref<Ent> b) -> Num { return ((dg < 32.) ? b->sho - a->sho : hypot_(a->x - x, a->z - z) - hypot_(b->x - x, b->z - z)); })[0];
    Num a = atan2_(-z, PL * s - x);
    this->place(taker, x - cos_(a) * 1.4, z - sin_(a) * 1.4, und<Num>());
    if (dg < 30.) {
      Arr<Ref<Ent>> wall =
          foes.slice(1.).sort([&](Ref<Ent> p, Ref<Ent> q) -> Num { return q->base[0] - p->base[0]; }).slice(0., ((dg < 24.) ? 4. : 3.));
      Num c = cos_(a);
      Num n = sin_(a);
      foes[0]->wset = Bool(true);
      wall.each([&](Ref<Ent> p, Num k) -> void {
        Num w = (k - (wall.len() - 1.) / 2.) * .62;
        this->place(p, x + c * 9.2 - n * w, z + n * 9.2 + c * w, und<Num>());
        p->wall = Bool(true);
      });
    }
  }
  Num R = ((type == s_throw) ? 3. : 9.2);
  {
    auto _47 = foes;
    for (size_t _48 = 0; _48 < _47.n(); _48++) {
      Ref<Ent> p = _47.v()[_48];
      if (!tr(p->wall) && (type != s_corner)) {
        Num d = ({
          Num _49 = hypot_(p->x - x, p->z - z);
          tr(_49) ? _49 : 1.;
        });
        if (d < R) {
          p->x = x - s * (-R) * .9;
          p->z = clamp(z + (p->z - z) / d * R, -33., 33.);
        }
      }
    }
  }
  {
    auto _50 = this->pl;
    for (size_t _51 = 0; _51 < _50.n(); _51++) {
      Ref<Ent> p = _50.v()[_51];
      p->wl = (tr(p->wall) ? .3 + rand_() * .9 : 0.);
      p->wall = Bool(false);
      if (!tr(p->off)) { p->rot = atan2_(x - p->x, z - p->z); }
    }
  }
  this->beginSet(type, team, taker);
  {
    auto _52 = this->pl;
    for (size_t _53 = 0; _53 < _52.n(); _53++) {
      Ref<Ent> p = _52.v()[_53];
      if (tr(p->wl)) {
        this->anim(p, 11., und<Num>());
        p->mv = 9.;
      } else if (tr(p->wset)) {
        p->wset = Bool(false);
        this->anim(p, 11., und<Num>());
        p->mv = 10.;
      }
    }
  } /* الحارس يوجّه الحائط بيديه */
  this->sp->re = Arr<Tup<Ref<Ent>, Num, Num>>({});
  if (type != s_throw) { this->rest(this->sp->re, .1); }
  this->sp->aim = atan2_(PL * s - x, -z);
}
void Match::foul(Ref<Ent> p, Ref<Ent> v) {
  Num o = v->team;
  Num s = this->dir[o];
  Ref<Rules> R = CFG->rules;
  Ref<Ent> b = this->ball;
  Bool had = Bool(b->owner == v);
  this->stats[p->team]->foul++; /* آخر مدافع أسقط من كان منفرداً؟ */
  Num lx = v->x * s;
  Bool last = Bool(((tr(had) && (lx > R->red->lastFrom)) && (fabs(v->z) < 21.)) && !tr(this->field(p->team).some([&](Ref<Ent> q) -> Bool {
                     return Bool(((q != p) && (q->x * s > lx - .5)) && (fabs(q->z - v->z * (1. - (q->x * s - lx) / (PL - lx + 1.))) < 9.));
                   })));
  this->drop(v, p);
  v->stun = 1.1;
  this->knock(v, ((p->an == 2.) ? CFG->rules->injury->slide : CFG->rules->injury->foul));
  Bool pen0 = Bool((v->x * s > 36.) && (fabs(v->z) < 20.15));
  Bool behind = Bool(fabs(angd(p->rot, v->rot)) < .9);
  Str card = und<Str>();
  Bool straight = ({
    Bool _54 = Bool((tr(last) && !tr(pen0)) && (rand_() < R->red->last));
    tr(_54) ? _54 : Bool(((p->an == 2.) && tr(behind)) && (rand_() < R->red->slide * (.5 + p->agg)));
  });
  if (tr(straight)) {
    card = s_red;
    this->stats[p->team]->red++;
  } else if (tr(last) || (rand_() < (tr(behind) ? .6 : .22))) {
    p->yel++;
    card = s_yel;
    this->stats[p->team]->yel++;
    if (p->yel > 1.) {
      card = s_red;
      this->stats[p->team]->red++;
    }
  }
  Bool pen = pen0;
  if ((!tr(pen) && (card != s_red)) && tr(this->advantage(p, v, card))) { return; }
  this->dead((tr(pen) ? s_pen : s_freekick), o, clamp(v->x, -51., 51.), clamp(v->z, -33., 33.), ({
               auto _o55 = mk<Info>();
               _o55->foul = Bool(true);
               _o55->card = card;
               _o55->p = p;
               _o55->v = v;
               _o55;
             }));
  if (((((v->an == 9.) && (v->mv != 5.)) && (v->at < .1)) && (this->state == s_dead)) && (rand_() < CFG->duel->rise->foul)) { v->mv = 4.; }
  if (((v->an == 9.) && (v->mv == 4.)) && (this->state == s_dead)) { this->pend->slow = Bool(true); }
  if ((card == s_red) && (this->act(p->team).len() > 7.)) { p->sent = Bool(true); }
}
/* إتاحة الفرصة: زميل المخطأ عليه سيصل إلى الكرة أولاً والهجوم واعد؟ يستمر اللعب، ويعود الحكم إلى الخطأ إن ضاعت الكرة سريعاً*/
Bool Match::advantage(Ref<Ent> p, Ref<Ent> v, Str card) {
  Ref<Adv2> A = CFG->rules->adv;
  Ref<Ent> b = this->ball;
  Num t = v->team;
  Num s = this->dir[t];
  if (((this->state != s_play) || (v->x * s < A->from)) || (this->cfg->adv == false)) { return Bool(false); }
  Num x = b->x + v->vx * .4;
  Num z = b->z + v->vz * .4;
  Num m = 9.;
  Num f = 9.;
  {
    auto _56 = this->field(t);
    for (size_t _57 = 0; _57 < _56.n(); _57++) {
      Ref<Ent> q = _56.v()[_57];
      if (q != v) { m = min_(m, this->eta(q, x, z)); }
    }
  }
  {
    auto _58 = this->field(1. - t);
    for (size_t _59 = 0; _59 < _58.n(); _59++) {
      Ref<Ent> q = _58.v()[_59];
      if (q != p) { f = min_(f, this->eta(q, x, z)); }
    }
  }
  if ((m + A->gain > f) || (m > 1.3)) { return Bool(false); }
  if (tr(b->owner)) {
    this->free();
    ({
      auto _60 = b;
      _60->kind = s_loose;
      _60->passBy = und<Ref<Ent>>();
      _60->flags = und<SetK<Num>>();
      _60->target = und<Ref<Ent>>();
      _60->vx = v->vx * .8;
      _60->vz = v->vz * .8;
      _60->vy = 0.;
      _60->last = v;
      _60->lastTeam = t;
      _60;
    });
    b->kick++;
    this->path = this->predict();
    this->pathAge = 0.;
    this->tick = 0.;
  }
  p->stun = max_(p->stun, .7);
  p->tk = und<Ref<Tk>>();
  v->cd = 1.;
  if (tr(this->adv)) { this->advEnd(); }
  this->adv = ({
    auto _o61 = mk<Adv>();
    _o61->team = t;
    _o61->t = 0.;
    _o61->x = clamp(v->x, -51., 51.);
    _o61->z = clamp(v->z, -33., 33.);
    _o61->x0 = b->x * s;
    _o61->card = card;
    _o61->p = p;
    _o61->v = v;
    _o61;
  });
  this->on(s_adv, ({
             auto _o63 = mk<Ev>();
             _o63->team = t;
             _o63->p = p;
             _o63->v = v;
             _o63;
           }));
  this->signal(2., 0.);
  return Bool(true);
}
/* انتهت الفرصة بخير: البطاقة إن وُجدت تنتظر أول توقف*/
void Match::advEnd() {
  Ref<Adv> A = this->adv;
  this->adv = und<Ref<Adv>>();
  if (tr(A) && tr(A->card)) {
    this->late.push(({
      auto _o64 = mk<Late>();
      _o64->card = A->card;
      _o64->p = A->p;
      _o64;
    }));
  }
}
void Match::advStep(Num h) {
  Ref<Adv> A = this->adv;
  Ref<Adv2> C = CFG->rules->adv;
  Ref<Ent> b = this->ball;
  A->t += h;
  Bool lost = Bool(tr(b->owner) && (b->owner->team != A->team));
  if (tr(lost) && (A->t < C->keep)) {
    this->adv = und<Ref<Adv>>();
    this->on(s_advBack, ({
               auto _65 = mk<Ev>();
               _65->e_advBack = A->p;
               _65;
             }));
    this->dead(s_freekick, A->team, A->x, A->z, ({
                 auto _o66 = mk<Info>();
                 _o66->foul = Bool(true);
                 _o66->card = A->card;
                 _o66->p = A->p;
                 _o66->v = A->v;
                 _o66->back = Bool(true);
                 _o66;
               }));
    return;
  }
  if (((tr(lost) || (A->t > C->t)) || (b->isShot == b->kick)) || ((b->x * this->dir[A->team] - A->x0 > C->win) && tr(b->owner))) { this->advEnd(); }
}
Num Match::frame() { /* القائمان والعارضة */
  Ref<Ent> b = this->ball;
  Num sx = sign_(b->x);
  Num gx = PL * sx;
  Num dx = b->x - gx;
  Num r = .17;
  if (fabs(dx) > .4) { return false; }
  {
    auto _67 = Arr<Num>({-GW, GW});
    for (size_t _68 = 0; _68 < _67.n(); _68++) {
      Num gz = _67.v()[_68];
      Num dz = b->z - gz;
      Num d = hypot_(dx, dz);
      if ((d < r) && (b->y < GH + .1)) {
        Num nx = dx / d;
        Num nz = dz / d;
        Num vn = b->vx * nx + b->vz * nz;
        if (vn < 0.) {
          b->vx -= 1.65 * vn * nx;
          b->vz -= 1.65 * vn * nz;
          b->x = gx + nx * r;
          b->z = gz + nz * r;
          this->hitPost();
        }
      }
    }
  }
  Num dy = b->y - GH;
  Num d = hypot_(dx, dy);
  if ((d < r) && (fabs(b->z) < GW)) {
    Num nx = dx / d;
    Num ny = dy / d;
    Num vn = b->vx * nx + b->vy * ny;
    if (vn < 0.) {
      b->vx -= 1.65 * vn * nx;
      b->vy -= 1.65 * vn * ny;
      b->x = gx + nx * r;
      b->y = GH + ny * r;
      this->hitPost();
    }
  }
  return false;
}
void Match::hitPost() {
  Ref<Ent> b = this->ball;
  b->kick++;
  b->kind = s_loose;
  b->shotOn = Bool(false);
  this->on(s_post, nullptr);
}
Num Match::lines(Num k) {
  if (isU(k)) k = 1. / 240.;
  Ref<Ent> b = this->ball;
  if (this->state != s_play) { return this->net(k); }
  Num ax = fabs(b->x);
  Num az = fabs(b->z);
  if (tr(this->cfg->solo) && ((ax > PL + BR) || (az > PW + BR))) {
    this->soloEnd(Bool(((ax > PL + BR) && (az < GW)) && (b->y < GH)));
    return true;
  }
  if (((ax > PL + BR) && (az < GW)) && (b->y < GH)) {
    this->goal(((b->x > 0.) ? 1. : -1.));
    return true;
  }
  if (az > PW + BR) {
    Num t = 1. - b->lastTeam;
    this->dead(s_throw, t, clamp(b->x, -51., 51.), sign_(b->z) * PW, und<Ref<Info>>());
    return true;
  }
  if (ax > PL + BR) {
    Num side = sign_(b->x);
    Num dfn = ((this->dir[0] == -side) ? 0. : 1.);
    if (b->lastTeam == dfn) {
      this->stats[1. - dfn]->corner++;
      this->dead(s_corner, 1. - dfn, side * (PL - .3),
                 sign_(({
                   Num _70 = b->z;
                   tr(_70) ? _70 : 1.;
                 })) *
                     (PW - .3),
                 und<Ref<Info>>());
    } else {
      this->dead(s_goalkick, dfn, side * (PL - 5.5),
                 sign_(({
                   Num _71 = b->z;
                   tr(_71) ? _71 : 1.;
                 })) *
                     5.,
                 und<Ref<Info>>());
    }
    return true;
  }
  return false;
}
/* الشبكة من الخارج: كرة تمر بجانب القائم أو فوق العارضة تصطدم بها ولا تخترقها. من جهة الملعب (واللعب متوقف) تدخل وتمسكها الشبكة*/
void Match::netOut() {
  Ref<Ent> b = this->ball;
  Ref<Net> N = CFG->ball->net;
  Num s = sign_(b->x);
  Num ax = fabs(b->x);
  if ((((tr(b->inNet) || (ax <= PL)) || (ax >= PL + N->depth + BR)) || (fabs(b->z) >= GW + BR)) || (b->y >= GH + BR)) { return; }
  Num zs = ({
    Num _72 = sign_(b->z);
    tr(_72) ? _72 : 1.;
  });
  Arr<Num> F = Arr<Arr<Num>>({Arr<Num>({ax - PL, -b->vx * s}), Arr<Num>({PL + N->depth + BR - ax, b->vx * s}),
                              Arr<Num>({GW + BR - fabs(b->z), b->vz * zs}), Arr<Num>({GH + BR - b->y, b->vy})})
                   .template map<Num>([&](Arr<Num> _p0) -> Num {
                     Num d = _p0[0];
                     Num v = _p0[1];
                     return ((v < 0.) ? d : 9.);
                   });
  Num k = F.indexOf(minA(F));
  if (F[k] > 8.) { return; }
  if (k == 0.) {
    b->inNet = Bool(true);
    return;
  }
  Num v = ((k == 1.) ? fabs(b->vx) : ((k == 2.) ? fabs(b->vz) : fabs(b->vy)));
  if (v > 3.) {
    this->on(s_net, ({
               auto _o74 = mk<Ev>();
               _o74->z = b->z;
               _o74->y = b->y;
               _o74->sd = s;
               _o74->vel = v;
               _o74;
             }));
  }
  if (k == 1.) {
    b->x = s * (PL + N->depth + BR);
    b->vx *= -N->give;
    b->vz *= .7;
  } else if (k == 2.) {
    b->z = zs * (GW + BR);
    b->vz *= -N->give;
    b->vx *= .7;
  } else {
    b->y = GH + BR;
    b->vy *= -N->give;
    b->vx *= .8;
    b->vz *= .8;
  }
}
/* الشبكة من الداخل قماش مشدود: تتمدد مع الكرة وتبطئها، ثم تردّها ببطء فتسقط داخل المرمى. d كم دخلت الكرة في القماش*/
Num Match::net(Num k) {
  if (isU(k)) k = 1. / 240.;
  this->netOut();
  Ref<Ent> b = this->ball;
  Ref<Net> N = CFG->ball->net;
  Num ax = fabs(b->x);
  Num s = sign_(b->x);
  b->stretch = 0.;
  if ((tr(b->inNet) && (ax > PL)) && (ax < PL + 4.5)) {
    Num zs = ({
      Num _75 = sign_(b->z);
      tr(_75) ? _75 : 1.;
    });
    Num back = ax + BR - PL - N->depth;
    Num wide = fabs(b->z) + BR - GW;
    Num top = b->y + BR - GH;
    if (back > 0.) {
      if (!tr(b->netK) || (b->netK != b->kick)) {
        b->netK = b->kick;
        Num v = fabs(b->vx);
        if (v > 4.) {
          this->on(s_net, ({
                     auto _o77 = mk<Ev>();
                     _o77->z = b->z;
                     _o77->y = b->y;
                     _o77->sd = s;
                     _o77->vel = v;
                     _o77;
                   }));
        }
      }
      Num v = b->vx * s;
      Num q = this->cloth(back, v, k);
      b->vx = s * q;
      Num f = exp_(-N->rub * k);
      b->vz *= f;
      b->vy *= f;
      b->stretch = back;
      if (back > N->max) {
        b->x = s * (PL + N->depth + N->max - BR);
        if (b->vx * s > 0.) { b->vx = 0.; }
      }
    }
    if (wide > 0.) {
      b->vz = zs * this->cloth(wide, b->vz * zs, k);
      b->vx *= exp_(-N->rub * .5 * k);
      if (wide > N->max * .6) {
        b->z = zs * (GW - BR + N->max * .6);
        if (b->vz * zs > 0.) { b->vz = 0.; }
      }
    }
    if (top > 0.) {
      b->vy = this->cloth(top, b->vy, k);
      b->vx *= exp_(-N->rub * .5 * k);
      if (top > N->max * .5) {
        b->y = GH - BR + N->max * .5;
        if (b->vy > 0.) { b->vy = 0.; }
      }
    }
  } else if ((ax > PL + 5.) || (fabs(b->z) > PW + 4.)) {
    b->vx *= -.2;
    b->vz *= -.2;
    b->x = clamp(b->x, -PL - 5., PL + 5.);
    b->z = clamp(b->z, -PW - 4., PW + 4.);
  }
  return false;
}
/* نابض القماش: قاسٍ وهو يتمدد، رخو وهو يعود*/
Num Match::cloth(Num d, Num v, Num k) {
  Ref<Net> N = CFG->ball->net;
  return ((v > 0.) ? max_(-.5, v - (N->stiff * d + N->damp * v) * k) : v - (N->back * d + N->slow * v) * k);
}
/* تسديدة نحو المرمى لمسها الحارس أو مدافع ثم دخلت: الهدف لمن سددها. والهدف العكسي لكرة لم تكن ذاهبة إلى المرمى*/
void Match::goal(Num side) {
  Ref<Ent> b = this->ball;
  Num t = ((this->dir[0] == side) ? 0. : 1.);
  this->score.w(t)++;
  Ref<Ent> p = b->last;
  Bool og = Bool(false);
  b->inNet = Bool(true);
  Ref<ShotBy> sh = this->shotBy;
  Ref<ShotBy> hit = (((tr(sh) && (sh->p->team == t)) && (this->t - sh->t < CFG->rules->ownGoal)) ? sh : und<Ref<ShotBy>>());
  if (p->team != t) {
    if (tr(hit) && tr(hit->on)) {
      if (tr(hit->saved)) { this->stats[p->team]->save--; } /* لمسها ولم يمنعها: ليس تصدياً */
      p = hit->p;
    } else {
      og = Bool(true);
    }
  }
  if (!tr(og) && !(tr(hit) && tr(hit->on))) {
    Ref<Stat> S = this->stats[t];
    S->on++;
    if (!tr(hit)) { S->shots++; }
  }
  this->shotBy = und<Ref<ShotBy>>();
  Ref<Goal> g = ({
    auto _o78 = mk<Goal>();
    _o78->team = t;
    _o78->p = p;
    _o78->og = og;
    _o78->min = min_(this->get_cap(), floor(this->get_min()) + 1.);
    _o78->plus = max_(0., floor(this->get_min()) + 1. - this->get_cap());
    _o78->assist = ({
      Ref<Ent> _79 = (!tr(og) ? p->assist : und<Ref<Ent>>());
      tr(_79) ? _79 : und<Ref<Ent>>();
    });
    _o78;
  });
  this->goals.push(g);
  this->gl = g;
  this->lost += CFG->rules->lost->goal;
  this->advEnd();
  this->setState(s_goal);
  this->free();
  this->signal(3., atan2_(-this->ref->x, -this->ref->z));
  this->on(s_goal, ({
             auto _80 = mk<Ev>();
             _80->e_goal = g;
             _80;
           }));
}
void Match::party(Num h) {
  Ref<Ent> b = this->ball;
  Ref<Goal> g = this->gl;
  Num s = this->dir[g->team];
  stepBall(b, h, ({
             auto _o81 = mk<StepBall>();
             _o81->bounce = [=, this]() mutable -> void {};
             _o81->sub = [=, this](Num k) mutable -> Num { return this->net(k); };
             _o81;
           }));
  {
    auto _82 = this->pl;
    for (size_t _83 = 0; _83 < _82.n(); _83++) {
      Ref<Ent> p = _82.v()[_83];
      if (tr(p->off)) { continue; }
      if ((p->an == 3.) && (p->at < 1.2)) {
        this->move(p, h);
        continue;
      }
      if ((p->team == g->team) && tr(p->i)) {
        Num T = this->st;
        Bool me = Bool(p == g->p);
        Num d = (tr(me) ? 0. : hypot_(p->x - g->p->x, p->z - g->p->z));
        if (tr(me)) {
          if (isU(g->style)) { g->style = (Num)i32(rand_() * 11.); }
          Num run = ((fmod(g->style, 4.) == 1.) ? 1. : ((fmod(g->style, 3.) == 0.) ? 6. : 2.));
          Num end = Arr<Num>({0., 1., 4., 3., 0., 7., 8., 9., 3., 10., 3.})[g->style];
          Bool slide = Bool(((g->style == 0.) || (g->style == 4.)) || (g->style == 10.));
          if ((p->an != 15.) && !((!tr(slide) && (g->style > 1.)) && (T > 2.1))) {
            this->go(p, 47. * s, 29., 7., 1.5);
          } else {
            p->ws = 0.;
          } /* نحو الزاوية القريبة من الكاميرا: يُرى وجهه لا ظهره */
          if (((T > .45) && (p->an != 5.)) && (p->an != 15.)) {
            this->anim(p, 5., und<Num>());
            p->mv = run;
          }
          if ((T > 1.9) && !tr(g->fin)) {
            if (tr(slide)) {
              if (p->sp > 4.) {
                g->fin = 1.;
                this->anim(p, 15., und<Num>());
                p->mv = (tr(g->style) ? 1. : 0.);
                p->face = p->rot;
              }
            } else if ((g->style > 1.) && (T > 2.1)) {
              g->fin = 1.;
              this->anim(p, 5., und<Num>());
              p->mv = end;
              p->face = atan2_(-p->x * .1, 1.);
              p->faceT = 1.;
            }
          }
        } else if (tr(g->og) || (d > 45.)) {
          p->ws = 0.;
        } else if (g->style > 8.) { /* عناق جماعي حول الهدّاف، أو كومة فوقه وهو على بطنه */
          Bool pile = Bool(g->style > 9.);
          Num a = p->i * 2.4 + 1.;
          Num r = (tr(pile) ? .28 : .8);
          Bool on = Bool(tr(g->fin) && (d < (tr(pile) ? 1.5 : 1.35)));
          this->go(p, g->p->x + sin_(a) * r, g->p->z + cos_(a) * r, 6.6, .12);
          if (tr(on)) {
            p->face = (tr(pile) ? g->p->rot + (tr(fmod(p->i, 2.)) ? .5 : -.5) * (1. + (fmod(p->i, 3.))) : atan2_(g->p->x - p->x, g->p->z - p->z));
            p->faceT = 2.;
            if (tr(pile)) { p->ws *= .5; }
          }
          Num mv = (tr(on) ? (tr(pile) ? ((fmod(p->i, 3.) < 2.) ? 11. : 5.) : 10.) : (tr(fmod(p->i, 2.)) ? 6. : 2.));
          if ((T > .35 + (fmod(p->id * 7., 6.)) * .3) && ((p->an != 5.) || ((p->mv != mv) && (p->mv != 11.)))) {
            this->anim(p, 5., und<Num>());
            p->mv = mv;
          }
        } else {
          this->go(p, g->p->x - s * 1.5 + sin_(p->id * 1.9) * 1.7, g->p->z + cos_(p->id * 1.9) * 1.7, 6.6, .9);
          if (((T > .35 + (fmod(p->id * 7., 6.)) * .3) && ((d < 3.) || (fmod(p->id + this->goals.len(), 5.) > 1.))) &&
              ((p->an != 5.) || (((((p->mv == 1.) || (p->mv == 2.)) || (p->mv == 6.)) && (d < 3.)) && (p->sp < 1.5)))) {
            this->anim(p, 5., und<Num>());
            Num his = ((fmod(g->style, 4.) == 1.) ? 1. : ((fmod(g->style, 3.) == 0.) ? 6. : 2.));
            Arr<Num> L3 = Arr<Num>({2., 6., 1.});
            Num n3 = fmod(p->id + this->goals.len(), 3.);
            p->mv = ((d > 3.) ? ((L3[n3] == his) ? L3[fmod(n3 + 1., 3.)] : L3[n3])
                              : Arr<Num>({0., 7., 8., 5., 9.})[fmod(p->id * 3. + this->goals.len(), 5.)]);
            if (d < 3.) {
              p->face = atan2_(g->p->x - p->x, g->p->z - p->z);
              p->faceT = 2.;
            }
          }
        }
      } else if (p->team != g->team) { /* الفريق الذي تلقى الهدف: صدمة بحركة واحدة، ثم يمشي ببطء عائداً إلى نصفه */
        Num T = this->st;
        Num w = .45 + (fmod(p->id * 7., 5.)) * .16;
        Num e = w + 1.9 + (fmod(p->id * 3., 4.)) * .45;
        Num u = -this->dir[p->team];
        p->ws = 0.; /* لا يقف وسط من يحتفلون: يبتعد عن الهدّاف */
        Num hx = p->x - g->p->x;
        Num hz = p->z - g->p->z;
        Num hd = ({
          Num _84 = hypot_(hx, hz);
          tr(_84) ? _84 : 1.;
        });
        if ((((tr(p->i) && (hd < 8.)) && (T > .4)) && (p->an != 9.)) && (p->an != 2.)) {
          if (p->an == 11.) {
            p->an = 0.;
            p->at = 0.;
          }
          this->go(p, p->x + hx / hd * 4. + u * 1.5, p->z + hz / hd * 4., 2.4, .3);
          this->move(p, h);
          continue;
        }
        if (p->i == 2. + (fmod(this->goals.len(), 3.))) { /* هذا تقترب منه الكاميرا: لا يصدّق، ثم يداه على رأسه، ثم على خصره */
          if (((T > .7) && (T < 3.7)) && (p->an == 0.)) {
            this->anim(p, 11., und<Num>());
            p->mv = 0.;
          } else if (((T > 3.7) && (T < 5.5)) && (p->mv != 1.)) {
            this->anim(p, 11., und<Num>());
            p->mv = 1.;
          } else if ((T > 5.5) && (p->an == 0.)) {
            this->anim(p, 11., und<Num>());
            p->mv = 4.;
          }
          this->move(p, h);
          continue;
        }
        if (((T > w) && (T < w + .7)) && (p->an == 0.)) {
          this->anim(p, 11., und<Num>());
          p->mv = Arr<Num>({1., 4., 1., 5., 0., 4.})[fmod(p->id + this->goals.len(), 6.)];
        }
        if (((T > e) && tr(p->i)) && ((p->an == 11.) || (p->an == 0.))) {
          if ((p->an == 11.) && (p->at < 90.)) {
            p->an = 0.;
            p->at = 0.;
          }
          this->go(p, u * (-(6. + (fmod(p->id * 5., 7.)) * 3.)), p->z * .8, 1.25 + (fmod(p->id, 3.)) * .15, 1.);
        }
      } else {
        p->ws = 0.;
      }
      this->move(p, h);
    }
  }
  if (!(g->style > 8.)) { this->apart(h); }
  if (this->st > 6.8) {
    this->setState(s_goaldone);
    b->inNet = Bool(false);
    this->on(s_goalDone, ({
               auto _85 = mk<Ev>();
               _85->e_goalDone = g;
               _85;
             }));
  }
}
void Match::afterGoal() {
  this->ball->inNet = Bool(false);
  if (this->t >= this->get_len() + this->get_extra()) {
    this->endHalf();
  } else {
    this->kickoff(1. - this->gl->team);
  }
}
void Match::doSet(Num h) {
  Ref<SetPiece> S = this->sp;
  Ref<Ent> p = S->taker;
  Ref<Ent> b = this->ball;
  {
    auto _86 = this->pl;
    for (size_t _87 = 0; _87 < _86.n(); _87++) {
      Ref<Ent> q = _86.v()[_87];
      if (!tr(q->off) && (q != p)) {
        if (tr(S->quick)) {
          auto _88 = this->anchor(q, Bool(q->team == S->team));
          Num ax = _88[0];
          Num az = _88[1];
          q->look = Bool(q->team != S->team);
          this->go(q, (tr(q->i) ? ax : -this->dir[q->team] * 50.), (tr(q->i) ? az : 0.), 5.2, 1.5);
        } else {
          q->ws = 0.;
        }
        this->move(q, h);
      }
    }
  }
  if (S->type != s_kickoff) { this->apart(h); }
  Bool user = this->hum(S->team);
  Ref<Inp> I_ = this->U[S->team]->inp; /* الحرة القريبة: التصويب هادئ، يميناً ويساراً، لأن الكاميرا خلف اللاعب */
  if (tr(user) && (I_->mag > .25)) {
    Num q = angd(atan2_(I_->x, I_->z), S->aim);
    S->aim +=
        (((S->type == s_freekick) && (hypot_(PL * this->dir[S->team] - b->x, b->z) < 38.)) ? sin_(q) * I_->mag * .55 * h : clamp(q, -4. * h, 4. * h));
  }
  if (tr(S->re) && tr(S->re.len())) {
    S->re = S->re.filter([&](Tup<Ref<Ent>, Num, Num> _p0) -> Bool {
      Ref<Ent> q = _p0->_0;
      Num mv = _p0->_1;
      Num t = _p0->_2;
      if (this->st < t) { return Bool(true); }
      if (!tr(S->quick)) { this->react(q, mv); }
      return Bool(false);
    });
  }
  if (S->type == s_corner) { p->call = (((this->st > .2) && (this->st < 1.1)) ? 1. : 0.); } /* يرفع ذراعه قبل الركنية */
  p->rot = S->aim;
  p->vx = (p->vz = (p->sp = 0.));
  if (S->type == s_throw) {
    if (tr(this->throwIn(S, p, h))) { return; }
  } else if (S->type != s_kickoff) { /* يقف خلف الكرة بخطوتين، ثم يجري إليها ويضربها وقدمه عندها */
    Ref<RunUp> R = CFG->rules->runUp;
    Ref<Go> G = S->go;
    Num u = (tr(G) ? min_(1., G->t / R->t) : 0.);
    Num w = u * u * (1.6 - .6 * u);
    Num d = R->back + (R->near - R->back) * w;
    if (tr(G) && !isU(G->dir)) { S->aim += clamp(angd(G->dir, S->aim), -5. * h, 5. * h); }
    p->x = b->x - sin_(S->aim) * d - cos_(S->aim) * .12 * p->foot;
    p->z = b->z - cos_(S->aim) * d + sin_(S->aim) * .12 * p->foot;
    if (tr(G)) {
      G->t += h;
      p->sp = (R->back - R->near) / R->t * (3.2 * u - 1.8 * u * u);
      p->vx = sin_(S->aim) * p->sp;
      p->vz = cos_(S->aim) * p->sp;
      p->ph += p->sp * h * 6.2832 / STRIDE(p->sp);
      Num left = R->t - G->t;
      if ((left < HIT[G->mv]) && (p->an != 1.)) {
        this->anim(p, 1., p->foot);
        p->mv = G->mv;
        p->at = HIT[G->mv] - left;
      } else if (p->an == 1.) {
        p->at += h;
      }
      if (left > 0.) { return; }
      p->at = HIT[G->mv];
      p->wound = Bool(true);
      S->go = und<Ref<Go>>();
      G->fn();
      p->wound = Bool(false);
      return;
    }
  }
  if (tr(user) && ((this->st < 14.) || tr(this->cfg->drill))) { return; }
  if (this->st < S->wait) { return; }
  Num s = this->dir[p->team];
  Arr<Ref<Ent>> mine = this->act(p->team);
  Arr<Ref<Ent>> foes = this->act(1. - p->team);
  Num dg = hypot_(PL * s - b->x, b->z);
  if (S->type == s_corner) {
    Arr<Ref<Ent>> m = mine.filter([&](Ref<Ent> q) -> Bool { return Bool((q != p) && (q->x * s > 38.)); });
    Ref<Ent> q = m[(Num)i32(rand_() * m.len())];
    this->runUp(
        2.,
        [=, this]() mutable -> Num {
          this->passTo(p, ({
                         Ref<Ent> _89 = q;
                         tr(_89) ? _89 : und<Ref<Ent>>();
                       }),
                       s_lob, s, 0., 25., und<Bool>(), und<Str>(), und<Ref<PassTo>>());
          return und<Num>();
        },
        (tr(q) ? atan2_(q->x - b->x, q->z - b->z) : 0.));
    return;
  }
  if ((S->type == s_freekick) && (dg < 30.)) {
    this->runUp(
        1.,
        [=, this]() mutable -> Num {
          this->shoot(p, clamp(.5 + dg * .006 + rnd(-.06, .08), .4, .8), ((rand_() < .5) ? -1. : 1.) * rnd(.6, .95), und<Str>(), und<Str>(),
                      und<Num>());
          return und<Num>();
        },
        atan2_(PL * s - b->x, -b->z));
    return;
  }
  if (S->type == s_goalkick) {
    this->runUp(
        2.,
        [=, this]() mutable -> Num {
          this->keepThrow(p);
          return und<Num>();
        },
        und<Num>());
    return;
  }
  Arr<Tup<Ref<Ent>, Num>> c =
      mine.filter([&](Ref<Ent> q) -> Bool {
            return Bool((((q != p) && tr(q->i)) && (hypot_(q->x - b->x, q->z - b->z) > 4.)) &&
                        (hypot_(q->x - b->x, q->z - b->z) < ((S->type == s_throw) ? 20. : 30.)));
          })
          .template map<Tup<Ref<Ent>, Num>>([&](Ref<Ent> q) -> Tup<Ref<Ent>, Num> {
            return ({
              auto _90 = mk<TupO<Ref<Ent>, Num>>();
              _90->_0 = q;
              _90->_1 = this->near(q->x, q->z, foes, und<Ref<Ent>>())->_1 - fabs(hypot_(q->x - b->x, q->z - b->z) - 12.) * .25 + rnd(0., 2.);
              _90;
            });
          })
          .sort([&](Tup<Ref<Ent>, Num> a, Tup<Ref<Ent>, Num> z) -> Num { return z->_1 - a->_1; });
  Ref<Ent> q = (tr(c[0]) ? c[0]->_0 : mine[5]);
  this->runUp(
      0.,
      [=, this]() mutable -> Num {
        this->passTo(p, q, s_pass, und<Num>(), und<Num>(), und<Num>(), und<Bool>(), und<Str>(), und<Ref<PassTo>>());
        return und<Num>();
      },
      atan2_(q->x - b->x, q->z - b->z));
}
/* ركلة ثابتة: خطوات الاقتراب ثم الضربة. التماس وضربة البداية فوريان*/
/* رمية التماس: يقف خلف الخط والكرة أمام صدره، ثم يخطو إلى الخط وهو يرفعها خلف رأسه، يتقوس ظهره، ويرميها بجسمه كله. الكرة في يديه حتى لحظة الإفلات.
 * at: من 90 الرفع، ومن 98 الرمي*/
Bool Match::throwIn(Ref<SetPiece> S, Ref<Ent> p, Num h) {
  Ref<Ent> b = this->ball;
  Ref<Throw> T = CFG->rules->throw_;
  Ref<Go> G = S->go;
  Num s = ({
    Num _91 = sign_(b->z);
    tr(_91) ? _91 : 1.;
  });
  Num t = (tr(G) ? G->t : 0.);
  if (isU(S->x0)) { S->x0 = p->x; }
  if (tr(G)) {
    if (!isU(G->dir)) { S->aim += clamp(angd(G->dir, S->aim), -7. * h, 7. * h); }
    G->t += h;
  }
  Num u = clamp(t / T->run, 0., 1.);
  Num d = T->back * (1. - u * u * (3. - 2. * u));
  Num sn = sin_(S->aim);
  Num cs = cos_(S->aim);
  p->rot = S->aim;
  p->x = S->x0 - sn * d;
  p->z = s * max_(PW + .25, fabs(s * (PW + .25) - cs * d));
  p->sp = (tr(G) ? T->back / T->run * 6. * u * (1. - u) : 0.);
  p->vx = sn * p->sp;
  p->vz = cs * p->sp;
  p->ph += p->sp * h * 6.2832 / STRIDE(p->sp);
  p->an = 6.;
  p->at = (!tr(G) ? 0. : ((t < T->run) ? 90. + t : 98. + t - T->run));
  auto _92 = throwPath((!tr(G) ? 0. : ((t < T->run) ? u : 1. + (t - T->run) / T->whip)));
  Num f = _92[0];
  Num y = _92[1];
  Num in0 = clamp((t - T->run) / T->whip, 0., 1.);
  b->x = p->x + sn * f;
  b->z = p->z + cs * f;
  if (fabs(b->z) > PW) { b->z += (s * PW - b->z) * in0; }
  b->y = y;
  b->vx = (b->vy = (b->vz = 0.));
  if (!tr(G)) { return Bool(false); }
  if (t < T->run + T->whip) { return Bool(true); }
  S->go = und<Ref<Go>>();
  G->fn();
  return Bool(true);
}
void Match::runUp(Num mv, Fun<Num()> fn, Num dir) {
  Ref<SetPiece> S = this->sp;
  if (S->type == s_kickoff) {
    fn();
    return;
  }
  if (!tr(S->go)) {
    S->go = ({
      auto _o93 = mk<Go>();
      _o93->t = 0.;
      _o93->mv = mv;
      _o93->fn = fn;
      _o93->dir = dir;
      _o93;
    });
  }
}
void Match::startShootout() {
  this->pens = ({
    auto _o94 = mk<Pens>();
    _o94->r = Arr<Arr<Num>>({Arr<Num>({}), Arr<Num>({})});
    _o94->turn = ((rand_() < .5) ? 0. : 1.);
    _o94->n = Arr<Num>({0., 0.});
    _o94->over = Bool(false);
    _o94;
  });
  this->dir = Arr<Num>({1., 1.});
  this->nextPen();
}
void Match::nextPen() {
  Ref<Pens> P = this->pens;
  this->startPen(P->turn, Bool(true));
}
void Match::startPen(Num team, Bool so) {
  Num s = (tr(so) ? 1. : this->dir[team]);
  Num o = 1. - team;
  Arr<Ref<Ent>> all = this->field(team).sort([&](Ref<Ent> a, Ref<Ent> b) -> Num { return b->sho - a->sho; });
  Ref<Ent> k = (tr(so) ? all[fmod(this->pens->n[team], all.len())] : all[0]);
  Ref<Ent> gk = this->gkOf(o);
  if (tr(so)) {
    this->dir = Arr<Num>({0., 0.});
    this->dir.w(team) = 1.;
    this->dir.w(o) = -1.;
  }
  this->resetBall((PL - 11.) * s, 0.);
  Num i = 0.;
  {
    auto _95 = this->pl;
    for (size_t _96 = 0; _96 < _95.n(); _96++) {
      Ref<Ent> p = _95.v()[_96];
      if ((!tr(p->off) && (p != k)) && (p != gk)) {
        if (tr(so)) {
          this->place(p, 2. + (fmod(p->i, 3.)) * .4, (tr(p->team) ? 1. : -1.) * (2. + p->i * 1.05), M_PI / 2.);
        } else if (!tr(p->i)) {
          this->place(p, -48. * s, 0., und<Num>());
        } else {
          this->place(p, (33. - (fmod(i, 3.))) * s, -15. + (fmod(i * 7., 31.)), 0.);
          i++;
        }
        p->rot = M_PI / 2. * s;
      }
    }
  }
  this->place(k, (PL - 11. - 3.2) * s, .9, M_PI / 2. * s);
  this->place(gk, (PL - .25) * s, 0., -M_PI / 2. * s);
  this->pen = ({
    auto _o97 = mk<Pen>();
    _o97->team = team;
    _o97->so = so;
    _o97->k = k;
    _o97->gk = gk;
    _o97->s = s;
    _o97->ph = s_aim;
    _o97->t = 0.;
    _o97->az = 0.;
    _o97->ay = .8;
    _o97->wait = rnd(1.3, 2.4);
    _o97->human = this->hum(team);
    _o97->keep = this->hum(o);
    _o97->res = und<Str>();
    _o97;
  });
  if (tr(this->hum(team))) { this->U[team]->ctl = k; }
  if (tr(this->hum(o))) { this->U[o]->ctl = gk; }
  this->ball->lastTeam = team;
  this->setState(s_pen);
  this->on(s_pen, ({
             auto _98 = mk<Ev>();
             _98->e_pen = this->pen;
             _98;
           }));
}
void Match::penCmd(Str a, Num pow, Num t, Str mod) {
  if (isU(mod)) mod = sE;
  Ref<Pen> P = this->pen;
  if ((((a == s_shoot) && tr(P->human)) && (P->team == t)) && (P->ph == s_aim)) {
    P->pow = pow;
    P->mod = (tr(TUNE->pen[mod]) ? mod : sE);
    P->ph = s_run;
    P->t = 0.;
  }
}
void Match::doPen(Num h) {
  Ref<Pen> P = this->pen;
  Ref<Ent> b = this->ball;
  Ref<Ent> k = P->k;
  Ref<Ent> gk = P->gk;
  Num s = P->s;
  P->t += h;
  if (P->ph == s_aim) {
    if (tr(P->human)) {
      Ref<Inp> I_ = this->U[P->team]->inp;
      P->az = clamp(P->az + I_->sx * 5.5 * h, -4., 4.);
      P->ay = clamp(P->ay - I_->sy * 3.2 * h, .15, 2.7);
      if ((P->t > 15.) && !tr(this->cfg->drill)) {
        P->pow = .5;
        P->ph = s_run;
        P->t = 0.;
      }
    } else if (P->t > P->wait) {
      P->az = ((rand_() < .5) ? -1. : 1.) * rnd(1.2, 3.3);
      P->ay = ((rand_() < .6) ? rnd(.2, .7) : rnd(1., 2.1));
      P->pow = rnd(.45, .8);
      P->ph = s_run;
      P->t = 0.;
    }
  } else if (P->ph == s_run) {
    Num tx = b->x - .45 * s;
    k->wx = s;
    k->wz = -.25 * sign_(k->z);
    this->setv(k, tx - k->x, .12 - k->z, 5.6);
    if ((fabs(k->x - tx) < .35) || (P->t > 1.2)) { this->penKick(); }
  } else {
    if (P->ph == s_fly) {
      this->penFly(h);
    } else {
      stepBall(b, h, ({
                 auto _o99 = mk<StepBall>();
                 _o99->bounce = [=, this]() mutable -> void {};
                 _o99->sub = [=, this](Num k) mutable -> Num { return this->net(k); };
                 _o99;
               }));
    }
    k->ws = 0.;
    if ((tr(P->so) && (P->ph == s_done)) && (P->t > 2.2)) {
      this->penNext();
      return;
    }
  } /* في المباراة: penOpen أعادت اللعب، حتى لو ارتدت الكرة من القائم */
  if (this->state != s_pen) { return; }
  {
    auto _100 = this->pl;
    for (size_t _101 = 0; _101 < _100.n(); _101++) {
      Ref<Ent> p = _100.v()[_101];
      if (!tr(p->off)) {
        if (p != k) { p->ws = 0.; }
        Num r = p->rot;
        this->move(p, h);
        if ((p == gk) && (P->ph != s_done)) { p->rot = -M_PI / 2. * s; }
        if ((p != k) && (p != gk)) { p->rot = r; }
      }
    }
  }
  if ((P->ph == s_aim) || (P->ph == s_run)) { gk->z = sin_(P->t * 2.2) * .22; }
}
void Match::penKick() {
  Ref<Pen> P = this->pen;
  Ref<Ent> b = this->ball;
  Ref<Ent> k = P->k;
  Ref<Ent> gk = P->gk;
  Num s = P->s;
  Ref<Pen2> M = TUNE->pen[P->mod];
  Num e = (1.15 - k->sho) * ((P->pow > .88) ? 2.4 : 1.) * (tr(P->human) ? .8 : 1.) * (tr(M) ? M->err : 1.);
  Num side = s;
  Num z = P->az * side + gauss() * e;
  Num y = max_(.12, ((P->mod == s_low) ? .14 : ((P->mod == s_chip) ? 1.35 : P->ay)) + gauss() * e * .6 + ((P->pow > .88) ? rnd(0., 1.5) : 0.));
  Num v = (15. + 13. * P->pow) * (tr(M) ? M->v : 1.);
  Num d = hypot_(11., z);
  this->anim(k, 1., und<Num>());
  k->kd = ((P->mod == s_low) ? 2. : ((P->mod == s_power) ? 3. : ((P->mod == s_curve) ? 1. : 0.)));
  {
    auto _102 = ((P->mod == s_chip) ? loftBall(b, PL * s, y, z, 1.05, 6., und<Num>()) : aimBall(b, PL * s, y, z, v, 6., 0.));
    b->vx = _102[0];
    b->vy = _102[1];
    b->vz = _102[2];
  }
  ({
    auto _103 = b;
    if (auto _m = spinOf(b->vx, b->vz, 6., 0.)) _103->merge(*_m);
    _103;
  });
  b->knuck = 0.;
  b->last = k;
  b->lastTeam = k->team;
  b->kick++;
  b->kind = s_shot;
  P->ph = s_fly;
  P->t = 0.;
  k->assist = und<Ref<Ent>>();
  this->stats[k->team]->shots++;
  this->shotBy = ({
    auto _o104 = mk<ShotBy>();
    _o104->p = k;
    _o104->on = Bool((fabs(z) < GW) && (y < GH));
    _o104->t = this->t;
    _o104;
  });
  if (tr(this->shotBy->on)) { this->stats[k->team]->on++; }
  this->on(s_kick, ({
             auto _o106 = mk<Ev>();
             _o106->p = k;
             _o106->kind = s_shot;
             _o106->pow = v;
             _o106;
           }));
  Num dz = und<Num>();
  Num dy = und<Num>();
  if (tr(P->keep)) {
    Ref<Inp> I_ = this->U[gk->team]->inp;
    Num ix = I_->sx;
    dz = ((fabs(ix) < .3) ? 0. : sign_(ix) * (-s) * 2.3 * (-1.));
    dy = ((I_->sy < -.35) ? 1.8 : .6);
  } else {
    Num lv = Arr<Num>({.14, .24, .33, .4})[this->cfg->diff];
    Bool ok = Bool(rand_() < lv);
    dz = (tr(ok) ? clamp(z, -2.7, 2.7) : Arr<Num>({-2.3, 0., 2.3})[(Num)i32(rand_() * 3.)]);
    dy = (tr(ok) ? y : 1.);
  }
  P->dz = dz;
  if (fabs(dz) > .4) { this->dive(gk, dz, dy, .42); }
}
void Match::penFly(Num h) {
  Ref<Pen> P = this->pen;
  Ref<Ent> b = this->ball;
  Ref<Ent> gk = P->gk;
  Num s = P->s;
  Str out = und<Str>();
  stepBall(b, h, ({
             auto _o107 = mk<StepBall>();
             _o107->bounce = [&]() -> void {};
             _o107->sub = [&](Num) -> Num {
               this->frame();
               Num dx = b->x - gk->x;
               Num sp = hypot_(b->vx, b->vz);
               if (!tr(P->tested) && (fabs(dx) < .4)) {
                 P->tested = Bool(true);
                 Num dz = ((gk->an == 3.) ? this->gap(gk, b->z - gk->z, b->y) + .15 : fabs(b->z - gk->z));
                 Num R = .8;
                 Bool hi = Bool((gk->an == 3.) && (fabs(b->y - gk->dive->y) > 1.25));
                 if ((((dz < R) && !tr(hi)) && (b->y < 2.4)) && (rand_() < clamp(1.1 - (sp - 15.) * .03, .35, .95) * (1. - .42 * dz / R))) {
                   out = s_save;
                   b->vx = -s * rnd(3., 6.);
                   b->vz = sign_(({
                             Num _108 = b->z - gk->z;
                             tr(_108) ? _108 : 1.;
                           })) *
                           rnd(3., 7.);
                   b->vy = rnd(1., 3.);
                   b->last = gk;
                   b->lastTeam = gk->team;
                   return true;
                 }
               }
               if (b->x * s > PL + BR) {
                 out = (((fabs(b->z) < GW) && (b->y < GH)) ? s_goal : s_miss);
                 return true;
               }
               return false;
             };
             _o107;
           }));
  if (!tr(out) && (P->t > 2.2)) { out = s_miss; }
  if (!tr(out)) {
    if ((!tr(P->so) && (P->t > .3)) && (b->vx * s < 0.)) {
      P->ph = s_done;
      this->penOpen();
    }
    return;
  }
  P->res = out;
  P->ph = s_done;
  P->t = 0.;
  if (out == s_save) {
    this->stats[gk->team]->save++;
    this->on(s_save, ({
               auto _109 = mk<Ev>();
               _109->e_save = gk;
               _109;
             }));
  }
  if (tr(P->so)) {
    if (out == s_goal) { b->inNet = Bool(true); }
    this->pens->r[P->team].push(((out == s_goal) ? 1. : 0.));
    this->pens->n.w(P->team)++;
    this->on(s_penRes, ({
               auto _o111 = mk<Ev>();
               _o111->out = out;
               _o111->team = P->team;
               _o111;
             }));
    if (tr(this->cfg->drill)) { this->drillTally(out); }
    this->anim(P->k, ((out == s_goal) ? 5. : 11.), und<Num>());
    if (out != s_goal) { P->k->mv = 1.; }
  } else if (out == s_goal) {
    b->last = P->k;
    this->state = s_play;
    this->goal(s);
  } else {
    b->kind = s_loose;
    this->penOpen();
    if (out == s_miss) { this->lines(und<Num>()); }
  }
}
void Match::penOpen() {
  this->ball->kind = s_loose;
  this->ball->flags = und<SetK<Num>>();
  this->ball->passBy = und<Ref<Ent>>();
  this->setState(s_play);
  this->pen->k->cd = .4;
  this->path = this->predict();
  this->tick = 0.;
}
void Match::penNext() {
  if (tr(this->cfg->drill)) {
    this->nextDrill();
    return;
  }
  this->ball->inNet = Bool(false);
  Ref<Pens> P = this->pens;
  auto _112 = P->r;
  Arr<Num> a = _112[0];
  Arr<Num> c = _112[1];
  Num sa = a.template reduce<Num>([&](Num x, Num y) -> Num { return x + y; }, 0.);
  Num sc = c.template reduce<Num>([&](Num x, Num y) -> Num { return x + y; }, 0.);
  Num la = max_(0., 5. - a.len());
  Num lc = max_(0., 5. - c.len());
  Num w = -1.;
  if (((a.len() < 5.) || (c.len() < 5.)) || (a.len() != c.len())) {
    if ((a.len() <= 5.) && (c.len() <= 5.)) {
      if (sa > sc + lc) { w = 0.; }
      if (sc > sa + la) { w = 1.; }
    }
  } else if (sa != sc) {
    w = ((sa > sc) ? 0. : 1.);
  }
  if (w >= 0.) {
    P->over = Bool(true);
    P->win = w;
    P->s = Arr<Num>({sa, sc});
    this->setState(s_end);
    this->on(s_end, nullptr);
    return;
  }
  P->turn = 1. - P->turn;
  this->nextPen();
}
void init_MatchRules() {
  /* القوانين: الكرات الثابتة والأخطاء والبطاقات والتسلل والأهداف وركلات الترجيح*/
  /* طريق الكرة في يدي رامي التماس: [اللحظة، أمامه، الارتفاع]. من 0 إلى 1 الرفع، ومن 1 إلى 2 الرمي*/
  THROWP = Arr<Arr<Num>>({Arr<Num>({0., .36, 1.12}), Arr<Num>({.3, .33, 1.5}), Arr<Num>({.6, .08, 2.}), Arr<Num>({.82, -.2, 1.93}),
                          Arr<Num>({1., -.3, 1.76}), Arr<Num>({1.5, -.08, 2.06}), Arr<Num>({2., .34, 2.1})});
}
}  // namespace g
