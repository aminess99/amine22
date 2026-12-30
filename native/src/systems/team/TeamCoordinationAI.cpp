/* مولّد من ai/TeamCoordinationAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* التعاون: توزيع البقع والأدوار بين الزملاء بلا تزاحم.
   كل نظام يطلب دوراً من هنا، فلا يذهب لاعبان إلى المكان نفسه ولا يترك الفريق خلفه فراغاً.
   الأدوار بالكرة: run جري خلف الدفاع، decoy جري يسحب مدافعاً، drop نزول للاستلام، over/under ظهير من الخارج أو الداخل، sup زاوية تمرير، back خيار
   خلفي، space يفرغ المكان، box المنطقة، free العرض والعمق، rest حماية. بدون الكرة: press ضاغط، cover مغطٍّ، lane يغلق التمرير، guard يحمي المساحة، mark
   مراقب، zone في مكانه بالتشكيل.*/
Arr<Num> Match::anchor(Ref<Ent> p, Bool attacking) {
  Num s = this->dir[p->team];
  Ref<Ent> b = this->ball;
  Num bl = b->x * s;
  auto _1 = p->base;
  Num bx = _1[0];
  Num bz = _1[1];
  Num W = this->plan(p->team)->width;
  Num lx = und<Num>();
  Num z = und<Num>();
  if (tr(attacking)) {
    lx = bx * 27. + bl * .62 + 9.;
    z = bz * 28. * W + b->z * .12;
    if (p->ln == s_df) { lx = min_(lx, 14.); }
  } else {
    lx = bx * 23. + bl * .58 - 9.;
    z = bz * 21. + b->z * .36;
    if (p->ln == s_fw) { lx = max_(lx, bl - 14.); }
  }
  return Arr<Num>({clamp(lx, -47., 46.) * s, clamp(z, -32., 32.)});
}
/* يسجل دور اللاعب ومكانه. من تمركزه أضعف يقف أبعد قليلاً عن المكان المثالي، ويتغير خطؤه ببطء كإنسان*/
void Match::put(Ref<Ent> p, Num x, Num z, Num v, Str role) {
  Num k =
      ((((role == s_press) || (role == s_run)) || (role == s_cover))
           ? 0.
           : clamp(.95 - ((((role == s_mark) || (role == s_zone)) || (role == s_lane)) ? p->awr : p->pos), 0., .5) * ((role == s_mark) ? 2.4 : 5.));
  Num s = this->dir[p->team];
  p->tx = clamp(x + sin_(this->t * .31 + p->id * 2.1) * k, -PL + 2., PL - 1.5) * s;
  p->tz = clamp(z + cos_(this->t * .27 + p->id * 1.3) * k, -PW + 1.2, PW - 1.2);
  p->tv = v;
  if (p->role != role) {
    p->role = role;
    p->roleT = this->t;
  }
}
/* يعطي كل بقعة لأنسب لاعب متبقٍ. cost(p, q) أصغر = أنسب، وما فوق max يبقى بلا لاعب*/
SetK<Ref<Ent>> Match::assign(Arr<Arr<Num>> spots, Arr<Ref<Ent>> pool, Fun<Num(Ref<Ent>, Arr<Num>)> cost, Num max,
                             Fun<void(Ref<Ent>, Arr<Num>)> give) {
  SetK<Ref<Ent>> used = SetK<Ref<Ent>>::make();
  {
    auto _2 = spots;
    for (size_t _3 = 0; _3 < _2.n(); _3++) {
      Arr<Num> q = _2.v()[_3];
      Ref<Ent> w = und<Ref<Ent>>();
      Num wv = max;
      {
        auto _4 = pool;
        for (size_t _5 = 0; _5 < _4.n(); _5++) {
          Ref<Ent> p = _4.v()[_5];
          if (tr(used.has(p))) { continue; }
          Num v = cost(p, q);
          if (v < wv) {
            wv = v;
            w = p;
          }
        }
      }
      if (tr(w)) {
        used.add(w);
        give(w, q);
      }
    }
  }
  return used;
}
/* كم لاعباً سيبقى خلف الكرة لو صعد p؟*/
Num Match::behind(Num t, Num lx, Ref<Ent> but) {
  Num s = this->dir[t];
  Num n = 0.;
  {
    auto _6 = this->act(t);
    for (size_t _7 = 0; _7 < _6.n(); _7++) {
      Ref<Ent> p = _6.v()[_7];
      if (((((tr(p->i) && (p != but)) && ((p->ln == s_df) || (p->role == s_rest))) && (p->role != s_over)) && (p->role != s_under)) &&
          (p->x * s < max_(lx - 4., -30.) + 6.)) {
        n++;
      }
    }
  }
  return n;
}
/* كم يبعد أقرب خصم عن خط التمرير، بعد لحظة من الآن؟ المدافع يتحرك، فالزميل يفتح الخط حيث سيكون لا حيث كان. وكلما طالت التمريرة وصل إليها من أبعد*/
Num Match::openGap(Num ax, Num az, Num bx, Num bz, Arr<Ref<Ent>> foes) {
  Ref<Support> S = CFG->team->support;
  Num dx = bx - ax;
  Num dz = bz - az;
  Num L = ({
    Num _8 = hypot_(dx, dz);
    tr(_8) ? _8 : 1.;
  });
  Num m = 9.;
  {
    auto _9 = foes;
    for (size_t _10 = 0; _10 < _9.n(); _10++) {
      Ref<Ent> o = _9.v()[_10];
      Num ox = o->x + o->vx * S->ahead;
      Num oz = o->z + o->vz * S->ahead;
      Num u = clamp(((ox - ax) * dx + (oz - az) * dz) / (L * L), 0., 1.);
      if (u < .06) { continue; }
      Num d = hypot_(ax + dx * u - ox, az + dz * u - oz) - S->reach - u * L * S->grow;
      if (d < m) { m = d; }
    }
  }
  return m;
}
/* أفضل بقعة قريبة: بعيدة عن الخصوم، وخط التمرير إليها مفتوح، ولا يزاحم زميلاً*/
Arr<Num> Match::space(Ref<Ent> p, Arr<Arr<Num>> pts, Ref<Ent> c, Arr<Ref<Ent>> foes, Arr<Ref<Ent>> plan, Num s, Num line, Str near) {
  Num bx = p->tx * s;
  Num bz = p->tz;
  Num bv = -99.;
  Num n = pts.len() + ((p->role == near) ? 1. : 0.);
  for (Num i = 0.; i < n; i++) {
    Bool cur = Bool(i == pts.len());
    Num qx = (tr(cur) ? p->tx * s : pts[i][0]);
    Num qz = (tr(cur) ? p->tz : pts[i][1]);
    Num lx = min_(qx, line - .6);
    Num z = clamp(qz, -PW + 1.5, PW - 1.5);
    Num x = lx * s;
    Num d = hypot_(x - c->x, z - c->z);
    Ref<Support> S = CFG->team->support;
    Bool tight = Bool((near == s_sup) || (near == s_back));
    Num open = this->near(x, z, foes, und<Ref<Ent>>())->_1;
    Num ln = (tr(tight) ? this->openGap(c->x + c->vx * S->lead, c->z + c->vz * S->lead, x, z, foes) : this->lane(c->x, c->z, x, z, foes, und<Num>()));
    Num v = (tr(tight) ? min_(S->free, open) * S->open + min_(4., max_(0., open - S->free)) * .2 + clamp(ln, -1., S->clear) * S->lane -
                             ((ln < S->hid) ? S->hide : 0.)
                       : min_(7., open) * .5 + clamp(ln, -1., 2.6) * .9);
    if ((tr(tight) && (p->ln == s_fw)) && (fabs(p->base[1]) > .55)) {
      v -= max_(0., S->wide - fabs(z)) * .07;
    } /* الجناح يساند من جهته ولا يترك الخط */
    v += lx * .012 - (tr(cur) ? 0. : ({
           Num _11 = pts[i][2];
           tr(_11) ? _11 : 0.;
         })) -
         hypot_(x - p->x, z - p->z) * (tr(tight) ? S->move : .07);
    {
      auto _12 = plan;
      for (size_t _13 = 0; _13 < _12.n(); _13++) {
        Ref<Ent> m = _12.v()[_13];
        Num e = hypot_(m->tx - x, m->tz - z);
        if (e < 10.) { v -= (10. - e) * .42; }
      }
    }
    if (d < 6.) { v -= (6. - d) * .6; }
    if (tr(cur)) { v += (tr(tight) ? ((ln > S->hid) ? S->stay : 0.) : .75); }
    if (v > bv) {
      bv = v;
      bx = lx;
      bz = z;
    }
  }
  return Arr<Num>({bx, bz});
}
/* ماذا يفعل كل لاعب الآن؟ للاختبارات وللعرض*/
Dict<Num> Match::roles(Num t) {
  Dict<Num> r = Dict<Num>::make();
  {
    auto _14 = this->act(t);
    for (size_t _15 = 0; _15 < _14.n(); _15++) {
      Ref<Ent> p = _14.v()[_15];
      if (tr(p->i)) {
        Str k = ((this->ball->owner == p) ? s_ball : ({
          Str _16 = p->role;
          tr(_16) ? _16 : s417_;
        }));
        r.w(k) = ({
                   Num _17 = r[k];
                   tr(_17) ? _17 : 0.;
                 }) +
                 1.;
      }
    }
  }
  return r;
}
void init_TeamCoordinationAI() {}
}  // namespace g
