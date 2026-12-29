/* مولّد من roster.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Arr<Str> ABIL;
Ref<ABNT> ABN;
Arr<Str> LINEUP;
Dict<Arr<Num>> HEADS;
/* القدرات من 100 حسب مركز اللاعب وقوة منتخبه*/
Dict<Num> abilities(Str ln, Ref<Nation> T, Fun<Num()> r, Num less) {
  if (isU(less)) less = 0.;
  auto v = [&](Num x) -> Num { return rint_(clamp(x - less + (r() + r() - 1.) * 7., 40., 97.)); };
  return Dict<Num>::make()
      .put(s_pace, v(((ln == s_fw) ? T->att + 3. : ((ln == s_mf) ? T->mid : ((ln == s_gk) ? 62. : T->def - 2.)))))
      .put(s_sho, v(((ln == s_fw) ? T->att + 2. : ((ln == s_mf) ? T->att - 5. : ((ln == s_gk) ? 45. : T->att - 18.)))))
      .put(s_pas, v(((ln == s_mf) ? T->mid + 3. : ((ln == s_gk) ? T->mid - 14. : T->mid - 4.))))
      .put(s_dri, v(((ln == s_df) ? T->mid - 9. : ((ln == s_gk) ? 52. : T->att))))
      .put(s_def, v(((ln == s_df) ? T->def + 3. : ((ln == s_mf) ? T->def - 5. : ((ln == s_gk) ? 55. : T->def - 20.)))))
      .put(s_gk, ((ln == s_gk) ? v(T->def) : 45.))
      .put(s_sta, v(((ln == s_gk) ? 70. : ((ln == s_mf) ? 84. : 79.))));
}
Ref<TRAITST> TRAITS;
Dict<Num> traitsOf(Ref<TraitsOf> man) {
  if (tr(man->tr_)) { return man->tr_; }
  Dict<Num> a = man->ab;
  Ref<FaceOf> L = man->look;
  Str ln = man->ln;
  Fun<Num()> r = seeded(hash(cat(s_t, man->id)));
  auto n = [&](Num k) -> Num { return (r() + r() - 1.) * k; };
  auto v = [&](Num x) -> Num { return rint_(clamp(x, 35., 97.)); };
  Num o = ({
    Num _5 = man->ovr;
    tr(_5) ? _5 : rating(ln, a);
  });
  Num age = ({
    Num _6 = man->age;
    tr(_6) ? _6 : 25.;
  });
  Num main_ = ((ln == s_gk) ? a[s_gk] : ((ln == s_df) ? a[s_def] : ((ln == s_mf) ? a[s_pas] : a[s_sho])));
  Dict<Num> T = Dict<Num>::make()
                    .put(s_acc, v(a[s_pace] - (L->h - 180.) * .5 + n(7.)))
                    .put(s_str, v(66. + (L->h - 178.) * .9 + L->build * 9. + ((ln == s_df) ? 6. : ((ln == s_mf) ? -2. : 0.)) + n(9.)))
                    .put(s_bal, v(74. + (a[s_dri] - 75.) * .35 - (L->h - 180.) * .75 + n(9.)))
                    .put(s_agg, v(Dict<Num>::make().put(s_gk, 50.).put(s_df, 74.).put(s_mf, 69.).put(s_fw, 60.)[ln] + n(18.)))
                    .put(s_pos, v(main_ - 1. + n(8.)))
                    .put(s_rea, v((o + main_) / 2. + n(9.)))
                    .put(s_com, v(o + (age - 25.) * .8 + n(9.)))
                    .put(s_wf, v(62. + a[s_dri] * .1 + n(24.)))
                    .put(s_awr, v(a[s_def] + n(6.)))
                    .put(s_vis, v(a[s_pas] + n(8.)));
  man->tr_ = T;
  return T;
}
/* الشكل: بشرة وعينان وشعر ولحية وملامح وطول وبنية*/
Ref<FaceOf> faceOf(Num seed, Str reg, Str ln) {
  Fun<Num()> r = seeded((Num)(i32(seed) ^ i32(5369127.)));
  auto pk_0 = [&](Arr<Str> a) -> Str { return a[(Num)i32(r() * a.len())]; };
  auto pk_1 = [&](Arr<Str> a) -> Str { return a[(Num)i32(r() * a.len())]; };
  auto pk_2 = [&](Arr<Num> a) -> Num { return a[(Num)i32(r() * a.len())]; };
  auto pk_3 = [&](Arr<Num> a) -> Num { return a[(Num)i32(r() * a.len())]; };
  auto pk_4 = [&](Arr<Num> a) -> Num { return a[(Num)i32(r() * a.len())]; };
  auto pk_5 = [&](Arr<Str> a) -> Str { return a[(Num)i32(r() * a.len())]; };
  Str skin = pk_0(SKIN[reg]);
  Num c = parseInt_(skin.slice(1.), 16.);
  Num lum = (((Num)(i32(c) >> (u32(16.) & 31))) * .3 + ((Num)(i32((Num)(i32(c) >> (u32(8.) & 31))) & i32(255.))) * .59 +
             ((Num)(i32(c) & i32(255.))) * .11) /
            255.;
  Bool dark = Bool(lum < .4);
  Bool tan = Bool(lum < .56);
  auto g = [&]() -> Num { return clamp((r() + r() + r() - 1.5) * .95, -1.1, 1.1); };
  Num tile = (tr(dark) ? 5. + ((Num)i32(r() * 3.)) : (tr(tan) ? 4. : ((reg == s_as) ? 3. : (Num)i32(r() * 3.))));
  Arr<Num> id = gen<Num>(AXES, g);
  id.w(0) = (tr(dark) ? .9 + r() * .5 : (tr(tan) ? .35 : -.1));
  id.w(1) = ((reg == s_as) ? .9 + r() * .4 : r() * .25);
  id.w(2) = (((reg == s_eu) && !tr(dark)) ? .6 + r() * .5 : (((reg == s_ar) || (reg == s_la)) ? .3 : 0.));
  id.w(3) = max_(-.4, r() * 1.8 - .7);
  Num q = r();
  Num style = (tr(dark) ? ((q < .42) ? 0. : ((q < .66) ? 4. : ((q < .9) ? 1. : 6.)))
                        : ((q < .1) ? 0. : ((q < .36) ? 1. : ((q < .64) ? 2. : ((q < .69) ? 3. : ((q < .95) ? 5. : 6.))))));
  Num bd = r();
  Arr<Num> beard =
      ((bd < ((reg == s_as) ? .75 : .38)) ? Arr<Num>({r() * .22, 0.})
                                          : ((bd < .62) ? Arr<Num>({.3 + r() * .15, .1}) : ((bd < .84) ? Arr<Num>({.68, .3}) : Arr<Num>({.12, .7}))));
  Arr<Num> pool = (tr(dark) ? HEADS[s_af] : HEADS[reg]);
  Num head = pool[fmod(seed, pool.len())];
  return ({
    auto _o7 = mk<FaceOf>();
    _o7->tile = tile;
    _o7->dark = dark;
    _o7->head = head;
    _o7->skin = skin;
    _o7->hair = pk_1(HAIR[reg]);
    _o7->eye = ((tr(dark) || (reg == s_as)) ? pk_2(Arr<Num>({2., 3.}))
                                            : ((reg == s_eu) ? pk_3(Arr<Num>({0., 1., 4., 5., 6., 7.})) : pk_4(Arr<Num>({0., 2., 3., 6.}))));
    _o7->style = style;
    _o7->beard = beard;
    _o7->id = id;
    _o7->tone = .9 + r() * .2;
    _o7->boot = pk_5(Arr<Str>({s301_, s302_, s303_, s304_, s305_, s306_}));
    _o7->h = rint_(((ln == s_gk) ? 189. : ((ln == s_df) ? 184. : ((ln == s_mf) ? 177. : 180.))) + g() * 5.);
    _o7->build = g() * .6 + ((ln == s_df) ? .25 : ((ln == s_mf) ? -.1 : 0.));
    _o7;
  });
}
Ref<TraitsOf> makeMan(Num seed, Str name, Str ln, Ref<Nation> T, Num less) {
  if (isU(less)) less = 0.;
  Fun<Num()> r = seeded(seed);
  Dict<Num> ab = abilities(ln, T, r, less);
  Ref<FaceOf> look = faceOf(seed, T->r, ln);
  return ({
    auto _o10 = mk<TraitsOf>();
    _o10->id = seed;
    _o10->name = name;
    _o10->ln = ln;
    _o10->reg = T->r;
    _o10->ab = ab;
    _o10->look = look;
    _o10->ovr = rating(ln, ab);
    _o10->age = 19. + ((Num)i32(r() * 14.));
    _o10;
  });
}
Dict<Arr<Ref<TraitsOf>>> _ros;
Arr<Ref<TraitsOf>> rosterOf(Ref<Nation> T) {
  if (tr(T->squad)) { return T->squad; }
  if (tr(_ros[T->id])) { return _ros[T->id]; }
  Num h = hash(T->id);
  Fun<Num()> r = seeded(h);
  Arr<Str> names = NAMES[T->r].copy();
  for (Num i = names.len() - 1.; i > 0.; i--) {
    Num j = (Num)i32(r() * (i + 1.));
    {
      auto _11 = names[j];
      auto _12 = names[i];
      names.w(i) = _11;
      names.w(j) = _12;
    }
  }
  Arr<Ref<TraitsOf>> men = ({
                             Arr<Str> _13({});
                             _13.pushA(LINEUP);
                             _13.pushA(BENCH);
                             _13;
                           }).template map<Ref<TraitsOf>>([&](Str ln, Num i) -> Ref<TraitsOf> {
    return makeMan(hash(cat(T->id, i)), names[i], ln, T, ((i < 11.) ? 0. : 3.));
  });
  NDict<Num> use = NDict<Num>::make(); /* لا يتكرر وجه في الفريق ما دام في منطقته وجه لم يُستعمل */
  {
    auto _14 = men;
    for (size_t _15 = 0; _15 < _14.n(); _15++) {
      Ref<TraitsOf> p = _14.v()[_15];
      Ref<FaceOf> L = p->look;
      Arr<Num> pool = (tr(L->dark) ? HEADS[s_af] : HEADS[T->r]);
      Num k = pool.indexOf(L->head);
      Num b = L->head;
      for (Num i = 0.; i < pool.len(); i++) {
        Num h = pool[fmod(k + i, pool.len())];
        if (({
              Num _16 = use[h];
              tr(_16) ? _16 : 0.;
            }) < ({
              Num _17 = use[b];
              tr(_17) ? _17 : 0.;
            })) {
          b = h;
        }
      }
      L->head = b;
      use.w(b) = ({
                   Num _18 = use[b];
                   tr(_18) ? _18 : 0.;
                 }) +
                 1.;
    }
  }
  return (_ros.w(T->id) = men);
}
Ref<REFEREET> REFEREE;
void init_roster() {
  ABIL = Arr<Str>({s_pace, s_sho, s_pas, s_dri, s_def, s_gk, s_sta});
  ABN = ({
    auto _o3 = mk<ABNT>();
    _o3->pace = s270_;
    _o3->sho = s271_;
    _o3->pas = s272_;
    _o3->dri = s273_;
    _o3->def = s274_;
    _o3->gk = s275_;
    _o3->sta = s276_;
    _o3;
  });
  LINEUP = Arr<Str>({s_gk, s_df, s_df, s_df, s_df, s_mf, s_mf, s_mf, s_fw, s_fw, s_fw});
  /* الرؤوس المناسبة لكل منطقة (أرقامها في human.bin)، ولصاحب البشرة الداكنة*/
  HEADS = Dict<Arr<Num>>::make()
              .put(s_eu, Arr<Num>({0., 1., 2., 4., 5., 6., 7., 8., 9., 10., 11., 12.}))
              .put(s_ar, Arr<Num>({3., 10., 12., 16., 17., 20., 27., 31., 1., 19., 8.}))
              .put(s_la, Arr<Num>({18., 19., 17., 27., 2., 20., 3., 31., 10., 6.}))
              .put(s_as, Arr<Num>({13., 14., 15., 26., 28., 29.}))
              .put(s_af, Arr<Num>({21., 22., 23., 24., 25., 30.}));
  /* صفات أدق تُشتق من البذرة والقدرات والبنية والعمر، فلا تتغير من مباراة إلى أخرى: التسارع والقوة والتوازن والشراسة والتمركز ورد الفعل والهدوء والقدم
   * الضعيفة والوعي الدفاعي والرؤية*/
  TRAITS = ({
    auto _o4 = mk<TRAITST>();
    _o4->acc = s280_;
    _o4->str = s281_;
    _o4->bal = s282_;
    _o4->agg = s283_;
    _o4->pos = s284_;
    _o4->rea = s285_;
    _o4->com = s286_;
    _o4->wf = s287_;
    _o4->awr = s288_;
    _o4->vis = s289_;
    _o4;
  });
  _ros = Dict<Arr<Ref<TraitsOf>>>::make();
  REFEREE = ({
    auto _o19 = mk<REFEREET>();
    _o19->tile = 1.;
    _o19->head = HEAD_REF;
    _o19->skin = s181_;
    _o19->hair = s196_;
    _o19->eye = 0.;
    _o19->style = 1.;
    _o19->beard = Arr<Num>({.1, 0.});
    _o19->id = arrN<Num>(AXES).fill(0.);
    _o19->tone = 1.;
    _o19->boot = s12_;
    _o19->h = 181.;
    _o19->build = 0.;
    _o19;
  });
}
}  // namespace g
