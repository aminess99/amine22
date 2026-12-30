/* مولّد من ai/ThroughBallAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* التمريرات البينية*/
/* تحليل البينية: لكل زميل نجرب نقاطاً أمامه وعلى جانبيه خلف الدفاع، ونقارن زمن وصوله (حسب سرعته واتجاه جريه) بزمن وصول أسرع مدافع والحارس وبزمن الكرة.
     تفوز المساحة التي يصلها زميلنا أولاً، والأقرب إلى اتجاه عصاك والقوة التي ضغطتها*/
Ref<PassTo> Match::throughSpot(Ref<Ent> p, Ref<Ent> m, Num ax, Num az, Num ideal, Bool high) {
  Num s = this->dir[p->team];
  Ref<Ent> b = this->ball;
  Ref<Through> T = TUNE->through;
  Arr<Ref<Ent>> foes = this->act(1. - p->team);
  Num a0 = atan2_(ax, az);
  Ref<PassTo> best = und<Ref<PassTo>>();
  Num bv = -99.;
  {
    auto _1 = T->lead;
    for (size_t _2 = 0; _2 < _1.n(); _2++) {
      Num g = _1.v()[_2];
      {
        auto _3 = T->wide;
        for (size_t _4 = 0; _4 < _3.n(); _4++) {
          Num w = _3.v()[_4];
          Num x = clamp(m->x + m->vx * .35 + s * g, 3.5 - PL, PL - 3.5);
          Num z = clamp(m->z + m->vz * .35 + w, 2. - PW, PW - 2.);
          Num dx = x - b->x;
          Num dz = z - b->z;
          Num d = hypot_(dx, dz);
          if ((d < 6.) || (d > (tr(high) ? 52. : 42.))) { continue; }
          Num ang = fabs(angd(atan2_(dx, dz), a0));
          if (ang > 1.25) { continue; }
          Num tr_ = this->eta(m, x, z) + .12;
          Num arr = clamp(T->arr - tr_ * 2.1, T->slow, T->fast);
          Num tb = (tr(high) ? clamp(d / 16.5, .95, 2.5) : 2. * d / (min_(25., rollV(d, arr)) + arr));
          Num at = max_(tr_, tb);
          Num tf = 9.;
          {
            auto _5 = foes;
            for (size_t _6 = 0; _6 < _5.n(); _6++) {
              Ref<Ent> o = _5.v()[_6];
              Num l = hypot_(x - o->x, z - o->z);
              Num t = (tr(o->i) ? max_(0., this->eta(o, x, z) - .1) + .2 : max_(0., l - 1.) / 7.2 + .3);
              if (t < tf) { tf = t; }
            }
          }
          Num ln = (tr(high) ? 1.4 : clamp(this->lane(b->x, b->z, x, z, foes, und<Num>()), -1., 1.8));
          Num v = clamp(tf - at, -1.6, 1.) * T->margin + ln * T->lane + (x - m->x) * s * .035 - ang * T->dir - fabs(d - ideal) * .035 -
                  fabs(w) * .02 - max_(0., tr_ - tb) * .6 - max_(0., tb - tr_ - .6) * .3 + ((fabs(z) < 16.) ? .12 : 0.);
          if (v > bv) {
            bv = v;
            best = ({
              auto _o7 = mk<PassTo>();
              _o7->x = x;
              _o7->z = z;
              _o7->v = v;
              _o7->arr = arr;
              _o7->margin = tf - at;
              _o7->tr_ = tr_;
              _o7->tb = tb;
              _o7->lane = ln;
              _o7;
            });
          }
        }
      }
    }
  }
  return best;
}
Ref<AimThrough> Match::aimThrough(Ref<Ent> p, Num ax, Num az, Num pow, Num ideal, Str mod) {
  Ref<ASTT> H = AST(this->U[p->team]->help);
  Num s = this->dir[p->team];
  Num line = this->offLine(p->team);
  Num a0 = atan2_(ax, az);
  Bool high = Bool(mod == s_chip);
  Ref<AimThrough> best = und<Ref<AimThrough>>();
  Num bv = -99.;
  {
    auto _8 = this->act(p->team);
    for (size_t _9 = 0; _9 < _8.n(); _9++) {
      Ref<Ent> m = _8.v()[_9];
      if (((m == p) || !tr(m->i)) || (m->x * s > line + .3)) { continue; }
      Num dx = m->x - p->x;
      Num dz = m->z - p->z;
      Num d = hypot_(dx, dz);
      if ((d < 3.) || (d > 44.)) { continue; }
      if (fabs(angd(atan2_(dx, dz), a0)) > H->cone + .45) { continue; }
      Ref<PassTo> q = this->throughSpot(p, m, ax, az, ideal, high);
      if (!tr(q)) { continue; }
      Num v = q->v + ((m->run > 0.) ? .5 : 0.) + ((m->call > 0.) ? .15 : 0.) + m->base[0] * .35 + (m->pace - .75) * .8 + (m->x - p->x) * s * .012;
      if (v > bv) {
        bv = v;
        best = ({
          auto _o10 = mk<AimThrough>();
          _o10->m = m;
          _o10->spot = q;
          _o10;
        });
      }
    }
  }
  return best;
}
void init_ThroughBallAI() {}
}  // namespace g
