/* مولّد من physics/BallPhysics.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Num ROLL;
Num SKID;
Num GRIP;
Num WET;
Ref<ANT> AN;
Arr<Num> ANLEN;
Arr<Num> SADLEN;
Arr<Num> SIGLEN;
Arr<Num> HIT;
Arr<Num> KLEN;
Arr<Num> SLEN;
NDict<Str> SHOTK;
Arr<Num> FALLEN;
Arr<Num> DIVLEN;
Num bendAim(Ref<Ent> b, Num vx, Num vz, Num wy, Num d, Num top) {
  if (isU(top)) top = .75;
  Ref<Ent> q = ({
    auto _o5 = mk<Ent>();
    _o5->x = 0.;
    _o5->y = BR;
    _o5->z = 0.;
    _o5->vx = vx;
    _o5->vy = 0.;
    _o5->vz = vz;
    _o5->wx = vz / BR * top;
    _o5->wy = wy;
    _o5->wz = -vx / BR * top;
    _o5;
  });
  for (Num i = 0.; ((i < 150.) && (hypot_(q->x, q->z) < d)) && (hypot_(q->vx, q->vz) > 1.); i++) { stepBall(q, 1. / 60., und<Ref<StepBall>>()); }
  return angd(atan2_(vx, vz), atan2_(q->x, q->z));
}
void stepBall(Ref<Ent> b, Num h, Ref<StepBall> hooks) {
  Num n = max_(1., ceil(hypot_(b->vx, b->vy, b->vz) * h / .12));
  Num k = h / n;
  for (Num i = 0.; i < n; i++) {
    Bool air = Bool((b->y > BR + .005) || (b->vy > 0.));
    Num v = hypot_(b->vx, b->vy, b->vz);
    Num wx = b->wx;
    Num wy = b->wy;
    Num wz = b->wz;
    if (v > .02) {
      Num c = min_(.5, (DRAG + ((v < 14.) ? (14. - v) * .0006 : 0.)) * v * k);
      Num m = MAG * k;
      Num vx = b->vx;
      Num vy = b->vy;
      Num vz = b->vz;
      b->vx += -vx * c + (wy * vz - (tr(air) ? wz * vy : 0.)) * m;
      b->vz += -vz * c + ((tr(air) ? wx * vy : 0.) - wy * vx) * m;
      if (tr(air)) { b->vy += -vy * c + (wz * vx - wx * vz) * m; } /* كرة قوية بلا دوران تتذبذب */
      if ((tr(air) && tr(b->knuck)) && (v > 17.)) {
        Num w = sin_(b->x * .55 + b->knuck) * b->knuck2 * k / v;
        b->vx -= vz * w;
        b->vz += vx * w;
      }
    }
    if (tr(air)) {
      b->vy -= GRAV * k;
    } else {
      b->y = BR;
    } /* مرفوعة مليمترات: هي على العشب، وإلا انزلقت بلا احتكاك */
    b->wy *= 1. - .35 * k;
    b->x += b->vx * k;
    b->y += b->vy * k;
    b->z += b->vz * k;
    if (b->y <= BR) {
      b->y = BR;
      Num ux = b->vx + b->wz * BR;
      Num uz = b->vz - b->wx * BR;
      Num u = hypot_(ux, uz);
      if (b->vy < -.9) {
        Num e = clamp(.66 - .012 * (-b->vy), .4, .62);
        Num J = min_(MU * (1. + e) * (-b->vy), .4 * u);
        Num jx = (tr(u) ? -J * ux / u : 0.);
        Num jz = (tr(u) ? -J * uz / u : 0.);
        if (tr(hooks)) { hooks->bounce(); }
        b->vy *= -e;
        b->vx = (b->vx + jx) * .965;
        b->vz = (b->vz + jz) * .965;
        b->wz += 1.5 * jx / BR;
        b->wx -= 1.5 * jz / BR;
        b->wy *= .75;
        b->knuck = 0.;
      } else {
        b->vy = 0.;
        b->knuck = 0.;
        if (u > .12) {
          Num J = min_(SKID * k, .4 * u);
          Num jx = -J * ux / u;
          Num jz = -J * uz / u;
          b->vx += jx;
          b->vz += jz;
          b->wz += 1.5 * jx / BR;
          b->wx -= 1.5 * jz / BR;
        }
        Num q = hypot_(b->vx, b->vz);
        Num d = max_(0., q - (ROLL + ((q < SLOWV) ? (SLOWV - q) * GRIP : 0.)) * k);
        if (q > 0.) {
          b->vx *= d / q;
          b->vz *= d / q;
        }
        if (u <= .12) {
          b->wz = -b->vx / BR;
          b->wx = b->vz / BR;
        }
        b->wy *= 1. - 1.5 * k;
      }
    }
    if (tr(hooks) && tr(hooks->sub(k))) { return; }
  }
}
Arr<Arr<Num>> ROLLT;
void rollTab(Num id) {
  Arr<Num> T = ROLLT[id];
  Num top = ((id > 1.) ? PSPIN : .75);
  Arr<Arr<Num>> S = Arr<Arr<Num>>({});
  for (Num j = 0.; j < 58.; j++) {
    Num v0 = 1.5 + j * .5;
    Ref<Ent> q = ({
      auto _o6 = mk<Ent>();
      _o6->x = 0.;
      _o6->y = BR;
      _o6->z = 0.;
      _o6->vx = 0.;
      _o6->vy = 0.;
      _o6->vz = v0;
      _o6->wx = v0 / BR * top;
      _o6->wy = 0.;
      _o6->wz = 0.;
      _o6;
    });
    Num at = 0.;
    Arr<Num> L = Arr<Num>({});
    for (Num n = 0.; (n < 1200.) && (at <= RD); n++) {
      Num z0 = q->z;
      Num w0 = q->vz;
      stepBall(q, 1. / 60., und<Ref<StepBall>>());
      while (((at <= RD) && (q->z >= at)) && (q->z > z0)) {
        L.push(w0 + (q->vz - w0) * (at - z0) / (q->z - z0));
        at++;
      }
      if (q->vz < .05) { break; }
    }
    while (L.len() <= RD) { L.push(0.); }
    S.push(L);
  }
  for (Num d = 0.; d <= RD; d++) {
    for (Num e = 0.; e < RV; e++) {
      Num ve = e * .5;
      Num v = 30.;
      for (Num j = 0.; j < 58.; j++) {
        if ((S[j][d] >= ve) && (S[j][d] > 0.)) {
          Num a = (tr(j) ? S[j - 1.][d] : 0.);
          v = 1.5 + (tr(j) ? j - 1. : 0.) * .5 + ((tr(j) && (S[j][d] > a)) ? (ve - a) / (S[j][d] - a) * .5 : 0.);
          break;
        }
      }
      T.push(v);
    }
  }
}
Num rollV(Num d, Num ve, Num pass) {
  if (isU(pass)) pass = 0.;
  Num id = WET + pass * 2.;
  Arr<Num> T = ROLLT[id];
  if (!tr(T.len())) { rollTab(id); }
  Num a = min_(RD - .001, max_(0., d));
  Num e = min_(RV - 1.001, max_(0., ve) * 2.);
  Num i = floor(a);
  Num j = floor(e);
  Num u = a - i;
  Num w = e - j;
  Num k = i * RV + j;
  return (T[k] * (1. - w) + T[k + 1.] * w) * (1. - u) + (T[k + RV] * (1. - w) + T[k + RV + 1.] * w) * u;
}
/* يحل اتجاه الركلة بالمحاكاة: كرة بسرعة أفقية v تمر بالنقطة (x, y, z) مع حساب السحب والدوران*/
Arr<Num> aimBall(Ref<Ent> b0, Num x, Num y, Num z, Num v, Num top, Num side) {
  Num dx = x - b0->x;
  Num dz = z - b0->z;
  Num d = ({
    Num _7 = hypot_(dx, dz);
    tr(_7) ? _7 : .1;
  });
  Num fx = dx / d;
  Num fz = dz / d;
  Num t = d / v;
  Num vy = (y - b0->y + GRAV * t * t / 2.) / t;
  Num lat = 0.;
  for (Num i = 0.; i < 7.; i++) {
    Num vx = fx * v - fz * lat;
    Num vz = fz * v + fx * lat;
    Ref<Ent> b = ({
      auto _o8 = mk<Ent>();
      _o8->x = b0->x;
      _o8->y = b0->y;
      _o8->z = b0->z;
      _o8->vx = vx;
      _o8->vy = vy;
      _o8->vz = vz;
      if (auto _m = spinOf(vx, vz, top, side)) _o8->merge(*_m);
      _o8;
    });
    Num T = 0.;
    Num B = 0.;
    Ref<StepBall> H = ({
      auto _o9 = mk<StepBall>();
      _o9->bounce = [&]() -> void { B = 1.; };
      _o9->sub = [&](Num) -> Num { return 0.; };
      _o9;
    });
    while ((T < 4.) && ((b->x - b0->x) * fx + (b->z - b0->z) * fz < d)) {
      stepBall(b, 1. / 90., H);
      T += 1. / 90.;
    }
    Num el = (b->z - b0->z) * fx - (b->x - b0->x) * fz;
    lat -= el / T;
    if (tr(B) && (y < .35)) {
      vy = min_(vy, .5);
    } else {
      vy += clamp((y - b->y) / T, -4., 4.);
    }
    if ((fabs(el) < .02) && (tr(B) || (fabs(y - b->y) < .02))) { break; }
  }
  return Arr<Num>({fx * v - fz * lat, vy, fz * v + fx * lat});
}
/* كرة مرفوعة تهبط عند النقطة بارتفاع y بعد زمن t. side: دوران جانبي يقوّسها، ويُصحَّح الاتجاه حتى تصل إلى النقطة نفسها*/
Arr<Num> loftBall(Ref<Ent> b0, Num x, Num y, Num z, Num t, Num top, Num side) {
  if (isU(side)) side = 0.;
  Num dx = x - b0->x;
  Num dz = z - b0->z;
  Num d = ({
    Num _10 = hypot_(dx, dz);
    tr(_10) ? _10 : .1;
  });
  Num fx = dx / d;
  Num fz = dz / d;
  Num v = d / t * 1.1;
  Num vy = (y - b0->y + GRAV * t * t / 2.) / t;
  Num lat = 0.;
  for (Num i = 0.; i < 8.; i++) {
    Ref<Ent> b = ({
      auto _o11 = mk<Ent>();
      _o11->x = b0->x;
      _o11->y = b0->y;
      _o11->z = b0->z;
      _o11->vx = fx * v - fz * lat;
      _o11->vy = vy;
      _o11->vz = fz * v + fx * lat;
      if (auto _m = spinOf(fx, fz, top, side)) _o11->merge(*_m);
      _o11;
    });
    Num T = 0.;
    Num B = 0.;
    Ref<StepBall> H = ({
      auto _o12 = mk<StepBall>();
      _o12->bounce = [&]() -> void { B = 1.; };
      _o12->sub = [&](Num) -> Num { return B; };
      _o12;
    });
    while (((T < 5.) && !tr(B)) && ((b->vy > 0.) || (b->y > max_(y, BR + .01)))) {
      stepBall(b, 1. / 90., H);
      T += 1. / 90.;
    }
    Num g = (b->x - b0->x) * fx + (b->z - b0->z) * fz;
    v *= clamp(d / ({
                 Num _13 = g;
                 tr(_13) ? _13 : .1;
               }),
               .6, 1.6);
    vy += clamp((t - T) * GRAV / 2., -3., 3.);
    Num el = 0.;
    if (tr(side)) {
      el = (b->z - b0->z) * fx - (b->x - b0->x) * fz;
      lat -= el / T;
    }
    if (((fabs(g - d) < .1) && (fabs(t - T) < .03)) && (fabs(el) < .1)) { break; }
  }
  return Arr<Num>({fx * v - fz * lat, vy, fz * v + fx * lat});
}
/* هل تبقى الكرة داخل الملعب إن لم يلمسها أحد؟ رحلتها كلها حتى تقف*/
Bool staysIn(Ref<Ent> b0, Num vx, Num vy, Num vz, Num top, Num side) {
  Ref<Ent> b = ({
    auto _o14 = mk<Ent>();
    _o14->x = b0->x;
    _o14->y = b0->y;
    _o14->z = b0->z;
    _o14->vx = vx;
    _o14->vy = vy;
    _o14->vz = vz;
    if (auto _m = spinOf(vx, vz, top, side)) _o14->merge(*_m);
    _o14;
  });
  for (Num i = 0.; i < 600.; i++) {
    stepBall(b, 1. / 60., und<Ref<StepBall>>());
    if ((fabs(b->z) > PW) || (fabs(b->x) > PL)) { return Bool(false); }
    if ((b->y < .2) && (hypot_(b->vx, b->vz) < 1.)) { return Bool(true); }
  }
  return Bool(true);
}
/* تمريرة عالية لا تخرج وحدها: إن كانت ستخرج تُلعب أعلى وتنزل أقصر قليلاً. الدوران الخلفي له حد: فوقه تطفو الكرة وتبتعد*/
Arr<Num> loftIn(Ref<Ent> b0, Num x, Num y, Num z, Num t, Num top, Num side, Bool keep) {
  Ref<Stay> S = CFG->ball->pass->stay;
  Arr<Num> v = loftBall(b0, x, y, z, t, top, side);
  Num k = top;
  for (Num i = 1.; (tr(keep) && (i <= S->n)) && !tr(staysIn(b0, v[0], v[1], v[2], k, side)); i++) {
    Num f = 1. - S->short_ * i;
    k = max_(min_(top, -S->back), top - S->spin * i);
    v = loftBall(b0, b0->x + (x - b0->x) * f, y, b0->z + (z - b0->z) * f, min_(S->max, t * (1. + S->air * i)), k, side);
  }
  return Arr<Num>({v[0], v[1], v[2], k});
}
void init_BallPhysics() {
  /* العشب المبلل: الكرة تنزلق وتتدحرج أسرع. يضبطها محرك المباراة قبل كل خطوة*/
  /* ROLL تباطؤ الدحرجة: كرة تنزل من منحدر 1 م تتدحرج نحو 5 م، والمطلوب في ملاعب المحترفين 4 إلى 8*/
  /* GRIP: العشب يمسك الكرة البطيئة أكثر، فتقف ولا تنساب طويلاً. لا يلمس الكرة السريعة*/
  ROLL = 1.2;
  SKID = 3.6;
  GRIP = .07;
  WET = 0.;
  AN = ({
    auto _o1 = mk<ANT>();
    _o1->run = 0.;
    _o1->kick = 1.;
    _o1->slide = 2.;
    _o1->dive = 3.;
    _o1->head = 4.;
    _o1->party = 5.;
    _o1->throwin = 6.;
    _o1->hold = 7.;
    _o1->poke = 8.;
    _o1->fall = 9.;
    _o1->spin = 10.;
    _o1->sad = 11.;
    _o1->cut = 12.;
    _o1->hop = 13.;
    _o1->bump = 14.;
    _o1->knee = 15.;
    _o1->punch = 16.;
    _o1->card = 17.;
    _o1->sig = 18.;
    _o1;
  });
  ANLEN = Arr<Num>({0., .5, .95, 1.25, .7, 99., 99., 99., .4, 1.1, .5, 99., .36, .52, .46, 99., .7, 2.7, 99.});
  /* مدة حركات توقف اللعب: يداه على رأسه، احتجاج، تصفيق، يداه على خصره، يلتقط أنفاسه، يوجّه، يعتذر، يشد جوربه، الحائط*/
  SADLEN = Arr<Num>({99., 1.9, 1.9, 1.9, 3.4, 3.6, 1.8, 1.5, 2.4, 99., 2.5});
  SIGLEN = Arr<Num>({2.1, 2.4, 1.5, 2.2, 1.7, 2.8});
  /* لحظة ملامسة القدم للكرة وطول الحركة: 0 تمريرة بباطن القدم، 1 تسديدة، 2 كرة مرفوعة*/
  /* 6 طائرة، و7 إلى 9 من يدي الحارس: دحرجة ورمية من فوق الكتف وركلة من اليد*/
  /* 10 برأس القدم، 11 بخارجها، 12 رابونا، 13 بالكعب، 14 وهو يسقط، 15 إبعاد تحت الضغط*/
  HIT = Arr<Num>({.13, .2, .18, .13, .12, .15, .16, .36, .4, .5, .14, .18, .19, .13, .19, .15});
  KLEN = Arr<Num>({.44, .64, .58, .46, .42, .52, .62, .85, .9, 1.05, .5, .6, .66, .5, 1.3, .62});
  SLEN = Arr<Num>({.52, .56, .46, .5, .42, .52, .5, .46, .46, .44, .5, .56, .54, .78, .54});
  SHOTK = NDict<Str>::make().put(10., s_toe).put(11., s_out).put(12., s_rabona).put(13., s_heel).put(14., s_fall);
  /* السقوط: 0 إلى 2 عادي، 3 ينهض بسرعة، 4 ينهض ببطء، 5 مصاب يمسك ساقه. والارتماء: 6 عند قدمي المهاجم، 7 ينهض للتصدي الثاني، 8 وهو راجع إلى الوراء*/
  FALLEN = Arr<Num>({1.1, 1.1, 1.1, .85, 2.1, 4.4});
  DIVLEN = Arr<Num>({1.9, 1.25, 1.25, 1.5, 1.5, 1.25, 1.2, .5, 1.4});
  /* سرعة تمريرة أرضية تصل بعد d بسرعة ve. الكرة المضروبة تنزلق أولاً فتفقد سرعتها بسرعة، ثم تتدحرج بهدوء.
     نجرّب الفيزياء نفسها مرة واحدة لكل أرضية ولكل دوران (0 بينية تتدحرج من البداية، 1 تمريرة تنزلق)، ونحفظ الجواب في جدول*/
  ROLLT = Arr<Arr<Num>>({Arr<Num>({}), Arr<Num>({}), Arr<Num>({}), Arr<Num>({})});
}
}  // namespace g
