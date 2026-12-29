/* مولّد من club.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Ref<Club> club;
Ref<Club> newClub(Str name, Str a, Str b, Str pat, Str reg) {
  Num seed = (Num)(u32(rand_() * 4294967295.) >> (u32(0.) & 31));
  Fun<Num()> r = seeded(seed);
  SetK<Str> used = SetK<Str>::make();
  Arr<Ref<TraitsOf>> men = Arr<Ref<TraitsOf>>({});
  {
    auto _2 = ({
      Arr<Str> _4({});
      _4.pushA(LINEUP);
      _4.pushA(BENCH);
      _4.push(s_mf);
      _4.push(s_df);
      _4;
    });
    for (size_t _3 = 0; _3 < _2.n(); _3++) {
      Str ln = _2.v()[_3];
      men.push(rookie(r, ln, (Num)i32(60. + r() * 7.), used, ((r() < .6) ? reg : und<Str>())));
    }
  }
  men.push(rookie(r, s_fw, 73., used, reg));
  club = ({
    auto _o5 = mk<Club>();
    _o5->v = CLUB_V;
    _o5->seed = seed;
    _o5->name = name;
    _o5->a = a;
    _o5->b = b;
    _o5->pat = pat;
    _o5->reg = reg;
    _o5->coins = 800.;
    _o5->xp = 0.;
    _o5->scout = 1.;
    _o5->men = men;
    _o5->line = Arr<Num>({});
    _o5->n = 0.;
    _o5->lg = newLeague(4., 1., r);
    _o5->st = ({
      auto _o6 = mk<St>();
      _o6->p = 0.;
      _o6->w = 0.;
      _o6->d = 0.;
      _o6->l = 0.;
      _o6->f = 0.;
      _o6->a = 0.;
      _o6->cup = 0.;
      _o6;
    });
    _o5->day = 0.;
    _o5->mk_ = und<Ref<Mk>>();
    _o5->hist = Arr<Ref<Hist>>({});
    _o5;
  });
  bestLine(s205_);
  saveClub();
  return club;
}
Ref<St> okClub(Ref<Club> c) {
  return ((((((((((((!!tr(c) && (c->v == CLUB_V)) && tr(true)) && (c->men.len() >= 18.)) && tr(c->men.every([&](Ref<TraitsOf> p) -> Bool {
                    return Bool(((((((tr(p) && !isU(p->id)) && tr(p->ab)) &&
                                    tr(ABIL.every([&](Str k) -> Bool { return Bool((p->ab[k] >= 30.) && (p->ab[k] <= 99.)); }))) &&
                                   tr(p->look)) &&
                                  tr(true)) &&
                                 tr(LN[p->ln])) &&
                                (p->ovr <= 98.));
                  }))) &&
                 tr(true)) &&
                (c->line.len() == 18.)) &&
               (SetK<Num>::of(c->line).size() == 18.)) &&
              tr(c->line.every([&](Num i) -> Bool { return c->men.some([&](Ref<TraitsOf> p) -> Bool { return Bool(p->id == i); }); }))) &&
             tr(c->lg)) &&
            (c->lg->t.len() == 8.)) &&
           (c->coins >= 0.))
              ? c->st
              : und<Ref<St>>());
}
void bestLine(Str f) {
  Arr<Str> S = slotsOf(f);
  Arr<Ref<TraitsOf>> left = club->men.copy();
  Arr<Num> line = Arr<Num>({});
  {
    auto _7 = S;
    for (size_t _8 = 0; _8 < _7.n(); _8++) {
      Str ln = _7.v()[_8];
      left.sort([&](Ref<TraitsOf> x, Ref<TraitsOf> y) -> Num {
        return ({
          Num _9 = ({
            Num _10 = ((Num)((y->ln == ln))) - ((Num)((x->ln == ln)));
            tr(_10) ? _10 : fitTo(y, ln) - fitTo(x, ln);
          });
          tr(_9) ? _9 : y->ovr - x->ovr;
        });
      });
      line.push(left.shift()->id);
    }
  }
  club->line = line;
}
Ref<Nation> myTeam() {
  Arr<Ref<TraitsOf>> men = club->line.template map<Ref<TraitsOf>>(byId);
  Arr<Str> S = slotsOf(clubForm);
  auto av = [&](Str l) -> Num {
    Arr<Ref<TraitsOf>> q =
        men.slice(0., 11.).filter([&](Ref<TraitsOf> _, Num i) -> Bool { return Bool((S[i] == l) || ((l == s_df) && (S[i] == s_gk))); });
    return rint_(q.template reduce<Num>([&](Num s, Ref<TraitsOf> p) -> Num { return s + p->ovr; }, 0.) / q.len());
  };
  return ({
    auto _o11 = mk<Nation>();
    _o11->id = s_club;
    _o11->n = club->name;
    _o11->r = club->reg;
    _o11->att = av(s_fw);
    _o11->mid = av(s_mf);
    _o11->def = av(s_df);
    if (auto _m = kitPair(club->a, club->b, club->pat)) _o11->merge(*_m);
    _o11->squad = men;
    _o11;
  });
}
/* السوق: يتجدد كل يوم وبعد كل جولة*/
Arr<Ref<TraitsOf>> market() {
  Str key = cat(dayOf(), s415_, club->st->p);
  if (tr(club->mk_) && (club->mk_->key == key)) { return club->mk_->l; }
  Fun<Num()> r = seeded(hash(cat(club->seed, key)));
  SetK<Str> used = SetK<Str>::of(club->men.template map<Str>([&](Ref<TraitsOf> p) -> Str { return p->name; }));
  Num base = ovr(myTeam());
  club->mk_ = ({
    auto _o12 = mk<Mk>();
    _o12->key = key;
    _o12->l = gen<Ref<TraitsOf>>(LOT, [&](Num _, Num i) -> Ref<TraitsOf> {
      return rookie(r, Arr<Str>({s_gk, s_df, s_df, s_mf, s_mf, s_fw, s_fw, LINEUP[(Num)i32(r() * 11.)]})[i],
                    rint_(clamp(base - 4. + r() * 9. + ((r() < .12) ? 6. : 0.), 58., 92.)), used, und<Str>());
    });
    _o12;
  });
  saveClub();
  return club->mk_->l;
}
/* الكشّاف: ثلاثة مرشحين مجاناً، تختار واحداً*/
Arr<Ref<TraitsOf>> scoutLot() {
  if (tr(club->lot)) { return club->lot; }
  if (club->scout < 1.) { return und<Arr<Ref<TraitsOf>>>(); }
  Fun<Num()> r = seeded(hash(cat(club->seed, s_k, club->st->p, club->scout)));
  SetK<Str> used = SetK<Str>::of(club->men.template map<Str>([&](Ref<TraitsOf> p) -> Str { return p->name; }));
  Num b = ovr(myTeam());
  club->scout--;
  club->lot = Arr<Str>({s_df, s_mf, s_fw}).template map<Ref<TraitsOf>>([&](Str ln) -> Ref<TraitsOf> {
    return rookie(r, ln, rint_(clamp(b + 1. + r() * 6., 60., 91.)), used, und<Str>());
  });
  saveClub();
  return club->lot;
}
/* بعد المباراة: مال وخبرة وترتيب. تُستدعى مرة واحدة لكل مباراة*/
Ref<Settle2> settle(Ref<Settle> R) {
  Num my = R->my;
  Num opp = R->opp;
  Str kind = R->kind;
  Num _13 = R->diff;
  if (isU(_13)) _13 = 1.;
  Num diff = _13;
  Arr<Num> _14 = R->men;
  if (isU(_14)) _14 = Arr<Num>({});
  Arr<Num> men = _14;
  Arr<Num> _15 = R->goals;
  if (isU(_15)) _15 = Arr<Num>({});
  Arr<Num> goals = _15;
  Arr<Num> _16 = R->assists;
  if (isU(_16)) _16 = Arr<Num>({});
  Arr<Num> assists = _16;
  Bool quit = R->quit;
  Bool w = Bool(my > opp);
  Bool dr = Bool(my == opp);
  Num k = Arr<Num>({.7, 1., 1.25, 1.5})[diff] * ((kind == s_league) ? DIV[club->lg->div]->k : .6);
  Ref<Settle2> out = ({
    auto _o17 = mk<Settle2>();
    _o17->coins = (tr(quit) ? 0. : rint_(((tr(w) ? 360. : (tr(dr) ? 200. : 120.)) + min_(5., my) * 20.) * k / 10.) * 10.);
    _o17->up = Arr<Ref<TraitsOf>>({});
    _o17->end = und<Ref<End>>();
    _o17;
  });
  Ref<St> S = club->st;
  club->coins += out->coins;
  S->p++;
  if (tr(w)) {
    S->w++;
  } else {
    if (tr(dr)) {
      S->d++;
    } else {
      S->l++;
    }
  }
  S->f += my;
  S->a += opp;
  club->xp += (tr(quit) ? 0. : (tr(w) ? 30. : (tr(dr) ? 18. : 10.)));
  if (tr(w) && (fmod(S->w, 5.) == 0.)) {
    club->scout++;
    out->scout = Bool(true);
  }
  if (!tr(quit)) {
    {
      auto _18 = SetK<Num>::of(men).arr();
      for (size_t _19 = 0; _19 < _18.n(); _19++) {
        Num id = _18.v()[_19];
        Ref<TraitsOf> p = byId(id);
        if (!tr(p)) { continue; }
        Num g = goals.filter([&](Num x) -> Bool { return Bool(x == id); }).len();
        Num a = assists.filter([&](Num x) -> Bool { return Bool(x == id); }).len();
        p->app++;
        p->g += g;
        p->a += a;
        if (tr(gainXp(p, rint_((18. + (tr(w) ? 8. : 0.) + g * 12. + a * 8.) * ((p->age < 24.) ? 1.3 : 1.))))) { out->up.push(p); }
      }
    }
  }
  if (kind == s_league) {
    Ref<NewLeague> L = club->lg;
    if (tr(playRound(L, my, opp))) {
      Arr<Ref<Points>> T = table(L);
      Num pos = T.findIndex([&](Ref<Points> t) -> Bool { return Bool(!tr(t->i)); });
      Num prize = rint_(PRIZE[pos] * DIV[L->div]->k / 10.) * 10.;
      Num nd = clamp(L->div + ((pos < 2.) ? -1. : ((pos > 5.) ? 1. : 0.)), 1., 4.);
      club->coins += prize;
      if (!tr(pos)) {
        S->cup++;
        club->scout++;
      }
      out->end = ({
        auto _o20 = mk<End>();
        _o20->pos = pos + 1.;
        _o20->prize = prize;
        _o20->from = L->div;
        _o20->to = nd;
        _o20;
      });
      club->hist.unshift(({
        auto _o21 = mk<Hist>();
        _o21->sea = L->sea;
        _o21->div = L->div;
        _o21->pos = pos + 1.;
        _o21->p = T[pos]->p;
        _o21;
      }));
      club->hist.setLen(min_(club->hist.len(), 12.));
      club->lg = ({
        auto _o22 = mk<NewLeague>();
        if (auto _m = newLeague(nd, L->sea + 1., und<Fun<Num()>>())) _o22->copy(*_m);
        _o22->prev = ({
          auto _o23 = mk<Prev>();
          _o23->t = L->t;
          _o23->clubs = L->clubs;
          _o23->div = L->div;
          _o23->sea = L->sea;
          _o23;
        });
        _o22;
      });
      club->men.each([&](Ref<TraitsOf> p) -> Num { return ((p->age < 36.) ? p->age++ : 0.); });
    }
  }
  saveClub();
  return out;
}
void init_club() { club = und<Ref<Club>>(); }
}  // namespace g
