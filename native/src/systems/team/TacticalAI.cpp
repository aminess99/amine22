/* مولّد من ai/TacticalAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Dict<Str> STYLES;
Arr<Str> MARKS;
Arr<Str> PRESS;
Arr<Str> LINES;
Ref<TAC0T> TAC0;
Dict<Arr<Str>> ORDERS;
Arr<Str> BENCH;
void Match::initTactics() {
  this->tac = Arr<Num>({0., 1.}).template map<Ref<TAC0T>>([&](Num t) -> Ref<TAC0T> {
    return ({
      auto _o3 = mk<TAC0T>();
      if (auto _m = TAC0) _o3->copy(*_m);
      if (auto _m = (tr(this->cfg->tac) ? this->cfg->tac[t] : und<Ref<TAC0T>>())) _o3->merge(*_m);
      _o3;
    });
  });
  this->queue = Arr<Arr<Ref<Queue>>>({Arr<Ref<Queue>>({}), Arr<Ref<Queue>>({})});
  this->used = Arr<Num>({0., 0.});
  this->subLog = Arr<Ref<E_sub>>({});
  this->revT = 0.;
  this->bench = Arr<Num>({0., 1.}).template map<Arr<Ref<Ent>>>([&](Num t) -> Arr<Ref<Ent>> {
    return BENCH.template map<Ref<Ent>>([&](Str ln, Num k) -> Ref<Ent> { return this->makePlayer(t, ((ln == s_gk) ? 0. : k), 11. + k, ln); });
  });
}
/* أين نحن من المباراة؟ مرحلة اللعب، والنتيجة، والوقت. mind من -1 (نحافظ على التقدم) إلى 1 (نحتاج هدفاً)*/
Ref<Situation> Match::situation(Num t, Num win) {
  if (isU(win)) win = CFG->team->situation->counter;
  Ref<Situation2> Q = CFG->team->situation;
  Ref<Ent> b = this->ball;
  Num s = this->dir[t];
  Num x = b->x * s;
  Num d = this->score[t] - this->score[1. - t];
  Num end = ((this->half > 2.) ? 105. : Q->final);
  Num late = clamp((this->get_min() - end + 20.) / 35., 0., 1.);
  Num k = (tr(this->hum(t)) ? Q->mates : 1.);
  Num mind = ((d < 0.) ? late * Q->trail * k : ((d > 0.) ? -late * Q->lead * min_(1., .6 + d * .2) * k : 0.));
  Str phase = und<Str>();
  if (this->state != s_play) {
    phase = ((this->state == s_pen) ? s_penalty : (tr(this->sp) ? this->sp->type : s_dead));
  } else if (this->has == t) {
    Num n = 0.;
    {
      auto _4 = this->act(1. - t);
      for (size_t _5 = 0; _5 < _4.n(); _5++) {
        Ref<Ent> o = _4.v()[_5];
        if (tr(o->i) && (o->x * s > x)) { n++; }
      }
    }
    phase = ((((x > 30.) && (fabs(b->z) < 17.)) && tr(b->owner))
                 ? s_chance
                 : (((((this->hasT < win) && (this->st > this->hasT + .5)) && (n < 6.)) && (x < 34.)) ? s_counter : s_attack));
  } else {
    phase = ((x < -30.) ? s_danger : ((this->hasT < 2.) ? s_lost : s_defend));
  }
  return ({
    auto _o6 = mk<Situation>();
    _o6->phase = phase;
    _o6->mind = mind;
    _o6->final = Bool(this->get_min() > end);
    _o6->lead = sign_(d);
    _o6;
  });
}
/* تعليمات الفريق لبقية الأنظمة: الأسلوب من config/team.json، ثم الضغط والخط من المدرب، ثم حالة المباراة*/
Ref<Plan> Match::plan(Num t) {
  Arr<Ref<Plan>> P = ({
    Arr<Ref<Plan>> _7 = this->plans;
    tr(_7) ? _7 : (this->plans = Arr<Ref<Plan>>({}));
  });
  Ref<Plan> p = ({
    Ref<Plan> _8 = P[t];
    tr(_8) ? _8 : (P.w(t) = ({
                     auto _o9 = mk<Plan>();
                     _o9->at = -1.;
                     _o9;
                   }));
  });
  if ((p->at == this->t + this->st * 1000.) && (p->c == this->tac[t])) { return p; }
  Ref<TAC0T> c = (p->c = this->tac[t]);
  Ref<Styles> S = ({
    Ref<Styles> _10 = CFG->team->styles[c->style];
    tr(_10) ? _10 : CFG->team->styles[s_balanced];
  });
  Ref<Situation> q = this->situation(t, S->win);
  p->hunt = S->hunt;
  p->at = this->t + this->st * 1000.;
  p->style = c->style;
  p->keep = Bool((c->style == s_keep) || ((q->mind < -.45) && tr(q->final)));
  p->counter = Bool((c->style == s_counter) || (c->style == s_long));
  p->wings = Bool(c->style == s_wings);
  p->phase = q->phase;
  p->mind = q->mind;
  p->final = q->final;
  p->lead = q->lead;
  p->press = clamp(c->press - 1. + S->press + q->mind * .7, -1.5, 1.6);
  p->line = clamp((c->line - 1.) * 7. + S->line + q->mind * 5., -13., 13.);
  p->fwd = S->fwd * (1. + q->mind * .3) * ((q->phase == s_counter) ? S->break_ : 1.);
  p->runs = S->runs * (1. - max_(0., q->mind) * .3);
  p->width = S->width;
  p->long_ = S->long_;
  p->hold = S->hold + ((q->mind < 0.) ? -q->mind : -q->mind * .4);
  p->tight = ({
    Num _11 = Arr<Num>({CFG->team->mark->zone, CFG->team->mark->mix, CFG->team->mark->man})[({
      Num _12 = c->mark;
      isU(_12) ? 1. : _12;
    })];
    tr(_11) ? _11 : 1.;
  });
  return p;
}
void Match::setForm(Num t, Str name) {
  if (!tr(FORMATIONS[name])) { return; }
  this->cfg->forms.w(t) = name;
  Arr<Arr<Num>> f = FORMATIONS[name];
  {
    auto _13 = this->pl;
    for (size_t _14 = 0; _14 < _13.n(); _14++) {
      Ref<Ent> p = _13.v()[_14];
      if (p->team == t) {
        p->base = f[p->i];
        p->ln = lineOf(p->i, f[p->i]);
      }
    }
  }
}
void Match::setTac(Num t, Ref<TAC0T> o) {
  ({
    auto _15 = this->tac[t];
    if (auto _m = o) _15->merge(*_m);
    _15;
  });
}
/* تعليمة هذا اللاعب بحسب مركزه في التشكيل، فيرثها البديل. تُهمل إن لم تعد تناسب خطه*/
Str Match::order(Ref<Ent> p) {
  NDict<Str> w = this->tac[p->team]->who;
  Str k = (tr(w) ? w[p->i] : sE);
  return (((tr(k) && tr(ORDERS[k])) && tr(ORDERS[k][1].includes(p->ln))) ? k : sE);
}
Bool Match::setOrder(Num t, Num slot, Str k) {
  NDict<Str> w = NDict<Str>::make().merge(this->tac[t]->who);
  if (!tr(k) || (w[slot] == k)) {
    w.del(slot);
  } else {
    if (!tr(ORDERS[k]) || (!tr(w[slot]) && (w.keys().len() >= CFG->team->orders->max))) { return Bool(false); }
    w.w(slot) = k;
  }
  this->setTac(t, ({
                 auto _o16 = mk<TAC0T>();
                 _o16->who = w;
                 _o16;
               }));
  return Bool(true);
}
Num Match::subsLeft(Num t) { return SUBS - this->used[t] - this->queue[t].len(); }
/* يُسجَّل التبديل الآن، ويدخل البديل عند أول توقف للكرة*/
Bool Match::sub(Num t, Num slot, Num k) {
  Arr<Ref<Queue>> q = this->queue[t];
  Ref<Ent> out = this->pl[t * 11. + slot];
  Ref<Ent> on = this->bench[t][k];
  if ((((!tr(on) || tr(on->gone)) || tr(out->off)) || tr(out->sent)) || tr(this->pens)) { return Bool(false); }
  if ((on->ln == s_gk) != (slot == 0.)) { return Bool(false); }
  if (tr(q.some([&](Ref<Queue> x) -> Bool { return Bool((x->slot == slot) || (x->k == k)); }))) {
    this->queue.w(t) = q.filter([&](Ref<Queue> x) -> Bool { return Bool((x->slot != slot) && (x->k != k)); });
  }
  if (this->subsLeft(t) < 1.) { return Bool(false); }
  this->queue[t].push(({
    auto _o17 = mk<Queue>();
    _o17->slot = slot;
    _o17->k = k;
    _o17;
  }));
  return Bool(true);
}
void Match::unsub(Num t, Num slot) {
  this->queue.w(t) = this->queue[t].filter([&](Ref<Queue> x) -> Bool { return Bool(x->slot != slot); });
}
void Match::makeSubs() {
  {
    auto _18 = Arr<Num>({0., 1.});
    for (size_t _19 = 0; _19 < _18.n(); _19++) {
      Num t = _18.v()[_19];
      {
        auto _20 = this->queue[t];
        for (size_t _21 = 0; _21 < _20.n(); _21++) {
          auto _22 = _20.v()[_21];
          Num slot = _22->slot;
          Num k = _22->k;
          Num i = t * 11. + slot;
          Ref<Ent> out = this->pl[i];
          Ref<Ent> on = this->bench[t][k];
          if ((tr(out->off) || tr(out->sent)) || tr(on->gone)) { continue; }
          Ref<Ent> p = ({
            auto _o23 = mk<Ent>();
            if (auto _m = on) _o23->copy(*_m);
            _o23->id = i;
            _o23->i = slot;
            _o23->base = out->base;
            _o23->ln = out->ln;
            _o23->x = out->x;
            _o23->z = out->z;
            _o23->rot = out->rot;
            _o23->puff = 1.;
            _o23->stam = 1.;
            _o23->fit = 1.;
            _o23;
          });
          on->gone = Bool(true);
          out->gone = Bool(true);
          this->pl.w(i) = p;
          this->used.w(t)++;
          this->lost += CFG->rules->lost->sub;
          if (this->U[t]->ctl == out) { this->U[t]->ctl = p; }
          if (this->ball->last == out) { this->ball->last = p; }
          if (tr(this->chase)) {
            this->chase = this->chase.template map<Arr<Ref<Ent>>>([&](Arr<Ref<Ent>> c) -> Arr<Ref<Ent>> {
              return c.template map<Ref<Ent>>([&](Ref<Ent> q) -> Ref<Ent> { return ((q == out) ? p : q); });
            });
          }
          this->last = und<Arr<Ref<Ent>>>();
          Ref<E_sub> e = ({
            auto _o24 = mk<E_sub>();
            _o24->team = t;
            _o24->out = out;
            _o24->on = p;
            _o24->min = min_(this->get_cap(), floor(this->get_min()) + 1.);
            _o24;
          });
          this->subLog.push(e);
          this->on(s_sub, ({
                     auto _25 = mk<Ev>();
                     _25->e_sub = e;
                     _25;
                   }));
        }
      }
      this->queue.w(t) = Arr<Ref<Queue>>({});
    }
  }
}
/* تعليمات المدرب الآلي للاعبيه: أسرع مهاجم ينتظر المرتدة، والظهيران يتقدمان عند التأخر ويبقيان عند التقدم*/
void Match::coachOrders(Num t, Num d) {
  Ref<TAC0T> c = this->tac[t];
  NDict<Str> w = NDict<Str>::make();
  Arr<Ref<Ent>> L = this->act(t);
  if ((c->style == s_counter) || (c->style == s_long)) {
    Ref<Ent> f =
        L.filter([&](Ref<Ent> p) -> Bool { return Bool(p->ln == s_fw); }).sort([&](Ref<Ent> a, Ref<Ent> b) -> Num { return b->pace - a->pace; })[0];
    if (tr(f)) { w.w(f->i) = s_wait; }
  }
  if (tr(d)) {
    {
      auto _26 = L;
      for (size_t _27 = 0; _27 < _26.n(); _27++) {
        Ref<Ent> p = _26.v()[_27];
        if ((p->ln == s_df) && (fabs(p->base[1]) > .6)) { w.w(p->i) = ((d < 0.) ? s_up : s_stay); }
      }
    }
  }
  c->who = w;
}
/* مدرب الخصم: يغيّر أسلوبه حسب النتيجة، ويبدّل المتعبين والمنذرين بعد الدقيقة 55*/
void Match::review() {
  {
    auto _28 = Arr<Num>({0., 1.});
    for (size_t _29 = 0; _29 < _28.n(); _29++) {
      Num t = _28.v()[_29];
      if (tr(this->hum(t)) || tr(this->cfg->solo)) { continue; }
      Num d = this->score[t] - this->score[1. - t];
      Num m = this->get_min();
      Num end = ((this->half > 2.) ? 105. : 72.);
      if (this->cfg->coach != false) {
        Arr<Ref<TAC0T>> c0 = ({
          Arr<Ref<TAC0T>> _30 = this->tac0;
          tr(_30) ? _30 : (this->tac0 = this->tac.template map<Ref<TAC0T>>([&](Ref<TAC0T> c) -> Ref<TAC0T> {
            return ({
              auto _o31 = mk<TAC0T>();
              if (auto _m = c) _o31->copy(*_m);
              _o31;
            });
          }));
        });
        this->tac.w(t) = (((m > end) && (d < 0.)) ? ({
          auto _o32 = mk<TAC0T>();
          if (auto _m = c0[t]) _o32->copy(*_m);
          _o32->style = (tr(Arr<Str>({s_keep, s_deep}).includes(c0[t]->style)) ? s_high : c0[t]->style);
          _o32->press = 2.;
          _o32->line = 2.;
          _o32;
        })
                                                  : (((m > end) && (d > 0.)) ? ({
                                                      auto _o33 = mk<TAC0T>();
                                                      if (auto _m = c0[t]) _o33->copy(*_m);
                                                      _o33->style = ((c0[t]->style == s_long) ? s_long : s_counter);
                                                      _o33->press = 0.;
                                                      _o33->line = 0.;
                                                      _o33;
                                                    })
                                                                             : ({
                                                                                 auto _o34 = mk<TAC0T>();
                                                                                 if (auto _m = c0[t]) _o34->copy(*_m);
                                                                                 _o34;
                                                                               })));
        this->coachOrders(t, ((m > end) ? sign_(d) : 0.));
      }
      if (((m < 55.) || (this->subsLeft(t) < 1.)) || (m < this->revT)) { continue; }
      Arr<Tup<Num, Ref<Ent>>> tired =
          this->act(t)
              .filter([&](Ref<Ent> p) -> Bool {
                return Bool((tr(p->i) && !tr(p->sent)) && !tr(this->queue[t].some([&](Ref<Queue> q) -> Bool { return Bool(q->slot == p->i); })));
              })
              .template map<Tup<Num, Ref<Ent>>>([&](Ref<Ent> p) -> Tup<Num, Ref<Ent>> {
                return ({
                  auto _35 = mk<TupO<Num, Ref<Ent>>>();
                  _35->_0 = p->fit - (tr(p->yel) ? .12 : 0.);
                  _35->_1 = p;
                  _35;
                });
              })
              .sort([&](Tup<Num, Ref<Ent>> a, Tup<Num, Ref<Ent>> b) -> Num { return a->_0 - b->_0; });
      Num n = 0.;
      {
        auto _36 = tired;
        for (size_t _37 = 0; _37 < _36.n(); _37++) {
          auto _38 = _36.v()[_37];
          Num v = _38->_0;
          Ref<Ent> p = _38->_1;
          if ((n > 1.) || (v > .75)) { break; }
          Num k = this->bench[t].findIndex([&](Ref<Ent> b, Num j) -> Bool {
            return Bool((!tr(b->gone) && (b->ln == p->ln)) && !tr(this->queue[t].some([&](Ref<Queue> q) -> Bool { return Bool(q->k == j); })));
          });
          if ((k >= 0.) && tr(this->sub(t, p->i, k))) { n++; }
        }
      }
      if (tr(n)) { this->revT = m + 8.; }
    }
  }
}
void init_TacticalAI() {
  /* التكتيك والتشكيلة: أسلوب اللعب، الضغط، خط الدفاع، تغيير الخطة أثناء المباراة، والتبديلات*/
  STYLES = ({
    auto _1 = Dict<Str>::make();
    auto _l = CFG->team->styles.template entries<Tup<Str, Ref<Styles>>>().template map<Arr<Str>>([](Tup<Str, Ref<Styles>> _p0) -> Arr<Str> {
      Str k = _p0->_0;
      Ref<Styles> v = _p0->_1;
      return Arr<Str>({k, v->n});
    });
    for (auto& _e : _l.v()) _1.w(_e[0]) = _e[1];
    _1;
  });
  MARKS = Arr<Str>({s418_, s419_, s420_});
  PRESS = Arr<Str>({s421_, s218_, s422_});
  LINES = Arr<Str>({s423_, s218_, s424_});
  TAC0 = ({
    auto _o2 = mk<TAC0T>();
    _o2->style = s_balanced;
    _o2->press = 1.;
    _o2->line = 1.;
    _o2->mark = 1.;
    _o2;
  });
  ORDERS = Dict<Arr<Str>>::make()
               .put(s_stay, Arr<Str>({s426_, s427_}))
               .put(s_up, Arr<Str>({s429_, s427_}))
               .put(s_wide, Arr<Str>({s431_, s432_}))
               .put(s_press, Arr<Str>({s433_, s434_}))
               .put(s_wait, Arr<Str>({s436_, s434_}))
               .put(s_man, Arr<Str>({s438_, s427_}));
  BENCH = Arr<Str>({s_gk, s_df, s_df, s_mf, s_mf, s_fw, s_fw});
}
}  // namespace g
