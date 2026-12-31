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
        _o3->arrive = 9.6;
        _o3->stay = ({
          auto _o4 = mk<Stay>();
          _o4->n = 9.;
          _o4->spin = 4.;
          _o4->back = 36.;
          _o4->air = .06;
          _o4->short_ = .03;
          _o4->max = 3.1;
          _o4;
        });
        _o3->free = 5.8;
        _o3->lag = .0045;
        _o3->inside = ({
          auto _o5 = mk<Inside>();
          _o5->goal = 1.;
          _o5->side = 1.4;
          _o5->stop = .4;
          _o5->min = 2.6;
          _o5->k = 3.5;
          _o5->lob = 12.;
          _o5;
        });
        _o3->near = ({
          auto _o6 = mk<Near>();
          _o6->t = .75;
          _o6->min = .35;
          _o6->max = 1.5;
          _o6->mate = 1.15;
          _o6->far = 4.;
          _o6->from = 2.5;
          _o6->reach = .6;
          _o6->v = 4.6;
          _o6->user = 3.2;
          _o6->away = -.35;
          _o6;
        });
        _o3->weight = ({
          auto _o7 = mk<Weight>();
          _o7->near = 7.3;
          _o7->far = 12.4;
          _o7->from = 6.;
          _o7->over = 18.;
          _o7->press = 1.7;
          _o7->tight = 3.;
          _o7->open = 6.;
          _o7->calm = .8;
          _o7->run = .9;
          _o7->err = .24;
          _o7->bal = .6;
          _o7->skill = 9.;
          _o7->mid = .77;
          _o7->swing = .9;
          _o7;
        });
        _o3->air = 15.8;
        _o3->through = 7.;
        _o3->pressed = 1.25;
        _o3->turn = ({
          auto _o8 = mk<Turn2>();
          _o8->free = 1.;
          _o8->wait = .03;
          _o8->max = .06;
          _o8->err = .7;
          _o8->soft = .13;
          _o8->risk = .03;
          _o8->near = .64;
          _o8->step = .22;
          _o8->stepMax = .11;
          _o8;
        });
        _o3->style = ({
          auto _o9 = mk<Style>();
          _o9->skill = .72;
          _o9->heel = 2.3;
          _o9->heelOdds = .3;
          _o9->heelFar = 14.;
          _o9->heelMax = 11.5;
          _o9->outFar = 16.;
          _o9->outSpin = 30.;
          _o9->dinkFar = 21.;
          _o9->drive = 21.;
          _o9->low = 27.;
          _o9->far = 31.;
          _o9->lowAir = 20.5;
          _o9->lowLand = .76;
          _o9->lowBack = 30.;
          _o9->dinkBack = 18.;
          _o9->beyond = 6.5;
          _o9->curl = 70.;
          _o9->curlMin = 11.;
          _o9->curlMax = 32.;
          _o9->curlNear = 3.4;
          _o9->curlSkill = .76;
          _o9;
        });
        _o3;
      });
      _o2->thru = ({
        auto _o10 = mk<Thru>();
        _o10->tries = 5.;
        _o10->look = .12;
        _o10->deep = .06;
        _o10->behind = 1.2;
        _o10->fast = 8.5;
        _o10->slow = 3.5;
        _o10->early = .05;
        _o10->curlMin = 10.;
        _o10->curlSkill = .72;
        _o10->chipMin = 13.;
        _o10->chipSkill = .7;
        _o10->curl = 160.;
        _o10->wait = .9;
        _o10->away = .5;
        _o10->clear = .5;
        _o10->gap = 2.8;
        _o10->curlCost = .1;
        _o10->chipCost = .9;
        _o10->sweep = .08;
        _o10->flee = .15;
        _o10->keep = 7.;
        _o10->land = .72;
        _o10->bounce = .68;
        _o10->back = -8.;
        _o10->over = 1.9;
        _o10->react = .34;
        _o10->air = 12.5;
        _o10->up = .95;
        _o10->soon = .15;
        _o10->save = 1.4;
        _o10->edge = 1.25;
        _o10->out = .35;
        _o10->turn = 1.6;
        _o10->idle = 1.6;
        _o10->safe = .35;
        _o10->risk = 4.;
        _o10->grab = 2.2;
        _o10->jog = 4.4;
        _o10->hold = 2.6;
        _o10->reach = 1.3;
        _o10->let = 1.6;
        _o10->near = 30.;
        _o10->goal = 3.5;
        _o10->flow = 1.2;
        _o10->body = .55;
        _o10->cue = Arr<Num>({.22, .4});
        _o10->cueWorth = .16;
        _o10;
      });
      _o2->shot = ({
        auto _o11 = mk<Shot>();
        _o11->err = .98;
        _o11->style = Dict<Ref<Style2>>::make()
                          .put(s_toe, ({
                                 auto _o12 = mk<Style2>();
                                 _o12->v = .95;
                                 _o12->err = 1.08;
                                 _o12->near = 1.7;
                                 _o12->far = 16.;
                                 _o12->try_ = .45;
                                 _o12;
                               }))
                          .put(s_out, ({
                                 auto _o13 = mk<Style2>();
                                 _o13->v = .97;
                                 _o13->err = 1.06;
                                 _o13->sho = .74;
                                 _o13->try_ = .5;
                                 _o13->side = 46.;
                                 _o13;
                               }))
                          .put(s_rabona, ({
                                 auto _o14 = mk<Style2>();
                                 _o14->v = .82;
                                 _o14->err = 1.2;
                                 _o14->dri = .78;
                                 _o14->wf = .75;
                                 _o14->sp = 5.;
                                 _o14->room = 1.8;
                                 _o14->try_ = .7;
                                 _o14;
                               }))
                          .put(s_heel, ({
                                 auto _o15 = mk<Style2>();
                                 _o15->v = .66;
                                 _o15->err = 1.15;
                                 _o15->turn = 2.2;
                                 _o15->far = 14.;
                                 _o15;
                               }))
                          .put(s_fall, ({
                                 auto _o16 = mk<Style2>();
                                 _o16->v = .96;
                                 _o16->err = 1.04;
                                 _o16->bal = .36;
                                 _o16->try_ = .75;
                                 _o16->stun = .95;
                                 _o16;
                               }));
        _o11->bal = ({
          auto _o17 = mk<Bal>();
          _o17->sway = .22;
          _o17->jolt = .7;
          _o17->time = .6;
          _o17->gap = .6;
          _o17;
        });
        _o11->base = 17.5;
        _o11->power = 18.;
        _o11->head = 13.;
        _o11->headPower = 5.;
        _o11->volley = ({
          auto _o18 = mk<Shots>();
          _o18->v = 1.04;
          _o18->err = 1.45;
          _o18;
        });
        _o11->half = ({
          auto _o19 = mk<Shots>();
          _o19->v = 1.09;
          _o19->err = 1.3;
          _o19;
        });
        _o11->first = ({
          auto _o20 = mk<First>();
          _o20->v = 1.05;
          _o20->err = 1.14;
          _o20;
        });
        _o11->contact = ({
          auto _o21 = mk<Contact2>();
          _o21->side = 9.;
          _o21->top = 8.;
          _o21->loss = .05;
          _o21;
        });
        _o11;
      });
      _o2->cross = ({
        auto _o22 = mk<Cross>();
        _o22->back = 22.;
        _o22->air = 17.5;
        _o22->curl = 46.;
        _o22->wide = 13.;
        _o22->deep = 24.;
        _o22->low = 1.25;
        _o22;
      });
      _o2->clear = ({
        auto _o23 = mk<Clear>();
        _o23->min = 30.;
        _o23->max = 46.;
        _o23->t = 2.3;
        _o23->near = 3.4;
        _o23;
      });
      _o2->net = ({
        auto _o24 = mk<Net>();
        _o24->depth = 2.05;
        _o24->give = .16;
        _o24->stiff = 900.;
        _o24->damp = 9.;
        _o24->back = 26.;
        _o24->slow = 7.;
        _o24->rub = 5.;
        _o24->max = .85;
        _o24;
      });
      _o2->decide = ({
        auto _o25 = mk<Decide>();
        _o25->shot = 1.;
        _o25->far = 19.;
        _o25->farCost = .007;
        _o25->pass = 1.;
        _o25->risk = .8;
        _o25->trust = ({
          auto _o26 = mk<Trust>();
          _o26->pass = .4;
          _o26->lob = .9;
          _o26->through = .74;
          _o26;
        });
        _o25->swap = .04;
        _o25->rush = ({
          auto _o27 = mk<Rush>();
          _o27->time = 9.;
          _o27->other = .5;
          _o27->trust = .8;
          _o27->far = .8;
          _o27->fwd = .003;
          _o27;
        });
        _o25->giveGo = .65;
        _o25->noise = .055;
        _o25->min = .075;
        _o25->face = 1.;
        _o25->keep = .2;
        _o25->early = .03;
        _o25;
      });
      _o2;
    });
    _o1->difficulty = Arr<Ref<Diff>>({({
                                        auto _o28 = mk<Diff>();
                                        _o28->n = s217_;
                                        _o28->spd = .9;
                                        _o28->react = .42;
                                        _o28->read = .45;
                                        _o28->tack = .45;
                                        _o28->think = 1.7;
                                        _o28->err = 1.7;
                                        _o28->press = 3.2;
                                        _o28->loose = 2.;
                                        _o28;
                                      }),
                                      ({
                                        auto _o29 = mk<Diff>();
                                        _o29->n = s218_;
                                        _o29->spd = .96;
                                        _o29->react = .35;
                                        _o29->read = .7;
                                        _o29->tack = .65;
                                        _o29->think = 1.4;
                                        _o29->err = 1.4;
                                        _o29->press = 2.3;
                                        _o29->loose = 1.65;
                                        _o29;
                                      }),
                                      ({
                                        auto _o30 = mk<Diff>();
                                        _o30->n = s219_;
                                        _o30->spd = 1.;
                                        _o30->react = .25;
                                        _o30->read = 1.;
                                        _o30->tack = 1.;
                                        _o30->think = 1.;
                                        _o30->err = 1.;
                                        _o30->press = 1.4;
                                        _o30->loose = 1.15;
                                        _o30;
                                      }),
                                      ({
                                        auto _o31 = mk<Diff>();
                                        _o31->n = s220_;
                                        _o31->spd = 1.035;
                                        _o31->react = .17;
                                        _o31->read = 1.12;
                                        _o31->tack = 1.25;
                                        _o31->think = .75;
                                        _o31->err = .8;
                                        _o31->press = 1.;
                                        _o31->loose = 1.;
                                        _o31;
                                      })});
    _o1->duel = ({
      auto _o32 = mk<Duel>();
      _o32->patient = .5;
      _o32->instinct = ({
        auto _o33 = mk<Instinct>();
        _o33->t = .2;
        _o33->body = .4;
        _o33->late = .8;
        _o33;
      });
      _o32->tight = ({
        auto _o34 = mk<Tight>();
        _o34->gap = .6;
        _o34->k = 2.2;
        _o34->min = .4;
        _o34->max = 2.;
        _o34;
      });
      _o32->weights = ({
        auto _o35 = mk<Weights>();
        _o35->def = 1.15;
        _o35->str = 1.35;
        _o35->bal = 1.;
        _o35->speed = .35;
        _o35->timing = .7;
        _o35->angle = .9;
        _o35->tired = .4;
        _o35->body = .5;
        _o35;
      });
      _o32->stand = .3;
      _o32->slide = .55;
      _o32->rate = 1.9;
      _o32->readUser = 1.;
      _o32->rateUser = .9;
      _o32->ratePress = 2.5;
      _o32->rateJockey = 1.2;
      _o32->contain = ({
        auto _o36 = mk<Contain>();
        _o36->per = 8.;
        _o36->min = .16;
        _o36->max = .75;
        _o36->gap = 1.35;
        _o36->sprint = 5.;
        _o36;
      });
      _o32->front = ({
        auto _o37 = mk<Front>();
        _o37->sprint = 5.2;
        _o37->k = .55;
        _o37->max = 2.6;
        _o37->turn = .75;
        _o37;
      });
      _o32->foul = ({
        auto _o38 = mk<Foul>();
        _o38->back = .75;
        _o38->side = .22;
        _o38->near = 1.05;
        _o38->reach = .85;
        _o38;
      });
      _o32->shoulder = ({
        auto _o39 = mk<Shoulder>();
        _o39->min = 5.;
        _o39->str = .55;
        _o39->lose = .45;
        _o39->foul = .95;
        _o39;
      });
      _o32->battle = ({
        auto _o40 = mk<Battle>();
        _o40->win = 3.2;
        _o40->reach = 1.08;
        _o40->from = 2.6;
        _o40->ball = 2.2;
        _o40->push = 19.;
        _o40->str = 1.6;
        _o40->bal = .9;
        _o40->mass = .012;
        _o40->stam = .3;
        _o40->owner = .06;
        _o40->slow = 2.8;
        _o40->jolt = 11.;
        _o40;
      });
      _o32->pull = ({
        auto _o41 = mk<Pull>();
        _o41->from = 4.2;
        _o41->rate = .9;
        _o41->t = .5;
        _o41->rest = 6.;
        _o41->hold = .55;
        _o41->foul = .05;
        _o41;
      });
      _o32->stumble = ({
        auto _o42 = mk<Stumble>();
        _o42->min = 11.3;
        _o42->fall = 14.;
        _o42->bal = 2.4;
        _o42->stun = .55;
        _o42;
      });
      _o32->lunge = ({
        auto _o43 = mk<Lunge>();
        _o43->keep = .45;
        _o43->acc = 13.;
        _o43;
      });
      _o32->brave = ({
        auto _o44 = mk<Brave>();
        _o44->far = 6.5;
        _o44->side = 1.7;
        _o44->base = .22;
        _o44->awr = .55;
        _o44->reach = .95;
        _o44->stop = .6;
        _o44->glance = .6;
        _o44->slide = ({
          auto _o45 = mk<Slide>();
          _o45->try_ = .55;
          _o45->far = 1.9;
          _o45->max = 5.;
          _o45->side = 2.5;
          _o45->v = 5.6;
          _o45;
        });
        _o44;
      });
      _o32->air = ({
        auto _o46 = mk<Air>();
        _o46->height = .035;
        _o46->str = .4;
        _o46->timing = .5;
        _o46->pos = .35;
        _o46->room = 1.25;
        _o46->push = 1.1;
        _o46;
      });
      _o32->rise = ({
        auto _o47 = mk<Rise>();
        _o47->slow = .38;
        _o47->near = 8.;
        _o47->quick = .45;
        _o47->stun = .7;
        _o47->foul = .6;
        _o47;
      });
      _o32;
    });
    _o1->keeper = ({
      auto _o48 = mk<Keeper>();
      _o48->react = .25;
      _o48->reactRange = .1;
      _o48->reactSkill = .25;
      _o48->see = .95;
      _o48->screen = .5;
      _o48->skill = 1.7;
      _o48->dive = ({
        auto _o49 = mk<Dive2>();
        _o49->from = .7;
        _o49->base = 4.4;
        _o49->gk = 1.7;
        _o49;
      });
      _o48->reach = ({
        auto _o50 = mk<Reach>();
        _o50->stand = .85;
        _o50->dive = .45;
        _o50->front = .42;
        _o50;
      });
      _o48->save = ({
        auto _o51 = mk<Save>();
        _o51->base = 1.12;
        _o51->speed = .0125;
        _o51->wide = .22;
        _o51->fly = .1;
        _o51->far = .5;
        _o51->gk = .8;
        _o51->from = .55;
        _o51->time = .3;
        _o51->max = .14;
        _o51;
      });
      _o48->touch = ({
        auto _o52 = mk<Touch2>();
        _o52->late = .46;
        _o52->chest = .3;
        _o52->stand = .72;
        _o52->dive = .28;
        _o52->keep = Arr<Num>({.45, .8});
        _o52->side = Arr<Num>({.8, 4.});
        _o52;
      });
      _o48->out = ({
        auto _o53 = mk<Out>();
        _o53->close = 11.;
        _o53->gap = 2.3;
        _o53->most = 5.5;
        _o53->k = .13;
        _o53->min = .7;
        _o53->max = 9.;
        _o53->shot = 38.;
        _o53->near = .9;
        _o53->slope = .035;
        _o53;
      });
      _o48->back = ({
        auto _o54 = mk<Back>();
        _o54->over = 2.1;
        _o54->line = .35;
        _o54->v = .85;
        _o54->from = .8;
        _o54;
      });
      _o48->feet = ({
        auto _o55 = mk<Feet>();
        _o55->far = 2.6;
        _o55->cost = .14;
        _o55;
      });
      _o48->again = ({
        auto _o56 = mk<Again>();
        _o56->near = 12.;
        _o56->at = .24;
        _o56;
      });
      _o48->sweep = ({
        auto _o57 = mk<Sweep>();
        _o57->margin = .3;
        _o57->far = 17.;
        _o57->bold = 6.;
        _o57;
      });
      _o48->reflex = ({
        auto _o58 = mk<Reflex>();
        _o58->last = .2;
        _o58->beat = 2.6;
        _o58->weak = .35;
        _o58->far = 14.;
        _o58->t = .36;
        _o58->base = .3;
        _o58->rea = 1.4;
        _o58->gk = 1.1;
        _o58->wide = 1.75;
        _o58;
      });
      _o48->cross = ({
        auto _o59 = mk<Cross2>();
        _o59->margin = .3;
        _o59;
      });
      _o48->throw_ = 34.;
      _o48->hold = Arr<Num>({1.1, 2.2});
      _o48->grip = ({
        auto _o60 = mk<Grip>();
        _o60->v = 13.;
        _o60->k = .055;
        _o60->fly = .7;
        _o60;
      });
      _o48->block = ({
        auto _o61 = mk<Block>();
        _o61->bad = .14;
        _o61->gk = .6;
        _o61->fast = .012;
        _o61->a0 = .9;
        _o61->a1 = 1.3;
        _o61->v0 = .36;
        _o61->v1 = .56;
        _o61->rush = 2.2;
        _o61;
      });
      _o48->parry = ({
        auto _o62 = mk<Parry>();
        _o62->p = .85;
        _o62->v = 15.;
        _o62->keep = .36;
        _o62->up = 9.;
        _o62;
      });
      _o48->inside = .55;
      _o48->gather = .16;
      _o48->safe = .45;
      _o48;
    });
    _o1->player = ({
      auto _o63 = mk<Player>();
      _o63->speed = ({
        auto _o64 = mk<Speed>();
        _o64->base = 6.6;
        _o64->pace = 1.9;
        _o64->tired = .12;
        _o64;
      });
      _o63->accel = ({
        auto _o65 = mk<Accel>();
        _o65->user = 17.;
        _o65->ai = 14.5;
        _o65->fade = .58;
        _o65->skill = .35;
        _o65->cut = 27.;
        _o65->root = 22.;
        _o65->heavy = .26;
        _o65->plant0 = .5;
        _o65->plantT = .12;
        _o65->turnFrom = .12;
        _o65->turnUser = 27.;
        _o65->turnAi = 18.;
        _o65->late = ({
          auto _o66 = mk<Late2>();
          _o66->from = 2.4;
          _o66->to = 6.6;
          _o66->user = 1.9;
          _o66->ai = 1.4;
          _o66->skill = 2.2;
          _o66->boost = 2.6;
          _o66;
        });
        _o65->eta = ({
          auto _o67 = mk<Eta>();
          _o67->mid = 5.;
          _o67->low = 8.2;
          _o67->high = 2.6;
          _o67;
        });
        _o65;
      });
      _o63->fatigue = ({
        auto _o68 = mk<Fatigue>();
        _o68->acc = .2;
        _o68->react = .45;
        _o68->pass = .4;
        _o68->touch = .3;
        _o68;
      });
      _o63->puff = ({
        auto _o69 = mk<Puff>();
        _o69->v = 6.2;
        _o69->t = 3.6;
        _o69->back = 5.;
        _o69->chase = .55;
        _o69->low = .4;
        _o69->pass = .4;
        _o69->shot = .35;
        _o69->skill = .08;
        _o69->dash = .25;
        _o69->ai = .03;
        _o69;
      });
      _o63->air = ({
        auto _o70 = mk<Air2>();
        _o70->from = .08;
        _o70->to = .52;
        _o70->acc = 2.2;
        _o70->land = .55;
        _o70->end = .7;
        _o70->nod = 1.86;
        _o70->bike = ({
          auto _o71 = mk<Bike>();
          _o71->goal = 16.;
          _o71->low = 1.4;
          _o71->high = 2.1;
          _o71->near = .65;
          _o71->back = -.2;
          _o71->room = 1.1;
          _o71->try_ = .6;
          _o71;
        });
        _o70->dive = ({
          auto _o72 = mk<Dive3>();
          _o72->goal = 13.;
          _o72->low = .6;
          _o72->high = 1.5;
          _o72->near = .85;
          _o72->far = 1.7;
          _o72->body = .7;
          _o72->reach = 1.15;
          _o72->try_ = .6;
          _o72->top = 8.;
          _o72;
        });
        _o70;
      });
      _o63->brake = ({
        auto _o73 = mk<Brake>();
        _o73->user = 19.;
        _o73->ai = 16.5;
        _o73;
      });
      _o63->turn = ({
        auto _o74 = mk<Turn>();
        _o74->normal = 10.;
        _o74->fast = 15.;
        _o74->gain = 13.;
        _o74;
      });
      _o63->reaction = ({
        auto _o75 = mk<Reaction>();
        _o75->shy = 3.5;
        _o75->last = .1;
        _o75->come = 6.6;
        _o75->side = 1.3;
        _o75->pull = 1.;
        _o75->turn = .3;
        _o75->near = .45;
        _o75->step = 2.6;
        _o75->slow = .36;
        _o75->fast = .1;
        _o75;
      });
      _o63->control = ({
        auto _o76 = mk<Control>();
        _o76->reach = 1.05;
        _o76->stretch = .98;
        _o76->toe = .33;
        _o76->graze = .68;
        _o76->ready = .25;
        _o76->steal = 1.1;
        _o76->front = .035;
        _o76->meet = .66;
        _o76->closing = 1.2;
        _o76->body = .32;
        _o76->bodyTop = 1.6;
        _o76->head = .42;
        _o76->plant = .56;
        _o76->heel = .22;
        _o76->cushion = .26;
        _o76->absorb = 12.;
        _o76->step = 22.;
        _o76->adjust = 4.8;
        _o76->plantTurn = 7.;
        _o76->wait = ({
          auto _o77 = mk<Wait>();
          _o77->near = .06;
          _o77->at = .12;
          _o77->in = .1;
          _o77->k = 7.;
          _o77->slow = .92;
          _o77->max = .36;
          _o77->v = 3.;
          _o77->absorb = 26.;
          _o77->pass = .11;
          _o77->shot = .17;
          _o77;
        });
        _o76->push = .05;
        _o76->perSpeed = .085;
        _o76->loose = .55;
        _o76->lag = 12.;
        _o76->lagRun = 19.;
        _o76;
      });
      _o63->dribble = ({
        auto _o78 = mk<Dribble>();
        _o78->from = 1.8;
        _o78->drag = 5.;
        _o78->turn = .32;
        _o78->over = 2.4;
        _o78->under = .34;
        _o78->reach = 1.;
        _o78->lose = 1.9;
        _o78->lost = 2.7;
        _o78->free = 1.2;
        _o78->time = .3;
        _o78->perSpeed = .068;
        _o78->chase = .8;
        _o78->fetch = .85;
        _o78->press = 2.6;
        _o78->tight = .62;
        _o78->acc = 14.;
        _o78->ahead = .42;
        _o78->reachPer = .015;
        _o78->err = .16;
        _o78->dash = 1.09;
        _o78->max = 13.5;
        _o78->lift = .1;
        _o78->sideFoot = .16;
        _o78->shaken = 3.;
        _o78->still = ({
          auto _o79 = mk<Still>();
          _o79->at = .44;
          _o79->free = .26;
          _o79->rest = .38;
          _o79->t = .3;
          _o79->v = 1.;
          _o79->max = 3.;
          _o79;
        });
        _o78;
      });
      _o63->contact = ({
        auto _o80 = mk<Contact>();
        _o80->low = ({
          auto _o81 = mk<Low>();
          _o81->r = .4;
          _o81->air = .4;
          _o81->run = 2.2;
          _o81->see = .2;
          _o81->hop = .72;
          _o81->skill = .6;
          _o81->push = 4.;
          _o81->stop = 14.;
          _o81->trip = 1.6;
          _o81->bal = 4.;
          _o81->fall = 6.6;
          _o81;
        });
        _o80->leg = .24;
        _o80->legT = .4;
        _o80->legV = 2.6;
        _o80->keeper = 1.6;
        _o80->gap = .8;
        _o80->idle = ({
          auto _o82 = mk<Idle>();
          _o82->room = .82;
          _o82->low = 1.05;
          _o82->v = 3.;
          _o82;
        });
        _o80->push = .7;
        _o80->ahead = .7;
        _o80->room = .95;
        _o80->steer = 20.;
        _o80;
      });
      _o63->touch = ({
        auto _o83 = mk<Touch3>();
        _o83->body = .3;
        _o83->trap = 4.8;
        _o83->ways = ({
          auto _o84 = mk<Ways>();
          _o84->sp = 3.2;
          _o84->v = 3.5;
          _o84->open = .75;
          _o84->half = 1.95;
          _o84->side = 1.15;
          _o84->near = 2.6;
          _o84->calm = 4.;
          _o84->sole = 12.;
          _o84;
        });
        _o83->err = .165;
        _o83->mid = .78;
        _o83->skill = 7.;
        _o83->fast = 13.;
        _o83->step = ({
          auto _o85 = mk<Step>();
          _o85->at = .45;
          _o85->v = 5.;
          _o85->k = 30.;
          _o85->a = 220.;
          _o85;
        });
        _o83->catch_ = ({
          auto _o86 = mk<Catch>();
          _o86->v = 2.5;
          _o86->at = .34;
          _o86->near = .1;
          _o86->max = .16;
          _o86;
        });
        _o83->absorb = 45.;
        _o83->hold = .09;
        _o83->run = .32;
        _o83->settle = .3;
        _o83->ahead = .05;
        _o83->side = 1.1;
        _o83->pop = 9.;
        _o83->wild = 2.6;
        _o83->again = 3.;
        _o83->steer = .3;
        _o83->turnIn = .09;
        _o83->near = .8;
        _o83->gain = 2.4;
        _o83->top = 12.;
        _o83->heavy = 2.4;
        _o83->shaken = .7;
        _o83->running = 1.35;
        _o83->pressed = 1.3;
        _o83->weak = 1.35;
        _o83->chest = 1.15;
        _o83->thigh = 1.1;
        _o83->head = 1.3;
        _o83->human = .55;
        _o83->time = .34;
        _o83;
      });
      _o63;
    });
    _o1->root = ({
      auto _o87 = mk<Root>();
      _o87->step = .05;
      _o87->carry =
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
      _o87->aim = Dict<Arr<Num>>::make()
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
      _o87->side = Dict<Arr<Num>>::make()
                       .put(s_elast, Arr<Num>({0., -.4, -.7, -.3, .8, 2., 2.3, 1.7, .8, .2, 0.}))
                       .put(s_feint, Arr<Num>({.11, -.05, -.74, -1.44, -1.42, -.98, -.19, .48, .81, 1.18}))
                       .put(s_double, Arr<Num>({0., -.3, -.5, .2, 1.5, 2.6, 2.4, 1.3, .4}))
                       .put(s_sole, Arr<Num>({0., .5, 1.3, 2., 2.3, 2.1, 1.5, .8, .3, 0.}))
                       .put(s_nut, Arr<Num>({0., 0., .4, 1.2, 2., 2.1, 1.4, .6, 0.}))
                       .put(s_step, Arr<Num>({0., -.35, -.6, -.55, -.2, .25, .55, .6, .45, .25, .1, 0.}))
                       .put(s_spin, Arr<Num>({0., .25, .5, .6, .55, .4, .25, .1, 0., 0., 0.}));
      _o87->ahead = Dict<Arr<Num>>::make().put(s_drag, Arr<Num>({0., -.5, -1.1, -1.5, -1.5, -1.1, -.6, -.2, 0., 0., 0.}));
      _o87->stop = ({
        auto _o88 = mk<Stop>();
        _o88->base = 1.12;
        _o88->fade = .38;
        _o88;
      });
      _o87;
    });
    _o1->rules = ({
      auto _o89 = mk<Rules>();
      _o89->runUp = ({
        auto _o90 = mk<RunUp>();
        _o90->t = .42;
        _o90->back = 1.9;
        _o90->near = .5;
        _o90;
      });
      _o89->adv = ({
        auto _o91 = mk<Adv2>();
        _o91->t = 2.4;
        _o91->keep = 1.7;
        _o91->gain = .12;
        _o91->from = -12.;
        _o91->win = 9.;
        _o91;
      });
      _o89->lost = ({
        auto _o92 = mk<Lost>();
        _o92->base = .6;
        _o92->goal = .6;
        _o92->sub = .45;
        _o92->card = .5;
        _o92->foul = .12;
        _o92->pen = .8;
        _o92->max = 7.;
        _o92;
      });
      _o89->red = ({
        auto _o93 = mk<Red>();
        _o93->last = .6;
        _o93->lastFrom = 12.;
        _o93->slide = .05;
        _o93;
      });
      _o89->throwIn = .14;
      _o89->throw_ = ({
        auto _o94 = mk<Throw>();
        _o94->back = .95;
        _o94->run = .62;
        _o94->whip = .17;
        _o94;
      });
      _o89->ownGoal = 3.;
      _o89->kickoff = 1.9;
      _o89->quick = ({
        auto _o95 = mk<Quick>();
        _o95->near = 13.;
        _o95->at = 1.;
        _o95->min = .35;
        _o95->wait = .3;
        _o95->far = 26.;
        _o95->ai = .18;
        _o95->counter = .3;
        _o95->mind = .4;
        _o95;
      });
      _o89->injury = ({
        auto _o96 = mk<Injury>();
        _o96->foul = .16;
        _o96->slide = .3;
        _o96->fall = .05;
        _o96->tired = 1.;
        _o96->serious = .22;
        _o96->muscle = .9;
        _o96->sprint = 7.;
        _o96->fit = .62;
        _o96->knock = 14.;
        _o96->down = 4.4;
        _o96->lost = .9;
        _o96->slow = .84;
        _o96->limp = .55;
        _o96;
      });
      _o89;
    });
    _o1->team = ({
      auto _o97 = mk<Team>();
      _o97->crowd = ({
        auto _o98 = mk<Crowd>();
        _o98->att = 8.;
        _o98->def = 5.5;
        _o98->leave = 5.;
        _o98;
      });
      _o97->chase = ({
        auto _o99 = mk<Chase>();
        _o99->hunt = 3.2;
        _o99->close = 2.8;
        _o99->mine = 1.8;
        _o99->logit = .3;
        _o99->giveUp = .12;
        _o99;
      });
      _o97->press = ({
        auto _o100 = mk<Press>();
        _o100->shadow = 1.1;
        _o100->counter = 2.;
        _o100->counterZone = 2.;
        _o100->cover = 6.2;
        _o100->coverBox = 3.;
        _o100->lane = .6;
        _o100->guard = 9.;
        _o100->settle = .5;
        _o100->calm = .8;
        _o100->read = 1.2;
        _o100->tilt = .5;
        _o100;
      });
      _o97->line = ({
        auto _o101 = mk<Line>();
        _o101->k = .55;
        _o101->back = 17.;
        _o101->min = -45.5;
        _o101->max = 7.;
        _o101->drop = 3.5;
        _o101->step = 3.;
        _o101->trackFrom = 16.;
        _o101->track = 3.;
        _o101->hurry = .96;
        _o101->flat = .8;
        _o101->out = 6.;
        _o101;
      });
      _o97->adapt = ({
        auto _o102 = mk<Adapt>();
        _o102->from = 5.;
        _o102->learn = .09;
        _o102->need = 9.;
        _o102->share = .24;
        _o102->shift = 4.;
        _o102->tight = .8;
        _o102;
      });
      _o97->support = ({
        auto _o103 = mk<Support>();
        _o103->wide = 24.;
        _o103->turn = .5;
        _o103->free = 3.6;
        _o103->open = .85;
        _o103->clear = 2.4;
        _o103->lane = 2.6;
        _o103->trap = 2.6;
        _o103->ahead = .4;
        _o103->reach = .7;
        _o103->grow = .1;
        _o103->hid = .1;
        _o103->hide = 2.5;
        _o103->move = .35;
        _o103->stay = 1.5;
        _o103->many = 4.;
        _o103->near = 7.;
        _o103->far = 19.;
        _o103->lead = .4;
        _o103->wake = .9;
        _o103->pace = 2.2;
        _o103;
      });
      _o97->mark = ({
        auto _o104 = mk<Mark>();
        _o104->zone = .8;
        _o104->mix = 1.;
        _o104->man = 1.3;
        _o104;
      });
      _o97->runs = ({
        auto _o105 = mk<Runs>();
        _o105->every = Arr<Num>({1.5, 2.8});
        _o105->max = 2.;
        _o105->decoy = .5;
        _o105->fake = ({
          auto _o106 = mk<Fake>();
          _o106->near = 2.4;
          _o106->t = .4;
          _o106->v = 3.2;
          _o106->odds = .7;
          _o106;
        });
        _o105->underlap = .45;
        _o105->drop = .22;
        _o105;
      });
      _o97->rest = ({
        auto _o107 = mk<Rest>();
        _o107->min = 3.;
        _o107;
      });
      _o97->orders = ({
        auto _o108 = mk<Orders>();
        _o108->max = 4.;
        _o108->press = .8;
        _o108->up = 7.;
        _o108->wait = 24.;
        _o108->tight = .96;
        _o108;
      });
      _o97->situation = ({
        auto _o109 = mk<Situation2>();
        _o109->final = 75.;
        _o109->lead = .8;
        _o109->trail = 1.;
        _o109->counter = 5.;
        _o109->mates = .4;
        _o109;
      });
      _o97->styles = Dict<Ref<Styles>>::make()
                         .put(s_balanced, ({
                                auto _o110 = mk<Styles>();
                                _o110->win = 4.5;
                                _o110->hunt = 2.;
                                _o110->n = s250_;
                                _o110->press = 0.;
                                _o110->line = 0.;
                                _o110->fwd = .085;
                                _o110->runs = 1.;
                                _o110->width = 1.;
                                _o110->long_ = 0.;
                                _o110->hold = 0.;
                                _o110->break_ = 1.35;
                                _o110;
                              }))
                         .put(s_keep, ({
                                auto _o111 = mk<Styles>();
                                _o111->win = 2.5;
                                _o111->hunt = 3.2;
                                _o111->n = s252_;
                                _o111->press = 0.;
                                _o111->line = 2.;
                                _o111->fwd = .05;
                                _o111->runs = 1.5;
                                _o111->width = 1.;
                                _o111->long_ = -.5;
                                _o111->hold = 1.;
                                _o111->break_ = .7;
                                _o111;
                              }))
                         .put(s_counter, ({
                                auto _o112 = mk<Styles>();
                                _o112->win = 6.;
                                _o112->hunt = 2.4;
                                _o112->n = s254_;
                                _o112->press = 0.;
                                _o112->line = -3.;
                                _o112->fwd = .12;
                                _o112->runs = .6;
                                _o112->width = .95;
                                _o112->long_ = .15;
                                _o112->hold = -.5;
                                _o112->break_ = 2.1;
                                _o112;
                              }))
                         .put(s_long, ({
                                auto _o113 = mk<Styles>();
                                _o113->win = 6.;
                                _o113->hunt = 1.2;
                                _o113->n = s256_;
                                _o113->press = 0.;
                                _o113->line = -5.;
                                _o113->fwd = .135;
                                _o113->runs = .7;
                                _o113->width = .92;
                                _o113->long_ = 1.;
                                _o113->hold = -.6;
                                _o113->break_ = 1.9;
                                _o113;
                              }))
                         .put(s_wings, ({
                                auto _o114 = mk<Styles>();
                                _o114->win = 4.5;
                                _o114->hunt = 2.;
                                _o114->n = s258_;
                                _o114->press = 0.;
                                _o114->line = 0.;
                                _o114->fwd = .085;
                                _o114->runs = 1.;
                                _o114->width = 1.1;
                                _o114->long_ = .2;
                                _o114->hold = 0.;
                                _o114->break_ = 1.35;
                                _o114;
                              }))
                         .put(s_high, ({
                                auto _o115 = mk<Styles>();
                                _o115->win = 4.5;
                                _o115->hunt = 3.6;
                                _o115->n = s260_;
                                _o115->press = .8;
                                _o115->line = 5.;
                                _o115->fwd = .095;
                                _o115->runs = .9;
                                _o115->width = 1.;
                                _o115->long_ = -.1;
                                _o115->hold = 0.;
                                _o115->break_ = 1.5;
                                _o115;
                              }))
                         .put(s_deep, ({
                                auto _o116 = mk<Styles>();
                                _o116->win = 5.5;
                                _o116->hunt = 1.2;
                                _o116->n = s262_;
                                _o116->press = -.8;
                                _o116->line = -7.;
                                _o116->fwd = .1;
                                _o116->runs = 1.1;
                                _o116->width = .88;
                                _o116->long_ = .4;
                                _o116->hold = -.2;
                                _o116->break_ = 1.7;
                                _o116;
                              }));
      _o97;
    });
    _o1;
  });
  DIFF = CFG->difficulty;
}
}  // namespace g
