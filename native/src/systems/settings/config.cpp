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
      _o2->shot = ({
        auto _o7 = mk<Shot>();
        _o7->err = .98;
        _o7->style = Dict<Ref<Style2>>::make()
                         .put(s_toe, ({
                                auto _o8 = mk<Style2>();
                                _o8->v = .95;
                                _o8->err = 1.08;
                                _o8->near = 1.7;
                                _o8->far = 16.;
                                _o8->try_ = .45;
                                _o8;
                              }))
                         .put(s_out, ({
                                auto _o9 = mk<Style2>();
                                _o9->v = .97;
                                _o9->err = 1.06;
                                _o9->sho = .74;
                                _o9->try_ = .5;
                                _o9->side = 46.;
                                _o9;
                              }))
                         .put(s_rabona, ({
                                auto _o10 = mk<Style2>();
                                _o10->v = .82;
                                _o10->err = 1.2;
                                _o10->dri = .78;
                                _o10->wf = .75;
                                _o10->sp = 5.;
                                _o10->room = 1.8;
                                _o10->try_ = .7;
                                _o10;
                              }))
                         .put(s_heel, ({
                                auto _o11 = mk<Style2>();
                                _o11->v = .66;
                                _o11->err = 1.15;
                                _o11->turn = 2.2;
                                _o11->far = 14.;
                                _o11;
                              }))
                         .put(s_fall, ({
                                auto _o12 = mk<Style2>();
                                _o12->v = .96;
                                _o12->err = 1.04;
                                _o12->bal = .36;
                                _o12->try_ = .75;
                                _o12->stun = .95;
                                _o12;
                              }));
        _o7->bal = ({
          auto _o13 = mk<Bal>();
          _o13->sway = .22;
          _o13->jolt = .7;
          _o13->time = .6;
          _o13->gap = .6;
          _o13;
        });
        _o7->base = 17.5;
        _o7->power = 18.;
        _o7->head = 13.;
        _o7->headPower = 5.;
        _o7->volley = ({
          auto _o14 = mk<Shots>();
          _o14->v = 1.04;
          _o14->err = 1.45;
          _o14;
        });
        _o7->half = ({
          auto _o15 = mk<Shots>();
          _o15->v = 1.09;
          _o15->err = 1.3;
          _o15;
        });
        _o7->first = ({
          auto _o16 = mk<First>();
          _o16->v = 1.05;
          _o16->err = 1.14;
          _o16;
        });
        _o7->contact = ({
          auto _o17 = mk<Contact2>();
          _o17->side = 9.;
          _o17->top = 8.;
          _o17->loss = .05;
          _o17;
        });
        _o7;
      });
      _o2->cross = ({
        auto _o18 = mk<Cross>();
        _o18->air = 17.5;
        _o18->curl = 46.;
        _o18->wide = 13.;
        _o18->deep = 24.;
        _o18->low = 1.25;
        _o18;
      });
      _o2->clear = ({
        auto _o19 = mk<Clear>();
        _o19->min = 30.;
        _o19->max = 46.;
        _o19->t = 2.3;
        _o19->near = 3.4;
        _o19;
      });
      _o2->net = ({
        auto _o20 = mk<Net>();
        _o20->depth = 2.05;
        _o20->give = .16;
        _o20->stiff = 900.;
        _o20->damp = 9.;
        _o20->back = 26.;
        _o20->slow = 7.;
        _o20->rub = 5.;
        _o20->max = .85;
        _o20;
      });
      _o2->decide = ({
        auto _o21 = mk<Decide>();
        _o21->shot = 1.;
        _o21->far = 19.;
        _o21->farCost = .007;
        _o21->pass = 1.;
        _o21->risk = .8;
        _o21->trust = ({
          auto _o22 = mk<Trust>();
          _o22->pass = .4;
          _o22->lob = .9;
          _o22->through = .74;
          _o22;
        });
        _o21->swap = .04;
        _o21->rush = ({
          auto _o23 = mk<Rush>();
          _o23->time = 9.;
          _o23->other = .5;
          _o23->trust = .8;
          _o23->far = .8;
          _o23->fwd = .003;
          _o23;
        });
        _o21->giveGo = .65;
        _o21->noise = .055;
        _o21->min = .075;
        _o21;
      });
      _o2;
    });
    _o1->difficulty = Arr<Ref<Diff>>({({
                                        auto _o24 = mk<Diff>();
                                        _o24->n = s217_;
                                        _o24->spd = .9;
                                        _o24->react = .42;
                                        _o24->read = .45;
                                        _o24->tack = .45;
                                        _o24->think = 1.7;
                                        _o24->err = 1.7;
                                        _o24->press = 3.2;
                                        _o24->loose = 2.;
                                        _o24;
                                      }),
                                      ({
                                        auto _o25 = mk<Diff>();
                                        _o25->n = s218_;
                                        _o25->spd = .96;
                                        _o25->react = .35;
                                        _o25->read = .7;
                                        _o25->tack = .65;
                                        _o25->think = 1.4;
                                        _o25->err = 1.4;
                                        _o25->press = 2.3;
                                        _o25->loose = 1.65;
                                        _o25;
                                      }),
                                      ({
                                        auto _o26 = mk<Diff>();
                                        _o26->n = s219_;
                                        _o26->spd = 1.;
                                        _o26->react = .25;
                                        _o26->read = 1.;
                                        _o26->tack = 1.;
                                        _o26->think = 1.;
                                        _o26->err = 1.;
                                        _o26->press = 1.4;
                                        _o26->loose = 1.15;
                                        _o26;
                                      }),
                                      ({
                                        auto _o27 = mk<Diff>();
                                        _o27->n = s220_;
                                        _o27->spd = 1.035;
                                        _o27->react = .17;
                                        _o27->read = 1.12;
                                        _o27->tack = 1.25;
                                        _o27->think = .75;
                                        _o27->err = .8;
                                        _o27->press = 1.;
                                        _o27->loose = 1.;
                                        _o27;
                                      })});
    _o1->duel = ({
      auto _o28 = mk<Duel>();
      _o28->weights = ({
        auto _o29 = mk<Weights>();
        _o29->def = 1.15;
        _o29->str = 1.35;
        _o29->bal = 1.;
        _o29->speed = .35;
        _o29->timing = .7;
        _o29->angle = .9;
        _o29->tired = .4;
        _o29->body = .5;
        _o29;
      });
      _o28->stand = .3;
      _o28->slide = .55;
      _o28->rate = 2.3;
      _o28->readUser = 1.;
      _o28->rateUser = .9;
      _o28->ratePress = 2.5;
      _o28->rateJockey = 1.2;
      _o28->contain = ({
        auto _o30 = mk<Contain>();
        _o30->per = 8.;
        _o30->min = .16;
        _o30->max = .75;
        _o30->gap = 1.35;
        _o30->sprint = 5.;
        _o30;
      });
      _o28->front = ({
        auto _o31 = mk<Front>();
        _o31->sprint = 5.2;
        _o31->k = .55;
        _o31->max = 2.6;
        _o31->turn = .75;
        _o31;
      });
      _o28->foul = ({
        auto _o32 = mk<Foul>();
        _o32->back = .75;
        _o32->side = .22;
        _o32->near = 1.05;
        _o32->reach = .85;
        _o32;
      });
      _o28->shoulder = ({
        auto _o33 = mk<Shoulder>();
        _o33->min = 5.;
        _o33->str = .55;
        _o33->lose = .45;
        _o33->foul = .95;
        _o33;
      });
      _o28->battle = ({
        auto _o34 = mk<Battle>();
        _o34->win = 3.2;
        _o34->reach = 1.08;
        _o34->from = 2.6;
        _o34->ball = 2.2;
        _o34->push = 19.;
        _o34->str = 1.6;
        _o34->bal = .9;
        _o34->mass = .012;
        _o34->stam = .3;
        _o34->owner = .06;
        _o34->slow = 2.8;
        _o34->jolt = 11.;
        _o34;
      });
      _o28->pull = ({
        auto _o35 = mk<Pull>();
        _o35->from = 4.2;
        _o35->rate = .9;
        _o35->t = .5;
        _o35->rest = 6.;
        _o35->hold = .55;
        _o35->foul = .05;
        _o35;
      });
      _o28->stumble = ({
        auto _o36 = mk<Stumble>();
        _o36->min = 11.3;
        _o36->fall = 14.;
        _o36->bal = 2.4;
        _o36->stun = .55;
        _o36;
      });
      _o28->brave = ({
        auto _o37 = mk<Brave>();
        _o37->far = 6.5;
        _o37->side = 1.7;
        _o37->base = .22;
        _o37->awr = .55;
        _o37->reach = .95;
        _o37->stop = .6;
        _o37->glance = .6;
        _o37->slide = ({
          auto _o38 = mk<Slide>();
          _o38->try_ = .55;
          _o38->far = 1.9;
          _o38->max = 5.;
          _o38->side = 2.5;
          _o38->v = 5.6;
          _o38;
        });
        _o37;
      });
      _o28->air = ({
        auto _o39 = mk<Air>();
        _o39->height = .035;
        _o39->str = .4;
        _o39->timing = .5;
        _o39->pos = .35;
        _o39->room = 1.25;
        _o39->push = 1.1;
        _o39;
      });
      _o28->rise = ({
        auto _o40 = mk<Rise>();
        _o40->slow = .38;
        _o40->near = 8.;
        _o40->quick = .45;
        _o40->stun = .7;
        _o40->foul = .6;
        _o40;
      });
      _o28;
    });
    _o1->keeper = ({
      auto _o41 = mk<Keeper>();
      _o41->react = .25;
      _o41->reactRange = .1;
      _o41->reactSkill = .25;
      _o41->see = .95;
      _o41->screen = .5;
      _o41->skill = 1.7;
      _o41->dive = ({
        auto _o42 = mk<Dive2>();
        _o42->from = .7;
        _o42->base = 4.4;
        _o42->gk = 1.7;
        _o42;
      });
      _o41->reach = ({
        auto _o43 = mk<Reach>();
        _o43->stand = .85;
        _o43->dive = .45;
        _o43->front = .42;
        _o43;
      });
      _o41->save = ({
        auto _o44 = mk<Save>();
        _o44->base = 1.12;
        _o44->speed = .0125;
        _o44->wide = .22;
        _o44->fly = .1;
        _o44->far = .5;
        _o44->gk = .8;
        _o44->from = .55;
        _o44->time = .3;
        _o44->max = .14;
        _o44;
      });
      _o41->touch = ({
        auto _o45 = mk<Touch2>();
        _o45->late = .46;
        _o45->chest = .3;
        _o45->stand = .72;
        _o45->dive = .28;
        _o45->keep = Arr<Num>({.45, .8});
        _o45->side = Arr<Num>({.8, 4.});
        _o45;
      });
      _o41->out = ({
        auto _o46 = mk<Out>();
        _o46->close = 11.;
        _o46->gap = 2.3;
        _o46->most = 5.5;
        _o46->k = .13;
        _o46->min = .7;
        _o46->max = 9.;
        _o46->shot = 38.;
        _o46->near = .9;
        _o46->slope = .035;
        _o46;
      });
      _o41->back = ({
        auto _o47 = mk<Back>();
        _o47->over = 2.1;
        _o47->line = .35;
        _o47->v = .85;
        _o47->from = .8;
        _o47;
      });
      _o41->feet = ({
        auto _o48 = mk<Feet>();
        _o48->far = 2.6;
        _o48->cost = .14;
        _o48;
      });
      _o41->again = ({
        auto _o49 = mk<Again>();
        _o49->near = 12.;
        _o49->at = .24;
        _o49;
      });
      _o41->sweep = ({
        auto _o50 = mk<Sweep>();
        _o50->margin = .3;
        _o50->far = 17.;
        _o50->bold = 6.;
        _o50;
      });
      _o41->reflex = ({
        auto _o51 = mk<Reflex>();
        _o51->last = .2;
        _o51->weak = .8;
        _o51->far = 14.;
        _o51->t = .36;
        _o51->base = .3;
        _o51->rea = 1.4;
        _o51->gk = 1.1;
        _o51->wide = 1.75;
        _o51;
      });
      _o41->cross = ({
        auto _o52 = mk<Cross2>();
        _o52->margin = .3;
        _o52;
      });
      _o41->throw_ = 34.;
      _o41->hold = Arr<Num>({1.1, 2.2});
      _o41->grip = ({
        auto _o53 = mk<Grip>();
        _o53->v = 13.;
        _o53->k = .055;
        _o53->fly = .7;
        _o53;
      });
      _o41->parry = ({
        auto _o54 = mk<Parry>();
        _o54->p = .85;
        _o54->v = 15.;
        _o54->keep = .36;
        _o54->up = 9.;
        _o54;
      });
      _o41->inside = .55;
      _o41->gather = .16;
      _o41->safe = .45;
      _o41;
    });
    _o1->player = ({
      auto _o55 = mk<Player>();
      _o55->speed = ({
        auto _o56 = mk<Speed>();
        _o56->base = 6.6;
        _o56->pace = 1.9;
        _o56->tired = .12;
        _o56;
      });
      _o55->accel = ({
        auto _o57 = mk<Accel>();
        _o57->user = 17.;
        _o57->ai = 14.5;
        _o57->fade = .58;
        _o57->skill = .35;
        _o57->cut = 27.;
        _o57->root = 22.;
        _o57->turnFrom = .12;
        _o57->turnUser = 27.;
        _o57->turnAi = 18.;
        _o57;
      });
      _o55->fatigue = ({
        auto _o58 = mk<Fatigue>();
        _o58->acc = .2;
        _o58->react = .45;
        _o58->pass = .4;
        _o58->touch = .3;
        _o58;
      });
      _o55->air = ({
        auto _o59 = mk<Air2>();
        _o59->from = .08;
        _o59->to = .52;
        _o59->acc = 2.2;
        _o59->land = .55;
        _o59->end = .7;
        _o59->nod = 1.86;
        _o59->bike = ({
          auto _o60 = mk<Bike>();
          _o60->goal = 16.;
          _o60->low = 1.4;
          _o60->high = 2.1;
          _o60->near = .65;
          _o60->back = -.2;
          _o60->room = 1.1;
          _o60->try_ = .6;
          _o60;
        });
        _o59->dive = ({
          auto _o61 = mk<Dive3>();
          _o61->goal = 13.;
          _o61->low = .6;
          _o61->high = 1.5;
          _o61->near = .85;
          _o61->far = 1.7;
          _o61->body = .7;
          _o61->reach = 1.15;
          _o61->try_ = .6;
          _o61->top = 8.;
          _o61;
        });
        _o59;
      });
      _o55->brake = ({
        auto _o62 = mk<Brake>();
        _o62->user = 19.;
        _o62->ai = 16.5;
        _o62;
      });
      _o55->turn = ({
        auto _o63 = mk<Turn>();
        _o63->normal = 10.;
        _o63->fast = 15.;
        _o63->gain = 13.;
        _o63;
      });
      _o55->reaction = ({
        auto _o64 = mk<Reaction>();
        _o64->turn = .3;
        _o64->near = .45;
        _o64->step = 2.6;
        _o64->slow = .36;
        _o64->fast = .1;
        _o64;
      });
      _o55->control = ({
        auto _o65 = mk<Control>();
        _o65->reach = 1.05;
        _o65->stretch = .98;
        _o65->toe = .33;
        _o65->graze = .68;
        _o65->ready = .25;
        _o65->steal = 1.1;
        _o65->front = .035;
        _o65->meet = .66;
        _o65->closing = 1.2;
        _o65->body = .32;
        _o65->bodyTop = 1.6;
        _o65->head = .42;
        _o65->plant = .56;
        _o65->heel = .22;
        _o65->cushion = .26;
        _o65->absorb = 12.;
        _o65->step = 22.;
        _o65->adjust = 4.2;
        _o65->push = .05;
        _o65->perSpeed = .085;
        _o65->loose = .55;
        _o65->lag = 12.;
        _o65->lagRun = 19.;
        _o65;
      });
      _o55->dribble = ({
        auto _o66 = mk<Dribble>();
        _o66->from = 1.8;
        _o66->drag = 5.;
        _o66->turn = .32;
        _o66->over = 2.4;
        _o66->under = .34;
        _o66->reach = 1.;
        _o66->lose = 1.9;
        _o66->lost = 2.7;
        _o66->free = 1.2;
        _o66->time = .3;
        _o66->perSpeed = .068;
        _o66->chase = .8;
        _o66->fetch = .85;
        _o66->press = 2.6;
        _o66->tight = .62;
        _o66->acc = 14.;
        _o66->ahead = .42;
        _o66->reachPer = .015;
        _o66->err = .16;
        _o66->dash = 1.09;
        _o66->max = 13.5;
        _o66->lift = .084;
        _o66->shaken = 3.;
        _o66->still = ({
          auto _o67 = mk<Still>();
          _o67->at = .44;
          _o67->free = .26;
          _o67->rest = .38;
          _o67->t = .3;
          _o67->v = 1.;
          _o67->max = 3.;
          _o67;
        });
        _o66;
      });
      _o55->contact = ({
        auto _o68 = mk<Contact>();
        _o68->keeper = 1.6;
        _o68->gap = .8;
        _o68->idle = ({
          auto _o69 = mk<Idle>();
          _o69->room = .82;
          _o69->low = 1.05;
          _o69->v = 3.;
          _o69;
        });
        _o68->push = .7;
        _o68->ahead = .7;
        _o68->room = .95;
        _o68->steer = 20.;
        _o68;
      });
      _o55->touch = ({
        auto _o70 = mk<Touch3>();
        _o70->err = .165;
        _o70->mid = .78;
        _o70->skill = 7.;
        _o70->fast = 13.;
        _o70->absorb = 45.;
        _o70->hold = .09;
        _o70->run = .32;
        _o70->settle = .3;
        _o70->ahead = .05;
        _o70->side = 1.1;
        _o70->pop = 15.;
        _o70->wild = 4.;
        _o70->again = 3.;
        _o70->steer = .22;
        _o70->near = .8;
        _o70->gain = 2.4;
        _o70->top = 12.;
        _o70->heavy = 2.4;
        _o70->shaken = .7;
        _o70->running = 1.35;
        _o70->pressed = 1.3;
        _o70->weak = 1.35;
        _o70->chest = 1.15;
        _o70->thigh = 1.1;
        _o70->head = 1.3;
        _o70->human = .55;
        _o70->time = .34;
        _o70;
      });
      _o55;
    });
    _o1->root = ({
      auto _o71 = mk<Root>();
      _o71->step = .05;
      _o71->carry =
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
      _o71->aim = Dict<Arr<Num>>::make()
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
      _o71->side = Dict<Arr<Num>>::make()
                       .put(s_elast, Arr<Num>({0., -.4, -.7, -.3, .8, 2., 2.3, 1.7, .8, .2, 0.}))
                       .put(s_feint, Arr<Num>({.11, -.05, -.74, -1.44, -1.42, -.98, -.19, .48, .81, 1.18}))
                       .put(s_double, Arr<Num>({0., -.3, -.5, .2, 1.5, 2.6, 2.4, 1.3, .4}))
                       .put(s_sole, Arr<Num>({0., .5, 1.3, 2., 2.3, 2.1, 1.5, .8, .3, 0.}))
                       .put(s_nut, Arr<Num>({0., 0., .4, 1.2, 2., 2.1, 1.4, .6, 0.}))
                       .put(s_step, Arr<Num>({0., -.35, -.6, -.55, -.2, .25, .55, .6, .45, .25, .1, 0.}))
                       .put(s_spin, Arr<Num>({0., .25, .5, .6, .55, .4, .25, .1, 0., 0., 0.}));
      _o71->ahead = Dict<Arr<Num>>::make().put(s_drag, Arr<Num>({0., -.5, -1.1, -1.5, -1.5, -1.1, -.6, -.2, 0., 0., 0.}));
      _o71->stop = ({
        auto _o72 = mk<Stop>();
        _o72->base = 1.12;
        _o72->fade = .38;
        _o72;
      });
      _o71;
    });
    _o1->rules = ({
      auto _o73 = mk<Rules>();
      _o73->runUp = ({
        auto _o74 = mk<RunUp>();
        _o74->t = .42;
        _o74->back = 1.9;
        _o74->near = .5;
        _o74;
      });
      _o73->adv = ({
        auto _o75 = mk<Adv2>();
        _o75->t = 2.4;
        _o75->keep = 1.7;
        _o75->gain = .12;
        _o75->from = -12.;
        _o75->win = 9.;
        _o75;
      });
      _o73->lost = ({
        auto _o76 = mk<Lost>();
        _o76->base = .6;
        _o76->goal = .6;
        _o76->sub = .45;
        _o76->card = .5;
        _o76->foul = .12;
        _o76->pen = .8;
        _o76->max = 7.;
        _o76;
      });
      _o73->red = ({
        auto _o77 = mk<Red>();
        _o77->last = .6;
        _o77->lastFrom = 12.;
        _o77->slide = .05;
        _o77;
      });
      _o73->throwIn = .14;
      _o73->throw_ = ({
        auto _o78 = mk<Throw>();
        _o78->back = .95;
        _o78->run = .62;
        _o78->whip = .17;
        _o78;
      });
      _o73->ownGoal = 3.;
      _o73->kickoff = 1.9;
      _o73->quick = ({
        auto _o79 = mk<Quick>();
        _o79->near = 13.;
        _o79->at = 1.;
        _o79->min = .35;
        _o79->wait = .3;
        _o79->far = 26.;
        _o79->ai = .18;
        _o79->counter = .3;
        _o79->mind = .4;
        _o79;
      });
      _o73->injury = ({
        auto _o80 = mk<Injury>();
        _o80->foul = .16;
        _o80->slide = .3;
        _o80->fall = .05;
        _o80->tired = 1.;
        _o80->serious = .22;
        _o80->muscle = .9;
        _o80->sprint = 7.;
        _o80->fit = .62;
        _o80->knock = 14.;
        _o80->down = 4.4;
        _o80->lost = .9;
        _o80->slow = .84;
        _o80->limp = .55;
        _o80;
      });
      _o73;
    });
    _o1->team = ({
      auto _o81 = mk<Team>();
      _o81->crowd = ({
        auto _o82 = mk<Crowd>();
        _o82->att = 8.;
        _o82->def = 5.5;
        _o82->leave = 5.;
        _o82;
      });
      _o81->chase = ({
        auto _o83 = mk<Chase>();
        _o83->hunt = 3.2;
        _o83->close = 2.8;
        _o83->mine = 1.8;
        _o83->logit = .3;
        _o83->giveUp = .12;
        _o83;
      });
      _o81->press = ({
        auto _o84 = mk<Press>();
        _o84->shadow = 1.1;
        _o84->counter = 2.;
        _o84->counterZone = 2.;
        _o84->cover = 6.2;
        _o84->coverBox = 3.;
        _o84->lane = .6;
        _o84->guard = 9.;
        _o84;
      });
      _o81->line = ({
        auto _o85 = mk<Line>();
        _o85->k = .55;
        _o85->back = 17.;
        _o85->min = -45.5;
        _o85->max = 7.;
        _o85->drop = 3.5;
        _o85->step = 3.;
        _o85->trackFrom = 16.;
        _o85->track = 3.;
        _o85->hurry = .96;
        _o85->flat = .8;
        _o85->out = 6.;
        _o85;
      });
      _o81->adapt = ({
        auto _o86 = mk<Adapt>();
        _o86->from = 5.;
        _o86->learn = .09;
        _o86->need = 9.;
        _o86->share = .24;
        _o86->shift = 4.;
        _o86->tight = .8;
        _o86;
      });
      _o81->support = ({
        auto _o87 = mk<Support>();
        _o87->wide = 24.;
        _o87->turn = .25;
        _o87->free = 3.6;
        _o87->open = .85;
        _o87->clear = 1.6;
        _o87->lane = 2.6;
        _o87->trap = 2.6;
        _o87;
      });
      _o81->mark = ({
        auto _o88 = mk<Mark>();
        _o88->zone = .8;
        _o88->mix = 1.;
        _o88->man = 1.3;
        _o88;
      });
      _o81->runs = ({
        auto _o89 = mk<Runs>();
        _o89->every = Arr<Num>({1.5, 2.8});
        _o89->max = 2.;
        _o89->decoy = .5;
        _o89->underlap = .45;
        _o89->drop = .22;
        _o89;
      });
      _o81->rest = ({
        auto _o90 = mk<Rest>();
        _o90->min = 3.;
        _o90;
      });
      _o81->orders = ({
        auto _o91 = mk<Orders>();
        _o91->max = 4.;
        _o91->press = .8;
        _o91->up = 7.;
        _o91->wait = 24.;
        _o91->tight = .96;
        _o91;
      });
      _o81->situation = ({
        auto _o92 = mk<Situation2>();
        _o92->final = 75.;
        _o92->lead = .8;
        _o92->trail = 1.;
        _o92->counter = 5.;
        _o92->mates = .4;
        _o92;
      });
      _o81->styles = Dict<Ref<Styles>>::make()
                         .put(s_balanced, ({
                                auto _o93 = mk<Styles>();
                                _o93->n = s250_;
                                _o93->press = 0.;
                                _o93->line = 0.;
                                _o93->fwd = .085;
                                _o93->runs = 1.;
                                _o93->width = 1.;
                                _o93->long_ = 0.;
                                _o93->hold = 0.;
                                _o93->break_ = 1.35;
                                _o93;
                              }))
                         .put(s_keep, ({
                                auto _o94 = mk<Styles>();
                                _o94->n = s252_;
                                _o94->press = 0.;
                                _o94->line = 2.;
                                _o94->fwd = .05;
                                _o94->runs = 1.5;
                                _o94->width = 1.;
                                _o94->long_ = -.5;
                                _o94->hold = 1.;
                                _o94->break_ = .7;
                                _o94;
                              }))
                         .put(s_counter, ({
                                auto _o95 = mk<Styles>();
                                _o95->n = s254_;
                                _o95->press = 0.;
                                _o95->line = -3.;
                                _o95->fwd = .12;
                                _o95->runs = .6;
                                _o95->width = .95;
                                _o95->long_ = .15;
                                _o95->hold = -.5;
                                _o95->break_ = 2.1;
                                _o95;
                              }))
                         .put(s_long, ({
                                auto _o96 = mk<Styles>();
                                _o96->n = s256_;
                                _o96->press = 0.;
                                _o96->line = -5.;
                                _o96->fwd = .135;
                                _o96->runs = .7;
                                _o96->width = .92;
                                _o96->long_ = 1.;
                                _o96->hold = -.6;
                                _o96->break_ = 1.9;
                                _o96;
                              }))
                         .put(s_wings, ({
                                auto _o97 = mk<Styles>();
                                _o97->n = s258_;
                                _o97->press = 0.;
                                _o97->line = 0.;
                                _o97->fwd = .085;
                                _o97->runs = 1.;
                                _o97->width = 1.1;
                                _o97->long_ = .2;
                                _o97->hold = 0.;
                                _o97->break_ = 1.35;
                                _o97;
                              }))
                         .put(s_high, ({
                                auto _o98 = mk<Styles>();
                                _o98->n = s260_;
                                _o98->press = .8;
                                _o98->line = 5.;
                                _o98->fwd = .095;
                                _o98->runs = .9;
                                _o98->width = 1.;
                                _o98->long_ = -.1;
                                _o98->hold = 0.;
                                _o98->break_ = 1.5;
                                _o98;
                              }))
                         .put(s_deep, ({
                                auto _o99 = mk<Styles>();
                                _o99->n = s262_;
                                _o99->press = -.8;
                                _o99->line = -7.;
                                _o99->fwd = .1;
                                _o99->runs = 1.1;
                                _o99->width = .88;
                                _o99->long_ = .4;
                                _o99->hold = -.2;
                                _o99->break_ = 1.7;
                                _o99;
                              }));
      _o81;
    });
    _o1;
  });
  DIFF = CFG->difficulty;
}
}  // namespace g
