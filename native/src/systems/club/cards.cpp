/* مولّد من cards.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Arr<Tup<Num, Str, Str>> RAR;
Dict<Arr<Str>> GROW;
/* لاعب جديد بتقييم مطلوب*/
Ref<TraitsOf> rookie(Fun<Num()> r, Str ln, Num want, SetK<Str> used, Str reg) {
  reg = ({
    Str _8 = reg;
    tr(_8) ? _8 : Arr<Str>({s_ar, s_af, s_la, s_eu, s_as})[(Num)i32(r() * 5.)];
  });
  Arr<Str> free = NAMES[reg].filter([&](Str n) -> Bool { return Bool(!tr(used.has(n))); });
  Str name = (tr(free.len()) ? free : NAMES[reg])[(Num)i32(r() * ({
                                                             Num _9 = free.len();
                                                             tr(_9) ? _9 : NAMES[reg].len();
                                                           }))];
  used.add(name);
  Num id = (Num)(u32(r() * 4294967295.) >> (u32(0.) & 31));
  Num lo = 35.;
  Num hi = 99.;
  Ref<TraitsOf> man = und<Ref<TraitsOf>>();
  for (Num i = 0.; i < 9.; i++) {
    Num v = (lo + hi) / 2.;
    man = makeMan(id, name, ln, ({
                    auto _o10 = mk<Nation>();
                    _o10->r = reg;
                    _o10->att = v;
                    _o10->mid = v;
                    _o10->def = v;
                    _o10;
                  }),
                  und<Num>());
    if (man->ovr < want) {
      lo = v;
    } else {
      hi = v;
    }
  }
  return card(man, r());
}
void init_cards() {
  /* بطاقات اللاعبين: الندرة والسعر والتدريب والخبرة. لا شيء يُشترى بمال حقيقي*/
  RAR = Arr<Tup<Num, Str, Str>>({({
                                   auto _1 = mk<TupO<Num, Str, Str>>();
                                   _1->_0 = 0.;
                                   _1->_1 = s218_;
                                   _1->_2 = s656_;
                                   _1;
                                 }),
                                 ({
                                   auto _2 = mk<TupO<Num, Str, Str>>();
                                   _2->_0 = 70.;
                                   _2->_1 = s657_;
                                   _2->_2 = s658_;
                                   _2;
                                 }),
                                 ({
                                   auto _3 = mk<TupO<Num, Str, Str>>();
                                   _3->_0 = 77.;
                                   _3->_1 = s659_;
                                   _3->_2 = s660_;
                                   _3;
                                 }),
                                 ({
                                   auto _4 = mk<TupO<Num, Str, Str>>();
                                   _4->_0 = 85.;
                                   _4->_1 = s661_;
                                   _4->_2 = s662_;
                                   _4;
                                 })});
  GROW = Dict<Arr<Str>>::make()
             .put(s_gk, Arr<Str>({s_gk, s_gk, s_gk, s_pas}))
             .put(s_df, Arr<Str>({s_def, s_def, s_pas, s_pace}))
             .put(s_mf, Arr<Str>({s_pas, s_dri, s_def, s_pas}))
             .put(s_fw, Arr<Str>({s_sho, s_dri, s_pace, s_sho}));
}
}  // namespace g
