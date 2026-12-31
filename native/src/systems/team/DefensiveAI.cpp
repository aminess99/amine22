/* مولّد من ai/DefensiveAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* الدفاع الجماعي: خط واحد يتقدم ويتراجع معاً، ومراقبة الخطرين، وإغلاق المساحات. الضغط نفسه في PressingAI*/
void Match::defend(Num t, Num s, Ref<Ent> c, Arr<Ref<Ent>> all, Arr<Ref<Ent>> foes) {
  Ref<Plan> K = this->plan(t);
  Ref<TeamMind> T = this->tm[t];
  Ref<Line> G = CFG->team->line;
  Ref<Ent> b = this->ball;
  Ref<Ent> own = b->owner;
  Num lx = c->x * s;
  Num gx = -PL * s;
  SetK<Ref<Ent>> left = SetK<Ref<Ent>>::of(all);
  Bool D = Bool((this->human < 0.) || tr(this->hum(t)));
  Num loose = (tr(D) ? 1. : this->D->loose);
  Num nd = (tr(own) ? this->near(c->x, c->z, all, und<Ref<Ent>>())->_1 : 5.);
  Bool facing = (tr(own) ? Bool(cos_(angd(own->rot, ((s > 0.) ? -M_PI / 2. : M_PI / 2.))) > .1) : Bool(true));
  auto put = [&](Ref<Ent> p, Num x, Num z, Num v, Str role) -> void {
    this->put(p, x, z, v, role);
    left.del(p);
  };
  Ref<Orders> O = CFG->team->orders;
  MapK<Ref<Ent>, Num> od = MapK<Ref<Ent>, Num>::make(); /* من ينتظر المرتدة لا يعود: يقف عند آخر مدافعيهم، جاهزاً للانطلاق */
  {
    auto _1 = all;
    for (size_t _2 = 0; _2 < _1.n(); _2++) {
      Ref<Ent> p = _1.v()[_2];
      if ((toS(od.get(p)) == s_wait) && (this->chase[t][0] != p)) {
        p->mark = und<Num>();
        put(p, max_(min_(this->offLine(t) - 1.5, lx + O->wait), -8.), clamp(p->base[1] * 18. + c->z * .25, -26., 26.), .7, s_zone);
      }
    }
  } /* خط الدفاع يصعد إذا أدار حامل الكرة ظهره، ويتراجع إذا كان حراً ووجهه للمرمى */
  Num L = lx * G->k - G->back + ((tr(own) && !tr(facing)) ? G->step : 0.) - (((tr(own) && tr(facing)) && (nd > 4.5)) ? G->drop : 0.);
  Num dp = clamp((G->deep->from - lx) / (G->deep->from - G->deep->to), 0., 1.); /* الكرة في ثلثنا: خط الدفاع والوسط ينزلان خلفها */
  L = clamp(min_(L + K->line, lx - 1.5 - dp * G->deep->line), G->min, G->max + K->line);
  T->L += (L - T->L) * .4;
  L = T->L;
  Bool back3 = Bool(all.filter([&](Ref<Ent> p) -> Bool { return Bool(p->ln == s_df); }).len() < 4.);
  auto zone = [&](Ref<Ent> p) -> Arr<Num> {
    auto _3 = p->base;
    Num bx = _3[0];
    Num bz = _3[1];
    if ((p->ln == s_df) || ((tr(back3) && (fabs(bz) > .8)) && (lx < -14.))) {
      return Arr<Num>({L + ((fabs(bz) < .4) ? -.8 : 0.), clamp(bz * 20. + c->z * .42, -30., 30.)});
    }
    if (p->ln == s_mf) {
      return Arr<Num>(
          {min_(L + 11. + (bx + .25) * 13., max_(lx + 5. - dp * G->deep->mid, L + 7. - dp * G->deep->gap)), clamp(bz * 21. + c->z * .45, -30., 30.)});
    } /* الجناح يعود خلف الكرة ويغلق جهته، ورأس الحربة يبقى أعلى */
    Bool back = Bool(((fabs(bz) > .45) && !tr(K->counter)) && (lx < G->trackFrom + min_(0., K->press) * 14.));
    return Arr<Num>(
        {(tr(back) ? clamp(lx - G->track, L + 9., 34.)
                   : max_(clamp(bx * 23. + lx * .55 - 8. + K->press * 6., lx - 13., 34.), ((tr(K->counter) && (p->ln == s_fw)) ? 2. : -99.))),
         clamp(bz * (tr(back) ? 24. : 21.) + c->z * .4, -28., 28.)});
  }; /* يتعلم أثناء المباراة: من أي جهة يهاجمون؟ ومن أخطرهم؟ فتميل الكتلة إلى تلك الجهة ويُراقَب ذلك اللاعب عن قرب */
  Ref<Adapt> A = CFG->team->adapt;
  NDict<Num> H = ({
    NDict<Num> _4 = T->thr;
    tr(_4) ? _4 : (T->thr = NDict<Num>::make());
  });
  Bool smart = Bool(!tr(this->hum(t)));
  if ((tr(own) && (lx < A->from)) && (own->id != T->seen)) {
    T->seen = own->id;
    T->bias = ({
                Num _5 = T->bias;
                tr(_5) ? _5 : 0.;
              }) +
              (clamp(c->z * s / 22., -1., 1.) - ({
                 Num _6 = T->bias;
                 tr(_6) ? _6 : 0.;
               })) *
                  A->learn;
    H.w(own->id) = ({
                     Num _7 = H[own->id];
                     tr(_7) ? _7 : 0.;
                   }) +
                   (((fabs(c->z) < 20.) && (lx < -28.)) ? 2. : 1.);
    Num sum = 0.;
    Num mx = 0.;
    Num id = -1.;
    {
      auto _8 = H.keys();
      for (size_t _9 = 0; _9 < _8.n(); _9++) {
        Num k = _8.v()[_9];
        {
          sum += H[k];
          if (H[k] > mx) {
            mx = H[k];
            id = k;
          }
        }
      }
    }
    T->star = (((mx >= A->need) && (mx > sum * A->share)) ? id : -1.);
  }
  this->pressing(t, s, c, all, foes, put, left, L);
  Bool lost = Bool(T->mode == s_counter);
  Num bz = (tr(smart) ? ({
                          Num _10 = T->bias;
                          tr(_10) ? _10 : 0.;
                        }) * s *
                            A->shift * this->D->read
                      : 0.);
      /* الجهة بالنسبة إلى اتجاه اللعب، فلا تنقلب بعد الشوط */ /* المراقبة: كل خصم خطير له مدافع واحد. منطقة: يبقى أقرب إلى مكانه. رجل لرجل: يلتصق به
                                                                */
  Arr<Ref<Ent>> th =
      foes.filter([&](Ref<Ent> o) -> Bool { return Bool((tr(o->i) && (o != c)) && (o->x * s < L + 27.)); }).sort([&](Ref<Ent> x, Ref<Ent> y) -> Num {
        return x->x * s + fabs(x->z) * .25 - (y->x * s + fabs(y->z) * .25);
      });
  {
    auto _11 = th;
    for (size_t _12 = 0; _12 < _11.n(); _12++) {
      Ref<Ent> o = _11.v()[_12];
      Num ox = o->x * s;
      Ref<Ent> w = und<Ref<Ent>>();
      Num wv = 13.5;
      {
        auto _13 = left.arr();
        for (size_t _14 = 0; _14 < _13.n(); _14++) {
          Ref<Ent> p = _13.v()[_14];
          if ((p->ln == s_fw) && !tr(lost)) { continue; }
          Arr<Num> z = zone(p);
          Num v = hypot_(z[0] - ox, z[1] - o->z) * .6 + hypot_(p->x - o->x, p->z - o->z) * .45;
          if (p->mark == o->id) { v -= ((toS(od.get(p)) == s_man) ? 9. : 3.); }
          if (toS(od.get(p)) == s_man) { v -= 2.; }
          if ((p->ln == s_mf) && (ox < L + 5.)) { v += ((ox < -33.) ? 0. : 3.); }
          if ((ox < -33.) && (fabs(o->z) < 16.)) { v -= 5.; }
          if ((p->ln == s_df) && (ox > L + 13.)) { v += 6.; }
          if (v < wv) {
            wv = v;
            w = p;
          }
        }
      }
      if (!tr(w)) { continue; }
      w->mark = o->id;
      Num l = ({
        Num _15 = hypot_(gx - o->x, o->z);
        tr(_15) ? _15 : 1.;
      });
      Num m0 = ({
        Num _16 = hypot_(b->x - o->x, b->z - o->z);
        tr(_16) ? _16 : 1.;
      });
      Bool box = Bool(ox < -33.);
      Bool away = Bool(o->vx * s < -5.6);
      Bool man = Bool(toS(od.get(w)) == s_man);
      Bool star = Bool(tr(smart) && (o->id == T->star));
      Num k = (tr(man) ? 1. : (tr(lost) ? 1. : (tr(box) ? 1.1 : (tr(star) ? 1.7 : 2.7))) * loose / K->tight);
      Num m = (tr(lost) ? 1.4 : .7);
      Arr<Num> z = zone(w);
      Num W = min_(.97, ((tr(box) || tr(away)) ? .92 : ((ox < L + 7.) ? .62 : .38) * K->tight) / sqrt(loose));
      if (tr(lost) && (hypot_(o->x - c->x, o->z - c->z) < 16.)) { W = .95; }
      if (tr(man)) {
        W = max_(W, O->tight);
      } else if (tr(star)) {
        W = max_(W, A->tight);
      }
      Num x = z[0] + ((o->x + (gx - o->x) / l * k + (b->x - o->x) / m0 * m) * s - z[0]) * W;
      Num zz = z[1] + (o->z - o->z / l * k + (b->z - o->z) / m0 * m - z[1]) * W;
      if (((w->ln == s_df) && !tr(away)) && !tr(box)) { x = clamp(x, L - G->flat, L + G->out); }
      if ((w->ln == s_df) && tr(away)) { x = min_(x, ox - .8); }
      put(w, x, zz, ((((tr(box) || tr(away)) || tr(lost)) || tr(man)) ? .96 : .7 + K->press * .16), s_mark);
    }
  } /* البقية في أماكنهم بالتشكيل، متقاربين، يميل كل منهم إلى خط التمرير القريب منه */
  {
    auto _17 = left.arr().copy();
    for (size_t _18 = 0; _18 < _17.n(); _18++) {
      Ref<Ent> p = _17.v()[_18];
      p->mark = und<Num>();
      auto _19 = zone(p);
      Num x = _19[0];
      Num z = _19[1];
      z = clamp(z + bz, -31., 31.);
      if ((p->ln == s_mf) && tr(own)) {
        Ref<Ent> g = und<Ref<Ent>>();
        Num gv = 99.;
        {
          auto _20 = th;
          for (size_t _21 = 0; _21 < _20.n(); _21++) {
            Ref<Ent> o = _20.v()[_21];
            Num v = o->x * s + fabs(o->z) * .3;
            Num d = hypot_(p->x - o->x, p->z - o->z);
            if ((d < 16.) && (v < gv)) {
              gv = v;
              g = o;
            }
          }
        }
        if (tr(g)) {
          Num u = .62;
          Num k = CFG->team->press->tilt;
          x = x * (1. - k) + (c->x + (g->x - c->x) * u) * s * k;
          z = z * (1. - k) + (c->z + (g->z - c->z) * u) * k;
          x = max_(x, L + 3.);
        }
      }
      Bool far =
          ((p->ln == s_fw) ? Bool((p->x * s > lx + 1.) && (x < lx + 1.)) : Bool((p->ln == s_df) && ((p->x * s - x > 2.) || (x - p->x * s > G->up))));
      put(p, x, z, (tr(far) ? G->hurry + min_(0., K->press) * .28 : ((p->ln == s_fw) ? .66 : .74) + K->press * ((lx > -15.) ? .18 : .06)), s_zone);
    }
  }
}
void init_DefensiveAI() {}
}  // namespace g
