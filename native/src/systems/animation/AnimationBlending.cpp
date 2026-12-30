/* مولّد من animation/AnimationBlending.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* الهيكل العظمي ومزج الحركات: الجري تحت، والأفعال فوقه، وتثبيت القدم ونظر العينين*/
/* ---------- الهيكل ----------*/
void Skeleton::ctor(Ref<LoadBody> h) {
  this->par = h->rig->parent;
  this->off = h->rig->off;
  this->names = h->rig->bones;
  this->ix = Dict<Num>::make();
  this->names.each([&](Str n, Num i) -> void { this->ix.w(n) = i; });
  this->R = gen<Arr<Num>>(NB, [&]() -> Arr<Num> { return arrN<Num>(9., 0); });
  this->P = gen<Arr<Num>>(NB, [&]() -> Arr<Num> { return arrN<Num>(3., 0); });
  this->bR = h->bind.template map<Arr<Num>>([&](Arr<Num> b) -> Arr<Num> {
    Arr<Num> q = b.slice(0., 9.);
    return Arr<Num>({q[0], q[3], q[6], q[1], q[4], q[7], q[2], q[5], q[8]});
  });
  this->bP = h->bind.template map<Arr<Num>>([&](Arr<Num> b) -> Arr<Num> { return b.slice(9.); });
  Dict<Num> I_ = this->ix; /* نقاط التلامس مع الأرض: [عظم، إزاحة، نصف قطر] */
  this->cp = Arr<Tup<Num, Arr<Num>, Num>>({});
  {
    auto _1 = Arr<Str>({s_L, s_R});
    for (size_t _2 = 0; _2 < _1.n(); _2++) {
      Str s = _1.v()[_2];
      ({
        auto _3 = this->cp;
        _3.push(({
          auto _4 = mk<TupO<Num, Arr<Num>, Num>>();
          _4->_0 = I_[cat(s_foot, s)];
          _4->_1 = Arr<Num>({0., -.088, -.05});
          _4->_2 = 0.;
          _4;
        }));
        _3.push(({
          auto _5 = mk<TupO<Num, Arr<Num>, Num>>();
          _5->_0 = I_[cat(s_toe, s)];
          _5->_1 = Arr<Num>({0., -.034, 0.});
          _5->_2 = 0.;
          _5;
        }));
        _3.push(({
          auto _6 = mk<TupO<Num, Arr<Num>, Num>>();
          _6->_0 = I_[cat(s_toe, s)];
          _6->_1 = Arr<Num>({0., -.03, .075});
          _6->_2 = 0.;
          _6;
        }));
        _3.push(({
          auto _7 = mk<TupO<Num, Arr<Num>, Num>>();
          _7->_0 = I_[cat(s_shin, s)];
          _7->_1 = Arr<Num>({0., 0., .01});
          _7->_2 = .055;
          _7;
        }));
        _3.push(({
          auto _8 = mk<TupO<Num, Arr<Num>, Num>>();
          _8->_0 = I_[cat(s_hand, s)];
          _8->_1 = Arr<Num>({0., -.09, 0.});
          _8->_2 = .03;
          _8;
        }));
        _3.push(({
          auto _9 = mk<TupO<Num, Arr<Num>, Num>>();
          _9->_0 = I_[cat(s_fore, s)];
          _9->_1 = Arr<Num>({0., 0., 0.});
          _9->_2 = .045;
          _9;
        }));
        _3.push(({
          auto _10 = mk<TupO<Num, Arr<Num>, Num>>();
          _10->_0 = I_[cat(s_clav, s)];
          _10->_1 = Arr<Num>({((s == s_L) ? .15 : -.15), 0., 0.});
          _10->_2 = .085;
          _10;
        }));
        _3.len();
      });
    }
  }
  ({
    auto _11 = this->cp;
    _11.push(({
      auto _12 = mk<TupO<Num, Arr<Num>, Num>>();
      _12->_0 = I_[s_hips];
      _12->_1 = Arr<Num>({.09, -.06, -.05});
      _12->_2 = .1;
      _12;
    }));
    _11.push(({
      auto _13 = mk<TupO<Num, Arr<Num>, Num>>();
      _13->_0 = I_[s_hips];
      _13->_1 = Arr<Num>({-.09, -.06, -.05});
      _13->_2 = .1;
      _13;
    }));
    _11.push(({
      auto _14 = mk<TupO<Num, Arr<Num>, Num>>();
      _14->_0 = I_[s_head];
      _14->_1 = Arr<Num>({0., .11, .02});
      _14->_2 = .11;
      _14;
    }));
    _11.push(({
      auto _15 = mk<TupO<Num, Arr<Num>, Num>>();
      _15->_0 = I_[s_chest];
      _15->_1 = Arr<Num>({0., .12, -.03});
      _15->_2 = .1;
      _15;
    }));
    _11.push(({
      auto _16 = mk<TupO<Num, Arr<Num>, Num>>();
      _16->_0 = I_[s_chest];
      _16->_1 = Arr<Num>({0., .12, .08});
      _16->_2 = .08;
      _16;
    }));
    _11.len();
  });
}
/* يحسب كل العظام من زوايا المفاصل؛ يعيد أدنى نقطة قبل تثبيت الارتفاع*/
Num Skeleton::solve(Arr<Num> p, Num yaw, Num scale) {
  if (isU(scale)) scale = 1.;
  Arr<Arr<Num>> R = this->R;
  Arr<Arr<Num>> P = this->P;
  Arr<Arr<Num>> off = this->off;
  Arr<Num> par = this->par;
  Dict<Num> D = DI;
  auto set = [&](Num i, Arr<Num> m) -> void {
    Num q = par[i];
    mul3(R[i], R[q], m);
    Arr<Num> o = off[i];
    Arr<Num> a = R[q];
    P[i].w(0) = P[q][0] + a[0] * o[0] + a[1] * o[1] + a[2] * o[2];
    P[i].w(1) = P[q][1] + a[3] * o[0] + a[4] * o[1] + a[5] * o[2];
    P[i].w(2) = P[q][2] + a[6] * o[0] + a[7] * o[1] + a[8] * o[2];
  };
  auto g = [&](Str k) -> Num { return p[D[k]] * RAD; };
  auto eu = [&](Num x, Num y, Num z) -> Arr<Num> { return mul3(_l, mul3(_t, RY(y), RZ(z)), RX(x)); };
  {
    Num x = p[D[s_px]] * .01;
    Num z = p[D[s_pz]] * .01;
    Num c = cos_(yaw);
    Num n = sin_(yaw);
    P[0].w(0) = x * c + z * n;
    P[0].w(1) = 0.;
    P[0].w(2) = z * c - x * n;
  } /* الحوض ينزاح بالسنتيمتر: خطوة جانبية مع الركلة */
  R[0].set(eu(g(s_hx), yaw + g(s_hy), g(s_hz)));
  Num sx = g(s_sx);
  Num sy = g(s_sy);
  Num sz = g(s_sz);
  Num nx = g(s_nx);
  Num ny = g(s_ny);
  set(1., eu(sx * .45, sy * .4, sz * .45));
  set(2., eu(sx * .55, sy * .6, sz * .55));
  set(3., eu(nx * .45, ny * .4, 0.));
  set(4., eu(nx * .55, ny * .6, -sz * .4));
  for (Num k = 0.; k < 2.; k++) {
    Str s = (tr(k) ? s_R : s_L);
    Num m = (tr(k) ? -1. : 1.);
    Num a = 5. + k * 4.;
    Num l = 13. + k * 4.;
    Num F = p[D[cat(s_aF, s)]];
    Num B = p[D[cat(s_aB, s)]];
    Num el = max_(0., max_(B, fabs(F) * .9) - 50.) * .24;
    set(a, eu(0., 0., m * el * RAD));
    Num cB = max_(-10., B - ((B > 50.) ? el * .8 : 0.));
    mul3(_t, RX(-F * RAD), RZ(m * cB * RAD));
    set(a + 1., mul3(_l, _t, RY(-m * g(cat(s_aT, s)))));
    set(a + 2., RX(-g(cat(s_e, s))));
    set(a + 3., RX(-g(cat(s_w, s))));
    mul3(_t, RX(-g(cat(s_f, s))), RZ(m * g(cat(s_b, s))));
    set(l, mul3(_l, _t, RY(m * g(cat(s_t, s)))));
    set(l + 1., RX(g(cat(s_k, s))));
    set(l + 2., RX(-g(cat(s_n, s))));
    set(l + 3., RX(-g(cat(s_o, s))));
  }
  Num lo = 9.;
  {
    auto _17 = this->cp;
    for (size_t _18 = 0; _18 < _17.n(); _18++) {
      auto _19 = _17.v()[_18];
      Num i = _19->_0;
      Arr<Num> o = _19->_1;
      Num r = _19->_2;
      Arr<Num> a = R[i];
      Num y = P[i][1] + a[3] * o[0] + a[4] * o[1] + a[5] * o[2] - r;
      if (y < lo) { lo = y; }
    }
  }
  return lo;
}
Ref<UPRT> UPR;
NDict<Arr<Str>> CLIPN;
Dict<Fun<Arr<Str>(Ref<MmWish2>, Ref<MmWish>, Bool)>> VARY;
Dict<Num> MIRR;
Arr<Str> SHOTS;
Dict<Num> DIVES;
Dict<Num> KICKS;
Dict<Num> FAST;
Dict<Num> LAND;
Dict<Num> GKLOW;
Dict<Num> GKUP;
Dict<Arr<Num>> LIFTY;
Dict<Num> PREG;
Arr<Num> PUSHCAP;
Arr<Num> KICKCAP;
Dict<Num> TRAPS;
Arr<Num> RETZ;
Num GMAX;
Arr<Num> LAYD;
Arr<Num> GRDD;
void Animator::ctor(Ref<LoadBody> h) {
  this->sk = Skeleton::make(h);
  Dict<Ref<CapAct>> mv = (this->mv = ({
                            Dict<Ref<CapAct>> _22 = h->moves;
                            tr(_22) ? _22 : und<Dict<Ref<CapAct>>>();
                          }));
  this->g = bakeGaits(48., mv, und<Arr<Arr<Str>>>());
  this->act = buildActs(mv);
  Num n = 48.;
  Arr<Num> buf = arrN<Num>(ND);
  this->g.each([&](Ref<Plant> c, Num i) -> void {
    Ref<GAITST> g = GAITS[i];
    Ref<CapAct> m = ((tr(mv) && (i < 3.)) ? mv[MVG[i][0]] : und<Ref<CapAct>>());
    this->plant(c,
                (tr(m) ? ({
                  auto _o23 = mk<GAITST>();
                  if (auto _m = g) _o23->copy(*_m);
                  _o23->len = m->len;
                  _o23->con = m->cg;
                  _o23;
                })
                       : g),
                n);
  }); /* فروق الجسم المقيسة من التسجيلات: الكبح والانطلاق والانعطاف (يساراً ويميناً) والمواجهة */
  this->bg = this->burst(mv, n);
  this->bq = 0.;
  this->lay = (tr(mv) ? ({
    auto _o24 = mk<Lay>();
    _o24->brake = mv[s_brake]->T[0];
    _o24->start = mv[s_start]->T[0];
    _o24->turnL = mv[s_turn]->T[0];
    _o24->turnR = mirrorPose(mv[s_turn]->T[0]);
    _o24->guard = mv[s_guard]->T[0];
    _o24->drib = (tr(mv[s_drib]) ? mv[s_drib]->T[0] : und<Arr<Num>>());
    _o24;
  })
                      : und<Ref<Lay>>());
  this->st = gen<Ref<MmWish>>(N + EXTRA, [&]() -> Ref<MmWish> {
    return ({
      auto _o25 = mk<MmWish>();
      _o25->t = -9.;
      _o25->ph = 0.;
      _o25->sp = 0.;
      _o25->vx = 0.;
      _o25->vz = 0.;
      _o25->ax = 0.;
      _o25->az = 0.;
      _o25->yaw = 0.;
      _o25->key = sE;
      _o25->off = arrN<Num>(ND, 0);
      _o25->y = .9;
      _o25->fy = 0.;
      _o25->look = 0.;
      _o25->src = arrN<Num>(ND, 0);
      _o25->sv = arrN<Num>(ND, 0);
      _o25->ov = arrN<Num>(ND, 0);
      _o25->ld = arrN<Num>(ND, 0);
      _o25->lq = 0.;
      _o25->fc = arrN<float>(8., 0);
      _o25->cl = arrN<Num>(6., 0);
      _o25->ex = 0.;
      _o25->exo = 0.;
      _o25->exv = 0.;
      _o25->dr = 0.;
      _o25->ask = 0.;
      _o25->w = 1.;
      _o25->yr = 0.;
      _o25->mir = 0.;
      _o25->x = 0.;
      _o25->z = 0.;
      _o25;
    });
  });
  this->a = arrN<Num>(ND, 0);
  this->b = buf;
  this->ball = und<Ref<Ent>>();
  this->own = -1.; /* Motion matching: hot = من يستعمله الآن (الأقرب إلى الكرة والكاميرا)، lock = تثبيت القدم */
  this->mm = ({
    Ref<MotionDB> _26 = h->motion;
    tr(_26) ? _26 : und<Ref<MotionDB>>();
  });
  this->lock = Bool(true);
  this->hot = arrN<uint8_t>(N + EXTRA, 0).fill(1.);
  this->q = arrN<Num>(MMF, 0);
  this->tv = Arr<Num>({0., 0.});
  this->st.each([&](Ref<MmWish> S) -> Ref<MmWish> {
    return ({
      auto _27 = S;
      _27->mf = -1.;
      _27->mm = 0.;
      _27->mt = 0.;
      _27->mc = 0.;
      _27->tf = arrN<Num>(6., 0);
      _27->tv = arrN<Num>(6., 0);
      _27->tl = arrN<Num>(6., 0);
      _27->lk = Arr<Ref<Lk>>({({
                                auto _o28 = mk<Lk>();
                                _o28->on = 0.;
                                _o28->x = 0.;
                                _o28->z = 0.;
                                _o28->ox = 0.;
                                _o28->oz = 0.;
                                _o28;
                              }),
                              ({
                                auto _o29 = mk<Lk>();
                                _o29->on = 0.;
                                _o29->x = 0.;
                                _o29->z = 0.;
                                _o29->ox = 0.;
                                _o29->oz = 0.;
                                _o29;
                              })});
      _27;
    });
  });
  auto feet = [&](Arr<Num> p, Num y) -> Arr<Num> {
    Num lo = this->sk->solve(p, 0., und<Num>());
    Dict<Num> I_ = this->sk->ix;
    Arr<Arr<Num>> P = this->sk->P;
    return Arr<Str>({s_toeL, s_toeR})
        .template map<Arr<Num>>([&](Str k) -> Arr<Num> {
          return Arr<Num>({P[I_[k]][0], P[I_[k]][1] + ({
                                          Num _30 = y;
                                          isU(_30) ? -lo : _30;
                                        }),
                           P[I_[k]][2]});
        })
        .template flat<Num>();
  };
  this->gf = this->g.template map<Arr<Arr<Num>>>(
      [&](Ref<Plant> c) -> Arr<Arr<Num>> { return c->fr.template map<Arr<Num>>([&](Arr<Num> p, Num i) -> Arr<Num> { return feet(p, c->y[i]); }); });
  this->idf = feet(this->act[s_idle]->smp(0., buf), und<Num>());
}
/* كلفة البقاء على دورة الجري المستقيمة، وأنسب طور لها*/
Num Animator::gaitCost(Ref<MmWish> S, Arr<Num> q, Num v, Num leg, Num back, Bool own) {
  auto c0 = [&](Num a, Num b, Num d) -> Num {
    Num e = (a - b) * MMW[d];
    return e * e;
  };
  Num c = leg * leg * 7. * min_(1., v) + (tr(back) ? 5. : 0.);
  Num n = this->g[0]->fr.len();
  Num x = S->vl;
  Num z = S->vf;
  for (Num k = 0.; k < 3.; k++) {
    c += c0(x * MMT[k], q[14. + k * 2.], 14. + k * 2.) + c0(z * MMT[k], q[15. + k * 2.], 15. + k * 2.) + c0(0., q[20. + k * 2.], 20. + k * 2.) +
         c0(1., q[21. + k * 2.], 21. + k * 2.);
  }
  if (v < .35) {
    Num f = 0.;
    for (Num d = 0.; d < 6.; d++) { f += c0(this->idf[d], q[d], d); }
    for (Num d = 6.; d < 12.; d++) { f += c0(0., q[d], d); }
    this->gph = S->ph;
    return c + f * .6;
  }
  Num i = 0.;
  while ((i < GMAX) && (GAITS[i + 1.]->v < v)) { i++; }
  Num u = max_(0., min_(1., (v - GAITS[i]->v) / (GAITS[i + 1.]->v - GAITS[i]->v)));
  Arr<Arr<Num>> A = this->gf[i];
  Arr<Arr<Num>> B = this->gf[i + 1.];
  Num fr = v / (this->g[i]->len * (1. - u) + this->g[i + 1.]->len * u) * n / 2.;
  Num best = 1000000000.;
  Num at = 0.;
  auto one = [&](Num j) -> void {
    Num a = fmod(j + 1., n);
    Num b = fmod(j + n - 1., n);
    Num f = 0.;
    for (Num d = 0.; (d < 6.) && (f < best); d++) {
      Num p = A[j][d] + (B[j][d] - A[j][d]) * u;
      Num w = (A[a][d] + (B[a][d] - A[a][d]) * u - A[b][d] - (B[b][d] - A[b][d]) * u) * fr + ((fmod(d, 3.) == 2.) ? v : 0.);
      f += c0(p, q[d], d) + c0(w, q[6. + d], 6. + d);
    }
    if (f < best) {
      best = f;
      at = j;
    }
  };
  if (tr(own)) {
    one(fmod(rint_((fmod((fmod(S->ph, 1.)) + 1., 1.)) * n), n));
  } else {
    for (Num j = 0.; j < n; (void)(j += 2.)) { one(j); }
  }
  this->gph = (tr(own) ? S->ph : floor(S->ph) + at / n);
  return c + best;
}
/* يختار بين دورة الجري واللقطات المسجلة، ويتقدم في اللقطة الحالية بسرعة تناسب سرعة اللاعب*/
void Animator::match(Num i, Ref<MmWish2> s, Ref<MmWish> S, Num dt, Num sp, Num leg, Num back, Bool own, Num jump) {
  Ref<MotionDB> M = this->mm;
  Arr<Num> q = this->q;
  if (tr(jump) || tr(S->cold)) {
    S->mf = -1.;
    S->mt = (fmod(i, 7.)) * .02;
    return;
  }
  mmWish(S, s, this->ball, q);
  Num fast = max_(sp, S->want);
  Bool on = Bool(S->mf >= 0.);
  Num must = 0.;
  if (tr(on)) {
    M->vel(S->mf, S->mm, this->tv);
    Num v = hypot_(this->tv[0], this->tv[1]);
    S->mf += dt * M->fps * (((v > .6) && (sp > .3)) ? max_(.75, min_(1.45, sp / v)) : 1.);
    if ((S->mf >= M->end[floor(S->mf)] - 1.) || (S->mf >= S->me)) {
      S->mf = min_(S->mf, S->me);
      must = 1.;
    }
  }
  if (fast > (tr(on) ? 5.7 : 5.)) {
    if (tr(on)) {
      this->toeq(S, q);
      this->gaitCost(S, q, sp, 0., 0., own);
      S->mf = -1.;
      S->ph = this->gph;
      S->mc++;
    }
    S->mt = .05;
    return;
  }
  if (((S->mt -= dt) > 0.) && !tr(must)) { return; }
  S->mt = .11 + (fmod(i, 5.)) * .01;
  this->toeq(S, q);
  Num g = this->gaitCost(S, q, sp, leg, back, own) * ((((tr(own) && !tr(back)) && (sp > 1.5)) && (hypot_(S->ax, S->az) < 4.)) ? .3 : 1.);
  Num gp = this->gph; /* حامل الكرة في جري منتظم: دورة الجري، لأن خطوتها مربوطة بلمسة الكرة */
  for (Num d = 0.; d < MMF; d++) { q.w(d) *= MMW[d]; }
  Num cj = (tr(on) ? rint_(S->mf) + (tr(S->mm) ? M->n : 0.) : -99.);
  Num cur = (tr(must) ? 1000000000. : (tr(on) ? M->dist(cj, q) : g));
  Num j = M->pick(q, cj, min_(cur * .72 - .25, (tr(on) ? g * .8 : 1000000000.)));
  this->scan = ({
                 Num _31 = this->scan;
                 tr(_31) ? _31 : 0.;
               }) +
               1.;
  if (j >= 0.) {
    S->mm = ((j >= M->n) ? 1. : 0.);
    S->mf = fmod(j, M->n);
    S->me = M->end[S->mf] - 1.;
    S->mc++;
  } else if (tr(on) && ((g < cur * 1.1) || tr(must))) {
    S->mf = -1.;
    S->ph = gp;
    S->mc++;
  }
}
void Animator::toeq(Ref<MmWish> S, Arr<Num> q) {
  for (Num d = 0.; d < 6.; d++) {
    q.w(d) = S->tf[d];
    q.w(6. + d) = S->tv[d];
  }
}
/* مكان المشطين وسرعتهما في إطار اللاعب، ثم تثبيت القدم التي تحمل الوزن*/
void Animator::feet(Ref<MmWish> S, Ref<MmWish2> s, Num y, Num scale, Num dt, Num jump, Num cL, Num cR) {
  Ref<Skeleton> K = this->sk;
  Dict<Num> I_ = K->ix;
  Arr<Num> t = Arr<Num>({I_[s_toeL], I_[s_toeR]});
  if (tr(this->lock)) {
    for (Num k = 0.; k < 2.; k++) {
      Arr<Num> P = K->P[t[k]];
      Ref<Lk> L = S->lk[k];
      Num x = s->x + P[0] * scale;
      Num z = s->z + P[2] * scale;
      if (tr(jump)) {
        L->on = 0.;
        L->ox = (L->oz = 0.);
        continue;
      }
      if (tr(k) ? tr(cR) : tr(cL)) {
        if (!tr(L->on)) {
          L->on = 1.;
          L->x = x + L->ox;
          L->z = z + L->oz;
        }
        Num a = L->x - x;
        Num b = L->z - z;
        Num m = hypot_(a, b);
        Num X = .3;
        if (m > X) {
          a *= X / m;
          b *= X / m;
          L->x = x + a;
          L->z = z + b;
        }
        L->ox = a;
        L->oz = b;
      } else {
        L->on = 0.;
        Num e = exp_(-13. * dt);
        L->ox *= e;
        L->oz *= e;
        if (fabs(L->ox) + fabs(L->oz) < .0005) { L->ox = (L->oz = 0.); }
      }
      if (fabs(L->ox) + fabs(L->oz) > .003) { legIK(K, k, L->ox / scale, 0., L->oz / scale); }
    }
  }
  Num c = cos_(S->yaw);
  Num n = sin_(S->yaw);
  for (Num k = 0.; k < 2.; k++) {
    Arr<Num> P = K->P[t[k]];
    Num o = k * 3.;
    Num wx = s->x + P[0] * scale;
    Num wz = s->z + P[2] * scale;
    Num wy = P[1] + y;
    S->tf.w(o) = P[0] * c - P[2] * n;
    S->tf.w(o + 1.) = wy;
    S->tf.w(o + 2.) = P[0] * n + P[2] * c;
    if (!tr(jump) && (dt > 0.)) {
      Num a = (wx - S->tl[o]) / dt;
      Num b = (wz - S->tl[o + 2.]) / dt;
      S->tv.w(o) += (a * c - b * n - S->tv[o]) * .6;
      S->tv.w(o + 1.) += ((wy - S->tl[o + 1.]) / dt - S->tv[o + 1.]) * .6;
      S->tv.w(o + 2.) += (a * n + b * c - S->tv[o + 2.]) * .6;
    } else {
      S->tv.fill(0.);
    }
    S->tl.w(o) = wx;
    S->tl.w(o + 1.) = wy;
    S->tl.w(o + 2.) = wz;
  }
}
/* يثبّت القدم على العشب طوال الارتكاز: يحل الفخذ والركبة ليتحرك المشط للخلف بسرعة الجري نفسها*/
/* الاندفاع: الركض الأقصى المسجّل بانحنائه، بأطوال خطوات الجري نفسها حتى يمتزج بها دون انزلاق*/
Arr<Ref<Plant>> Animator::burst(Dict<Ref<CapAct>> mv, Num n) {
  Arr<Ref<Plant>> B = ((tr(mv) && tr(mv[s_burst])) ? bakeGaits(n, mv, GAITS.template map<Arr<Str>>([&]() -> Arr<Str> { return Arr<Str>({s_burst}); }))
                                                   : und<Arr<Ref<Plant>>>());
  if (tr(B)) {
    for (Num i = 2.; i < GAITS.len(); i++) { this->plant(B[i], GAITS[i], n); }
  }
  return ({
    Arr<Ref<Plant>> _32 = B;
    tr(_32) ? _32 : und<Arr<Ref<Plant>>>();
  });
}
void Animator::plant(Ref<Plant> c, Ref<GAITST> g, Num n) {
  Ref<Skeleton> K = this->sk;
  Dict<Num> I_ = K->ix;
  Num C = g->con;
  Num fade = .13;
  auto cl = [&](Num v, Num a, Num b) -> Num { return max_(a, min_(b, v)); };
  auto air = [&](Num t) -> Num { return g->air * max_(0., cos_(12.566 * (t - .43))); }; /* ارتفاع الحوض: متوسط ناعم */
  Arr<Num> Y = c->fr.template map<Num>([&](Arr<Num> p, Num i) -> Num { return air(i / n) - K->solve(p, 0., und<Num>()); });
  for (Num k = 0.; k < 3.; k++) {
    Y = Y.template map<Num>([&](Num _, Num i) -> Num {
      return (Y[fmod(i + n - 2., n)] + 2. * Y[fmod(i + n - 1., n)] + 3. * Y[i] + 2. * Y[fmod(i + 1., n)] + Y[fmod(i + 2., n)]) / 9.;
    });
  }
  Num y0 = minA(Y);
  Num ym = Y.reduce1([&](Num a, Num b) -> Num { return a + b; }) / n;
  Y = Y.template map<Num>([&](Num v) -> Num { return ym + (v - ym) * .7 - .006; }); /* لا يرتفع الحوض أكثر مما تصل إليه الساق الممدودة */
  Num LL = [&]() -> Num {
    Arr<Num> z = arrN<Num>(ND).fill(0.);
    K->solve(z, 0., und<Num>());
    return hypotA(Arr<Num>({0., 1., 2.}).template map<Num>([&](Num k) -> Num { return K->P[I_[s_thighL]][k] - K->P[I_[s_footL]][k]; }));
  }() * .992;
  Num TO = hypot_(K->off[I_[s_toeL]][1], K->off[I_[s_toeL]][2]);
  Num TA_ = atan2_(K->off[I_[s_toeL]][2], -K->off[I_[s_toeL]][1]);
  auto sm = [&](Arr<Num> a) -> Arr<Num> {
    return a.template map<Num>([&](Num _, Num i) -> Num { return (a[fmod(i + n - 1., n)] + 2. * a[i] + a[fmod(i + 1., n)]) / 4.; });
  };
  Num m0 = rint_(C * n);
  Num zmid = 0.;
  {
    zmid = g->mid;
    Arr<Num> cap = arrN<Num>(n).fill(9.);
    for (Num u = 0.; u <= m0; u++) {
      Arr<Num> p = c->fr[u];
      Num pitch = (p[0.] - p[21.] + p[27.] - p[29.]) * RAD;
      K->solve(p, 0., und<Num>());
      Arr<Num> h = K->P[I_[s_thighL]];
      Num a = TA_ - pitch;
      Num az = zmid + g->len * (m0 / 2. - u) / n - sin_(a) * TO;
      Num ay = .036 + cos_(a) * TO;
      Num v = ay + sqrt(max_(.01, LL * LL - (({
                                    Num _q = az - h[2];
                                    _q* _q;
                                  })))) -
              h[1];
      cap.w(u) = min_(cap[u], v);
      Num w = fmod(u + n / 2., n);
      cap.w(w) = min_(cap[w], v);
    }
    for (Num k = 0.; k < 10.; k++) {
      Y = sm(Y.template map<Num>([&](Num v, Num i) -> Num { return min_(v, cap[i]); }));
    }
    Num over = maxA(Y.template map<Num>([&](Num v, Num i) -> Num { return v - cap[i]; }));
    if (over > 0.) {
      Y = Y.template map<Num>([&](Num v) -> Num { return v - over * .8; });
    }
  }
  Arr<Arr<Num>> src = c->fr.template map<Arr<Num>>([&](Arr<Num> p) -> Arr<Num> { return p.slice(); });
  Arr<Tup<Num, Num, Num, Num, Num, Arr<Arr<Num>>>> D = Arr<Tup<Num, Num, Num, Num, Num, Arr<Arr<Num>>>>({});
  {
    auto _33 = Arr<Tup<Str, Num>>({({
                                     auto _35 = mk<TupO<Str, Num>>();
                                     _35->_0 = s_L;
                                     _35->_1 = 0.;
                                     _35;
                                   }),
                                   ({
                                     auto _36 = mk<TupO<Str, Num>>();
                                     _36->_0 = s_R;
                                     _36->_1 = .5;
                                     _36;
                                   })});
    for (size_t _34 = 0; _34 < _33.n(); _34++) {
      auto _37 = _33.v()[_34];
      Str s = _37->_0;
      Num o = _37->_1;
      Num F = DI[cat(s_f, s)];
      Num Q = DI[cat(s_k, s)];
      Num A = DI[cat(s_n, s)];
      Num toe = I_[cat(s_toe, s)];
      Arr<Arr<Num>> d = Arr<Arr<Num>>({});
      Num m = rint_(C * n);
      Num mid = rint_(C * n * .5);
      Num zc = zmid;
      for (Num i = 0.; i <= m + RETR; i++) {
        Num u = ((i <= m) ? i : m - i); /* قبل اللمس بلقطتين تبدأ القدم بالرجوع، فتهبط بسرعة قريبة من سرعة الأرض */
        Num j = fmod((fmod(u - rint_(o * n), n)) + n, n);
        Arr<Num> p = src[j].slice();
        Num pitch = p[0.] - p[F] + p[Q] - p[A];
        Num step = g->len / n;
        Num ty = und<Num>();
        Num tz = zc + step * (mid - u);
        if (u < 0.) {
          Arr<Num> q = d[((u == -1.) ? 0. : d.len() - 1.)];
          Num z0 = zc + step * mid;
          p.w(F) += q[0];
          p.w(Q) = max_(2., p[Q] + q[1]);
          p.w(A) += q[2];
          K->solve(p, 0., und<Num>());
          ty = max_(.036 - .006 * u - Y[j], K->P[toe][1]);
          tz = max_(z0 + step * RETZ[-u], min_(z0 - step * 1.05 * u, K->P[toe][2]));
        } else {
          K->solve(p, 0., und<Num>());
          ty = .036 + max_(0., ((u < m * .3) ? min_(.045, K->P[toe][1] + Y[j] - .036) * (1. - u / m / .3) : 0.)) - Y[j];
        }
        Num f0 = src[j][F];
        Num k0 = src[j][Q];
        Num a0 = src[j][A];
        auto ev = [&]() -> Arr<Num> {
          p.w(A) = p[0.] - p[F] + p[Q] - pitch;
          K->solve(p, 0., und<Num>());
          return Arr<Num>({K->P[toe][1] - ty, K->P[toe][2] - tz});
        };
        for (Num it = 0.; it < 14.; it++) {
          Arr<Num> e = ev();
          if (hypotA(e) < .0004) { break; }
          p.w(F) += .5;
          Arr<Num> a = ev();
          p.w(F) -= .5;
          p.w(Q) += .5;
          Arr<Num> b = ev();
          p.w(Q) -= .5;
          Num a1 = (a[0] - e[0]) * 2.;
          Num a2 = (a[1] - e[1]) * 2.;
          Num b1 = (b[0] - e[0]) * 2.;
          Num b2 = (b[1] - e[1]) * 2.;
          Num l = 2e-7;
          Num A1 = a1 * a1 + b1 * b1 + l;
          Num A2 = a1 * a2 + b1 * b2;
          Num A3 = a2 * a2 + b2 * b2 + l;
          Num q = A1 * A3 - A2 * A2;
          Num x = (-e[0] * A3 + e[1] * A2) / q;
          Num y = (-e[1] * A1 + e[0] * A2) / q;
          p.w(F) += cl(a1 * x + a2 * y, -10., 10.);
          p.w(Q) = cl(p[Q] + cl(b1 * x + b2 * y, -10., 10.), 4., 95.);
        }
        ev();
        d.push(Arr<Num>({p[F] - f0, p[Q] - k0, p[A] - a0}));
      }
      D.push(({
        auto _38 = mk<TupO<Num, Num, Num, Num, Num, Arr<Arr<Num>>>>();
        _38->_0 = F;
        _38->_1 = Q;
        _38->_2 = A;
        _38->_3 = o;
        _38->_4 = m;
        _38->_5 = d;
        _38;
      }));
    }
  }
  Num W = rint_(fade * n);
  auto S = [&](Num x) -> Num { return x * x * (3. - 2. * x); };
  {
    auto _39 = D;
    for (size_t _40 = 0; _40 < _39.n(); _40++) {
      auto _41 = _39.v()[_40];
      Num F = _41->_0;
      Num Q = _41->_1;
      Num A = _41->_2;
      Num o = _41->_3;
      Num m = _41->_4;
      Arr<Arr<Num>> d = _41->_5;
      for (Num j = 0.; j < n; j++) {
        Num u = fmod(j + rint_(o * n), n);
        Arr<Num> q = Arr<Num>({0., 0., 0.});
        if (u <= m) {
          q = d[u];
        } else if (n - u <= RETR) {
          q = d[m + n - u];
        } else if (u - m < W) {
          Num w = S(1. - (u - m) / W);
          q = d[m].template map<Num>([&](Num v) -> Num { return v * w; });
        } else if (n - u - RETR < W) {
          Num w = S(1. - (n - u - RETR) / W);
          q = d[m + RETR].template map<Num>([&](Num v) -> Num { return v * w; });
        }
        c->fr[j].w(F) = src[j][F] + q[0];
        c->fr[j].w(Q) = max_(2., src[j][Q] + q[1]);
        c->fr[j].w(A) = src[j][A] + q[2];
      }
    }
  }
  c->len = g->len;
  c->con = g->con;
  c->y = Y;
}
Num Animator::gait(Num sp, Num ph, Arr<Num> o) {
  Arr<Ref<Plant>> G = this->g;
  Num i = 0.;
  while ((i < GMAX) && (GAITS[i + 1.]->v < sp)) { i++; }
  Num u = max_(0., min_(1., (sp - GAITS[i]->v) / (GAITS[i + 1.]->v - GAITS[i]->v)));
  Num n = 48.;
  Num f = (fmod((fmod(ph, 1.)) + 1., 1.)) * n;
  Num a = floor(f);
  Num w = f - a;
  Ref<Plant> A = G[i];
  Ref<Plant> B = G[i + 1.];
  Num a1 = fmod(a + 1., n);
  for (Num d = 0.; d < ND; d++) { o.w(d) = (A->fr[a][d] * (1. - w) + A->fr[a1][d] * w) * (1. - u) + (B->fr[a][d] * (1. - w) + B->fr[a1][d] * w) * u; }
  Num air = A->air * (1. - u) + B->air * u;
  Arr<Ref<Plant>> X = this->bg;
  Num bq = ((tr(X) && (i > 0.)) ? this->bq : 0.);
  if (bq > .01) {
    Ref<Plant> P = X[max_(2., i)];
    Ref<Plant> Q = X[i + 1.];
    Num q = bq * ((i == 1.) ? u : 1.);
    Num v = ((i == 1.) ? 1. : u);
    for (Num d = 0.; d < ND; d++) {
      o.w(d) += ((P->fr[a][d] * (1. - w) + P->fr[a1][d] * w) * (1. - v) + (Q->fr[a][d] * (1. - w) + Q->fr[a1][d] * w) * v - o[d]) * q;
    }
  }
  o.w(5.) = air * max_(0., cos_(12.566 * (ph - .43)));
  this->gy = (A->y[a] * (1. - w) + A->y[a1] * w) * (1. - u) + (B->y[a] * (1. - w) + B->y[a1] * w) * u;
  if (bq > .01) {
    Ref<Plant> P = X[max_(2., i)];
    Ref<Plant> Q = X[i + 1.];
    Num q = bq * ((i == 1.) ? u : 1.);
    Num v = ((i == 1.) ? 1. : u);
    this->gy += ((P->y[a] * (1. - w) + P->y[a1] * w) * (1. - v) + (Q->y[a] * (1. - w) + Q->y[a1] * w) * v - this->gy) * q;
  }
  return A->len * (1. - u) + B->len * u;
}
/* لمسة المراوغة: القدم الأقرب إلى الكرة تصل إلى ظهرها لحظة الدفع، ولا تدخل فيها*/
void Animator::push(Ref<MmWish> S, Ref<MmWish2> s, Arr<Num> o, Num yaw, Num scale) {
  Ref<Ent> b = this->ball;
  Ref<Skeleton> K = this->sk;
  Num sn = sin_(yaw);
  Num cs = cos_(yaw);
  Num rx = (b->x - s->x) / scale;
  Num rz = (b->z - s->z) / scale;
  Num fz = rx * sn + rz * cs;
  Num fx = rx * cs - rz * sn;
  if ((((b->y > .3) || (fz < .1)) || (fz > 1.15)) || (fabs(fx) > .5)) { return; }
  Num gap = .11 / scale + .05;
  Num X = rx - sn * gap;
  Num Z = rz - cs * gap;
  auto past = [&](Num k) -> Num {
    Arr<Num> P = K->P[k];
    Num a = P[0] - X;
    Num c = P[2] - Z;
    Num f = a * sn + c * cs;
    return ((((P[1] + S->y < .3) && (f < .3)) && (fabs(a * cs - c * sn) < .16)) ? f : 0.);
  };
  Bool L = (tr(s->tf) ? Bool(s->tf < 0.) : Bool(fx > 0.));
  Num e = (!isU(s->ph) ? s->ph / 6.2832 : S->ph) - (tr(L) ? .92 : .42);
  Num q = 0.;
  e -= rint_(e);
  Ref<Roll> R = s->roll;
  if (tr(R)) { /* لمسة لمسة: القدم تمتد قبيل اللمسة القادمة وبعد لمستها بلحظة، لا في كل خطوة */
    Num a = R->n - R->t;
    Num c = R->t;
    if (c < .09) {
      L = Bool(R->f < 0.);
      q = 1. - c / .09;
    } else if (a < .12) {
      q = ((a > -.05) ? 1. - max_(0., a) / .12 : 0.);
    }
    q *= q * (3. - 2. * q);
  } else if ((e > -.13) && (e < .11)) {
    q = ((e < 0.) ? 1. + e / .13 : 1. - e / .11);
    q *= q * (3. - 2. * q);
  }
  Num pl = past(K->ix[s_toeL]);
  Num pr = past(K->ix[s_toeR]);
  if ((q < .3) && (max_(pl, pr) > .005)) {
    L = Bool(pl > pr);
    q = 0.;
  }
  q = max_(q, min_(1., (tr(L) ? pl : pr) / .04));
  if (S->rc > .3) { q = 0.; } /* لا تدخل القدم في الكرة. وتصل وتعود بنعومة، كل قدم وحدها */
  Num w = 1. - exp_(-55. / 60. * min_(2., ({
                                            Num _42 = S->dt;
                                            tr(_42) ? _42 : 1. / 60.;
                                          }) * 60.));
  S->pL = ({
            Num _43 = S->pL;
            tr(_43) ? _43 : 0.;
          }) +
          ((tr(L) ? q : 0.) - ({
             Num _44 = S->pL;
             tr(_44) ? _44 : 0.;
           })) *
              w;
  S->pR = ({
            Num _45 = S->pR;
            tr(_45) ? _45 : 0.;
          }) +
          ((tr(L) ? 0. : q) - ({
             Num _46 = S->pR;
             tr(_46) ? _46 : 0.;
           })) *
              w;
  {
    auto _47 = Arr<Str>({s_L, s_R});
    for (size_t _48 = 0; _48 < _47.n(); _48++) {
      Str h = _47.v()[_48];
      Num ph = ((h == s_L) ? S->pL : S->pR);
      if (ph > .02) { this->reach(S, o, yaw, h, X, .075 - S->y, Z, ph, PUSHCAP); }
    }
  }
}
/* تصل القدم h إلى النقطة (X, Y, Z) حول اللاعب بمقدار q، وضمن مدى طبيعي للمفاصل*/
void Animator::reach(Ref<MmWish> S, Arr<Num> o, Num yaw, Str h, Num X, Num Y, Num Z, Num q, Arr<Num> cap) {
  Ref<Skeleton> K = this->sk;
  Arr<Num> D = Arr<Num>({DI[cat(s_f, h)], DI[cat(s_k, h)], DI[cat(s_b, h)]});
  Num toe = K->ix[cat(s_toe, h)];
  Arr<Num> p0 = D.template map<Num>([&](Num d) -> Num { return o[d]; });
  Num pt = o[0.] - o[D[0]] + o[D[1]];
  Num A = DI[cat(s_n, h)];
  Num a0 = o[A];
  auto err = [&]() -> Arr<Num> {
    K->solve(o, yaw, und<Num>());
    Arr<Num> P = K->P[toe];
    return Arr<Num>({P[0] - X, P[1] - Y, P[2] - Z});
  };
  for (Num it = 0.; it < ((cap == KICKCAP) ? 9. : 5.); it++) {
    Arr<Num> r = err();
    if (hypotA(r) < .012) { break; }
    Arr<Arr<Num>> J = D.template map<Arr<Num>>([&](Num d) -> Arr<Num> {
      o.w(d) += 1.;
      Arr<Num> t = err();
      o.w(d) -= 1.;
      return t.template map<Num>([&](Num v, Num i) -> Num { return v - r[i]; });
    });
    Arr<Arr<Num>> M = J.template map<Arr<Num>>([&](Arr<Num> a, Num i) -> Arr<Num> {
      return ({
        Arr<Num> _49({});
        _49.pushA(J.template map<Num>([&](Arr<Num> c, Num j) -> Num { return a[0] * c[0] + a[1] * c[1] + a[2] * c[2] + ((i == j) ? .00002 : 0.); }));
        _49.push(-(a[0] * r[0] + a[1] * r[1] + a[2] * r[2]));
        _49;
      });
    });
    for (Num i = 0.; i < 3.; i++) {
      for (Num j = 0.; j < 3.; j++) {
        if (j != i) {
          Num f = M[j][i] / M[i][i];
          for (Num k = i; k < 4.; k++) { M[j].w(k) -= f * M[i][k]; }
        }
      }
    }
    D.each([&](Num d, Num i) -> void { o.w(d) = max_(p0[i] - cap[i], min_(p0[i] + cap[i], o[d] + max_(-20., min_(20., M[i][3] / M[i][i])))); });
  }
  D.each([&](Num d, Num i) -> void { o.w(d) = p0[i] + (o[d] - p0[i]) * q; });
  o.w(D[1]) = max_(2., o[D[1]]);
  o.w(A) = a0 + (o[0.] - o[D[0]] + o[D[1]] - pt) * .8;
  K->solve(o, yaw, und<Num>());
}
/* يدا الحارس تلاقيان الكرة: يبدأ قبل وصولها، وتصل اليد لحظة التصدي. كرة أمامه باليدين معاً، وبعيدة باليد الأقرب. وحين يمسكها تبقى يداه عليها*/
void Animator::gloves(Ref<MmWish> S, Ref<MmWish2> s, Arr<Num> o, Num yaw, Num scale, Num dt, Str name) {
  Ref<Ent> b = this->ball;
  Bool held = Bool(((tr(b) && tr(b->owner)) && (b->owner->id == s->id)) && (s->an == 7.));
  Num q = 0.;
  Bool two = Bool(true);
  Num X = 0.;
  Num Y = 0.;
  Num Z = 0.;
  if (!tr(b)) { return; }
  Num u = ((tr(held) && (s->mv > 3.)) ? s->at / HIT[s->mv + 3.] : 0.);
  Num dx = b->x - s->x;
  Num dz = b->z - s->z;
  if (tr(held)) {
    q = ((s->mv == 6.) ? 1. - max_(0., min_(1., (u - .5) / .12)) : 1.);
    two = Bool((s->mv == 6.) || (u < .2));
    X = dx;
    Y = b->y;
    Z = dz;
  } else if ((!tr(b->owner) && (s->an != 16.)) && (((s->an == 3.) || !tr(name)) || tr(PREG[name]))) {
    Num vx = b->vx - s->vx;
    Num vz = b->vz - s->vz;
    Num v2 = vx * vx + vz * vz;
    Num ap = -(dx * vx + dz * vz);
    Num sn = sin_(yaw);
    Num cs = cos_(yaw);
    Num vf = vx * sn + vz * cs;
    Num t = ((vf < -4.) ? max_(0., (dx * sn + dz * cs - .34) / (-vf)) : -1.); /* تلاقيها اليدان أمام الجسم بشبر */
    if ((((t >= 0.) && (t < .3)) && (v2 > 40.)) && (ap > 0.)) {
      X = dx + vx * t;
      Z = dz + vz * t;
      Y = max_(.12, b->y + b->vy * t - 4.9 * t * t);
      Num l = fabs(X * cs - Z * sn);
      if ((l < 1.7) && (Y < 2.75)) {
        q = 1. - t / .3;
        q = q * q * (3. - 2. * q);
        two = Bool((l < .8) || (((s->an == 3.) && (l < 1.1)) && !(s->mv > 2.)));
        S->gx = X;
        S->gy2 = Y;
        S->gz = Z;
        S->g2 = two;
        S->gh = .09;
        S->gm = 1.;
      }
    } else if (tr(S->gm) && ((S->gh -= dt) > 0.)) {
      X = S->gx;
      Y = S->gy2;
      Z = S->gz;
      two = S->g2;
      q = S->gh / .09;
    } else {
      S->gm = 0.;
    }
  }
  S->gq = ({
            Num _50 = S->gq;
            tr(_50) ? _50 : 0.;
          }) +
          (q - ({
             Num _51 = S->gq;
             tr(_51) ? _51 : 0.;
           })) *
              (1. - exp_(-dt * ((q > ({
                                   Num _52 = S->gq;
                                   tr(_52) ? _52 : 0.;
                                 }))
                                    ? (tr(held) ? 12. : 60.)
                                    : 14.)));
  if (S->gq < .02) {
    S->gc = 0.;
    return;
  }
  if (tr(q)) {
    S->gX = X;
    S->gY = Y;
    S->gZ = Z;
    S->gT = two;
  }
  Num cs = cos_(yaw);
  Num sn = sin_(yaw);
  Ref<Skeleton> K = this->sk;
  Num l = (S->gX * cs - S->gZ * sn) / scale;
  Num f = max_(.12, (S->gX * sn + S->gZ * cs) / scale);
  Num y = S->gY / scale - S->y;
  Str one = ((l > 0.) ? s_L : s_R);
  {
    auto _53 = (tr(S->gT) ? Arr<Str>({s_L, s_R}) : Arr<Str>({one}));
    for (size_t _54 = 0; _54 < _53.n(); _54++) {
      Str h = _53.v()[_54];
      Num g = ((h == s_L) ? 1. : -1.);
      Num a = l + (tr(S->gT) ? g * .115 : 0.);
      Num F = f - .05;
      this->armTo(o, yaw, h, a * cs + F * sn, y - ((S->gY > 1.5) ? .07 : ((S->gY < .5) ? -.05 : .02)), -a * sn + F * cs, S->gq);
    }
  }
}
/* رمية التماس: الكفّان على جانبي الكرة طوال الرفع والرمي*/
void Animator::grip(Ref<MmWish2> s, Arr<Num> o, Num yaw, Num py, Num scale) {
  Ref<Ent> b = this->ball;
  Num cs = cos_(yaw);
  Num sn = sin_(yaw);
  Num dx = (b->x - s->x) / scale;
  Num dz = (b->z - s->z) / scale;
  Num y = b->y / scale - py;
  if (hypot_(dx, dz) > .8) { return; }
  {
    auto _55 = Arr<Str>({s_L, s_R});
    for (size_t _56 = 0; _56 < _55.n(); _56++) {
      Str h = _55.v()[_56];
      Num g = ((h == s_L) ? .115 : -.115);
      this->armTo(o, yaw, h, dx + g * cs - .03 * sn, y - .03, dz - g * sn - .03 * cs, 1.);
    }
  }
}
/* تصل اليد h إلى النقطة (X, Y, Z) حول الحوض بمقدار q*/
void Animator::armTo(Arr<Num> o, Num yaw, Str h, Num X, Num Y, Num Z, Num q) {
  Ref<Skeleton> K = this->sk;
  Arr<Num> D = Arr<Num>({DI[cat(s_aF, h)], DI[cat(s_aB, h)], DI[cat(s_e, h)]});
  Arr<Num> lo = Arr<Num>({-45., -25., 3.});
  Arr<Num> hi = Arr<Num>({185., 135., 140.});
  Num w = K->ix[cat(s_hand, h)];
  Arr<Num> p0 = D.template map<Num>([&](Num d) -> Num { return o[d]; });
  auto err = [&]() -> Arr<Num> {
    K->solve(o, yaw, und<Num>());
    Arr<Num> P = K->P[w];
    return Arr<Num>({P[0] - X, P[1] - Y, P[2] - Z});
  };
  Num best = 9.;
  Arr<Num> bp = p0;
  for (Num it = 0.; it < 7.; it++) {
    Arr<Num> r = err();
    Num e = hypotA(r);
    if (e < best) {
      best = e;
      bp = D.template map<Num>([&](Num d) -> Num { return o[d]; });
    }
    if (e < .02) { break; }
    Arr<Arr<Num>> J = D.template map<Arr<Num>>([&](Num d) -> Arr<Num> {
      o.w(d) += 1.;
      Arr<Num> t = err();
      o.w(d) -= 1.;
      return t.template map<Num>([&](Num v, Num i) -> Num { return v - r[i]; });
    });
    Arr<Arr<Num>> M = J.template map<Arr<Num>>([&](Arr<Num> a, Num i) -> Arr<Num> {
      return ({
        Arr<Num> _57({});
        _57.pushA(J.template map<Num>([&](Arr<Num> c, Num j) -> Num { return a[0] * c[0] + a[1] * c[1] + a[2] * c[2] + ((i == j) ? .000006 : 0.); }));
        _57.push(-(a[0] * r[0] + a[1] * r[1] + a[2] * r[2]));
        _57;
      });
    });
    for (Num i = 0.; i < 3.; i++) {
      for (Num j = 0.; j < 3.; j++) {
        if (j != i) {
          Num f = M[j][i] / M[i][i];
          for (Num k = i; k < 4.; k++) { M[j].w(k) -= f * M[i][k]; }
        }
      }
    }
    D.each([&](Num d, Num i) -> void { o.w(d) = max_(lo[i], min_(hi[i], o[d] + max_(-40., min_(40., M[i][3] / M[i][i])))); });
  }
  Arr<Num> r = err();
  if (hypotA(r) < best) {
    bp = D.template map<Num>([&](Num d) -> Num { return o[d]; });
  }
  D.each([&](Num d, Num i) -> void { o.w(d) = p0[i] + (bp[i] - p0[i]) * q; });
  K->solve(o, yaw, und<Num>());
}
/* الركلة والاستلام: القدم تلاقي الكرة نفسها. في الركلة لحظة خروجها، وفي الاستلام عند نقطة اللقاء المتوقعة قبل وصولها*/
void Animator::meet(Ref<MmWish> S, Ref<MmWish2> s, Arr<Num> o, Num yaw, Num scale, Num dt, Str name, Bool own) {
  Ref<Ent> b = this->ball;
  Ref<Skeleton> K = this->sk;
  S->rh = sE;
  if (!tr(b)) { return; }
  auto k = [&](Num r) -> Num { return 1. - exp_(-dt * r); };
  Num dx = b->x - s->x;
  Num dz = b->z - s->z;
  Num d = hypot_(dx, dz);
  if (((s->an == 1.) && tr(name)) && !isU(s->i)) {
    if ((S->kn != name) || (s->at < ({ Num _58 = S->kl; tr(_58) ? _58 : 0.; }) - .02)) {
      S->ks = s->at - .02;
    }
    S->kn = name;
    S->kl = s->at;
    Num e = s->at - HIT[(Num)i32(s->mv)];
    if ((e < -.001) || tr(own)) { S->kr = max_(0., e); }
    e = (tr(own) ? min_(0., e) : e - ({
                                   Num _59 = S->kr;
                                   tr(_59) ? _59 : 0.;
                                 }));
    if ((e < -.001) || tr(own)) {
      if ((d < 1.5) && (b->y < ((s->mv == 6.) ? 1.45 : 1.2))) {
        S->kx = dx;
        S->ky = b->y;
        S->kz = dz;
        S->kt = 1.;
      } else if (e < -.001) {
        S->kt = 0.;
      }
    }
    if ((tr(S->kt) && (e > -.14)) && (e < .12)) { /* تتجه إلى الكرة بعد أن تبلغ أقصى رجوعها، ولا تبدأ فجأة */
      Num q = ((e < -.02) ? 1. + (e + .02) / .085 : ((e < .045) ? 1. : 1. - (e - .045) / .075));
      q = s01(q) * s01((s->at - ({
                          Num _60 = S->ks;
                          tr(_60) ? _60 : 0.;
                        })) /
                       .05);
      Str h = ((s->side < 0.) ? s_L : s_R);
      Num g = (((s->mv == 3.) || (s->mv == 13.)) ? -.13 : .16);
      S->rh = ((q > .2) ? h : sE);
      S->rc = 0.;
      this->reach(S, o, yaw, h, S->kx / scale - sin_(yaw) * g, max_(.05, S->ky - .03) - S->y, S->kz / scale - cos_(yaw) * g, q, KICKCAP);
    }
    return;
  }
  S->kt = 0.;
  S->kn = sE; /* الاستلام: أين ستكون الكرة عند أقرب نقطة مني خلال ربع ثانية؟ */
  Num q = 0.;
  Num X = dx;
  Num Z = dz;
  if ((((((!tr(b->owner) && !(s->cd > 0.)) && !tr(s->dive)) && !(s->stun > 0.)) && (b->y < .85)) && (!tr(name) || tr(TRAPS[name]))) && (d < 5.)) {
    Num vx = b->vx - s->vx;
    Num vz = b->vz - s->vz;
    Num v2 = vx * vx + vz * vz;
    Num ap = -(dx * vx + dz * vz);
    if ((ap > 0.) && (v2 > .5)) {
      Num t0 = ap / v2;
      Num m = hypot_(dx + vx * t0, dz + vz * t0);
      Num t = max_(0., t0 - sqrt(max_(0., .3 - m * m) / v2));
      if ((t < .26) && (m < .95)) {
        X = dx + vx * t;
        Z = dz + vz * t;
        q = 1. - t / .26;
      }
    }
    if (((v2 < 16.) && (d < .95)) && (dx * sin_(yaw) + dz * cos_(yaw) > -.2)) {
      Num u = min_(1., (.95 - d) / .22);
      if (u > q) {
        q = u;
        X = dx;
        Z = dz;
      }
    }
  } else if (((tr(own) && (S->rc > .05)) && (S->rt < .16)) && (d < 1.2)) {
    q = 1.;
  }
  S->rt = (tr(own) ? ({
                       Num _61 = S->rt;
                       tr(_61) ? _61 : 0.;
                     }) + dt
                   : 0.);
  S->rc = ({
            Num _62 = S->rc;
            tr(_62) ? _62 : 0.;
          }) +
          (q - ({
             Num _63 = S->rc;
             tr(_63) ? _63 : 0.;
           })) *
              k(((q > ({
                    Num _64 = S->rc;
                    tr(_64) ? _64 : 0.;
                  }))
                     ? 26.
                     : 9.));
  if (S->rc < .02) {
    S->rf = 0.;
    return;
  }
  if (tr(q)) {
    S->rx = X;
    S->rz = Z;
    S->ry = b->y;
  }
  if (!tr(S->rf)) {
    Num l = cos_(yaw) * X - sin_(yaw) * Z;
    S->rf = ((fabs(l) > .12) ? ((l > 0.) ? -1. : 1.) : ({
      Num _65 = s->foot;
      tr(_65) ? _65 : 1.;
    }));
  }
  Str h = ((S->rf < 0.) ? s_L : s_R);
  Num l = ({
    Num _66 = hypot_(S->rx, S->rz);
    tr(_66) ? _66 : 1.;
  });
  Num g = .15;
  S->rh = ((S->rc > .25) ? h : sE);
  this->reach(S, o, yaw, h, S->rx / scale - S->rx / l * g, max_(.06, min_(.6, S->ry - .03)) - S->y, S->rz / scale - S->rz / l * g, S->rc, KICKCAP);
}
/* يعيد {y ارتفاع الحوض} ويملأ sk*/
Num Animator::pose(Num i, Ref<MmWish2> s, Num time, Num scale) {
  Ref<MmWish> S = this->st[i];
  Num dt = max_(0., time - S->t);
  Num dx = s->x - S->x;
  Num dz = s->z - S->z;
  Arr<Num> o = this->a;
  Num jump = (((dt <= 0.) || (dt > .2)) ? 1. : (dx * dx + dz * dz > 6.));
  if (dt > 0.) { S->dt = dt; }
  auto k = [&](Num r) -> Num { return (tr(jump) ? 1. : 1. - exp_(-dt * r)); };
  if ((dt == 0.) && (time == S->t)) {
  } else { /* نفس اللحظة */
    Num vx = (tr(jump) ? sin_(s->rot) * s->sp : dx / dt);
    Num vz = (tr(jump) ? cos_(s->rot) * s->sp : dz / dt);
    Num ox = S->vx;
    Num oz = S->vz;
    S->vx += (vx - S->vx) * k(12.);
    S->vz += (vz - S->vz) * k(12.);
    if (!tr(jump)) {
      S->ax += ((S->vx - ox) / dt - S->ax) * k(7.);
      S->az += ((S->vz - oz) / dt - S->az) * k(7.);
    } else {
      S->ax = (S->az = 0.);
    }
    Num dy = s->rot - S->yaw;
    dy = atan2_(sin_(dy), cos_(dy));
    if (tr(jump)) {
      S->yaw = s->rot;
      S->yr = 0.;
    } else { /* دوران الجسم نابض مخمّد: يبدأ وينتهي بنعومة */
      Num w = ((s->an == 1.) ? 27. : 17.);
      Num x0 = -dy;
      Num j = S->yr + x0 * w;
      Num e = exp_(-w * dt);
      Num y1 = e * (x0 + j * dt);
      S->yr = e * (S->yr - j * w * dt);
      S->yaw += y1 - x0;
    }
  }
  Num c = cos_(S->yaw);
  Num n = sin_(S->yaw);
  Num vf = S->vx * n + S->vz * c;
  Num vl = S->vx * c - S->vz * n;
  Num af = S->ax * n + S->az * c;
  Num al = S->ax * c - S->az * n;
  Num sp = hypot_(vf, vl);
  Num back = (S->back = (tr(jump) ? (vf < -.3) : (tr(S->back) ? ((vf < -.12 * fabs(vl) - .05) ? (sp > .2) : 0.) : (vf < -.62 * fabs(vl) - .3))));
  S->bk = (tr(jump) ? back
                    : ({
                        Num _67 = S->bk;
                        tr(_67) ? _67 : 0.;
                      }) + (back - ({
                              Num _68 = S->bk;
                              tr(_68) ? _68 : 0.;
                            })) *
                               k(7.));
  S->vf = vf;
  S->vl = vl; /* الأرجل تتجه مع الحركة والجذع يبقى باتجاه النظر */
  Num leg = ((sp > .35) ? atan2_((tr(back) ? -vl : vl), fabs(vf)) : 0.);
  leg = max_(-1.15, min_(1.15, leg)) * min_(1., sp / 1.2);
  Num use = (tr(this->mm) ? this->hot[i] : 0.);
  if (!tr(use)) {
    if (S->mf >= 0.) {
      S->mf = -1.;
      S->mc++;
    }
    S->cold = 1.;
  }
  Num leg0 = leg;
  if ((tr(use) && (S->mf >= 0.)) && !tr(s->an)) {
    this->mm->vel(S->mf, S->mm, this->tv);
    Num v = hypot_(this->tv[0], this->tv[1]);
    Num a = (((v > .5) && (sp > .5)) ? atan2_(vl, vf) - atan2_(this->tv[0], this->tv[1]) : 0.);
    a = atan2_(sin_(a), cos_(a));
    leg = max_(-.7, min_(.7, ((fabs(a) > 1.6) ? 0. : a)));
  } /* وهو يركل: الورك يدور مع الركلة نحو الهدف، لا مع جهة الجري، وإلا ضربت الساق بجانب الكرة */
  Bool kf = Bool(((s->an == 1.) || (s->an == 4.)) || (s->an == 7.));
  if (tr(kf)) { leg = 0.; }
  S->fy += (leg - S->fy) * k((tr(kf) ? 20. : ((fabs(leg - S->fy) > 1.) ? 5. : 9.)));
  Num an = s->an;
  Num mv = (Num)i32(s->mv);
  Num at = s->at;
  Arr<Str> cn = CLIPN[an];
  Str name = (tr(cn) ? ({
    Str _69 = cn[mv];
    tr(_69) ? _69 : cn[0];
  })
                     : sE);
  Num extra = 0.;
  if (name == s_shot) { name = SHOTS[fmod(i * 5. + ((Num)((i > 10.))), 8.)]; }
  if ((name == s_poke) && tr(fmod(i, 2.))) { name = s_pokeb; }
  name = vary(name, i, s, S, Bool(this->own == i));
  if ((an == 6.) && (at > 89.)) { name = ((at < 97.9) ? s_throwup : s_throwgo); }
  if (((an == 5.) && !tr(mv)) && (sp > 1.5)) { name = cat(s_party, 1. + (fmod(i, 2.))); }
  if ((an == 7.) && (mv == 0.)) {
    if (name == s_hold) { S->gc2 = 0.; }
  } else if (an != 7.) {
    S->gc2 = 0.;
  }
  if ((an == 3.) && tr(name)) {
    S->dv = name;
  } /* كرة قادمة إلى الحارس وهو واقف: حركة المسك المسجلة تبدأ قبل وصولها، فتصل يداه معها: من الأرض، أو أسفل صدره، أو أمام وجهه، أو بقفزة */
  if (((s->i == 0.) && tr(use)) && !tr(jump)) {
    Ref<Ent> b = this->ball;
    Num hit = 0.;
    if (((!tr(name) && tr(b)) && !tr(b->owner)) && (sp < 1.5)) {
      Num sn = sin_(S->yaw);
      Num cs = cos_(S->yaw);
      Num dx = b->x - s->x;
      Num dz = b->z - s->z;
      Num v = b->vx * sn + b->vz * cs;
      Num t = ((v < -5.) ? (dx * sn + dz * cs - .45) / (-v) : 9.);
      if ((t > -.05) && (t < .43)) {
        Num Y = max_(.1, b->y + b->vy * t - 4.9 * t * t);
        Num l = (dx + b->vx * t) * cs - (dz + b->vz * t) * sn;
        if ((fabs(l) < .62) && (Y < 2.75)) {
          hit = 1.;
          if (!(S->pw > 0.)) { S->pn = ((Y < .5) ? s_prelo : ((Y < 1.1) ? s_prelow : ((Y < 1.8) ? s_premid : s_prehi))); }
          S->pw = .1;
          S->pt = .45 - max_(0., t);
        }
      }
    }
    if (!tr(hit) && (({
                       Num _70 = S->pw;
                       tr(_70) ? _70 : 0.;
                     }) > 0.)) {
      S->pw -= dt;
      S->pt = min_(.45, S->pt + dt);
    }
    if (!tr(name) && (({
                        Num _71 = S->pw;
                        tr(_71) ? _71 : 0.;
                      }) > 0.)) {
      name = S->pn;
      at = S->pt;
      S->gc2 = 1.;
    } else if (tr(name)) {
      S->pw = 0.;
    }
  }
  if ((!tr(name) && tr(LAND[S->key])) && !tr(jump)) { S->ph = floor(S->ph) + (tr(S->mir) ? 0. : .5) + .02; }
  if (tr(use) && tr(name)) {
    S->mf = -1.;
    S->mt = 0.;
  } /* من يقف ويلتف يحرّك قدميه؛ وحامل الكرة تتطابق خطوته مع لمسة الكرة */
  Bool own = Bool((this->own == i) && (s->an != 7.));
  if ((tr(use) && !tr(name)) && (dt > 0.)) { this->match(i, s, S, dt, sp, leg0, back, own, jump); }
  Bool rec = Bool((tr(use) && !tr(name)) && (S->mf >= 0.));
  Num bu = (S->bu = (((tr(jump) || tr(back)) || tr(name)) ? 0.
                                                          : ({
                                                              Num _72 = S->bu;
                                                              tr(_72) ? _72 : 0.;
                                                            }) + (max_(0., min_(1., (af - 1.4) / 3.)) - ({
                                                                    Num _73 = S->bu;
                                                                    tr(_73) ? _73 : 0.;
                                                                  })) *
                                                                     k(7.)));
  Num stepIn = min_(1.1, fabs(S->yr) * .3) * max_(0., min_(1., 1.6 - sp * 1.25));
  Num gs = max_(sp, stepIn);
  Num len = ((void)(this->bq = (tr(rec) ? 0. : bu)), this->gait(max_(gs, .9), S->ph, o)) * scale;
  if (!tr(jump)) { S->ph += (tr(back) ? -1. : 1.) * gs * dt / len / max_(.55, min_(1., (gs - .25) / .9)); }
  if ((tr(own) && !isU(s->ph)) && !tr(back)) {
    Num e = s->ph / 6.2832 - S->ph;
    e -= rint_(e);
    S->ph += e * (tr(jump) ? 1. : k(6.));
  }
  Num jk = ((tr(s->look) && (sp < 5.)) ? 1. : 0.);
  S->jk = ({
            Num _74 = S->jk;
            tr(_74) ? _74 : 0.;
          }) +
          (jk - ({
             Num _75 = S->jk;
             tr(_75) ? _75 : 0.;
           })) *
              k(6.);
  Ref<CapAct2> idle = this->act[((i == 0.) ? s_gk : ((i == 11.) ? s_gkb : s_idle))];
  Num w0 = 1. - max_(0., min_(1., (gs - .25) / .9));
  Num w = (S->w = (tr(jump) ? w0 : S->w + (w0 - S->w) * k(((w0 > S->w) ? 7. : 12.))));
  if (w > .002) {
    idle->smp(time * .9 + i * 1.7, this->b);
    Num q = w * w * (3. - 2. * w);
    Ref<Ent> bl = this->ball;
    Num rd = (((((((tr(this->act[s_ready]) && tr(bl)) && (i != 0.)) && (i != 11.)) && (i < 22.)) && !tr(name)) &&
               (hypot_(bl->x - s->x, bl->z - s->z) < 20.))
                  ? 1.
                  : 0.);
    S->rd = (tr(jump) ? rd
                      : ({
                          Num _76 = S->rd;
                          tr(_76) ? _76 : 0.;
                        }) + (rd - ({
                                Num _77 = S->rd;
                                tr(_77) ? _77 : 0.;
                              })) *
                                 k(2.2));
    for (Num d = 0.; d < ND; d++) { o.w(d) += (this->b[d] - o[d]) * q; }
    if (S->rd > .01) {
      this->act[s_ready]->smp(time + i * 1.3, this->b);
      Num r = q * S->rd * (.45 + .4 * (fmod(i * 7., 5.)) / 4.);
      for (Num d = 0.; d < ND; d++) { o.w(d) += (this->b[d] - o[d]) * r; }
    }
    if ((tr(this->lay) && tr(this->act[s_def])) && (S->jk > .01)) {
      this->act[s_def]->smp(time + i * .9, this->b);
      Num r = q * S->jk;
      for (Num d = 0.; d < ND; d++) { o.w(d) += (this->b[d] - o[d]) * r; }
    }
  }
  if (tr(rec)) { this->mm->pose(S->mf, S->mm, o); } /* الميل مع التسارع والانعطاف */
  auto cl = [&](Num v, Num m) -> Num { return max_(-m, min_(m, v)); };
  auto u01 = [&](Num v) -> Num { return max_(0., min_(1., v)); };
  Num mg = (tr(rec) ? 0. : 1. - w);
  Ref<Lay> Y = this->lay;
  o.w(2.) -= (tr(rec) ? cl(al * .7, 6.) : cl(al * 2.1, 15.) * mg);
  if (tr(Y)) {
    auto add = [&](Arr<Num> l, Num q) -> void {
      if (q > .004) {
        {
          auto _78 = LAYD;
          for (size_t _79 = 0; _79 < _78.n(); _79++) {
            Num d = _78.v()[_79];
            o.w(d) += l[d] * q;
          }
        }
      }
    };
    Num fw = mg * (1. - S->bk);
    Num st = u01((af - 1.) / 6.) * fw * (tr(this->bg) ? 1. - bu * u01((sp - 3.6) / 1.3) : 1.);
    Num bk = u01((-af - 1.5) / 6.) * fw;
    Num tn = u01((fabs(al) - 1.) / 6.) * fw;
    Num h = Y->start[0.] * st + Y->brake[0.] * bk;
    add(Y->start, st);
    add(Y->brake, bk);
    add(((al > 0.) ? Y->turnL : Y->turnR), tn * .8);
    o.w(0.) += h;
    o.w(21.) += h;
    o.w(22.) += h;
  } else {
    o.w(0.) += cl(af * 1.5, 11.) * mg * (1. - .5 * S->bk);
    o.w(21.) += cl(af * 1.5, 11.) * mg;
    o.w(22.) += cl(af * 1.5, 11.) * mg;
    o.w(8.) += cl(al * .7, 5.) * mg;
  }
  o.w(0.) -= 7. * mg * S->bk; /* الكبح: الجسم للخلف والركبتان أعمق. المدافع المواجه: وقفة منخفضة وذراعان مفتوحتان */
  Num br = max_(0., min_(1., (-af - 5.) / 9.)) * mg;
  Num j = S->jk * (1. - br) * ((tr(Y) && tr(this->act[s_def])) ? mg : 1.) * (tr(rec) ? .2 : 1.);
  o.w(27.) += 14. * br + 13. * j;
  o.w(28.) += 14. * br + 13. * j;
  o.w(21.) += 9. * br + 11. * j;
  o.w(22.) += 9. * br + 11. * j;
  o.w(0.) += 6. * j;
  o.w(6.) += 5. * j;
  o.w(13.) += 16. * j + 14. * br;
  o.w(14.) += 16. * j + 14. * br;
  if (tr(Y) && (j > .01)) {
    {
      auto _80 = GRDD;
      for (size_t _81 = 0; _81 < _80.n(); _81++) {
        Num d = _80.v()[_81];
        o.w(d) += Y->guard[d] * .5 * j;
      }
    }
  } /* المراوغة: ينحني قليلاً فوق الكرة، ذراعاه للتوازن، واليمنى تدفعها عند كل خطوة */
  S->dr += (((tr(own) && !tr(name)) ? 1. : 0.) - S->dr) * k(7.);
  if (S->dr > .01) {
    Num q = S->dr * (tr(rec) ? .6 : mg);
    Num u = fmod((fmod(S->ph - .3, 1.)) + 1., 1.);
    Num t = (tr(Y) ? 0. : ((u < .24) ? sin_(u / .24 * M_PI) : 0.));
    if (tr(Y) && tr(Y->drib)) {
      {
        auto _82 = LAYD;
        for (size_t _83 = 0; _83 < _82.n(); _83++) {
          Num d = _82.v()[_83];
          o.w(d) += Y->drib[d] * q * .8;
        }
      }
    } else {
      o.w(6.) += 6. * q;
      o.w(0.) += 3. * q;
      o.w(9.) += 9. * q;
      o.w(13.) += 13. * q;
      o.w(14.) += 13. * q;
    }
    o.w(22.) += 9. * t * q;
    o.w(28.) -= 10. * t * q;
    o.w(30.) -= 14. * t * q;
    o.w(26.) -= 8. * t * q;
    if (!tr(Y)) { o.w(27.) += 5. * q; }
  } /* جري سريع بالكرة: الجذع يرتفع والرأس يصعد ثم ينزل إلى الكرة، والذراعان أوسع وأقوى، والقدم التي تدفع تلتف إلى الداخل */
  S->sd = ({
            Num _84 = S->sd;
            tr(_84) ? _84 : 0.;
          }) +
          ((((tr(own) && !tr(name)) && !tr(back)) ? u01((sp - 5.4) / 1.6) : 0.) - ({
             Num _85 = S->sd;
             tr(_85) ? _85 : 0.;
           })) *
              k(6.);
  if (S->sd > .01) {
    Num q = S->sd;
    Num c = sin_(S->ph * 6.2832);
    Num g = sin_(time * 2.3 + i);
    o.w(0.) += 3. * q;
    o.w(6.) -= 7. * q;
    o.w(9.) += ((g > 0.) ? -10. : 4.) * min_(1., fabs(g) * 3.) * q;
    o.w(7.) += 5. * c * q;
    o.w(13.) += 9. * q;
    o.w(14.) += 9. * q;
    o.w(11.) += 9. * c * q;
    o.w(12.) -= 9. * c * q;
    Num F = (isU(s->tf) ? 0. : ((s->tf < 0.) ? -1. : 1.));
    Num t = (tr(F) ? max_(0., sin_((S->ph - ((F < 0.) ? .8 : .3)) * 6.2832)) : 0.);
    if (tr(t)) {
      Str h = ((F < 0.) ? s_L : s_R);
      o.w(DI[cat(s_t, h)]) -= 16. * t * q;
      o.w(DI[cat(s_n, h)]) -= 8. * t * q;
    }
  } /* كتف بكتف: الجذع يميل نحو الخصم والذراع القريبة مرفوعة تزاحمه */
  S->ln = ({
            Num _86 = S->ln;
            tr(_86) ? _86 : 0.;
          }) +
          ((tr(name) ? 0. : ({
             Num _87 = s->lean;
             tr(_87) ? _87 : 0.;
           })) -
           ({
             Num _88 = S->ln;
             tr(_88) ? _88 : 0.;
           })) *
              k(9.);
  if (fabs(S->ln) > .02) {
    Num q = fabs(S->ln);
    Str h = ((S->ln > 0.) ? s_L : s_R);
    Num g = ((S->ln > 0.) ? 1. : -1.);
    Num wb = sin_(time * 11. + i) * 2.5;
    Str x = ((S->ln > 0.) ? s_R : s_L);
    o.w(2.) += g * (10. + wb) * q;
    o.w(8.) += g * (10. + wb) * q;
    o.w(6.) += 3. * q;
    o.w(DI[cat(s_b, x)]) += 13. * q;
    o.w(DI[cat(s_k, x)]) += 6. * q;
    o.w(DI[cat(s_k, h)]) += 8. * q;
    o.w(DI[cat(s_f, h)]) += 5. * q;
    {
      auto _89 = (tr(fmod(i, 2.)) ? Arr<Tup<Str, Num>>({({
                                                          auto _91 = mk<TupO<Str, Num>>();
                                                          _91->_0 = cat(s_aB, h);
                                                          _91->_1 = 66.;
                                                          _91;
                                                        }),
                                                        ({
                                                          auto _92 = mk<TupO<Str, Num>>();
                                                          _92->_0 = cat(s_aF, h);
                                                          _92->_1 = 34.;
                                                          _92;
                                                        }),
                                                        ({
                                                          auto _93 = mk<TupO<Str, Num>>();
                                                          _93->_0 = cat(s_e, h);
                                                          _93->_1 = 16.;
                                                          _93;
                                                        })})
                                  : Arr<Tup<Str, Num>>({({
                                                          auto _94 = mk<TupO<Str, Num>>();
                                                          _94->_0 = cat(s_aB, h);
                                                          _94->_1 = 48.;
                                                          _94;
                                                        }),
                                                        ({
                                                          auto _95 = mk<TupO<Str, Num>>();
                                                          _95->_0 = cat(s_aF, h);
                                                          _95->_1 = 14.;
                                                          _95;
                                                        }),
                                                        ({
                                                          auto _96 = mk<TupO<Str, Num>>();
                                                          _96->_0 = cat(s_e, h);
                                                          _96->_1 = 72.;
                                                          _96;
                                                        })}));
      for (size_t _90 = 0; _90 < _89.n(); _90++) {
        auto _97 = _89.v()[_90];
        Str d = _97->_0;
        Num v = _97->_1;
        o.w(DI[d]) += (v - o[DI[d]]) * q * .8;
      }
    }
  } /* نصفهم بالساعد ونصفهم يدفع بيده */ /* يحمي الكرة بظهره: وقفة أوسع وأخفض، وذراعه تتحسس الخصم خلفه */
  S->pul = ({
             Num _98 = S->pul;
             tr(_98) ? _98 : 0.;
           }) +
           (((tr(name) || tr(own)) ? 0. : ({
              Num _99 = s->gd;
              tr(_99) ? _99 : 0.;
            })) -
            ({
              Num _100 = S->pul;
              tr(_100) ? _100 : 0.;
            })) *
               k(13.);
  if (fabs(S->pul) > .02) { /* يشد قميص من أمامه: ذراعه ممدودة وجذعه إلى الخلف */
    Num q = fabs(S->pul);
    Str h = ((S->pul > 0.) ? s_L : s_R);
    o.w(0.) -= 5. * q;
    o.w(6.) -= 6. * q;
    o.w(7.) += ((h == s_L) ? -16. : 16.) * q;
    {
      auto _101 = Arr<Tup<Str, Num>>({({
                                        auto _103 = mk<TupO<Str, Num>>();
                                        _103->_0 = cat(s_aF, h);
                                        _103->_1 = 78.;
                                        _103;
                                      }),
                                      ({
                                        auto _104 = mk<TupO<Str, Num>>();
                                        _104->_0 = cat(s_aB, h);
                                        _104->_1 = 12.;
                                        _104;
                                      }),
                                      ({
                                        auto _105 = mk<TupO<Str, Num>>();
                                        _105->_0 = cat(s_aT, h);
                                        _105->_1 = 0.;
                                        _105;
                                      }),
                                      ({
                                        auto _106 = mk<TupO<Str, Num>>();
                                        _106->_0 = cat(s_e, h);
                                        _106->_1 = 14.;
                                        _106;
                                      })});
      for (size_t _102 = 0; _102 < _101.n(); _102++) {
        auto _107 = _101.v()[_102];
        Str d = _107->_0;
        Num v = _107->_1;
        o.w(DI[d]) += (v - o[DI[d]]) * q;
      }
    }
  }
  S->shd = ({
             Num _108 = S->shd;
             tr(_108) ? _108 : 0.;
           }) +
           (((tr(name) || !tr(own)) ? 0. : ({
              Num _109 = s->gd;
              tr(_109) ? _109 : 0.;
            })) -
            ({
              Num _110 = S->shd;
              tr(_110) ? _110 : 0.;
            })) *
               k(8.);
  if (fabs(S->shd) > .02) {
    Num q = fabs(S->shd);
    Str h = ((S->shd > 0.) ? s_L : s_R);
    Str f = ((h == s_L) ? s_R : s_L);
    Num g = ((S->shd > 0.) ? 1. : -1.);
    Num lo = 1. - u01((sp - 1.5) / 2.5);
    Num ps = sin_(time * 7. + i) * 2.5 * lo;
    o.w(0.) += 9. * q * lo;
    o.w(6.) += 10. * q * lo;
    o.w(2.) += g * (7. * lo + ps) * q;
    o.w(8.) += g * (4. + ps) * q;
    o.w(7.) += g * 16. * q;
    o.w(10.) += g * 20. * q * lo;
    {
      auto _111 = Arr<Str>({s_L, s_R});
      for (size_t _112 = 0; _112 < _111.n(); _112++) {
        Str e = _111.v()[_112];
        o.w(DI[cat(s_k, e)]) += (10. + 18. * lo) * q;
        o.w(DI[cat(s_f, e)]) += (7. + 13. * lo) * q;
        o.w(DI[cat(s_b, e)]) += (4. + 10. * lo) * q;
      }
    }
    {
      auto _113 = Arr<Tup<Str, Num>>({({
                                        auto _115 = mk<TupO<Str, Num>>();
                                        _115->_0 = cat(s_aB, h);
                                        _115->_1 = 80.;
                                        _115;
                                      }),
                                      ({
                                        auto _116 = mk<TupO<Str, Num>>();
                                        _116->_0 = cat(s_aF, h);
                                        _116->_1 = -46.;
                                        _116;
                                      }),
                                      ({
                                        auto _117 = mk<TupO<Str, Num>>();
                                        _117->_0 = cat(s_e, h);
                                        _117->_1 = 22.;
                                        _117;
                                      }),
                                      ({
                                        auto _118 = mk<TupO<Str, Num>>();
                                        _118->_0 = cat(s_aB, f);
                                        _118->_1 = 46.;
                                        _118;
                                      }),
                                      ({
                                        auto _119 = mk<TupO<Str, Num>>();
                                        _119->_0 = cat(s_aF, f);
                                        _119->_1 = 12.;
                                        _119;
                                      }),
                                      ({
                                        auto _120 = mk<TupO<Str, Num>>();
                                        _120->_0 = cat(s_e, f);
                                        _120->_1 = 60.;
                                        _120;
                                      })});
      for (size_t _114 = 0; _114 < _113.n(); _114++) {
        auto _121 = _113.v()[_114];
        Str d = _121->_0;
        Num v = _121->_1;
        o.w(DI[d]) += (v - o[DI[d]]) * q;
      }
    }
  } /* الحارس قبل التسديدة: يتجمع على قدميه ويفتح ذراعيه */
  if (s->i == 0.) {
    Num inc = 0.;
    {
      Ref<Ent> b = this->ball;
      if ((tr(b) && !tr(b->owner)) && !tr(name)) {
        Num sn = sin_(S->yaw);
        Num cs = cos_(S->yaw);
        Num v = b->vx * sn + b->vz * cs;
        Num d = (b->x - s->x) * sn + (b->z - s->z) * cs;
        if (((v < -9.) && (d > 0.)) && (d < -v * .9)) { inc = 1.; }
      }
    }
    S->gs = ({
              Num _122 = S->gs;
              tr(_122) ? _122 : 0.;
            }) +
            (((((s->call > 0.) && !tr(name)) || tr(inc)) ? 1. : 0.) - ({
               Num _123 = S->gs;
               tr(_123) ? _123 : 0.;
             })) *
                k(16.);
    if (S->gs > .01) {
      Num q = S->gs;
      o.w(0.) += 9. * q;
      {
        auto _124 = Arr<Str>({s_L, s_R});
        for (size_t _125 = 0; _125 < _124.n(); _125++) {
          Str e = _124.v()[_125];
          o.w(DI[cat(s_k, e)]) += 36. * q;
          o.w(DI[cat(s_f, e)]) += 25. * q;
          o.w(DI[cat(s_n, e)]) += 8. * q;
          o.w(DI[cat(s_b, e)]) += 6. * q;
          {
            auto _126 = Arr<Tup<Str, Num>>({({
                                              auto _128 = mk<TupO<Str, Num>>();
                                              _128->_0 = cat(s_aB, e);
                                              _128->_1 = 46.;
                                              _128;
                                            }),
                                            ({
                                              auto _129 = mk<TupO<Str, Num>>();
                                              _129->_0 = cat(s_aF, e);
                                              _129->_1 = 26.;
                                              _129;
                                            }),
                                            ({
                                              auto _130 = mk<TupO<Str, Num>>();
                                              _130->_0 = cat(s_e, e);
                                              _130->_1 = 42.;
                                              _130;
                                            })});
            for (size_t _127 = 0; _127 < _126.n(); _127++) {
              auto _131 = _126.v()[_127];
              Str d = _131->_0;
              Num v = _131->_1;
              o.w(DI[d]) += (v - o[DI[d]]) * q;
            }
          }
        }
      }
    }
  } /* العرج: وقفة قصيرة على الساق المصابة والجذع يميل عنها، وفي الوقوف ينحني ويده على فخذه */
  S->lm = ({
            Num _132 = S->lm;
            tr(_132) ? _132 : 0.;
          }) +
          (((tr(s->hurt) && !tr(name)) ? ((s->hurt > 1.) ? 1. : .45) : 0.) - ({
             Num _133 = S->lm;
             tr(_133) ? _133 : 0.;
           })) *
              k(4.);
  if (S->lm > .01) {
    Num L = fmod(i, 2.);
    Str h = (tr(L) ? s_L : s_R);
    Num g = (tr(L) ? 1. : -1.);
    Num q = S->lm;
    Num mv = u01(sp / 1.2);
    Num c = .5 + .5 * cos_((S->ph - (tr(L) ? .16 : .66)) * 6.2832);
    Num z = q * mv;
    Num r = q * (1. - mv) * ((s->hurt > 1.) ? 1. : 0.);
    o.w(8.) += g * 9. * c * z;
    o.w(DI[cat(s_k, h)]) += 7. * z * c;
    o.w(DI[cat(s_f, h)]) *= 1. - .22 * z;
    o.w(0.) += 5. * z;
    o.w(6.) += 4. * z;
    o.w(DI[cat(s_aB, h)]) += 10. * z;
    if (r > .01) {
      o.w(6.) += 24. * r;
      o.w(0.) += 14. * r;
      o.w(21.) += 14. * r;
      o.w(22.) += 14. * r;
      o.w(9.) += 12. * r;
      o.w(DI[cat(s_k, h)]) += 12. * r;
      o.w(DI[cat(s_f, h)]) += 8. * r;
      {
        auto _134 = Arr<Tup<Str, Num>>({({
                                          auto _136 = mk<TupO<Str, Num>>();
                                          _136->_0 = cat(s_aF, h);
                                          _136->_1 = 46.;
                                          _136;
                                        }),
                                        ({
                                          auto _137 = mk<TupO<Str, Num>>();
                                          _137->_0 = cat(s_aB, h);
                                          _137->_1 = 6.;
                                          _137;
                                        }),
                                        ({
                                          auto _138 = mk<TupO<Str, Num>>();
                                          _138->_0 = cat(s_e, h);
                                          _138->_1 = 22.;
                                          _138;
                                        }),
                                        ({
                                          auto _139 = mk<TupO<Str, Num>>();
                                          _139->_0 = cat(s_aF, (tr(L) ? s_R : s_L));
                                          _139->_1 = 40.;
                                          _139;
                                        }),
                                        ({
                                          auto _140 = mk<TupO<Str, Num>>();
                                          _140->_0 = cat(s_e, (tr(L) ? s_R : s_L));
                                          _140->_1 = 26.;
                                          _140;
                                        })});
        for (size_t _135 = 0; _135 < _134.n(); _135++) {
          auto _141 = _134.v()[_135];
          Str d = _141->_0;
          Num v = _141->_1;
          o.w(DI[d]) += (v - o[DI[d]]) * r;
        }
      }
    }
  } /* يرفع ذراعه طالباً الكرة */
  S->ask += (((((s->call > 0.) && (s->i != 0.)) && !tr(name)) ? 1. : 0.) - S->ask) * k(8.);
  if (S->ask > .01) {
    Num q = S->ask;
    Str R = (tr(fmod(i, 2.)) ? s_R : s_L);
    Num wv = sin_(time * 9. + i) * 9.;
    {
      auto _142 = Arr<Tup<Str, Num>>({({
                                        auto _144 = mk<TupO<Str, Num>>();
                                        _144->_0 = cat(s_aF, R);
                                        _144->_1 = 122. + wv;
                                        _144;
                                      }),
                                      ({
                                        auto _145 = mk<TupO<Str, Num>>();
                                        _145->_0 = cat(s_aB, R);
                                        _145->_1 = 26.;
                                        _145;
                                      }),
                                      ({
                                        auto _146 = mk<TupO<Str, Num>>();
                                        _146->_0 = cat(s_e, R);
                                        _146->_1 = 16.;
                                        _146;
                                      }),
                                      ({
                                        auto _147 = mk<TupO<Str, Num>>();
                                        _147->_0 = cat(s_aT, R);
                                        _147->_1 = 0.;
                                        _147;
                                      })});
      for (size_t _143 = 0; _143 < _142.n(); _143++) {
        auto _148 = _142.v()[_143];
        Str d = _148->_0;
        Num v = _148->_1;
        o.w(DI[d]) += (v - o[DI[d]]) * q;
      }
    }
  }
  Num mir = 0.;
  Num ty = 0.;
  if (tr(name)) {
    Ref<CapAct2> A = this->act[name];
    Num tt =
        ((name == s_throwin)
             ? time
             : ((name == s_throwup) ? at - 90.
                                    : ((name == s_throwgo) ? at - 98.
                                                           : (((tr(A->cap) && (an == 5.)) && !tr(A->loop)) ? at * (.88 + (fmod(i * 7., 5.)) * .05)
                                                                                                           : (tr(A->loop) ? at + i * .13 : at)))));
    A->smp(tt, this->b);
    Arr<Num> q = this->b;
    mir = (tr(MIRR[name]) ? (s->side < 0.)
                          : (tr(DIVES[name]) ? (s->side > 0.) : (tr(KICKS[name]) ? (s->side < 0.) : ((name == s_slide) ? (fmod(i, 3.) == 1.) : 0.))));
    if (tr(mir)) { q = mirrorPose(q); }
    if (((an == 7.) && (mv == 3.)) && (at < .45)) {
      q.w(5.) *= 1. + (({
                         Num _149 = S->jmp;
                         tr(_149) ? _149 : 1.;
                       }) -
                       1.) *
                          (1. - at / .45);
    } else if (tr(LIFTY[name])) { /* أمسكها طائراً: يكمل من الارتفاع نفسه */
      Arr<Num> L = LIFTY[name];
      Num y = ({
        Num _150 = s->dy;
        tr(_150) ? _150 : 1.;
      });
      S->jmp = max_(L[2], min_(L[3], 1. + (y - L[0]) / L[1]));
      q.w(5.) *= S->jmp;                           /* الارتفاع المسجل على مقاس هذه الكرة */
      if ((name == s_dive) || (name == s_diveb)) { /* كرة في الزاوية العليا: الجسم مائل إلى أعلى، ثم يستلقي عند الهبوط */
        Num up = max_(0., min_(1., (y - 1.4) / .8)) * max_(0., min_(1., (.72 - at) / .24));
        if (tr(up)) { q.w(2.) *= 1. - .3 * up; }
      }
    }
    S->mir = mir;
    if (tr(A->used)) {
      {
        auto _151 = A->used.arr();
        for (size_t _152 = 0; _152 < _151.n(); _152++) {
          Num d = _151.v()[_152];
          o.w(d) = q[d];
        }
      }
    } else {
      for (Num d = 0.; d < ND; d++) { o.w(d) = q[d]; }
    }
    Arr<Num> turn = ((name == s_spin) ? Arr<Num>({0., .5}) : ((name == s_party4) ? Arr<Num>({.28, .56}) : und<Arr<Num>>()));
    if (tr(turn)) {
      Num u = max_(0., min_(1., (at - turn[0]) / turn[1]));
      extra = ((name == s_spin) ? s->side : (tr(fmod(i, 2.)) ? 1. : -1.)) * u * u * (3. - 2. * u) * 6.2832;
    }
    if (name == s_party11) { q.w(5.) *= 1. + .5 * (fmod(i, 3.)); }
    if (((tr(DIVES[name]) || tr(name.starts(s_slide))) || (name == s_fall)) || (name == s_knee)) { S->fy *= .8; }
  } /* حارس واقف والتسديدة قادمة إليه: ينزل للأرضية، ويمتد للعالية، ويميل إلى جهتها */
  if (s->i == 0.) {
    Ref<Ent> b = this->ball;
    Num lo = 0.;
    Num up = 0.;
    Num sd = 0.;
    if (((tr(b) && !tr(name)) && !tr(b->owner)) && tr(use)) {
      Num sn = sin_(S->yaw);
      Num cs = cos_(S->yaw);
      Num dx = b->x - s->x;
      Num dz = b->z - s->z;
      Num vf = b->vx * sn + b->vz * cs;
      Num t = ((vf < -5.) ? (dx * sn + dz * cs - .3) / (-vf) : 9.);
      if ((t > -.03) && (t < .34)) {
        Num Y = max_(.1, b->y + b->vy * t - 4.9 * t * t);
        Num l = (dx + b->vx * t) * cs - (dz + b->vz * t) * sn;
        Num q = min_(1., (.34 - max_(0., t)) / .2);
        if ((fabs(l) < 1.2) && (fabs(l) >= .55)) {
          lo = q * max_(0., min_(1., (1. - Y) / .75));
          up = q * max_(0., min_(1., (Y - 1.75) / .35));
          sd = q * max_(-1., min_(1., l / .7));
          S->gw = .16;
        }
      }
    }
    if (((((S->gw = ({
                      Num _153 = S->gw;
                      tr(_153) ? _153 : 0.;
                    }) -
                    dt) > 0.) &&
          !tr(lo)) &&
         !tr(up)) &&
        !tr(sd)) {
      lo = S->glo;
      up = S->gup;
      sd = S->gsd;
    }
    Num r = k(30.);
    S->glo = ({
               Num _154 = S->glo;
               tr(_154) ? _154 : 0.;
             }) +
             (lo - ({
                Num _155 = S->glo;
                tr(_155) ? _155 : 0.;
              })) *
                 (tr(lo) ? r : k(8.));
    S->gup = ({
               Num _156 = S->gup;
               tr(_156) ? _156 : 0.;
             }) +
             (up - ({
                Num _157 = S->gup;
                tr(_157) ? _157 : 0.;
              })) *
                 (tr(up) ? r : k(8.));
    S->gsd = ({
               Num _158 = S->gsd;
               tr(_158) ? _158 : 0.;
             }) +
             (sd - ({
                Num _159 = S->gsd;
                tr(_159) ? _159 : 0.;
              })) *
                 (tr(sd) ? r : k(8.));
    if (S->glo > .01) {
      {
        auto _160 = GKLOW.keys();
        for (size_t _161 = 0; _161 < _160.n(); _161++) {
          Str d = _160.v()[_161];
          { o.w(DI[d]) += (GKLOW[d] - o[DI[d]]) * S->glo; }
        }
      }
    }
    if (S->gup > .01) {
      {
        auto _162 = GKUP.keys();
        for (size_t _163 = 0; _163 < _162.n(); _163++) {
          Str d = _162.v()[_163];
          { o.w(DI[d]) += (GKUP[d] - o[DI[d]]) * S->gup; }
        }
      }
    }
    if (fabs(S->gsd) > .01) {
      o.w(2.) += S->gsd * 14.;
      o.w(8.) += S->gsd * 10.;
      o.w(DI[((S->gsd > 0.) ? s_bL : s_bR)]) += fabs(S->gsd) * 16.;
    }
  } /* لا أحد يقف كالتمثال: التنفس ونقل الوزن وحركات صغيرة */
  {
    Ref<Ent> bl = this->ball;
    Bool sd = Bool(((an == 11.) && (mv != 9.)) && (mv != 10.));
    Num tg = (tr(sd) ? 1.
                     : ((tr(name) || ((s->i == 0.) && (({
                                                         Num _164 = S->gs;
                                                         tr(_164) ? _164 : 0.;
                                                       }) > .1)))
                            ? 0.
                            : w * w * (3. - 2. * w) * (1. - .6 * S->jk)));
    S->al = (tr(jump) ? tg
                      : ({
                          Num _165 = S->al;
                          tr(_165) ? _165 : 0.;
                        }) + (tg - ({
                                Num _166 = S->al;
                                tr(_166) ? _166 : 0.;
                              })) *
                                 k(5.));
    if (S->al > .02) {
      alive(o, time, i, S->al, ((((tr(bl) && (i < 22.)) && !tr(sd)) && (hypot_(bl->x - s->x, bl->z - s->z) < 13.)) ? 1. : 0.), (tr(sd) ? 1. : 0.));
    }
  } /* النظر إلى الكرة */
  Bool free = Bool(((!tr(name) || (name == s_hold)) || (an == 11.)) || (((an == 7.) && (mv < 3.)) && (at > 1.2)));
  if (tr(this->ball) && tr(free)) {
    Num a = atan2_(this->ball->x - s->x, this->ball->z - s->z) - S->yaw;
    a = atan2_(sin_(a), cos_(a));
    ty = ((fabs(a) > 2.3) ? 0. : cl(a / RAD, 62.));
  }
  S->look += (ty - S->look) * k(6.);
  o.w(10.) += S->look * .72;
  o.w(7.) += S->look * .28; /* قامة الجري: مجموع ميل الحوض والجذع إلى الأمام له حد طبيعي، يزيد مع التسارع والكبح فقط. الزائد يُرفع من الصدر أولاً ثم من
                               الحوض، والساقان في مكانهما، والرأس يبقى إلى الأمام */
  if (!tr(name)) {
    Num lim = UPR->base + UPR->acc * u01((af - 1.) / 6.) * (1. - .6 * S->dr) + UPR->brake * u01((-af - 2.) / 6.) + UPR->jock * S->jk +
              UPR->ball * S->dr + (fabs(S->shd) * (1. - u01((sp - 1.5) / 2.5)) + S->lm) * 24. + ({
                                                                                                  Num _167 = S->gs;
                                                                                                  tr(_167) ? _167 : 0.;
                                                                                                }) * 14.;
    Num tot = o[0.] + o[6.];
    Num over = tot - lim;
    if (over > 0.) {
      Num cut = over * UPR->k;
      Num a = min_(cut, max_(0., o[6.] - 1.) * .75);
      Num h = cut - a;
      o.w(6.) -= a;
      o.w(0.) -= h;
      o.w(21.) -= h;
      o.w(22.) -= h;
      o.w(9.) += cut * .55;
    }
  } /* انتقال ناعم: عند تغيّر الحركة نحفظ فرق الوضعية وفرق السرعة معاً، ثم يتلاشيان كنابض مخمّد؛ فلا قفزة ولا انكسار حتى لو تتابعت الحركات */
  Str key = ({
    Str _168 = name;
    tr(_168) ? _168 : cat(s_move, S->mc);
  });
  Num SP = 700.;
  Bool snap = Bool(false);
  if ((!tr(jump) && (key == S->key)) && (key == S->k2)) {
    Num lim = 34. * max_(1., dt * 60.);
    for (Num d = 0.; d < ND; d++) {
      if ((d != 5.) && (fabs(o[d] - S->src[d] - S->sv[d] * dt) > lim)) { snap = Bool(true); }
    }
  }
  if (tr(jump)) {
    S->off.fill(0.);
    S->ov.fill(0.);
    S->exo = (S->exv = 0.);
  } else if (((key != S->key) || tr(snap)) || (tr(name) && (at < S->at - .05))) {
    for (Num d = 0.; d < ND; d++) {
      S->off.w(d) += S->src[d] + S->sv[d] * dt - o[d];
      S->ov.w(d) = max_(-SP, min_(SP, S->ov[d] + S->sv[d]));
    }
    S->exo += atan2_(sin_(S->ex - extra), cos_(S->ex - extra));
  }
  S->key = key;
  S->at = at;
  if (!tr(jump)) {
    for (Num d = 0.; d < ND; d++) {
      S->sv.w(d) = (((key == S->k2) && !tr(snap)) ? (o[d] - S->src[d]) / dt : 0.);
      S->src.w(d) = o[d];
    }
  } else {
    S->sv.fill(0.);
    for (Num d = 0.; d < ND; d++) { S->src.w(d) = o[d]; }
  }
  S->k2 = key;
  S->ex = extra;
  Num y0 = ({
    Num _169 = FAST[name];
    tr(_169) ? _169 : (tr(name) ? 17. : 11.);
  });
  Num dc = (tr(jump) ? 0. : exp_(-y0 * dt));
  for (Num d = 0.; d < ND; d++) {
    Num x0 = S->off[d];
    if (!tr(x0) && !tr(S->ov[d])) { continue; }
    Num j = S->ov[d] + x0 * y0;
    S->off.w(d) = dc * (x0 + j * dt);
    S->ov.w(d) = dc * (S->ov[d] - j * y0 * dt);
    if ((fabs(S->off[d]) < .02) && (fabs(S->ov[d]) < .5)) { S->off.w(d) = (S->ov.w(d) = 0.); }
    o.w(d) += S->off[d];
  } /* الركلة: الساق ترجع كاملة قبل الكرة وتكمل بعدها. فوق المزج مباشرة فلا تتأخر، وإن قُطعت الحركة تتلاشى */
  if ((((an == 1.) && tr(name)) && tr(HIT[mv])) && !tr(jump)) {
    Num e = at - HIT[mv];
    if ((S->k0k != name) || (at < S->k0t - .02)) { S->k0 = max_(0., -e); }
    S->k0k = name;
    S->k0t = at;
    for (Num d = 0.; d < ND; d++) { S->ld.w(d) = o[d]; }
    if (!tr(this->act[name]->full)) {
      swing(o, mv, ({
              Num _170 = s->side;
              tr(_170) ? _170 : 1.;
            }),
            e, ({
              Num _171 = S->k0;
              tr(_171) ? _171 : 0.;
            }));
    }
    for (Num d = 0.; d < ND; d++) { S->ld.w(d) = o[d] - S->ld[d]; }
    S->lq = 1.;
  } else if ((((((an == 3.) && tr(name)) && (mv < 6.)) && (mv != 5.)) && !tr(jump)) && !tr(this->act[name]->cap)) {
    if ((S->k0k != name) || (at < S->k0t - .02)) {
      S->k0 = at;
      S->kd = 0.;
    }
    S->kd = ({
              Num _172 = S->kd;
              tr(_172) ? _172 : 0.;
            }) +
            dt;
    S->k0k = name;
    S->k0t = at;
    for (Num d = 0.; d < ND; d++) { S->ld.w(d) = o[d]; }
    loadUp(o, ({
             Num _173 = S->kd;
             tr(_173) ? _173 : 0.;
           }),
           ({
             Num _174 = S->k0;
             tr(_174) ? _174 : 0.;
           }),
           (tr(mir) ? -1. : 1.));
    for (Num d = 0.; d < ND; d++) { S->ld.w(d) = o[d] - S->ld[d]; }
    S->lq = 1.;
  } else {
    S->k0k = sE;
    if ((S->lq > .02) && !tr(jump)) {
      S->lq *= exp_(-16. * dt);
      for (Num d = 0.; d < ND; d++) { o.w(d) += S->ld[d] * S->lq; }
    } else {
      S->lq = 0.;
    }
  }
  o.w(27.) = max_(1., o[27.]);
  o.w(28.) = max_(1., o[28.]);
  o.w(17.) = max_(2., o[17.]);
  o.w(18.) = max_(2., o[18.]);
  o.w(5.) = max_(0., o[5.]);
  S->exo *= exp_(-10. * dt);
  extra += S->exo;
  o.w(1.) += S->fy / RAD;
  o.w(7.) -= S->fy / RAD * .85;
  o.w(10.) -= S->fy / RAD * .15;
  Num lo = this->sk->solve(o, S->yaw + extra, und<Num>());
  Bool full = ({
    Bool _175 = rec;
    tr(_175) ? _175 : Bool(tr(name) && !tr(this->act[name]->used));
  });
  Num iq = w * w * (3. - 2. * w);
  Num y = (tr(full) ? o[5.] - lo
                    : max_(this->gy * (1. - iq) - lo * iq - .05 * (br + j) * mg,
                           -lo - .012)); /* ينهض من العشب وساقاه ما زالتا مثنيتين: ارتفاعه من قدميه، لا من ارتفاع الجري */
  if ((tr(full) && !tr(jump)) && (y < .7)) {
    S->gd = 1.;
  } else {
    S->gd = ({
              Num _176 = S->gd;
              tr(_176) ? _176 : 0.;
            }) *
            exp_(-5. * dt);
    if (tr(jump)) { S->gd = 0.; }
    if (S->gd > .01) { y -= max_(0., y + lo) * min_(1., S->gd * 2.); }
  }
  Num yk = S->mc;
  if (tr(jump)) {
    S->yo = 0.;
  } else if (yk != S->yk) {
    S->yo = ({
              Num _177 = S->yo;
              tr(_177) ? _177 : 0.;
            }) +
            S->yl - y;
  }
  S->yk = yk;
  S->yl = y;
  S->yo = ({
            Num _178 = S->yo;
            tr(_178) ? _178 : 0.;
          }) *
          exp_(-11. * dt);
  y += S->yo;
  S->y += (y - S->y) * (tr(jump) ? 1. : k(38.));
  if (S->y < y - .03) { S->y = y - .03; }
  if (!tr(jump) && tr(use)) {
    this->meet(S, s, o, S->yaw + extra, scale, dt, name, own);
  } else {
    S->rh = sE;
  }
  if (((an == 6.) && (at < 98. + CFG->rules->throw_->whip)) && tr(this->ball)) {
    this->grip(s, o, S->yaw + extra, S->y, scale);
    S->tw = 1.;
  } else {
    S->tw = 0.;
  }
  if ((!tr(jump) && tr(use)) && (s->i == 0.)) { this->gloves(S, s, o, S->yaw + extra, scale, dt, name); }
  if (!tr(own) && (tr(S->pL) || tr(S->pR))) { S->pL = (S->pR = 0.); }
  if ((((tr(own) && !tr(name)) && !tr(back)) && !tr(jump)) && (sp > 1.2)) { this->push(S, s, o, S->yaw + extra, scale); }
  if (tr(use)) {
    Num cL = 0.;
    Num cR = 0.;
    if (tr(rec)) {
      cL = this->mm->con(S->mf, S->mm, 0.);
      cR = this->mm->con(S->mf, S->mm, 1.);
    } else if (tr(name)) {
      Arr<Arr<Arr<Num>>> c = this->act[name]->con;
      if (tr(c)) {
        auto _179 = (tr(mir) ? Arr<Arr<Arr<Num>>>({c[1], c[0]}) : c);
        Arr<Arr<Num>> a = _179[0];
        Arr<Arr<Num>> b = _179[1];
        auto on = [&](Arr<Arr<Num>> L) -> Num {
          return (tr(L) ? L.some([&](Arr<Num> x) -> Bool { return Bool((at >= x[0]) && (at < x[1])); }) : 0.);
        };
        cL = on(a);
        cR = on(b);
      }
    } else if ((w > .6) && (gs < .25)) {
      cL = (cR = 1.);
    } else if (sp > .5) {
      Num g = 0.;
      while ((g < GMAX) && (GAITS[g + 1.]->v < gs)) { g++; }
      Num u = max_(0., min_(1., (gs - GAITS[g]->v) / (GAITS[g + 1.]->v - GAITS[g]->v)));
      Num con = ({
                  Num _180 = this->g[g]->con;
                  isU(_180) ? GAITS[g]->con : _180;
                }) * (1. - u) +
                ({
                  Num _181 = this->g[g + 1.]->con;
                  isU(_181) ? GAITS[g + 1.]->con : _181;
                }) * u;
      Num p = fmod((fmod(S->ph, 1.)) + 1., 1.);
      Num r = fmod(p + .5, 1.);
      cL = ((p > .03) ? (p < con - .02) : 0.);
      cR = ((r > .03) ? (r < con - .02) : 0.);
    }
    if (S->rh == s_L) { cL = 0.; }
    if (S->rh == s_R) { cR = 0.; }
    this->feet(S, s, S->y, scale, dt, ({
                 Num _182 = jump;
                 tr(_182) ? _182 : S->cold;
               }),
               cL, cR);
    S->cold = 0.;
  } else if (((((tr(S->lk[0]->ox) || tr(S->lk[0]->oz)) || tr(S->lk[0]->on)) || tr(S->lk[1]->ox)) || tr(S->lk[1]->oz)) || tr(S->lk[1]->on)) {
    this->feet(S, s, S->y, scale, dt, jump, 0., 0.);
  } /* خرج من اللقطات المسجلة: القدم المثبتة تُفلت بنعومة */
  S->t = time;
  S->x = s->x;
  S->z = s->z;
  return S->y * scale;
}
void init_AnimationBlending() {
  UPR = ({
    auto _o20 = mk<UPRT>();
    _o20->base = 8.;
    _o20->acc = 13.;
    _o20->brake = 3.;
    _o20->jock = 3.;
    _o20->ball = 1.;
    _o20->k = .95;
    _o20;
  });
  CLIPN = NDict<Arr<Str>>::make()
              .put(1., Arr<Str>({s_pass, s_shot, s_loft, s_heel, s_outside, s_drive, s_volley, s_groll, s_gthrow, s_punt, s_toe, s_trivela, s_rabona,
                                 s_bheel, s_offshot, s_clearb}))
              .put(2., Arr<Str>({s_slide, s_slideb, s_slides}))
              .put(3., Arr<Str>({s_dive, s_savehi, s_savelo, s_legsave, s_star, s_tip, s_smother, s_gkup, s_tipback}))
              .put(4., Arr<Str>({s_head, s_nod, s_dhead, s_clearh, s_bike, s_duel}))
              .put(5., Arr<Str>({s_party0,  s_party1,  s_party2, s_party3, s_party4, s_party5, s_party6, s_party7, s_party8, s_party9, s_party10,
                                 s_party11, s_party12, s_line0,  s_line1,  s_line2,  s_line3,  s_line4,  s_line5,  s_line6,  s_line7,  s_photo}))
              .put(6., Arr<Str>({s_throwin}))
              .put(7., Arr<Str>({s_hold, s_scoop, s_claim, s_cradle, s_groll, s_gthrow, s_punt, s_gather}))
              .put(8., Arr<Str>({s_poke, s_block, s_stretch}))
              .put(9., Arr<Str>({s_fall, s_roll, s_slip, s_fallq, s_falls, s_hurt}))
              .put(10., Arr<Str>({s_spin, s_step, s_feint, s_drag, s_double, s_spin, s_rainbow, s_fake, s_sole, s_nut, s_elast, s_cruyff, s_sombrero,
                                  s_dscis, s_stopgo}))
              .put(11., Arr<Str>({s_sad, s_hands, s_protest, s_clap, s_hips, s_puff, s_point, s_sorry, s_socks, s_wall, s_gkwall}))
              .put(12., Arr<Str>({s_cut}))
              .put(13., Arr<Str>({s_hop, s_walljump}))
              .put(14., Arr<Str>({s_bump, s_chest, s_thigh, s_cushion, s_trap, s_stumble}))
              .put(15., Arr<Str>({s_knee, s_belly}))
              .put(16., Arr<Str>({s_punch}))
              .put(17., Arr<Str>({s_card, s_card2}))
              .put(18., Arr<Str>({s_sigfoul, s_sigpen, s_sigadv, s_siggoal, s_sigcorner, s_sigind}));
  /* الحركة الواحدة لها أشكال: نختار ما يناسب السرعة والموقف، ثم ندور بينها فلا يتكرر الشكل نفسه مرتين. الاختيار للعرض فقط: لا يغيّر المحرك ولا
   * الشبكة*/
  VARY =
      Dict<Fun<Arr<Str>(Ref<MmWish2>, Ref<MmWish>, Bool)>>::make()
          .put(s_pass,
               [=](Ref<MmWish2> s, Ref<MmWish>, Bool) mutable -> Arr<Str> {
                 return ((s->sp > 4.2) ? Arr<Str>({s_passb, s_passd})
                                       : ((s->sp < 1.7) ? Arr<Str>({s_passc, s_pass}) : Arr<Str>({s_pass, s_passd, s_passc, s_passb})));
               })
          .put(s_loft,
               [=](Ref<MmWish2> s, Ref<MmWish>, Bool) mutable -> Arr<Str> {
                 return ((s->i == 0.) ? Arr<Str>({s_gkick}) : ((s->sp > 2.6) ? Arr<Str>({s_loftb, s_loft}) : Arr<Str>({s_loft, s_loftb})));
               })
          .put(s_trap,
               [=](Ref<MmWish2> s, Ref<MmWish>, Bool) mutable -> Arr<Str> {
                 return ((s->sp > 1.2) ? Arr<Str>({s_trapr}) : Arr<Str>({s_trapr, s_traps}));
               })
          .put(s_dive,
               [=](Ref<MmWish2> s, Ref<MmWish>, Bool) mutable -> Arr<Str> {
                 /* الحارس: ارتماء طائر أو أرضي حسب ارتفاع الكرة، ومن أمسكها يكمل الارتماء نفسه حتى ينهض بها */
                 Num y = ({
                   Num _21 = s->dy;
                   tr(_21) ? _21 : 1.;
                 });
                 return ((y < .8) ? Arr<Str>({s_divel, s_divem}) : ((y < 1.2) ? Arr<Str>({s_dive, s_diveb}) : Arr<Str>({s_diveb, s_dive, s_diveb})));
               })
          .put(s_savehi, [=](Ref<MmWish2>, Ref<MmWish>, Bool) mutable -> Arr<Str> { return Arr<Str>({s_savehi, s_savehib}); })
          .put(s_legsave, [=](Ref<MmWish2>, Ref<MmWish>, Bool) mutable -> Arr<Str> { return Arr<Str>({s_lowa, s_lowb, s_legsave}); })
          .put(s_star, [=](Ref<MmWish2>, Ref<MmWish>, Bool) mutable -> Arr<Str> { return Arr<Str>({s_starb, s_star}); })
          .put(s_cradle,
               [=](Ref<MmWish2> s, Ref<MmWish> S, Bool) mutable -> Arr<Str> {
                 return Arr<Str>({((S->dv == s_diveb) ? s_cradleb : ((S->dv == s_divel) ? s_cradlec : ((S->dv == s_divem) ? s_cradled : s_cradle)))});
               })
          .put(s_scoop, [=](Ref<MmWish2>, Ref<MmWish>, Bool) mutable -> Arr<Str> { return Arr<Str>({s_scoopb}); })
          .put(s_claim,
               [=](Ref<MmWish2> s, Ref<MmWish>, Bool) mutable -> Arr<Str> {
                 return ((s->sp > 1.6) ? Arr<Str>({s_claimb}) : Arr<Str>({s_claim, s_claimb}));
               })
          .put(s_hold,
               [=](Ref<MmWish2> s, Ref<MmWish> S, Bool) mutable -> Arr<Str> {
                 return Arr<Str>({(tr(S->gc2) ? ((S->gY < 1.05) ? s_catchl : s_catchm) : s_hold)});
               })
          .put(s_slide, [=](Ref<MmWish2>, Ref<MmWish>, Bool) mutable -> Arr<Str> { return Arr<Str>({s_slide, s_slidec}); })
          .put(s_cut,
               [=](Ref<MmWish2> s, Ref<MmWish> S, Bool own) mutable -> Arr<Str> {
                 Num v = hypot_(S->vx, S->vz);
                 Num c = (((v > .5) && tr(s->ws)) ? (S->vx * s->wx + S->vz * s->wz) / v : 0.);
                 return ((c < -.72) ? Arr<Str>({s_cutb}) : (tr(own) ? Arr<Str>({s_cutc, s_cut}) : Arr<Str>({s_cut, s_cutd})));
               })
          .put(s_bump, [=](Ref<MmWish2>, Ref<MmWish>, Bool) mutable -> Arr<Str> { return Arr<Str>({s_bump, s_bumpb, s_bumpc}); })
          .put(s_fall, [=](Ref<MmWish2>, Ref<MmWish>, Bool) mutable -> Arr<Str> { return Arr<Str>({s_fall, s_fallb}); })
          .put(s_roll, [=](Ref<MmWish2>, Ref<MmWish>, Bool) mutable -> Arr<Str> { return Arr<Str>({s_roll, s_trip}); });
  /* حركات تُعكس حسب الجهة، وركلات، وسرعة التلاشي، وحركات تنتهي بخطوة على القدم الضاربة*/
  MIRR = Dict<Num>::make()
             .put(s_trapr, 1.)
             .put(s_slidec, 1.)
             .put(s_slideb, 1.)
             .put(s_slides, 1.)
             .put(s_duel, 1.)
             .put(s_fallq, 1.)
             .put(s_falls, 1.)
             .put(s_hurt, 1.)
             .put(s_elast, 1.)
             .put(s_cruyff, 1.)
             .put(s_sombrero, 1.)
             .put(s_dscis, 1.)
             .put(s_stopgo, 1.)
             .put(s_trapo, 1.)
             .put(s_traps, 1.)
             .put(s_trapt, 1.)
             .put(s_cutb, 1.)
             .put(s_cutc, 1.)
             .put(s_cutd, 1.)
             .put(s_bumpb, 1.)
             .put(s_bumpc, 1.)
             .put(s_fallb, 1.)
             .put(s_trip, 1.)
             .put(s_block, 1.)
             .put(s_stretch, 1.)
             .put(s_bike, 1.)
             .put(s_sole, 1.)
             .put(s_nut, 1.)
             .put(s_stumble, 1.)
             .put(s_double, 1.)
             .put(s_rainbow, 1.)
             .put(s_fake, 1.)
             .put(s_thigh, 1.)
             .put(s_trap, 1.)
             .put(s_roll, 1.)
             .put(s_spin, 1.)
             .put(s_step, 1.)
             .put(s_feint, 1.)
             .put(s_drag, 1.)
             .put(s_cut, 1.)
             .put(s_bump, 1.);
  SHOTS = Arr<Str>({s_shot, s_shotb, s_shotc, s_shotd, s_shote, s_shotf, s_shotg, s_shoth});
  DIVES = Dict<Num>::make()
              .put(s_diveb, 1.)
              .put(s_divel, 1.)
              .put(s_divem, 1.)
              .put(s_lowa, 1.)
              .put(s_lowb, 1.)
              .put(s_starb, 1.)
              .put(s_savehib, 1.)
              .put(s_cradleb, 1.)
              .put(s_cradlec, 1.)
              .put(s_cradled, 1.)
              .put(s_dive, 1.)
              .put(s_savehi, 1.)
              .put(s_savelo, 1.)
              .put(s_legsave, 1.)
              .put(s_star, 1.)
              .put(s_tip, 1.)
              .put(s_cradle, 1.)
              .put(s_smother, 1.)
              .put(s_gkup, 1.)
              .put(s_tipback, 1.)
              .put(s_gather, 1.);
  KICKS = Dict<Num>::make()
              .put(s_shotg, 1.)
              .put(s_shoth, 1.)
              .put(s_gkick, 1.)
              .put(s_toe, 1.)
              .put(s_trivela, 1.)
              .put(s_rabona, 1.)
              .put(s_bheel, 1.)
              .put(s_offshot, 1.)
              .put(s_clearb, 1.)
              .put(s_passb, 1.)
              .put(s_passc, 1.)
              .put(s_passd, 1.)
              .put(s_loftb, 1.)
              .put(s_volley, 1.)
              .put(s_groll, 1.)
              .put(s_gthrow, 1.)
              .put(s_punt, 1.)
              .put(s_pass, 1.)
              .put(s_heel, 1.)
              .put(s_outside, 1.)
              .put(s_drive, 1.)
              .put(s_shot, 1.)
              .put(s_shotb, 1.)
              .put(s_shotc, 1.)
              .put(s_shotd, 1.)
              .put(s_shote, 1.)
              .put(s_shotf, 1.)
              .put(s_loft, 1.);
  FAST = Dict<Num>::make()
             .put(s_diveb, 24.)
             .put(s_divel, 24.)
             .put(s_divem, 24.)
             .put(s_lowa, 28.)
             .put(s_lowb, 28.)
             .put(s_starb, 28.)
             .put(s_savehib, 24.)
             .put(s_cradle, 24.)
             .put(s_cradleb, 24.)
             .put(s_cradlec, 24.)
             .put(s_cradled, 24.)
             .put(s_scoopb, 20.)
             .put(s_claim, 24.)
             .put(s_claimb, 20.)
             .put(s_catchm, 20.)
             .put(s_catchl, 20.)
             .put(s_prelo, 16.)
             .put(s_prelow, 16.)
             .put(s_premid, 16.)
             .put(s_prehi, 18.)
             .put(s_trapr, 22.)
             .put(s_slidec, 22.)
             .put(s_shotg, 27.)
             .put(s_shoth, 27.)
             .put(s_gkick, 26.)
             .put(s_toe, 34.)
             .put(s_trivela, 27.)
             .put(s_rabona, 26.)
             .put(s_bheel, 30.)
             .put(s_offshot, 26.)
             .put(s_clearb, 28.)
             .put(s_elast, 26.)
             .put(s_cruyff, 26.)
             .put(s_sombrero, 28.)
             .put(s_dscis, 24.)
             .put(s_stopgo, 26.)
             .put(s_slideb, 22.)
             .put(s_slides, 22.)
             .put(s_duel, 20.)
             .put(s_hurt, 14.)
             .put(s_smother, 26.)
             .put(s_gather, 22.)
             .put(s_gkup, 24.)
             .put(s_tipback, 24.)
             .put(s_gkwall, 9.)
             .put(s_party10, 9.)
             .put(s_party11, 14.)
             .put(s_party12, 9.)
             .put(s_passb, 34.)
             .put(s_passc, 34.)
             .put(s_passd, 34.)
             .put(s_loftb, 28.)
             .put(s_trapo, 20.)
             .put(s_traps, 20.)
             .put(s_trapt, 20.)
             .put(s_cutb, 24.)
             .put(s_cutc, 24.)
             .put(s_cutd, 24.)
             .put(s_block, 30.)
             .put(s_stretch, 28.)
             .put(s_bike, 24.)
             .put(s_walljump, 26.)
             .put(s_hips, 8.)
             .put(s_puff, 8.)
             .put(s_point, 10.)
             .put(s_sorry, 9.)
             .put(s_socks, 8.)
             .put(s_wall, 8.)
             .put(s_sigfoul, 12.)
             .put(s_sigpen, 12.)
             .put(s_sigadv, 10.)
             .put(s_siggoal, 10.)
             .put(s_sigcorner, 10.)
             .put(s_sigind, 12.)
             .put(s_volley, 26.)
             .put(s_dhead, 22.)
             .put(s_nod, 18.)
             .put(s_clearh, 20.)
             .put(s_groll, 15.)
             .put(s_gthrow, 15.)
             .put(s_punt, 15.)
             .put(s_hands, 9.)
             .put(s_protest, 9.)
             .put(s_clap, 9.)
             .put(s_pass, 34.)
             .put(s_heel, 30.)
             .put(s_outside, 34.)
             .put(s_drive, 30.)
             .put(s_shot, 27.)
             .put(s_shotb, 27.)
             .put(s_shotc, 27.)
             .put(s_shotd, 27.)
             .put(s_shote, 27.)
             .put(s_shotf, 27.)
             .put(s_loft, 28.)
             .put(s_savehi, 22.)
             .put(s_savelo, 24.)
             .put(s_legsave, 30.)
             .put(s_star, 30.)
             .put(s_tip, 26.)
             .put(s_pokeb, 28.)
             .put(s_poke, 28.)
             .put(s_cut, 24.)
             .put(s_feint, 22.)
             .put(s_head, 20.)
             .put(s_dive, 26.);
  LAND = Dict<Num>::make()
             .put(s_shotg, 1.)
             .put(s_shoth, 1.)
             .put(s_gkick, 1.)
             .put(s_toe, 1.)
             .put(s_trivela, 1.)
             .put(s_rabona, 1.)
             .put(s_bheel, 1.)
             .put(s_clearb, 1.)
             .put(s_elast, 1.)
             .put(s_cruyff, 1.)
             .put(s_sombrero, 1.)
             .put(s_dscis, 1.)
             .put(s_stopgo, 1.)
             .put(s_passb, 1.)
             .put(s_passc, 1.)
             .put(s_passd, 1.)
             .put(s_loftb, 1.)
             .put(s_cutb, 1.)
             .put(s_cutc, 1.)
             .put(s_cutd, 1.)
             .put(s_block, 1.)
             .put(s_stretch, 1.)
             .put(s_pass, 1.)
             .put(s_heel, 1.)
             .put(s_outside, 1.)
             .put(s_drive, 1.)
             .put(s_shot, 1.)
             .put(s_shotb, 1.)
             .put(s_shotc, 1.)
             .put(s_shotd, 1.)
             .put(s_shote, 1.)
             .put(s_shotf, 1.)
             .put(s_loft, 1.)
             .put(s_poke, 1.)
             .put(s_pokeb, 1.)
             .put(s_cut, 1.)
             .put(s_step, 1.)
             .put(s_feint, 1.)
             .put(s_hop, 1.);
  GKLOW = Dict<Num>::make()
              .put(s_fL, 86.)
              .put(s_kL, 112.)
              .put(s_nL, 24.)
              .put(s_bL, 16.)
              .put(s_fR, 60.)
              .put(s_kR, 118.)
              .put(s_nR, 34.)
              .put(s_bR, 22.)
              .put(s_hx, 30.)
              .put(s_sx, 34.)
              .put(s_nx, -34.)
              .put(s_aFL, 52.)
              .put(s_aFR, 52.)
              .put(s_aBL, 6.)
              .put(s_aBR, 6.)
              .put(s_eL, 12.)
              .put(s_eR, 12.);
  GKUP = Dict<Num>::make()
             .put(s_fL, 5.)
             .put(s_kL, 6.)
             .put(s_nL, -26.)
             .put(s_fR, 5.)
             .put(s_kR, 8.)
             .put(s_nR, -26.)
             .put(s_hx, -2.)
             .put(s_sx, -6.)
             .put(s_nx, -26.)
             .put(s_aFL, 168.)
             .put(s_aFR, 168.)
             .put(s_aBL, 8.)
             .put(s_aBR, 8.)
             .put(s_eL, 12.)
             .put(s_eR, 12.);
  /* ارتفاع الكرة الذي سُجّلت له كل قفزة، وكم متراً يساوي ضعفها، وأقل نسبة وأكبرها*/
  LIFTY = Dict<Arr<Num>>::make()
              .put(s_dive, Arr<Num>({.95, .55, .35, 1.7}))
              .put(s_diveb, Arr<Num>({1.35, .6, .35, 1.7}))
              .put(s_savehib, Arr<Num>({2.2, .45, 0., 1.15}))
              .put(s_tip, Arr<Num>({2.35, .5, .15, 1.15}));
  PREG = Dict<Num>::make().put(s_prelo, 1.).put(s_prelow, 1.).put(s_premid, 1.).put(s_prehi, 1.);
  PUSHCAP = Arr<Num>({32., 45., 16.});
  KICKCAP = Arr<Num>({58., 66., 42.});
  TRAPS = Dict<Num>::make().put(s_trap, 1.).put(s_trapo, 1.).put(s_traps, 1.).put(s_trapt, 1.).put(s_bump, 1.).put(s_bumpb, 1.).put(s_bumpc, 1.);
  RETZ = Arr<Num>({0., .92, 1.6});
  GMAX = GAITS.len() - 2.;
  LAYD = Arr<Str>({s_sx, s_sy, s_sz, s_nx, s_ny, s_aFL, s_aFR, s_aBL, s_aBR, s_aTL, s_aTR, s_eL, s_eR}).template map<Num>([](Str k) -> Num {
    return DI[k];
  });
  GRDD = Arr<Str>({s_sx, s_nx, s_aFL, s_aFR, s_eL, s_eR}).template map<Num>([](Str k) -> Num { return DI[k]; });
}
}  // namespace g
