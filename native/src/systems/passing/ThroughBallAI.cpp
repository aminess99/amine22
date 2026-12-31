/* مولّد من ai/ThroughBallAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* نظام التمريرات البينية: أين تلتقي الكرة المستلم، وبأي نوع تُضرب، وكيف يجري إليها دون أن يتوقف، وكيف يلاحقها الدفاع.
   الأنواع: 0 أرضية بين مدافعين، 1 أرضية ملتفة حول مدافع، 2 مرفوعة خفيفة فوق الخط*/
/* المرحلة الأولى: لكل زميل نقاط أمامه وعلى جانبيه، ونقارن زمن وصوله بزمن أسرع مدافع والحارس. ثم تُجرَّب الأنواع الثلاثة على أفضل النقاط بمحاكاة الكرة
   نفسها. mode: 0 يختار النوع وحده، 1 مرفوعة، 2 أرضية فقط*/
Ref<PassTo> Match::throughSpot(Ref<Ent> p, Ref<Ent> m, Num ax, Num az, Num ideal, Num mode) {
  Num s = this->dir[p->team];
  Ref<Ent> b = this->ball;
  Ref<Through> T = TUNE->through;
  Ref<Thru> C = CFG->ball->thru;
  Arr<Ref<Ent>> foes = this->act(1. - p->team);
  Num a0 = atan2_(ax, az);
  Num line = this->offLine(p->team);
  Arr<Ref<Rec2>> top = Arr<Ref<Rec2>>({});
  for (Num i = 0.; i < C->tries; i++) {
    top.push(({
      auto _o1 = mk<Rec2>();
      _o1->x = 0.;
      _o1->z = 0.;
      _o1->v = -99.;
      _o1->tr_ = 0.;
      _o1->tf = 0.;
      _o1->d = 0.;
      _o1;
    }));
  }
  {
    auto _2 = T->lead;
    for (size_t _3 = 0; _3 < _2.n(); _3++) {
      Num g = _2.v()[_3];
      {
        auto _4 = T->wide;
        for (size_t _5 = 0; _5 < _4.n(); _5++) {
          Num w = _4.v()[_5];
          Num x = clamp(m->x + m->vx * .35 + s * g, 3.5 - PL, PL - 3.5);
          Num z = clamp(m->z + m->vz * .35 + w, 2. - PW, PW - 2.);
          Num dx = x - b->x;
          Num dz = z - b->z;
          Num d = hypot_(dx, dz);
          if ((d < 6.) || (d > ((mode == 1.) ? 52. : 42.))) { continue; }
          Num ang = fabs(angd(atan2_(dx, dz), a0));
          if (ang > 1.25) { continue; }
          Num tr_ = this->eta(m, x, z) + C->look;
          Num tf = 9.;
          {
            auto _6 = foes;
            for (size_t _7 = 0; _7 < _6.n(); _7++) {
              Ref<Ent> o = _6.v()[_7];
              Num l = hypot_(x - o->x, z - o->z);
              Num t = (tr(o->i) ? max_(0., this->eta(o, x, z) - .1) + .2 : max_(0., l - 1.) / 7.2 + .3);
              if (t < tf) { tf = t; }
            }
          }
          Num v = clamp(tf - tr_, -1.6, 1.) * T->margin + (x - m->x) * s * C->deep + ((x * s > line + 1.) ? C->behind : 0.) - ang * T->dir -
                  fabs(d - ideal) * .035 - fabs(w) * .02 + ((fabs(z) < 16.) ? .12 : 0.);
          Num i = C->tries - 1.;
          if (v <= top[i]->v) { continue; }
          for (; (i > 0.) && (top[i - 1.]->v < v); i--) { top.w(i) = top[i - 1.]; }
          top.w(i) = ({
            auto _o8 = mk<Rec2>();
            _o8->x = x;
            _o8->z = z;
            _o8->v = v;
            _o8->tr_ = tr_;
            _o8->tf = tf;
            _o8->d = d;
            _o8;
          });
        }
      }
    }
  }
  Ref<PassTo> best = und<Ref<PassTo>>();
  Num bv = -99.;
  {
    auto _9 = top;
    for (size_t _10 = 0; _10 < _9.n(); _10++) {
      Ref<Rec2> q = _9.v()[_10];
      if (q->v < -90.) { continue; }
      Num d = q->d;
      Num ux = (q->x - b->x) / d;
      Num uz = (q->z - b->z) / d;
      Num sx = b->x;
      Num sz = b->z; /* قوة الكرة: تصل إلى النقطة مع المستلم، وتكون قد هدأت فلا تهرب منه */
      Num arr = C->fast;
      Num near = 9.;
      for (Num a = C->fast; a >= C->slow; (void)(a -= .5)) {
        Num e = fabs(2. * d / (min_(CFG->ball->pass->max, rollV(d, a, und<Num>())) + a) - q->tr_ + C->early);
        if (e < near) {
          near = e;
          arr = a;
        }
      }
      Num v0 = min_(CFG->ball->pass->max, rollV(d, arr, und<Num>()));
      Num out = max_(0., arr - C->edge * sqrt(CFG->ball->pass->inside->k * this->roomTo(q->x, q->z, ux, uz))); /* قريبة من الخط وسريعة: ستخرج */
      for (Num k = 0.; k < 4.; k++) {
        Num kind = ((k == 3.) ? 2. : (tr(k) ? 1. : 0.));
        if ((mode == 1.) ? (kind != 2.) : ((mode == 2.) && (kind == 2.))) { continue; }
        if (((kind == 1.) && ((d < C->curlMin) || (p->pas < C->curlSkill))) ||
            (((kind == 2.) && (mode == 0.)) && ((d < C->chipMin) || (p->pas < C->chipSkill)))) {
          continue;
        }
        Num wy = ((kind == 1.) ? ((k == 1.) ? C->curl : -C->curl) : 0.);
        Ref<ThruTry> r = this->thruTry(ux, uz, d, v0, kind, wy, foes);
        Num at = max_(q->tr_, r->t);
        Num margin = q->tf - at;
        Num v = q->v - C->wait * max_(0., r->t - q->tr_ - .1) - C->away * max_(0., q->tr_ - r->t - .5) + clamp(r->gap, -1., C->clear) * C->gap -
                C->flee * max_(0., r->v - C->keep) - out * C->out -
                ((kind == 2.) ? C->chipCost : (tr(kind) ? C->curlCost : 0.)); /* تصل وهي مسرعة: تهرب منه */
        if (v > bv) {
          bv = v;
          best = ({
            auto _o11 = mk<PassTo>();
            _o11->x = q->x;
            _o11->z = q->z;
            _o11->v = v;
            _o11->arr = arr;
            _o11->margin = margin;
            _o11->tr_ = q->tr_;
            _o11->tb = r->t;
            _o11->lane = r->gap;
            _o11->k = kind;
            _o11->wy = wy;
            _o11;
          });
        }
      }
    }
  }
  return best;
}
/* مسار الكرة إلى النقطة، مختصراً: متى تصل، وبأي سرعة، وبكم يتأخر عنها أقرب خصم على طول الطريق؟ العالية لا تُقطع إلا حين تنزل.
     المسار يُحسب مرة في اتجاهه ثم يُدار حتى ينتهي عند النقطة، والركلة نفسها تُحل بالفيزياء الكاملة*/
Ref<ThruTry> Match::thruTry(Num ux, Num uz, Num d, Num v0, Num kind, Num wy, Arr<Ref<Ent>> foes) {
  Ref<Ent> b = this->ball;
  Ref<Thru> C = CFG->ball->thru;
  Num H = .08;
  Arr<Num> A = Arr<Num>({});
  Arr<Num> L = Arr<Num>({});
  Num g = d * C->land;
  Num T = this->chipTime(g);
  Bool hi = Bool(kind == 2.);
  Num v = (tr(hi) ? g / T : v0 * .955);
  Num a = 0.;
  Num l = 0.;
  Num f = 0.;
  Num w = wy;
  Num t = 0.;
  Num gap = 9.;
  Bool down = Bool(false);
  while ((t < 3.6) && (a < d)) {
    if (tr(hi) && (t < T)) {
      a += v * H;
    } else {
      if (tr(hi) && !tr(down)) {
        down = Bool(true);
        v *= C->bounce;
      }
      v -= ((DRAG + ((v < 14.) ? (14. - v) * .0006 : 0.)) * v * v + ROLL + ((v < SLOWV) ? (SLOWV - v) * GRIP : 0.)) * H;
      if (v < 1.) {
        t = 5.;
        break;
      }
      f += w * MAG * H;
      w *= 1. - 1.8 * H;
      a += v * cos_(f) * H;
      l += v * sin_(f) * H;
    }
    t += H;
    A.push(a);
    L.push(l);
  }
  Num e = atan2_(l, ({
                   Num _12 = a;
                   tr(_12) ? _12 : 1.;
                 }));
  Num c = cos_(e);
  Num n = sin_(e);
  {
    auto _13 = foes;
    for (size_t _14 = 0; _14 < _13.n(); _14++) {
      Ref<Ent> o = _13.v()[_14];
      Num X = o->x + o->vx * .25 - b->x;
      Num Z = o->z + o->vz * .25 - b->z;
      Num oa = X * ux + Z * uz;
      Num ol = X * uz - Z * ux;
      if (((oa < -4.) || (oa > d + 9.)) || (fabs(ol) > 11.)) { continue; }
      Num fast = C->react - o->rea * .18;
      Num arm = (tr(o->i) ? .8 : 1.3);
      for (Num i = 0.; i < A.len(); i++) {
        Num s = (i + 1.) * H;
        if ((tr(hi) && (s < T)) && (GRAV * s * (T - s) / 2. > C->over)) { continue; }
        Num e0 = hypot_(A[i] * c + L[i] * n - oa, L[i] * c - A[i] * n - ol);
        if (e0 < C->body) {
          gap = min_(gap, -1.);
          continue;
        } /* واقف في طريقها: جسمه يسدّها */
        Num w = max_(0., e0 - arm);
        Num q = ((w < 2.7) ? sqrt(w * .225) : .78 + (w - 2.7) / 7.) + fast - s; /* يبدأ من وقوف ثم يسرع */
        if (q < gap) { gap = q; }
      }
    }
  }
  return ({
    auto _o15 = mk<ThruTry>();
    _o15->t = t;
    _o15->gap = gap;
    _o15->v = v;
    _o15;
  });
}
Num Match::chipTime(Num d) {
  Ref<Thru> C = CFG->ball->thru;
  return clamp(d / C->air, C->up, 2.4);
}
Ref<AimThrough> Match::aimThrough(Ref<Ent> p, Num ax, Num az, Num pow, Num ideal, Num mode) {
  Ref<ASTT> H = AST(this->U[p->team]->help);
  Num s = this->dir[p->team];
  Num line = this->offLine(p->team);
  Num a0 = atan2_(ax, az);
  Ref<AimThrough> best = und<Ref<AimThrough>>();
  Num bv = -99.;
  {
    auto _16 = this->act(p->team);
    for (size_t _17 = 0; _17 < _16.n(); _17++) {
      Ref<Ent> m = _16.v()[_17];
      if (((m == p) || !tr(m->i)) || (m->x * s > line + .3)) { continue; }
      Num dx = m->x - p->x;
      Num dz = m->z - p->z;
      Num d = hypot_(dx, dz);
      if ((d < 3.) || (d > 44.)) { continue; }
      if (fabs(angd(atan2_(dx, dz), a0)) > H->cone + .45) { continue; }
      Ref<PassTo> q = this->throughSpot(p, m, ax, az, ideal, mode);
      if (!tr(q)) { continue; }
      Num v = q->v + ((m->run > 0.) ? .5 : 0.) + ((m->call > 0.) ? .15 : 0.) + m->base[0] * .35 + (m->pace - .75) * .8 + (m->x - p->x) * s * .012;
      if (v > bv) {
        bv = v;
        best = ({
          auto _o18 = mk<AimThrough>();
          _o18->m = m;
          _o18->spot = q;
          _o18;
        });
      }
    }
  }
  return best;
}
/* الانطلاق أولاً: ما إن يرفع الممرر قدمه حتى يبدأ المستلم جريه، والكرة تخرج وهو في سرعته*/
void Match::thruRun(Ref<Ent> m, Num x, Num z, Num t) {
  m->run = max_(m->run, t);
  m->runTo = Arr<Num>({x, z});
  m->role = s_run;
  m->runK = s_forward;
  m->fake = 0.;
  m->call = 0.;
  m->rest = Bool(false);
}
/* الكرة خرجت: هذه بينية، وهذه نقطة لقائها. من يلاحقها يعرف أين يذهب*/
void Match::thruMark(Ref<Ent> m, Num x, Num z) {
  Ref<Ent> b = this->ball;
  b->thK = b->kick;
  b->thX = x;
  b->thZ = z;
  b->thR = m;
}
Bool Match::thru() {
  Ref<Ent> b = this->ball;
  return Bool((((this->state == s_play) && (b->thK == b->kick)) && !tr(b->owner)) && !!tr(b->thR));
}
/* أين يلتقيها المستلم؟ لا أول نقطة يصلها، بل التي يأخذها فيها وهو يجري: في اتجاه جريه، بلا انتظار، وقبل أي خصم*/
Ref<Ent> Match::meetThru(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  Ref<Thru> C = CFG->ball->thru;
  Num gx = b->thX - p->x;
  Num gz = b->thZ - p->z;
  Num g = ({
    Num _19 = hypot_(gx, gz);
    tr(_19) ? _19 : 1.;
  });
  Num s = this->dir[p->team];
  Bool far = Bool(g > 1.5);
  Num ax = (tr(far) ? gx / g : s);
  Num az = (tr(far) ? gz / g : 0.);
  Arr<Ref<Ent>> foes = this->act(1. - p->team).filter([&](Ref<Ent> o) -> Bool { return Bool(hypot_(o->x - p->x, o->z - p->z) < 24.); });
  Ref<Ent> best = und<Ref<Ent>>();
  Num bv = 1000000000.;
  Ref<Ent> E = this->path[this->path.len() - 1.];
  Num soon = ((tr(E) && ((fabs(E->x) > PL) || (fabs(E->z) > PW))) ? C->save : C->soon); /* في طريقها إلى خارج الملعب: يلحقها من أقصر طريق */
  Num safe = 9.; /* أضيق فارق حتى هذه النقطة: كرة يقطعها مدافع في أول الطريق لا تصل إلى آخره */
  for (Num i = 0.; i < this->path.len(); (void)(i += 2.)) {
    Ref<Ent> q = this->path[i];
    if ((fabs(q->x) > PL - .6) || (fabs(q->z) > PW - .4)) { break; }
    if (q->y > 1.3) { continue; }
    Num tf = 9.;
    {
      auto _20 = foes;
      for (size_t _21 = 0; _21 < _20.n(); _21++) {
        Ref<Ent> o = _20.v()[_21];
        Num t = (tr(o->i) ? this->eta(o, q->x, q->z) + .12 : max_(0., hypot_(q->x - o->x, q->z - o->z) - 1.) / 7.2 + .15);
        if (t < tf) { tf = t; }
      }
    }
    safe = min_(safe, tf - q->t);
    Num e = this->eta(p, q->x, q->z);
    if (e > q->t + .12) { continue; }
    Num dx = q->x - p->x;
    Num dz = q->z - p->z;
    Num d = ({
      Num _22 = hypot_(dx, dz);
      tr(_22) ? _22 : .01;
    });
    Num v = q->t * soon + (1. - (dx * ax + dz * az) / d) * C->turn * min_(1., d / 2.) + max_(0., q->t - e - .15) * C->idle +
            clamp(C->safe - safe, 0., 1.2) * C->risk;
    if (v < bv) {
      bv = v;
      best = q;
    }
  }
  return best;
}
/* جري المستلم إلى نقطة اللقاء دون أن يبطئ عندها: سرعته تصل به مع الكرة، ثم يكمل نحو المرمى*/
void Match::chaseThru(Ref<Ent> p, Num top) {
  Ref<Ent> b = this->ball;
  Ref<Thru> C = CFG->ball->thru;
  Ref<Ent> q = ({
    Ref<Ent> _23 = p->mp;
    tr(_23) ? _23 : b;
  });
  Num dx = q->x - p->x;
  Num dz = q->z - p->z;
  Num d = hypot_(dx, dz);
  Num t = max_(.12, ({
                      Num _24 = q->t;
                      tr(_24) ? _24 : 0.;
                    }) - this->pathAge);
  Num s = this->dir[p->team];
  p->look = Bool(false);
  Num ex = b->x - p->x;
  Num ez = b->z - p->z;
  Num e = ({
    Num _25 = hypot_(ex, ez);
    tr(_25) ? _25 : .01;
  });
  if (((e < C->grab) && (b->y < 1.)) && (b->vx * ex + b->vz * ez > 0.)) {
    this->hunt(p, q, top);
    return;
  }
  if (d < .5) {
    Num a = atan2_(s * 18., -p->z * .35);
    this->setv(p, sin_(a), cos_(a), ((e > C->reach) ? C->hold : clamp(p->sp, C->jog, top)));
    return;
  } /* وصل قبلها: يهدئ خطوته ولا يسبقها */
  this->setv(p, dx, dz, clamp(d / t, C->jog, top));
}
/* تمر بجانبه وما زالت تسبقه إلى المساحة، ولا خصم قريب: يتركها تجري أمامه ولا يوقفها*/
Bool Match::letRun(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  Ref<Thru> C = CFG->ball->thru;
  if (((!tr(this->thru()) || (b->thR != p)) || (p->sp < C->jog)) || (b->y > 1.2)) { return Bool(false); }
  Ref<Ent> q = p->mp;
  if (!tr(q) || (hypot_(q->x - p->x, q->z - p->z) < C->let)) { return Bool(false); }
  Num v = hypot_(b->vx, b->vz);
  return Bool(((v > p->sp + .4) && ((b->vx * p->vx + b->vz * p->vz) / (v * ({
                                                                         Num _26 = p->sp;
                                                                         tr(_26) ? _26 : 1.;
                                                                       })) >
                                    .72)) &&
              (this->pressure(p) > 1.4));
}
/* الدفاع: من لا يطارد الكرة يستدير ويجري بينها وبين مرماه، ولا يقف في الخط يتفرج*/
Bool Match::coverThru(Ref<Ent> p, Num top, Bool first) {
  Ref<Ent> b = this->ball;
  Ref<Thru> C = CFG->ball->thru;
  Num s = this->dir[p->team];
  Num g = -PL * s;
  Num x = b->thX;
  Num z = b->thZ;
  Num l = ({
    Num _27 = hypot_(g - x, z);
    tr(_27) ? _27 : 1.;
  });
  Num side = ({
    Num _28 = sign_(p->z - z);
    tr(_28) ? _28 : 1.;
  });
  Num k = (tr(first) ? C->goal : C->goal + 2.5);
  if ((hypot_(p->x - x, p->z - z) > C->near) || tr(this->blind(p))) { return Bool(false); }
  Num tx = x + (g - x) / l * k;
  Num tz = z - z / l * k + (tr(first) ? 0. : side * 3.5);
  if ((tx * s > p->x * s + 1.) && !tr(first)) { return Bool(false); }
  p->look = Bool(false);
  this->go(p, clamp(tx, 1.5 - PL, PL - 1.5), clamp(tz, 1.5 - PW, PW - 1.5), top, .3);
  return Bool(true);
}
void init_ThroughBallAI() {}
}  // namespace g
