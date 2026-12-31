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
        _o25->soon = ({
          auto _o28 = mk<Soon2>();
          _o28->from = 5.5;
          _o28->to = 1.5;
          _o28->v = 1.5;
          _o28->full = 4.;
          _o28->gain = .045;
          _o28->react = .06;
          _o28->every = .5;
          _o28->settle = .25;
          _o28->hold = 1.1;
          _o28->late = .03;
          _o28->most = .045;
          _o28->wait = .045;
          _o28;
        });
        _o25;
      });
      _o2;
    });
    _o1->difficulty = Arr<Ref<Diff>>({({
                                        auto _o29 = mk<Diff>();
                                        _o29->n = s217_;
                                        _o29->spd = .9;
                                        _o29->react = .42;
                                        _o29->read = .45;
                                        _o29->tack = .45;
                                        _o29->think = 1.7;
                                        _o29->err = 1.7;
                                        _o29->press = 3.2;
                                        _o29->loose = 2.;
                                        _o29;
                                      }),
                                      ({
                                        auto _o30 = mk<Diff>();
                                        _o30->n = s218_;
                                        _o30->spd = .96;
                                        _o30->react = .35;
                                        _o30->read = .7;
                                        _o30->tack = .65;
                                        _o30->think = 1.4;
                                        _o30->err = 1.4;
                                        _o30->press = 2.3;
                                        _o30->loose = 1.65;
                                        _o30;
                                      }),
                                      ({
                                        auto _o31 = mk<Diff>();
                                        _o31->n = s219_;
                                        _o31->spd = 1.;
                                        _o31->react = .25;
                                        _o31->read = 1.;
                                        _o31->tack = 1.;
                                        _o31->think = 1.;
                                        _o31->err = 1.;
                                        _o31->press = 1.4;
                                        _o31->loose = 1.15;
                                        _o31;
                                      }),
                                      ({
                                        auto _o32 = mk<Diff>();
                                        _o32->n = s220_;
                                        _o32->spd = 1.035;
                                        _o32->react = .17;
                                        _o32->read = 1.12;
                                        _o32->tack = 1.25;
                                        _o32->think = .75;
                                        _o32->err = .8;
                                        _o32->press = 1.;
                                        _o32->loose = 1.;
                                        _o32;
                                      })});
    _o1->duel = ({
      auto _o33 = mk<Duel>();
      _o33->patient = .5;
      _o33->instinct = ({
        auto _o34 = mk<Instinct>();
        _o34->t = .2;
        _o34->body = .4;
        _o34->late = .8;
        _o34;
      });
      _o33->tight = ({
        auto _o35 = mk<Tight>();
        _o35->gap = .6;
        _o35->k = 2.2;
        _o35->min = .4;
        _o35->max = 2.;
        _o35;
      });
      _o33->weights = ({
        auto _o36 = mk<Weights>();
        _o36->def = 1.15;
        _o36->str = 1.35;
        _o36->bal = 1.;
        _o36->speed = .35;
        _o36->timing = .7;
        _o36->angle = .9;
        _o36->tired = .4;
        _o36->body = .5;
        _o36;
      });
      _o33->stand = .3;
      _o33->slide = .55;
      _o33->rate = 1.9;
      _o33->readUser = 1.;
      _o33->rateUser = .9;
      _o33->ratePress = 2.5;
      _o33->rateJockey = 1.2;
      _o33->contain = ({
        auto _o37 = mk<Contain>();
        _o37->per = 8.;
        _o37->min = .16;
        _o37->max = .75;
        _o37->gap = 1.35;
        _o37->sprint = 5.;
        _o37;
      });
      _o33->front = ({
        auto _o38 = mk<Front>();
        _o38->sprint = 5.2;
        _o38->k = .55;
        _o38->max = 2.6;
        _o38->turn = .75;
        _o38;
      });
      _o33->foul = ({
        auto _o39 = mk<Foul>();
        _o39->back = .75;
        _o39->side = .22;
        _o39->near = 1.05;
        _o39->reach = .85;
        _o39;
      });
      _o33->shoulder = ({
        auto _o40 = mk<Shoulder>();
        _o40->min = 5.;
        _o40->str = .55;
        _o40->lose = .45;
        _o40->foul = .95;
        _o40;
      });
      _o33->battle = ({
        auto _o41 = mk<Battle>();
        _o41->win = 3.2;
        _o41->reach = 1.08;
        _o41->from = 2.6;
        _o41->ball = 2.2;
        _o41->push = 19.;
        _o41->str = 1.6;
        _o41->bal = .9;
        _o41->mass = .012;
        _o41->stam = .3;
        _o41->owner = .06;
        _o41->slow = 2.8;
        _o41->jolt = 11.;
        _o41;
      });
      _o33->pull = ({
        auto _o42 = mk<Pull>();
        _o42->from = 4.2;
        _o42->rate = .9;
        _o42->t = .5;
        _o42->rest = 6.;
        _o42->hold = .55;
        _o42->foul = .05;
        _o42;
      });
      _o33->stumble = ({
        auto _o43 = mk<Stumble>();
        _o43->min = 11.3;
        _o43->fall = 14.;
        _o43->bal = 2.4;
        _o43->stun = .55;
        _o43;
      });
      _o33->lunge = ({
        auto _o44 = mk<Lunge>();
        _o44->keep = .45;
        _o44->acc = 13.;
        _o44;
      });
      _o33->brave = ({
        auto _o45 = mk<Brave>();
        _o45->far = 6.5;
        _o45->side = 1.7;
        _o45->base = .22;
        _o45->awr = .55;
        _o45->reach = .95;
        _o45->stop = .6;
        _o45->glance = .6;
        _o45->slide = ({
          auto _o46 = mk<Slide>();
          _o46->try_ = .55;
          _o46->far = 1.9;
          _o46->max = 5.;
          _o46->side = 2.5;
          _o46->v = 5.6;
          _o46;
        });
        _o45;
      });
      _o33->air = ({
        auto _o47 = mk<Air>();
        _o47->height = .035;
        _o47->str = .4;
        _o47->timing = .5;
        _o47->pos = .35;
        _o47->room = 1.25;
        _o47->push = 1.1;
        _o47;
      });
      _o33->rise = ({
        auto _o48 = mk<Rise>();
        _o48->slow = .38;
        _o48->near = 8.;
        _o48->quick = .45;
        _o48->stun = .7;
        _o48->foul = .6;
        _o48;
      });
      _o33;
    });
    _o1->keeper = ({
      auto _o49 = mk<Keeper>();
      _o49->react = .25;
      _o49->reactRange = .1;
      _o49->reactSkill = .25;
      _o49->see = .95;
      _o49->screen = .5;
      _o49->skill = 1.7;
      _o49->dive = ({
        auto _o50 = mk<Dive2>();
        _o50->from = .7;
        _o50->base = 4.4;
        _o50->gk = 1.7;
        _o50;
      });
      _o49->look = ({
        auto _o51 = mk<Look>();
        _o51->low = .8;
        _o51->high = 1.35;
        _o51->top = 1.75;
        _o51->palm = 1.5;
        _o51->near = 13.;
        _o51->late = .3;
        _o51->wide = 1.7;
        _o51;
      });
      _o49->reach = ({
        auto _o52 = mk<Reach>();
        _o52->stand = .85;
        _o52->dive = .45;
        _o52->front = .42;
        _o52;
      });
      _o49->save = ({
        auto _o53 = mk<Save>();
        _o53->base = 1.12;
        _o53->speed = .0125;
        _o53->wide = .22;
        _o53->fly = .1;
        _o53->far = .5;
        _o53->gk = .8;
        _o53->from = .55;
        _o53->time = .3;
        _o53->max = .14;
        _o53;
      });
      _o49->touch = ({
        auto _o54 = mk<Touch2>();
        _o54->late = .46;
        _o54->chest = .3;
        _o54->stand = .72;
        _o54->dive = .28;
        _o54->keep = Arr<Num>({.45, .8});
        _o54->side = Arr<Num>({.8, 4.});
        _o54;
      });
      _o49->out = ({
        auto _o55 = mk<Out>();
        _o55->close = 11.;
        _o55->gap = 2.3;
        _o55->most = 5.5;
        _o55->k = .13;
        _o55->min = .7;
        _o55->max = 9.;
        _o55->shot = 38.;
        _o55->near = .9;
        _o55->slope = .035;
        _o55->far = ({
          auto _o56 = mk<Far>();
          _o56->from = 38.;
          _o56->k = .24;
          _o56->lose = .7;
          _o56->max = 12.;
          _o56;
        });
        _o55;
      });
      _o49->back = ({
        auto _o57 = mk<Back>();
        _o57->over = 2.1;
        _o57->line = .35;
        _o57->v = .85;
        _o57->from = .8;
        _o57;
      });
      _o49->feet = ({
        auto _o58 = mk<Feet>();
        _o58->far = 2.6;
        _o58->cost = .14;
        _o58;
      });
      _o49->again = ({
        auto _o59 = mk<Again>();
        _o59->near = 12.;
        _o59->at = .24;
        _o59;
      });
      _o49->sweep = ({
        auto _o60 = mk<Sweep>();
        _o60->margin = .3;
        _o60->far = 17.;
        _o60->bold = 6.;
        _o60;
      });
      _o49->reflex = ({
        auto _o61 = mk<Reflex>();
        _o61->last = .2;
        _o61->beat = 2.6;
        _o61->weak = .35;
        _o61->far = 14.;
        _o61->t = .36;
        _o61->base = .3;
        _o61->rea = 1.4;
        _o61->gk = 1.1;
        _o61->wide = 1.75;
        _o61;
      });
      _o49->cross = ({
        auto _o62 = mk<Cross2>();
        _o62->margin = .3;
        _o62;
      });
      _o49->throw_ = 34.;
      _o49->hold = Arr<Num>({1.1, 2.2});
      _o49->grip = ({
        auto _o63 = mk<Grip>();
        _o63->v = 13.;
        _o63->k = .055;
        _o63->fly = .7;
        _o63;
      });
      _o49->block = ({
        auto _o64 = mk<Block>();
        _o64->bad = .14;
        _o64->gk = .6;
        _o64->fast = .012;
        _o64->a0 = .9;
        _o64->a1 = 1.3;
        _o64->v0 = .36;
        _o64->v1 = .56;
        _o64->rush = 2.2;
        _o64;
      });
      _o49->parry = ({
        auto _o65 = mk<Parry>();
        _o65->p = .85;
        _o65->v = 15.;
        _o65->keep = .36;
        _o65->up = 9.;
        _o65;
      });
      _o49->inside = .55;
      _o49->gather = .16;
      _o49->safe = .45;
      _o49;
    });
    _o1->player = ({
      auto _o66 = mk<Player>();
      _o66->speed = ({
        auto _o67 = mk<Speed>();
        _o67->base = 6.6;
        _o67->pace = 1.9;
        _o67->tired = .12;
        _o67;
      });
      _o66->accel = ({
        auto _o68 = mk<Accel>();
        _o68->user = 17.;
        _o68->ai = 14.5;
        _o68->fade = .58;
        _o68->skill = .35;
        _o68->cut = 27.;
        _o68->root = 22.;
        _o68->heavy = .26;
        _o68->plant0 = .5;
        _o68->plantT = .12;
        _o68->turnFrom = .12;
        _o68->turnUser = 27.;
        _o68->turnAi = 18.;
        _o68->late = ({
          auto _o69 = mk<Late2>();
          _o69->from = 2.4;
          _o69->to = 6.6;
          _o69->user = 1.9;
          _o69->ai = 1.4;
          _o69->skill = 2.2;
          _o69->boost = 2.6;
          _o69;
        });
        _o68->eta = ({
          auto _o70 = mk<Eta>();
          _o70->mid = 5.;
          _o70->low = 8.2;
          _o70->high = 2.6;
          _o70;
        });
        _o68;
      });
      _o66->fatigue = ({
        auto _o71 = mk<Fatigue>();
        _o71->acc = .2;
        _o71->react = .45;
        _o71->pass = .4;
        _o71->touch = .3;
        _o71;
      });
      _o66->puff = ({
        auto _o72 = mk<Puff>();
        _o72->v = 6.2;
        _o72->t = 3.6;
        _o72->back = 5.;
        _o72->chase = .55;
        _o72->low = .4;
        _o72->pass = .4;
        _o72->shot = .35;
        _o72->skill = .08;
        _o72->dash = .25;
        _o72->ai = .03;
        _o72;
      });
      _o66->air = ({
        auto _o73 = mk<Air2>();
        _o73->from = .08;
        _o73->to = .52;
        _o73->acc = 2.2;
        _o73->land = .55;
        _o73->end = .7;
        _o73->nod = 1.86;
        _o73->pass = ({
          auto _o74 = mk<Pass2>();
          _o74->near = 4.;
          _o74->far = 19.;
          _o74->open = 5.;
          _o74->lane = .8;
          _o74->fwd = .05;
          _o74->min = 1.5;
          _o74->deep = -25.;
          _o74->safe = 4.;
          _o74->press = 2.8;
          _o74->v = 11.5;
          _o74->clear = 20.;
          _o74->clearT = 1.5;
          _o74->turn = .5;
          _o74;
        });
        _o73->bike = ({
          auto _o75 = mk<Bike>();
          _o75->goal = 16.;
          _o75->low = 1.4;
          _o75->high = 2.1;
          _o75->near = .65;
          _o75->back = -.2;
          _o75->room = 1.1;
          _o75->try_ = .6;
          _o75;
        });
        _o73->dive = ({
          auto _o76 = mk<Dive3>();
          _o76->goal = 13.;
          _o76->low = .6;
          _o76->high = 1.5;
          _o76->near = .85;
          _o76->far = 1.7;
          _o76->body = .7;
          _o76->reach = 1.15;
          _o76->try_ = .6;
          _o76->top = 8.;
          _o76;
        });
        _o73;
      });
      _o66->brake = ({
        auto _o77 = mk<Brake>();
        _o77->user = 19.;
        _o77->ai = 16.5;
        _o77;
      });
      _o66->turn = ({
        auto _o78 = mk<Turn>();
        _o78->normal = 10.;
        _o78->fast = 15.;
        _o78->gain = 13.;
        _o78;
      });
      _o66->reaction = ({
        auto _o79 = mk<Reaction>();
        _o79->shy = 3.5;
        _o79->last = .1;
        _o79->come = 6.6;
        _o79->side = 1.3;
        _o79->pull = 1.;
        _o79->turn = .3;
        _o79->near = .45;
        _o79->step = 2.6;
        _o79->slow = .36;
        _o79->fast = .1;
        _o79;
      });
      _o66->control = ({
        auto _o80 = mk<Control>();
        _o80->reach = 1.05;
        _o80->stretch = .98;
        _o80->toe = .33;
        _o80->graze = .68;
        _o80->ready = .25;
        _o80->steal = 1.1;
        _o80->front = .035;
        _o80->meet = .66;
        _o80->closing = 1.2;
        _o80->body = .32;
        _o80->bodyTop = 1.6;
        _o80->head = .42;
        _o80->plant = .56;
        _o80->heel = .22;
        _o80->cushion = .26;
        _o80->absorb = 12.;
        _o80->step = 22.;
        _o80->adjust = 4.8;
        _o80->plantTurn = 7.;
        _o80->wait = ({
          auto _o81 = mk<Wait>();
          _o81->near = .06;
          _o81->at = .12;
          _o81->in = .1;
          _o81->k = 7.;
          _o81->slow = .92;
          _o81->max = .36;
          _o81->v = 3.;
          _o81->absorb = 26.;
          _o81->pass = .11;
          _o81->shot = .17;
          _o81;
        });
        _o80->push = .05;
        _o80->perSpeed = .085;
        _o80->loose = .55;
        _o80->lag = 12.;
        _o80->lagRun = 19.;
        _o80;
      });
      _o66->dribble = ({
        auto _o82 = mk<Dribble>();
        _o82->from = 1.8;
        _o82->drag = 5.;
        _o82->turn = .32;
        _o82->over = 2.4;
        _o82->under = .34;
        _o82->reach = 1.;
        _o82->lose = 1.9;
        _o82->lost = 2.7;
        _o82->free = 1.2;
        _o82->time = .3;
        _o82->perSpeed = .068;
        _o82->chase = .8;
        _o82->fetch = .85;
        _o82->press = 2.6;
        _o82->tight = .62;
        _o82->acc = 14.;
        _o82->ahead = .42;
        _o82->reachPer = .015;
        _o82->err = .16;
        _o82->dash = 1.09;
        _o82->max = 13.5;
        _o82->lift = .1;
        _o82->sideFoot = .16;
        _o82->shaken = 3.;
        _o82->still = ({
          auto _o83 = mk<Still>();
          _o83->at = .44;
          _o83->free = .26;
          _o83->rest = .38;
          _o83->t = .3;
          _o83->v = 1.;
          _o83->max = 3.;
          _o83;
        });
        _o82;
      });
      _o66->contact = ({
        auto _o84 = mk<Contact>();
        _o84->low = ({
          auto _o85 = mk<Low>();
          _o85->r = .4;
          _o85->air = .4;
          _o85->run = 2.2;
          _o85->see = .2;
          _o85->hop = .72;
          _o85->skill = .6;
          _o85->push = 4.;
          _o85->stop = 14.;
          _o85->trip = 1.6;
          _o85->bal = 4.;
          _o85->fall = 6.6;
          _o85;
        });
        _o84->leg = .24;
        _o84->legT = .4;
        _o84->legV = 2.6;
        _o84->keeper = 1.6;
        _o84->gap = .8;
        _o84->idle = ({
          auto _o86 = mk<Idle>();
          _o86->room = .82;
          _o86->low = 1.05;
          _o86->v = 3.;
          _o86;
        });
        _o84->push = .7;
        _o84->ahead = .7;
        _o84->room = .95;
        _o84->steer = 20.;
        _o84;
      });
      _o66->touch = ({
        auto _o87 = mk<Touch3>();
        _o87->body = .3;
        _o87->trap = 4.8;
        _o87->ways = ({
          auto _o88 = mk<Ways>();
          _o88->sp = 3.2;
          _o88->v = 3.5;
          _o88->open = .75;
          _o88->half = 1.95;
          _o88->side = 1.15;
          _o88->near = 2.6;
          _o88->calm = 4.;
          _o88->sole = 12.;
          _o88;
        });
        _o87->err = .165;
        _o87->mid = .78;
        _o87->skill = 7.;
        _o87->fast = 13.;
        _o87->step = ({
          auto _o89 = mk<Step>();
          _o89->at = .45;
          _o89->v = 5.;
          _o89->k = 30.;
          _o89->a = 220.;
          _o89;
        });
        _o87->catch_ = ({
          auto _o90 = mk<Catch>();
          _o90->v = 2.5;
          _o90->at = .34;
          _o90->near = .1;
          _o90->max = .16;
          _o90;
        });
        _o87->absorb = 45.;
        _o87->hold = .09;
        _o87->run = .32;
        _o87->settle = .3;
        _o87->ahead = .05;
        _o87->side = 1.1;
        _o87->pop = 9.;
        _o87->wild = 2.6;
        _o87->again = 3.;
        _o87->steer = .3;
        _o87->turnIn = .09;
        _o87->near = .8;
        _o87->gain = 2.4;
        _o87->top = 12.;
        _o87->heavy = 2.4;
        _o87->shaken = .7;
        _o87->running = 1.35;
        _o87->pressed = 1.3;
        _o87->weak = 1.35;
        _o87->chest = 1.15;
        _o87->thigh = 1.1;
        _o87->head = 1.3;
        _o87->human = .55;
        _o87->time = .34;
        _o87;
      });
      _o66;
    });
    _o1->root = ({
      auto _o91 = mk<Root>();
      _o91->step = .05;
      _o91->carry =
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
      _o91->aim = Dict<Arr<Num>>::make()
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
      _o91->side = Dict<Arr<Num>>::make()
                       .put(s_elast, Arr<Num>({0., -.4, -.7, -.3, .8, 2., 2.3, 1.7, .8, .2, 0.}))
                       .put(s_feint, Arr<Num>({.11, -.05, -.74, -1.44, -1.42, -.98, -.19, .48, .81, 1.18}))
                       .put(s_double, Arr<Num>({0., -.3, -.5, .2, 1.5, 2.6, 2.4, 1.3, .4}))
                       .put(s_sole, Arr<Num>({0., .5, 1.3, 2., 2.3, 2.1, 1.5, .8, .3, 0.}))
                       .put(s_nut, Arr<Num>({0., 0., .4, 1.2, 2., 2.1, 1.4, .6, 0.}))
                       .put(s_step, Arr<Num>({0., -.35, -.6, -.55, -.2, .25, .55, .6, .45, .25, .1, 0.}))
                       .put(s_spin, Arr<Num>({0., .25, .5, .6, .55, .4, .25, .1, 0., 0., 0.}));
      _o91->ahead = Dict<Arr<Num>>::make().put(s_drag, Arr<Num>({0., -.5, -1.1, -1.5, -1.5, -1.1, -.6, -.2, 0., 0., 0.}));
      _o91->stop = ({
        auto _o92 = mk<Stop>();
        _o92->base = 1.12;
        _o92->fade = .38;
        _o92;
      });
      _o91;
    });
    _o1->rules = ({
      auto _o93 = mk<Rules>();
      _o93->runUp = ({
        auto _o94 = mk<RunUp>();
        _o94->t = .42;
        _o94->back = 1.9;
        _o94->near = .5;
        _o94;
      });
      _o93->adv = ({
        auto _o95 = mk<Adv2>();
        _o95->t = 2.4;
        _o95->keep = 1.7;
        _o95->gain = .12;
        _o95->from = -12.;
        _o95->win = 9.;
        _o95;
      });
      _o93->lost = ({
        auto _o96 = mk<Lost>();
        _o96->base = .6;
        _o96->goal = .6;
        _o96->sub = .45;
        _o96->card = .5;
        _o96->foul = .12;
        _o96->pen = .8;
        _o96->max = 7.;
        _o96;
      });
      _o93->red = ({
        auto _o97 = mk<Red>();
        _o97->last = .6;
        _o97->lastFrom = 12.;
        _o97->slide = .05;
        _o97;
      });
      _o93->throwIn = .14;
      _o93->throw_ = ({
        auto _o98 = mk<Throw>();
        _o98->back = .95;
        _o98->run = .62;
        _o98->whip = .17;
        _o98;
      });
      _o93->ownGoal = 3.;
      _o93->kickoff = 1.9;
      _o93->quick = ({
        auto _o99 = mk<Quick>();
        _o99->near = 13.;
        _o99->at = 1.;
        _o99->min = .35;
        _o99->wait = .3;
        _o99->far = 26.;
        _o99->ai = .18;
        _o99->counter = .3;
        _o99->mind = .4;
        _o99;
      });
      _o93->injury = ({
        auto _o100 = mk<Injury>();
        _o100->foul = .16;
        _o100->slide = .3;
        _o100->fall = .05;
        _o100->tired = 1.;
        _o100->serious = .22;
        _o100->muscle = .9;
        _o100->sprint = 7.;
        _o100->fit = .62;
        _o100->knock = 14.;
        _o100->down = 4.4;
        _o100->lost = .9;
        _o100->slow = .84;
        _o100->limp = .55;
        _o100;
      });
      _o93;
    });
    _o1->team = ({
      auto _o101 = mk<Team>();
      _o101->crowd = ({
        auto _o102 = mk<Crowd>();
        _o102->att = 8.;
        _o102->def = 5.5;
        _o102->leave = 5.;
        _o102;
      });
      _o101->chase = ({
        auto _o103 = mk<Chase>();
        _o103->hunt = 3.2;
        _o103->close = 2.8;
        _o103->mine = 1.8;
        _o103->logit = .3;
        _o103->giveUp = .12;
        _o103;
      });
      _o101->press = ({
        auto _o104 = mk<Press>();
        _o104->shadow = 1.1;
        _o104->counter = 2.;
        _o104->counterZone = 2.;
        _o104->cover = 6.2;
        _o104->coverBox = 3.;
        _o104->lane = .6;
        _o104->guard = 9.;
        _o104->settle = .5;
        _o104->calm = .8;
        _o104->read = 1.2;
        _o104->tilt = .5;
        _o104;
      });
      _o101->line = ({
        auto _o105 = mk<Line>();
        _o105->k = .55;
        _o105->back = 17.;
        _o105->min = -45.5;
        _o105->max = 7.;
        _o105->drop = 3.5;
        _o105->step = 3.;
        _o105->trackFrom = 16.;
        _o105->track = 3.;
        _o105->hurry = .96;
        _o105->flat = .8;
        _o105->out = 6.;
        _o105->up = 6.;
        _o105->deep = ({
          auto _o106 = mk<Deep>();
          _o106->from = -10.;
          _o106->to = -32.;
          _o106->line = 3.5;
          _o106->mid = 6.5;
          _o106->gap = 3.;
          _o106;
        });
        _o105;
      });
      _o101->adapt = ({
        auto _o107 = mk<Adapt>();
        _o107->from = 5.;
        _o107->learn = .09;
        _o107->need = 9.;
        _o107->share = .24;
        _o107->shift = 4.;
        _o107->tight = .8;
        _o107;
      });
      _o101->support = ({
        auto _o108 = mk<Support>();
        _o108->wide = 24.;
        _o108->turn = .5;
        _o108->free = 3.6;
        _o108->open = .85;
        _o108->clear = 2.4;
        _o108->lane = 2.6;
        _o108->trap = 2.6;
        _o108->ahead = .4;
        _o108->reach = .7;
        _o108->grow = .1;
        _o108->hid = .1;
        _o108->hide = 2.5;
        _o108->move = .35;
        _o108->stay = 1.5;
        _o108->many = 4.;
        _o108->near = 7.;
        _o108->far = 19.;
        _o108->lead = .4;
        _o108->wake = .9;
        _o108->pace = 2.2;
        _o108;
      });
      _o101->mark = ({
        auto _o109 = mk<Mark>();
        _o109->zone = .8;
        _o109->mix = 1.;
        _o109->man = 1.3;
        _o109;
      });
      _o101->runs = ({
        auto _o110 = mk<Runs>();
        _o110->every = Arr<Num>({1.5, 2.8});
        _o110->max = 2.;
        _o110->decoy = .5;
        _o110->fake = ({
          auto _o111 = mk<Fake>();
          _o111->near = 2.4;
          _o111->t = .4;
          _o111->v = 3.2;
          _o111->odds = .7;
          _o111;
        });
        _o110->underlap = .45;
        _o110->drop = .22;
        _o110;
      });
      _o101->rest = ({
        auto _o112 = mk<Rest>();
        _o112->min = 3.;
        _o112;
      });
      _o101->effort = ({
        auto _o113 = mk<Effort>();
        _o113->walk = 1.8;
        _o113->free = 1.5;
        _o113->k = .55;
        _o113->run = 5.4;
        _o113->near = 10.;
        _o113->far = 24.;
        _o113->plus = 1.4;
        _o113->wake = 2.4;
        _o113->back = 14.;
        _o113;
      });
      _o101->orders = ({
        auto _o114 = mk<Orders>();
        _o114->max = 4.;
        _o114->press = .8;
        _o114->up = 7.;
        _o114->wait = 24.;
        _o114->tight = .96;
        _o114;
      });
      _o101->situation = ({
        auto _o115 = mk<Situation2>();
        _o115->final = 75.;
        _o115->lead = .8;
        _o115->trail = 1.;
        _o115->counter = 5.;
        _o115->mates = .4;
        _o115;
      });
      _o101->styles = Dict<Ref<Styles>>::make()
                          .put(s_balanced, ({
                                 auto _o116 = mk<Styles>();
                                 _o116->win = 4.5;
                                 _o116->hunt = 2.;
                                 _o116->n = s250_;
                                 _o116->press = 0.;
                                 _o116->line = 0.;
                                 _o116->fwd = .085;
                                 _o116->runs = 1.;
                                 _o116->width = 1.;
                                 _o116->long_ = 0.;
                                 _o116->hold = 0.;
                                 _o116->break_ = 1.35;
                                 _o116;
                               }))
                          .put(s_keep, ({
                                 auto _o117 = mk<Styles>();
                                 _o117->win = 2.5;
                                 _o117->hunt = 3.2;
                                 _o117->n = s252_;
                                 _o117->press = 0.;
                                 _o117->line = 2.;
                                 _o117->fwd = .05;
                                 _o117->runs = 1.5;
                                 _o117->width = 1.;
                                 _o117->long_ = -.5;
                                 _o117->hold = 1.;
                                 _o117->break_ = .7;
                                 _o117;
                               }))
                          .put(s_counter, ({
                                 auto _o118 = mk<Styles>();
                                 _o118->win = 6.;
                                 _o118->hunt = 2.4;
                                 _o118->n = s254_;
                                 _o118->press = 0.;
                                 _o118->line = -3.;
                                 _o118->fwd = .12;
                                 _o118->runs = .6;
                                 _o118->width = .95;
                                 _o118->long_ = .15;
                                 _o118->hold = -.5;
                                 _o118->break_ = 2.1;
                                 _o118;
                               }))
                          .put(s_long, ({
                                 auto _o119 = mk<Styles>();
                                 _o119->win = 6.;
                                 _o119->hunt = 1.2;
                                 _o119->n = s256_;
                                 _o119->press = 0.;
                                 _o119->line = -5.;
                                 _o119->fwd = .135;
                                 _o119->runs = .7;
                                 _o119->width = .92;
                                 _o119->long_ = 1.;
                                 _o119->hold = -.6;
                                 _o119->break_ = 1.9;
                                 _o119;
                               }))
                          .put(s_wings, ({
                                 auto _o120 = mk<Styles>();
                                 _o120->win = 4.5;
                                 _o120->hunt = 2.;
                                 _o120->n = s258_;
                                 _o120->press = 0.;
                                 _o120->line = 0.;
                                 _o120->fwd = .085;
                                 _o120->runs = 1.;
                                 _o120->width = 1.1;
                                 _o120->long_ = .2;
                                 _o120->hold = 0.;
                                 _o120->break_ = 1.35;
                                 _o120;
                               }))
                          .put(s_high, ({
                                 auto _o121 = mk<Styles>();
                                 _o121->win = 4.5;
                                 _o121->hunt = 3.6;
                                 _o121->n = s260_;
                                 _o121->press = .8;
                                 _o121->line = 5.;
                                 _o121->fwd = .095;
                                 _o121->runs = .9;
                                 _o121->width = 1.;
                                 _o121->long_ = -.1;
                                 _o121->hold = 0.;
                                 _o121->break_ = 1.5;
                                 _o121;
                               }))
                          .put(s_deep, ({
                                 auto _o122 = mk<Styles>();
                                 _o122->win = 5.5;
                                 _o122->hunt = 1.2;
                                 _o122->n = s262_;
                                 _o122->press = -.8;
                                 _o122->line = -7.;
                                 _o122->fwd = .1;
                                 _o122->runs = 1.1;
                                 _o122->width = .88;
                                 _o122->long_ = .4;
                                 _o122->hold = -.2;
                                 _o122->break_ = 1.7;
                                 _o122;
                               }));
      _o101;
    });
    _o1->drill = ({
      auto _o123 = mk<Drill2>();
      _o123->after = 2.1;
      _o123->limit = 14.;
      _o123->lost = .5;
      _o123->away = -6.;
      _o123->free = ({
        auto _o124 = mk<Free>();
        _o124->dist = Arr<Num>({19.5, 24., 28.5});
        _o124->wide = Arr<Num>({9., 15.});
        _o124->mid = 4.;
        _o124->box = 17.4;
        _o124;
      });
      _o123->duel = ({
        auto _o125 = mk<OpenDrill>();
        _o125->x = Arr<Num>({22., 29.});
        _o125->z = 14.;
        _o125->mates = 7.;
        _o125->back = 4.5;
        _o125->men = Arr<Num>({0., 0.});
        _o125;
      });
      _o123->dribble = ({
        auto _o126 = mk<OpenDrill>();
        _o126->x = Arr<Num>({12., 18.});
        _o126->z = 18.;
        _o126->mates = 9.;
        _o126->back = 10.;
        _o126->men = Arr<Num>({9., 17.});
        _o126;
      });
      _o123;
    });
    _o1;
  });
  DIFF = CFG->difficulty;
}
}  // namespace g
