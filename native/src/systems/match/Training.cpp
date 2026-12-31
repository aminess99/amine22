/* مولّد من gameplay/Training.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* التدريب: تمارين قصيرة تتكرر، ولكل محاولة نتيجة. النوع في cfg.drill:
   freekick ضربة حرة | corner ركنية | pen ركلة جزاء | keep صدّ ركلات الجزاء | duel انفراد بالحارس | dribble مراوغة مدافعين | defend قطع الكرة
   cfg.side: الجهة (0 متنوعة، 1 يسار، 2 وسط، 3 يمين)، cfg.far: البعد (0 متنوع، 1 قريب، 2 متوسط، 3 بعيد). الأرقام في CFG.drill*/
void Match::startDrill() {
  this->dr = ({
    auto _o1 = mk<Drill>();
    _o1->kind = this->cfg->drill;
    _o1->team = ((this->cfg->drill == s_defend) ? 1. : 0.);
    _o1->n = 0.;
    _o1->ok = 0.;
    _o1->run = 0.;
    _o1->best = 0.;
    _o1->t = 0.;
    _o1->lost = 0.;
    _o1->res = sE;
    _o1->win = Bool(false);
    _o1;
  });
  this->adv = und<Ref<Adv>>();
  this->dir = Arr<Num>({1., -1.});
  if ((this->dr->kind == s_pen) || (this->dr->kind == s_keep)) {
    this->pens = ({
      auto _o2 = mk<Pens>();
      _o2->r = Arr<Arr<Num>>({Arr<Num>({}), Arr<Num>({})});
      _o2->turn = ((this->dr->kind == s_keep) ? 1. : 0.);
      _o2->n = Arr<Num>({0., 0.});
      _o2->over = Bool(false);
      _o2;
    });
  }
  this->nextDrill();
}
/* محاولة جديدة: الكل مرتاح وبلا بطاقات، والكرة في مكان جديد*/
void Match::nextDrill() {
  Ref<Drill> d = this->dr;
  Str k = d->kind;
  d->t = 0.;
  d->lost = 0.;
  d->res = sE;
  this->adv = und<Ref<Adv>>();
  this->shotBy = und<Ref<ShotBy>>();
  this->sp = und<Ref<SetPiece>>();
  this->late.setLen(0.);
  this->has = -1.;
  this->tick = 0.;
  {
    auto _3 = this->U;
    for (size_t _4 = 0; _4 < _3.n(); _4++) {
      Ref<Mine> u = _3.v()[_4];
      u->buf = und<Ref<Buf>>();
    }
  }
  this->ball->inNet = Bool(false);
  {
    auto _5 = this->pl;
    for (size_t _6 = 0; _6 < _5.n(); _6++) {
      Ref<Ent> p = _5.v()[_6];
      p->stam = (p->fit = (p->puff = 1.));
      p->hurt = 0.;
      p->yel = 0.;
      p->sent = Bool(false);
      p->holdT = 0.;
      p->call = 0.;
      this->place(p, p->x, p->z, und<Num>());
    }
  }
  if ((k == s_pen) || (k == s_keep)) {
    this->pens->r[this->pens->turn].setLen(0.);
    this->nextPen();
    return;
  }
  if ((k == s_freekick) || (k == s_corner)) {
    Arr<Num> q = ((k == s_corner) ? this->cornerSpot() : this->freeSpot());
    this->pend = ({
      auto _o7 = mk<Pend>();
      _o7->type = k;
      _o7->team = 0.;
      _o7->x = q[0];
      _o7->z = q[1];
      _o7->card = und<Str>();
      _o7->p = und<Ref<Ent>>();
      _o7->quick = Bool(false);
      _o7->hurt = Bool(false);
      _o7->want = Bool(false);
      _o7->slow = Bool(false);
      _o7;
    });
    this->arrange();
    return;
  }
  this->openDrill(d->team, ((k == s_duel) ? CFG->drill->duel : CFG->drill->dribble), Bool(k != s_duel));
}
/* الجهة كما يراها من يهاجم: اليمين جهة z الموجبة*/
Num Match::sideOf() {
  Num s = this->cfg->side;
  return ((s == 1.) ? -1. : ((s == 2.) ? 0. : ((s == 3.) ? 1. : floor(rand_() * 3.) - 1.)));
}
Arr<Num> Match::cornerSpot() {
  Num s = this->cfg->side;
  return Arr<Num>({PL - .3, ((s == 1.) ? -1. : ((s == 3.) ? 1. : ((rand_() < .5) ? -1. : 1.))) * (PW - .3)});
}
Arr<Num> Match::freeSpot() {
  Ref<Free> F = CFG->drill->free;
  Num f = this->cfg->far;
  Num D = F->dist[((f > 0.) ? f - 1. : floor(rand_() * 3.))] + rnd(-1., 1.);
  Num w = this->sideOf();
  Num z = (tr(w) ? w * rnd(F->wide[0], F->wide[1]) : rnd(-F->mid, F->mid));
  return Arr<Num>({PL - max_(F->box, sqrt(max_(0., D * D - z * z))), z});
}
/* لعب مفتوح: المهاجم ومعه الكرة، وأمامه الحارس وحده أو معه مدافعان، والبقية خلفه يلحقون به. A الفريق المهاجم*/
void Match::openDrill(Num A, Ref<OpenDrill> C, Bool men) {
  Num s = this->dir[A];
  Num x = rnd(C->x[0], C->x[1]);
  Num z = (this->sideOf() * .7 + rnd(-.3, .3)) * C->z;
  Num face = atan2_(s, 0.);
  Arr<Ref<Ent>> mates = this->act(A);
  Arr<Ref<Ent>> foes = this->act(1. - A);
  Ref<Ent> P = this->pl[A * 11. + 9.];
  this->resetBall((x + .7) * s, z);
  {
    auto _8 = mates;
    for (size_t _9 = 0; _9 < _8.n(); _9++) {
      Ref<Ent> p = _8.v()[_9];
      this->place(p, (tr(p->i) ? (x - C->mates - (fmod(p->i * 5., 11.)) * 1.6) * s : -50.5 * s), (tr(p->i) ? -27. + p->i * 5. : 0.), face);
    }
  }
  {
    auto _10 = foes;
    for (size_t _11 = 0; _11 < _10.n(); _11++) {
      Ref<Ent> p = _10.v()[_11];
      this->place(p, (tr(p->i) ? (x - C->back - (fmod(p->i * 7., 11.)) * 1.3) * s : 50.5 * s), (tr(p->i) ? 27. - p->i * 5. : 0.), face);
    }
  }
  if (tr(men)) {
    this->place(foes[2], (x + C->men[0]) * s, z * .8 + rnd(-1., 1.), -face);
    this->place(foes[3], (x + C->men[1]) * s, z * .45 + rnd(-2., 2.), -face);
  }
  this->place(P, x * s, z, face);
  this->setState(s_play);
  this->own(P, s_receive);
  this->ball->lastTeam = A;
  this->has = A;
  this->take(0., (tr(A) ? foes[2] : P));
  this->on(s_drill, ({
             auto _12 = mk<Ev>();
             _12->e_drill = this->dr->kind;
             _12;
           }));
}
/* هل انتهت المحاولة؟ ضاعت الكرة، أو ابتعدت، أو طال الوقت*/
void Match::drillStep(Num h) {
  Ref<Drill> d = this->dr;
  Ref<Ent> b = this->ball;
  Ref<Ent> o = b->owner;
  Ref<Drill2> C = CFG->drill;
  Num s = this->dir[d->team];
  d->t += h;
  d->lost = ((tr(o) && (o->team != d->team)) ? d->lost + h : 0.);
  if (d->lost > C->lost) {
    this->drillEnd((tr(o->i) ? s_lost : s_save));
  } else if ((b->x * s < C->away) && (d->t > 1.)) {
    this->drillEnd(s_lost);
  } else if (d->t > C->limit) {
    this->drillEnd(s_time);
  }
}
/* توقف اللعب أثناء التمرين: خطأ أو تسلل أو كرة خارج الملعب*/
void Match::drillDead(Num team, Ref<Info> info) {
  Ref<Drill> d = this->dr;
  this->drillEnd(((tr(info) && tr(info->foul)) ? ((team == d->team) ? s_foul : s_lost) : ((tr(info) && tr(info->offside)) ? s_offside : s_miss)));
}
/* res: goal هدف، miss خارج المرمى، save أمسكها الحارس، lost قُطعت، foul خطأ على من يهاجم، offside تسلل، time انتهى الوقت*/
void Match::drillEnd(Str res) {
  if (tr(this->dr->res)) { return; }
  this->free();
  this->adv = und<Ref<Adv>>();
  this->ball->inNet = Bool(res == s_goal);
  this->drillTally(res);
  this->setState(s_drill);
}
/* في الهجوم ينجح الهدف وحده، وفي الدفاع ينجح كل ما عدا الهدف والخطأ. والخطأ على مهاجمك لا يُحسب: تُعاد المحاولة*/
void Match::drillTally(Str res) {
  Ref<Drill> d = this->dr;
  Bool def = Bool((d->kind == s_defend) || (d->kind == s_keep));
  Bool again = Bool((res == s_foul) && !tr(def));
  d->res = res;
  d->win = (tr(def) ? Bool((res != s_goal) && (res != s_foul)) : Bool(res == s_goal));
  if (!tr(again)) {
    d->n++;
    if (tr(d->win)) {
      d->ok++;
      d->run++;
      d->best = max_(d->best, d->run);
    } else {
      d->run = 0.;
    }
  }
  this->on(s_drillEnd, ({
             auto _o14 = mk<Ev>();
             _o14->out = res;
             _o14->win = d->win;
             _o14;
           }));
}
/* بين المحاولتين: الكرة تكمل طريقها واللاعبون يهدؤون*/
void Match::drillRest(Num h) {
  Num T = CFG->drill->after;
  stepBall(this->ball, h, ({
             auto _o15 = mk<StepBall>();
             _o15->bounce = [=, this]() mutable -> void {};
             _o15->sub = [=, this](Num k) mutable -> Num { return this->net(k); };
             _o15;
           }));
  this->idle(h, und<Ref<Ent>>());
  if ((this->st > T - .28) && !tr(this->cut)) {
    this->cut = Bool(true);
    this->on(s_cut, nullptr);
  }
  if (this->st > T) {
    this->cut = Bool(false);
    this->nextDrill();
  }
}
void init_Training() {}
}  // namespace g
