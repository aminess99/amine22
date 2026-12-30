/* مولّد من animation/BodyLayers.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
NDict<Arr<Num>> BACK;
NDict<Arr<Num>> THRU;
/* e: الزمن من لمسة الكرة (سالب قبلها)، k0: كم دام التحضير كله*/
void swing(Arr<Num> o, Num mv, Num side, Num e, Num k0) {
  Arr<Num> B = BACK[mv];
  Arr<Num> T = THRU[mv];
  Str h = ((side < 0.) ? s_L : s_R);
  Str q = ((side < 0.) ? s_R : s_L);
  Num g = ((side < 0.) ? -1. : 1.);
  Num F = DI[cat(s_f, h)];
  Num K = DI[cat(s_k, h)];
  Num A = DI[cat(s_n, h)];
  if ((tr(B) && (k0 > .07)) && (e < -.012)) {
    Num pk = min_(B[5], k0 * .5);
    Num w = s01((e + k0) / max_(.03, k0 - pk)) * (1. - s01((e + pk) / (pk - .012)));
    if (w > .004) {
      o.w(F) += (B[0] - o[F]) * w;
      o.w(K) += (B[1] - o[K]) * w;
      o.w(A) += (B[2] - o[A]) * w;
      o.w(1.) += (-g * B[3] - o[1.]) * w * .8;
      o.w(7.) += (g * B[3] * 1.25 - o[7.]) * w * .8;
      o.w(DI[cat(s_aB, q)]) += max_(0., B[4] - o[DI[cat(s_aB, q)]]) * w;
      o.w(DI[cat(s_aF, h)]) += min_(0., -B[4] * .55 - o[DI[cat(s_aF, h)]]) * w;
    }
  }
  if ((tr(T) && (e > 0.)) && (e < T[4])) {
    Num w = s01(e / T[3]) * (1. - s01((e - T[3] - .03) / (T[4] - T[3] - .03)));
    if (w > .004) {
      Num d = max_(0., T[0] - o[F]);
      Num r = min_(1., d / 14.);
      o.w(F) += d * w;
      o.w(K) += (T[1] - o[K]) * w * r;
      o.w(1.) += (g * T[2] - o[1.]) * w * r * .7;
      o.w(7.) += (-g * T[2] * 1.1 - o[7.]) * w * r * .7;
      o.w(DI[cat(s_aF, q)]) += min_(0., -T[0] * .4 - o[DI[cat(s_aF, q)]]) * w * r;
      o.w(DI[cat(s_aF, h)]) += max_(0., T[0] * .4 - o[DI[cat(s_aF, h)]]) * w * r;
    }
  }
}
/* الارتماء: يثني ركبتيه وينزل، ثم يدفع بالساق البعيدة عاد يطير. t: كم مضى منذ بدأ، at0: من أين بدأت الحركة، low: كرة أرضية (ينزل ولا يقفز)*/
void loadUp(Arr<Num> o, Num t, Num at0, Num side) {
  Num T = .19;
  Num w = s01(t / .06) * (1. - s01((t - .09) / (T - .09))) * max_(0., 1. - at0 / .32);
  if (w < .004) { return; }
  Str n = ((side > 0.) ? s_R : s_L);
  Str f = ((side > 0.) ? s_L : s_R);
  o.w(5.) *= 1. - w;
  o.w(2.) *= 1. - .75 * w;
  o.w(8.) *= 1. - .5 * w;
  {
    auto _1 = Arr<Tup<Str, Num>>({({
                                    auto _3 = mk<TupO<Str, Num>>();
                                    _3->_0 = cat(s_f, n);
                                    _3->_1 = 62.;
                                    _3;
                                  }),
                                  ({
                                    auto _4 = mk<TupO<Str, Num>>();
                                    _4->_0 = cat(s_k, n);
                                    _4->_1 = 92.;
                                    _4;
                                  }),
                                  ({
                                    auto _5 = mk<TupO<Str, Num>>();
                                    _5->_0 = cat(s_n, n);
                                    _5->_1 = 26.;
                                    _5;
                                  }),
                                  ({
                                    auto _6 = mk<TupO<Str, Num>>();
                                    _6->_0 = cat(s_b, n);
                                    _6->_1 = 24.;
                                    _6;
                                  }),
                                  ({
                                    auto _7 = mk<TupO<Str, Num>>();
                                    _7->_0 = cat(s_f, f);
                                    _7->_1 = 52.;
                                    _7;
                                  }),
                                  ({
                                    auto _8 = mk<TupO<Str, Num>>();
                                    _8->_0 = cat(s_k, f);
                                    _8->_1 = 84.;
                                    _8;
                                  }),
                                  ({
                                    auto _9 = mk<TupO<Str, Num>>();
                                    _9->_0 = cat(s_n, f);
                                    _9->_1 = 28.;
                                    _9;
                                  }),
                                  ({
                                    auto _10 = mk<TupO<Str, Num>>();
                                    _10->_0 = cat(s_b, f);
                                    _10->_1 = 18.;
                                    _10;
                                  }),
                                  ({
                                    auto _11 = mk<TupO<Str, Num>>();
                                    _11->_0 = cat(s_aF, n);
                                    _11->_1 = 30.;
                                    _11;
                                  }),
                                  ({
                                    auto _12 = mk<TupO<Str, Num>>();
                                    _12->_0 = cat(s_aF, f);
                                    _12->_1 = 26.;
                                    _12;
                                  }),
                                  ({
                                    auto _13 = mk<TupO<Str, Num>>();
                                    _13->_0 = cat(s_aB, n);
                                    _13->_1 = 34.;
                                    _13;
                                  }),
                                  ({
                                    auto _14 = mk<TupO<Str, Num>>();
                                    _14->_0 = cat(s_aB, f);
                                    _14->_1 = 30.;
                                    _14;
                                  }),
                                  ({
                                    auto _15 = mk<TupO<Str, Num>>();
                                    _15->_0 = cat(s_e, n);
                                    _15->_1 = 58.;
                                    _15;
                                  }),
                                  ({
                                    auto _16 = mk<TupO<Str, Num>>();
                                    _16->_0 = cat(s_e, f);
                                    _16->_1 = 58.;
                                    _16;
                                  })});
    for (size_t _2 = 0; _2 < _1.n(); _2++) {
      auto _17 = _1.v()[_2];
      Str d = _17->_0;
      Num v = _17->_1;
      o.w(DI[d]) += (v - o[DI[d]]) * w;
    }
  }
  o.w(0.) += (22. - o[0.]) * w;
  o.w(6.) += (20. - o[6.]) * w;
  o.w(9.) += (-20. - o[9.]) * w;
}
/* من يقف حي: يتنفس، ينقل وزنه، ينظر حوله، ويفعل شيئاً صغيراً كل بضع ثوانٍ. busy: الكرة قريبة فلا يفعل إلا الخطوات الصغيرة. sad: حركة حزن كاملة لا نغيّر
 * ذراعيها*/
void alive(Arr<Num> o, Num time, Num i, Num w, Num busy, Num sad) {
  Num u = time * 1.75 + i * 2.1;
  Num b = sin_(u);
  Num c = sin_(time * .93 + i * 1.3);
  Num k = sin_(time * .61 + i * 4.7);
  o.w(6.) += (1.6 * b + (tr(sad) ? 2. * k : 0.)) * w;
  o.w(13.) += (2.2 * b + 2. * c) * w;
  o.w(14.) += (2.2 * b - 2. * c) * w;
  o.w(11.) += 5. * k * w;
  o.w(12.) -= 5. * c * w;
  o.w(9.) -= .8 * b * w;
  o.w(2.) += 2.4 * c * w;
  o.w(8.) -= 2.6 * c * w;
  o.w(1.) += 4. * k * w;
  o.w(7.) -= 3. * k * w;
  o.w(27.) += 7. * max_(0., c) * w;
  o.w(21.) += 4. * max_(0., c) * w;
  o.w(28.) += 7. * max_(0., -c) * w;
  o.w(22.) += 4. * max_(0., -c) * w;
  if (tr(sad)) { o.w(10.) += 9. * sin_(time * 1.9 + i) * w; }
  Num P = 2.6 + (fmod(i * 7., 5.)) * .35;
  Num x = (time + i * 1.37) / P;
  Num n = floor(x);
  Num t = (x - n) * P;
  Num r = fmod(n * 7. + i * 5., 11.);
  Num L = Arr<Num>({1.7, 1.5, 1.9, 1.2, 1.6, 1.4})[fmod(r, 6.)];
  if (t > L) { return; }
  Num q = s01(t / .28) * (1. - s01((t - L + .32) / .32)) * w;
  if (q < .004) { return; } /* خطوات صغيرة في مكانه: القدمان بالتناوب */
  if ((tr(busy) || tr(sad)) || (fmod(r, 6.) == 0.)) {
    Num a = sin_(t * 13.) * (tr(sad) ? .5 : 1.);
    Num l = max_(0., a);
    Num m = max_(0., -a);
    o.w(21.) += 20. * l * q;
    o.w(27.) += 42. * l * q;
    o.w(29.) += 10. * l * q;
    o.w(22.) += 20. * m * q;
    o.w(28.) += 42. * m * q;
    o.w(30.) += 10. * m * q;
    o.w(2.) += 3. * (l - m) * q;
    if (!tr(sad)) {
      o.w(11.) += (18. - 26. * l) * q;
      o.w(12.) += (18. - 26. * m) * q;
      o.w(17.) += 34. * q;
      o.w(18.) += 34. * q;
    }
    return;
  }
  Str h = (tr(fmod(n + i, 2.)) ? s_L : s_R);
  Num g = ((h == s_L) ? 1. : -1.);
  auto to = [&](Str d, Num v) -> void { o.w(DI[d]) += (v - o[DI[d]]) * q; };
  if (fmod(r, 6.) == 1.) {
    o.w(10.) += 38. * g * sin_(t / L * 6.2832) * q;
    o.w(7.) += 12. * g * sin_(t / L * 6.2832) * q;
  } else if (fmod(r, 6.) == 2.) { /* ينظر خلفه يميناً ويساراً */ /* يداه على خصره */
    {
      auto _18 = Arr<Str>({s_L, s_R});
      for (size_t _19 = 0; _19 < _18.n(); _19++) {
        Str e = _18.v()[_19];
        to(cat(s_aF, e), -16.);
        to(cat(s_aB, e), 46.);
        to(cat(s_aT, e), 46.);
        to(cat(s_e, e), 98.);
      }
    }
    o.w(6.) += 5. * q;
  } else if (fmod(r, 6.) == 3.) {
    to(cat(s_aF, h), 88. + 8. * sin_(t * 9.));
    to(cat(s_aB, h), 22.);
    to(cat(s_e, h), 14.);
    o.w(7.) -= 10. * g * q;
    o.w(10.) += 16. * g * q;
  } else if (fmod(r, 6.) == 4.) { /* يوجّه زميله */
    to(cat(s_aF, h), 92.);
    to(cat(s_aB, h), 12.);
    to(cat(s_aT, h), 42.);
    to(cat(s_e, h), 126.);
    o.w(9.) += 8. * q;
  } else { /* يمسح جبينه */
    Num z = 14. * sin_(t * 16.);
    {
      auto _20 = Arr<Str>({s_L, s_R});
      for (size_t _21 = 0; _21 < _20.n(); _21++) {
        Str e = _20.v()[_21];
        to(cat(s_aB, e), 20. + z * ((e == s_L) ? 1. : -1.));
        to(cat(s_e, e), 20.);
      }
    }
  }
}
void init_BodyLayers() {
  /* لكل ركلة: قبل اللمسة [فخذ، ركبة، كاحل، لفّ الحوض، فتح الذراع، قبل اللمسة بكم يبلغ أقصاه]، وبعدها [فخذ، ركبة، لفّ الحوض، متى القمة، متى تنتهي]*/
  BACK = NDict<Arr<Num>>::make()
             .put(0., Arr<Num>({-32., 58., 2., 16., 38., .07}))
             .put(1., Arr<Num>({-42., 100., -30., 24., 72., .09}))
             .put(2., Arr<Num>({-40., 92., -22., 20., 66., .095}))
             .put(4., Arr<Num>({-30., 62., -16., 8., 36., .07}))
             .put(5., Arr<Num>({-38., 88., -26., 19., 54., .085}))
             .put(10., Arr<Num>({-26., 74., -10., 10., 40., .075}))
             .put(11., Arr<Num>({-34., 94., -24., 14., 58., .09}))
             .put(14., Arr<Num>({-34., 98., -26., 18., 66., .09}))
             .put(15., Arr<Num>({-34., 94., -24., 16., 58., .085}));
  THRU = NDict<Arr<Num>>::make()
             .put(0., Arr<Num>({44., 16., 16., .1, .3}))
             .put(1., Arr<Num>({84., 12., 27., .12, .38}))
             .put(2., Arr<Num>({78., 12., 22., .13, .38}))
             .put(4., Arr<Num>({38., 22., -12., .09, .28}))
             .put(5., Arr<Num>({64., 12., 20., .11, .34}))
             .put(10., Arr<Num>({46., 14., 12., .09, .28}))
             .put(11., Arr<Num>({66., 16., -14., .12, .34}))
             .put(15., Arr<Num>({74., 14., 20., .12, .36}));
}
}  // namespace g
