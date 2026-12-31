/* مولّد من @link.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Ref<Match> linkMatch(Fun<void(Str, Ref<Ev>)> on) {
  return Match::make(({
    auto _o1 = mk<MatchCfg>();
    _o1->teams = Arr<Ref<Nation>>({TEAMS[0], TEAMS[1]});
    _o1->human = 0.;
    _o1->diff = 1.;
    _o1->half = 90.;
    _o1->forms = Arr<Str>({sE, sE});
    _o1->cup = Bool(false);
    _o1->shoot = Bool(false);
    _o1->assist = 1.;
    _o1->asw = sE;
    _o1->two = Bool(false);
    _o1->lazy = Bool(false);
    _o1->solo = Bool(false);
    _o1->drill = sE;
    _o1->side = 0.;
    _o1->far = 0.;
    _o1->wet = Bool(false);
    _o1->hand = Bool(false);
    _o1->adv = Bool(false);
    _o1->injuries = Bool(false);
    _o1->coach = Bool(false);
    _o1->on = on;
    _o1;
  }));
}
void init__link() {}
}  // namespace g
