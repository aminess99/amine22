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
        _o29->str = .85;
        _o29->bal = .7;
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
        _o34->reach = 1.02;
        _o34->from = 2.6;
        _o34->ball = 2.2;
        _o34->push = 19.;
        _o34->str = .9;
        _o34->bal = .5;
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
      _o41->out = ({
        auto _o45 = mk<Out>();
        _o45->k = .13;
        _o45->min = .7;
        _o45->max = 9.;
        _o45->shot = 38.;
        _o45->near = .9;
        _o45->slope = .035;
        _o45;
      });
      _o41->back = ({
        auto _o46 = mk<Back>();
        _o46->over = 2.1;
        _o46->line = .35;
        _o46->v = .85;
        _o46->from = .8;
        _o46;
      });
      _o41->feet = ({
        auto _o47 = mk<Feet>();
        _o47->far = 2.6;
        _o47->cost = .14;
        _o47;
      });
      _o41->again = ({
        auto _o48 = mk<Again>();
        _o48->near = 12.;
        _o48->at = .24;
        _o48;
      });
      _o41->sweep = ({
        auto _o49 = mk<Sweep>();
        _o49->margin = .3;
        _o49->far = 17.;
        _o49->bold = 6.;
        _o49;
      });
      _o41->reflex = ({
        auto _o50 = mk<Reflex>();
        _o50->far = 14.;
        _o50->t = .36;
        _o50->base = .3;
        _o50->rea = 1.4;
        _o50->gk = 1.1;
        _o50->wide = 1.75;
        _o50;
      });
      _o41->cross = ({
        auto _o51 = mk<Cross2>();
        _o51->margin = .3;
        _o51;
      });
      _o41->throw_ = 34.;
      _o41->hold = Arr<Num>({1.1, 2.2});
      _o41->grip = ({
        auto _o52 = mk<Grip>();
        _o52->v = 13.;
        _o52->k = .055;
        _o52->fly = .7;
        _o52;
      });
      _o41->parry = ({
        auto _o53 = mk<Parry>();
        _o53->p = .85;
        _o53->v = 15.;
        _o53->keep = .36;
        _o53->up = 9.;
        _o53;
      });
      _o41->inside = .55;
      _o41->gather = .16;
      _o41->safe = .45;
      _o41;
    });
    _o1->player = ({
      auto _o54 = mk<Player>();
      _o54->speed = ({
        auto _o55 = mk<Speed>();
        _o55->base = 6.6;
        _o55->pace = 1.9;
        _o55->tired = .12;
        _o55;
      });
      _o54->accel = ({
        auto _o56 = mk<Accel>();
        _o56->user = 17.;
        _o56->ai = 14.5;
        _o56->fade = .58;
        _o56->skill = .35;
        _o56->cut = 27.;
        _o56->root = 22.;
        _o56->turnFrom = .12;
        _o56->turnUser = 27.;
        _o56->turnAi = 18.;
        _o56;
      });
      _o54->fatigue = ({
        auto _o57 = mk<Fatigue>();
        _o57->acc = .2;
        _o57->react = .45;
        _o57->pass = .4;
        _o57->touch = .3;
        _o57;
      });
      _o54->air = ({
        auto _o58 = mk<Air2>();
        _o58->from = .08;
        _o58->to = .52;
        _o58->acc = 2.2;
        _o58->land = .55;
        _o58->end = .7;
        _o58->nod = 1.86;
        _o58->bike = ({
          auto _o59 = mk<Bike>();
          _o59->goal = 16.;
          _o59->low = 1.4;
          _o59->high = 2.1;
          _o59->near = .65;
          _o59->back = -.2;
          _o59->room = 1.1;
          _o59->try_ = .6;
          _o59;
        });
        _o58->dive = ({
          auto _o60 = mk<Dive3>();
          _o60->goal = 13.;
          _o60->low = .6;
          _o60->high = 1.5;
          _o60->near = .85;
          _o60->far = 1.7;
          _o60->body = .7;
          _o60->reach = 1.15;
          _o60->try_ = .6;
          _o60->top = 8.;
          _o60;
        });
        _o58;
      });
      _o54->brake = ({
        auto _o61 = mk<Brake>();
        _o61->user = 19.;
        _o61->ai = 16.5;
        _o61;
      });
      _o54->turn = ({
        auto _o62 = mk<Turn>();
        _o62->normal = 10.;
        _o62->fast = 15.;
        _o62->gain = 13.;
        _o62;
      });
      _o54->reaction = ({
        auto _o63 = mk<Reaction>();
        _o63->turn = .3;
        _o63->near = .45;
        _o63->step = 2.6;
        _o63->slow = .36;
        _o63->fast = .1;
        _o63;
      });
      _o54->control = ({
        auto _o64 = mk<Control>();
        _o64->reach = 1.05;
        _o64->stretch = .98;
        _o64->toe = .33;
        _o64->graze = .68;
        _o64->ready = .25;
        _o64->steal = 1.1;
        _o64->front = .035;
        _o64->meet = .66;
        _o64->closing = 1.2;
        _o64->body = .32;
        _o64->bodyTop = 1.6;
        _o64->head = .42;
        _o64->plant = .56;
        _o64->heel = .22;
        _o64->cushion = .26;
        _o64->absorb = 12.;
        _o64->step = 22.;
        _o64->adjust = 4.2;
        _o64->push = .05;
        _o64->perSpeed = .085;
        _o64->loose = .55;
        _o64->lag = 12.;
        _o64->lagRun = 19.;
        _o64;
      });
      _o54->dribble = ({
        auto _o65 = mk<Dribble>();
        _o65->from = 1.8;
        _o65->drag = 5.;
        _o65->turn = .32;
        _o65->over = 2.4;
        _o65->under = .34;
        _o65->reach = 1.;
        _o65->lose = 1.9;
        _o65->lost = 2.7;
        _o65->free = 1.2;
        _o65->time = .3;
        _o65->perSpeed = .068;
        _o65->chase = .8;
        _o65->fetch = .85;
        _o65->press = 2.6;
        _o65->tight = .62;
        _o65->acc = 14.;
        _o65->ahead = .42;
        _o65->reachPer = .015;
        _o65->err = .16;
        _o65->dash = 1.09;
        _o65->max = 13.5;
        _o65->lift = .084;
        _o65->shaken = 3.;
        _o65->still = ({
          auto _o66 = mk<Still>();
          _o66->at = .44;
          _o66->free = .26;
          _o66->rest = .38;
          _o66->t = .3;
          _o66->v = 1.;
          _o66->max = 3.;
          _o66;
        });
        _o65;
      });
      _o54->contact = ({
        auto _o67 = mk<Contact>();
        _o67->push = .7;
        _o67->ahead = .7;
        _o67->room = .95;
        _o67->steer = 20.;
        _o67;
      });
      _o54->touch = ({
        auto _o68 = mk<Touch2>();
        _o68->err = .165;
        _o68->mid = .78;
        _o68->skill = 7.;
        _o68->fast = 13.;
        _o68->absorb = 45.;
        _o68->hold = .09;
        _o68->run = .32;
        _o68->settle = .3;
        _o68->ahead = .05;
        _o68->side = 1.1;
        _o68->pop = 15.;
        _o68->wild = 4.;
        _o68->again = 3.;
        _o68->steer = .22;
        _o68->near = .8;
        _o68->gain = 2.4;
        _o68->top = 12.;
        _o68->heavy = 2.4;
        _o68->shaken = .7;
        _o68->running = 1.35;
        _o68->pressed = 1.3;
        _o68->weak = 1.35;
        _o68->chest = 1.15;
        _o68->thigh = 1.1;
        _o68->head = 1.3;
        _o68->human = .55;
        _o68->time = .34;
        _o68;
      });
      _o54;
    });
    _o1->root = ({
      auto _o69 = mk<Root>();
      _o69->step = .05;
      _o69->carry =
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
      _o69->aim = Dict<Arr<Num>>::make()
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
      _o69->side = Dict<Arr<Num>>::make()
                       .put(s_elast, Arr<Num>({0., -.4, -.7, -.3, .8, 2., 2.3, 1.7, .8, .2, 0.}))
                       .put(s_feint, Arr<Num>({.11, -.05, -.74, -1.44, -1.42, -.98, -.19, .48, .81, 1.18}))
                       .put(s_double, Arr<Num>({0., -.3, -.5, .2, 1.5, 2.6, 2.4, 1.3, .4}))
                       .put(s_sole, Arr<Num>({0., .5, 1.3, 2., 2.3, 2.1, 1.5, .8, .3, 0.}))
                       .put(s_nut, Arr<Num>({0., 0., .4, 1.2, 2., 2.1, 1.4, .6, 0.}))
                       .put(s_step, Arr<Num>({0., -.35, -.6, -.55, -.2, .25, .55, .6, .45, .25, .1, 0.}))
                       .put(s_spin, Arr<Num>({0., .25, .5, .6, .55, .4, .25, .1, 0., 0., 0.}));
      _o69->ahead = Dict<Arr<Num>>::make().put(s_drag, Arr<Num>({0., -.5, -1.1, -1.5, -1.5, -1.1, -.6, -.2, 0., 0., 0.}));
      _o69->stop = ({
        auto _o70 = mk<Stop>();
        _o70->base = 1.12;
        _o70->fade = .38;
        _o70;
      });
      _o69;
    });
    _o1->rules = ({
      auto _o71 = mk<Rules>();
      _o71->runUp = ({
        auto _o72 = mk<RunUp>();
        _o72->t = .42;
        _o72->back = 1.9;
        _o72->near = .5;
        _o72;
      });
      _o71->adv = ({
        auto _o73 = mk<Adv2>();
        _o73->t = 2.4;
        _o73->keep = 1.7;
        _o73->gain = .12;
        _o73->from = -12.;
        _o73->win = 9.;
        _o73;
      });
      _o71->lost = ({
        auto _o74 = mk<Lost>();
        _o74->base = .6;
        _o74->goal = .6;
        _o74->sub = .45;
        _o74->card = .5;
        _o74->foul = .12;
        _o74->pen = .8;
        _o74->max = 7.;
        _o74;
      });
      _o71->red = ({
        auto _o75 = mk<Red>();
        _o75->last = .6;
        _o75->lastFrom = 12.;
        _o75->slide = .05;
        _o75;
      });
      _o71->throwIn = .14;
      _o71->throw_ = ({
        auto _o76 = mk<Throw>();
        _o76->back = .95;
        _o76->run = .62;
        _o76->whip = .17;
        _o76;
      });
      _o71->ownGoal = 3.;
      _o71->kickoff = 1.9;
      _o71->quick = ({
        auto _o77 = mk<Quick>();
        _o77->near = 13.;
        _o77->at = 1.;
        _o77->min = .35;
        _o77->wait = .3;
        _o77->far = 26.;
        _o77->ai = .18;
        _o77->counter = .3;
        _o77->mind = .4;
        _o77;
      });
      _o71->injury = ({
        auto _o78 = mk<Injury>();
        _o78->foul = .16;
        _o78->slide = .3;
        _o78->fall = .05;
        _o78->tired = 1.;
        _o78->serious = .22;
        _o78->muscle = .9;
        _o78->sprint = 7.;
        _o78->fit = .62;
        _o78->knock = 14.;
        _o78->down = 4.4;
        _o78->lost = .9;
        _o78->slow = .84;
        _o78->limp = .55;
        _o78;
      });
      _o71;
    });
    _o1->team = ({
      auto _o79 = mk<Team>();
      _o79->chase = ({
        auto _o80 = mk<Chase>();
        _o80->logit = .3;
        _o80->giveUp = .12;
        _o80;
      });
      _o79->press = ({
        auto _o81 = mk<Press>();
        _o81->shadow = 1.1;
        _o81->counter = 2.;
        _o81->counterZone = 2.;
        _o81->cover = 5.2;
        _o81->coverBox = 3.;
        _o81->lane = .6;
        _o81->guard = 9.;
        _o81;
      });
      _o79->line = ({
        auto _o82 = mk<Line>();
        _o82->k = .55;
        _o82->back = 17.;
        _o82->min = -45.5;
        _o82->max = 7.;
        _o82->drop = 3.5;
        _o82->step = 3.;
        _o82->trackFrom = 16.;
        _o82->track = 3.;
        _o82->hurry = .96;
        _o82->flat = .8;
        _o82->out = 6.;
        _o82;
      });
      _o79->adapt = ({
        auto _o83 = mk<Adapt>();
        _o83->from = 5.;
        _o83->learn = .09;
        _o83->need = 9.;
        _o83->share = .24;
        _o83->shift = 4.;
        _o83->tight = .8;
        _o83;
      });
      _o79->support = ({
        auto _o84 = mk<Support>();
        _o84->wide = 24.;
        _o84->turn = .25;
        _o84->free = 3.6;
        _o84->open = .85;
        _o84->clear = 1.6;
        _o84->lane = 2.6;
        _o84->trap = 2.6;
        _o84;
      });
      _o79->mark = ({
        auto _o85 = mk<Mark>();
        _o85->zone = .8;
        _o85->mix = 1.;
        _o85->man = 1.3;
        _o85;
      });
      _o79->runs = ({
        auto _o86 = mk<Runs>();
        _o86->every = Arr<Num>({1.5, 2.8});
        _o86->max = 2.;
        _o86->decoy = .5;
        _o86->underlap = .45;
        _o86->drop = .22;
        _o86;
      });
      _o79->rest = ({
        auto _o87 = mk<Rest>();
        _o87->min = 3.;
        _o87;
      });
      _o79->orders = ({
        auto _o88 = mk<Orders>();
        _o88->max = 4.;
        _o88->press = .8;
        _o88->up = 7.;
        _o88->wait = 24.;
        _o88->tight = .96;
        _o88;
      });
      _o79->situation = ({
        auto _o89 = mk<Situation2>();
        _o89->final = 75.;
        _o89->lead = .8;
        _o89->trail = 1.;
        _o89->counter = 5.;
        _o89->mates = .4;
        _o89;
      });
      _o79->styles = Dict<Ref<Styles>>::make()
                         .put(s_balanced, ({
                                auto _o90 = mk<Styles>();
                                _o90->n = s250_;
                                _o90->press = 0.;
                                _o90->line = 0.;
                                _o90->fwd = .085;
                                _o90->runs = 1.;
                                _o90->width = 1.;
                                _o90->long_ = 0.;
                                _o90->hold = 0.;
                                _o90->break_ = 1.35;
                                _o90;
                              }))
                         .put(s_keep, ({
                                auto _o91 = mk<Styles>();
                                _o91->n = s252_;
                                _o91->press = 0.;
                                _o91->line = 2.;
                                _o91->fwd = .05;
                                _o91->runs = 1.5;
                                _o91->width = 1.;
                                _o91->long_ = -.5;
                                _o91->hold = 1.;
                                _o91->break_ = .7;
                                _o91;
                              }))
                         .put(s_counter, ({
                                auto _o92 = mk<Styles>();
                                _o92->n = s254_;
                                _o92->press = 0.;
                                _o92->line = -3.;
                                _o92->fwd = .12;
                                _o92->runs = .6;
                                _o92->width = .95;
                                _o92->long_ = .15;
                                _o92->hold = -.5;
                                _o92->break_ = 2.1;
                                _o92;
                              }))
                         .put(s_long, ({
                                auto _o93 = mk<Styles>();
                                _o93->n = s256_;
                                _o93->press = 0.;
                                _o93->line = -5.;
                                _o93->fwd = .135;
                                _o93->runs = .7;
                                _o93->width = .92;
                                _o93->long_ = 1.;
                                _o93->hold = -.6;
                                _o93->break_ = 1.9;
                                _o93;
                              }))
                         .put(s_wings, ({
                                auto _o94 = mk<Styles>();
                                _o94->n = s258_;
                                _o94->press = 0.;
                                _o94->line = 0.;
                                _o94->fwd = .085;
                                _o94->runs = 1.;
                                _o94->width = 1.1;
                                _o94->long_ = .2;
                                _o94->hold = 0.;
                                _o94->break_ = 1.35;
                                _o94;
                              }))
                         .put(s_high, ({
                                auto _o95 = mk<Styles>();
                                _o95->n = s260_;
                                _o95->press = .8;
                                _o95->line = 5.;
                                _o95->fwd = .095;
                                _o95->runs = .9;
                                _o95->width = 1.;
                                _o95->long_ = -.1;
                                _o95->hold = 0.;
                                _o95->break_ = 1.5;
                                _o95;
                              }))
                         .put(s_deep, ({
                                auto _o96 = mk<Styles>();
                                _o96->n = s262_;
                                _o96->press = -.8;
                                _o96->line = -7.;
                                _o96->fwd = .1;
                                _o96->runs = 1.1;
                                _o96->width = .88;
                                _o96->long_ = .4;
                                _o96->hold = -.2;
                                _o96->break_ = 1.7;
                                _o96;
                              }));
      _o79;
    });
    _o1;
  });
  DIFF = CFG->difficulty;
}
}  // namespace g
