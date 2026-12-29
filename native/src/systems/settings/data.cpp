/* مولّد من data.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Arr<Ref<Nation>> TEAMS;
Dict<Arr<Str>> NAMES;
Dict<Arr<Str>> SKIN;
Dict<Arr<Str>> HAIR;
Dict<Arr<Arr<Num>>> FORMS;
Arr<Num> NUMS;
void init_data() {
  TEAMS = Arr<Ref<Nation>>({({
                              auto _o2 = mk<Nation>();
                              _o2->id = s_mar;
                              _o2->n = s1_;
                              _o2->att = 85.;
                              _o2->mid = 84.;
                              _o2->def = 86.;
                              _o2->r = s_ar;
                              _o2->home = K(s3_, s4_, s_chest, s4_, s3_, s6_);
                              _o2->away = K(s7_, s3_, s_chest, s7_, s7_, s3_);
                              _o2;
                            }),
                            ({
                              auto _o3 = mk<Nation>();
                              _o3->id = s_egy;
                              _o3->n = s9_;
                              _o3->att = 82.;
                              _o3->mid = 78.;
                              _o3->def = 78.;
                              _o3->r = s_ar;
                              _o3->home = K(s10_, s6_, s_side, s6_, s12_, s6_);
                              _o3->away = K(s6_, s12_, s_side, s12_, s6_, s12_);
                              _o3;
                            }),
                            ({
                              auto _o4 = mk<Nation>();
                              _o4->id = s_alg;
                              _o4->n = s14_;
                              _o4->att = 82.;
                              _o4->mid = 80.;
                              _o4->def = 78.;
                              _o4->r = s_ar;
                              _o4->home = K(s15_, s16_, s_side, s15_, s15_, s16_);
                              _o4->away = K(s16_, s6_, s_side, s16_, s16_, s6_);
                              _o4;
                            }),
                            ({
                              auto _o5 = mk<Nation>();
                              _o5->id = s_tun;
                              _o5->n = s18_;
                              _o5->att = 76.;
                              _o5->mid = 78.;
                              _o5->def = 79.;
                              _o5->r = s_ar;
                              _o5->home = K(s19_, s6_, s_sash, s19_, s19_, s6_);
                              _o5->away = K(s6_, s19_, s_sash, s6_, s6_, s19_);
                              _o5;
                            }),
                            ({
                              auto _o6 = mk<Nation>();
                              _o6->id = s_ksa;
                              _o6->n = s22_;
                              _o6->att = 77.;
                              _o6->mid = 77.;
                              _o6->def = 75.;
                              _o6->r = s_ar;
                              _o6->home = K(s23_, s6_, s_side, s23_, s23_, s6_);
                              _o6->away = K(s6_, s23_, s_hoops, s6_, s6_, s23_);
                              _o6;
                            }),
                            ({
                              auto _o7 = mk<Nation>();
                              _o7->id = s_qat;
                              _o7->n = s26_;
                              _o7->att = 75.;
                              _o7->mid = 75.;
                              _o7->def = 74.;
                              _o7->r = s_ar;
                              _o7->home = K(s27_, s6_, s_half, s27_, s27_, s6_);
                              _o7->away = K(s6_, s27_, s_side, s6_, s6_, s27_);
                              _o7;
                            }),
                            ({
                              auto _o8 = mk<Nation>();
                              _o8->id = s_sen;
                              _o8->n = s30_;
                              _o8->att = 82.;
                              _o8->mid = 80.;
                              _o8->def = 81.;
                              _o8->r = s_af;
                              _o8->home = K(s32_, s33_, s_chest, s32_, s32_, s33_);
                              _o8->away = K(s33_, s34_, s_side, s33_, s33_, s6_);
                              _o8;
                            }),
                            ({
                              auto _o9 = mk<Nation>();
                              _o9->id = s_nga;
                              _o9->n = s36_;
                              _o9->att = 83.;
                              _o9->mid = 78.;
                              _o9->def = 77.;
                              _o9->r = s_af;
                              _o9->home = K(s37_, s38_, s_stripes, s6_, s37_, s40_);
                              _o9->away = K(s38_, s37_, s_side, s37_, s38_, s37_);
                              _o9;
                            }),
                            ({
                              auto _o10 = mk<Nation>();
                              _o10->id = s_bra;
                              _o10->n = s42_;
                              _o10->att = 90.;
                              _o10->mid = 86.;
                              _o10->def = 85.;
                              _o10->r = s_la;
                              _o10->home = K(s44_, s45_, s_side, s46_, s6_, s45_);
                              _o10->away = K(s46_, s44_, s_side, s6_, s46_, s6_);
                              _o10;
                            }),
                            ({
                              auto _o11 = mk<Nation>();
                              _o11->id = s_arg;
                              _o11->n = s48_;
                              _o11->att = 90.;
                              _o11->mid = 87.;
                              _o11->def = 85.;
                              _o11->r = s_la;
                              _o11->home = K(s49_, s50_, s_stripes, s51_, s49_, s51_);
                              _o11->away = K(s52_, s50_, s_side, s52_, s52_, s6_);
                              _o11;
                            }),
                            ({
                              auto _o12 = mk<Nation>();
                              _o12->id = s_fra;
                              _o12->n = s54_;
                              _o12->att = 91.;
                              _o12->mid = 87.;
                              _o12->def = 87.;
                              _o12->r = s_eu;
                              _o12->home = K(s56_, s57_, s_chest, s6_, s57_, s6_);
                              _o12->away = K(s58_, s56_, s_hoops, s56_, s58_, s56_);
                              _o12;
                            }),
                            ({
                              auto _o13 = mk<Nation>();
                              _o13->id = s_esp;
                              _o13->n = s60_;
                              _o13->att = 88.;
                              _o13->mid = 91.;
                              _o13->def = 86.;
                              _o13->r = s_eu;
                              _o13->home = K(s61_, s62_, s_side, s63_, s63_, s62_);
                              _o13->away = K(s64_, s61_, s_side, s64_, s64_, s61_);
                              _o13;
                            }),
                            ({
                              auto _o14 = mk<Nation>();
                              _o14->id = s_eng;
                              _o14->n = s66_;
                              _o14->att = 88.;
                              _o14->mid = 87.;
                              _o14->def = 85.;
                              _o14->r = s_eu;
                              _o14->home = K(s67_, s68_, s_side, s68_, s67_, s68_);
                              _o14->away = K(s69_, s68_, s_half, s67_, s69_, s6_);
                              _o14;
                            }),
                            ({
                              auto _o15 = mk<Nation>();
                              _o15->id = s_ger;
                              _o15->n = s71_;
                              _o15->att = 86.;
                              _o15->mid = 87.;
                              _o15->def = 84.;
                              _o15->r = s_eu;
                              _o15->home = K(s72_, s73_, s_chest, s73_, s72_, s73_);
                              _o15->away = K(s74_, s75_, s_sash, s74_, s74_, s6_);
                              _o15;
                            }),
                            ({
                              auto _o16 = mk<Nation>();
                              _o16->id = s_por;
                              _o16->n = s77_;
                              _o16->att = 88.;
                              _o16->mid = 87.;
                              _o16->def = 85.;
                              _o16->r = s_eu;
                              _o16->home = K(s78_, s79_, s_half, s79_, s78_, s44_);
                              _o16->away = K(s6_, s79_, s_chest, s6_, s6_, s78_);
                              _o16;
                            }),
                            ({
                              auto _o17 = mk<Nation>();
                              _o17->id = s_jpn;
                              _o17->n = s81_;
                              _o17->att = 80.;
                              _o17->mid = 82.;
                              _o17->def = 79.;
                              _o17->r = s_as;
                              _o17->home = K(s83_, s84_, s_hoops, s83_, s83_, s6_);
                              _o17->away = K(s67_, s85_, s_stripes, s67_, s67_, s51_);
                              _o17;
                            })});
  NAMES = Dict<Arr<Str>>::make()
              .put(s_ar,
                   Arr<Str>({s86_, s87_, s88_, s89_, s90_, s91_, s92_, s93_, s94_, s95_, s96_, s97_, s98_, s99_, s100_, s101_, s102_, s103_, s104_}))
              .put(s_af, Arr<Str>({s105_, s106_, s107_, s108_, s109_, s110_, s111_, s112_, s113_, s114_, s115_, s116_, s117_, s118_, s119_, s120_,
                                   s121_, s122_, s123_}))
              .put(s_la, Arr<Str>({s124_, s125_, s126_, s127_, s128_, s129_, s130_, s131_, s132_, s133_, s134_, s135_, s136_, s137_, s138_, s139_,
                                   s140_, s141_, s142_}))
              .put(s_eu, Arr<Str>({s143_, s144_, s145_, s146_, s147_, s148_, s149_, s150_, s151_, s152_, s153_, s154_, s155_, s156_, s157_, s158_,
                                   s159_, s160_, s161_}))
              .put(s_as, Arr<Str>({s162_, s163_, s164_, s165_, s166_, s167_, s168_, s169_, s170_, s171_, s172_, s173_, s174_, s175_, s176_, s177_,
                                   s178_, s179_, s180_}));
  SKIN = Dict<Arr<Str>>::make()
             .put(s_ar, Arr<Str>({s181_, s182_, s183_, s184_}))
             .put(s_af, Arr<Str>({s185_, s186_, s187_, s188_}))
             .put(s_la, Arr<Str>({s189_, s183_, s187_, s182_}))
             .put(s_eu, Arr<Str>({s190_, s191_, s187_, s181_}))
             .put(s_as, Arr<Str>({s192_, s193_, s194_, s195_}));
  HAIR = Dict<Arr<Str>>::make()
             .put(s_ar, Arr<Str>({s196_, s197_, s198_}))
             .put(s_af, Arr<Str>({s199_, s196_}))
             .put(s_la, Arr<Str>({s197_, s198_, s200_}))
             .put(s_eu, Arr<Str>({s198_, s201_, s202_, s196_}))
             .put(s_as, Arr<Str>({s203_, s196_, s204_}));
  /* [x, z] : x من -1 (مرماك) إلى 1 (مرمى الخصم)، z من -1 إلى 1*/
  FORMS = Dict<Arr<Arr<Num>>>::make()
              .put(s205_, Arr<Arr<Num>>({Arr<Num>({-1., 0.}), Arr<Num>({-.62, -.78}), Arr<Num>({-.72, -.27}), Arr<Num>({-.72, .27}),
                                         Arr<Num>({-.62, .78}), Arr<Num>({-.3, 0.}), Arr<Num>({-.05, -.4}), Arr<Num>({-.05, .4}),
                                         Arr<Num>({.5, -.75}), Arr<Num>({.62, 0.}), Arr<Num>({.5, .75})}))
              .put(s206_, Arr<Arr<Num>>({Arr<Num>({-1., 0.}), Arr<Num>({-.62, -.78}), Arr<Num>({-.72, -.27}), Arr<Num>({-.72, .27}),
                                         Arr<Num>({-.62, .78}), Arr<Num>({-.05, -.78}), Arr<Num>({-.2, -.25}), Arr<Num>({-.2, .25}),
                                         Arr<Num>({-.05, .78}), Arr<Num>({.55, -.22}), Arr<Num>({.6, .22})}))
              .put(s207_, Arr<Arr<Num>>({Arr<Num>({-1., 0.}), Arr<Num>({-.62, -.78}), Arr<Num>({-.72, -.27}), Arr<Num>({-.72, .27}),
                                         Arr<Num>({-.62, .78}), Arr<Num>({-.3, -.25}), Arr<Num>({-.3, .25}), Arr<Num>({.28, -.72}),
                                         Arr<Num>({.22, 0.}), Arr<Num>({.28, .72}), Arr<Num>({.64, 0.})}))
              .put(s208_, Arr<Arr<Num>>({Arr<Num>({-1., 0.}), Arr<Num>({-.62, -.78}), Arr<Num>({-.72, -.27}), Arr<Num>({-.72, .27}),
                                         Arr<Num>({-.62, .78}), Arr<Num>({-.36, 0.}), Arr<Num>({.08, -.8}), Arr<Num>({-.04, -.28}),
                                         Arr<Num>({-.04, .28}), Arr<Num>({.08, .8}), Arr<Num>({.64, 0.})}))
              .put(s209_, Arr<Arr<Num>>({Arr<Num>({-1., 0.}), Arr<Num>({-.7, -.45}), Arr<Num>({-.76, 0.}), Arr<Num>({-.7, .45}),
                                         Arr<Num>({-.12, -.85}), Arr<Num>({-.3, -.28}), Arr<Num>({.02, 0.}), Arr<Num>({-.3, .28}),
                                         Arr<Num>({-.12, .85}), Arr<Num>({.55, -.24}), Arr<Num>({.6, .24})}))
              .put(s210_, Arr<Arr<Num>>({Arr<Num>({-1., 0.}), Arr<Num>({-.7, -.45}), Arr<Num>({-.76, 0.}), Arr<Num>({-.7, .45}),
                                         Arr<Num>({-.12, -.85}), Arr<Num>({-.25, -.25}), Arr<Num>({-.25, .25}), Arr<Num>({-.12, .85}),
                                         Arr<Num>({.5, -.72}), Arr<Num>({.62, 0.}), Arr<Num>({.5, .72})}))
              .put(s211_, Arr<Arr<Num>>({Arr<Num>({-1., 0.}), Arr<Num>({-.58, -.85}), Arr<Num>({-.72, -.42}), Arr<Num>({-.76, 0.}),
                                         Arr<Num>({-.72, .42}), Arr<Num>({-.58, .85}), Arr<Num>({-.12, -.45}), Arr<Num>({-.28, 0.}),
                                         Arr<Num>({-.12, .45}), Arr<Num>({.55, -.24}), Arr<Num>({.6, .24})}));
  NUMS = Arr<Num>({1., 2., 4., 5., 3., 6., 8., 10., 7., 9., 11.});
}
}  // namespace g
