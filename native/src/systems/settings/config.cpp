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
        _o3->air = 15.8;
        _o3->through = 7.;
        _o3->pressed = 1.25;
        _o3->turn = ({
          auto _o4 = mk<Turn2>();
          _o4->free = 1.;
          _o4->wait = .03;
          _o4->max = .06;
          _o4->err = .7;
          _o4->soft = .13;
          _o4->risk = .03;
          _o4->near = .64;
          _o4->step = .22;
          _o4->stepMax = .11;
          _o4;
        });
        _o3->style = ({
          auto _o5 = mk<Style>();
          _o5->skill = .72;
          _o5->heel = 2.3;
          _o5->heelOdds = .3;
          _o5->heelFar = 14.;
          _o5->heelMax = 11.5;
          _o5->outFar = 16.;
          _o5->outSpin = 30.;
          _o5->dinkFar = 21.;
          _o5->drive = 21.;
          _o5->curl = 70.;
          _o5->curlMin = 11.;
          _o5->curlMax = 32.;
          _o5->curlNear = 3.4;
          _o5->curlSkill = .76;
          _o5;
        });
        _o3;
      });
      _o2->shot = ({
        auto _o6 = mk<Shot>();
        _o6->err = .98;
        _o6->style = Dict<Ref<Style2>>::make()
                         .put(s_toe, ({
                                auto _o7 = mk<Style2>();
                                _o7->v = .95;
                                _o7->err = 1.08;
                                _o7->near = 1.7;
                                _o7->far = 16.;
                                _o7->try_ = .45;
                                _o7;
                              }))
                         .put(s_out, ({
                                auto _o8 = mk<Style2>();
                                _o8->v = .97;
                                _o8->err = 1.06;
                                _o8->sho = .74;
                                _o8->try_ = .5;
                                _o8->side = 46.;
                                _o8;
                              }))
                         .put(s_rabona, ({
                                auto _o9 = mk<Style2>();
                                _o9->v = .82;
                                _o9->err = 1.2;
                                _o9->dri = .78;
                                _o9->wf = .75;
                                _o9->sp = 5.;
                                _o9->room = 1.8;
                                _o9->try_ = .7;
                                _o9;
                              }))
                         .put(s_heel, ({
                                auto _o10 = mk<Style2>();
                                _o10->v = .66;
                                _o10->err = 1.15;
                                _o10->turn = 2.2;
                                _o10->far = 14.;
                                _o10;
                              }))
                         .put(s_fall, ({
                                auto _o11 = mk<Style2>();
                                _o11->v = .96;
                                _o11->err = 1.04;
                                _o11->bal = .36;
                                _o11->try_ = .75;
                                _o11->stun = .95;
                                _o11;
                              }));
        _o6->bal = ({
          auto _o12 = mk<Bal>();
          _o12->sway = .22;
          _o12->jolt = .7;
          _o12->time = .6;
          _o12->gap = .6;
          _o12;
        });
        _o6->base = 17.5;
        _o6->power = 18.;
        _o6->head = 13.;
        _o6->headPower = 5.;
        _o6->volley = ({
          auto _o13 = mk<Shots>();
          _o13->v = 1.04;
          _o13->err = 1.45;
          _o13;
        });
        _o6->half = ({
          auto _o14 = mk<Shots>();
          _o14->v = 1.09;
          _o14->err = 1.3;
          _o14;
        });
        _o6->first = ({
          auto _o15 = mk<First>();
          _o15->v = 1.05;
          _o15->err = 1.14;
          _o15;
        });
        _o6->contact = ({
          auto _o16 = mk<Contact2>();
          _o16->side = 9.;
          _o16->top = 8.;
          _o16->loss = .05;
          _o16;
        });
        _o6;
      });
      _o2->cross = ({
        auto _o17 = mk<Cross>();
        _o17->air = 17.5;
        _o17->curl = 46.;
        _o17->wide = 13.;
        _o17->deep = 24.;
        _o17->low = 1.25;
        _o17;
      });
      _o2->clear = ({
        auto _o18 = mk<Clear>();
        _o18->min = 30.;
        _o18->max = 46.;
        _o18->t = 2.3;
        _o18->near = 3.4;
        _o18;
      });
      _o2->net = ({
        auto _o19 = mk<Net>();
        _o19->depth = 2.05;
        _o19->give = .16;
        _o19->stiff = 900.;
        _o19->damp = 9.;
        _o19->back = 26.;
        _o19->slow = 7.;
        _o19->rub = 5.;
        _o19->max = .85;
        _o19;
      });
      _o2->decide = ({
        auto _o20 = mk<Decide>();
        _o20->shot = 1.;
        _o20->far = 19.;
        _o20->farCost = .007;
        _o20->pass = 1.;
        _o20->risk = .8;
        _o20->trust = ({
          auto _o21 = mk<Trust>();
          _o21->pass = .4;
          _o21->lob = .9;
          _o21->through = .74;
          _o21;
        });
        _o20->swap = .04;
        _o20->rush = ({
          auto _o22 = mk<Rush>();
          _o22->time = 9.;
          _o22->other = .5;
          _o22->trust = .8;
          _o22->far = .8;
          _o22->fwd = .003;
          _o22;
        });
        _o20->giveGo = .65;
        _o20->noise = .055;
        _o20->min = .075;
        _o20;
      });
      _o2;
    });
    _o1->difficulty = Arr<Ref<Diff>>({({
                                        auto _o23 = mk<Diff>();
                                        _o23->n = s217_;
                                        _o23->spd = .9;
                                        _o23->react = .42;
                                        _o23->read = .45;
                                        _o23->tack = .45;
                                        _o23->think = 1.7;
                                        _o23->err = 1.7;
                                        _o23->press = 3.2;
                                        _o23->loose = 2.;
                                        _o23;
                                      }),
                                      ({
                                        auto _o24 = mk<Diff>();
                                        _o24->n = s218_;
                                        _o24->spd = .96;
                                        _o24->react = .35;
                                        _o24->read = .7;
                                        _o24->tack = .65;
                                        _o24->think = 1.4;
                                        _o24->err = 1.4;
                                        _o24->press = 2.3;
                                        _o24->loose = 1.65;
                                        _o24;
                                      }),
                                      ({
                                        auto _o25 = mk<Diff>();
                                        _o25->n = s219_;
                                        _o25->spd = 1.;
                                        _o25->react = .25;
                                        _o25->read = 1.;
                                        _o25->tack = 1.;
                                        _o25->think = 1.;
                                        _o25->err = 1.;
                                        _o25->press = 1.4;
                                        _o25->loose = 1.15;
                                        _o25;
                                      }),
                                      ({
                                        auto _o26 = mk<Diff>();
                                        _o26->n = s220_;
                                        _o26->spd = 1.035;
                                        _o26->react = .17;
                                        _o26->read = 1.12;
                                        _o26->tack = 1.25;
                                        _o26->think = .75;
                                        _o26->err = .8;
                                        _o26->press = 1.;
                                        _o26->loose = 1.;
                                        _o26;
                                      })});
    _o1->duel = ({
      auto _o27 = mk<Duel>();
      _o27->weights = ({
        auto _o28 = mk<Weights>();
        _o28->def = 1.15;
        _o28->str = .5;
        _o28->bal = .55;
        _o28->speed = .35;
        _o28->timing = .7;
        _o28->angle = .9;
        _o28->tired = .4;
        _o28->body = .5;
        _o28;
      });
      _o27->stand = .3;
      _o27->slide = .55;
      _o27->rate = 2.3;
      _o27->readUser = 1.;
      _o27->rateUser = .9;
      _o27->ratePress = 2.5;
      _o27->rateJockey = 1.2;
      _o27->contain = ({
        auto _o29 = mk<Contain>();
        _o29->per = 8.;
        _o29->min = .16;
        _o29->max = .75;
        _o29->gap = 1.35;
        _o29->sprint = 5.;
        _o29;
      });
      _o27->front = ({
        auto _o30 = mk<Front>();
        _o30->sprint = 5.2;
        _o30->k = .55;
        _o30->max = 2.6;
        _o30->turn = .75;
        _o30;
      });
      _o27->foul = ({
        auto _o31 = mk<Foul>();
        _o31->back = .75;
        _o31->side = .22;
        _o31->near = 1.05;
        _o31->reach = .85;
        _o31;
      });
      _o27->shoulder = ({
        auto _o32 = mk<Shoulder>();
        _o32->min = 5.;
        _o32->str = .55;
        _o32->lose = .45;
        _o32->foul = .95;
        _o32;
      });
      _o27->battle = ({
        auto _o33 = mk<Battle>();
        _o33->reach = 1.02;
        _o33->from = 2.6;
        _o33->ball = 2.2;
        _o33->push = 15.;
        _o33->str = .9;
        _o33->bal = .5;
        _o33->mass = .012;
        _o33->stam = .3;
        _o33->owner = .06;
        _o33->slow = 1.6;
        _o33->jolt = 6.;
        _o33;
      });
      _o27->pull = ({
        auto _o34 = mk<Pull>();
        _o34->from = 4.2;
        _o34->rate = .9;
        _o34->t = .5;
        _o34->rest = 6.;
        _o34->hold = .55;
        _o34->foul = .05;
        _o34;
      });
      _o27->stumble = ({
        auto _o35 = mk<Stumble>();
        _o35->min = 11.3;
        _o35->fall = 14.;
        _o35->bal = 2.4;
        _o35->stun = .55;
        _o35;
      });
      _o27->brave = ({
        auto _o36 = mk<Brave>();
        _o36->far = 6.5;
        _o36->side = 1.7;
        _o36->base = .22;
        _o36->awr = .55;
        _o36->reach = .95;
        _o36->stop = .6;
        _o36->glance = .6;
        _o36->slide = ({
          auto _o37 = mk<Slide>();
          _o37->try_ = .55;
          _o37->far = 1.9;
          _o37->max = 5.;
          _o37->side = 2.5;
          _o37->v = 5.6;
          _o37;
        });
        _o36;
      });
      _o27->air = ({
        auto _o38 = mk<Air>();
        _o38->height = .035;
        _o38->str = .4;
        _o38->timing = .5;
        _o38->pos = .35;
        _o38->room = 1.25;
        _o38->push = 1.1;
        _o38;
      });
      _o27->rise = ({
        auto _o39 = mk<Rise>();
        _o39->slow = .38;
        _o39->near = 8.;
        _o39->quick = .45;
        _o39->stun = .7;
        _o39->foul = .6;
        _o39;
      });
      _o27;
    });
    _o1->keeper = ({
      auto _o40 = mk<Keeper>();
      _o40->react = .25;
      _o40->reactRange = .1;
      _o40->reactSkill = .25;
      _o40->see = .95;
      _o40->screen = .5;
      _o40->skill = 1.7;
      _o40->dive = ({
        auto _o41 = mk<Dive2>();
        _o41->from = .7;
        _o41->base = 4.4;
        _o41->gk = 1.7;
        _o41;
      });
      _o40->reach = ({
        auto _o42 = mk<Reach>();
        _o42->stand = .85;
        _o42->dive = .45;
        _o42->front = .42;
        _o42;
      });
      _o40->save = ({
        auto _o43 = mk<Save>();
        _o43->base = 1.12;
        _o43->speed = .0125;
        _o43->wide = .22;
        _o43->fly = .1;
        _o43->far = .5;
        _o43->gk = .8;
        _o43->from = .55;
        _o43->time = .3;
        _o43->max = .14;
        _o43;
      });
      _o40->out = ({
        auto _o44 = mk<Out>();
        _o44->k = .13;
        _o44->min = .7;
        _o44->max = 9.;
        _o44->shot = 38.;
        _o44->near = .9;
        _o44->slope = .035;
        _o44;
      });
      _o40->back = ({
        auto _o45 = mk<Back>();
        _o45->over = 2.1;
        _o45->line = .35;
        _o45->v = .85;
        _o45->from = .8;
        _o45;
      });
      _o40->feet = ({
        auto _o46 = mk<Feet>();
        _o46->far = 2.6;
        _o46->cost = .14;
        _o46;
      });
      _o40->again = ({
        auto _o47 = mk<Again>();
        _o47->near = 12.;
        _o47->at = .24;
        _o47;
      });
      _o40->sweep = ({
        auto _o48 = mk<Sweep>();
        _o48->margin = .3;
        _o48->far = 17.;
        _o48->bold = 6.;
        _o48;
      });
      _o40->reflex = ({
        auto _o49 = mk<Reflex>();
        _o49->far = 14.;
        _o49->t = .36;
        _o49->base = .3;
        _o49->rea = 1.4;
        _o49->gk = 1.1;
        _o49->wide = 1.75;
        _o49;
      });
      _o40->cross = ({
        auto _o50 = mk<Cross2>();
        _o50->margin = .3;
        _o50;
      });
      _o40->throw_ = 34.;
      _o40->hold = Arr<Num>({1.1, 2.2});
      _o40->grip = ({
        auto _o51 = mk<Grip>();
        _o51->v = 13.;
        _o51->k = .055;
        _o51->fly = .7;
        _o51;
      });
      _o40->parry = ({
        auto _o52 = mk<Parry>();
        _o52->p = .85;
        _o52->v = 15.;
        _o52->keep = .36;
        _o52->up = 9.;
        _o52;
      });
      _o40->inside = .55;
      _o40->gather = .16;
      _o40->safe = .45;
      _o40;
    });
    _o1->player = ({
      auto _o53 = mk<Player>();
      _o53->speed = ({
        auto _o54 = mk<Speed>();
        _o54->base = 6.6;
        _o54->pace = 1.9;
        _o54->tired = .12;
        _o54;
      });
      _o53->accel = ({
        auto _o55 = mk<Accel>();
        _o55->user = 17.;
        _o55->ai = 14.5;
        _o55->fade = .58;
        _o55->skill = .35;
        _o55->cut = 27.;
        _o55->root = 22.;
        _o55->turnFrom = .12;
        _o55->turnUser = 27.;
        _o55->turnAi = 18.;
        _o55;
      });
      _o53->fatigue = ({
        auto _o56 = mk<Fatigue>();
        _o56->acc = .2;
        _o56->react = .45;
        _o56->pass = .4;
        _o56->touch = .3;
        _o56;
      });
      _o53->air = ({
        auto _o57 = mk<Air2>();
        _o57->from = .08;
        _o57->to = .52;
        _o57->acc = 2.2;
        _o57->land = .55;
        _o57->end = .7;
        _o57->nod = 1.86;
        _o57->bike = ({
          auto _o58 = mk<Bike>();
          _o58->goal = 16.;
          _o58->low = 1.4;
          _o58->high = 2.1;
          _o58->near = .65;
          _o58->back = -.2;
          _o58->room = 1.1;
          _o58->try_ = .6;
          _o58;
        });
        _o57->dive = ({
          auto _o59 = mk<Dive3>();
          _o59->goal = 13.;
          _o59->low = .6;
          _o59->high = 1.5;
          _o59->near = .85;
          _o59->far = 1.7;
          _o59->body = .7;
          _o59->reach = 1.15;
          _o59->try_ = .6;
          _o59->top = 8.;
          _o59;
        });
        _o57;
      });
      _o53->brake = ({
        auto _o60 = mk<Brake>();
        _o60->user = 19.;
        _o60->ai = 16.5;
        _o60;
      });
      _o53->turn = ({
        auto _o61 = mk<Turn>();
        _o61->normal = 10.;
        _o61->fast = 15.;
        _o61->gain = 13.;
        _o61;
      });
      _o53->reaction = ({
        auto _o62 = mk<Reaction>();
        _o62->turn = .3;
        _o62->near = .45;
        _o62->step = 2.6;
        _o62->slow = .36;
        _o62->fast = .1;
        _o62;
      });
      _o53->control = ({
        auto _o63 = mk<Control>();
        _o63->reach = 1.05;
        _o63->stretch = .98;
        _o63->toe = .33;
        _o63->graze = .68;
        _o63->ready = .25;
        _o63->steal = 1.1;
        _o63->front = .035;
        _o63->meet = .66;
        _o63->closing = 1.2;
        _o63->body = .32;
        _o63->bodyTop = 1.6;
        _o63->head = .42;
        _o63->plant = .56;
        _o63->heel = .22;
        _o63->cushion = .26;
        _o63->absorb = 12.;
        _o63->step = 22.;
        _o63->push = .05;
        _o63->perSpeed = .085;
        _o63->loose = .55;
        _o63->lag = 12.;
        _o63->lagRun = 19.;
        _o63;
      });
      _o53->dribble = ({
        auto _o64 = mk<Dribble>();
        _o64->from = 1.8;
        _o64->drag = 5.;
        _o64->turn = .32;
        _o64->over = 2.4;
        _o64->under = .34;
        _o64->reach = 1.;
        _o64->lose = 1.9;
        _o64->time = .3;
        _o64->perSpeed = .068;
        _o64->chase = .8;
        _o64->fetch = .85;
        _o64->press = 2.6;
        _o64->tight = .62;
        _o64->acc = 14.;
        _o64->ahead = .42;
        _o64->reachPer = .015;
        _o64->err = .16;
        _o64->dash = 1.09;
        _o64->max = 13.5;
        _o64;
      });
      _o53->contact = ({
        auto _o65 = mk<Contact>();
        _o65->push = .7;
        _o65->ahead = .7;
        _o65->room = .95;
        _o65->steer = 20.;
        _o65;
      });
      _o53->touch = ({
        auto _o66 = mk<Touch2>();
        _o66->free = 10.3;
        _o66->rate = .035;
        _o66->max = .5;
        _o66->running = 1.35;
        _o66->pressed = 1.3;
        _o66->weak = 1.35;
        _o66->chest = 1.15;
        _o66->thigh = 1.1;
        _o66->head = 1.3;
        _o66->human = .55;
        _o66->time = .34;
        _o66->away = .55;
        _o66;
      });
      _o53;
    });
    _o1->root = ({
      auto _o67 = mk<Root>();
      _o67->step = .05;
      _o67->carry =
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
      _o67->aim = Dict<Arr<Num>>::make()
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
      _o67->side = Dict<Arr<Num>>::make()
                       .put(s_elast, Arr<Num>({0., -.4, -.7, -.3, .8, 2., 2.3, 1.7, .8, .2, 0.}))
                       .put(s_feint, Arr<Num>({.11, -.05, -.74, -1.44, -1.42, -.98, -.19, .48, .81, 1.18}))
                       .put(s_double, Arr<Num>({0., -.3, -.5, .2, 1.5, 2.6, 2.4, 1.3, .4}))
                       .put(s_sole, Arr<Num>({0., .5, 1.3, 2., 2.3, 2.1, 1.5, .8, .3, 0.}))
                       .put(s_nut, Arr<Num>({0., 0., .4, 1.2, 2., 2.1, 1.4, .6, 0.}))
                       .put(s_step, Arr<Num>({0., -.35, -.6, -.55, -.2, .25, .55, .6, .45, .25, .1, 0.}))
                       .put(s_spin, Arr<Num>({0., .25, .5, .6, .55, .4, .25, .1, 0., 0., 0.}));
      _o67->ahead = Dict<Arr<Num>>::make().put(s_drag, Arr<Num>({0., -.5, -1.1, -1.5, -1.5, -1.1, -.6, -.2, 0., 0., 0.}));
      _o67->stop = ({
        auto _o68 = mk<Stop>();
        _o68->base = 1.12;
        _o68->fade = .38;
        _o68;
      });
      _o67;
    });
    _o1->rules = ({
      auto _o69 = mk<Rules>();
      _o69->runUp = ({
        auto _o70 = mk<RunUp>();
        _o70->t = .42;
        _o70->back = 1.9;
        _o70->near = .5;
        _o70;
      });
      _o69->adv = ({
        auto _o71 = mk<Adv2>();
        _o71->t = 2.4;
        _o71->keep = 1.7;
        _o71->gain = .12;
        _o71->from = -12.;
        _o71->win = 9.;
        _o71;
      });
      _o69->lost = ({
        auto _o72 = mk<Lost>();
        _o72->base = .6;
        _o72->goal = .6;
        _o72->sub = .45;
        _o72->card = .5;
        _o72->foul = .12;
        _o72->pen = .8;
        _o72->max = 7.;
        _o72;
      });
      _o69->red = ({
        auto _o73 = mk<Red>();
        _o73->last = .6;
        _o73->lastFrom = 12.;
        _o73->slide = .05;
        _o73;
      });
      _o69->throwIn = .14;
      _o69->throw_ = ({
        auto _o74 = mk<Throw>();
        _o74->back = .95;
        _o74->run = .62;
        _o74->whip = .17;
        _o74;
      });
      _o69->ownGoal = 3.;
      _o69->kickoff = 1.9;
      _o69->quick = ({
        auto _o75 = mk<Quick>();
        _o75->near = 13.;
        _o75->at = 1.;
        _o75->min = .35;
        _o75->wait = .3;
        _o75->far = 26.;
        _o75->ai = .18;
        _o75->counter = .3;
        _o75->mind = .4;
        _o75;
      });
      _o69->injury = ({
        auto _o76 = mk<Injury>();
        _o76->foul = .16;
        _o76->slide = .3;
        _o76->fall = .05;
        _o76->tired = 1.;
        _o76->serious = .22;
        _o76->muscle = .9;
        _o76->sprint = 7.;
        _o76->fit = .62;
        _o76->knock = 14.;
        _o76->down = 4.4;
        _o76->lost = .9;
        _o76->slow = .84;
        _o76->limp = .55;
        _o76;
      });
      _o69;
    });
    _o1->team = ({
      auto _o77 = mk<Team>();
      _o77->chase = ({
        auto _o78 = mk<Chase>();
        _o78->logit = .3;
        _o78->giveUp = .12;
        _o78;
      });
      _o77->press = ({
        auto _o79 = mk<Press>();
        _o79->shadow = 1.1;
        _o79->counter = 2.;
        _o79->counterZone = 2.;
        _o79->cover = 5.2;
        _o79->coverBox = 3.;
        _o79->lane = .6;
        _o79->guard = 9.;
        _o79;
      });
      _o77->line = ({
        auto _o80 = mk<Line>();
        _o80->k = .55;
        _o80->back = 17.;
        _o80->min = -45.5;
        _o80->max = 7.;
        _o80->drop = 3.5;
        _o80->step = 3.;
        _o80->trackFrom = 16.;
        _o80->track = 3.;
        _o80->hurry = .96;
        _o80->flat = .8;
        _o80->out = 6.;
        _o80;
      });
      _o77->adapt = ({
        auto _o81 = mk<Adapt>();
        _o81->from = 5.;
        _o81->learn = .09;
        _o81->need = 9.;
        _o81->share = .24;
        _o81->shift = 4.;
        _o81->tight = .8;
        _o81;
      });
      _o77->support = ({
        auto _o82 = mk<Support>();
        _o82->wide = 24.;
        _o82->turn = .25;
        _o82->free = 3.6;
        _o82->open = .85;
        _o82->clear = 1.6;
        _o82->lane = 2.6;
        _o82->trap = 2.6;
        _o82;
      });
      _o77->mark = ({
        auto _o83 = mk<Mark>();
        _o83->zone = .8;
        _o83->mix = 1.;
        _o83->man = 1.3;
        _o83;
      });
      _o77->runs = ({
        auto _o84 = mk<Runs>();
        _o84->every = Arr<Num>({1.5, 2.8});
        _o84->max = 2.;
        _o84->decoy = .5;
        _o84->underlap = .45;
        _o84->drop = .22;
        _o84;
      });
      _o77->rest = ({
        auto _o85 = mk<Rest>();
        _o85->min = 3.;
        _o85;
      });
      _o77->orders = ({
        auto _o86 = mk<Orders>();
        _o86->max = 4.;
        _o86->press = .8;
        _o86->up = 7.;
        _o86->wait = 24.;
        _o86->tight = .96;
        _o86;
      });
      _o77->situation = ({
        auto _o87 = mk<Situation2>();
        _o87->final = 75.;
        _o87->lead = .8;
        _o87->trail = 1.;
        _o87->counter = 5.;
        _o87->mates = .4;
        _o87;
      });
      _o77->styles = Dict<Ref<Styles>>::make()
                         .put(s_balanced, ({
                                auto _o88 = mk<Styles>();
                                _o88->n = s250_;
                                _o88->press = 0.;
                                _o88->line = 0.;
                                _o88->fwd = .085;
                                _o88->runs = 1.;
                                _o88->width = 1.;
                                _o88->long_ = 0.;
                                _o88->hold = 0.;
                                _o88->break_ = 1.35;
                                _o88;
                              }))
                         .put(s_keep, ({
                                auto _o89 = mk<Styles>();
                                _o89->n = s252_;
                                _o89->press = 0.;
                                _o89->line = 2.;
                                _o89->fwd = .05;
                                _o89->runs = 1.5;
                                _o89->width = 1.;
                                _o89->long_ = -.5;
                                _o89->hold = 1.;
                                _o89->break_ = .7;
                                _o89;
                              }))
                         .put(s_counter, ({
                                auto _o90 = mk<Styles>();
                                _o90->n = s254_;
                                _o90->press = 0.;
                                _o90->line = -3.;
                                _o90->fwd = .12;
                                _o90->runs = .6;
                                _o90->width = .95;
                                _o90->long_ = .15;
                                _o90->hold = -.5;
                                _o90->break_ = 2.1;
                                _o90;
                              }))
                         .put(s_long, ({
                                auto _o91 = mk<Styles>();
                                _o91->n = s256_;
                                _o91->press = 0.;
                                _o91->line = -5.;
                                _o91->fwd = .135;
                                _o91->runs = .7;
                                _o91->width = .92;
                                _o91->long_ = 1.;
                                _o91->hold = -.6;
                                _o91->break_ = 1.9;
                                _o91;
                              }))
                         .put(s_wings, ({
                                auto _o92 = mk<Styles>();
                                _o92->n = s258_;
                                _o92->press = 0.;
                                _o92->line = 0.;
                                _o92->fwd = .085;
                                _o92->runs = 1.;
                                _o92->width = 1.1;
                                _o92->long_ = .2;
                                _o92->hold = 0.;
                                _o92->break_ = 1.35;
                                _o92;
                              }))
                         .put(s_high, ({
                                auto _o93 = mk<Styles>();
                                _o93->n = s260_;
                                _o93->press = .8;
                                _o93->line = 5.;
                                _o93->fwd = .095;
                                _o93->runs = .9;
                                _o93->width = 1.;
                                _o93->long_ = -.1;
                                _o93->hold = 0.;
                                _o93->break_ = 1.5;
                                _o93;
                              }))
                         .put(s_deep, ({
                                auto _o94 = mk<Styles>();
                                _o94->n = s262_;
                                _o94->press = -.8;
                                _o94->line = -7.;
                                _o94->fwd = .1;
                                _o94->runs = 1.1;
                                _o94->width = .88;
                                _o94->long_ = .4;
                                _o94->hold = -.2;
                                _o94->break_ = 1.7;
                                _o94;
                              }));
      _o77;
    });
    _o1;
  });
  DIFF = CFG->difficulty;
}
}  // namespace g
