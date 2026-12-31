/* مولّد من league.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Arr<Arr<Str>> CLUBS;
Arr<Ref<DIVT>> DIV;
Arr<Num> PRIZE;
Ref<Nation> kitPair(Str a, Str b, Str pat) {
  auto lum = [&](Str h) -> Num {
    return rgbOf(h).template reduce<Num>([&](Num s, Num v, Num i) -> Num { return s + v * Arr<Num>({.3, .59, .11})[i]; }, 0.);
  };
  auto num = [&](Str c) -> Str { return ((lum(c) > 140.) ? s51_ : s6_); };
  return ({
    auto _o5 = mk<Nation>();
    _o5->home = ({
      auto _o6 = mk<TK>();
      _o6->a = a;
      _o6->b = b;
      _o6->pat = pat;
      _o6->sh = b;
      _o6->so = a;
      _o6->num = num(a);
      _o6;
    });
    _o5->away = ({
      auto _o7 = mk<TK>();
      _o7->a = ((lum(a) > 170.) ? s756_ : s7_);
      _o7->b = a;
      _o7->pat = s_side;
      _o7->sh = ((lum(a) > 170.) ? s756_ : s7_);
      _o7->so = a;
      _o7->num = ((lum(a) > 170.) ? s6_ : s51_);
      _o7;
    });
    _o5;
  });
}
Ref<Nation> clubTeam(Num i, Num div, Num sea) {
  auto _8 = CLUBS[i];
  Str n = _8[0];
  Str a = _8[1];
  Str b = _8[2];
  Str pat = _8[3];
  Str r = _8[4];
  Fun<Num()> q = seeded(hash(cat(n, div, sea)));
  Num s = DIV[div]->s;
  auto v = [&]() -> Num { return rint_(s + (q() - .5) * 8.); };
  return ({
    auto _o9 = mk<Nation>();
    _o9->id = cat(s_c, i, s_d, div, s_s, sea);
    _o9->n = n;
    _o9->r = r;
    _o9->att = v();
    _o9->mid = v();
    _o9->def = v();
    if (auto _m = kitPair(a, b, pat)) _o9->merge(*_m);
    _o9;
  });
}
/* جدول الجولات بطريقة الدوران*/
Arr<Arr<Arr<Num>>> fixtures() {
  Arr<Num> o = Arr<Num>({0., 1., 2., 3., 4., 5., 6., 7.});
  Arr<Arr<Arr<Num>>> R = Arr<Arr<Arr<Num>>>({});
  for (Num r = 0.; r < 7.; r++) {
    R.push(Arr<Num>({0., 1., 2., 3.}).template map<Arr<Num>>([&](Num k) -> Arr<Num> {
      return (tr(fmod(r + k, 2.)) ? Arr<Num>({o[7. - k], o[k]}) : Arr<Num>({o[k], o[7. - k]}));
    }));
    o.splice(1., 0., {o.pop()});
  }
  return ({
    Arr<Arr<Arr<Num>>> _10({});
    _10.pushA(R);
    _10.pushA(R.template map<Arr<Arr<Num>>>([&](Arr<Arr<Num>> l) -> Arr<Arr<Num>> {
      return l.template map<Arr<Num>>([&](Arr<Num> _p0) -> Arr<Num> {
        Num a = _p0[0];
        Num b = _p0[1];
        return Arr<Num>({b, a});
      });
    }));
    _10;
  });
}
Ref<NewLeague> newLeague(Num div, Num sea, Fun<Num()> r) {
  Arr<Num> ids = CLUBS.template map<Num>([&](Arr<Str> _, Num i) -> Num { return i; });
  for (Num i = ids.len() - 1.; i > 0.; i--) {
    Num j = (Num)i32(r() * (i + 1.));
    {
      auto _11 = ids[j];
      auto _12 = ids[i];
      ids.w(i) = _11;
      ids.w(j) = _12;
    }
  }
  return ({
    auto _o13 = mk<NewLeague>();
    _o13->div = div;
    _o13->sea = sea;
    _o13->round = 0.;
    _o13->clubs = ids.slice(0., 7.);
    _o13->t = gen<Ref<Points>>(8., [&]() -> Ref<Points> {
      return ({
        auto _o14 = mk<Points>();
        _o14->w = 0.;
        _o14->d = 0.;
        _o14->l = 0.;
        _o14->f = 0.;
        _o14->a = 0.;
        _o14;
      });
    });
    _o13->last = Arr<Arr<Num>>({});
    _o13;
  });
}
Arr<Ref<Points>> table(Ref<NewLeague> L) {
  return L->t
      .template map<Ref<Points>>([&](Ref<Points> t, Num i) -> Ref<Points> {
        return ({
          auto _o15 = mk<Points>();
          _o15->i = i;
          if (auto _m = t) _o15->merge(*_m);
          _o15->p = points(t);
          _o15;
        });
      })
      .sort([&](Ref<Points> x, Ref<Points> y) -> Num {
        return ({
          Num _16 = ({
            Num _17 = ({
              Num _18 = y->p - x->p;
              tr(_18) ? _18 : y->f - y->a - (x->f - x->a);
            });
            tr(_17) ? _17 : y->f - x->f;
          });
          tr(_16) ? _16 : x->i - y->i;
        });
      });
}
/* الفريق 0 هو ناديك*/
Bool playRound(Ref<NewLeague> L, Num my, Num opp) {
  L->last = leagueFx(L).template map<Arr<Num>>([&](Arr<Num> _p0) -> Arr<Num> {
    Num h = _p0[0];
    Num a = _p0[1];
    Arr<Num> s = und<Arr<Num>>();
    if (h == 0.) {
      s = Arr<Num>({my, opp});
    } else if (a == 0.) {
      s = Arr<Num>({opp, my});
    } else {
      auto S = [&](Num i) -> Num { return ovr(clubTeam(L->clubs[i - 1.], L->div, L->sea)); };
      s = simScore(S(h) + 1.5, S(a));
    }
    put(L, h, s[0], s[1]);
    put(L, a, s[1], s[0]);
    return ({
      Arr<Num> _19({});
      _19.push(h);
      _19.push(a);
      _19.pushA(s);
      _19;
    });
  });
  L->round++;
  return Bool(L->round >= ROUNDS);
}
void init_league() {
  /* الدوري: 8 فرق، 14 جولة ذهاباً وإياباً، وأربع درجات بصعود وهبوط*/
  CLUBS = Arr<Arr<Str>>(
      {Arr<Str>({s724_, s725_, s304_, s_stripes, s_ar}), Arr<Str>({s726_, s303_, s727_, s_sash, s_ar}), Arr<Str>({s728_, s15_, s729_, s_hoops, s_eu}),
       Arr<Str>({s730_, s27_, s731_, s_half, s_eu}), Arr<Str>({s732_, s733_, s303_, s_chest, s_la}), Arr<Str>({s734_, s4_, s6_, s_stripes, s_af}),
       Arr<Str>({s735_, s736_, s737_, s_side, s_ar}), Arr<Str>({s738_, s739_, s740_, s_chest, s_eu}), Arr<Str>({s741_, s6_, s19_, s_half, s_la}),
       Arr<Str>({s742_, s743_, s744_, s_sash, s_af}), Arr<Str>({s745_, s727_, s6_, s_side, s_as}), Arr<Str>({s746_, s184_, s304_, s_hoops, s_af}),
       Arr<Str>({s747_, s748_, s27_, s_stripes, s_ar}), Arr<Str>({s749_, s19_, s303_, s_hoops, s_la}),
       Arr<Str>({s750_, s50_, s751_, s_chest, s_as})});
  DIV = Arr<Ref<DIVT>>({und<Ref<DIVT>>(), ({
                          auto _o1 = mk<DIVT>();
                          _o1->n = s752_;
                          _o1->s = 84.;
                          _o1->k = 2.4;
                          _o1;
                        }),
                        ({
                          auto _o2 = mk<DIVT>();
                          _o2->n = s753_;
                          _o2->s = 78.;
                          _o2->k = 1.7;
                          _o2;
                        }),
                        ({
                          auto _o3 = mk<DIVT>();
                          _o3->n = s754_;
                          _o3->s = 71.;
                          _o3->k = 1.25;
                          _o3;
                        }),
                        ({
                          auto _o4 = mk<DIVT>();
                          _o4->n = s755_;
                          _o4->s = 64.;
                          _o4->k = 1.;
                          _o4;
                        })});
  PRIZE = Arr<Num>({1600., 1000., 650., 450., 320., 240., 180., 120.});
}
}  // namespace g
