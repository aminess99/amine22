/* مولّد من gameplay/MatchManager.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* المباراة: الحالة والوقت وحلقة التحديث. بقية الأنظمة تضيف دوالها عبر extend*/
void Match::ctor(Ref<MatchCfg> c) {
  this->cfg = ({
    auto _1 = ({
      auto _o2 = mk<MatchCfg>();
      _o2->human = 0.;
      _o2->diff = 1.;
      _o2->half = 120.;
      _o2->forms = Arr<Str>({s205_, s205_});
      _o2->cup = Bool(false);
      _o2->shoot = Bool(false);
      _o2->assist = 1.;
      _o2->on = [=, this](Str, Ref<Ev>) mutable -> void {};
      _o2;
    });
    if (auto _m = c) _1->merge(*_m);
    _1;
  });
  this->on = this->cfg->on;
  this->human = this->cfg->human;
  this->two = Bool(!!tr(this->cfg->two));
  this->D = DIFF[this->cfg->diff]; /* لكل فريق متحكم مستقل: الأوامر، واللاعب المختار، ومستوى المساعدة (0 مبتدئ، 1 عادي، 2 محترف). في اللعب الفردي
                                      يُستعمل واحد فقط */
  Arr<Num> as = Arr<Num>({}).catE(this->cfg->assist);
  this->U = Arr<Num>({0., 1.}).template map<Ref<Mine>>([&](Num t) -> Ref<Mine> {
    return ({
      auto _o3 = mk<Mine>();
      _o3->inp = ({
        auto _o4 = mk<Inp>();
        _o4->x = 0.;
        _o4->z = 0.;
        _o4->sx = 0.;
        _o4->sy = 0.;
        _o4->mag = 0.;
        _o4->sprint = Bool(false);
        _o4->press = Bool(false);
        _o4->double_ = Bool(false);
        _o4->jock = Bool(false);
        _o4;
      });
      _o3->buf = und<Ref<Buf>>();
      _o3->ctl = und<Ref<Ent>>();
      _o3->ctlT = 0.;
      _o3->seen = Arr<Tup<Ref<Ent>, Num>>({});
      _o3->asw = ({
        Str _5 = Arr<Str>({}).catE(({
          Str _6 = this->cfg->asw;
          isU(_6) ? sE : _6;
        }))[t];
        tr(_5) ? _5 : sE;
      });
      _o3->help = ((this->human < 0.) ? 1. : ({
        Num _7 = as[t];
        isU(_7) ? as[0] : _7;
      }));
      _o3->away = Bool(false);
      _o3;
    });
  });
  this->teams = c->teams;
  this->score = Arr<Num>({0., 0.});
  this->dir = Arr<Num>({1., -1.});
  this->half = 1.;
  this->t = 0.;
  this->added = 0.;
  this->lost = 0.;
  this->late = Arr<Ref<Late>>({});
  this->adv = und<Ref<Adv>>(); /* added: الدقائق المضافة بعد إعلانها، lost: ما ضاع حتى الآن، late: بطاقات مؤجلة، adv: فرصة متاحة الآن */
  this->stats = Arr<Num>({0., 1.}).template map<Ref<Stat>>([&]() -> Ref<Stat> {
    return ({
      auto _o8 = mk<Stat>();
      _o8->shots = 0.;
      _o8->on = 0.;
      _o8->pass = 0.;
      _o8->ok = 0.;
      _o8->poss = 0.;
      _o8->foul = 0.;
      _o8->corner = 0.;
      _o8->off = 0.;
      _o8->save = 0.;
      _o8->yel = 0.;
      _o8->red = 0.;
      _o8;
    });
  });
  this->goals = Arr<Ref<Goal>>({});
  this->pl = Arr<Ref<Ent>>({});
  for (Num t = 0.; t < 2.; t++) {
    for (Num i = 0.; i < 11.; i++) { this->pl.push(this->makePlayer(t, i, i, und<Str>())); }
  }
  this->initTactics();
  this->ref = ({
    auto _o9 = mk<Ent>();
    _o9->id = 22.;
    _o9->ref = Bool(true);
    _o9->x = 0.;
    _o9->y = 0.;
    _o9->z = 8.;
    _o9->vx = 0.;
    _o9->vz = 0.;
    _o9->rot = 0.;
    _o9->ph = 0.;
    _o9->sp = 0.;
    _o9->an = 0.;
    _o9->at = 0.;
    _o9->side = 1.;
    _o9;
  });
  this->ball = ({
    auto _o10 = mk<Ent>();
    _o10->x = 0.;
    _o10->y = BR;
    _o10->z = 0.;
    _o10->vx = 0.;
    _o10->vy = 0.;
    _o10->vz = 0.;
    _o10->wx = 0.;
    _o10->wy = 0.;
    _o10->wz = 0.;
    _o10->knuck = 0.;
    _o10->knuck2 = 0.;
    _o10->owner = und<Ref<Ent>>();
    _o10->last = und<Ref<Ent>>();
    _o10->lastTeam = 0.;
    _o10->kind = sE;
    _o10->target = und<Ref<Ent>>();
    _o10->kick = 0.;
    _o10->flags = und<SetK<Num>>();
    _o10;
  });
  this->po = ({
    auto _o11 = mk<Po>();
    _o11->s = s_loose;
    _o11->prev = sE;
    _o11->since = 0.;
    _o11->team = -1.;
    _o11->t = 0.;
    _o11->at = 9.;
    _o11->how = sE;
    _o11->by = und<Ref<Ent>>();
    _o11->seq = 0.;
    _o11->won = und<Ref<Won>>();
    _o11->air = Bool(false);
    _o11->free = Bool(true);
    _o11->ready = Bool(false);
    _o11->gap = 0.;
    _o11->near = Arr<Ref<Ent>>({und<Ref<Ent>>(), und<Ref<Ent>>()});
    _o11->dist = Arr<Num>({99., 99.});
    _o11;
  });
  this->tm = Arr<Num>({0., 1.}).template map<Ref<TeamMind>>([&]() -> Ref<TeamMind> {
    return ({
      auto _o12 = mk<TeamMind>();
      _o12->L = -30.;
      _o12->runT = 1.;
      _o12->lost = 9.;
      _o12->brain = 0.;
      _o12;
    });
  });
  this->has = -1.;
  this->hasT = 0.;
  this->pathAge = 0.;
  {
    auto _13 = Arr<Num>({0., 1.});
    for (size_t _14 = 0; _14 < _13.n(); _14++) {
      Num t = _13.v()[_14];
      if (tr(this->hum(t))) { this->U[t]->ctl = this->pl[t * 11. + 9.]; }
    }
  }
  this->path = Arr<Ref<Ent>>({});
  this->chase = Arr<Arr<Ref<Ent>>>({Arr<Ref<Ent>>({und<Ref<Ent>>(), und<Ref<Ent>>()}), Arr<Ref<Ent>>({und<Ref<Ent>>(), und<Ref<Ent>>()})});
  this->tick = 0.;
  this->state = s_idle;
  this->st = 0.;
  this->sp = und<Ref<SetPiece>>();
  this->first = ((rand_() < .5) ? 0. : 1.);
  this->excite = 0.;
  this->pens = und<Ref<Pens>>();
  if (!tr(this->cfg->lazy)) { this->begin(); }
}
/* لاعب جديد في الخانة i؛ who رقمه في قائمة الفريق (0-10 أساسيون، 11-17 بدلاء)*/
Ref<Ent> Match::makePlayer(Num t, Num i, Num who, Str ln) {
  Ref<Nation> T = this->teams[t];
  Arr<Num> f = this->formOf(t)[i];
  Ref<TraitsOf> man = rosterOf(T)[who];
  Dict<Num> a = man->ab;
  ln = ({
    Str _15 = ln;
    tr(_15) ? _15 : lineOf(i, f);
  });
  Num out = (((T->id == s_club) && (man->ln != ln)) ? .92 : 1.);
  auto q = [&](Str k) -> Num { return a[k] / 100. * out; };
  Dict<Num> X = traitsOf(man);
  auto x = [&](Str k) -> Num { return X[k] / 100. * out; }; /* خارج مركزه يفقد من مستواه */
  return ({
    auto _o16 = mk<Ent>();
    _o16->id = t * 11. + i;
    _o16->team = t;
    _o16->i = i;
    _o16->ln = ln;
    _o16->base = f;
    _o16->who = who;
    _o16->man = man;
    _o16->look3 = man->look;
    _o16->name = man->name;
    _o16->num = ({
      Num _17 = man->num;
      tr(_17) ? _17 : ((who < 11.) ? NUMBERS[who] : who + 1.);
    });
    _o16->x = 0.;
    _o16->y = 0.;
    _o16->z = 0.;
    _o16->vx = 0.;
    _o16->vz = 0.;
    _o16->rot = 0.;
    _o16->ph = rnd(0., 6.);
    _o16->sp = 0.;
    _o16->an = 0.;
    _o16->at = 0.;
    _o16->side = 1.;
    _o16->foot = ((fmod(who, 4.) == 1.) ? -1. : 1.);
    _o16->weak = Bool(false);
    _o16->spr = 0.;
    _o16->pace = q(s_pace);
    _o16->sho = q(s_sho);
    _o16->pas = q(s_pas);
    _o16->dri = q(s_dri);
    _o16->def = q(s_def);
    _o16->gk = q(s_gk);
    _o16->sta = q(s_sta);
    _o16->acc = x(s_acc);
    _o16->str = x(s_str);
    _o16->bal = x(s_bal);
    _o16->agg = x(s_agg);
    _o16->pos = x(s_pos);
    _o16->rea = x(s_rea);
    _o16->com = x(s_com);
    _o16->wf = x(s_wf);
    _o16->awr = x(s_awr);
    _o16->vis = x(s_vis);
    _o16->tall = man->look->h - 181.;
    _o16->runK = sE;
    _o16->win = 0.;
    _o16->tripAt = -9.;
    _o16->lowT = -1.;
    _o16->lowAt = -9.;
    _o16->lowHit = -9.;
    _o16->puff = 1.;
    _o16->stam = 1.;
    _o16->fit = 1.;
    _o16->cd = 0.;
    _o16->stun = 0.;
    _o16->think = 0.;
    _o16->run = 0.;
    _o16->wx = 0.;
    _o16->wz = 0.;
    _o16->ws = 0.;
    _o16->dd = 0.;
    _o16->yel = 0.;
    _o16->off = Bool(false);
    _o16->dive = und<Ref<Dive>>();
    _o16->holdT = 0.;
    _o16->tried = -1.;
    _o16->mass = 74. + (man->look->h - 180.) * .75 + man->look->build * 7.;
    _o16->mv = 0.;
    _o16->call = 0.;
    _o16->look = Bool(false);
    _o16->tx = 0.;
    _o16->tz = 0.;
    _o16->tv = 1.;
    _o16->role = sE;
    _o16->mark = und<Num>();
    _o16;
  });
}
/* هل يتحكم إنسان بهذا الفريق الآن؟ من انقطع اتصاله يلعب عنه الذكاء*/
Bool Match::hum(Num t) { return Bool(!tr(this->U[t]->away) && (tr(this->two) || (t == this->human))); }
Ref<Mine> Match::get_mine() { return this->U[((this->human < 0.) ? 0. : this->human)]; }
Ref<Inp> Match::get_inp() { return this->get_mine()->inp; }
Ref<Buf> Match::get_buf() { return this->get_mine()->buf; }
void Match::set_buf(Ref<Buf> v) { this->get_mine()->buf = v; }
Ref<Ent> Match::get_ctl() { return this->get_mine()->ctl; }
void Match::set_ctl(Ref<Ent> v) { this->get_mine()->ctl = v; }
Num Match::get_ctlT() { return this->get_mine()->ctlT; }
void Match::set_ctlT(Num v) { this->get_mine()->ctlT = v; }
Num Match::get_help() { return this->get_mine()->help; }
void Match::set_help(Num v) { this->get_mine()->help = v; }
/* تسليم التحكم: اللاعب الجديد يكمل حركته، ثم تأخذ عصاك القيادة خلال ربع ثانية*/
void Match::take(Num t, Ref<Ent> p) {
  Ref<Mine> u = this->U[t];
  if (u->ctl != p) {
    p->hand = (((this->state == s_play) && (this->ball->owner != p)) ? TUNE->hand : 0.);
    p->look = Bool(false);
    p->spr = clamp((p->sp - TUNE->sprint->jog) / 2.6, 0., 1.);
  }
  u->ctl = p;
  u->ctlT = 0.;
}
void Match::begin() {
  if (tr(this->cfg->drill)) {
    this->startDrill();
  } else if (tr(this->cfg->solo)) {
    this->startSolo();
  } else if (tr(this->cfg->shoot)) {
    this->startShootout();
  } else {
    this->kickoff(this->first);
  }
}
/* التدريب: لاعب واحد وكرة وملعب، بلا خصوم ولا وقت*/
void Match::startSolo() {
  {
    auto _18 = this->pl;
    for (size_t _19 = 0; _19 < _18.n(); _19++) {
      Ref<Ent> p = _18.v()[_19];
      if (p != this->get_ctl()) {
        p->off = Bool(true);
        p->x = 0.;
        p->z = -60.;
      }
    }
  }
  this->has = 0.;
  this->place(this->get_ctl(), 8., 0., M_PI / 2.);
  this->soloBall();
}
void Match::soloBall() {
  Ref<Ent> p = this->get_ctl();
  if ((fabs(p->x) > PL - 4.) || (fabs(p->z) > PW - 3.)) { this->place(p, clamp(p->x, 4. - PL, PL - 12.), clamp(p->z, 4. - PW, PW - 4.), M_PI / 2.); }
  this->resetBall(p->x + sin_(p->rot) * .9, p->z + cos_(p->rot) * .9);
  ({
    auto _20 = this->ball;
    _20->last = p;
    _20->lastTeam = 0.;
    _20->inNet = Bool(false);
    _20->kind = s_loose;
    _20;
  });
  p->cd = 0.;
  this->tick = 0.;
  this->setState(s_play);
  this->on(s_soloBall, nullptr);
}
void Match::soloEnd(Bool goal) {
  if (tr(this->cfg->drill)) {
    this->drillEnd(((tr(goal) && (this->ball->x * this->dir[this->dr->team] > 0.)) ? s_goal : s_miss));
    return;
  }
  this->free();
  this->ball->inNet = goal;
  if (tr(goal)) { this->score.w(0)++; }
  this->setState(s_solo);
  this->on(s_soloEnd, ({
             auto _22 = mk<Ev>();
             _22->e_soloEnd = goal;
             _22;
           }));
}
Arr<Arr<Num>> Match::formOf(Num t) {
  return ({
    Arr<Arr<Num>> _23 = FORMATIONS[this->cfg->forms[t]];
    tr(_23) ? _23 : FORMATIONS[s205_];
  });
}
/* لاعبو الفريق في الملعب. القائمة محفوظة ولا تُبنى من جديد إلا إذا تغيّر أحد، فلا قمامة في الذاكرة. لا تعدّلها: انسخها أولاً*/
Arr<Ref<Ent>> Match::act(Num t) {
  Arr<Arr<Ref<Ent>>> C = ({
    Arr<Arr<Ref<Ent>>> _24 = this->alive;
    tr(_24) ? _24 : (this->alive = Arr<Arr<Ref<Ent>>>({Arr<Ref<Ent>>({}), Arr<Ref<Ent>>({})}));
  });
  Arr<Ref<Ent>> r = C[t];
  Num e = t * 11. + 11.;
  Num k = 0.;
  Num i = t * 11.;
  for (; i < e; i++) {
    if (!tr(this->pl[i]->off) && (r[k++] != this->pl[i])) { break; }
  }
  if ((i == e) && (k == r.len())) { return r; }
  Arr<Ref<Ent>> n = Arr<Ref<Ent>>({});
  for ((void)(i = t * 11.); i < e; i++) {
    if (!tr(this->pl[i]->off)) { n.push(this->pl[i]); }
  }
  return (C.w(t) = n);
}
Ref<Ent> Match::gkOf(Num t) { return this->pl[t * 11.]; }
/* اللاعبون بلا حارسهم. لا نفترض أن أول القائمة حارس: قد يكون مطروداً. محفوظة مع القائمة الأصلية*/
Arr<Ref<Ent>> Match::field(Num t) {
  Arr<Ref<Ent>> r = this->act(t);
  Arr<Ref<Field>> F = ({
    Arr<Ref<Field>> _25 = this->fields;
    tr(_25) ? _25
            : (this->fields = Arr<Ref<Field>>({({
                                                 auto _o26 = mk<Field>();
                                                 _o26;
                                               }),
                                               ({
                                                 auto _o27 = mk<Field>();
                                                 _o27;
                                               })}));
  });
  if (F[t]->of != r) {
    F.w(t) = ({
      auto _o28 = mk<Field>();
      _o28->of = r;
      _o28->list = r.filter([&](Ref<Ent> p) -> Num { return p->i; });
      _o28;
    });
  }
  return F[t]->list;
}
/* الأشواط: 1 و2 كاملان، و3 و4 وقت إضافي طول كل منهما ثلث الشوط*/
Num Match::get_len() { return ((this->half > 2.) ? this->cfg->half / 3. : this->cfg->half); }
/* الوقت بدل الضائع بثواني اللعبة*/
Num Match::get_extra() { return this->added * this->cfg->half / 45.; }
Num Match::get_cap() { return Arr<Num>({45., 90., 105., 120.})[this->half - 1.]; }
Num Match::get_min() { return Arr<Num>({0., 45., 90., 105.})[this->half - 1.] + this->t / this->get_len() * ((this->half > 2.) ? 15. : 45.); }
Num Match::mult(Ref<Ent> p) { return ((tr(this->hum(p->team)) || (this->human < 0.)) ? 1. : this->D->spd); }
Num Match::top(Ref<Ent> p) {
  Ref<Speed> S = CFG->player->speed;
  return (S->base + p->pace * S->pace) * (tr(p->hurt) ? ((p->hurt > 1.) ? CFG->rules->injury->limp : CFG->rules->injury->slow) : 1.) * this->mult(p) *
         (1. - S->tired + S->tired * p->stam);
}
void Match::place(Ref<Ent> p, Num x, Num z, Num rot) {
  p->x = x;
  p->z = z;
  p->y = 0.;
  p->vx = (p->vz = (p->sp = 0.));
  p->an = 0.;
  p->at = 0.;
  p->stun = 0.;
  p->cd = 0.;
  p->dive = und<Ref<Dive>>();
  p->run = 0.;
  p->runTo = und<Arr<Num>>();
  (p->rel = und<Ref<Rel>>()), p->wind = und<Ref<Wind>>();
  p->tk = und<Ref<Tk>>();
  p->dash = 0.;
  p->hand = 0.;
  p->face = 0.;
  p->mark = und<Num>();
  p->role = sE;
  p->call = 0.;
  p->look = Bool(false);
  p->tx = (p->qx = x);
  p->tz = (p->qz = z);
  if (!isU(rot)) { p->rot = rot; }
}
void Match::setState(Str s) {
  {
    auto _29 = this->pl;
    for (size_t _30 = 0; _30 < _29.n(); _30++) {
      Ref<Ent> p = _29.v()[_30];
      p->gd = 0.;
    }
  }
  if (s == s_play) {
    {
      auto _31 = this->pl;
      for (size_t _32 = 0; _32 < _31.n(); _32++) {
        Ref<Ent> p = _31.v()[_32];
        if (p->an == 11.) {
          p->an = 0.;
          p->at = 0.;
        }
      }
    }
  }
  this->state = s;
  this->st = 0.;
}
void Match::resetBall(Num x, Num z) {
  this->free();
  ({
    auto _33 = this->ball;
    _33->x = x;
    _33->y = BR;
    _33->z = z;
    _33->vx = 0.;
    _33->vy = 0.;
    _33->vz = 0.;
    _33->wx = 0.;
    _33->wy = 0.;
    _33->wz = 0.;
    _33->knuck = 0.;
    _33->kind = sE;
    _33->target = und<Ref<Ent>>();
    _33->flags = und<SetK<Num>>();
    _33->inNet = Bool(false);
    _33;
  });
  this->path = Arr<Ref<Ent>>({});
}
void Match::step(Num h) {
  ground(this->cfg->wet);
  this->st += h;
  if (this->state == s_play) {
    this->t += h;
    Num own = (tr(this->ball->owner) ? this->ball->owner->team : this->ball->lastTeam);
    this->stats[own]->poss += h;
    if ((this->t >= this->get_len()) && !tr(this->cfg->solo)) {
      if (!tr(this->added)) {
        this->added = clamp(rint_(CFG->rules->lost->base + this->lost), 1., CFG->rules->lost->max);
        this->on(s_added, ({
                   auto _34 = mk<Ev>();
                   _34->e_added = this->added;
                   _34;
                 }));
      }
      Num e = this->t - this->get_len() - this->get_extra();
      if ((e >= 0.) && ((fabs(this->ball->x) < 30.) || (e > this->get_len() * .06))) {
        this->endHalf();
        return;
      }
    }
    if (tr(this->adv)) {
      this->advStep(h);
      if (this->state != s_play) { return; }
    }
    this->think(h);
    this->play(h);
    if (tr(this->cfg->drill) && (this->state == s_play)) { this->drillStep(h); }
  } else if (this->state == s_dead) {
    Num L = ((this->pend->type == s_throw) ? .9 : (((this->pend->type == s_freekick) || (this->pend->type == s_pen)) ? 1.9 : 1.3)) +
            ((tr(this->pend->p) && (tr(this->pend->card) || (this->ref->an == 17.))) ? ((tr(this->pend->p->sent) || tr(this->ref->mv)) ? 2.7 : 1.7)
                                                                                     : 0.) +
            (tr(this->pend->slow) ? ((tr(this->pend->card) || (this->ref->an == 17.)) ? 1.3 : .5) : 0.) +
            (tr(this->pend->hurt) ? 1.2 : 0.); /* slow: نراه يقوم قبل البطاقة وقبل ترتيب الركلة */
    if (tr(this->pend->card) && (this->st > (tr(this->pend->slow) ? 2.2 : .9))) { this->showCard(); }
    Bool go = Bool(tr(this->pend->want) && tr(this->hurry(h)));
    if (this->state != s_dead) { return; }
    stepBall(this->ball, h, ({
               auto _o35 = mk<StepBall>();
               _o35->bounce = [=, this]() mutable -> void {};
               _o35->sub = [=, this](Num k) mutable -> Num { return this->net(k); };
               _o35;
             }));
    if (tr(this->pend->re) && tr(this->pend->re.len())) {
      this->pend->re = this->pend->re.filter([&](Tup<Ref<Ent>, Num, Num> _p0) -> Bool {
        Ref<Ent> q = _p0->_0;
        Num mv = _p0->_1;
        Num t = _p0->_2;
        if (this->st < t) { return Bool(true); }
        if (q != this->pend->by) { this->react(q, mv); }
        return Bool(false);
      });
    }
    this->idle(h, (tr(go) ? this->pend->by : und<Ref<Ent>>()));
    if ((!tr(this->cut) && !tr(go)) && (this->st > L - .28)) {
      this->cut = Bool(true);
      this->on(s_cut, nullptr);
    }
    if (this->st > L + (tr(go) ? 1.6 : 0.)) {
      this->pend->want = Bool(false);
      {
        auto _37 = this->pl;
        for (size_t _38 = 0; _38 < _37.n(); _38++) {
          Ref<Ent> p = _37.v()[_38];
          if (tr(p->sent)) {
            p->off = Bool(true);
            p->sent = Bool(false);
            p->x = 0.;
            p->z = -60.;
          }
        }
      }
      this->arrange();
    }
  } else if (this->state == s_set) {
    this->doSet(h);
  } else if (this->state == s_goal) {
    this->party(h);
  } else if (this->state == s_solo) {
    stepBall(this->ball, h, ({
               auto _o39 = mk<StepBall>();
               _o39->bounce = [=, this]() mutable -> void {};
               _o39->sub = [=, this](Num k) mutable -> Num { return this->net(k); };
               _o39;
             }));
    this->userMove(this->get_ctl(), h);
    this->move(this->get_ctl(), h);
    if (this->st > 1.5) { this->soloBall(); }
  } else if (this->state == s_drill) {
    this->drillRest(h);
  } else if (this->state == s_pen) {
    this->doPen(h);
  } else {
    stepBall(this->ball, h, ({
               auto _o40 = mk<StepBall>();
               _o40->bounce = [=, this]() mutable -> void {};
               _o40->sub = [=, this](Num k) mutable -> Num { return this->net(k); };
               _o40;
             }));
    this->idle(h, und<Ref<Ent>>());
  }
  this->refMove(h);
  Ref<Ent> s = this->ball;
  Num d = PL - fabs(s->x);
  this->excite += ((((d < 20.) && (this->state == s_play)) ? 1. - d / 20. : 0.) - this->excite) * h * 2.;
}
void Match::endHalf() {
  this->on(s_whistle, ({
             auto _41 = mk<Ev>();
             _41->e_whistle = (tr(fmod(this->half, 2.)) ? 2. : 3.);
             _41;
           }));
  this->free();
  Bool draw = Bool(this->score[0] == this->score[1]);
  if (((this->half == 1.) || (this->half == 3.)) || (((this->half == 2.) && tr(this->cfg->cup)) && tr(draw))) {
    this->setState(s_half);
    this->on(s_half, ({
               auto _42 = mk<Ev>();
               _42->e_half = this->half;
               _42;
             }));
  } else if (tr(this->cfg->cup) && tr(draw)) {
    this->setState(s_end);
    this->on(s_pensNext, nullptr);
  } else {
    this->setState(s_end);
    this->on(s_end, nullptr);
  }
}
void Match::secondHalf() { /* يبدأ الشوط التالي أياً كان رقمه */
  this->on(s_second, nullptr);
  this->half++;
  this->t = 0.;
  this->added = 0.;
  this->lost = 0.;
  this->adv = und<Ref<Adv>>();
  this->ball->bt = (this->ball->reb = -9.);
  this->ball->safe = und<Num>();
  this->shotBy =
      und<Ref<ShotBy>>(); /* الساعة تعود إلى الصفر: كل وقت محفوظ من الشوط السابق يُمحى، وإلا بقي من دُفع في الشوط الأول مختل التوازن فتطير تسديداته */
  {
    auto _46 = this->pl;
    for (size_t _47 = 0; _47 < _46.n(); _47++) {
      Ref<Ent> p = _46.v()[_47];
      p->tripAt = (p->lowAt = (p->lowHit = (p->jolt = (p->tapT = (p->leanT = (p->pull = (p->pullN = (p->roleT = (p->rushT = -9.)))))))));
    }
  }
  Num s = (tr(fmod(this->half, 2.)) ? 1. : -1.);
  this->dir = Arr<Num>({s, -s});
  if (this->half == 3.) { this->first = ((rand_() < .5) ? 0. : 1.); }
  {
    auto _48 = this->pl;
    for (size_t _49 = 0; _49 < _48.n(); _49++) {
      Ref<Ent> p = _48.v()[_49];
      p->fit = min_(1., p->fit + ((this->half == 2.) ? .06 : .02));
      p->stam = min_(p->fit, p->stam + ((this->half == 2.) ? .3 : .12));
    }
  }
  this->kickoff((tr(fmod(this->half, 2.)) ? this->first : 1. - this->first));
}
void Match::idle(Num h, Ref<Ent> but) {
  {
    auto _50 = this->pl;
    for (size_t _51 = 0; _51 < _50.n(); _51++) {
      Ref<Ent> p = _50.v()[_51];
      if (!tr(p->off)) {
        if (p != but) { p->ws = 0.; }
        this->move(p, h);
      }
    }
  }
  if (this->state == s_dead) { this->apart(h); }
}
void Match::play(Num h) {
  Ref<Ent> b = this->ball;
  b->t0 = ({
            Num _52 = b->t0;
            tr(_52) ? _52 : 0.;
          }) +
          h;
  {
    auto _53 = this->U;
    for (size_t _54 = 0; _54 < _53.n(); _54++) {
      Ref<Mine> u = _53.v()[_54];
      if (tr(u->buf) && ((u->buf->t -= h) <= 0.)) { u->buf = und<Ref<Buf>>(); }
    }
  }
  {
    auto _55 = this->pl;
    for (size_t _56 = 0; _56 < _55.n(); _56++) {
      Ref<Ent> p = _55.v()[_56];
      if (tr(p->off)) { continue; }
      p->cd -= h;
      p->stun -= h;
      p->run -= h;
      p->skillCd = ({
                     Num _57 = p->skillCd;
                     tr(_57) ? _57 : 0.;
                   }) -
                   h;
      p->boost = ({
                   Num _58 = p->boost;
                   tr(_58) ? _58 : 0.;
                 }) -
                 h;
      p->dash = ({
                  Num _59 = p->dash;
                  tr(_59) ? _59 : 0.;
                }) -
                h;
      p->dashCd = ({
                    Num _60 = p->dashCd;
                    tr(_60) ? _60 : 0.;
                  }) -
                  h;
      p->tkCd = ({
                  Num _61 = p->tkCd;
                  tr(_61) ? _61 : 0.;
                }) -
                h;
      p->call -= h;
      if (tr(p->tk)) {
        this->tackleHit(p, h);
        if (this->state != s_play) { return; }
      }
      if (tr(p->wind)) {
        this->windUp(p, h);
        if (this->state != s_play) { return; }
      }
      if ((p == this->U[p->team]->ctl) && tr(this->hum(p->team))) {
        this->userMove(p, h);
      } else if (!tr(p->i)) {
        this->keeper(p, h);
      } else if (b->owner == p) {
        this->aiBall(p, h);
      } else {
        this->aiOff(p, h);
      }
      this->move(p, h);
      if (p->an == 2.) { this->slideHit(p); }
    }
  }
  this->bodies(h);
  if (this->state != s_play) { return; }
  if (tr(b->owner)) {
    this->carry(h);
  } else {
    stepBall(b, h, ({
               auto _o62 = mk<StepBall>();
               _o62->bounce = [=, this]() mutable -> void {
                 b->bt = this->t;
                 if (fabs(b->vy) > 1.5) {
                   this->on(s_bounce, ({
                              auto _63 = mk<Ev>();
                              _63->e_bounce = fabs(b->vy);
                              _63;
                            }));
                 }
               };
               _o62->sub = [=, this](Num k) mutable -> Num {
                 return ({
                   Num _64 = this->frame();
                   tr(_64) ? _64 : this->lines(k);
                 });
               };
               _o62;
             }));
    if (this->state == s_play) {
      this->leap(h);
      this->contact();
    }
  }
  this->stance(h);
  this->possession(h);
}
void Match::refMove(Num h) {
  Ref<Ent> r = this->ref;
  Ref<Ent> b = this->ball;
  if (tr(r->an)) {
    r->at += h;
    Bool sg = Bool(r->an == 18.);
    if (r->at > (tr(sg) ? SIGLEN[r->mv] : (tr(r->mv) ? 3.6 : 2.7))) { r->an = 0.; }
    if (!tr(sg)) {
      r->sp = 0.;
      return;
    }
    if (r->mv != 2.) {
      r->vx *= exp_(-6. * h);
      r->vz *= exp_(-6. * h);
      r->x += r->vx * h;
      r->z += r->vz * h;
      r->sp = hypot_(r->vx, r->vz);
      r->rot += clamp(angd(r->aim, r->rot), -7. * h, 7. * h);
      return;
    }
  } /* إتاحة الفرصة: يشير وهو يجري */
  Num tx = clamp(b->x * .85 - 4., -42., 42.);
  Num tz = clamp(b->z * .6 + ((b->z > 0.) ? -9. : 9.), -28., 28.);
  Num dx = tx - r->x;
  Num dz = tz - r->z;
  Num d = hypot_(dx, dz);
  Num v = ((d > 3.) ? min_(6.5, d * .8) : 0.);
  r->vx += ((tr(d) ? dx / d * v : 0.) - r->vx) * min_(1., h * 5.);
  r->vz += ((tr(d) ? dz / d * v : 0.) - r->vz) * min_(1., h * 5.);
  r->x += r->vx * h;
  r->z += r->vz * h;
  r->sp = hypot_(r->vx, r->vz);
  r->ph += r->sp * h * 6.2832 / STRIDE(r->sp);
  Num a = ((r->sp > .8) ? atan2_(r->vx, r->vz) : atan2_(b->x - r->x, b->z - r->z));
  r->rot += clamp(angd(a, r->rot), -7. * h, 7. * h);
}
Num Match::get_winner() {
  if (tr(this->pens) && tr(this->pens->over)) { return this->pens->win; }
  return ((this->score[0] == this->score[1]) ? -1. : ((this->score[0] > this->score[1]) ? 0. : 1.));
}
Dict<Arr<Arr<Num>>> FORMATIONS;
Arr<Num> NUMBERS;
void init_MatchManager() {
  FORMATIONS = FORMS;
  NUMBERS = NUMS;
}
}  // namespace g
