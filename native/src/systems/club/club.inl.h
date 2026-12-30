/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
namespace g {
inline Tup<Num, Str, Str> rarity(Num o) {
  return RAR.reduce1([&](Tup<Num, Str, Str> r, Tup<Num, Str, Str> x) -> Tup<Num, Str, Str> { return ((o >= x->_0) ? x : r); });
}
inline Num potOf(Num o, Num age, Num r) { return min_(OVR_MAX, o + rint_(clamp((30. - age) * .9, 1., 10.) + r * 4.)); }
inline Num price(Ref<TraitsOf> p) {
  return rint_(120. * (pow_(1.155, p->ovr - 60.)) * (1.25 - (p->age - 19.) * .035) * (1. + (p->pot - p->ovr) * .012) / 10.) * 10.;
}
inline Num sellPrice(Ref<TraitsOf> p) { return rint_(price(p) * .055) * 10.; }
inline Num trainCost(Ref<TraitsOf> p) { return rint_(80. * (pow_(1.13, p->ovr - 60.)) / 10.) * 10.; }
inline Num xpNeed(Ref<TraitsOf> p) {
  return 60. + ({
                 Num _5 = p->lv;
                 tr(_5) ? _5 : 0.;
               }) * 25.;
}
inline Ref<TraitsOf> card(Ref<TraitsOf> p, Num r) {
  return ({
    auto _o6 = mk<TraitsOf>();
    _o6->id = p->id;
    _o6->name = p->name;
    _o6->ln = p->ln;
    _o6->reg = p->reg;
    _o6->ab = Dict<Num>::make().merge(p->ab);
    _o6->look = p->look;
    _o6->age = p->age;
    _o6->ovr = p->ovr;
    _o6->pot = potOf(p->ovr, p->age, r);
    _o6->lv = 0.;
    _o6->xp = 0.;
    _o6->app = 0.;
    _o6->g = 0.;
    _o6->a = 0.;
    _o6;
  });
}
inline Bool levelUp(Ref<TraitsOf> p) {
  if (p->ovr >= p->pot) { return Bool(false); }
  Num goal = p->ovr + 1.;
  Arr<Str> k = GROW[p->ln];
  for (Num i = 0.; (i < 40.) && (rating(p->ln, p->ab) < goal); i++) {
    Str a = k[fmod(i, k.len())];
    p->ab.w(a) = min_(98., p->ab[a] + 1.);
  }
  p->ovr = max_(goal, rating(p->ln, p->ab));
  p->lv = ({
            Num _7 = p->lv;
            tr(_7) ? _7 : 0.;
          }) +
          1.;
  return Bool(true);
}
inline Num gainXp(Ref<TraitsOf> p, Num n) {
  Num up = 0.;
  p->xp += n;
  while ((p->xp >= xpNeed(p)) && (p->ovr < p->pot)) {
    p->xp -= xpNeed(p);
    levelUp(p);
    up++;
  }
  if (p->ovr >= p->pot) { p->xp = 0.; }
  return up;
}
inline Arr<Num> rgbOf(Str h) {
  return Arr<Num>({1., 3., 5.}).template map<Num>([&](Num i) -> Num { return parseInt_(h.slice(i, i + 2.), 16.); });
}
inline Num poisson(Num l) {
  Num k = 0.;
  Num p = 1.;
  Num L = exp_(-l);
  do {
    k++;
    p *= rand_();
  } while (((p > L) && (k < 12.)));
  return k - 1.;
}
inline Arr<Num> simScore(Num x, Num y) {
  Num d = (x - y) / 14.;
  return Arr<Num>({poisson(clamp(1.35 * exp_(d) + .12, .2, 5.)), poisson(clamp(1.35 * exp_(-d), .2, 5.))});
}
inline Num points(Ref<Points> t) { return t->w * 3. + t->d; }
inline Arr<Arr<Num>> leagueFx(Ref<NewLeague> L) { return fixtures()[L->round]; }
inline Arr<Num> myFx(Ref<NewLeague> L) {
  return leagueFx(L).find([&](Arr<Num> f) -> Bool { return f.includes(0.); });
}
inline void put(Ref<NewLeague> L, Num i, Num f, Num a) {
  Ref<Points> t = L->t[i];
  t->f += f;
  t->a += a;
  if (f > a) {
    t->w++;
  } else {
    if (f < a) {
      t->l++;
    } else {
      t->d++;
    }
  }
}
inline Arr<Str> slotsOf(Str f) {
  return ({
    Arr<Str> _1({});
    _1.pushA(FORMS[f].template map<Str>([&](Arr<Num> q, Num i) -> Str { return lineOf(i, q); }));
    _1.pushA(BENCH);
    _1;
  });
}
inline Num dayOf() { return today; }
inline Ref<TraitsOf> byId(Num id) {
  return club->men.find([&](Ref<TraitsOf> p) -> Bool { return Bool(p->id == id); });
}
inline void saveClub() { clubDirty = 1.; }
inline Ref<Club> headed(Ref<Club> c) {
  c->men.each(fixHead);
  if (tr(c->mk_) && tr(c->mk_->l)) { c->mk_->l.each(fixHead); }
  return c;
}
inline Num fitTo(Ref<TraitsOf> p, Str ln) { return ((p->ln == ln) ? p->ovr : (((p->ln == s_gk) != (ln == s_gk)) ? p->ovr - 40. : p->ovr - 10.)); }
inline void swapLine(Num x, Num y) {
  Arr<Num> L = club->line;
  Num i = L.indexOf(x);
  Num j = L.indexOf(y);
  if (i >= 0.) { L.w(i) = y; }
  if (j >= 0.) { L.w(j) = x; }
}
inline Str buy(Num id) {
  Arr<Ref<TraitsOf>> l = market();
  Num i = l.findIndex([&](Ref<TraitsOf> p) -> Bool { return Bool(p->id == id); });
  Ref<TraitsOf> p = l[i];
  if (!tr(p)) { return s751_; }
  if (club->men.len() >= SQ_MAX) { return s752_; }
  if (club->coins < price(p)) { return s753_; }
  club->coins -= price(p);
  club->men.push(p);
  l.splice(i, 1.);
  saveClub();
  return sE;
}
inline Str sell(Num id) {
  Ref<TraitsOf> p = byId(id);
  if (!tr(p)) { return s754_; }
  if (tr(club->line.includes(id))) { return s755_; }
  if (club->men.len() <= 18.) { return s756_; }
  club->coins += sellPrice(p);
  club->men = club->men.filter([&](Ref<TraitsOf> q) -> Bool { return Bool(q != p); });
  saveClub();
  return sE;
}
inline Str train(Num id) {
  Ref<TraitsOf> p = byId(id);
  if (!tr(p)) { return s754_; }
  if (p->ovr >= p->pot) { return s757_; }
  if (club->coins < trainCost(p)) { return s753_; }
  club->coins -= trainCost(p);
  levelUp(p);
  saveClub();
  return sE;
}
inline Str takeScout(Num id) {
  Ref<TraitsOf> p = club->lot.find([&](Ref<TraitsOf> p) -> Bool { return Bool(p->id == id); });
  if (!tr(p)) { return s751_; }
  if (club->men.len() >= SQ_MAX) { return s752_; }
  club->men.push(p);
  club->lot = und<Arr<Ref<TraitsOf>>>();
  saveClub();
  return sE;
}
inline Bool giftReady() { return Bool(club->day != dayOf()); }
inline Num gift() {
  if (!tr(giftReady())) { return 0.; }
  club->day = dayOf();
  club->coins += 150.;
  saveClub();
  return 150.;
}
inline Num fanLv(Num x) { return 1. + floor(sqrt(x / 60.)); }
inline Ref<Club> clubIn(Str s) {
  Ref<Club> c = fromJ<Ref<Club>>(s);
  return c;
}
inline Str clubOut() { return toJ(club); }
inline Num abilName(Dict<Num> ab, Str k) { return ab[k]; }
}  // namespace g
