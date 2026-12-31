/* مولّد من ai/GoalkeeperAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Arr<Ref<DIVET>> DIVE;
/* توزيع الكرة: قصيرة لمدافع حر، أو سريعة إلى الجناح في المرتدة، أو طويلة إن ضغط الخصم. ينتظر إن لم يجد أحداً*/
void Match::keepThrow(Ref<Ent> p) {
  Num T = p->team;
  Num s = this->dir[T];
  Ref<Plan> K = this->plan(T);
  Arr<Ref<Ent>> foes = this->act(1. - T);
  Ref<Ent> m = und<Ref<Ent>>();
  Num bv = -9.;
  Str kind = s_pass;
  {
    auto _11 = this->act(T);
    for (size_t _12 = 0; _12 < _11.n(); _12++) {
      Ref<Ent> q = _11.v()[_12];
      if (q == p) { continue; }
      Num d = hypot_(q->x - p->x, q->z - p->z);
      if ((d < 7.) || (d > 58.)) { continue; }
      Num open = min_(9., this->near(q->x, q->z, foes, und<Ref<Ent>>())->_1);
      Bool hand = Bool(((((p->an == 7.) && (d > 14.)) && (d < CFG->keeper->throw_)) && (open > 4.)) &&
                       (this->lane(p->x, p->z, q->x, q->z, foes, und<Num>()) < 2.2));
      Bool far = Bool((d > 27.) || tr(hand));
      Num g = (tr(hand) ? min_(.93, .72 + open * .025) : this->passChance(p, q, q->x + q->vx * d / 15., q->z + q->vz * d / 15., far, foes, 9.));
      Num v = g * (.35 + this->worth(q->x * s, q->z)) - (1. - g) * ((tr(far) && !tr(hand)) ? .12 : .75) + open * .012 +
              ((tr(far) && !tr(hand)) ? K->long_ * .12 + (tr(K->counter) ? .08 : 0.) + ((K->press > .4) ? 0. : 0.) : (tr(K->keep) ? .08 : 0.)) +
              ((tr(far) && (q->tall > 4.)) ? .04 : 0.) + rnd(0., .06);
      if (v > bv) {
        bv = v;
        m = q;
        kind = (tr(far) ? s_lob : s_pass);
      }
    }
  }
  if (!tr(m)) {
    m = this->act(T).filter([&](Ref<Ent> q) -> Bool { return Bool(q->ln == s_fw); })[0];
  }
  Num d = (tr(m) ? hypot_(m->x - p->x, m->z - p->z) : 40.);
  Num a = (tr(m) ? atan2_(m->x - p->x, m->z - p->z) : s * M_PI / 2.);
  this->release(p, ((kind == s_pass) ? 7. : ((d < CFG->keeper->throw_) ? 8. : 9.)), a, [=, this]() mutable -> Num {
    this->passTo(p, m, kind, s, 0., 40., und<Bool>(), und<Str>(), und<Ref<PassTo>>());
    return und<Num>();
  });
}
/* الكرة تخرج من يديه بحركتها: 7 دحرجة على الأرض، 8 رمية من فوق الكتف، 9 ركلة من اليد. حتى تخرج تبقى حالته «ممسك» فلا يُنازَع عليها*/
void Match::release(Ref<Ent> p, Num mv, Num dir, Fun<Num()> fn) {
  auto go = [=, this]() mutable -> void {
    Bool held = Bool(p->an == 7.);
    p->hands = held;
    p->an = 0.;
    fn();
    if (tr(held) && (p->an == 1.)) {
      p->mv = mv;
      p->at = HIT[mv];
    }
  };
  if ((this->state != s_play) || (p->an != 7.)) {
    go();
    return;
  }
  if (tr(p->rel)) { return; }
  p->grab = und<Ref<Grab>>();
  p->at = 0.;
  p->mv = mv - 3.;
  p->side = ({
    Num _13 = p->foot;
    tr(_13) ? _13 : 1.;
  });
  p->rel = ({
    auto _o14 = mk<Rel>();
    _o14->t = HIT[mv];
    _o14->dir = dir;
    _o14->fn = go;
    _o14;
  });
  if (tr(this->path)) {
    this->on(s_release, ({
               auto _15 = mk<Ev>();
               _15->e_release = p;
               _15;
             }));
  }
}
/* لحظة التسديد: زمن رد فعله، وهل حجب أحد رؤيته، وخطأ تقديره الأول. لا يعرف أين ستذهب الكرة، بل يقدّر*/
void Match::sight(Ref<Ent> gk, Ref<Ent> by) {
  Ref<Keeper> Q = CFG->keeper;
  Ref<Ent> b = this->ball;
  Num D = (((this->human >= 0.) && !tr(this->hum(gk->team))) ? this->D->react : Q->react);
  Num wall = 0.;
  {
    auto _16 = this->pl;
    for (size_t _17 = 0; _17 < _16.n(); _17++) {
      Ref<Ent> o = _16.v()[_17];
      if ((tr(o->off) || (o == gk)) || (o == by)) { continue; }
      Num dx = gk->x - b->x;
      Num dz = gk->z - b->z;
      Num L = ({
        Num _18 = dx * dx + dz * dz;
        tr(_18) ? _18 : 1.;
      });
      Num u = ((o->x - b->x) * dx + (o->z - b->z) * dz) / L;
      if (((u > .08) && (u < .95)) && (hypot_(b->x + dx * u - o->x, b->z + dz * u - o->z) < .5)) { wall++; }
    }
  }
  gk->react = D + rnd(0., Q->reactRange) - (gk->gk - .8) * Q->reactSkill - (gk->rea - .78) * .1 + min_(2., wall) * .05;
  gk->reactKick = b->kick;
  Num e = Q->see * (1. + min_(3., wall) * Q->screen) * max_(.35, 1. + (.8 - gk->gk) * Q->skill);
  gk->eye = ({
    auto _o19 = mk<Eye>();
    _o19->z = gauss() * e;
    _o19->y = gauss() * e * .5;
    _o19;
  }); /* تسديدة قريبة: لا وقت للتفكير. رد فعل فقط، حسب صفته، وعلى ما يصل إليه وهو واقف */
  Ref<Reflex> F = Q->reflex;
  Num d = hypot_(gk->x - b->x, gk->z - b->z);
  gk->reflex =
      ((((d < F->far) && (wall < 2.)) && (rand_() < clamp(F->base + (gk->rea - .75) * F->rea + (gk->gk - .8) * F->gk, .05, .75))) ? b->kick : -1.);
}
/* تقديره الآن: يقترب من الحقيقة كلما اقتربت الكرة، ولا يرى الانحراف المتأخر إلا متأخراً*/
Ref<Guess> Match::guess(Ref<Ent> p, Ref<Ent> q, Num t) {
  Ref<Eye> e = ({
    Ref<Eye> _20 = p->eye;
    tr(_20) ? _20 : ({
      auto _o21 = mk<Eye>();
      _o21->z = 0.;
      _o21->y = 0.;
      _o21;
    });
  });
  Num k = clamp(t, 0., 1.1);
  return ({
    auto _o22 = mk<Guess>();
    _o22->z = q->z + e->z * k;
    _o22->y = max_(.1, q->y + e->y * k);
    _o22;
  });
}
void Match::keeper(Ref<Ent> p, Num h) {
  Ref<Ent> b = this->ball;
  Num s = this->dir[p->team];
  Num gx = -PL * s;
  Ref<Ent> own = b->owner;
  Num top = this->top(p) * .9;
  p->react = ({
               Num _23 = p->react;
               isU(_23) ? 0. : _23;
             }) -
             h;
  if ((own == p) && tr(p->feet)) { /* الكرة عند قدميه (تمريرة خلفية): يلعبها بقدمه قبل أن يصل الضغط */
    p->rel = und<Ref<Rel>>();
    p->holdT += h;
    auto _24 = this->near(p->x, p->z, this->field(1. - p->team), und<Ref<Ent>>());
    Ref<Ent> o = _24->_0;
    Num d = _24->_1;
    if (!tr(p->wind)) {
      if ((p->holdT > .9) || (d < 6.)) {
        p->feet = Bool(false);
        if ((d < 3.2) || ((p->com < .6) && (d < 5.))) {
          this->strike(
              p, ((d < CFG->ball->clear->near) ? 15. : 2.), atan2_(s, p->z * .05),
              [=, this]() mutable -> Num {
                this->clear(p, s,
                            sign_(({
                              Num _25 = p->z;
                              tr(_25) ? _25 : 1.;
                            })) *
                                .5,
                            und<Bool>());
                return und<Num>();
              },
              und<Num>(), und<Num>(), und<Str>());
        } else {
          this->keepThrow(p);
        }
      } else {
        this->setv(p, s, -p->z * .04, 1.6);
      }
    }
    return;
  }
  if (own == p) {
    if (tr(p->rel)) {
      p->ws = 0.;
      return;
    }
    if (p->an != 7.) {
      p->an = 7.;
      p->at = 0.;
      p->mv = 0.;
    }
    p->holdT += h;
    p->ws = 0.;
    p->rot += clamp(angd(((s > 0.) ? M_PI / 2. : -M_PI / 2.), p->rot), -5. * h, 5. * h);
    if (p->holdT > ({
          auto& _26 = p->wait;
          if (!tr(_26))
            _26 = rnd(CFG->keeper->hold[0], CFG->keeper->hold[1]) *
                  ((tr(this->plan(p->team)->final) && (this->plan(p->team)->lead > 0.)) ? 2. : (tr(this->plan(p->team)->counter) ? .6 : 1.));
          _26;
        })) {
      p->wait = 0.;
      this->keepThrow(p);
    };
    return;
  }
  if (p->an == 3.) { /* صدّها وبقيت حية قريبة: ينهض فوراً، ويقدر أن يرتمي مرة ثانية قبل أن يقف */
    Ref<Again> A = CFG->keeper->again;
    if ((((p->mv < 6.) && (p->at > (((p->mv == 3.) || (p->mv == 4.)) ? .36 : .66))) && !(tr(own) && (own->team == p->team))) &&
        (hypot_(b->x - gx, b->z) < A->near)) {
      p->at = 0.;
      p->dive = und<Ref<Dive>>();
      p->slow = 1.;
      if (((p->mv == 1.) || (p->mv == 2.)) || (p->mv == 5.)) {
        p->an = 0.;
        p->mv = 0.;
        return;
      } /* صدّها وهو على قدميه: لا يحتاج إلى النهوض */
      p->mv = 7.;
      p->vx *= .3;
      p->vz *= .3;
      this->on(s_again, ({
                 auto _27 = mk<Ev>();
                 _27->e_again = p;
                 _27;
               }));
    }
    p->ws = 0.;
    if (((p->mv != 7.) || (p->at < A->at)) || !((b->isShot == b->kick) && (b->vx * s < -3.))) { return; }
  }
  if (((!tr(own) && (b->isShot == b->kick)) && (b->vx * s < -3.)) &&
      (b->lastTeam != p->team)) { /* ظنها في جهة وجاءت من الأخرى، أو تأخر: في آخر لحظة يراها حيث هي ويمد جسمه إليها، ولا يبقى واقفاً وهي تمر بجانبه */
    {
      Ref<Reflex> F = CFG->keeper->reflex;
      Num t = (p->x - b->x) / b->vx;
      if ((((p->late != b->kick) && (p->an == 0.)) && (t > .02)) && (t < F->last)) {
        Ref<Ent> q = ({
          Ref<Ent> _28 = this->path.find([&](Ref<Ent> o) -> Bool { return Bool((o->x - p->x) * s <= 0.); });
          tr(_28) ? _28 : b;
        });
        Num dz = q->z - p->z;
        if ((((fabs(dz) > .32) || (q->y > 1.7)) && (fabs(dz) < F->beat)) && (q->y < 2.75)) {
          p->late = b->kick;
          this->dive(p, dz, q->y, max_(.1, t));
          return;
        }
      }
    }
    if ((p->react > 0.) || (p->reactKick != b->kick)) {
      p->ws = 0.;
      Ref<Reflex> F = CFG->keeper->reflex;
      Num t = (p->x - b->x) / b->vx;
      if (((p->reflex == b->kick) && (t > .02)) && (t < F->t)) {
        Ref<Ent> q = ({
          Ref<Ent> _29 = this->path.find([&](Ref<Ent> o) -> Bool { return Bool((o->x - p->x) * s <= 0.); });
          tr(_29) ? _29 : b;
        });
        Num dz = q->z - p->z;
        if (((fabs(dz) > .35) && (fabs(dz) < F->wide)) && (q->y < 2.3)) {
          p->reflex = -1.;
          this->dive(p, dz, q->y, max_(.1, t));
          this->on(s_reflex, ({
                     auto _30 = mk<Ev>();
                     _30->e_reflex = p;
                     _30;
                   }));
        }
      }
      return;
    }
    Num t = (p->x - b->x) / b->vx;
    Ref<Back> B = CFG->keeper->back; /* كرة ستمر فوق رأسه نحو المرمى: يتراجع إلى خطه وعينه عليها، ثم يقفز أو يرتمي هناك */
    if (t > -.05) {
      Ref<Ent> at = this->path.find([&](Ref<Ent> o) -> Bool { return Bool((o->x - p->x) * s <= 0.); });
      Ref<Ent> end = this->path.find([&](Ref<Ent> o) -> Bool { return Bool(o->x * s <= -PL + B->line); });
      if (((((tr(at) && tr(end)) && (at->y > B->over)) && (end->y < GH + .5)) && (fabs(end->z) < GW + 1.)) && ((p->x - gx) * s > B->line + .25)) {
        Num left = end->t - this->pathAge;
        Ref<Guess> g = this->guess(p, end, left);
        Num dz = g->z - p->z;
        if ((left < .3) && ((fabs(dz) > .75) || (g->y > 1.7))) {
          this->dive(p, dz, g->y, max_(.12, left));
          return;
        }
        p->look = Bool(true);
        this->go(p, gx + s * B->line, clamp(g->z, -GW, GW), top * B->v, .05);
        return;
      }
    }
    if ((t > 0.) && (t < 1.1)) {
      Ref<Ent> q = ({
        Ref<Ent> _31 = this->path.find([&](Ref<Ent> o) -> Bool { return Bool((o->x - p->x) * s <= 0.); });
        tr(_31) ? _31 : b;
      });
      Ref<Guess> g = this->guess(p, q, t);
      Num dz = g->z - p->z;
      if (fabs(g->z) > 5.2) {
        p->ws = 0.;
        return;
      }
      if (((fabs(dz) > CFG->keeper->dive->from) || (g->y > 1.85)) && (t < this->diveAt(p, dz, g->y))) {
        this->dive(p, dz, g->y, max_(.1, t));
        return;
      }
      this->setv(p, 0., dz, min_(4.2, fabs(dz) * 5.));
      return;
    }
  }
  Bool ch = Bool(tr(this->chase) && (this->chase[p->team][0] == p));
  if (((!tr(own) && tr(ch)) && (b->isShot != b->kick)) && tr(this->keeperZone(p, ({
                                                                                Ref<Ent> _32 = p->mp;
                                                                                tr(_32) ? _32 : b;
                                                                              })))) {
    Ref<Ent> q = ({
      Ref<Ent> _33 = p->mp;
      tr(_33) ? _33 : b;
    });
    Ref<Ent> o = this->chase[1. - p->team][0];
    Bool box = this->inBox(q, p->team);
    Bool high = Bool(({
                       Num _34 = q->y;
                       tr(_34) ? _34 : 0.;
                     }) > 1.1);
    Num m = (tr(box) ? (tr(high) ? CFG->keeper->cross->margin * (p->gk + p->pos) * .6 : .25)
                     : -(tr(this->thru()) ? CFG->ball->thru->sweep : CFG->keeper->sweep->margin) * (1.7 - p->com));
        /* بينية خلف خطه: يقرؤها ويخرج إليها أبكر */ /* في المنطقة: يخرج للعرضية إن سبق المهاجم. خارجها: يخرج كليبرو فقط إن كان متأكداً */
    if (((!tr(o) || !tr(o->mp)) || (q->t < o->mp->t + m)) || (tr(box) && (hypot_(b->x - gx, b->z) < 7.))) {
      this->go(p, q->x, q->z, top, .1);
      return;
    }
  }
  Ref<Out> O = CFG->keeper->out;
  Ref<Plan> KP = this->plan(p->team);
  Num out = clamp((hypot_(b->x - gx, b->z) - 6.) * O->k, O->min, O->max) +
            ((fabs(b->x - gx) > 48.) ? max_(0., KP->line) * .5 : 0.); /* خط دفاع متقدم: يتقدم معه */
  { /* الكرة بعيدة: يتقدم خلف دفاعه كما يفعل الحراس، فيلتقط الكرات الطويلة. وإن كانت مع الخصم تقدم أقل */
    Ref<Far> F = O->far;
    out += clamp((hypot_(b->x - gx, b->z) - F->from) * F->k, 0., F->max) * ((this->has == p->team) ? 1. : F->lose);
  } /* انفراد: يخرج بسرعة، ثم يرتمي على الكرة عند قدمي المهاجم */
  if (((tr(own) && (own->team != p->team)) && tr(this->inBox(own, p->team))) && (own->an != 7.)) {
    Num q = hypot_(p->x - b->x, p->z - b->z);
    Num gap = hypot_(b->x - own->x, b->z - own->z);
    if ((((q < CFG->keeper->feet->far) && (p->an == 0.)) && (({
                                                               Num _35 = p->rushT;
                                                               isU(_35) ? -1. : _35;
                                                             }) < this->t)) &&
        (hypot_(b->x - gx, b->z) < 15.)) {
      p->rushT = this->t + 2.2;
      this->smother(p, own, q, gap);
      return;
    }
  }
  if ((tr(own) && (own->team != p->team)) && tr(this->inBox(own, p->team))) {
    Num dd = this->near(b->x, b->z, this->field(p->team), und<Ref<Ent>>())->_1;
    Num d = hypot_(b->x - gx, b->z);
    if ((dd > 1.8) && (d < 15.)) {
      out = clamp(d * .55, 1., 8.);
    } else {
      out = clamp(d * .22, .7, 3.);
    }
    if (hypot_(p->x - b->x, p->z - b->z) < 2.6) {
      this->go(p, b->x, b->z, top, .1);
      return;
    }
  }
  Num dx = b->x - gx;
  Num d = ({
    Num _36 = hypot_(dx, b->z);
    tr(_36) ? _36 : 1.;
  });
  if ((tr(own) && (own->team != p->team)) && (d < O->shot)) {
    out = min_(out, O->near + d * O->slope);
  } /* من يحمل الكرة هنا يقدر أن يسدد من فوقه: لا يتقدم كثيراً */ /* مهاجم وصل بالكرة قرب المرمى: لا ينتظره على الخط، بل يتقدم إليه حتى يبقى بينهما
                                                                    متران، فيضيّق زاوية التسديد */
  if (((tr(own) && (own->team != p->team)) && (d < O->close)) && tr(this->inBox(own, p->team))) { out = clamp(d - O->gap, out, O->most); }
  this->go(p, gx + dx / d * out, clamp(b->z / d * out, -3.2, 3.2), ((hypot_(p->x - gx, p->z) > 5.) ? top : 4.6), .15);
}
/* أي تصدٍّ يناسب هذه الكرة؟ فوق العارضة، أو قفزة، أو بالساق، أو نجمة أمام مهاجم قريب، أو ارتماء كامل*/
Num Match::diveKind(Ref<Ent> p, Num dz, Num y) {
  Num az = fabs(dz);
  Ref<Ent> b = this->ball;
  Ref<ShotBy> by = this->shotBy;
  Bool near = Bool(tr(by) && (hypot_(by->p->x - p->x, by->p->z - p->z) < 8.));
  if (((y > 1.95) && (az < 1.5)) || ((y > 1.7) && (az < .75))) { return ((p->vx * this->dir[p->team] < -CFG->keeper->back->from) ? 8. : 5.); }
  if (((tr(near) && (az < 1.15)) && (y < 1.5)) && tr(fmod(b->kick, 3.))) { return 4.; }
  if (az >= 1.4) { return 0.; }
  return ((y > 1.4) ? 1. : ((y < .62) ? 3. : 2.));
}
/* كم يحتاج من الوقت: يرتمي في آخر لحظة ممكنة، وقبلها يتحرك على قدميه*/
Num Match::diveAt(Ref<Ent> p, Num dz, Num y) {
  Ref<DIVET> K = diveOf(this->diveKind(p, dz, y), y);
  Num v = CFG->keeper->dive->base + p->gk * CFG->keeper->dive->gk;
  return max_(K->at + .05, (fabs(dz) - K->ext) / v / .92 + .06);
}
/* بُعد الكرة عن متناول يديه الآن: صفر إن كانت بين جسمه وآخر ذراعه*/
Num Match::gap(Ref<Ent> p, Num dz, Num y) {
  if (isU(y)) y = 0.;
  if ((p->an != 3.) || !tr(p->dive)) { return fabs(dz); }
  Num A = DIVE[p->mv]->at;
  Num top = 2.5 - 1.9 * clamp((p->at - A - .12) / .25, 0., 1.); /* بعد أن يهبط لا يصل إلا إلى القريب من العشب */
  if (y > top) { return this->gap(p, dz, und<Num>()) + (y - top); }
  Num e = ({
    Num _37 = p->dive->ext;
    isU(_37) ? .5 : _37;
  });
  Num q = dz * sign_(p->side * this->dir[p->team]);
  if (((!tr(p->mv) && (p->at > .15)) && (q < -.25)) && (y < .6 + .5 * clamp((.45 - p->at) / .3, 0., 1.))) {
    return max_(0., -q - .85);
  } /* ساقاه تمتدان خلفه وهو يرتمي */
  return ((q > e) ? q - e : ((q < -.25) ? -q + .2 : 0.));
}
/* شكل التصدي من التسديدة نفسها، للعرض وحده: ارتفاعها، وبعدها عنه، ومن أين سُددت، وكم بقي له من الوقت*/
Num Match::diveLook(Ref<Ent> p, Num mv, Num az, Num y, Num t) {
  Ref<Look> L = CFG->keeper->look;
  Ref<ShotBy> by = this->shotBy;
  Num far = (tr(by) ? hypot_(by->p->x - p->x, by->p->z - p->z) : 20.);
  if ((mv == 1.) || (mv == 5.)) { return ((y > L->palm) ? 7. : 0.); }
  if (tr(mv)) { return 0.; }
  Bool late = Bool(((p->late == this->ball->kick) || (far < L->near)) || (t < L->late));
  if (y < L->low) { return ((tr(late) || (az < L->wide)) ? 2. : 1.); }
  if (y > L->top) { return 6.; }
  if (tr(late) && (y < L->high + .15)) { return 3.; }
  return ((y > L->high) ? 5. : ((az < L->wide) ? 3. : 4.));
}
void Match::dive(Ref<Ent> p, Num dz, Num y, Num t) { /* الجسم يقطع ما بقي بعد طول ذراعه، والحركة تبدأ من حيث تكتمل لحظة وصول الكرة */
  Num mv = this->diveKind(p, dz, y);
  Ref<DIVET> K = diveOf(mv, y);
  Num az = fabs(dz);
  Num v = clamp(max_(.12, az - K->ext) / t, .3, CFG->keeper->dive->base + p->gk * CFG->keeper->dive->gk) * sign_(dz);
  this->anim(p, 3., und<Num>());
  p->vx = ((mv == 8.) ? p->vx * .8 : 0.);
  p->dive = ({
    auto _o38 = mk<Dive>();
    _o38->y = clamp(y, .15, 2.4);
    _o38->ext = K->ext;
    _o38->k = this->diveLook(p, mv, az, y, t);
    _o38;
  });
  p->mv = mv;
  p->at = clamp(K->at - t, 0., K->at * .6);
  Num run = K->at - p->at;
  p->slow = clamp(run / t, .55, 1.); /* وقت أطول: يدفع بقدمه أبطأ، فيكتمل امتداده مع الكرة لا قبلها */
  p->vz = this->rootWarp(this->rootName(p), v * t, run, p->at) * min_(1., run / t);
  p->rot = ((this->dir[p->team] > 0.) ? M_PI / 2. : -M_PI / 2.);
  p->side = sign_(dz) * this->dir[p->team];
}
/* لمسها ولم يمنعها: تنزلق من يده وتكمل أبطأ ومنحرفة*/
void Match::squirm(Ref<Ent> p, Num dz, Num v) {
  Ref<Ent> b = this->ball;
  Ref<Touch2> C = CFG->keeper->touch;
  Num e = ({
    Num _39 = sign_(dz);
    tr(_39) ? _39 : 1.;
  });
  Num k = rnd(C->keep[0], C->keep[1]);
  b->vx *= k;
  b->vz = b->vz * k + e * rnd(C->side[0], C->side[1]);
  b->vy = ((b->y > .7) ? rnd(-1., 2.6) : rnd(.6, 3.));
  b->wx *= .2;
  b->wz *= .2;
  b->wy = rnd(-25., 25.);
  b->knuck = 0.;
  p->nut = b->kick;
  this->path = this->predict();
  this->pathAge = 0.;
  this->tick = 0.;
  this->on(s_graze, ({
             auto _40 = mk<Ev>();
             _40->e_graze = p;
             _40;
           }));
}
void Match::smother(Ref<Ent> p, Ref<Ent> o, Num q, Num gap) {
  Ref<Ent> b = this->ball;
  Bool u = Bool(tr(this->hum(o->team)) && (o == this->U[o->team]->ctl));
  Num k =
      clamp(.34 + (p->gk - .8) * 1.6 + (gap - .5) * .5 - (o->dri - .8) * .9 - ((o->boost > 0.) ? .2 : 0.) +
                ((tr(u) || (this->human < 0.)) ? 0. : Arr<Num>({.1, .04, 0., -.04})[this->cfg->diff]) - max_(0., q - 1.5) * CFG->keeper->feet->cost,
            .12, .75);
  this->anim(p, 3., und<Num>());
  p->slow = 1.;
  p->mv = 6.;
  p->dive = ({
    auto _o41 = mk<Dive>();
    _o41->y = .15;
    _o41;
  });
  p->rot = atan2_(b->x - p->x, b->z - p->z);
  p->side = ((rand_() < .5) ? 1. : -1.);
  Num l = ({
    Num _42 = q;
    tr(_42) ? _42 : 1.;
  });
  Num v = this->rootWarp(s_smoth, clamp(q - .2, 1.2, 2.2), .5, und<Num>());
  p->vx = (b->x - p->x) / l * v;
  p->vz = (b->z - p->z) / l * v;
  if (rand_() < k) {
    o->stun = max_(o->stun, .35);
    this->free();
    this->hold(p, 7.);
    this->on(s_rush, ({
               auto _43 = mk<Ev>();
               _43->e_rush = p;
               _43;
             }));
  } else {
    p->stun = .55;
  }
}
/* عرضية أو كرة عالية وسط الزحام: يبعدها بقبضتيه. وقد يخطئ التوقيت*/
Bool Match::punch(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  Num s = this->dir[p->team];
  p->tried = b->kick;
  this->anim(p, 16., und<Num>());
  p->at = .2;
  p->rot = atan2_(({
                    Num _44 = b->x - p->x;
                    tr(_44) ? _44 : s;
                  }),
                  b->z - p->z);
  if (rand_() > clamp(.93 + (p->gk - .8) * .5 - (tr(this->cfg->wet) ? .05 : 0.), .7, .98)) { return Bool(false); }
  Num a = atan2_(clamp(b->z, -12., 12.) + rnd(-9., 9.), 16.);
  Num v = rnd(10., 14.5);
  this->free();
  ({
    auto _45 = b;
    _45->vx = s * cos_(a) * v;
    _45->vz = sin_(a) * v;
    _45->vy = rnd(3.5, 6.);
    _45->wx = 0.;
    _45->wy = 0.;
    _45->wz = 0.;
    _45->knuck = 0.;
    _45->last = p;
    _45->lastTeam = p->team;
    _45->kind = s_clear;
    _45->target = und<Ref<Ent>>();
    _45->flags = und<SetK<Num>>();
    _45->passBy = und<Ref<Ent>>();
    _45;
  });
  b->kick++;
  p->cd = .6;
  this->path = this->predict();
  this->on(s_punch, ({
             auto _46 = mk<Ev>();
             _46->e_punch = p;
             _46;
           }));
  return Bool(true);
}
/* تفلت منه الكرة: تسقط أمامه حية*/
void Match::spill(Ref<Ent> p, Num v) {
  Ref<Ent> b = this->ball;
  Num s = this->dir[p->team];
  this->free();
  ({
    auto _47 = b;
    _47->vx = s * rnd(1.2, 2.8);
    _47->vz = ((rand_() < .7) ? sign_(({
                Num _48 = b->z;
                tr(_48) ? _48 : 1.;
              }))
                              : -sign_(({
                                  Num _49 = b->z;
                                  tr(_49) ? _49 : 1.;
                                }))) *
              rnd(.8, 3.4);
    _47->vy = rnd(.4, 1.8);
    _47->wx = 0.;
    _47->wy = 0.;
    _47->wz = 0.;
    _47->knuck = 0.;
    _47->last = p;
    _47->lastTeam = p->team;
    _47->kind = s_loose;
    _47->target = und<Ref<Ent>>();
    _47->flags = und<SetK<Num>>();
    _47;
  });
  b->kick++;
  p->cd = .75;
  b->reb = this->t;
  this->path = this->predict();
  this->on(s_spill, ({
             auto _50 = mk<Ev>();
             _50->e_spill = p;
             _50;
           }));
}
Bool Match::slip(Ref<Ent> p, Num v) {
  return Bool(rand_() < clamp((v - 9.) * .006 + (.92 - p->gk) * .28 + (tr(this->cfg->wet) ? .05 : 0.), .008, .22));
}
/* أين يحق له الذهاب إلى الكرة الحرة؟ منطقته، ومساحة أمامها إن كان خط الدفاع متقدماً*/
Bool Match::keeperZone(Ref<Ent> p, Ref<Ent> q) {
  if (tr(this->inBox(q, p->team))) { return Bool(true); }
  Ref<Sweep> W = CFG->keeper->sweep;
  Num s = this->dir[p->team];
  Num far = W->far + max_(0., this->tm[p->team]->L + 30.) * .3 + (p->com - .75) * W->bold;
  return ((q == this->ball) ? Bool((hypot_(q->x + PL * s, q->z) < far + 22.) && (this->ball->lastTeam != p->team))
                            : Bool(hypot_(q->x + PL * s, q->z) < far + 6.));
}
void Match::hold(Ref<Ent> p, Num how) {
  Ref<Ent> b = this->ball;
  this->own(p, s_hold);
  p->feet = Bool(false);
  p->holdT = 0.;
  Bool fly = Bool(p->an == 3.);
  p->fell = (((tr(fly) && (p->mv == 0.)) && (p->at > .2)) ? 0. : 1.);
  p->dive = und<Ref<Dive>>();
  p->rel = und<Ref<Rel>>();
  p->an = 7.;
  p->at = 0.;
  p->mv = ((tr(fly) && (p->fell == 0.)) ? 3. : ((b->y < .6) ? 1. : (((b->y > 1.7) && !tr(fly)) ? 2. : 0.)));
  p->fell = 1.;
  if (tr(how)) { p->mv = how; }
  Num fr = ((p->mv == 7.) ? .76 : .34);
  if ((p->mv == 3.) || (p->mv == 7.)) { p->wait = ((p->mv == 3.) ? rnd(2.2, 2.9) : rnd(1.6, 2.4)); }
  p->how = s_catch;
  p->grab = ({
    auto _o51 = mk<Grab>();
    _o51->t = 0.;
    _o51->x = b->x - p->x - sin_(p->rot) * fr;
    _o51->y = b->y - ({
                Num _52 = Arr<Num>({1.12, .3, 1.95, .3})[p->mv];
                isU(_52) ? .18 : _52;
              });
    _o51->z = b->z - p->z - cos_(p->rot) * fr;
    _o51;
  });
  if (tr(this->hum(p->team))) { this->U[p->team]->ctl = p; }
  this->on(s_catch, ({
             auto _53 = mk<Ev>();
             _53->e_catch = p;
             _53;
           }));
}
Bool Match::save(Ref<Ent> p, Num dx, Num dz, Num d, Num v) {
  Ref<Ent> b = this->ball;
  if ((v < 9.) || (b->isShot != b->kick)) {
    if ((((((d < 1.35) && (b->y > 1.55)) && (b->y < 2.95)) && (p->an != 3.)) && (b->lastTeam != p->team)) && (p->tried != b->kick)) {
      Num c = this->near(b->x, b->z, this->act(1. - p->team), und<Ref<Ent>>())->_1;
      if ((c < 2.1) || (v > 15.)) { return this->punch(p); }
    }
    if (p->tried == b->kick) { return Bool(false); }
    if ((d < 1.1) && (b->y < 2.5)) {
      if (((b->lastTeam != p->team) && (v > 8.)) && tr(this->slip(p, v))) {
        this->spill(p, v);
      } else if (tr(this->backPass(p))) {
        this->own(p, s_receive);
        p->feet = Bool(true);
        p->holdT = 0.;
        b->vx = (b->vy = (b->vz = 0.));
        (b->passBy = und<Ref<Ent>>()), b->flags = und<SetK<Num>>();
        if (tr(this->hum(p->team))) { this->take(p->team, p); }
        this->on(s_feet, ({
                   auto _54 = mk<Ev>();
                   _54->e_feet = p;
                   _54;
                 }));
      } else {
        this->hold(p, und<Num>());
      }
      return Bool(true);
    }
    return Bool(false);
  }
  if ((fabs(dx) > CFG->keeper->reach->front) || (p->tried == b->kick)) { return Bool(false); }
  Bool D = Bool(p->an == 3.);
  Num az = this->gap(p, dz, b->y);
  Ref<Keeper> Q = CFG->keeper;
  Num reach = (tr(D) ? Q->reach->dive : Q->reach->stand);
  if ((az > reach) || (b->y > ((tr(D) && ((p->mv == 5.) || (p->mv == 8.))) ? 2.7 : 2.45))) { return Bool(false); }
  p->tried = b->kick;
  Num pr =
      ((p->late == b->kick) ? Q->reflex->weak : 1.) *
          clamp(Q->save->base - v * Q->save->speed - (tr(D) ? Q->save->fly + az * Q->save->far : az * Q->save->wide) + (p->gk - .8) * Q->save->gk, .2,
                .97) *
          (((this->human >= 0.) && !tr(this->hum(p->team))) ? Arr<Num>({.8, .92, 1., 1.05})[this->cfg->diff] : 1.) +
      (tr(this->shotBy) ? clamp((this->t - this->shotBy->t - Q->save->from) * Q->save->time, 0., Q->save->max) : 0.);
      /* تسديدة بعيدة: وقت أطول ليتمركز */ /* الجسم صلب: ما أصاب جذعه يرتد عنه دائماً، وما لامس يده أو ساقه دون أن يصده يغيّر طريقه ويبطئ، وقد يدخل */
  Bool chest = Bool(!tr(D) && (fabs(dz) < Q->touch->chest));
  Bool limb = (tr(D) ? Bool(az < ((p->late == b->kick) ? Q->touch->late : Q->touch->dive)) : Bool(fabs(dz) < Q->touch->stand));
  if ((rand_() > pr) && !tr(chest)) {
    if (!tr(limb)) { return Bool(false); }
    this->squirm(p, dz, v);
    return Bool(true);
  }
  this->stats[p->team]->save++;
  if (tr(this->shotBy)) { this->shotBy->saved = Bool(true); }
  this->on(s_save, ({
             auto _55 = mk<Ev>();
             _55->e_save = p;
             _55;
           })); /* يمسكها إن أتته أمام يديه وبسرعة مقبولة. وبالساق أو بأطراف الأصابع يصدها فقط */
  Bool both = (tr(D) ? Bool((p->mv < 3.) && (az < .12)) : Bool(az < .8));
  if (tr(both) && (rand_() < (tr(D) ? Q->grip->fly : 1.) * clamp(1. - (v - Q->grip->v) * Q->grip->k, .08, 1.))) {
    if (tr(this->slip(p, v))) {
      this->spill(p, v);
    } else {
      this->hold(p, und<Num>());
    }
    return Bool(true);
  } /* يدفعها بعيداً عن المرمى: إلى الجانب، أو حول القائم إلى ركنية حين يكفي الوقت لتتجاوزه */
  Num s = this->dir[p->team];
  Num e = ({
    Num _56 = sign_(dz);
    tr(_56) ? _56 : 1.;
  });
  Num far = max_(.3, b->x * s + PL);
  Bool tips = Bool(tr(D) && ((((az > .1) || (p->mv == 5.)) || (p->mv == 8.)) || (p->mv == 0.)));
  Num go = clamp(v * Q->parry->keep, 3., 9.);
  Num need = (GW + .7 - b->z * e) * go / far;
  Num t0 = far / go;
  Num up = (GH + .32 - b->y) / t0 + GRAV * .5 * t0;
  if (((tr(D) && (b->y > 1.75)) && (up < Q->parry->up)) && (this->state == s_play)) {
    b->vx = -s * go;
    b->vz = b->vz * .25 + e * rnd(0., 1.5);
    b->vy = up + rnd(.3, 1.);
    p->how = s_over;
  } else if ((tr(tips) && (rand_() < Q->parry->p)) && (need < Q->parry->v)) { /* يحوّلها فوق العارضة */
    b->vx = -s * go;
    b->vz = e * max_(4., need + .8);
    b->vy = rnd(.5, 3.);
    p->how = s_round;
  } else { /* بأطراف أصابعه حول القائم */ /* إلى الجناح بعيداً عن المهاجمين، وبزاوية تتبع مهارته. قوية أو قليل المهارة: قد تفلت إلى الوسط */
    Num k = (((p->mv == 3.) && tr(D)) ? 1.25 : 1.);
    Ref<Block> B = Q->block;
    Bool bad = Bool(rand_() < clamp(B->bad + (.85 - p->gk) * B->gk + (v - 24.) * B->fast, .05, .5));
    Num a = (tr(bad) ? rnd(.1, .7) : rnd(B->a0, B->a1));
    Num w = clamp(v * rnd(B->v0, B->v1) * k, 5., 13.);
    Num g = (((!tr(bad) && (b->z * e < -1.5)) && (fabs(dz) < .35)) ? -e : e);
    b->vx = s * cos_(a) * w;
    b->vz = g * sin_(a) * w;
    b->reb = this->t;
    b->vy = ((tr(D) && (p->mv == 3.)) ? rnd(.2, 1.6) : rnd(.8, 3.6));
    p->how = ((tr(D) && (p->mv == 3.)) ? s_leg : s_block);
  } /* ترتد بقدر قوتها */
  b->wx = (b->wz = (b->wy = 0.));
  b->last = p;
  b->lastTeam = p->team;
  b->kick++;
  b->kind = s_loose;
  b->target = und<Ref<Ent>>();
  b->flags = und<SetK<Num>>();
  p->cd = .5;
  this->path = this->predict();
  return Bool(true);
}
void init_GoalkeeperAI() {
  /* حارس المرمى*/
  /* مدى كل تصدٍّ بالمتر من وسط الجسم إلى اليد (أو القدم)، ولحظة اكتماله. مقيسة من الحركات نفسها*/
  DIVE = Arr<Ref<DIVET>>({({
                            auto _o1 = mk<DIVET>();
                            _o1->ext = .97;
                            _o1->at = .36;
                            _o1;
                          }),
                          ({
                            auto _o2 = mk<DIVET>();
                            _o2->ext = .5;
                            _o2->at = .33;
                            _o2;
                          }),
                          ({
                            auto _o3 = mk<DIVET>();
                            _o3->ext = .8;
                            _o3->at = .33;
                            _o3;
                          }),
                          ({
                            auto _o4 = mk<DIVET>();
                            _o4->ext = .85;
                            _o4->at = .22;
                            _o4;
                          }),
                          ({
                            auto _o5 = mk<DIVET>();
                            _o5->ext = .55;
                            _o5->at = .2;
                            _o5;
                          }),
                          ({
                            auto _o6 = mk<DIVET>();
                            _o6->ext = .35;
                            _o6->at = .28;
                            _o6;
                          }),
                          ({
                            auto _o7 = mk<DIVET>();
                            _o7->ext = .5;
                            _o7->at = .25;
                            _o7;
                          }),
                          ({
                            auto _o8 = mk<DIVET>();
                            _o8->ext = .3;
                            _o8->at = .3;
                            _o8;
                          }),
                          ({
                            auto _o9 = mk<DIVET>();
                            _o9->ext = .4;
                            _o9->at = .28;
                            _o9;
                          })});
}
}  // namespace g
