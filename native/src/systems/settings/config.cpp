/* مولّد من config.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Ref<CFGT> CFG;
Arr<Ref<Diff>> DIFF;
void init_config() {
  /* مولّد من config/*.json. لا تعدّله هنا: عدّل ملفات JSON ثم شغّل node tools/football/config.cjs*/
  CFG = ({
    auto _o1 = mk<CFGT>();
    _o1->ball = ({
      auto _o2 = mk<Ball>();
      _o2->pass = ({
        auto _o3 = mk<Pass>();
        _o3->oneTouch = .2;
        _o3->err = 1.;
        _o3->max = 25.;
        _o3->arrive = 10.6;
        _o3->weight = ({
          auto _o4 = mk<Weight>();
          _o4->near = 9.;
          _o4->far = 11.;
          _o4->from = 6.;
          _o4->over = 18.;
          _o4->press = 2.2;
          _o4->tight = 3.;
          _o4->open = 6.;
          _o4->calm = .8;
          _o4->run = .9;
          _o4->err = .24;
          _o4->bal = .6;
          _o4->skill = 9.;
          _o4->mid = .77;
          _o4->swing = .9;
          _o4;
        });
        _o3->air = 15.8;
        _o3->through = 7.;
        _o3->pressed = 1.25;
        _o3->turn = ({
          auto _o5 = mk<Turn2>();
          _o5->free = 1.;
          _o5->wait = .03;
          _o5->max = .06;
          _o5->err = .7;
          _o5->soft = .13;
          _o5->risk = .03;
          _o5->near = .64;
          _o5->step = .22;
          _o5->stepMax = .11;
          _o5;
        });
        _o3->style = ({
          auto _o6 = mk<Style>();
          _o6->skill = .72;
          _o6->heel = 2.3;
          _o6->heelOdds = .3;
          _o6->heelFar = 14.;
          _o6->heelMax = 11.5;
          _o6->outFar = 16.;
          _o6->outSpin = 30.;
          _o6->dinkFar = 21.;
          _o6->drive = 21.;
          _o6->curl = 70.;
          _o6->curlMin = 11.;
          _o6->curlMax = 32.;
          _o6->curlNear = 3.4;
          _o6->curlSkill = .76;
          _o6;
        });
        _o3;
      });
      _o2->thru = ({
        auto _o7 = mk<Thru>();
        _o7->tries = 5.;
        _o7->look = .12;
        _o7->deep = .06;
        _o7->behind = 1.2;
        _o7->fast = 8.5;
        _o7->slow = 3.5;
        _o7->early = .05;
        _o7->curlMin = 10.;
        _o7->curlSkill = .72;
        _o7->chipMin = 13.;
        _o7->chipSkill = .7;
        _o7->curl = 160.;
        _o7->wait = .9;
        _o7->away = .5;
        _o7->clear = .5;
        _o7->gap = 2.8;
        _o7->curlCost = .1;
        _o7->chipCost = .9;
        _o7->sweep = .08;
        _o7->flee = .15;
        _o7->keep = 7.;
        _o7->land = .72;
        _o7->bounce = .68;
        _o7->back = -8.;
        _o7->over = 1.9;
        _o7->react = .34;
        _o7->air = 12.5;
        _o7->up = .95;
        _o7->soon = .15;
        _o7->turn = 1.6;
        _o7->idle = 1.6;
        _o7->safe = .35;
        _o7->risk = 4.;
        _o7->grab = 2.2;
        _o7->jog = 4.4;
        _o7->hold = 2.6;
        _o7->reach = 1.3;
        _o7->let = 1.6;
        _o7->near = 30.;
        _o7->goal = 3.5;
        _o7->flow = 1.2;
        _o7->body = .55;
        _o7->cue = Arr<Num>({.22, .4});
        _o7->cueWorth = .16;
        _o7;
      });
      _o2->shot = ({
        auto _o8 = mk<Shot>();
        _o8->err = .98;
        _o8->style = Dict<Ref<Style2>>::make()
                         .put(s_toe, ({
                                auto _o9 = mk<Style2>();
                                _o9->v = .95;
                                _o9->err = 1.08;
                                _o9->near = 1.7;
                                _o9->far = 16.;
                                _o9->try_ = .45;
                                _o9;
                              }))
                         .put(s_out, ({
                                auto _o10 = mk<Style2>();
                                _o10->v = .97;
                                _o10->err = 1.06;
                                _o10->sho = .74;
                                _o10->try_ = .5;
                                _o10->side = 46.;
                                _o10;
                              }))
                         .put(s_rabona, ({
                                auto _o11 = mk<Style2>();
                                _o11->v = .82;
                                _o11->err = 1.2;
                                _o11->dri = .78;
                                _o11->wf = .75;
                                _o11->sp = 5.;
                                _o11->room = 1.8;
                                _o11->try_ = .7;
                                _o11;
                              }))
                         .put(s_heel, ({
                                auto _o12 = mk<Style2>();
                                _o12->v = .66;
                                _o12->err = 1.15;
                                _o12->turn = 2.2;
                                _o12->far = 14.;
                                _o12;
                              }))
                         .put(s_fall, ({
                                auto _o13 = mk<Style2>();
                                _o13->v = .96;
                                _o13->err = 1.04;
                                _o13->bal = .36;
                                _o13->try_ = .75;
                                _o13->stun = .95;
                                _o13;
                              }));
        _o8->bal = ({
          auto _o14 = mk<Bal>();
          _o14->sway = .22;
          _o14->jolt = .7;
          _o14->time = .6;
          _o14->gap = .6;
          _o14;
        });
        _o8->base = 17.5;
        _o8->power = 18.;
        _o8->head = 13.;
        _o8->headPower = 5.;
        _o8->volley = ({
          auto _o15 = mk<Shots>();
          _o15->v = 1.04;
          _o15->err = 1.45;
          _o15;
        });
        _o8->half = ({
          auto _o16 = mk<Shots>();
          _o16->v = 1.09;
          _o16->err = 1.3;
          _o16;
        });
        _o8->first = ({
          auto _o17 = mk<First>();
          _o17->v = 1.05;
          _o17->err = 1.14;
          _o17;
        });
        _o8->contact = ({
          auto _o18 = mk<Contact2>();
          _o18->side = 9.;
          _o18->top = 8.;
          _o18->loss = .05;
          _o18;
        });
        _o8;
      });
      _o2->cross = ({
        auto _o19 = mk<Cross>();
        _o19->air = 17.5;
        _o19->curl = 46.;
        _o19->wide = 13.;
        _o19->deep = 24.;
        _o19->low = 1.25;
        _o19;
      });
      _o2->clear = ({
        auto _o20 = mk<Clear>();
        _o20->min = 30.;
        _o20->max = 46.;
        _o20->t = 2.3;
        _o20->near = 3.4;
        _o20;
      });
      _o2->net = ({
        auto _o21 = mk<Net>();
        _o21->depth = 2.05;
        _o21->give = .16;
        _o21->stiff = 900.;
        _o21->damp = 9.;
        _o21->back = 26.;
        _o21->slow = 7.;
        _o21->rub = 5.;
        _o21->max = .85;
        _o21;
      });
      _o2->decide = ({
        auto _o22 = mk<Decide>();
        _o22->shot = 1.;
        _o22->far = 19.;
        _o22->farCost = .007;
        _o22->pass = 1.;
        _o22->risk = .8;
        _o22->trust = ({
          auto _o23 = mk<Trust>();
          _o23->pass = .4;
          _o23->lob = .9;
          _o23->through = .74;
          _o23;
        });
        _o22->swap = .04;
        _o22->rush = ({
          auto _o24 = mk<Rush>();
          _o24->time = 9.;
          _o24->other = .5;
          _o24->trust = .8;
          _o24->far = .8;
          _o24->fwd = .003;
          _o24;
        });
        _o22->giveGo = .65;
        _o22->noise = .055;
        _o22->min = .075;
        _o22->face = 1.;
        _o22->keep = .2;
        _o22->early = .03;
        _o22;
      });
      _o2;
    });
    _o1->difficulty = Arr<Ref<Diff>>({({
                                        auto _o25 = mk<Diff>();
                                        _o25->n = s217_;
                                        _o25->spd = .9;
                                        _o25->react = .42;
                                        _o25->read = .45;
                                        _o25->tack = .45;
                                        _o25->think = 1.7;
                                        _o25->err = 1.7;
                                        _o25->press = 3.2;
                                        _o25->loose = 2.;
                                        _o25;
                                      }),
                                      ({
                                        auto _o26 = mk<Diff>();
                                        _o26->n = s218_;
                                        _o26->spd = .96;
                                        _o26->react = .35;
                                        _o26->read = .7;
                                        _o26->tack = .65;
                                        _o26->think = 1.4;
                                        _o26->err = 1.4;
                                        _o26->press = 2.3;
                                        _o26->loose = 1.65;
                                        _o26;
                                      }),
                                      ({
                                        auto _o27 = mk<Diff>();
                                        _o27->n = s219_;
                                        _o27->spd = 1.;
                                        _o27->react = .25;
                                        _o27->read = 1.;
                                        _o27->tack = 1.;
                                        _o27->think = 1.;
                                        _o27->err = 1.;
                                        _o27->press = 1.4;
                                        _o27->loose = 1.15;
                                        _o27;
                                      }),
                                      ({
                                        auto _o28 = mk<Diff>();
                                        _o28->n = s220_;
                                        _o28->spd = 1.035;
                                        _o28->react = .17;
                                        _o28->read = 1.12;
                                        _o28->tack = 1.25;
                                        _o28->think = .75;
                                        _o28->err = .8;
                                        _o28->press = 1.;
                                        _o28->loose = 1.;
                                        _o28;
                                      })});
    _o1->duel = ({
      auto _o29 = mk<Duel>();
      _o29->patient = .5;
      _o29->instinct = ({
        auto _o30 = mk<Instinct>();
        _o30->t = .2;
        _o30->body = .4;
        _o30->late = .8;
        _o30;
      });
      _o29->tight = ({
        auto _o31 = mk<Tight>();
        _o31->gap = .6;
        _o31->k = 2.2;
        _o31->min = .4;
        _o31->max = 2.;
        _o31;
      });
      _o29->weights = ({
        auto _o32 = mk<Weights>();
        _o32->def = 1.15;
        _o32->str = 1.35;
        _o32->bal = 1.;
        _o32->speed = .35;
        _o32->timing = .7;
        _o32->angle = .9;
        _o32->tired = .4;
        _o32->body = .5;
        _o32;
      });
      _o29->stand = .3;
      _o29->slide = .55;
      _o29->rate = 1.9;
      _o29->readUser = 1.;
      _o29->rateUser = .9;
      _o29->ratePress = 2.5;
      _o29->rateJockey = 1.2;
      _o29->contain = ({
        auto _o33 = mk<Contain>();
        _o33->per = 8.;
        _o33->min = .16;
        _o33->max = .75;
        _o33->gap = 1.35;
        _o33->sprint = 5.;
        _o33;
      });
      _o29->front = ({
        auto _o34 = mk<Front>();
        _o34->sprint = 5.2;
        _o34->k = .55;
        _o34->max = 2.6;
        _o34->turn = .75;
        _o34;
      });
      _o29->foul = ({
        auto _o35 = mk<Foul>();
        _o35->back = .75;
        _o35->side = .22;
        _o35->near = 1.05;
        _o35->reach = .85;
        _o35;
      });
      _o29->shoulder = ({
        auto _o36 = mk<Shoulder>();
        _o36->min = 5.;
        _o36->str = .55;
        _o36->lose = .45;
        _o36->foul = .95;
        _o36;
      });
      _o29->battle = ({
        auto _o37 = mk<Battle>();
        _o37->win = 3.2;
        _o37->reach = 1.08;
        _o37->from = 2.6;
        _o37->ball = 2.2;
        _o37->push = 19.;
        _o37->str = 1.6;
        _o37->bal = .9;
        _o37->mass = .012;
        _o37->stam = .3;
        _o37->owner = .06;
        _o37->slow = 2.8;
        _o37->jolt = 11.;
        _o37;
      });
      _o29->pull = ({
        auto _o38 = mk<Pull>();
        _o38->from = 4.2;
        _o38->rate = .9;
        _o38->t = .5;
        _o38->rest = 6.;
        _o38->hold = .55;
        _o38->foul = .05;
        _o38;
      });
      _o29->stumble = ({
        auto _o39 = mk<Stumble>();
        _o39->min = 11.3;
        _o39->fall = 14.;
        _o39->bal = 2.4;
        _o39->stun = .55;
        _o39;
      });
      _o29->lunge = ({
        auto _o40 = mk<Lunge>();
        _o40->keep = .45;
        _o40->acc = 13.;
        _o40;
      });
      _o29->brave = ({
        auto _o41 = mk<Brave>();
        _o41->far = 6.5;
        _o41->side = 1.7;
        _o41->base = .22;
        _o41->awr = .55;
        _o41->reach = .95;
        _o41->stop = .6;
        _o41->glance = .6;
        _o41->slide = ({
          auto _o42 = mk<Slide>();
          _o42->try_ = .55;
          _o42->far = 1.9;
          _o42->max = 5.;
          _o42->side = 2.5;
          _o42->v = 5.6;
          _o42;
        });
        _o41;
      });
      _o29->air = ({
        auto _o43 = mk<Air>();
        _o43->height = .035;
        _o43->str = .4;
        _o43->timing = .5;
        _o43->pos = .35;
        _o43->room = 1.25;
        _o43->push = 1.1;
        _o43;
      });
      _o29->rise = ({
        auto _o44 = mk<Rise>();
        _o44->slow = .38;
        _o44->near = 8.;
        _o44->quick = .45;
        _o44->stun = .7;
        _o44->foul = .6;
        _o44;
      });
      _o29;
    });
    _o1->keeper = ({
      auto _o45 = mk<Keeper>();
      _o45->react = .25;
      _o45->reactRange = .1;
      _o45->reactSkill = .25;
      _o45->see = .95;
      _o45->screen = .5;
      _o45->skill = 1.7;
      _o45->dive = ({
        auto _o46 = mk<Dive2>();
        _o46->from = .7;
        _o46->base = 4.4;
        _o46->gk = 1.7;
        _o46;
      });
      _o45->reach = ({
        auto _o47 = mk<Reach>();
        _o47->stand = .85;
        _o47->dive = .45;
        _o47->front = .42;
        _o47;
      });
      _o45->save = ({
        auto _o48 = mk<Save>();
        _o48->base = 1.12;
        _o48->speed = .0125;
        _o48->wide = .22;
        _o48->fly = .1;
        _o48->far = .5;
        _o48->gk = .8;
        _o48->from = .55;
        _o48->time = .3;
        _o48->max = .14;
        _o48;
      });
      _o45->touch = ({
        auto _o49 = mk<Touch2>();
        _o49->late = .46;
        _o49->chest = .3;
        _o49->stand = .72;
        _o49->dive = .28;
        _o49->keep = Arr<Num>({.45, .8});
        _o49->side = Arr<Num>({.8, 4.});
        _o49;
      });
      _o45->out = ({
        auto _o50 = mk<Out>();
        _o50->close = 11.;
        _o50->gap = 2.3;
        _o50->most = 5.5;
        _o50->k = .13;
        _o50->min = .7;
        _o50->max = 9.;
        _o50->shot = 38.;
        _o50->near = .9;
        _o50->slope = .035;
        _o50;
      });
      _o45->back = ({
        auto _o51 = mk<Back>();
        _o51->over = 2.1;
        _o51->line = .35;
        _o51->v = .85;
        _o51->from = .8;
        _o51;
      });
      _o45->feet = ({
        auto _o52 = mk<Feet>();
        _o52->far = 2.6;
        _o52->cost = .14;
        _o52;
      });
      _o45->again = ({
        auto _o53 = mk<Again>();
        _o53->near = 12.;
        _o53->at = .24;
        _o53;
      });
      _o45->sweep = ({
        auto _o54 = mk<Sweep>();
        _o54->margin = .3;
        _o54->far = 17.;
        _o54->bold = 6.;
        _o54;
      });
      _o45->reflex = ({
        auto _o55 = mk<Reflex>();
        _o55->last = .2;
        _o55->beat = 2.6;
        _o55->weak = .35;
        _o55->far = 14.;
        _o55->t = .36;
        _o55->base = .3;
        _o55->rea = 1.4;
        _o55->gk = 1.1;
        _o55->wide = 1.75;
        _o55;
      });
      _o45->cross = ({
        auto _o56 = mk<Cross2>();
        _o56->margin = .3;
        _o56;
      });
      _o45->throw_ = 34.;
      _o45->hold = Arr<Num>({1.1, 2.2});
      _o45->grip = ({
        auto _o57 = mk<Grip>();
        _o57->v = 13.;
        _o57->k = .055;
        _o57->fly = .7;
        _o57;
      });
      _o45->block = ({
        auto _o58 = mk<Block>();
        _o58->bad = .14;
        _o58->gk = .6;
        _o58->fast = .012;
        _o58->a0 = .9;
        _o58->a1 = 1.3;
        _o58->v0 = .36;
        _o58->v1 = .56;
        _o58->rush = 2.2;
        _o58;
      });
      _o45->parry = ({
        auto _o59 = mk<Parry>();
        _o59->p = .85;
        _o59->v = 15.;
        _o59->keep = .36;
        _o59->up = 9.;
        _o59;
      });
      _o45->inside = .55;
      _o45->gather = .16;
      _o45->safe = .45;
      _o45;
    });
    _o1->player = ({
      auto _o60 = mk<Player>();
      _o60->speed = ({
        auto _o61 = mk<Speed>();
        _o61->base = 6.6;
        _o61->pace = 1.9;
        _o61->tired = .12;
        _o61;
      });
      _o60->accel = ({
        auto _o62 = mk<Accel>();
        _o62->user = 17.;
        _o62->ai = 14.5;
        _o62->fade = .58;
        _o62->skill = .35;
        _o62->cut = 27.;
        _o62->root = 22.;
        _o62->heavy = .26;
        _o62->plant0 = .5;
        _o62->plantT = .12;
        _o62->turnFrom = .12;
        _o62->turnUser = 27.;
        _o62->turnAi = 18.;
        _o62->late = ({
          auto _o63 = mk<Late2>();
          _o63->from = 2.4;
          _o63->to = 6.6;
          _o63->user = 1.9;
          _o63->ai = 1.4;
          _o63->skill = 2.2;
          _o63->boost = 2.6;
          _o63;
        });
        _o62->eta = ({
          auto _o64 = mk<Eta>();
          _o64->mid = 5.;
          _o64->low = 8.2;
          _o64->high = 2.6;
          _o64;
        });
        _o62;
      });
      _o60->fatigue = ({
        auto _o65 = mk<Fatigue>();
        _o65->acc = .2;
        _o65->react = .45;
        _o65->pass = .4;
        _o65->touch = .3;
        _o65;
      });
      _o60->puff = ({
        auto _o66 = mk<Puff>();
        _o66->v = 6.2;
        _o66->t = 3.6;
        _o66->back = 5.;
        _o66->chase = .55;
        _o66->low = .4;
        _o66->pass = .4;
        _o66->shot = .35;
        _o66->skill = .08;
        _o66->dash = .25;
        _o66->ai = .03;
        _o66;
      });
      _o60->air = ({
        auto _o67 = mk<Air2>();
        _o67->from = .08;
        _o67->to = .52;
        _o67->acc = 2.2;
        _o67->land = .55;
        _o67->end = .7;
        _o67->nod = 1.86;
        _o67->bike = ({
          auto _o68 = mk<Bike>();
          _o68->goal = 16.;
          _o68->low = 1.4;
          _o68->high = 2.1;
          _o68->near = .65;
          _o68->back = -.2;
          _o68->room = 1.1;
          _o68->try_ = .6;
          _o68;
        });
        _o67->dive = ({
          auto _o69 = mk<Dive3>();
          _o69->goal = 13.;
          _o69->low = .6;
          _o69->high = 1.5;
          _o69->near = .85;
          _o69->far = 1.7;
          _o69->body = .7;
          _o69->reach = 1.15;
          _o69->try_ = .6;
          _o69->top = 8.;
          _o69;
        });
        _o67;
      });
      _o60->brake = ({
        auto _o70 = mk<Brake>();
        _o70->user = 19.;
        _o70->ai = 16.5;
        _o70;
      });
      _o60->turn = ({
        auto _o71 = mk<Turn>();
        _o71->normal = 10.;
        _o71->fast = 15.;
        _o71->gain = 13.;
        _o71;
      });
      _o60->reaction = ({
        auto _o72 = mk<Reaction>();
        _o72->shy = 3.5;
        _o72->last = .1;
        _o72->come = 6.6;
        _o72->side = 1.3;
        _o72->pull = 1.;
        _o72->turn = .3;
        _o72->near = .45;
        _o72->step = 2.6;
        _o72->slow = .36;
        _o72->fast = .1;
        _o72;
      });
      _o60->control = ({
        auto _o73 = mk<Control>();
        _o73->reach = 1.05;
        _o73->stretch = .98;
        _o73->toe = .33;
        _o73->graze = .68;
        _o73->ready = .25;
        _o73->steal = 1.1;
        _o73->front = .035;
        _o73->meet = .66;
        _o73->closing = 1.2;
        _o73->body = .32;
        _o73->bodyTop = 1.6;
        _o73->head = .42;
        _o73->plant = .56;
        _o73->heel = .22;
        _o73->cushion = .26;
        _o73->absorb = 12.;
        _o73->step = 22.;
        _o73->adjust = 4.8;
        _o73->plantTurn = 7.;
        _o73->wait = ({
          auto _o74 = mk<Wait>();
          _o74->near = .06;
          _o74->at = .12;
          _o74->in = .1;
          _o74->k = 7.;
          _o74->slow = .92;
          _o74->max = .36;
          _o74->v = 3.;
          _o74->absorb = 26.;
          _o74->pass = .11;
          _o74->shot = .17;
          _o74;
        });
        _o73->push = .05;
        _o73->perSpeed = .085;
        _o73->loose = .55;
        _o73->lag = 12.;
        _o73->lagRun = 19.;
        _o73;
      });
      _o60->dribble = ({
        auto _o75 = mk<Dribble>();
        _o75->from = 1.8;
        _o75->drag = 5.;
        _o75->turn = .32;
        _o75->over = 2.4;
        _o75->under = .34;
        _o75->reach = 1.;
        _o75->lose = 1.9;
        _o75->lost = 2.7;
        _o75->free = 1.2;
        _o75->time = .3;
        _o75->perSpeed = .068;
        _o75->chase = .8;
        _o75->fetch = .85;
        _o75->press = 2.6;
        _o75->tight = .62;
        _o75->acc = 14.;
        _o75->ahead = .42;
        _o75->reachPer = .015;
        _o75->err = .16;
        _o75->dash = 1.09;
        _o75->max = 13.5;
        _o75->lift = .1;
        _o75->sideFoot = .16;
        _o75->shaken = 3.;
        _o75->still = ({
          auto _o76 = mk<Still>();
          _o76->at = .44;
          _o76->free = .26;
          _o76->rest = .38;
          _o76->t = .3;
          _o76->v = 1.;
          _o76->max = 3.;
          _o76;
        });
        _o75;
      });
      _o60->contact = ({
        auto _o77 = mk<Contact>();
        _o77->low = ({
          auto _o78 = mk<Low>();
          _o78->r = .4;
          _o78->air = .4;
          _o78->run = 2.2;
          _o78->see = .2;
          _o78->hop = .72;
          _o78->skill = .6;
          _o78->push = 4.;
          _o78->stop = 14.;
          _o78->trip = 1.6;
          _o78->bal = 4.;
          _o78->fall = 6.6;
          _o78;
        });
        _o77->leg = .24;
        _o77->legT = .4;
        _o77->legV = 2.6;
        _o77->keeper = 1.6;
        _o77->gap = .8;
        _o77->idle = ({
          auto _o79 = mk<Idle>();
          _o79->room = .82;
          _o79->low = 1.05;
          _o79->v = 3.;
          _o79;
        });
        _o77->push = .7;
        _o77->ahead = .7;
        _o77->room = .95;
        _o77->steer = 20.;
        _o77;
      });
      _o60->touch = ({
        auto _o80 = mk<Touch3>();
        _o80->err = .165;
        _o80->mid = .78;
        _o80->skill = 7.;
        _o80->fast = 13.;
        _o80->step = ({
          auto _o81 = mk<Step>();
          _o81->at = .45;
          _o81->v = 5.;
          _o81->k = 30.;
          _o81->a = 220.;
          _o81;
        });
        _o80->catch_ = ({
          auto _o82 = mk<Catch>();
          _o82->v = 2.5;
          _o82->at = .34;
          _o82->near = .1;
          _o82->max = .16;
          _o82;
        });
        _o80->absorb = 45.;
        _o80->hold = .09;
        _o80->run = .32;
        _o80->settle = .3;
        _o80->ahead = .05;
        _o80->side = 1.1;
        _o80->pop = 9.;
        _o80->wild = 2.6;
        _o80->again = 3.;
        _o80->steer = .3;
        _o80->turnIn = .09;
        _o80->near = .8;
        _o80->gain = 2.4;
        _o80->top = 12.;
        _o80->heavy = 2.4;
        _o80->shaken = .7;
        _o80->running = 1.35;
        _o80->pressed = 1.3;
        _o80->weak = 1.35;
        _o80->chest = 1.15;
        _o80->thigh = 1.1;
        _o80->head = 1.3;
        _o80->human = .55;
        _o80->time = .34;
        _o80;
      });
      _o60;
    });
    _o1->root = ({
      auto _o83 = mk<Root>();
      _o83->step = .05;
      _o83->carry =
          Dict<Arr<Num>>::make()
              .put(s_slide, Arr<Num>({1., .97, .93, .89, .85, .81, .76, .69, .6, .5, .39, .28, .19, .12, .07, .05, .03, .02, .02}))
              .put(s_dive,
                   Arr<Num>({.62, .88, 1.03, 1.08, 1.08, 1.06, 1.04, 1.01, .98, .94, .88, .78, .62, .45, .31, .2, .12, .07, .04, .03, .02, .02, .02}))
              .put(s_savehi, Arr<Num>({.52, .74, 1.,  1.13, 1.13, 1.13, 1.13, .97, .86, .81, .83, .88, .87,
                                       .79, .65, .43, .35,  .32,  .25,  .12,  .09, .1,  .08, .04, .02, .02}))
              .put(s_savelo, Arr<Num>({1.,  1.,  .9,  .55, .5,  .32, .61, .78, .9,  .75, .6,  .53, .46,
                                       .39, .38, .38, .34, .27, .24, .17, .09, .06, .06, .04, .03, .02}))
              .put(s_legsave, Arr<Num>({1., 1., .95, .8, .6, .42, .28, .18, .1, .06, .04, .02, .02}))
              .put(s_star, Arr<Num>({1., 1., .9, .72, .52, .34, .2, .1, .05, .02, .02}))
              .put(s_tip, Arr<Num>({.7, .9, 1., 1., .98, .94, .86, .74, .58, .4, .25, .14, .08, .04, .02}))
              .put(s_dhead, Arr<Num>({1., 1., 1., 1., 1., 1., .98, .95, .9, .78, .6, .42, .28, .18, .12, .08, .05, .04, .03, .02, .02}))
              .put(s_slideb, Arr<Num>({1., 1., .96, .9, .82, .72, .6, .48, .36, .26, .18, .12, .08, .05, .03, .02, .02, .02, .02}))
              .put(s_smoth, Arr<Num>({.9, 1., 1., .95, .85, .7, .5, .32, .18, .1, .05, .03, .02}))
              .put(s_tipb, Arr<Num>({1., 1., .95, .9, .85, .78, .7, .6, .48, .36, .25, .16, .1, .06, .03, .02}))
              .put(s_fall, Arr<Num>({1., .97, .9, .8, .67, .53, .4, .29, .2, .13, .08, .05, .03, .02}))
              .put(s_roll, Arr<Num>({.94, 1., .98, .91, .86, .8, .66, .5, .44, .48, .53, .57, .56, .45, .29, .17, .1, .07, .05, .06, .04, .03, .02}))
              .put(s_slip, Arr<Num>({.75, .86, 1., .93, .74, .57, .5, .46, .39, .36, .3, .19, .05}))
              .put(s_poke, Arr<Num>({.22, .27, .49, .66, .86, 1., .72, .47, .47}));
      _o83->aim = Dict<Arr<Num>>::make()
                      .put(s_pass, Arr<Num>({.97, 1., .89, .76, .68, .62, .71, .85, 1.}))
                      .put(s_shot, Arr<Num>({1., .99, .89, .76, .65, .59, .57, .56, .56, .63, .76, .88, 1.}))
                      .put(s_loft, Arr<Num>({1., .99, .9, .72, .59, .54, .51, .51, .56, .72, .86, 1.}))
                      .put(s_feint, Arr<Num>({.54, .76, 1., .87, .45, .46, .76, .96, 1.04, 1.}))
                      .put(s_spin, Arr<Num>({1., .94, .86, .78, .72, .72, .78, .88, .98, 1.06, 1.1}))
                      .put(s_step, Arr<Num>({1., .96, .9, .84, .82, .84, .9, .97, 1.03, 1.08, 1.1, 1.1}))
                      .put(s_drag, Arr<Num>({.5, .25, .08, 0., 0., .1, .3, .55, .8, .95, 1.}))
                      .put(s_double, Arr<Num>({1., .95, .9, .88, .9, .95, 1., 1.05, 1.08}))
                      .put(s_sole, Arr<Num>({.85, .7, .55, .5, .52, .62, .78, .92, 1., 1.02}))
                      .put(s_nut, Arr<Num>({1., .98, .96, .98, 1.04, 1.1, 1.14, 1.14, 1.1}))
                      .put(s_elast, Arr<Num>({.96, .92, .88, .86, .9, .98, 1.06, 1.12, 1.14, 1.12, 1.1}))
                      .put(s_cruyff, Arr<Num>({.6, .4, .22, .1, .06, .1, .24, .45, .7, .9, 1., 1.}))
                      .put(s_stopgo, Arr<Num>({.8, .4, .12, .04, .04, .12, .45, .8, 1.05, 1.18, 1.2}))
                      .put(s_fake, Arr<Num>({.55, .36, .26, .22, .26, .4, .62, .82, .95, 1.}));
      _o83->side = Dict<Arr<Num>>::make()
                       .put(s_elast, Arr<Num>({0., -.4, -.7, -.3, .8, 2., 2.3, 1.7, .8, .2, 0.}))
                       .put(s_feint, Arr<Num>({.11, -.05, -.74, -1.44, -1.42, -.98, -.19, .48, .81, 1.18}))
                       .put(s_double, Arr<Num>({0., -.3, -.5, .2, 1.5, 2.6, 2.4, 1.3, .4}))
                       .put(s_sole, Arr<Num>({0., .5, 1.3, 2., 2.3, 2.1, 1.5, .8, .3, 0.}))
                       .put(s_nut, Arr<Num>({0., 0., .4, 1.2, 2., 2.1, 1.4, .6, 0.}))
                       .put(s_step, Arr<Num>({0., -.35, -.6, -.55, -.2, .25, .55, .6, .45, .25, .1, 0.}))
                       .put(s_spin, Arr<Num>({0., .25, .5, .6, .55, .4, .25, .1, 0., 0., 0.}));
      _o83->ahead = Dict<Arr<Num>>::make().put(s_drag, Arr<Num>({0., -.5, -1.1, -1.5, -1.5, -1.1, -.6, -.2, 0., 0., 0.}));
      _o83->stop = ({
        auto _o84 = mk<Stop>();
        _o84->base = 1.12;
        _o84->fade = .38;
        _o84;
      });
      _o83;
    });
    _o1->rules = ({
      auto _o85 = mk<Rules>();
      _o85->runUp = ({
        auto _o86 = mk<RunUp>();
        _o86->t = .42;
        _o86->back = 1.9;
        _o86->near = .5;
        _o86;
      });
      _o85->adv = ({
        auto _o87 = mk<Adv2>();
        _o87->t = 2.4;
        _o87->keep = 1.7;
        _o87->gain = .12;
        _o87->from = -12.;
        _o87->win = 9.;
        _o87;
      });
      _o85->lost = ({
        auto _o88 = mk<Lost>();
        _o88->base = .6;
        _o88->goal = .6;
        _o88->sub = .45;
        _o88->card = .5;
        _o88->foul = .12;
        _o88->pen = .8;
        _o88->max = 7.;
        _o88;
      });
      _o85->red = ({
        auto _o89 = mk<Red>();
        _o89->last = .6;
        _o89->lastFrom = 12.;
        _o89->slide = .05;
        _o89;
      });
      _o85->throwIn = .14;
      _o85->throw_ = ({
        auto _o90 = mk<Throw>();
        _o90->back = .95;
        _o90->run = .62;
        _o90->whip = .17;
        _o90;
      });
      _o85->ownGoal = 3.;
      _o85->kickoff = 1.9;
      _o85->quick = ({
        auto _o91 = mk<Quick>();
        _o91->near = 13.;
        _o91->at = 1.;
        _o91->min = .35;
        _o91->wait = .3;
        _o91->far = 26.;
        _o91->ai = .18;
        _o91->counter = .3;
        _o91->mind = .4;
        _o91;
      });
      _o85->injury = ({
        auto _o92 = mk<Injury>();
        _o92->foul = .16;
        _o92->slide = .3;
        _o92->fall = .05;
        _o92->tired = 1.;
        _o92->serious = .22;
        _o92->muscle = .9;
        _o92->sprint = 7.;
        _o92->fit = .62;
        _o92->knock = 14.;
        _o92->down = 4.4;
        _o92->lost = .9;
        _o92->slow = .84;
        _o92->limp = .55;
        _o92;
      });
      _o85;
    });
    _o1->team = ({
      auto _o93 = mk<Team>();
      _o93->crowd = ({
        auto _o94 = mk<Crowd>();
        _o94->att = 8.;
        _o94->def = 5.5;
        _o94->leave = 5.;
        _o94;
      });
      _o93->chase = ({
        auto _o95 = mk<Chase>();
        _o95->hunt = 3.2;
        _o95->close = 2.8;
        _o95->mine = 1.8;
        _o95->logit = .3;
        _o95->giveUp = .12;
        _o95;
      });
      _o93->press = ({
        auto _o96 = mk<Press>();
        _o96->shadow = 1.1;
        _o96->counter = 2.;
        _o96->counterZone = 2.;
        _o96->cover = 6.2;
        _o96->coverBox = 3.;
        _o96->lane = .6;
        _o96->guard = 9.;
        _o96->settle = .5;
        _o96->calm = .8;
        _o96->read = 1.2;
        _o96->tilt = .5;
        _o96;
      });
      _o93->line = ({
        auto _o97 = mk<Line>();
        _o97->k = .55;
        _o97->back = 17.;
        _o97->min = -45.5;
        _o97->max = 7.;
        _o97->drop = 3.5;
        _o97->step = 3.;
        _o97->trackFrom = 16.;
        _o97->track = 3.;
        _o97->hurry = .96;
        _o97->flat = .8;
        _o97->out = 6.;
        _o97;
      });
      _o93->adapt = ({
        auto _o98 = mk<Adapt>();
        _o98->from = 5.;
        _o98->learn = .09;
        _o98->need = 9.;
        _o98->share = .24;
        _o98->shift = 4.;
        _o98->tight = .8;
        _o98;
      });
      _o93->support = ({
        auto _o99 = mk<Support>();
        _o99->wide = 24.;
        _o99->turn = .5;
        _o99->free = 3.6;
        _o99->open = .85;
        _o99->clear = 2.4;
        _o99->lane = 2.6;
        _o99->trap = 2.6;
        _o99->ahead = .4;
        _o99->reach = .7;
        _o99->grow = .1;
        _o99->hid = .1;
        _o99->hide = 2.5;
        _o99->move = .35;
        _o99->stay = 1.5;
        _o99->many = 4.;
        _o99->near = 7.;
        _o99->far = 19.;
        _o99->lead = .4;
        _o99->wake = .9;
        _o99->pace = 2.2;
        _o99;
      });
      _o93->mark = ({
        auto _o100 = mk<Mark>();
        _o100->zone = .8;
        _o100->mix = 1.;
        _o100->man = 1.3;
        _o100;
      });
      _o93->runs = ({
        auto _o101 = mk<Runs>();
        _o101->every = Arr<Num>({1.5, 2.8});
        _o101->max = 2.;
        _o101->decoy = .5;
        _o101->fake = ({
          auto _o102 = mk<Fake>();
          _o102->near = 2.4;
          _o102->t = .4;
          _o102->v = 3.2;
          _o102->odds = .7;
          _o102;
        });
        _o101->underlap = .45;
        _o101->drop = .22;
        _o101;
      });
      _o93->rest = ({
        auto _o103 = mk<Rest>();
        _o103->min = 3.;
        _o103;
      });
      _o93->orders = ({
        auto _o104 = mk<Orders>();
        _o104->max = 4.;
        _o104->press = .8;
        _o104->up = 7.;
        _o104->wait = 24.;
        _o104->tight = .96;
        _o104;
      });
      _o93->situation = ({
        auto _o105 = mk<Situation2>();
        _o105->final = 75.;
        _o105->lead = .8;
        _o105->trail = 1.;
        _o105->counter = 5.;
        _o105->mates = .4;
        _o105;
      });
      _o93->styles = Dict<Ref<Styles>>::make()
                         .put(s_balanced, ({
                                auto _o106 = mk<Styles>();
                                _o106->win = 4.5;
                                _o106->hunt = 2.;
                                _o106->n = s250_;
                                _o106->press = 0.;
                                _o106->line = 0.;
                                _o106->fwd = .085;
                                _o106->runs = 1.;
                                _o106->width = 1.;
                                _o106->long_ = 0.;
                                _o106->hold = 0.;
                                _o106->break_ = 1.35;
                                _o106;
                              }))
                         .put(s_keep, ({
                                auto _o107 = mk<Styles>();
                                _o107->win = 2.5;
                                _o107->hunt = 3.2;
                                _o107->n = s252_;
                                _o107->press = 0.;
                                _o107->line = 2.;
                                _o107->fwd = .05;
                                _o107->runs = 1.5;
                                _o107->width = 1.;
                                _o107->long_ = -.5;
                                _o107->hold = 1.;
                                _o107->break_ = .7;
                                _o107;
                              }))
                         .put(s_counter, ({
                                auto _o108 = mk<Styles>();
                                _o108->win = 6.;
                                _o108->hunt = 2.4;
                                _o108->n = s254_;
                                _o108->press = 0.;
                                _o108->line = -3.;
                                _o108->fwd = .12;
                                _o108->runs = .6;
                                _o108->width = .95;
                                _o108->long_ = .15;
                                _o108->hold = -.5;
                                _o108->break_ = 2.1;
                                _o108;
                              }))
                         .put(s_long, ({
                                auto _o109 = mk<Styles>();
                                _o109->win = 6.;
                                _o109->hunt = 1.2;
                                _o109->n = s256_;
                                _o109->press = 0.;
                                _o109->line = -5.;
                                _o109->fwd = .135;
                                _o109->runs = .7;
                                _o109->width = .92;
                                _o109->long_ = 1.;
                                _o109->hold = -.6;
                                _o109->break_ = 1.9;
                                _o109;
                              }))
                         .put(s_wings, ({
                                auto _o110 = mk<Styles>();
                                _o110->win = 4.5;
                                _o110->hunt = 2.;
                                _o110->n = s258_;
                                _o110->press = 0.;
                                _o110->line = 0.;
                                _o110->fwd = .085;
                                _o110->runs = 1.;
                                _o110->width = 1.1;
                                _o110->long_ = .2;
                                _o110->hold = 0.;
                                _o110->break_ = 1.35;
                                _o110;
                              }))
                         .put(s_high, ({
                                auto _o111 = mk<Styles>();
                                _o111->win = 4.5;
                                _o111->hunt = 3.6;
                                _o111->n = s260_;
                                _o111->press = .8;
                                _o111->line = 5.;
                                _o111->fwd = .095;
                                _o111->runs = .9;
                                _o111->width = 1.;
                                _o111->long_ = -.1;
                                _o111->hold = 0.;
                                _o111->break_ = 1.5;
                                _o111;
                              }))
                         .put(s_deep, ({
                                auto _o112 = mk<Styles>();
                                _o112->win = 5.5;
                                _o112->hunt = 1.2;
                                _o112->n = s262_;
                                _o112->press = -.8;
                                _o112->line = -7.;
                                _o112->fwd = .1;
                                _o112->runs = 1.1;
                                _o112->width = .88;
                                _o112->long_ = .4;
                                _o112->hold = -.2;
                                _o112->break_ = 1.7;
                                _o112;
                              }));
      _o93;
    });
    _o1;
  });
  DIFF = CFG->difficulty;
}
}  // namespace g
