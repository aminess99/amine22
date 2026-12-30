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
        _o21->face = 1.;
        _o21->keep = .13;
        _o21->early = .03;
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
      _o28->patient = .5;
      _o28->instinct = ({
        auto _o29 = mk<Instinct>();
        _o29->t = .2;
        _o29->body = .4;
        _o29->late = .8;
        _o29;
      });
      _o28->tight = ({
        auto _o30 = mk<Tight>();
        _o30->gap = .6;
        _o30->k = 2.2;
        _o30->min = .4;
        _o30->max = 2.;
        _o30;
      });
      _o28->weights = ({
        auto _o31 = mk<Weights>();
        _o31->def = 1.15;
        _o31->str = 1.35;
        _o31->bal = 1.;
        _o31->speed = .35;
        _o31->timing = .7;
        _o31->angle = .9;
        _o31->tired = .4;
        _o31->body = .5;
        _o31;
      });
      _o28->stand = .3;
      _o28->slide = .55;
      _o28->rate = 2.3;
      _o28->readUser = 1.;
      _o28->rateUser = .9;
      _o28->ratePress = 2.5;
      _o28->rateJockey = 1.2;
      _o28->contain = ({
        auto _o32 = mk<Contain>();
        _o32->per = 8.;
        _o32->min = .16;
        _o32->max = .75;
        _o32->gap = 1.35;
        _o32->sprint = 5.;
        _o32;
      });
      _o28->front = ({
        auto _o33 = mk<Front>();
        _o33->sprint = 5.2;
        _o33->k = .55;
        _o33->max = 2.6;
        _o33->turn = .75;
        _o33;
      });
      _o28->foul = ({
        auto _o34 = mk<Foul>();
        _o34->back = .75;
        _o34->side = .22;
        _o34->near = 1.05;
        _o34->reach = .85;
        _o34;
      });
      _o28->shoulder = ({
        auto _o35 = mk<Shoulder>();
        _o35->min = 5.;
        _o35->str = .55;
        _o35->lose = .45;
        _o35->foul = .95;
        _o35;
      });
      _o28->battle = ({
        auto _o36 = mk<Battle>();
        _o36->win = 3.2;
        _o36->reach = 1.08;
        _o36->from = 2.6;
        _o36->ball = 2.2;
        _o36->push = 19.;
        _o36->str = 1.6;
        _o36->bal = .9;
        _o36->mass = .012;
        _o36->stam = .3;
        _o36->owner = .06;
        _o36->slow = 2.8;
        _o36->jolt = 11.;
        _o36;
      });
      _o28->pull = ({
        auto _o37 = mk<Pull>();
        _o37->from = 4.2;
        _o37->rate = .9;
        _o37->t = .5;
        _o37->rest = 6.;
        _o37->hold = .55;
        _o37->foul = .05;
        _o37;
      });
      _o28->stumble = ({
        auto _o38 = mk<Stumble>();
        _o38->min = 11.3;
        _o38->fall = 14.;
        _o38->bal = 2.4;
        _o38->stun = .55;
        _o38;
      });
      _o28->brave = ({
        auto _o39 = mk<Brave>();
        _o39->far = 6.5;
        _o39->side = 1.7;
        _o39->base = .22;
        _o39->awr = .55;
        _o39->reach = .95;
        _o39->stop = .6;
        _o39->glance = .6;
        _o39->slide = ({
          auto _o40 = mk<Slide>();
          _o40->try_ = .55;
          _o40->far = 1.9;
          _o40->max = 5.;
          _o40->side = 2.5;
          _o40->v = 5.6;
          _o40;
        });
        _o39;
      });
      _o28->air = ({
        auto _o41 = mk<Air>();
        _o41->height = .035;
        _o41->str = .4;
        _o41->timing = .5;
        _o41->pos = .35;
        _o41->room = 1.25;
        _o41->push = 1.1;
        _o41;
      });
      _o28->rise = ({
        auto _o42 = mk<Rise>();
        _o42->slow = .38;
        _o42->near = 8.;
        _o42->quick = .45;
        _o42->stun = .7;
        _o42->foul = .6;
        _o42;
      });
      _o28;
    });
    _o1->keeper = ({
      auto _o43 = mk<Keeper>();
      _o43->react = .25;
      _o43->reactRange = .1;
      _o43->reactSkill = .25;
      _o43->see = .95;
      _o43->screen = .5;
      _o43->skill = 1.7;
      _o43->dive = ({
        auto _o44 = mk<Dive2>();
        _o44->from = .7;
        _o44->base = 4.4;
        _o44->gk = 1.7;
        _o44;
      });
      _o43->reach = ({
        auto _o45 = mk<Reach>();
        _o45->stand = .85;
        _o45->dive = .45;
        _o45->front = .42;
        _o45;
      });
      _o43->save = ({
        auto _o46 = mk<Save>();
        _o46->base = 1.12;
        _o46->speed = .0125;
        _o46->wide = .22;
        _o46->fly = .1;
        _o46->far = .5;
        _o46->gk = .8;
        _o46->from = .55;
        _o46->time = .3;
        _o46->max = .14;
        _o46;
      });
      _o43->touch = ({
        auto _o47 = mk<Touch2>();
        _o47->late = .46;
        _o47->chest = .3;
        _o47->stand = .72;
        _o47->dive = .28;
        _o47->keep = Arr<Num>({.45, .8});
        _o47->side = Arr<Num>({.8, 4.});
        _o47;
      });
      _o43->out = ({
        auto _o48 = mk<Out>();
        _o48->close = 11.;
        _o48->gap = 2.3;
        _o48->most = 5.5;
        _o48->k = .13;
        _o48->min = .7;
        _o48->max = 9.;
        _o48->shot = 38.;
        _o48->near = .9;
        _o48->slope = .035;
        _o48;
      });
      _o43->back = ({
        auto _o49 = mk<Back>();
        _o49->over = 2.1;
        _o49->line = .35;
        _o49->v = .85;
        _o49->from = .8;
        _o49;
      });
      _o43->feet = ({
        auto _o50 = mk<Feet>();
        _o50->far = 2.6;
        _o50->cost = .14;
        _o50;
      });
      _o43->again = ({
        auto _o51 = mk<Again>();
        _o51->near = 12.;
        _o51->at = .24;
        _o51;
      });
      _o43->sweep = ({
        auto _o52 = mk<Sweep>();
        _o52->margin = .3;
        _o52->far = 17.;
        _o52->bold = 6.;
        _o52;
      });
      _o43->reflex = ({
        auto _o53 = mk<Reflex>();
        _o53->last = .2;
        _o53->beat = 2.6;
        _o53->weak = .35;
        _o53->far = 14.;
        _o53->t = .36;
        _o53->base = .3;
        _o53->rea = 1.4;
        _o53->gk = 1.1;
        _o53->wide = 1.75;
        _o53;
      });
      _o43->cross = ({
        auto _o54 = mk<Cross2>();
        _o54->margin = .3;
        _o54;
      });
      _o43->throw_ = 34.;
      _o43->hold = Arr<Num>({1.1, 2.2});
      _o43->grip = ({
        auto _o55 = mk<Grip>();
        _o55->v = 13.;
        _o55->k = .055;
        _o55->fly = .7;
        _o55;
      });
      _o43->parry = ({
        auto _o56 = mk<Parry>();
        _o56->p = .85;
        _o56->v = 15.;
        _o56->keep = .36;
        _o56->up = 9.;
        _o56;
      });
      _o43->inside = .55;
      _o43->gather = .16;
      _o43->safe = .45;
      _o43;
    });
    _o1->player = ({
      auto _o57 = mk<Player>();
      _o57->speed = ({
        auto _o58 = mk<Speed>();
        _o58->base = 6.6;
        _o58->pace = 1.9;
        _o58->tired = .12;
        _o58;
      });
      _o57->accel = ({
        auto _o59 = mk<Accel>();
        _o59->user = 17.;
        _o59->ai = 14.5;
        _o59->fade = .58;
        _o59->skill = .35;
        _o59->cut = 27.;
        _o59->root = 22.;
        _o59->turnFrom = .12;
        _o59->turnUser = 27.;
        _o59->turnAi = 18.;
        _o59->late = ({
          auto _o60 = mk<Late2>();
          _o60->from = 2.4;
          _o60->to = 6.6;
          _o60->user = 1.9;
          _o60->ai = 1.4;
          _o60->skill = 2.2;
          _o60->boost = 2.6;
          _o60;
        });
        _o59->eta = ({
          auto _o61 = mk<Eta>();
          _o61->mid = 5.;
          _o61->low = 8.2;
          _o61->high = 2.6;
          _o61;
        });
        _o59;
      });
      _o57->fatigue = ({
        auto _o62 = mk<Fatigue>();
        _o62->acc = .2;
        _o62->react = .45;
        _o62->pass = .4;
        _o62->touch = .3;
        _o62;
      });
      _o57->puff = ({
        auto _o63 = mk<Puff>();
        _o63->v = 6.2;
        _o63->t = 3.6;
        _o63->back = 5.;
        _o63->chase = .55;
        _o63->low = .4;
        _o63->pass = .4;
        _o63->shot = .35;
        _o63->skill = .08;
        _o63->dash = .25;
        _o63->ai = .03;
        _o63;
      });
      _o57->air = ({
        auto _o64 = mk<Air2>();
        _o64->from = .08;
        _o64->to = .52;
        _o64->acc = 2.2;
        _o64->land = .55;
        _o64->end = .7;
        _o64->nod = 1.86;
        _o64->bike = ({
          auto _o65 = mk<Bike>();
          _o65->goal = 16.;
          _o65->low = 1.4;
          _o65->high = 2.1;
          _o65->near = .65;
          _o65->back = -.2;
          _o65->room = 1.1;
          _o65->try_ = .6;
          _o65;
        });
        _o64->dive = ({
          auto _o66 = mk<Dive3>();
          _o66->goal = 13.;
          _o66->low = .6;
          _o66->high = 1.5;
          _o66->near = .85;
          _o66->far = 1.7;
          _o66->body = .7;
          _o66->reach = 1.15;
          _o66->try_ = .6;
          _o66->top = 8.;
          _o66;
        });
        _o64;
      });
      _o57->brake = ({
        auto _o67 = mk<Brake>();
        _o67->user = 19.;
        _o67->ai = 16.5;
        _o67;
      });
      _o57->turn = ({
        auto _o68 = mk<Turn>();
        _o68->normal = 10.;
        _o68->fast = 15.;
        _o68->gain = 13.;
        _o68;
      });
      _o57->reaction = ({
        auto _o69 = mk<Reaction>();
        _o69->shy = 3.5;
        _o69->last = .1;
        _o69->come = 6.6;
        _o69->side = 1.3;
        _o69->pull = 1.;
        _o69->turn = .3;
        _o69->near = .45;
        _o69->step = 2.6;
        _o69->slow = .36;
        _o69->fast = .1;
        _o69;
      });
      _o57->control = ({
        auto _o70 = mk<Control>();
        _o70->reach = 1.05;
        _o70->stretch = .98;
        _o70->toe = .33;
        _o70->graze = .68;
        _o70->ready = .25;
        _o70->steal = 1.1;
        _o70->front = .035;
        _o70->meet = .66;
        _o70->closing = 1.2;
        _o70->body = .32;
        _o70->bodyTop = 1.6;
        _o70->head = .42;
        _o70->plant = .56;
        _o70->heel = .22;
        _o70->cushion = .26;
        _o70->absorb = 12.;
        _o70->step = 22.;
        _o70->adjust = 4.2;
        _o70->push = .05;
        _o70->perSpeed = .085;
        _o70->loose = .55;
        _o70->lag = 12.;
        _o70->lagRun = 19.;
        _o70;
      });
      _o57->dribble = ({
        auto _o71 = mk<Dribble>();
        _o71->from = 1.8;
        _o71->drag = 5.;
        _o71->turn = .32;
        _o71->over = 2.4;
        _o71->under = .34;
        _o71->reach = 1.;
        _o71->lose = 1.9;
        _o71->lost = 2.7;
        _o71->free = 1.2;
        _o71->time = .3;
        _o71->perSpeed = .068;
        _o71->chase = .8;
        _o71->fetch = .85;
        _o71->press = 2.6;
        _o71->tight = .62;
        _o71->acc = 14.;
        _o71->ahead = .42;
        _o71->reachPer = .015;
        _o71->err = .16;
        _o71->dash = 1.09;
        _o71->max = 13.5;
        _o71->lift = .084;
        _o71->shaken = 3.;
        _o71->still = ({
          auto _o72 = mk<Still>();
          _o72->at = .44;
          _o72->free = .26;
          _o72->rest = .38;
          _o72->t = .3;
          _o72->v = 1.;
          _o72->max = 3.;
          _o72;
        });
        _o71;
      });
      _o57->contact = ({
        auto _o73 = mk<Contact>();
        _o73->keeper = 1.6;
        _o73->gap = .8;
        _o73->idle = ({
          auto _o74 = mk<Idle>();
          _o74->room = .82;
          _o74->low = 1.05;
          _o74->v = 3.;
          _o74;
        });
        _o73->push = .7;
        _o73->ahead = .7;
        _o73->room = .95;
        _o73->steer = 20.;
        _o73;
      });
      _o57->touch = ({
        auto _o75 = mk<Touch3>();
        _o75->err = .165;
        _o75->mid = .78;
        _o75->skill = 7.;
        _o75->fast = 13.;
        _o75->absorb = 45.;
        _o75->hold = .09;
        _o75->run = .32;
        _o75->settle = .3;
        _o75->ahead = .05;
        _o75->side = 1.1;
        _o75->pop = 15.;
        _o75->wild = 4.;
        _o75->again = 3.;
        _o75->steer = .22;
        _o75->near = .8;
        _o75->gain = 2.4;
        _o75->top = 12.;
        _o75->heavy = 2.4;
        _o75->shaken = .7;
        _o75->running = 1.35;
        _o75->pressed = 1.3;
        _o75->weak = 1.35;
        _o75->chest = 1.15;
        _o75->thigh = 1.1;
        _o75->head = 1.3;
        _o75->human = .55;
        _o75->time = .34;
        _o75;
      });
      _o57;
    });
    _o1->root = ({
      auto _o76 = mk<Root>();
      _o76->step = .05;
      _o76->carry =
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
      _o76->aim = Dict<Arr<Num>>::make()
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
      _o76->side = Dict<Arr<Num>>::make()
                       .put(s_elast, Arr<Num>({0., -.4, -.7, -.3, .8, 2., 2.3, 1.7, .8, .2, 0.}))
                       .put(s_feint, Arr<Num>({.11, -.05, -.74, -1.44, -1.42, -.98, -.19, .48, .81, 1.18}))
                       .put(s_double, Arr<Num>({0., -.3, -.5, .2, 1.5, 2.6, 2.4, 1.3, .4}))
                       .put(s_sole, Arr<Num>({0., .5, 1.3, 2., 2.3, 2.1, 1.5, .8, .3, 0.}))
                       .put(s_nut, Arr<Num>({0., 0., .4, 1.2, 2., 2.1, 1.4, .6, 0.}))
                       .put(s_step, Arr<Num>({0., -.35, -.6, -.55, -.2, .25, .55, .6, .45, .25, .1, 0.}))
                       .put(s_spin, Arr<Num>({0., .25, .5, .6, .55, .4, .25, .1, 0., 0., 0.}));
      _o76->ahead = Dict<Arr<Num>>::make().put(s_drag, Arr<Num>({0., -.5, -1.1, -1.5, -1.5, -1.1, -.6, -.2, 0., 0., 0.}));
      _o76->stop = ({
        auto _o77 = mk<Stop>();
        _o77->base = 1.12;
        _o77->fade = .38;
        _o77;
      });
      _o76;
    });
    _o1->rules = ({
      auto _o78 = mk<Rules>();
      _o78->runUp = ({
        auto _o79 = mk<RunUp>();
        _o79->t = .42;
        _o79->back = 1.9;
        _o79->near = .5;
        _o79;
      });
      _o78->adv = ({
        auto _o80 = mk<Adv2>();
        _o80->t = 2.4;
        _o80->keep = 1.7;
        _o80->gain = .12;
        _o80->from = -12.;
        _o80->win = 9.;
        _o80;
      });
      _o78->lost = ({
        auto _o81 = mk<Lost>();
        _o81->base = .6;
        _o81->goal = .6;
        _o81->sub = .45;
        _o81->card = .5;
        _o81->foul = .12;
        _o81->pen = .8;
        _o81->max = 7.;
        _o81;
      });
      _o78->red = ({
        auto _o82 = mk<Red>();
        _o82->last = .6;
        _o82->lastFrom = 12.;
        _o82->slide = .05;
        _o82;
      });
      _o78->throwIn = .14;
      _o78->throw_ = ({
        auto _o83 = mk<Throw>();
        _o83->back = .95;
        _o83->run = .62;
        _o83->whip = .17;
        _o83;
      });
      _o78->ownGoal = 3.;
      _o78->kickoff = 1.9;
      _o78->quick = ({
        auto _o84 = mk<Quick>();
        _o84->near = 13.;
        _o84->at = 1.;
        _o84->min = .35;
        _o84->wait = .3;
        _o84->far = 26.;
        _o84->ai = .18;
        _o84->counter = .3;
        _o84->mind = .4;
        _o84;
      });
      _o78->injury = ({
        auto _o85 = mk<Injury>();
        _o85->foul = .16;
        _o85->slide = .3;
        _o85->fall = .05;
        _o85->tired = 1.;
        _o85->serious = .22;
        _o85->muscle = .9;
        _o85->sprint = 7.;
        _o85->fit = .62;
        _o85->knock = 14.;
        _o85->down = 4.4;
        _o85->lost = .9;
        _o85->slow = .84;
        _o85->limp = .55;
        _o85;
      });
      _o78;
    });
    _o1->team = ({
      auto _o86 = mk<Team>();
      _o86->crowd = ({
        auto _o87 = mk<Crowd>();
        _o87->att = 8.;
        _o87->def = 5.5;
        _o87->leave = 5.;
        _o87;
      });
      _o86->chase = ({
        auto _o88 = mk<Chase>();
        _o88->hunt = 3.2;
        _o88->close = 2.8;
        _o88->mine = 1.8;
        _o88->logit = .3;
        _o88->giveUp = .12;
        _o88;
      });
      _o86->press = ({
        auto _o89 = mk<Press>();
        _o89->shadow = 1.1;
        _o89->counter = 2.;
        _o89->counterZone = 2.;
        _o89->cover = 6.2;
        _o89->coverBox = 3.;
        _o89->lane = .6;
        _o89->guard = 9.;
        _o89->settle = .5;
        _o89->calm = .8;
        _o89->read = 1.2;
        _o89->tilt = .5;
        _o89;
      });
      _o86->line = ({
        auto _o90 = mk<Line>();
        _o90->k = .55;
        _o90->back = 17.;
        _o90->min = -45.5;
        _o90->max = 7.;
        _o90->drop = 3.5;
        _o90->step = 3.;
        _o90->trackFrom = 16.;
        _o90->track = 3.;
        _o90->hurry = .96;
        _o90->flat = .8;
        _o90->out = 6.;
        _o90;
      });
      _o86->adapt = ({
        auto _o91 = mk<Adapt>();
        _o91->from = 5.;
        _o91->learn = .09;
        _o91->need = 9.;
        _o91->share = .24;
        _o91->shift = 4.;
        _o91->tight = .8;
        _o91;
      });
      _o86->support = ({
        auto _o92 = mk<Support>();
        _o92->wide = 24.;
        _o92->turn = .5;
        _o92->free = 3.6;
        _o92->open = .85;
        _o92->clear = 1.6;
        _o92->lane = 2.6;
        _o92->trap = 2.6;
        _o92->ahead = .4;
        _o92->reach = .7;
        _o92->grow = .1;
        _o92->hid = .1;
        _o92->hide = 2.5;
        _o92->move = .35;
        _o92->stay = 1.5;
        _o92->many = 3.;
        _o92->near = 7.;
        _o92->far = 19.;
        _o92->lead = .4;
        _o92;
      });
      _o86->mark = ({
        auto _o93 = mk<Mark>();
        _o93->zone = .8;
        _o93->mix = 1.;
        _o93->man = 1.3;
        _o93;
      });
      _o86->runs = ({
        auto _o94 = mk<Runs>();
        _o94->every = Arr<Num>({1.5, 2.8});
        _o94->max = 2.;
        _o94->decoy = .5;
        _o94->fake = ({
          auto _o95 = mk<Fake>();
          _o95->near = 2.4;
          _o95->t = .4;
          _o95->v = 3.2;
          _o95->odds = .7;
          _o95;
        });
        _o94->underlap = .45;
        _o94->drop = .22;
        _o94;
      });
      _o86->rest = ({
        auto _o96 = mk<Rest>();
        _o96->min = 3.;
        _o96;
      });
      _o86->orders = ({
        auto _o97 = mk<Orders>();
        _o97->max = 4.;
        _o97->press = .8;
        _o97->up = 7.;
        _o97->wait = 24.;
        _o97->tight = .96;
        _o97;
      });
      _o86->situation = ({
        auto _o98 = mk<Situation2>();
        _o98->final = 75.;
        _o98->lead = .8;
        _o98->trail = 1.;
        _o98->counter = 5.;
        _o98->mates = .4;
        _o98;
      });
      _o86->styles = Dict<Ref<Styles>>::make()
                         .put(s_balanced, ({
                                auto _o99 = mk<Styles>();
                                _o99->win = 4.5;
                                _o99->hunt = 2.;
                                _o99->n = s250_;
                                _o99->press = 0.;
                                _o99->line = 0.;
                                _o99->fwd = .085;
                                _o99->runs = 1.;
                                _o99->width = 1.;
                                _o99->long_ = 0.;
                                _o99->hold = 0.;
                                _o99->break_ = 1.35;
                                _o99;
                              }))
                         .put(s_keep, ({
                                auto _o100 = mk<Styles>();
                                _o100->win = 2.5;
                                _o100->hunt = 3.2;
                                _o100->n = s252_;
                                _o100->press = 0.;
                                _o100->line = 2.;
                                _o100->fwd = .05;
                                _o100->runs = 1.5;
                                _o100->width = 1.;
                                _o100->long_ = -.5;
                                _o100->hold = 1.;
                                _o100->break_ = .7;
                                _o100;
                              }))
                         .put(s_counter, ({
                                auto _o101 = mk<Styles>();
                                _o101->win = 6.;
                                _o101->hunt = 2.4;
                                _o101->n = s254_;
                                _o101->press = 0.;
                                _o101->line = -3.;
                                _o101->fwd = .12;
                                _o101->runs = .6;
                                _o101->width = .95;
                                _o101->long_ = .15;
                                _o101->hold = -.5;
                                _o101->break_ = 2.1;
                                _o101;
                              }))
                         .put(s_long, ({
                                auto _o102 = mk<Styles>();
                                _o102->win = 6.;
                                _o102->hunt = 1.2;
                                _o102->n = s256_;
                                _o102->press = 0.;
                                _o102->line = -5.;
                                _o102->fwd = .135;
                                _o102->runs = .7;
                                _o102->width = .92;
                                _o102->long_ = 1.;
                                _o102->hold = -.6;
                                _o102->break_ = 1.9;
                                _o102;
                              }))
                         .put(s_wings, ({
                                auto _o103 = mk<Styles>();
                                _o103->win = 4.5;
                                _o103->hunt = 2.;
                                _o103->n = s258_;
                                _o103->press = 0.;
                                _o103->line = 0.;
                                _o103->fwd = .085;
                                _o103->runs = 1.;
                                _o103->width = 1.1;
                                _o103->long_ = .2;
                                _o103->hold = 0.;
                                _o103->break_ = 1.35;
                                _o103;
                              }))
                         .put(s_high, ({
                                auto _o104 = mk<Styles>();
                                _o104->win = 4.5;
                                _o104->hunt = 3.6;
                                _o104->n = s260_;
                                _o104->press = .8;
                                _o104->line = 5.;
                                _o104->fwd = .095;
                                _o104->runs = .9;
                                _o104->width = 1.;
                                _o104->long_ = -.1;
                                _o104->hold = 0.;
                                _o104->break_ = 1.5;
                                _o104;
                              }))
                         .put(s_deep, ({
                                auto _o105 = mk<Styles>();
                                _o105->win = 5.5;
                                _o105->hunt = 1.2;
                                _o105->n = s262_;
                                _o105->press = -.8;
                                _o105->line = -7.;
                                _o105->fwd = .1;
                                _o105->runs = 1.1;
                                _o105->width = .88;
                                _o105->long_ = .4;
                                _o105->hold = -.2;
                                _o105->break_ = 1.7;
                                _o105;
                              }));
      _o86;
    });
    _o1;
  });
  DIFF = CFG->difficulty;
}
}  // namespace g
