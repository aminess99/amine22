/* مولّد من ai/PassingAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* اختيار هدف التمريرة*/
Num Match::lane(Num ax, Num az, Num bx, Num bz, Arr<Ref<Ent>> foes, Num t) {
  Num m = 9.;
  Num dx = bx - ax;
  Num dz = bz - az;
  Num L = ({
    Num _1 = dx * dx + dz * dz;
    tr(_1) ? _1 : 1.;
  });
  {
    auto _2 = foes;
    for (size_t _3 = 0; _3 < _2.n(); _3++) {
      Ref<Ent> o = _2.v()[_3];
      Num u = clamp(((o->x - ax) * dx + (o->z - az) * dz) / L, 0., 1.);
      if (u < .04) { continue; }
      Num d = hypot_(ax + dx * u - o->x, az + dz * u - o->z) - u * sqrt(L) / 15. * 2.6;
      if (d < m) { m = d; }
    }
  }
  return m;
}
/* قيمة أن تكون الكرة هنا لفريقي، من 0 إلى 1: التقدم في الملعب، والقرب من المرمى*/
Num Match::worth(Num lx, Num z) {
  Num d = hypot_(PL - lx, z);
  return .1 + .24 * clamp((lx + PL) / (2. * PL), 0., 1.) + .66 * exp_(-d / 14.) * (1. - .25 * min_(1., fabs(z) / 34.));
}
/* احتمال نجاح التمريرة: هل يصل مدافع إلى خطها قبل الكرة؟ وكم حول المستلم من مساحة؟ وهل هو مستعد؟ ودقة الممرر والضغط عليه.
     الأرضية تُقطع على طول الطريق، والعالية عند هبوطها فقط*/
/* بأي سرعة يجب أن تصل التمريرة؟ قريبة هادئة، وبعيدة قوية. ومن حوله خصم يحتاجها أسرع، والحر يأخذها على راحته، والمنطلق تسبقه*/
Num Match::weigh(Ref<Ent> m, Num d, Num near, Ref<Ent> p) {
  if (isU(p)) p = und<Ref<Ent>>();
  Ref<Weight> W = CFG->ball->pass->weight; /* الممرر الماهر يضربها أقوى وأنظف فيربح زميله الوقت، والضعيف تصل كرته ثقيلة */
  return (tr(p) ? clamp((p->pas - W->mid) * W->skill, -1.6, 2.) * clamp(d / 12., .4, 1.2) : 0.) + W->near +
         (W->far - W->near) * smooth01((d - W->from) / W->over) +
         ((near < W->tight) ? W->press * (1. - near / W->tight) : ((near > W->open) ? -W->calm : 0.)) + ((tr(m) && (m->sp > 4.5)) ? W->run : 0.);
}
Num Match::passChance(Ref<Ent> p, Ref<Ent> m, Num x, Num z, Bool high, Arr<Ref<Ent>> foes, Num press) {
  Ref<Ent> b = this->ball;
  Num dx = x - b->x;
  Num dz = z - b->z;
  Num L = ({
    Num _4 = hypot_(dx, dz);
    tr(_4) ? _4 : 1.;
  });
  Ref<Pass> B = CFG->ball->pass;
  Num ar = this->weigh(m, L, 4., p);
  Num v0 = (tr(high) ? B->air : min_(B->max, rollV(L, ar, 1.)));
  Num v1 = (tr(high) ? B->air - 2. : ar);
  Num worst = 9.;
  Num open = 9.;
  Num crowd = 0.;
  {
    auto _5 = foes;
    for (size_t _6 = 0; _6 < _5.n(); _6++) {
      Ref<Ent> o = _5.v()[_6];
      Num od = hypot_(o->x - x, o->z - z);
      if (od < open) { open = od; }
      if (od < 4.) { crowd++; }
      Num u = ((o->x - b->x) * dx + (o->z - b->z) * dz) / (L * L);
      if (u < .03) { continue; }
      u = min_(1., (tr(high) ? max_(.86, u) : u));
      Num px = b->x + dx * u;
      Num pz = b->z + dz * u;
      Num l = hypot_(o->x + o->vx * .25 - px, o->z + o->vz * .25 - pz);
      if (l > 9.) { continue; }
      Num fr = CFG->ball->decide->face;
      if ((!tr(high) && (u * L < 2.8)) && (l < fr)) {
        worst = min_(worst, (l - fr) * .8);
      } /* واقف في وجه الكرة عند خروجها: جسمه يسدّها ولا يحتاج رد فعل */
      Num tb = u * L / (v0 - (v0 - v1) * u * .5) * (tr(high) ? 1. : 1. + u * L * B->lag);
      Num to = max_(0., l - (tr(o->i) ? .85 : 1.3)) / 7. + (.34 - o->rea * .18);
      Num g = to - tb;
      if (g < worst) { worst = g; }
    }
  }
  Num lane = 1. / (1. + exp_(-(worst + .1) / .16));
  Num room = .72 + .28 * min_(1., open / 3.2) - max_(0., crowd - 1.) * .05;
  Num face = ((tr(m) && (m->sp > 2.5)) ? cos_(angd(atan2_(m->vx, m->vz), atan2_(dx, dz))) * .03 : 0.);
  return clamp(
      lane * room * (1. - max_(0., L - 8.) * (.0085 + (.85 - p->pas) * .02) - ((press < 1.8) ? .1 * (1.6 - p->com) : 0.)) * (tr(high) ? .9 : 1.) +
          face -
          max_(0., fabs(angd(atan2_(dx, dz), p->rot)) - CFG->ball->pass->turn->free - .6) * CFG->ball->pass->turn->risk * ((press < 3.) ? 1. : .4),
      .02, .98);
}
/* هدف التمريرة من ضغطة المستخدم: اتجاه العصا أولاً، ثم أفضل زميل في ذلك الاتجاه: نجاح التمريرة، والمساحة، والمسافة التي تناسب القوة، وموقعه من المرمى.
 * لا يختار الأقرب آلياً*/
Ref<Ent> Match::pickTarget(Ref<Ent> p, Num ax, Num az, Num ideal, Bool through, Num cone) {
  Ref<ASTT> H = (tr(this->hum(p->team)) ? AST(this->U[p->team]->help) : und<Ref<ASTT>>());
  Bool pro = Bool((tr(H) && (this->U[p->team]->help == 2.)) && !(this->state == s_set));
  if (!tr(cone)) { cone = (tr(H) ? (tr(pro) ? .5 : H->cone) : 1.05); }
  Num s = this->dir[p->team];
  Num line = this->offLine(p->team);
  Arr<Ref<Ent>> foes = this->act(1. - p->team);
  Num press = this->pressure(p);
  Num help = (tr(H) ? H->lane / 6. : 1.);
  Ref<Ent> best = und<Ref<Ent>>();
  Num bs = 1000000000.;
  Num a0 = atan2_(ax, az);
  Num here = this->worth(p->x * s, p->z);
  {
    auto _7 = this->act(p->team);
    for (size_t _8 = 0; _8 < _7.n(); _8++) {
      Ref<Ent> m = _7.v()[_8];
      if (m == p) { continue; }
      Num dx = m->x - p->x;
      Num dz = m->z - p->z;
      Num d = hypot_(dx, dz);
      if ((d < ((cone > 3.) ? 1.5 : 3.)) || (d > 48.)) { continue; }
      Num a = fabs(angd(atan2_(dx, dz), a0));
      if (a > cone) { continue; }
      Num t = d / 16.;
      Num x = clamp(m->x + m->vx * t, 1. - PL, PL - 1.);
      Num z = clamp(m->z + m->vz * t, 1. - PW, PW - 1.);
      Num v = a * 20. + fabs(d - ideal) * .38;
      if (!tr(m->i)) { v += 14.; }
      if (m->x * s > line + .4) { v += 12.; }
      if (m->call > 0.) { v -= 2.; }
      if ((tr(through) && (m->run > 0.)) && tr(m->runTo)) { v -= ((m->runK == s_decoy) ? 2. : 5.); }
      if (tr(through)) { v -= m->base[0] * 6.; }
      v += ((1. - this->passChance(p, m, x, z, Bool(ideal > 30.), foes, press)) * 13. - clamp((this->worth(x * s, z) - here) * 9., -1.5, 2.5)) * help;
      if (v < bs) {
        bs = v;
        best = m;
      }
    }
  } /* لا زميل في جهة العصا؟ نوسّع البحث، ثم أقرب زميل مناسب ولو كان خلفه: لا يرسل الكرة إلى الفراغ */
  return ({
    Ref<Ent> _9 = best;
    tr(_9) ? _9 : (((cone < 3.) && !tr(pro)) ? this->pickTarget(p, ax, az, ideal, through, ((cone < 1.5) ? 1.75 : 3.2)) : und<Ref<Ent>>());
  });
}
void Match::pass(Ref<Ent> p, Num ax, Num az, Num pow, Str type, Str mod) {
  if (isU(mod)) mod = sE; /* type: pass | through | lob. mod: chip بينية فوق الدفاع، power سريعة، one مرّر وانطلق */
  Ref<AimPass> a = this->aimPass(p, ax, az, pow, type, mod);
  this->passTo(p, a->m, type, ax, az, a->ideal, a->free, mod, a->spot);
  if ((((((mod != s_one) && (type == s_pass)) && tr(a->m)) && tr(p->i)) && tr(this->hum(p->team))) && (this->state == s_play)) {
    this->giveGo(p, a->m, CFG->ball->decide->giveGo);
  } /* لاعبك يتحرك بعد التمريرة كزملائه */
  if (((mod == s_one) && tr(p->i)) && (this->state == s_play)) {
    Num s = this->dir[p->team];
    p->run = 2.2;
    p->runTo = Arr<Num>({clamp(min_(p->x * s + 15., max_(this->offLine(p->team) - .4, p->x * s + 4.)) * s, 3. - PL, PL - 3.),
                         clamp(p->z + ((tr(a->m) && (a->m->z > p->z)) ? -3. : 3.), -30., 30.)});
    p->role = s_run;
    p->call = 1.4;
  }
}
/* أين ستذهب التمريرة؟ بمساعدة: إلى أفضل زميل. يدوي: إلى النقطة التي تشير إليها بالضبط، والقوة هي المسافة*/
Ref<AimPass> Match::aimPass(Ref<Ent> p, Num ax, Num az, Num pow, Str type, Str mod) {
  if (isU(mod)) mod = sE;
  Num ideal = ((type == s_lob) ? 16. + pow * 28. : 9. + pow * 24.);
  Bool hu = this->hum(p->team);
  if ((((type == s_through) && tr(hu)) && (this->state == s_play)) && (this->U[p->team]->help != 2.)) {
    Ref<AimThrough> q = this->aimThrough(p, ax, az, pow, ideal + 5., (((mod == s_chip) || (p->thk == 1.)) ? 1. : p->thk));
    if (tr(q)) {
      return ({
        auto _o10 = mk<AimPass>();
        _o10->m = q->m;
        _o10->spot = q->spot;
        _o10->ideal = ideal;
        _o10->free = Bool(false);
        _o10;
      });
    }
  }
  if (!(tr(this->hum(p->team)) && (this->U[p->team]->help == 2.)) || (this->state == s_set)) {
    return ({
      auto _o11 = mk<AimPass>();
      _o11->m = this->pickTarget(p, ax, az, ideal, Bool(type == s_through), und<Num>());
      _o11->ideal = ideal;
      _o11->free = Bool(false);
      _o11;
    });
  }
  Num x = clamp(p->x + ax * ideal, -PL + .5, PL - .5);
  Num z = clamp(p->z + az * ideal, -PW + .5, PW - .5);
  Ref<Ent> m = und<Ref<Ent>>();
  Num mv = 99.;
  {
    auto _12 = this->act(p->team);
    for (size_t _13 = 0; _13 < _12.n(); _13++) {
      Ref<Ent> q = _12.v()[_13];
      if ((q == p) || !tr(q->i)) { continue; }
      Num a = fabs(angd(atan2_(q->x - p->x, q->z - p->z), atan2_(ax, az)));
      Num v = hypot_(q->x - x, q->z - z);
      if (((a < AST(2.)->cone) || (v < 7.)) && (v < mv)) {
        mv = v;
        m = q;
      }
    }
  }
  return ({
    auto _o14 = mk<AimPass>();
    _o14->m = ((mv < 16.) ? m : und<Ref<Ent>>());
    _o14->ideal = ideal;
    _o14->free = Bool(true);
    _o14->x = x;
    _o14->z = z;
    _o14;
  });
}
/* بأي جزء من القدم؟ كعب إلى من خلفه، وخارج القدم القوية بدل الضعيفة وهو يجري، ومقدمة القدم للبعيدة، ورفعة فوق ساق مدافع قريب، وإلا فباطن القدم*/
/* كم متراً من هذه النقطة إلى خط الملعب في اتجاه الكرة؟*/
Num Match::roomTo(Num x, Num z, Num dx, Num dz) {
  Num a = ((fabs(dz) > .01) ? ((dz > 0.) ? PW - z : z + PW) / fabs(dz) : 99.);
  Num b = ((fabs(dx) > .01) ? ((dx > 0.) ? PL - x : x + PL) / fabs(dx) : 99.);
  return max_(0., min_(a, b));
}
/* زمن تدحرج التمريرة: تنزلق وتبطئ أول الطريق، فتحتاج البعيدة أكثر من متوسط السرعتين*/
Num Match::rollT(Num d, Num v0, Num v1) { return 2. * d / (v0 + v1) * (1. + d * CFG->ball->pass->lag); }
Str Match::passStyle(Ref<Ent> p, Num dir, Num far, Num ft) {
  if ((this->state != s_play) || !tr(p->i)) { return sE; }
  Ref<Style> S = CFG->ball->pass->style;
  Num rel = angd(dir, p->rot);
  Num A = fabs(rel);
  Arr<Ref<Ent>> foes = this->act(1. - p->team);
  auto _15 = this->near(p->x, p->z, foes, und<Ref<Ent>>());
  Num od = _15->_1;
  Num sk = (p->pas + p->dri) / 2.;
  if (((((A > S->heel) && (far < S->heelFar)) && (sk > S->skill)) && ((od < 3.5) || (p->sp > 2.5))) &&
      (rand_() < S->heelOdds * (tr(this->hum(p->team)) ? 2. : 1.))) {
    return s_heel;
  }
  if ((((((A > .6) && (A < 1.6)) && (ft != p->foot)) && (far < S->outFar)) && ((p->sp > 3.) || (p->wf < .7))) && (sk > S->skill - .08)) {
    return s_out;
  }
  Ref<Ent> b = this->ball;
  Num dx = sin_(dir);
  Num dz = cos_(dir);
  if (((A < 1.1) && (far > 7.)) && (far < S->dinkFar)) {
    {
      auto _16 = foes;
      for (size_t _17 = 0; _17 < _16.n(); _17++) {
        Ref<Ent> o = _16.v()[_17];
        Num u = (o->x - b->x) * dx + (o->z - b->z) * dz;
        Num w = fabs((o->x - b->x) * dz - (o->z - b->z) * dx);
        if (((u > .7) && (u < min_(5., far * .55))) && (w < .55)) { return s_dink; }
      }
    }
  }
  return (((far > S->drive) && (A < 1.2)) ? s_drive : sE);
}
/* هل يقف مدافع قريباً من خط التمريرة؟ يعيد جهة الالتفاف حوله: 1 أو -1، أو 0*/
Num Match::bendSide(Ref<Ent> p, Num dx, Num dz, Num d) {
  Ref<Style> S = CFG->ball->pass->style;
  Ref<Ent> b = this->ball;
  if (((d < S->curlMin) || (d > S->curlMax)) || (p->pas < S->curlSkill)) { return 0.; }
  Num s = 0.;
  Num best = S->curlNear;
  {
    auto _18 = this->act(1. - p->team);
    for (size_t _19 = 0; _19 < _18.n(); _19++) {
      Ref<Ent> o = _18.v()[_19];
      Num u = (o->x - b->x) * dx + (o->z - b->z) * dz;
      if ((u < d * .25) || (u > d * .8)) { continue; }
      Num w = (o->x - b->x) * dz - (o->z - b->z) * dx;
      if (fabs(w) < best) {
        best = fabs(w);
        s = ((w > 0.) ? -1. : 1.);
      }
    }
  }
  return s;
}
void Match::passTo(Ref<Ent> p, Ref<Ent> m, Str type, Num ax, Num az, Num ideal, Bool free, Str mod, Ref<PassTo> spot) {
  if (isU(mod)) mod = sE;
  if (isU(spot)) spot = und<Ref<PassTo>>();
  Num s = this->dir[p->team];
  Ref<Ent> b = this->ball;
  Num tx = und<Num>();
  Num tz = und<Num>();
  Num soon = CFG->ball->pass->arrive;
  Bool thr = Bool((this->state == s_set) && (this->sp->type == s_throw));
  if (tr(m) && !tr(free)) { /* نقطة اللقاء: زمن وصول الكرة يحدد مكان الزميل، ومكانه يحدد زمن الوصول. ثلاث جولات تكفي */
    Num d0 = hypot_(m->x - b->x, m->z - b->z);
    Num arr = ((type == s_through)
                   ? CFG->ball->pass->through + clamp((p->pas - CFG->ball->pass->weight->mid) * CFG->ball->pass->weight->skill, -1.6, 2.) * .5
                   : this->weigh(m, d0, this->pressure(m), p));
    soon = arr;
    tx = m->x;
    tz = m->z;
    for (Num k = 0.; k < 3.; k++) {
      Num d = hypot_(tx - b->x, tz - b->z);
      Num t = ((type == s_lob) ? clamp(d / CFG->ball->pass->air, .85, 2.9)
                               : this->rollT(d, min_(CFG->ball->pass->max, rollV(d, arr, ((type == s_through) ? 0. : 1.))), arr));
      tx = m->x + m->vx * t * .95;
      tz = m->z + m->vz * t * .95;
    } /* إلى القدم البعيدة عن المدافع */
    if (type == s_pass) {
      auto _20 = this->near(m->x, m->z, this->act(1. - p->team), und<Ref<Ent>>());
      Ref<Ent> o = _20->_0;
      Num od = _20->_1;
      if (tr(o) && (od < 3.)) {
        tx += (m->x - o->x) / ({
                Num _21 = od;
                tr(_21) ? _21 : 1.;
              }) *
              .45;
        tz += (m->z - o->z) / ({
                Num _22 = od;
                tr(_22) ? _22 : 1.;
              }) *
              .45;
      }
    }
    if (tr(spot)) {
      tx = spot->x;
      tz = spot->z;
      this->thruRun(m, tx, tz, 2.6);
    } else if (type == s_through) {
      if ((m->run > 0.) && tr(m->runTo)) {
        Num rx = m->runTo[0] - m->x;
        Num rz = m->runTo[1] - m->z;
        Num l = ({
          Num _23 = hypot_(rx, rz);
          tr(_23) ? _23 : 1.;
        });
        Num g = clamp(d0 * .42, 5.5, max_(6., min_(13., l + 2.)));
        tx = m->x + rx / l * g;
        tz = m->z + rz / l * g;
      } else {
        Num g = clamp(d0 * .32, 5., 10.);
        tx += s * g + ({
                        Num _24 = ax;
                        tr(_24) ? _24 : 0.;
                      }) * 2.;
        tz += ({
                Num _25 = az;
                tr(_25) ? _25 : 0.;
              }) *
              3.;
      }
      tx = clamp(tx, -PL + 2.5, PL - 2.5);
      m->run = 2.;
      m->runTo = Arr<Num>({tx, tz});
      m->role = s_run;
      m->call = 0.;
    }
    tx = clamp(tx, -PL + 1., PL - 1.);
    tz = clamp(tz, -PW + .8, PW - .8);
  } else {
    tx = p->x + ax * ideal;
    tz = p->z + az * ideal;
  }
  Num dx = tx - b->x;
  Num dz = tz - b->z;
  Num d = ({
    Num _26 = hypot_(dx, dz);
    tr(_26) ? _26 : 1.;
  }); /* الجسم لا يواجه الهدف: التمريرة أقل دقة وأضعف، كتمريرة الكعب */
  Ref<Turn2> B = CFG->ball->pass->turn;
  Num tw = (((this->state == s_play) && tr(p->i))
                ? max_(0., fabs(angd(atan2_(dx, dz), p->rot)) - B->free) * ((p->sty == s_heel) ? .35 : ((p->sty == s_out) ? .3 : 1.))
                : 0.);
  Num soft = 1. - min_(.3, tw * B->soft); /* الخطأ في الجهة وفي القوة معاً: يكبر مع الضغط والتعب والجري السريع واختلال التوازن */
  Num er = (1.12 - p->pas) * ((this->pressure(p) < 1.6) ? 1. + (1.55 - p->com) * .75 : 1.) *
           (1. + CFG->player->fatigue->pass * (1. - p->stam) + CFG->player->puff->pass * this->gasp(p)) * CFG->ball->pass->err *
           (tr(this->hum(p->team)) ? AST(this->U[p->team]->help)->passErr : 1.) *
           (tr(p->weak) ? 1. + (TUNE->foot->pass - 1.) * (1.7 - p->wf) / .9 : 1.) * (tr(spot) ? .7 : 1.) * (1. + tw * B->err) * ({
             Num _27 = Dict<Num>::make().put(s_heel, 1.45).put(s_out, 1.15).put(s_drive, 1.05)[p->sty];
             tr(_27) ? _27 : 1.;
           }) *
           (1. + (((this->state == s_play) && tr(p->i)) ? this->offBal(p, sE) * CFG->ball->pass->weight->bal + max_(0., p->sp - 5.5) * .07 : 0.));
  Num e = gauss() * er * ((type == s_lob) ? .22 : .16);
  Num hvy = 1. + clamp(gauss() * er * ((type == s_lob) ? .16 : CFG->ball->pass->weight->err), -.22, .22);
  Num c = cos_(e);
  Num n = sin_(e);
  {
    auto _28 = (dx * c - dz * n) / d;
    auto _29 = (dx * n + dz * c) / d;
    dx = _28;
    dz = _29;
  } /* التمريرة لا تخرج من الملعب وحدها: نقطتها داخل الخط، وتصل بسرعة تموت قبله إن لم يلحقها أحد */
  Ref<Inside> IN = CFG->ball->pass->inside;
  Bool keep = Bool((((this->state == s_play) && tr(p->i)) && !tr(thr)) && !(tr(free) && tr(this->hum(p->team))));
  Num cap = 99.;
  Num near = 0.;
  if (tr(keep)) {
    Num ex = b->x + dx * d;
    Num ez = b->z + dz * d;
    Num ix = clamp(ex, -PL + IN->goal, PL - IN->goal);
    Num iz = clamp(ez, -PW + IN->side, PW - IN->side);
    if ((ix != ex) || (iz != ez)) {
      dx = ix - b->x;
      dz = iz - b->z;
      d = ({
        Num _30 = hypot_(dx, dz);
        tr(_30) ? _30 : 1.;
      });
      dx /= d;
      dz /= d;
    }
    Num room = max_(0., this->roomTo(ix, iz, dx, dz) - IN->stop);
    cap = max_(IN->min, sqrt(IN->k * room));
    near = clamp(1. - room / IN->lob, 0., 1.);
  } /* العرضية من الطرف: مقوسة بحسب القدم. اليمنى تلفها إلى يسار الممرر، واليسرى بالعكس. وlow: أرضية سريعة أمام المرمى */
  Bool safe = Bool(tr(keep) && tr(this->hum(p->team))); /* لمستخدم لا يرى الخط: لا تخرج وحدها */
  Ref<Cross> X = CFG->ball->cross;
  Num lx = b->x * s;
  Bool wing =
      Bool(((((((type == s_lob) && tr(p->i)) && !tr(thr)) && (fabs(b->z) > X->wide)) && (lx > X->deep)) && (tx * s > 33.)) && (fabs(tz) < 16.));
  if ((type == s_lob) && (mod == s_low)) {
    Num v = min_(CFG->ball->pass->max, rollV(d, CFG->ball->pass->arrive, und<Num>()) * X->low);
    this->kick(p, dx * v, rnd(0., .8), dz * v, s_pass, m, v / BR * .6, und<Num>());
    this->ball->cross = this->ball->kick;
    return;
  }
  if (tr(thr)) {
    d = min_(d, 24.);
    b->y = 2.;
    auto _31 = loftBall(b, b->x + dx * d, .8, b->z + dz * d, clamp(d / 13., .5, 1.5), -8., und<Num>());
    Num vx = _31[0];
    Num vy = _31[1];
    Num vz = _31[2];
    this->kick(p, vx, vy, vz, s_lob, m, -8., und<Num>());
    return;
  }
  if ((type == s_through) && (tr(spot) ? (spot->k == 2.) : (mod == s_chip))) { /* تهبط قبل نقطة اللقاء ثم تتدحرج إليها */
    Ref<Thru> Q = CFG->ball->thru;
    Num g = d * hvy * (tr(spot) ? Q->land : 1.);
    Num t = (tr(spot) ? this->chipTime(g) : clamp(d / 17., .95, 2.5));
    auto _32 = loftBall(b, b->x + dx * g, BR, b->z + dz * g, t, Q->back, und<Num>());
    Num vx = _32[0];
    Num vy = _32[1];
    Num vz = _32[2];
    p->last_pass = s_chip;
    this->kick(p, vx, vy, vz, s_lob, m, Q->back, und<Num>());
    if (tr(spot) && tr(m)) { this->thruMark(m, tx, tz); }
    return;
  }
  if (type == s_lob) {
    d = clamp(d * (tr(keep) ? 1. + (hvy - 1.) * (1. - near) : hvy), 8., 55.);
    Num bk0 = (tr(wing) ? -X->back : -22.);
    Bool box = Bool((tr(m) && (PL - tx * s < 16.)) && (fabs(tz) < 14.));
    auto _33 = loftIn(b, b->x + dx * d, ((tr(box) && (d > 13.)) ? 1.75 : BR), b->z + dz * d,
                      clamp(d / (tr(wing) ? CFG->ball->cross->air : CFG->ball->pass->air), .85, 2.9), bk0, (tr(wing) ? X->curl * p->side : 0.), safe);
    Num vx = _33[0];
    Num vy = _33[1];
    Num vz = _33[2];
    Num bk = _33[3];
    this->kick(p, vx, vy, vz, s_lob, m, bk, (tr(wing) ? X->curl * p->side : 0.));
    if (tr(wing)) { this->ball->cross = this->ball->kick; }
    return;
  } /* شبه مساعدة: القوة التي ضغطتها تسرّع التمريرة أو تبطئها حول القوة المناسبة */
  Num mix = (((((!tr(free) && tr(m)) && tr(ideal)) && !tr(spot)) && tr(this->hum(p->team))) ? AST(this->U[p->team]->help)->powMix : 0.);
  Num v = min_(CFG->ball->pass->max, rollV(d, (tr(spot) ? spot->arr : min_(cap, (tr(free) ? CFG->ball->pass->free : soon))), (tr(spot) ? 0. : 1.)) *
                                         soft * (((cap < soon) && !tr(spot)) ? min_(1.03, hvy) : hvy) * ((mod == s_power) ? TUNE->passHard : 1.) *
                                         (((mix > 0.) && (mix < 1.)) ? 1. + mix * clamp((ideal - d) / d, -.4, .6) * .45
                                                                     : 1.)); /* النوع نفسه يغيّر الكرة: الكعب قصير وهادئ، والقوية تنزلق فوق العشب،
                                                                                وخارج القدم والملتفة تنحنيان، والرفعة تعبر فوق الساق ثم تتدحرج */
  Ref<Style> ST = CFG->ball->pass->style;
  Str k = p->sty;
  if (((this->state == s_play) && tr(p->i)) && (type == s_pass)) {
    if ((k == s_dink) && (cap > ST->beyond)) {
      Num c0 = d * .72;
      auto _34 = loftIn(b, b->x + dx * c0, BR, b->z + dz * c0, clamp(d / 14., .55, 1.7), -ST->dinkBack, 0., safe);
      Num vx = _34[0];
      Num vy = _34[1];
      Num vz = _34[2];
      Num bk = _34[3];
      p->last_pass = k;
      this->kick(p, vx, vy, vz, s_pass, m, bk, und<Num>());
      return;
    }
    if (((k == s_drive) && (d > ST->low)) && (cap > ST->beyond)) { /* طويلة منخفضة: تطير بارتفاع الصدر ثم تنزلق إلى قدمه */
      Num g = d * ST->lowLand;
      auto _35 = loftIn(b, b->x + dx * g, BR, b->z + dz * g, g / ST->lowAir, -ST->lowBack, 0., safe);
      Num vx = _35[0];
      Num vy = _35[1];
      Num vz = _35[2];
      Num bk = _35[3];
      p->last_pass = s_low;
      this->kick(p, vx, vy, vz, s_pass, m, bk, und<Num>());
      return;
    }
    Num bd = this->bendSide(p, dx, dz, d);
    Num wy = ((k == s_out) ? ST->outSpin * p->side : (((k != s_heel) && tr(bd)) ? ST->curl * bd : 0.));
    Num V = ((k == s_heel) ? min_(v, ST->heelMax) : ((k == s_drive) ? min_(CFG->ball->pass->max, v * 1.04) : v));
    p->last_pass = ({
      Str _36 = k;
      tr(_36) ? _36 : (tr(wy) ? s_curl : s_inside);
    });
    if (tr(wy)) {
      Num e2 = bendAim(b, dx * V, dz * V, wy, d, PSPIN);
      Num c2 = cos_(e2);
      Num n2 = sin_(e2);
      {
        auto _37 = dx * c2 + dz * n2;
        auto _38 = dz * c2 - dx * n2;
        dx = _37;
        dz = _38;
      }
    }
    this->kick(p, dx * V, ((k == s_drive) ? rnd(.9, 1.9) : 0.), dz * V, s_pass, m, V / BR * PSPIN, wy);
    return;
  }
  p->last_pass = type;
  if (tr(spot) && tr(m)) {
    Num ux = dx;
    Num uz = dz;
    if (tr(spot->wy)) {
      Num e2 = bendAim(b, dx * v, dz * v, spot->wy, d, und<Num>());
      Num c2 = cos_(e2);
      Num n2 = sin_(e2);
      ux = dx * c2 + dz * n2;
      uz = dz * c2 - dx * n2;
      p->last_pass = s_bend;
    }
    this->kick(p, ux * v, 0., uz * v, s_pass, m, v / BR * .75, spot->wy);
    this->thruMark(m, tx, tz);
    return;
  }
  this->kick(p, dx * v, 0., dz * v, s_pass, m, v / BR * PSPIN, und<Num>());
}
void init_PassingAI() {}
}  // namespace g
