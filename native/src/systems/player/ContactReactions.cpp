/* مولّد من physics/ContactReactions.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* الجسم الممدود على العشب جسم حقيقي: من يصل إليه يقفز فوقه أو يتعثر به، والمنزلق والحارس المرتمي يقفان عند ساقه ولا يعبرانها*/
/* هل جسمه ممدود الآن؟ منزلق، أو حارس في ارتمائه، أو ساقط*/
Bool Match::isLow(Ref<Ent> k) {
  if (k->an == 2.) { return Bool((k->at > .08) && (k->at < .82)); }
  if (k->an == 7.) { return Bool((k->mv == 3.) && (k->at < 1.8)); }
  if (k->an == 9.) { return Bool(k->at > .15); }
  return Bool(((k->an == 3.) && (k->at > (((k->mv == 6.) || (k->mv == 3.)) ? .1 : .3))) &&
              (k->at < ((k->mv == 7.) ? .3 : ((((k->mv == 1.) || (k->mv == 2.)) || (k->mv == 5.)) ? .9 : 1.5))));
}
/* طول الجسم الممدود من وسطه إلى طرفيه، وهل يمتد إلى الأمام أم إلى الجانب*/
Num Match::lieFore(Ref<Ent> k) { return ((k->an == 2.) ? .95 : ((k->an == 9.) ? .55 : (((k->an == 3.) && (k->mv == 6.)) ? .7 : .75))); }
Num Match::lieBack(Ref<Ent> k) { return ((k->an == 2.) ? .25 : ((k->an == 9.) ? .6 : .7)); }
Bool Match::lieAhead(Ref<Ent> k) { return Bool(((k->an == 2.) || (k->an == 9.)) || ((k->an == 3.) && (k->mv == 6.))); }
void Match::tumble(Num h) {
  Ref<Low> C = CFG->player->contact->low;
  Ref<Ent> b = this->ball;
  {
    auto _1 = this->pl;
    for (size_t _2 = 0; _2 < _1.n(); _2++) {
      Ref<Ent> k = _1.v()[_2];
      if (tr(k->off) || !tr(this->isLow(k))) { continue; }
      Bool fw = this->lieAhead(k);
      Num sd = ((k->side > 0.) ? -1. : 1.);
      Num ax = (tr(fw) ? sin_(k->rot) : cos_(k->rot) * sd);
      Num az = (tr(fw) ? cos_(k->rot) : -sin_(k->rot) * sd);
      Num f = this->lieFore(k);
      Num r = this->lieBack(k);
      {
        auto _3 = this->pl;
        for (size_t _4 = 0; _4 < _3.n(); _4++) {
          Ref<Ent> q = _3.v()[_4];
          if (((((((q == k) || tr(q->off)) || tr(this->isLow(q))) || (q->an == 3.)) || (q->an == 9.)) || (q->an == 2.)) || (q->an == 7.)) {
            continue;
          }
          Num dx = q->x - k->x;
          Num dz = q->z - k->z;
          if (dx * dx + dz * dz > 9.) { continue; }
          Num u = clamp(dx * ax + dz * az, -r, f);
          Num ex = dx - ax * u;
          Num ez = dz - az * u;
          Num d = ({
            Num _5 = hypot_(ex, ez);
            tr(_5) ? _5 : .01;
          });
          Num nx = ex / d;
          Num nz = ez / d;
          Num rv = (q->vx - k->vx) * nx + (q->vz - k->vz) * nz;
          Bool up = Bool((q->an == 13.) && (q->at < C->air));
          Bool busy = Bool(((k->an == 2.) && !tr(k->slid)) && (b->owner == q));
              /* تدخل على كرته هو: يحكم عليه slideHit */ /* يراه أمامه: يقفز في وقته */
          if ((((((!tr(up) && !tr(busy)) && (d > C->r)) && (rv < -1.5)) && (q->sp > C->run)) && (!tr(q->an) || (q->an == 12.))) && (q->stun <= 0.)) {
            Num t = (d - C->r) / (-rv);
            Num px = dx + (q->vx - k->vx) * (t + .1);
            Num pz = dz + (q->vz - k->vz) * (t + .1);
            Num w = clamp(px * ax + pz * az, -r, f);
            if (((t < C->see) && (hypot_(px - ax * w, pz - az * w) < C->r)) && (q->lowT != k->id)) {
              q->lowT = k->id;
              q->lowAt = this->t;
              if (rand_() < clamp(C->hop + (q->rea + q->bal - 1.5) * C->skill, .2, .97)) {
                this->anim(q, 13., und<Num>());
                this->on(s_hop, ({
                           auto _6 = mk<Ev>();
                           _6->e_hop = q;
                           _6;
                         }));
                continue;
              }
            }
          }
          if ((q->lowT == k->id) && (this->t - q->lowAt > 1.2)) { q->lowT = -1.; }
          if (tr(up) || (d >= C->r)) { continue; } /* لمسه: يتباعدان، والممدود يفقد اندفاعه */
          Num out = min_(C->r - d, C->push * h);
          q->x += nx * out;
          q->z += nz * out;
          Num kn = k->vx * nx + k->vz * nz;
          if (kn > 0.) {
            Num s = min_(1., C->stop * h);
            k->vx -= nx * kn * s;
            k->vz -= nz * kn * s;
          }
          Num vn = q->vx * nx + q->vz * nz;
          if (vn < 0.) {
            q->vx -= nx * vn * .8;
            q->vz -= nz * vn * .8;
          }
          if ((tr(busy) || (rv > -C->trip)) || (q->lowHit > this->t - 1.2)) { continue; }
          q->lowHit = this->t;
          q->jolt = this->t;
          q->tripAt = this->t;
          this->trips(q, k, -rv);
        }
      }
    }
  }
}
/* تعثر بجسم على العشب: خطوات متعثرة، وإن كان سريعاً سقط. من يركل الآن يكمل ركلته ثم يتعثر*/
void Match::trips(Ref<Ent> q, Ref<Ent> k, Num v) {
  Ref<Low> C = CFG->player->contact->low;
  if ((((tr(q->an) && (q->an != 12.)) || (q->stun > 0.)) || !tr(q->i)) || (q->sp < 1.2)) { return; }
  q->tripAt = -9.;
  Num hard = v + (.75 - q->bal) * C->bal;
  if (hard > C->fall) {
    this->drop(q, k);
    this->downed(q, .9);
  } else {
    this->anim(q, 14., ((rand_() < .5) ? 1. : -1.));
    q->mv = 5.;
    q->stun = CFG->duel->stumble->stun;
  }
  this->on(s_stumble, ({
             auto _o8 = mk<Ev>();
             _o8->p = q;
             _o8->down = Bool(hard > C->fall);
             _o8;
           }));
}
/* ساق تركل أو تمتد: لا تعبر جسم من يقف أمامها. مسافة أكبر قليلاً ما دامت مرفوعة*/
Num Match::legRoom(Ref<Ent> p, Num dx, Num dz, Num d) {
  Ref<Contact> C = CFG->player->contact;
  if ((p->an == 1.) ? (p->at > C->legT) : (p->an != 8.)) { return 0.; }
  return (((dx * sin_(p->rot) + dz * cos_(p->rot)) / d > .35) ? C->leg : 0.);
}
void init_ContactReactions() {}
}  // namespace g
