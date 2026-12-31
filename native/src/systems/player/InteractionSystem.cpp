/* مولّد من physics/InteractionSystem.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
/* تلامس الكرة مع اللاعبين: القفز والرأس والاعتراض والارتداد*/
Tup<Ref<Ent>, Num> Match::near(Num x, Num z, Arr<Ref<Ent>> list, Ref<Ent> skip) {
  Ref<Ent> b = und<Ref<Ent>>();
  Num bd = 1000000000.;
  {
    auto _1 = list;
    for (size_t _2 = 0; _2 < _1.n(); _2++) {
      Ref<Ent> p = _1.v()[_2];
      if (p == skip) { continue; }
      Num d = hypot_(p->x - x, p->z - z);
      if (d < bd) {
        bd = d;
        b = p;
      }
    }
  }
  return ({
    auto _3 = mk<TupO<Ref<Ent>, Num>>();
    _3->_0 = b;
    _3->_1 = bd;
    _3;
  });
}
Num Match::pressure(Ref<Ent> p) { return this->near(p->x, p->z, this->act(1. - p->team), und<Ref<Ent>>())->_1; }
/* الرأس فقط عند الالتحام أو للتسديد أو للإبعاد؛ غير ذلك ينتظر نزولها إلى صدره أو قدمه*/
Bool Match::wantsHead(Ref<Ent> p) {
  Num s = this->dir[p->team];
  Num x = p->x * s;
  Num near = this->near(p->x, p->z, this->field(1. - p->team), und<Ref<Ent>>())->_1;
  if ((p == this->U[p->team]->ctl) && tr(this->U[p->team]->buf)) { return Bool(true); }
  if (((near < CFG->player->air->pass->press) && (this->ball->lastTeam == p->team)) && tr(this->headTo(p))) {
    return Bool(true);
  } /* مضغوط وزميله حر: يلعبها له برأسه بدل أن ينتظرها */
  return Bool((((near < 1.9) || (((((this->ball->target == p) && (near > 3.2)) && (this->ball->y < 1.95)) && (this->ball->vy < 0.)) &&
                                 (fmod(this->ball->kick + p->id, 3.) == 0.))) ||
               ((x > 36.) && (fabs(p->z) < 11.))) ||
              ((x < -36.) && (near < 5.)));
}
/* يقفز اللاعب قبل وصول الكرة، فيلتقيها رأسه في أعلى نقطة، ويقفز معه منافسه*/
void Match::leap(Num h) {
  this->pathAge += h;
  Ref<Ent> b = this->ball;
  if ((b->y > .3) && tr(this->chase)) { this->fling(b); }
  if ((((b->y < 1.1) && (b->vy <= 0.)) || (b->isShot == b->kick)) || !tr(this->chase)) { return; }
  {
    auto _4 = ({
      Arr<Ref<Ent>> _6({});
      _6.pushA(this->chase[0]);
      _6.pushA(this->chase[1]);
      _6;
    });
    for (size_t _5 = 0; _5 < _4.n(); _5++) {
      Ref<Ent> q = _4.v()[_5];
      if ((((((!tr(q) || !tr(q->i)) || tr(q->an)) || (q->stun > 0.)) || (q->cd > 0.)) || (q->jump == b->kick)) || !tr(this->wantsHead(q))) {
        continue;
      }
      {
        auto _7 = this->path;
        for (size_t _8 = 0; _8 < _7.n(); _8++) {
          Ref<Ent> o = _7.v()[_8];
          Num t = o->t - this->pathAge;
          if (t < .16) { continue; }
          if (t > .3) { break; }
          if (((o->y > 1.4) && (o->y < 2.6)) && (hypot_(o->x - q->x - q->vx * t, o->z - q->z - q->vz * t) < .95)) {
            q->jump = b->kick;
            this->anim(q, 4., und<Num>());
            q->at = max_(0., .3 - t);
            q->mv = ((o->y < CFG->player->air->nod)
                         ? 1.
                         : ((q->x * this->dir[q->team] < -20.) ? 3. : 0.)); /* في مستوى رأسه: نطحة وقدماه على الأرض. قرب مرماه: يقفز ويرفعها بعيداً */
            if (q->mv != 1.) { this->jostle(q); }
            break;
          }
        }
      }
    }
  }
}
/* خصمان يقفزان على الكرة نفسها: كتف بكتف وذراع بذراع، والأقوى يزيح الآخر*/
void Match::jostle(Ref<Ent> q) {
  Ref<Air> A = CFG->duel->air;
  {
    auto _9 = this->chase[1. - q->team];
    for (size_t _10 = 0; _10 < _9.n(); _10++) {
      Ref<Ent> r = _9.v()[_10];
      if (((((!tr(r) || (r == q)) || (r->an != 4.)) || (r->jump != this->ball->kick)) || (r->at > .34)) || ((r->mv != 0.) && (r->mv != 3.))) {
        continue;
      }
      Num dx = r->x - q->x;
      Num dz = r->z - q->z;
      Num d = ({
        Num _11 = hypot_(dx, dz);
        tr(_11) ? _11 : .01;
      });
      if (d > A->room) { continue; }
      Num e = clamp((q->str - r->str) * 1.4 + (q->bal - r->bal) * .8, -.5, .5);
      Num nx = dx / d;
      Num nz = dz / d;
      {
        auto _12 = Arr<Tup<Ref<Ent>, Num, Num>>({({
                                                   auto _14 = mk<TupO<Ref<Ent>, Num, Num>>();
                                                   _14->_0 = q;
                                                   _14->_1 = 1.;
                                                   _14->_2 = .5 - e;
                                                   _14;
                                                 }),
                                                 ({
                                                   auto _15 = mk<TupO<Ref<Ent>, Num, Num>>();
                                                   _15->_0 = r;
                                                   _15->_1 = -1.;
                                                   _15->_2 = .5 + e;
                                                   _15;
                                                 })});
        for (size_t _13 = 0; _13 < _12.n(); _13++) {
          auto _16 = _12.v()[_13];
          Ref<Ent> p = _16->_0;
          Num g = _16->_1;
          Num w = _16->_2;
          p->mv = 5.;
          p->side = ((cos_(p->rot) * nx * g - sin_(p->rot) * nz * g > 0.) ? -1. : 1.);
          p->vx -= nx * g * A->push * w;
          p->vz -= nz * g * A->push * w;
          if (w > .6) { p->jolt = this->t; }
        }
      }
      this->on(s_jostle, ({
                 auto _o18 = mk<Ev>();
                 _o18->p = q;
                 _o18->q = r;
                 _o18;
               }));
      return;
    }
  }
}
/* الكرة القادمة في الهواء: المهاجم أمام المرمى يرتمي برأسه إلى كرة لا تصلها قدمه، ومن سيسدد طائرة يرفع ساقه قبل أن تصل*/
void Match::fling(Ref<Ent> b) {
  Ref<Dive3> D = CFG->player->air->dive;
  Num t0 = b->lastTeam;
  if ((b->isShot == b->kick) || tr(b->owner)) { return; }
  {
    auto _19 = this->act(t0);
    for (size_t _20 = 0; _20 < _19.n(); _20++) {
      Ref<Ent> q = _19.v()[_20];
      if (((((!tr(q->i) || tr(q->an)) || (q->stun > 0.)) || (q->cd > 0.)) || (q == b->last)) || (q->jump == b->kick)) { continue; }
      Num s = this->dir[t0];
      Num dg = hypot_(PL * s - q->x, q->z);
      Ref<Mine> u = this->U[t0];
      Bool hu = Bool(tr(this->hum(t0)) && (q == u->ctl));
      if ((((dg > 30.) || (hypot_(b->x - q->x, b->z - q->z) > 9.)) || (tr(b->flags) && tr(b->flags.has(q->id)))) ||
          (tr(hu) && !(tr(u->buf) && (u->buf->a == s_shoot)))) {
        continue;
      }
      {
        auto _21 = this->path;
        for (size_t _22 = 0; _22 < _21.n(); _22++) {
          Ref<Ent> o = _21.v()[_22];
          Num t = o->t - this->pathAge;
          if (t < .1) { continue; }
          if (t > .3) { break; }
          Num dx = o->x - q->x;
          Num dz = o->z - q->z;
          Num d = hypot_(dx, dz);
          Num e = hypot_(dx - q->vx * t, dz - q->vz * t);
          if ((((((e < .7) && (o->y > .55)) && (o->y < 1.35)) && (t < .17)) && (({
                                                                                  auto _23 = q->vol;
                                                                                  isU(_23) ? und<Num>() : _23->k;
                                                                                }) != b->kick)) &&
              tr(this->wantsVolley(q, b))) {
            q->vol = ({
              auto _o24 = mk<Vol>();
              _o24->k = b->kick;
              _o24->go = Bool(true);
              _o24;
            });
            q->jump = b->kick;
            q->side = this->footFor(q, atan2_(PL * s - q->x, -q->z));
            this->anim(q, 1., q->side);
            q->mv = 6.;
            q->at = max_(0., HIT[6] - t);
            break;
          } /* المقصية: كرة عالية وظهره إلى المرمى ولا أحد ملتصق به */
          Ref<Bike> K = CFG->player->air->bike;
          if (((((((t > .2) && (dg < K->goal)) && (o->y > K->low)) && (o->y < K->high)) && (e < K->near)) && (q->bk != b->kick)) &&
              (cos_(q->rot - atan2_(PL * s - q->x, -q->z)) < K->back)) {
            q->bk = b->kick;
            if ((rand_() > K->try_ * (.3 + q->sho)) || (this->near(q->x, q->z, this->act(1. - t0), und<Ref<Ent>>())->_1 < K->room)) { continue; }
            q->jump = b->kick;
            q->side = ({
              Num _25 = q->foot;
              tr(_25) ? _25 : 1.;
            });
            this->anim(q, 4., q->side);
            q->mv = 4.;
            q->at = .3 - t;
            q->vx = dx / t * .8;
            q->vz = dz / t * .8;
            q->rot = atan2_(PL * s - q->x, -q->z) + M_PI;
            this->on(s_bike, ({
                       auto _26 = mk<Ev>();
                       _26->e_bike = q;
                       _26;
                     }));
            break;
          }
          if ((((((((t > .22) && (dg < D->goal)) && (o->y > D->low)) && (o->y < D->high)) && (e > D->near)) && (d - D->body < D->far)) &&
               (dx * s > -.2)) &&
              (tr(hu) || (q->dh != b->kick))) {
            q->dh = b->kick;
            if (!tr(hu) && (rand_() > D->try_ * (.5 + q->pos))) { break; }
            if (this->near(o->x, o->z, this->act(t0), und<Ref<Ent>>())->_0 != q) { break; }
            q->jump = b->kick;
            this->anim(q, 4., und<Num>());
            q->mv = 2.;
            q->at = .3 - t;
            Num v = min_(D->top, max_(2.5, (d - D->body) / t));
            q->vx = dx / d * v;
            q->vz = dz / d * v;
            q->sp = v;
            q->rot = atan2_(dx, dz);
            this->on(s360_, ({
                       auto _27 = mk<Ev>();
                       _27->e_dive_head = q;
                       _27;
                     }));
            break;
          }
        }
      }
    }
  }
}
/* من يقدر على الطائرة ومن يريدها؟ يقرر مرة واحدة لكل كرة*/
Bool Match::wantsVolley(Ref<Ent> p, Ref<Ent>) {
  Ref<Mine> u = this->U[p->team];
  Bool hu = Bool(tr(this->hum(p->team)) && (p == u->ctl));
  Num d = hypot_(PL * this->dir[p->team] - p->x, p->z);
  if (d > (tr(hu) ? 30. : 17.)) { return Bool(false); }
  if (tr(hu)) { return Bool(!!tr(u->buf) && (u->buf->a == s_shoot)); }
  if (rand_() > .35 + p->sho * .5) {
    p->vol = ({
      auto _o28 = mk<Vol>();
      _o28->k = this->ball->kick;
      _o28->go = Bool(false);
      _o28;
    });
    return Bool(false);
  }
  return Bool(true);
}
void Match::contact() {
  Ref<Ent> b = this->ball;
  Num v = hypot_(b->vx, b->vy, b->vz);
  Ref<Ent> c = und<Ref<Ent>>();
  Num cd = 99.;
  Num hands = (((tr(b->safeG) && (b->safeG->k == b->kick)) && (this->t < b->safeG->t)) ? b->safeG->team : -1.);
  {
    auto _29 = this->pl;
    for (size_t _30 = 0; _30 < _29.n(); _30++) {
      Ref<Ent> p = _29.v()[_30];
      if (tr(p->off) || ((hands >= 0.) && (p->team != hands))) { continue; }
      if (((p->cd > ((b->last == p) ? 0. : CFG->player->control->ready)) || ((p->stun > 0.) && (p->an != 3.))) ||
          (p->an == 2.)) { /* ركلها غيره بعدي: لا أنتظر */
        if (tr(this->body(p)) || tr(this->brush(p, hypot_(b->x - p->x, b->z - p->z), v, .62))) { return; }
        continue;
      }
      Num dx = b->x - p->x;
      Num dz = b->z - p->z;
      Num d = hypot_(dx, dz);
      if (((!tr(p->i) && tr(this->inBox(p, p->team))) && (b->lastTeam != p->team)) || (!tr(p->i) && (b->target == p))) {
        if (tr(this->save(p, dx, dz, d, v)) || tr(this->body(p))) { return; }
        continue;
      }
      if (!tr(p->i) && (p->an == 3.)) { continue; }
      if ((p->an == 4.) && (p->mv == 2.)) {
        if ((((p->at < .42) && (d < CFG->player->air->dive->reach)) && (b->y > .45)) && (b->y < 1.75)) {
          this->header(p);
          return;
        }
        continue;
      }
      if ((p->an == 4.) && (p->mv == 4.)) {
        if (((((p->at > .25) && (p->at < .42)) && (d < 1.05)) && (b->y > 1.)) && (b->y < 2.35)) {
          this->overhead(p);
          return;
        }
        continue;
      }
      if (tr(this->letRun(p))) { continue; }
      Bool tgt = Bool(b->target == p);
      Bool leg = Bool((((!tr(tgt) && (p->team != b->lastTeam)) && (b->kind != s_loose)) && (v > 5.)) && (b->y < .9));
      Num reach = (tr(tgt) ? 1.05 : (tr(leg) ? CFG->player->control->stretch : .8));
      if ((d > reach) || (b->y > 2.45)) { continue; }
      if (((d > CFG->player->control->meet) && (b->y < 1.35)) && ((b->vx - p->vx) * dx + (b->vz - p->vz) * dz < -CFG->player->control->closing * d)) {
        continue;
      } /* ما زالت تقترب: يلمسها بقدمه لا من بعيد. أما الواقفة بقربه فيأخذها فوراً */
      if (b->y > 1.35) {
        if (((p->tried == b->kick) || (v > 24.)) || !tr(this->wantsHead(p))) {
          if (tr(this->body(p))) { return; }
          continue;
        }
        Ref<Air> X = CFG->duel->air;
        Num w = d + rnd(0., .5) - (p->tall * X->height + p->str * X->str) - (((p->an == 4.) && (fabs(p->at - .3) < .14)) ? X->timing : 0.) -
                (((p->ln == s_df) && (p->x * this->dir[p->team] < 0.)) ? p->awr : p->pos) * X->pos;
        if (w < cd) {
          cd = w;
          c = p;
        }
        continue;
      }
      if ((((p->team != b->lastTeam) && !tr(tgt)) && (b->kind != s_loose)) && (v > 5.)) {
        Ref<Instinct> IN = CFG->duel->instinct;
        if ((((this->state == s_play) && ((b->kind == s_pass) || (b->kind == s_lob))) && (({
                                                                                            Num _31 = b->t0;
                                                                                            tr(_31) ? _31 : 0.;
                                                                                          }) < IN->t * (1.7 - p->rea))) &&
            (d > IN->body)) {
          if (((d < IN->late) && tr(leg)) && (p->tried != b->kick)) {
            p->tried = b->kick;
            this->lungeAt(p, dx, dz, 1.);
          }
          continue;
        } /* خرجت للتو: لا يمد ساقه قبل أن يرى التمريرة، ولا تقف إلا إن اصطدمت بجسمه */
        Num cut = ((tr(this->U[p->team]->inp->jock) && (p == this->U[p->team]->ctl)) ? TUNE->jockey->cut : 1.);
        if (p->tried == b->kick) {
          if (tr(this->body(p)) || (tr(leg) && tr(this->brush(p, d, v, CFG->player->control->graze)))) { return; }
          continue;
        }
        Bool shot = Bool(b->isShot == b->kick);
        Bool blk = Bool(tr(shot) && (p->blk == b->kick));
        Bool far = Bool(d > (tr(blk) ? CFG->duel->brave->reach : min_(.8, .62 * cut)));
        if (tr(far) && ((!tr(leg) || (tr(shot) && !tr(blk))) || (tr(p->an) && (p->an != 12.)))) { continue; }
        p->tried = b->kick;
        Num ch =
            (tr(far) ? CFG->player->control->toe : 1.) *
            (tr(blk)
                 ? CFG->duel->brave->stop
                 : (tr(shot) ? .5
                             : cut * clamp(1.15 - v * .034, .3, .95) *
                                   ((tr(this->hum(p->team)) && (p == this->U[p->team]->ctl))
                                        ? CFG->duel->readUser
                                        : ((tr(this->hum(p->team)) || (this->human < 0.)) ? .85 : Arr<Num>({.35, .5, .68, .85})[this->cfg->diff]))));
        if (rand_() > ch) {
          if (tr(this->body(p))) { return; }
          if (!tr(shot) && tr(leg)) {
            if (d < CFG->player->control->graze) {
              this->graze(p);
              return;
            }
            this->lungeAt(p, dx, dz, 2.);
          }
          continue;
        }
        if (tr(shot) || (v > 19.)) {
          this->deflect(p);
          return;
        }
        if (tr(far)) {
          this->lungeAt(p, dx, dz, 2.);
          this->nick(p);
          return;
        }
      } else if ((v > 21.) && !tr(tgt)) {
        if (tr(this->body(p))) { return; }
        continue;
      }
      if (d < cd) {
        cd = d;
        c = p;
      }
    }
  }
  if ((tr(c) && tr(this->cfg->hand)) && tr(this->handball(c, v))) { return; }
  if (!tr(c)) { return; }
  if ((((b->y > 1.35) && (b->vy < 2.)) && (hypot_(b->x - c->x, b->z - c->z) > CFG->player->control->head)) &&
      ((b->vx - c->vx) * (b->x - c->x) + (b->vz - c->vz) * (b->z - c->z) < 0.)) {
    return;
  } /* الرأس ينتظر الكرة حتى تصل إليه */
  if (b->y > 1.35) {
    this->header(c);
  } else if (!tr(this->volley(c, v))) {
    Bool far = Bool(((((((tr(c->i) && (c->team != b->lastTeam)) && (b->kind != s_loose)) && (v > 7.)) && (b->y < .5)) && (cd > .55)) && !tr(c->an)) &&
                    !tr(this->hum(c->team)));
    Num sd = (b->x - c->x) * cos_(c->rot) - (b->z - c->z) * sin_(c->rot);
    this->gain(c, und<Str>(), und<Str>());
    if (tr(far) && (b->owner == c)) {
      this->anim(c, 8., ((sd > 0.) ? -1. : 1.));
      c->mv = 2.;
    }
  }
}
void Match::overhead(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  Ref<Mine> u = this->U[p->team];
  Bool hu = Bool(tr(this->hum(p->team)) && (p == u->ctl));
  Ref<Buf> q = (tr(hu) ? u->buf : und<Ref<Buf>>());
  Num s = this->dir[p->team];
  Num at = p->at;
  Num r = p->rot;
  if ((tr(b->passBy) && (b->passBy->team == p->team)) && (b->passBy != p)) {
    this->stats[p->team]->ok++;
    p->assist = b->passBy;
  }
  p->wound = Bool(true);
  p->rot = atan2_(PL * s - p->x, -p->z);
  this->shoot(p, (tr(q) ? clamp(q->pow, .3, .85) : rnd(.45, .65)),
              (tr(hu) ? ((u->inp->mag > .25) ? u->inp->z : und<Num>()) : rnd(.5, .95) * ((rand_() < .5) ? 1. : -1.)), und<Str>(), s_volley,
              und<Num>());
  p->wound = Bool(false);
  if (tr(hu)) { u->buf = und<Ref<Buf>>(); }
  p->rot = r;
  p->faceT = 0.;
  p->an = 4.;
  p->mv = 4.;
  p->at = at;
}
/* تسديدة طائرة: كرة في الهواء بين الركبة والصدر. ونصف طائرة: يضربها لحظة ارتدادها من العشب. وأمر تسديد منتظر أو مهاجم أمام المرمى*/
Bool Match::volley(Ref<Ent> p, Num v) {
  Ref<Ent> b = this->ball;
  Ref<Mine> u = this->U[p->team];
  Bool hu = Bool(tr(this->hum(p->team)) && (p == u->ctl));
  Ref<Buf> q = (tr(hu) ? u->buf : und<Ref<Buf>>());
  Num s = this->dir[p->team];
  Num d = hypot_(PL * s - p->x, p->z);
  Bool half = Bool((((b->y >= .16) && (b->y < .6)) && (b->vy > .7)) && (this->t - ({
                                                                          Num _32 = b->bt;
                                                                          isU(_32) ? -9. : _32;
                                                                        }) <
                                                                        .24));
  if ((!tr(p->i) || ((tr(b->flags) && tr(b->flags.has(p->id))) && (b->lastTeam == p->team))) || (d > (tr(hu) ? 30. : 17.))) { return Bool(false); }
  if ((b->y < .38) && !tr(half)) {
    return Bool((tr(hu) ? (!!tr(q) && (q->a == s_shoot)) : ((p->sho > .78) && !tr(p->stun))) &&
                ((b->vy < -1.5) || (((b->y < .16) && (b->vy > .7)) && (this->t - ({
                                                                         Num _33 = b->bt;
                                                                         isU(_33) ? -9. : _33;
                                                                       }) <
                                                                       .1))));
  } /* هابطة وقريبة من العشب: ينتظر ارتدادها بدل أن يوقفها */
  if (tr(hu) ? (!tr(q) || (q->a != s_shoot))
             : (((p->stun > 0.) || (({
                                      auto _34 = p->vol;
                                      isU(_34) ? und<Num>() : _34->k;
                                    }) == b->kick))
                    ? (!tr(({
                        auto _35 = p->vol;
                        isU(_35) ? und<Bool>() : _35->go;
                      })) ||
                       (p->stun > 0.))
                    : (rand_() > .35 + p->sho * .5))) {
    return Bool(false);
  }
  if (tr(hu)) { u->buf = und<Ref<Buf>>(); }
  if ((tr(b->passBy) && (b->passBy->team == p->team)) && (b->passBy != p)) {
    this->stats[p->team]->ok++;
    p->assist = b->passBy;
  }
  p->side = this->footFor(p, atan2_(PL * s - p->x, -p->z));
  Num mv = (tr(half) ? 5. : 6.);
  if ((p->an != 1.) || (p->mv != mv)) {
    this->anim(p, 1., p->side);
    p->mv = mv;
  }
  p->at = HIT[mv];
  p->wound = Bool(true);
  Ref<Inp> I_ = u->inp;
  this->shoot(p, (tr(hu) ? clamp(q->pow, .25, .9) : rnd(.4, .65)),
              (tr(hu) ? ((I_->mag > .25) ? I_->z : und<Num>()) : rnd(.5, .95) * ((rand_() < .5) ? 1. : -1.)), und<Str>(),
              (tr(half) ? s_half : s_volley), und<Num>());
  p->wound = Bool(false);
  this->on((tr(half) ? s362_ : s_volley), ({
             auto _36 = mk<Ev>();
             _36->e_half_volley = p;
             _36;
           }));
  return Bool(true);
}
/* لمسة اليد (قاعدة اختيارية): كرة سريعة تصيب الذراع بعيداً عن الجسم. القرار من مكان الكرة لحظة اللمس*/
Bool Match::handball(Ref<Ent> p, Num v) {
  Ref<Ent> b = this->ball;
  if ((((!tr(p->i) || (b->y < .8)) || (b->y > 1.5)) || (v < 9.)) || (b->kind == s_head)) { return Bool(false); }
  Num side = fabs((b->x - p->x) * cos_(p->rot) - (b->z - p->z) * sin_(p->rot));
  if (((side < .4) || (side > .75)) || (rand_() > .55)) { return Bool(false); }
  Num t = 1. - p->team;
  Num s = this->dir[t];
  this->stats[p->team]->foul++;
  this->dead((((p->x * s > 36.) && (fabs(p->z) < 20.15)) ? s_pen : s_freekick), t, clamp(b->x, -51., 51.), clamp(b->z, -33., 33.), ({
               auto _o37 = mk<Info>();
               _o37->foul = Bool(true);
               _o37->hand = Bool(true);
               _o37->card = und<Str>();
               _o37->p = p;
               _o37;
             }));
  return Bool(true);
}
/* الجسم صلب: كرة مسارها يمر من لاعب واقف ترتد عنه، ولو فاتته محاولة قطعها. نفحص المسار كله لا نقطة واحدة، فالكرة السريعة تقطع 40 سم في الخطوة*/
Bool Match::body(Ref<Ent> p) {
  Ref<Control> C = CFG->player->control;
  Ref<Ent> b = this->ball;
  Num up = (((((p->an == 13.) && tr(p->mv)) && (p->at > .15)) && (p->at < .53)) ? .36 * sin_((p->at - .15) / .38 * M_PI) : 0.);
  if ((((((((tr(b->owner) || (b->last == p)) || (p->nut == b->kick)) || (b->y > C->bodyTop + up)) || (b->y < up * .8)) ||
         (((p->an == 9.) || (p->an == 3.)) && ((p->at < .3) || (b->y > .5)))) ||
        (p->an == 2.)) ||
       ((p->an == 13.) && !tr(p->mv))) ||
      (p->an == 7.)) {
    return Bool(false);
  } /* المرميّ على العشب يسدّ الكرة الأرضية فقط */
  Num rx = b->vx - p->vx;
  Num rz = b->vz - p->vz;
  Num r = hypot_(rx, rz);
  if (r < 2.) { return Bool(false); }
  Num ux = rx / r;
  Num uz = rz / r;
  Num dx = b->x - p->x;
  Num dz = b->z - p->z;
  Num along = dx * ux + dz * uz;
  Num side = dx * (-uz) + dz * ux;
  if (((fabs(side) > C->body) || (along < -C->body)) || (along > r / 60.)) { return Bool(false); }
  Num back = sqrt(C->body * C->body - side * side);
  b->x = p->x - uz * side - ux * back;
  b->z = p->z + ux * side - uz * back;
  SetK<Num> flags = ((p->team == b->lastTeam) ? b->flags : und<SetK<Num>>());
  this->deflect(p);
  b->flags = flags;
  if ((!tr(p->an) && (p->stun <= 0.)) && (b->y < .7)) {
    this->anim(p, 8., ((side > 0.) ? -1. : 1.));
    p->mv = 1.;
  }
  return Bool(true);
}
/* يمد ساقه إلى كرة تمر بجانبه*/
void Match::lungeAt(Ref<Ent> p, Num dx, Num dz, Num mv) {
  if ((tr(p->an) && (p->an != 12.)) || (p->sp > 7.5)) { return; }
  this->anim(p, 8., ((dx * cos_(p->rot) - dz * sin_(p->rot) > 0.) ? -1. : 1.));
  p->mv = mv;
}
/* كرة تمر ملاصقة لساق لاعب مشغول (ركل للتو، أو مدّ ساقه): تلمسه ولا تعبره كأنه هواء. نفحص عند أقرب نقطة، ومرة واحدة لكل ركلة*/
Bool Match::brush(Ref<Ent> p, Num d, Num v, Num R) {
  Ref<Ent> b = this->ball;
  if ((((((((((d > R) || (v < 5.)) || (b->y > .6)) || tr(b->owner)) || (b->last == p)) || (b->isShot == b->kick)) || (p->grz == b->kick)) ||
        (p->nut == b->kick)) ||
       (((p->an == 9.) || (p->an == 2.)) || (p->an == 3.))) ||
      ((b->vx - p->vx) * (b->x - p->x) + (b->vz - p->vz) * (b->z - p->z) < -.35 * v * d)) {
    return Bool(false);
  }
  this->graze(p);
  return Bool(true);
}
/* لمسها ولم يمسكها: تبطئ وينحرف مسارها قليلاً، وتبقى لمن كانت له*/
void Match::graze(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  p->grz = b->kick;
  Num side = ((b->vx * (b->z - p->z) - b->vz * (b->x - p->x) > 0.) ? -1. : 1.);
  Num a = side * rnd(.04, .16);
  Num k = rnd(.8, .95);
  Num c = cos_(a) * k;
  Num n = sin_(a) * k;
  Num vx = b->vx;
  b->vx = vx * c + b->vz * n;
  b->vz = b->vz * c - vx * n;
  b->vy = max_(b->vy, 0.) + rnd(0., 1.1);
  b->wx *= .5;
  b->wz *= .5;
  b->wy += side * rnd(5., 25.);
  this->lungeAt(p, b->x - p->x, b->z - p->z, 1.);
  this->path = this->predict();
  this->pathAge = 0.;
  this->tick = 0.;
  this->on(s_graze, ({
             auto _38 = mk<Ev>();
             _38->e_graze = p;
             _38;
           }));
}
/* وصلها برأس قدمه: يقطعها فتصبح حرة وبطيئة أمامه*/
void Match::nick(Ref<Ent> p) {
  Ref<Ent> b = this->ball;
  Num s = this->dir[p->team];
  Num a = atan2_(s, 0.) + rnd(-1., 1.);
  Num v = hypot_(b->vx, b->vz);
  Num w = rnd(2.5, 5.5);
  b->vx = b->vx * .22 + sin_(a) * w;
  b->vz = b->vz * .22 + cos_(a) * w;
  b->vy = rnd(0., .04) * v;
  ({
    auto _39 = b;
    if (auto _m = spinOf(b->vx, b->vz, w / BR * .5, 0.)) _39->merge(*_m);
    _39;
  });
  b->knuck = 0.;
  b->last = p;
  b->lastTeam = p->team;
  b->kind = s_loose;
  b->kick++;
  b->target = und<Ref<Ent>>();
  b->flags = und<SetK<Num>>();
  b->passBy = und<Ref<Ent>>();
  p->cd = .12;
  this->path = this->predict();
  this->pathAge = 0.;
  this->tick = 0.;
  this->on(s_block, nullptr);
}
void Match::deflect(Ref<Ent> p) { /* انعكاس عن الجسم: يعتمد على موضع الاصطدام وسرعة اللاعب */
  Ref<Ent> b = this->ball;
  Num l = ({
    Num _41 = hypot_(b->x - p->x, b->z - p->z);
    tr(_41) ? _41 : 1.;
  });
  Num a = atan2_(b->x - p->x, b->z - p->z) + rnd(-.35, .35);
  Num nx = sin_(a);
  Num nz = cos_(a);
  Bool shot = Bool(b->isShot == b->kick);
  Num fx = b->vx;
  Num fz = b->vz;
  Num rx = b->vx - p->vx;
  Num rz = b->vz - p->vz;
  Num vn = rx * nx + rz * nz;
  Num e = rnd(.35, .55);
  if (vn < 0.) {
    b->vx -= (1. + e) * vn * nx;
    b->vz -= (1. + e) * vn * nz;
  }
  b->vx = b->vx * .72 + p->vx * .2;
  b->vz = b->vz * .72 + p->vz * .2;
  b->vy = fabs(b->vy) * .4 + rnd(.4, 3.2) * min_(1., -vn / 14.);
  b->wx *= .3;
  b->wz *= .3;
  b->wy = rnd(-20., 20.);
  b->knuck = 0.;
  if (tr(shot) && (rand_() < CFG->duel->brave->glance)) {
    Num g = rnd(.35, .6);
    Num w = rnd(5., 10.) * ((b->z < 0.) ? -1. : 1.);
    b->vx = fx * g;
    b->vz = fz * g + w;
    b->vy = rnd(1., 5.);
  } /* تلمس طرف ساقه وتكمل طريقها منحرفة: كثيراً ما تخرج ركنية */
  b->last = p;
  b->lastTeam = p->team;
  b->kind = s_loose;
  b->kick++;
  b->target = und<Ref<Ent>>();
  b->flags = und<SetK<Num>>();
  b->passBy = und<Ref<Ent>>();
  p->cd = .3;
  this->path = this->predict();
  this->on(s_block, nullptr);
}
void init_InteractionSystem() {}
}  // namespace g
