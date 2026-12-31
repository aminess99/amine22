/* مولّد من sim.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Ref<Sim> sim;
void Sim::store() {
  for (Num i = 0.; i < 23.; i++) {
    Ref<Ent> p = ({
      Ref<Ent> _6 = ::g::m->pl[i];
      tr(_6) ? _6 : ::g::m->ref;
    });
    Ref<TA> a = this->A[i];
    a->p = p;
    a->x = p->x;
    a->z = p->z;
    a->rot = p->rot;
    a->ph = p->ph;
    a->sp = p->sp;
    a->an = p->an;
    a->at = p->at;
    a->off = p->off;
  }
  Ref<Ent> b = ::g::m->ball;
  Ref<Ba> a = this->ba;
  a->x = b->x;
  a->y = b->y;
  a->z = b->z;
}
/* يعيد عدد الخطوات التي حُسبت. each تُنادى بعد كل خطوة*/
Num Sim::run(Num h, Fun<Bool(Num)> each) {
  Num S = TUNE->sim->step;
  if (this->m != ::g::m) {
    this->m = ::g::m;
    this->acc = 0.;
    this->store();
  }
  this->acc = min_(this->acc + h, S * TUNE->sim->max);
  Num n = 0.;
  while (this->acc >= S - .000001) {
    this->acc -= S;
    this->store();
    ::g::m->step(S);
    n++;
    if (tr(each) && (each(S) == false)) {
      this->acc = 0.;
      break;
    }
  }
  this->n += n;
  this->k = clamp(this->acc / S, 0., 1.);
  return n;
}
/* ما يُرسم الآن*/
Ref<Ent> Sim::view(Bool raw) {
  Num k = (tr(raw) ? 1. : this->k);
  for (Num i = 0.; i < 23.; i++) {
    Ref<Ent> p = ({
      Ref<Ent> _7 = ::g::m->pl[i];
      tr(_7) ? _7 : ::g::m->ref;
    });
    Ref<TA> a = this->A[i];
    Ref<MmWish2> v = this->vw[i];
    v->id = p->id;
    v->team = p->team;
    v->i = p->i;
    v->off = p->off;
    v->ref = p->ref;
    v->side = p->side;
    v->an = p->an;
    v->at = p->at;
    v->mv = p->mv;
    v->kd = p->kd;
    v->call = ((p->i == 0.) ? (((p->setT > 0.) || (tr(::g::m->online) && (p->call > 0.))) ? 1. : 0.) : p->call);
    v->gd = p->gd;
    v->look = p->look;
    v->wx = p->wx;
    v->wz = p->wz;
    v->ws = p->ws;
    v->dy = (tr(p->dive) ? p->dive->y : 1.);
    v->dk = (tr(p->dive) ? ({
      Num _8 = p->dive->k;
      tr(_8) ? _8 : 0.;
    })
                         : 0.);
    v->x = p->x;
    v->z = p->z;
    v->vx = p->vx;
    v->vz = p->vz;
    v->cd = p->cd;
    v->stun = p->stun;
    v->foot = p->foot;
    v->ph = p->ph;
    v->sp = p->sp;
    v->rot = p->rot;
    v->lean = p->lean;
    v->tf = (tr(p->roll) ? p->tf : und<Num>());
    v->roll = p->roll;
    if ((((k >= 1.) || (a->p != p)) || (a->off != p->off)) || (fabs(a->x - p->x) + fabs(a->z - p->z) > 1.2)) { continue; }
    v->x = a->x + (p->x - a->x) * k;
    v->z = a->z + (p->z - a->z) * k;
    v->ph = a->ph + (p->ph - a->ph) * k;
    v->sp = a->sp + (p->sp - a->sp) * k;
    v->rot = a->rot + angd(p->rot, a->rot) * k;
    if ((a->an == p->an) && (p->at >= a->at)) { v->at = a->at + (p->at - a->at) * k; }
  }
  Ref<Ent> b = ::g::m->ball;
  Ref<Ba> a = this->ba;
  Ref<Ent> v = this->vb;
  v->copy(*b);
  if ((k < 1.) && (fabs(a->x - b->x) + fabs(a->z - b->z) + fabs(a->y - b->y) < 2.5)) {
    v->x = a->x + (b->x - a->x) * k;
    v->y = a->y + (b->y - a->y) * k;
    v->z = a->z + (b->z - a->z) * k;
  }
  return v;
}
Ref<MmWish2> Sim::at(Ref<MmWish2> p) {
  Ref<MmWish2> v = this->vw[p->id];
  return ((tr(v) && (this->m == ::g::m)) ? v : p);
}
void init_sim() {
  /* خطوة ثابتة 1/60 للفيزياء، ورسم منعّم بين آخر خطوتين: الحركة نفسها على شاشة 30 أو 60 أو 120 إطاراً*/
  sim = ({
    auto _o1 = mk<Sim>();
    _o1->acc = 0.;
    _o1->k = 1.;
    _o1->n = 0.;
    _o1->m = und<Ref<Match>>();
    _o1->A = gen<Ref<TA>>(23., []() -> Ref<TA> {
      return ({
        auto _o2 = mk<TA>();
        _o2;
      });
    });
    _o1->vw = gen<Ref<MmWish2>>(23., []() -> Ref<MmWish2> {
      return ({
        auto _o3 = mk<MmWish2>();
        _o3;
      });
    });
    _o1->ba = ({
      auto _o4 = mk<Ba>();
      _o4->x = 0.;
      _o4->y = 0.;
      _o4->z = 0.;
      _o4;
    });
    _o1->vb = ({
      auto _o5 = mk<Ent>();
      _o5->x = 0.;
      _o5->y = 0.;
      _o5->z = 0.;
      _o5;
    });
    _o1;
  });
}
}  // namespace g
