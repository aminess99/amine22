/* مولّد من gameplay/InjurySystem.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* الإصابات: كدمة تزول بعد قليل، أو إصابة تحتاج تبديلاً. p.hurt: 0 سليم، 1 كدمة، 2 مصاب لا يكمل بسرعته*/
Bool Match::injuries() { return Bool(((this->cfg->injuries != false) && !tr(this->cfg->solo)) && !tr(this->pens)); }
/* التحام: احتمال الأذى من قوة التدخل، ويزيد مع التعب وضعف التوازن*/
void Match::knock(Ref<Ent> p, Num base) {
  if (((!tr(p->i) || tr(p->off)) || (p->hurt == 2.)) || !tr(this->injuries())) { return; }
  Ref<Injury> I_ = CFG->rules->injury;
  Num k = base * (1. + (1. - p->fit) * I_->tired) * (1.75 - p->bal);
  if (rand_() < k) { this->injure(p, (((rand_() < I_->serious * (2. - p->fit)) || tr(p->hurt)) ? 2. : 1.), s_hit); }
}
/* شد عضلي: جري أقصى بلياقة منخفضة. يُستدعى كل خطوة محاكاة*/
void Match::strain(Ref<Ent> p, Num h) {
  if ((p->hurt == 1.) && ((p->hurtT -= h) <= 0.)) {
    p->hurt = 0.;
    this->on(s_healed, ({
               auto _1 = mk<Ev>();
               _1->e_healed = p;
               _1;
             }));
  }
  Ref<Injury> I_ = CFG->rules->injury;
  if (((((p->hurt == 2.) || !tr(p->i)) || (p->sp < I_->sprint)) || (p->fit > I_->fit)) || !tr(this->injuries())) { return; }
  if (rand_() < I_->muscle * (I_->fit - p->fit) * h / this->cfg->half) { this->injure(p, 2., s_muscle); }
}
void Match::injure(Ref<Ent> p, Num lvl, Str why) {
  Ref<Injury> I_ = CFG->rules->injury;
  Num t = p->team;
  p->hurt = lvl;
  p->hurtT = I_->knock;
  Num k = -1.;
  if (lvl == 2.) {
    p->dash = 0.;
    p->stun = max_(p->stun, I_->down);
    this->anim(p, 9., (tr(fmod(p->id, 2.)) ? 1. : -1.));
    p->mv = 5.;
    this->dropBall(p); /* على الأرض يمسك ساقه حتى يخرج أو ينهض */
    this->lost += I_->lost;
    k = this->replace(t, p);
  }
  this->on(s_injury, ({
             auto _o3 = mk<Ev>();
             _o3->team = t;
             _o3->p = p;
             _o3->lvl = lvl;
             _o3->why = why;
             _o3->slot = p->i;
             _o3->back = k;
             _o3;
           }));
}
void Match::dropBall(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  if (b->owner != p) { return; }
  this->free();
  ({
    auto _4 = b;
    _4->kind = s_loose;
    _4->passBy = und<Ref<Ent>>();
    _4->flags = und<SetK<Num>>();
    _4->target = und<Ref<Ent>>();
    _4->vx = p->vx * .7;
    _4->vz = p->vz * .7;
    _4->vy = 0.;
    _4->last = p;
    _4->lastTeam = p->team;
    _4;
  });
  b->kick++;
  this->path = this->predict();
  this->pathAge = 0.;
  this->tick = 0.;
}
/* بديل تلقائي من الخط نفسه يدخل عند أول توقف. المدرب أو اللاعب يستطيع تغييره من شاشة التشكيلة*/
Num Match::replace(Num t, Ref<Ent> p) {
  Arr<Ref<Queue>> q = this->queue[t];
  Ref<Queue> had = q.find([&](Ref<Queue> x) -> Bool { return Bool(x->slot == p->i); });
  if (tr(had)) { return had->k; }
  if ((this->used[t] + q.len() >= SUBS) && tr(q.len())) { q.pop(); }
  if (this->subsLeft(t) < 1.) { return -1.; }
  Num k = -1.;
  Num bv = -1.;
  this->bench[t].each([&](Ref<Ent> b, Num j) -> void {
    if ((tr(b->gone) || (b->ln == s_gk)) || tr(q.some([&](Ref<Queue> x) -> Bool { return Bool(x->k == j); }))) { return; }
    Num v = b->man->ovr + ((b->ln == p->ln) ? 100. : 0.);
    if (v > bv) {
      bv = v;
      k = j;
    }
  });
  return (((k >= 0.) && tr(this->sub(t, p->i, k))) ? k : -1.);
}
void init_InjurySystem() {}
}  // namespace g
