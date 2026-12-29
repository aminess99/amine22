/* مولّد من ai/TeamAI.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* عقل الفريق: ينظم التحديث، ويوزع الهجوم والدفاع على الأنظمة المختصة*/
/* عشر مرات في الثانية: من يذهب إلى الكرة، ومن يملكها. وخمس مرات لكل فريق بالتناوب: الأدوار والمواقع. فتتوزع الحسابات على الإطارات*/
void Match::think(Num h) {
  Ref<Ent> b = this->ball;
  this->tick -= h;
  if (this->tick > 0.) { return; }
  this->tick = .1;
  if (!tr(b->owner)) {
    this->path = this->predict();
    this->pathAge = 0.;
  }
  this->seek();
  this->holder();
  this->turn = 1. - ({
                 Num _1 = this->turn;
                 tr(_1) ? _1 : 0.;
               });
  {
    auto _2 = Arr<Num>({0., 1.});
    for (size_t _3 = 0; _3 < _2.n(); _3++) {
      Num t = _2.v()[_3];
      if (((t == this->turn) || (this->hasT < .15)) || (this->st < .15)) { this->brain(t); }
    }
  }
  if (this->human >= 0.) {
    {
      auto _4 = Arr<Num>({0., 1.});
      for (size_t _5 = 0; _5 < _4.n(); _5++) {
        Num t = _4.v()[_5];
        if (tr(this->hum(t))) { this->autoSwitch(t); }
      }
    }
  }
}
/* ---------- عقل الفريق ----------
     يوزع الأدوار خمس مرات في الثانية: مهاجمون يطلبون الكرة ويهربون خلف الدفاع ويفتحون زوايا التمرير،
     ومدافعون يضغطون ويغطون ويراقبون ويتحركون كخط واحد.*/
void Match::brain(Num t) {
  Ref<Ent> b = this->ball;
  Num s = this->dir[t];
  Ref<Ent> own = b->owner;
  Ref<Ent> c = ({
    Ref<Ent> _6 = own;
    tr(_6) ? _6 : ((tr(b->target) && !tr(b->target->off)) ? b->target : b);
  });
  Arr<Ref<Ent>> all = this->act(t).filter([&](Ref<Ent> p) -> Bool { return Bool(tr(p->i) && (p != c)); });
  Arr<Ref<Ent>> foes = this->act(1. - t);
  if (this->has == t) {
    this->attack(t, s, c, all, foes);
  } else {
    this->defend(t, s, c, all, foes);
  }
}
Bool Match::inBox(Ref<Ent> o, Num t) { return Bool((o->x * this->dir[t] < -36.5) && (fabs(o->z) < 19.8)); }
void init_TeamAI() {}
}  // namespace g
