/* مولّد من ai/OffBallMovementAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* التحرك بلا كرة: يهرب المهاجم خلف الدفاع، ويفتح الجناح العرض، ويقترب الوسط، وينطلق الظهير، ويسحب آخر مدافعاً.*/
void Match::attack(Num t, Num s, Ref<Ent> c, Arr<Ref<Ent>> all, Arr<Ref<Ent>> foes) {
  Ref<Plan> K = this->plan(t);
  Ref<TeamMind> T = this->tm[t];
  Ref<Runs> R = CFG->team->runs;
  Ref<Ent> b = this->ball;
  Ref<Ent> own = b->owner;
  Num lx = c->x * s;
  Num line = this->offLine(t);
  Num side = ({
    Num _1 = sign_(c->z);
    tr(_1) ? _1 : 1.;
  });
  Arr<Ref<Ent>> plan = Arr<Ref<Ent>>({});
  SetK<Ref<Ent>> left = SetK<Ref<Ent>>::of(all);
  Num nd = this->near(c->x, c->z, foes, und<Ref<Ent>>())->_1;
  Num D = (((this->human < 0.) || tr(this->hum(t))) ? 1. : this->D->think);
  Bool fast = Bool(((K->phase == s_counter) && (c->x * s < 40.)) && !(K->style == s_keep));
  auto put = [&](Ref<Ent> p, Num x, Num z, Num v, Str role) -> void {
    this->put(p, x, z, v, role);
    plan.push(p);
    left.del(p);
  };
  auto wide = [&](Ref<Ent> p) -> Bool { return Bool((fabs(p->base[1]) > .6) && (p->ln != s_df)); };
  Ref<Orders> O = CFG->team->orders;
  MapK<Ref<Ent>, Num> od = MapK<Ref<Ent>, Num>::make();
  auto is = [&](Ref<Ent> p, Str k) -> Bool { return Bool(toS(od.get(p)) == k); };
  T->runT -= .2; /* 1. ملء منطقة الجزاء عند العرضيات: القائم القريب، البعيد، نقطة الجزاء، وقوس المنطقة للكرة المرتدة */
  if ((lx > 24.) && (fabs(c->z) > 9.)) {
    Bool cut = Bool(lx > 45.);
    Arr<Arr<Num>> spots =
        Arr<Arr<Num>>({Arr<Num>({46.5, side * 3.4}), Arr<Num>({45.5, -side * 5.2}), Arr<Num>({41., side * .4}), Arr<Num>({34.5, -side * 5.})})
            .template map<Arr<Num>>([&](Arr<Num> _p0) -> Arr<Num> {
              Num x = _p0[0];
              Num z = _p0[1];
              return Arr<Num>({min_((tr(cut) ? min_(x, lx - 1.2) : x), line - .5), z});
            });
    Arr<Ref<Ent>> pool = all.filter([&](Ref<Ent> p) -> Bool {
      return Bool((((p->ln != s_df) && !tr(is(p, s_stay))) && !tr(is(p, s_wide))) && !((fabs(p->base[1]) > .6) && (sign_(p->base[1]) == side)));
    });
    this->assign(
        spots, pool,
        [&](Ref<Ent> p, Arr<Num> q) -> Num {
          return hypot_(q[0] * s - p->x, q[1] - p->z) - ((p->role == s_box) ? 3. : 0.) - ((p->ln == s_fw) ? 6. : 0.) - (tr(is(p, s_up)) ? O->up : 0.);
        },
        34.,
        [&](Ref<Ent> w, Arr<Num> q) -> void {
          put(w, q[0], q[1] + sin_(this->t * 1.7 + w->id) * 1.3, 1., s_box);
          if ((this->near(w->x, w->z, foes, und<Ref<Ent>>())->_1 > 2.4) && (rand_() < .12)) { w->call = .9; }
        });
  } /* 2. الظهير: من الخارج إن كان زميله في الداخل، ومن الداخل إن التصق زميله بالخط. لا يصعد إلا وخلفه من يحمي */
  Ref<Ent> fb = all.find([&](Ref<Ent> p) -> Bool {
    return Bool(
        ((!tr(is(p, s_stay)) && ((p->ln == s_df) || (((p->ln == s_mf) && (p->base[0] < -.05)) && (p->base[0] > -.2)))) && (fabs(p->base[1]) > .6)) &&
        (sign_(p->base[1]) == side));
  });
  Ref<Ent> gone = und<Ref<Ent>>();
  Bool go = Bool(tr(fb) && (tr(K->wings) || tr(is(fb, s_up))));
  if ((((((((tr(fb) && tr(left.has(fb))) && (lx > -6.)) && (lx < 43.)) && (fabs(c->z) > (tr(go) ? 7. : 12.))) && ((c->ln != s_df) || tr(go))) &&
        (this->hasT > (tr(go) ? .6 : 1.2))) &&
       (fb->stam > .35)) &&
      (this->behind(t, lx, fb) >= CFG->team->rest->min - (((K->mind > .5) || tr(is(fb, s_up))) ? 1. : 0.))) {
    Bool under = Bool(fabs(c->z) > ((fb->role == s_under) ? 20. : 25.));
    gone = fb;
    put(fb, min_(lx + 9., line - .5), (tr(under) ? side * (31. * R->underlap + 5.) : side * 31.), 1., (tr(under) ? s_under : s_over));
    if (((fb->x * s > lx - 1.) && (this->near(fb->x, fb->z, foes, und<Ref<Ent>>())->_1 > 4.)) && (rand_() < .25)) { fb->call = 1.; }
  } /* 3. الجري الحر الذي بدأ يستمر. ثم جري جديد: مستقيم أو قطري خلف الدفاع إلى أوسع ثغرة، مع زميل يسحب مدافعاً إلى الجهة الأخرى */
  Num running = 0.;
  {
    auto _2 = all;
    for (size_t _3 = 0; _3 < _2.n(); _3++) {
      Ref<Ent> p = _2.v()[_3];
      if ((tr(left.has(p)) && (p->run > 0.)) && tr(p->runTo)) {
        Str role = ((p->runK == s_back) ? s_drop : ((p->runK == s_decoy) ? s_decoy : s_run));
        if (p->role != role) {
          p->role = role;
          p->roleT = this->t;
        }
        plan.push(p);
        left.del(p);
        p->tx = p->runTo[0];
        p->tz = p->runTo[1];
        p->tv = 1.;
        running++;
      }
    }
  }
  Bool ready =
      Bool((tr(own) && (own->team == t)) && ((nd > 2.4) || ((cos_(angd(own->rot, ((s > 0.) ? M_PI / 2. : -M_PI / 2.))) > .3) && (nd > 1.5))));
  if (((((tr(ready) && (line < 42.)) && (lx > -20.)) && (T->runT <= 0.)) && !tr(own->wind)) &&
      (running < R->max + ((tr(fast) && tr(K->counter)) ? 1. : 0.))) {
    Ref<Ent> w = und<Ref<Ent>>();
    Num wv = 1.1;
    Arr<Num> to = und<Arr<Num>>();
    Num gap = 0.;
    Arr<Ref<Ent>> back = this->field(1. - t);
    {
      auto _4 = left.arr();
      for (size_t _5 = 0; _5 < _4.n(); _5++) {
        Ref<Ent> p = _4.v()[_5];
        if (((p->ln == s_df) || (p->stam < .3)) || tr(is(p, s_stay))) { continue; }
        Num px = p->x * s;
        Num d = hypot_(p->x - c->x, p->z - c->z);
        if ((((line - px > 13.) || (px > line + .3)) || (d > 36.)) || (d < 6.)) { continue; }
        {
          auto _6 = Arr<Num>({-11., -6., 0., 6., 11.});
          for (size_t _7 = 0; _7 < _6.n(); _7++) {
            Num dz = _6.v()[_7];
            Num x = min_(line + 11., 49.);
            Num z = clamp(p->z + dz, -29., 29.);
            Num v = min_(9., this->near(x * s, z, back, und<Ref<Ent>>())->_1) * .3 +
                    clamp(this->lane(c->x, c->z, x * s, z, back, und<Num>()), -1., 2.) * .7 + ((p->ln == s_fw) ? .7 : 0.) +
                    (tr(is(p, s_up)) ? 1.2 : 0.) + p->pace + (p->pos - .75) - fabs(z) * .02 - fabs(dz) * .03;
            if (v > wv) {
              wv = v;
              w = p;
              to = Arr<Num>({x * s, z});
              gap = dz;
            }
          }
        }
      }
    }
    auto start = [&](Ref<Ent> p, Str k, Num x, Num z, Num d) -> void {
      p->run = d;
      p->runTo = Arr<Num>({x, z});
      p->runK = k;
      Ref<Fake> F = R->fake;
      p->fake =
          (((((k != s_back) && (k != s_decoy)) && (this->near(p->x, p->z, foes, und<Ref<Ent>>())->_1 < F->near)) && (rand_() < F->odds)) ? F->t : 0.);
      p->slack = gauss() * (1.25 - p->pos) * 1.1;
      put(p, x * s, z, 1., ((k == s_back) ? s_drop : ((k == s_decoy) ? s_decoy : s_run)));
      p->tx = x;
      p->tz = z;
    };
    if (tr(w)) {
      w->call = 1.4;
      Num px = w->x * s;
      Num pz = w->z;
      start(w, ((fabs(gap) > 5.) ? s_diagonal : s_forward), to[0], to[1], rnd(1.7, 2.5));
      T->runT = rnd(R->every[0], R->every[1]) * D * K->runs * (tr(fast) ? (tr(K->counter) ? .35 : .7) : 1.);
      if (rand_() < R->decoy) {
        Ref<Ent> d = und<Ref<Ent>>();
        Num dv = 18.;
        {
          auto _8 = left.arr();
          for (size_t _9 = 0; _9 < _8.n(); _9++) {
            Ref<Ent> p = _8.v()[_9];
            if ((((p->ln == s_df) || (p->stam < .35)) || tr(is(p, s_stay))) || tr(is(p, s_wide))) { continue; }
            Num x = p->x * s;
            Num v = fabs(x - px) + fabs(p->z - pz) * .5;
            if (((line - x < 16.) && (x < line)) && (v < dv)) {
              dv = v;
              d = p;
            }
          }
        }
        if (tr(d)) {
          Num k = ({
            Num _10 = sign_(d->z - to[1]);
            tr(_10) ? _10 : 1.;
          });
          start(d, s_decoy, min_(line + 5., 48.) * s, clamp(d->z + k * 9., -30., 30.), rnd(1.4, 2.));
        }
      }
    } else {
      T->runT = .4;
    }
  } /* النزول للاستلام: مهاجم مراقَب عن قرب يترك الخط ويطلبها بين الخطوط، فيجر مدافعه أو يستدير حراً */
  if ((((tr(own) && (own->team == t)) && (lx < line - 15.)) && !tr(fast)) && (rand_() < R->drop * ((K->hold > 0.) ? 1.8 : 1.))) {
    {
      auto _11 = left.arr();
      for (size_t _12 = 0; _12 < _11.n(); _12++) {
        Ref<Ent> p = _11.v()[_12];
        if (((p->ln != s_fw) || tr(wide(p))) || (this->near(p->x, p->z, foes, und<Ref<Ent>>())->_1 > 2.6)) { continue; }
        p->run = rnd(1.2, 1.7);
        p->runK = s_back;
        p->runTo = Arr<Num>({clamp(max_(lx + 9., p->x * s - 9.), -45., line - 3.) * s, clamp(p->z * .5 + c->z * .5, -26., 26.)});
        p->call = 1.;
        plan.push(p);
        left.del(p);
        p->role = s_drop;
        p->roleT = this->t;
        p->tx = p->runTo[0];
        p->tz = p->runTo[1];
        p->tv = .95;
        break;
      }
    }
  }
  if (tr(gone)) {
    Ref<Ent> w = und<Ref<Ent>>();
    Num wd = 26.;
    {
      auto _13 = left.arr();
      for (size_t _14 = 0; _14 < _13.n(); _14++) {
        Ref<Ent> p = _13.v()[_14];
        if ((p->ln != s_mf) || tr(is(p, s_up))) { continue; }
        Num d = hypot_(p->x * s - (lx - 9.), p->z - side * 21.) + (p->base[0] + .4) * 12. - ((p->cov == gone->id) ? 5. : 0.);
        if (d < wd) {
          wd = d;
          w = p;
        }
      }
    }
    if (tr(w)) {
      w->cov = gone->id;
      put(w, clamp(lx - 10., -36., 22.), side * 20., .9, s_rest);
    }
  } /* الظهير صعد: لاعب وسط يحل مكانه حتى يعود */ /* 4. مثلثات حول حامل الكرة: أقرب ثلاثة يفتحون زوايا. وإن لم يكن خلفه أحد نزل واحد منهم خياراً خلفياً
                                                   */
  Arr<Tup<Num, Ref<Ent>>> nearest =
      left.arr()
          .copy()
          .filter([&](Ref<Ent> p) -> Bool {
            return Bool((((p->base[0] > -.66) || (lx < -18.)) && (!tr(is(p, s_stay)) || (lx < 0.))) && !(tr(is(p, s_wide)) && (fabs(c->z) < 14.)));
          })
          .template map<Tup<Num, Ref<Ent>>>([&](Ref<Ent> p) -> Tup<Num, Ref<Ent>> {
            return ({
              auto _15 = mk<TupO<Num, Ref<Ent>>>();
              _15->_0 = hypot_(p->x - c->x, p->z - c->z) + ((tr(wide(p)) && (sign_(p->base[1]) != side)) ? 14. : 0.) + ((p->ln == s_df) ? 6. : 0.) -
                        (((p->role == s_sup) || (p->role == s_back)) ? 4. : 0.);
              _15->_1 = p;
              _15;
            });
          })
          .filter([&](Tup<Num, Ref<Ent>> q) -> Bool { return Bool(q->_0 < 27.); })
          .sort([&](Tup<Num, Ref<Ent>> x, Tup<Num, Ref<Ent>> y) -> Num { return x->_0 - y->_0; })
          .slice(0., ((nd < CFG->team->support->trap) ? CFG->team->support->many + 1. : CFG->team->support->many));
  Bool safe = Bool(lx < -24.);
  if (!tr(safe)) {
    {
      auto _16 = all;
      for (size_t _17 = 0; _17 < _16.n(); _17++) {
        Ref<Ent> p = _16.v()[_17];
        if (((p->x * s < lx - 2.) && (hypot_(p->x - c->x, p->z - c->z) < 17.)) && (this->lane(c->x, c->z, p->x, p->z, foes, und<Num>()) > .8)) {
          safe = Bool(true);
          break;
        }
      }
    }
  }
  nearest.each([&](Tup<Num, Ref<Ent>> _p0, Num i) -> void {
    Ref<Ent> p = _p0->_1;
    Bool back = Bool(!tr(safe) && (i == nearest.len() - 1.));
    Arr<Arr<Num>> pts = Arr<Arr<Num>>({});
    Num a0 = (tr(back) ? atan2_(-1., -c->z * .02) : atan2_(p->x * s - lx, p->z - c->z));
    for (Num k = 0.; k < 12.; k++) {
      {
        auto _18 =
            (tr(K->keep) ? ((nd < 3.) ? Arr<Num>({8., 12.}) : Arr<Num>({10., 15.})) : ((nd < 3.) ? Arr<Num>({8., 12.}) : Arr<Num>({11., 16.})));
        for (size_t _19 = 0; _19 < _18.n(); _19++) {
          Num q = _18.v()[_19];
          Num a = k * M_PI / 6. + .26;
          Num X = lx + cos_(a) * q;
          Num Z = c->z + sin_(a) * q;
          Num da = fabs(angd(M_PI / 2. - a, a0));
          if ((fabs(Z) > PW - 1.5) || (tr(back) && (X > lx - 1.))) { continue; }
          pts.push(Arr<Num>({X, Z, da * da * CFG->team->support->turn}));
        }
      }
    } /* وخطوات قصيرة من مكانه: غالباً تكفي ليخرج من ظل المدافع */
    Ref<Support> N = CFG->team->support;
    {
      auto _20 = Arr<Num>({2.5, 5.});
      for (size_t _21 = 0; _21 < _20.n(); _21++) {
        Num r = _20.v()[_21];
        for (Num k = 0.; k < 8.; k++) {
          Num X = p->x * s + cos_(k * M_PI / 4.) * r;
          Num Z = p->z + sin_(k * M_PI / 4.) * r;
          Num d = hypot_(X - lx, Z - c->z);
          if ((((d < N->near) || (d > N->far)) || (fabs(Z) > PW - 1.5)) || (tr(back) && (X > lx - 1.))) { continue; }
          pts.push(Arr<Num>({X, Z, 0.}));
        }
      }
    } /* كل الزوايا حوله داخل الملعب، والأقرب إلى زاويته الحالية أفضل */
    Str role = (tr(back) ? s_back : s_sup);
    Arr<Num> q = this->space(p, pts, c, foes, plan, s, line, role);
    Num open = this->near(p->x, p->z, foes, und<Ref<Ent>>())->_1;
    Bool hid = Bool(this->openGap(c->x, c->z, p->x, p->z, foes) <
                    CFG->team->support->hid); /* مختبئ خلف خصم: يخرج إلى خط التمرير بسرعة. ومن خطه مفتوح يتحرك بهدوء */
    put(p, q[0], q[1], (tr(hid) ? 1. : (((nd < 3.) || tr(fast)) ? .95 : .8)), role);
    if ((((tr(own) && (open > 3.4)) && (nd < 3.2)) && (this->lane(c->x, c->z, p->x, p->z, foes, und<Num>()) > .8)) && (rand_() < .3)) {
      p->call = .8;
    }
  }); /* 5. الباقون: عرض الملعب، وعمق، وحماية خلفية. وإن انطلق الظهير من الخارج دخل الجناح ليفرغ له الخط */
  {
    auto _22 = left.arr().copy();
    for (size_t _23 = 0; _23 < _22.n(); _23++) {
      Ref<Ent> p = _22.v()[_23];
      auto _24 = this->anchor(p, Bool(true));
      Num ax = _24[0];
      Num az = _24[1];
      Num x = ax * s + (tr(is(p, s_up)) ? O->up : 0.);
      Num z = az;
      if ((p->ln == s_mf) && tr(is(p, s_stay))) {
        put(p, clamp(min_(x, lx - 8.), -38., 16.), z, .75, s_rest);
        continue;
      }
      if (p->ln == s_df) {
        Num u = (tr(is(p, s_up)) ? O->up : (tr(is(p, s_stay)) ? -O->up * .6 : 0.));
        x = min_(x + min_(0., u), ((lx - 9. + u > -30.) ? lx - 9. + u : x));
        x = clamp(x + K->line * .6, -42., 12. + K->line * .5 + u);
        if (tr(is(p, s_wide))) { z = sign_(p->base[1]) * 30.5; }
        if (fabs(p->base[1]) < .5) {
          Ref<Ent> o = und<Ref<Ent>>();
          Num od = 1000000000.;
          {
            auto _25 = foes;
            for (size_t _26 = 0; _26 < _25.n(); _26++) {
              Ref<Ent> f = _25.v()[_26];
              if (f->ln == s_fw) {
                Num d = hypot_(f->x - p->x, f->z - p->z);
                if (d < od) {
                  od = d;
                  o = f;
                }
              }
            }
          }
          if (tr(o) && (lx > -10.)) {
            z = z * .55 + o->z * .45;
            x = min_(x, max_(-40., o->x * s - 3.));
          }
        }
        put(p, x, z, .75, s_rest);
        continue;
      }
      Str role = s_free;
      if (tr(is(p, s_wide))) {
        z = sign_(p->base[1]) * 31.5;
      } else if (tr(wide(p))) {
        Bool same = Bool(sign_(p->base[1]) == side);
        if (((tr(same) && tr(gone)) && (gone->role == s_over)) && (p != c)) {
          z = side * 13.;
          x = min_(lx + 11., line - 1.);
          role = s_space;
        } else {
          z = sign_(p->base[1]) * (((tr(same) || (fabs(c->z) < 10.)) || tr(K->wings)) ? (tr(K->wings) ? 31.5 : 29.5) * min_(1., K->width) : 19.);
        }
      }
      Arr<Arr<Num>> pts = Arr<Arr<Num>>({Arr<Num>({x, z, 0.}), Arr<Num>({x + 5., z, .3}), Arr<Num>({x - 5., z, .3}), Arr<Num>({x, z + 5., .3}),
                                         Arr<Num>({x, z - 5., .3}), Arr<Num>({x + 4., z - 4., .4}), Arr<Num>({x - 4., z + 4., .4})});
      Arr<Num> q = this->space(p, pts, c, foes, plan, s, line, role);
      put(p, q[0], q[1], (tr(fast) ? 1. : ((role == s_space) ? .9 : .8)), role);
      if (((tr(own) && (this->hasT > 1.)) && (this->near(p->x, p->z, foes, und<Ref<Ent>>())->_1 > 7.)) && (rand_() < .06)) { p->call = 1.; }
    }
  }
}
void init_OffBallMovementAI() {}
}  // namespace g
