/* مولّد من @club_link.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
void linkClub() {
  newClub(sE, sE, sE, sE, s_ar);
  Ref<TraitsOf> p = club->men[0];
  Ref<Nation> T = myTeam();
  Ref<NewLeague> L = club->lg;
  bestLine(sE);
  swapLine(p->id, p->id);
  buy(p->id);
  sell(p->id);
  train(p->id);
  scoutLot();
  takeScout(p->id);
  gift();
  fanLv(1.);
  Ref<Settle2> o = settle(({
    auto _o1 = mk<Settle>();
    _o1->my = 0.;
    _o1->opp = 1.;
    _o1->kind = s_league;
    _o1->diff = 1.;
    _o1->men = Arr<Num>({p->id});
    _o1->goals = Arr<Num>({p->id});
    _o1->assists = Arr<Num>({p->id});
    _o1->quit = Bool(false);
    _o1;
  }));
  Arr<Ref<Points>> t = table(L);
  Ref<Nation> c = clubTeam(0., 1., 1.);
  Arr<Num> f = myFx(L);
  okClub(club);
  headed(club);
  club = clubIn(clubOut());
  abilName(p->ab, s_gk);
  price(p);
  xpNeed(p);
  rarity(1.);
  linkMatch(und<Fun<void(Str, Ref<Ev>)>>())->cfg->teams = Arr<Ref<Nation>>({T, c});
}
void init__club_link() {}
}  // namespace g
