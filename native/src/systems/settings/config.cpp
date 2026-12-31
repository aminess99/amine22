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
        _o21->keep = .2;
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
      _o28->rate = 1.9;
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
      _o28->lunge = ({
        auto _o39 = mk<Lunge>();
        _o39->keep = .45;
        _o39->acc = 13.;
        _o39;
      });
      _o28->brave = ({
        auto _o40 = mk<Brave>();
        _o40->far = 6.5;
        _o40->side = 1.7;
        _o40->base = .22;
        _o40->awr = .55;
        _o40->reach = .95;
        _o40->stop = .6;
        _o40->glance = .6;
        _o40->slide = ({
          auto _o41 = mk<Slide>();
          _o41->try_ = .55;
          _o41->far = 1.9;
          _o41->max = 5.;
          _o41->side = 2.5;
          _o41->v = 5.6;
          _o41;
        });
        _o40;
      });
      _o28->air = ({
        auto _o42 = mk<Air>();
        _o42->height = .035;
        _o42->str = .4;
        _o42->timing = .5;
        _o42->pos = .35;
        _o42->room = 1.25;
        _o42->push = 1.1;
        _o42;
      });
      _o28->rise = ({
        auto _o43 = mk<Rise>();
        _o43->slow = .38;
        _o43->near = 8.;
        _o43->quick = .45;
        _o43->stun = .7;
        _o43->foul = .6;
        _o43;
      });
      _o28;
    });
    _o1->keeper = ({
      auto _o44 = mk<Keeper>();
      _o44->react = .25;
      _o44->reactRange = .1;
      _o44->reactSkill = .25;
      _o44->see = .95;
      _o44->screen = .5;
      _o44->skill = 1.7;
      _o44->dive = ({
        auto _o45 = mk<Dive2>();
        _o45->from = .7;
        _o45->base = 4.4;
        _o45->gk = 1.7;
        _o45;
      });
      _o44->reach = ({
        auto _o46 = mk<Reach>();
        _o46->stand = .85;
        _o46->dive = .45;
        _o46->front = .42;
        _o46;
      });
      _o44->save = ({
        auto _o47 = mk<Save>();
        _o47->base = 1.12;
        _o47->speed = .0125;
        _o47->wide = .22;
        _o47->fly = .1;
        _o47->far = .5;
        _o47->gk = .8;
        _o47->from = .55;
        _o47->time = .3;
        _o47->max = .14;
        _o47;
      });
      _o44->touch = ({
        auto _o48 = mk<Touch2>();
        _o48->late = .46;
        _o48->chest = .3;
        _o48->stand = .72;
        _o48->dive = .28;
        _o48->keep = Arr<Num>({.45, .8});
        _o48->side = Arr<Num>({.8, 4.});
        _o48;
      });
      _o44->out = ({
        auto _o49 = mk<Out>();
        _o49->close = 11.;
        _o49->gap = 2.3;
        _o49->most = 5.5;
        _o49->k = .13;
        _o49->min = .7;
        _o49->max = 9.;
        _o49->shot = 38.;
        _o49->near = .9;
        _o49->slope = .035;
        _o49;
      });
      _o44->back = ({
        auto _o50 = mk<Back>();
        _o50->over = 2.1;
        _o50->line = .35;
        _o50->v = .85;
        _o50->from = .8;
        _o50;
      });
      _o44->feet = ({
        auto _o51 = mk<Feet>();
        _o51->far = 2.6;
        _o51->cost = .14;
        _o51;
      });
      _o44->again = ({
        auto _o52 = mk<Again>();
        _o52->near = 12.;
        _o52->at = .24;
        _o52;
      });
      _o44->sweep = ({
        auto _o53 = mk<Sweep>();
        _o53->margin = .3;
        _o53->far = 17.;
        _o53->bold = 6.;
        _o53;
      });
      _o44->reflex = ({
        auto _o54 = mk<Reflex>();
        _o54->last = .2;
        _o54->beat = 2.6;
        _o54->weak = .35;
        _o54->far = 14.;
        _o54->t = .36;
        _o54->base = .3;
        _o54->rea = 1.4;
        _o54->gk = 1.1;
        _o54->wide = 1.75;
        _o54;
      });
      _o44->cross = ({
        auto _o55 = mk<Cross2>();
        _o55->margin = .3;
        _o55;
      });
      _o44->throw_ = 34.;
      _o44->hold = Arr<Num>({1.1, 2.2});
      _o44->grip = ({
        auto _o56 = mk<Grip>();
        _o56->v = 13.;
        _o56->k = .055;
        _o56->fly = .7;
        _o56;
      });
      _o44->block = ({
        auto _o57 = mk<Block>();
        _o57->bad = .14;
        _o57->gk = .6;
        _o57->fast = .012;
        _o57->a0 = .9;
        _o57->a1 = 1.3;
        _o57->v0 = .36;
        _o57->v1 = .56;
        _o57->rush = 2.2;
        _o57;
      });
      _o44->parry = ({
        auto _o58 = mk<Parry>();
        _o58->p = .85;
        _o58->v = 15.;
        _o58->keep = .36;
        _o58->up = 9.;
        _o58;
      });
      _o44->inside = .55;
      _o44->gather = .16;
      _o44->safe = .45;
      _o44;
    });
    _o1->player = ({
      auto _o59 = mk<Player>();
      _o59->speed = ({
        auto _o60 = mk<Speed>();
        _o60->base = 6.6;
        _o60->pace = 1.9;
        _o60->tired = .12;
        _o60;
      });
      _o59->accel = ({
        auto _o61 = mk<Accel>();
        _o61->user = 17.;
        _o61->ai = 14.5;
        _o61->fade = .58;
        _o61->skill = .35;
        _o61->cut = 27.;
        _o61->root = 22.;
        _o61->heavy = .26;
        _o61->plant0 = .5;
        _o61->plantT = .12;
        _o61->turnFrom = .12;
        _o61->turnUser = 27.;
        _o61->turnAi = 18.;
        _o61->late = ({
          auto _o62 = mk<Late2>();
          _o62->from = 2.4;
          _o62->to = 6.6;
          _o62->user = 1.9;
          _o62->ai = 1.4;
          _o62->skill = 2.2;
          _o62->boost = 2.6;
          _o62;
        });
        _o61->eta = ({
          auto _o63 = mk<Eta>();
          _o63->mid = 5.;
          _o63->low = 8.2;
          _o63->high = 2.6;
          _o63;
        });
        _o61;
      });
      _o59->fatigue = ({
        auto _o64 = mk<Fatigue>();
        _o64->acc = .2;
        _o64->react = .45;
        _o64->pass = .4;
        _o64->touch = .3;
        _o64;
      });
      _o59->puff = ({
        auto _o65 = mk<Puff>();
        _o65->v = 6.2;
        _o65->t = 3.6;
        _o65->back = 5.;
        _o65->chase = .55;
        _o65->low = .4;
        _o65->pass = .4;
        _o65->shot = .35;
        _o65->skill = .08;
        _o65->dash = .25;
        _o65->ai = .03;
        _o65;
      });
      _o59->air = ({
        auto _o66 = mk<Air2>();
        _o66->from = .08;
        _o66->to = .52;
        _o66->acc = 2.2;
        _o66->land = .55;
        _o66->end = .7;
        _o66->nod = 1.86;
        _o66->bike = ({
          auto _o67 = mk<Bike>();
          _o67->goal = 16.;
          _o67->low = 1.4;
          _o67->high = 2.1;
          _o67->near = .65;
          _o67->back = -.2;
          _o67->room = 1.1;
          _o67->try_ = .6;
          _o67;
        });
        _o66->dive = ({
          auto _o68 = mk<Dive3>();
          _o68->goal = 13.;
          _o68->low = .6;
          _o68->high = 1.5;
          _o68->near = .85;
          _o68->far = 1.7;
          _o68->body = .7;
          _o68->reach = 1.15;
          _o68->try_ = .6;
          _o68->top = 8.;
          _o68;
        });
        _o66;
      });
      _o59->brake = ({
        auto _o69 = mk<Brake>();
        _o69->user = 19.;
        _o69->ai = 16.5;
        _o69;
      });
      _o59->turn = ({
        auto _o70 = mk<Turn>();
        _o70->normal = 10.;
        _o70->fast = 15.;
        _o70->gain = 13.;
        _o70;
      });
      _o59->reaction = ({
        auto _o71 = mk<Reaction>();
        _o71->shy = 3.5;
        _o71->last = .1;
        _o71->come = 6.6;
        _o71->side = 1.3;
        _o71->pull = 1.;
        _o71->turn = .3;
        _o71->near = .45;
        _o71->step = 2.6;
        _o71->slow = .36;
        _o71->fast = .1;
        _o71;
      });
      _o59->control = ({
        auto _o72 = mk<Control>();
        _o72->reach = 1.05;
        _o72->stretch = .98;
        _o72->toe = .33;
        _o72->graze = .68;
        _o72->ready = .25;
        _o72->steal = 1.1;
        _o72->front = .035;
        _o72->meet = .66;
        _o72->closing = 1.2;
        _o72->body = .32;
        _o72->bodyTop = 1.6;
        _o72->head = .42;
        _o72->plant = .56;
        _o72->heel = .22;
        _o72->cushion = .26;
        _o72->absorb = 12.;
        _o72->step = 22.;
        _o72->adjust = 4.8;
        _o72->plantTurn = 7.;
        _o72->wait = ({
          auto _o73 = mk<Wait>();
          _o73->near = .06;
          _o73->at = .12;
          _o73->in = .1;
          _o73->k = 7.;
          _o73->slow = .92;
          _o73->max = .36;
          _o73->v = 3.;
          _o73->absorb = 26.;
          _o73->pass = .11;
          _o73->shot = .17;
          _o73;
        });
        _o72->push = .05;
        _o72->perSpeed = .085;
        _o72->loose = .55;
        _o72->lag = 12.;
        _o72->lagRun = 19.;
        _o72;
      });
      _o59->dribble = ({
        auto _o74 = mk<Dribble>();
        _o74->from = 1.8;
        _o74->drag = 5.;
        _o74->turn = .32;
        _o74->over = 2.4;
        _o74->under = .34;
        _o74->reach = 1.;
        _o74->lose = 1.9;
        _o74->lost = 2.7;
        _o74->free = 1.2;
        _o74->time = .3;
        _o74->perSpeed = .068;
        _o74->chase = .8;
        _o74->fetch = .85;
        _o74->press = 2.6;
        _o74->tight = .62;
        _o74->acc = 14.;
        _o74->ahead = .42;
        _o74->reachPer = .015;
        _o74->err = .16;
        _o74->dash = 1.09;
        _o74->max = 13.5;
        _o74->lift = .1;
        _o74->sideFoot = .16;
        _o74->shaken = 3.;
        _o74->still = ({
          auto _o75 = mk<Still>();
          _o75->at = .44;
          _o75->free = .26;
          _o75->rest = .38;
          _o75->t = .3;
          _o75->v = 1.;
          _o75->max = 3.;
          _o75;
        });
        _o74;
      });
      _o59->contact = ({
        auto _o76 = mk<Contact>();
        _o76->low = ({
          auto _o77 = mk<Low>();
          _o77->r = .4;
          _o77->air = .4;
          _o77->run = 2.2;
          _o77->see = .2;
          _o77->hop = .72;
          _o77->skill = .6;
          _o77->push = 4.;
          _o77->stop = 14.;
          _o77->trip = 1.6;
          _o77->bal = 4.;
          _o77->fall = 6.6;
          _o77;
        });
        _o76->leg = .24;
        _o76->legT = .4;
        _o76->legV = 2.6;
        _o76->keeper = 1.6;
        _o76->gap = .8;
        _o76->idle = ({
          auto _o78 = mk<Idle>();
          _o78->room = .82;
          _o78->low = 1.05;
          _o78->v = 3.;
          _o78;
        });
        _o76->push = .7;
        _o76->ahead = .7;
        _o76->room = .95;
        _o76->steer = 20.;
        _o76;
      });
      _o59->touch = ({
        auto _o79 = mk<Touch3>();
        _o79->err = .165;
        _o79->mid = .78;
        _o79->skill = 7.;
        _o79->fast = 13.;
        _o79->step = ({
          auto _o80 = mk<Step>();
          _o80->at = .45;
          _o80->v = 5.;
          _o80->k = 30.;
          _o80->a = 220.;
          _o80;
        });
        _o79->catch_ = ({
          auto _o81 = mk<Catch>();
          _o81->v = 2.5;
          _o81->at = .34;
          _o81->near = .1;
          _o81->max = .16;
          _o81;
        });
        _o79->absorb = 45.;
        _o79->hold = .09;
        _o79->run = .32;
        _o79->settle = .3;
        _o79->ahead = .05;
        _o79->side = 1.1;
        _o79->pop = 9.;
        _o79->wild = 2.6;
        _o79->again = 3.;
        _o79->steer = .3;
        _o79->turnIn = .09;
        _o79->near = .8;
        _o79->gain = 2.4;
        _o79->top = 12.;
        _o79->heavy = 2.4;
        _o79->shaken = .7;
        _o79->running = 1.35;
        _o79->pressed = 1.3;
        _o79->weak = 1.35;
        _o79->chest = 1.15;
        _o79->thigh = 1.1;
        _o79->head = 1.3;
        _o79->human = .55;
        _o79->time = .34;
        _o79;
      });
      _o59;
    });
    _o1->root = ({
      auto _o82 = mk<Root>();
      _o82->step = .05;
      _o82->carry =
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
      _o82->aim = Dict<Arr<Num>>::make()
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
      _o82->side = Dict<Arr<Num>>::make()
                       .put(s_elast, Arr<Num>({0., -.4, -.7, -.3, .8, 2., 2.3, 1.7, .8, .2, 0.}))
                       .put(s_feint, Arr<Num>({.11, -.05, -.74, -1.44, -1.42, -.98, -.19, .48, .81, 1.18}))
                       .put(s_double, Arr<Num>({0., -.3, -.5, .2, 1.5, 2.6, 2.4, 1.3, .4}))
                       .put(s_sole, Arr<Num>({0., .5, 1.3, 2., 2.3, 2.1, 1.5, .8, .3, 0.}))
                       .put(s_nut, Arr<Num>({0., 0., .4, 1.2, 2., 2.1, 1.4, .6, 0.}))
                       .put(s_step, Arr<Num>({0., -.35, -.6, -.55, -.2, .25, .55, .6, .45, .25, .1, 0.}))
                       .put(s_spin, Arr<Num>({0., .25, .5, .6, .55, .4, .25, .1, 0., 0., 0.}));
      _o82->ahead = Dict<Arr<Num>>::make().put(s_drag, Arr<Num>({0., -.5, -1.1, -1.5, -1.5, -1.1, -.6, -.2, 0., 0., 0.}));
      _o82->stop = ({
        auto _o83 = mk<Stop>();
        _o83->base = 1.12;
        _o83->fade = .38;
        _o83;
      });
      _o82;
    });
    _o1->rules = ({
      auto _o84 = mk<Rules>();
      _o84->runUp = ({
        auto _o85 = mk<RunUp>();
        _o85->t = .42;
        _o85->back = 1.9;
        _o85->near = .5;
        _o85;
      });
      _o84->adv = ({
        auto _o86 = mk<Adv2>();
        _o86->t = 2.4;
        _o86->keep = 1.7;
        _o86->gain = .12;
        _o86->from = -12.;
        _o86->win = 9.;
        _o86;
      });
      _o84->lost = ({
        auto _o87 = mk<Lost>();
        _o87->base = .6;
        _o87->goal = .6;
        _o87->sub = .45;
        _o87->card = .5;
        _o87->foul = .12;
        _o87->pen = .8;
        _o87->max = 7.;
        _o87;
      });
      _o84->red = ({
        auto _o88 = mk<Red>();
        _o88->last = .6;
        _o88->lastFrom = 12.;
        _o88->slide = .05;
        _o88;
      });
      _o84->throwIn = .14;
      _o84->throw_ = ({
        auto _o89 = mk<Throw>();
        _o89->back = .95;
        _o89->run = .62;
        _o89->whip = .17;
        _o89;
      });
      _o84->ownGoal = 3.;
      _o84->kickoff = 1.9;
      _o84->quick = ({
        auto _o90 = mk<Quick>();
        _o90->near = 13.;
        _o90->at = 1.;
        _o90->min = .35;
        _o90->wait = .3;
        _o90->far = 26.;
        _o90->ai = .18;
        _o90->counter = .3;
        _o90->mind = .4;
        _o90;
      });
      _o84->injury = ({
        auto _o91 = mk<Injury>();
        _o91->foul = .16;
        _o91->slide = .3;
        _o91->fall = .05;
        _o91->tired = 1.;
        _o91->serious = .22;
        _o91->muscle = .9;
        _o91->sprint = 7.;
        _o91->fit = .62;
        _o91->knock = 14.;
        _o91->down = 4.4;
        _o91->lost = .9;
        _o91->slow = .84;
        _o91->limp = .55;
        _o91;
      });
      _o84;
    });
    _o1->team = ({
      auto _o92 = mk<Team>();
      _o92->crowd = ({
        auto _o93 = mk<Crowd>();
        _o93->att = 8.;
        _o93->def = 5.5;
        _o93->leave = 5.;
        _o93;
      });
      _o92->chase = ({
        auto _o94 = mk<Chase>();
        _o94->hunt = 3.2;
        _o94->close = 2.8;
        _o94->mine = 1.8;
        _o94->logit = .3;
        _o94->giveUp = .12;
        _o94;
      });
      _o92->press = ({
        auto _o95 = mk<Press>();
        _o95->shadow = 1.1;
        _o95->counter = 2.;
        _o95->counterZone = 2.;
        _o95->cover = 6.2;
        _o95->coverBox = 3.;
        _o95->lane = .6;
        _o95->guard = 9.;
        _o95->settle = .5;
        _o95->calm = .8;
        _o95->read = 1.2;
        _o95->tilt = .5;
        _o95;
      });
      _o92->line = ({
        auto _o96 = mk<Line>();
        _o96->k = .55;
        _o96->back = 17.;
        _o96->min = -45.5;
        _o96->max = 7.;
        _o96->drop = 3.5;
        _o96->step = 3.;
        _o96->trackFrom = 16.;
        _o96->track = 3.;
        _o96->hurry = .96;
        _o96->flat = .8;
        _o96->out = 6.;
        _o96;
      });
      _o92->adapt = ({
        auto _o97 = mk<Adapt>();
        _o97->from = 5.;
        _o97->learn = .09;
        _o97->need = 9.;
        _o97->share = .24;
        _o97->shift = 4.;
        _o97->tight = .8;
        _o97;
      });
      _o92->support = ({
        auto _o98 = mk<Support>();
        _o98->wide = 24.;
        _o98->turn = .5;
        _o98->free = 3.6;
        _o98->open = .85;
        _o98->clear = 2.4;
        _o98->lane = 2.6;
        _o98->trap = 2.6;
        _o98->ahead = .4;
        _o98->reach = .7;
        _o98->grow = .1;
        _o98->hid = .1;
        _o98->hide = 2.5;
        _o98->move = .35;
        _o98->stay = 1.5;
        _o98->many = 4.;
        _o98->near = 7.;
        _o98->far = 19.;
        _o98->lead = .4;
        _o98->wake = .9;
        _o98->pace = 2.2;
        _o98;
      });
      _o92->mark = ({
        auto _o99 = mk<Mark>();
        _o99->zone = .8;
        _o99->mix = 1.;
        _o99->man = 1.3;
        _o99;
      });
      _o92->runs = ({
        auto _o100 = mk<Runs>();
        _o100->every = Arr<Num>({1.5, 2.8});
        _o100->max = 2.;
        _o100->decoy = .5;
        _o100->fake = ({
          auto _o101 = mk<Fake>();
          _o101->near = 2.4;
          _o101->t = .4;
          _o101->v = 3.2;
          _o101->odds = .7;
          _o101;
        });
        _o100->underlap = .45;
        _o100->drop = .22;
        _o100;
      });
      _o92->rest = ({
        auto _o102 = mk<Rest>();
        _o102->min = 3.;
        _o102;
      });
      _o92->orders = ({
        auto _o103 = mk<Orders>();
        _o103->max = 4.;
        _o103->press = .8;
        _o103->up = 7.;
        _o103->wait = 24.;
        _o103->tight = .96;
        _o103;
      });
      _o92->situation = ({
        auto _o104 = mk<Situation2>();
        _o104->final = 75.;
        _o104->lead = .8;
        _o104->trail = 1.;
        _o104->counter = 5.;
        _o104->mates = .4;
        _o104;
      });
      _o92->styles = Dict<Ref<Styles>>::make()
                         .put(s_balanced, ({
                                auto _o105 = mk<Styles>();
                                _o105->win = 4.5;
                                _o105->hunt = 2.;
                                _o105->n = s250_;
                                _o105->press = 0.;
                                _o105->line = 0.;
                                _o105->fwd = .085;
                                _o105->runs = 1.;
                                _o105->width = 1.;
                                _o105->long_ = 0.;
                                _o105->hold = 0.;
                                _o105->break_ = 1.35;
                                _o105;
                              }))
                         .put(s_keep, ({
                                auto _o106 = mk<Styles>();
                                _o106->win = 2.5;
                                _o106->hunt = 3.2;
                                _o106->n = s252_;
                                _o106->press = 0.;
                                _o106->line = 2.;
                                _o106->fwd = .05;
                                _o106->runs = 1.5;
                                _o106->width = 1.;
                                _o106->long_ = -.5;
                                _o106->hold = 1.;
                                _o106->break_ = .7;
                                _o106;
                              }))
                         .put(s_counter, ({
                                auto _o107 = mk<Styles>();
                                _o107->win = 6.;
                                _o107->hunt = 2.4;
                                _o107->n = s254_;
                                _o107->press = 0.;
                                _o107->line = -3.;
                                _o107->fwd = .12;
                                _o107->runs = .6;
                                _o107->width = .95;
                                _o107->long_ = .15;
                                _o107->hold = -.5;
                                _o107->break_ = 2.1;
                                _o107;
                              }))
                         .put(s_long, ({
                                auto _o108 = mk<Styles>();
                                _o108->win = 6.;
                                _o108->hunt = 1.2;
                                _o108->n = s256_;
                                _o108->press = 0.;
                                _o108->line = -5.;
                                _o108->fwd = .135;
                                _o108->runs = .7;
                                _o108->width = .92;
                                _o108->long_ = 1.;
                                _o108->hold = -.6;
                                _o108->break_ = 1.9;
                                _o108;
                              }))
                         .put(s_wings, ({
                                auto _o109 = mk<Styles>();
                                _o109->win = 4.5;
                                _o109->hunt = 2.;
                                _o109->n = s258_;
                                _o109->press = 0.;
                                _o109->line = 0.;
                                _o109->fwd = .085;
                                _o109->runs = 1.;
                                _o109->width = 1.1;
                                _o109->long_ = .2;
                                _o109->hold = 0.;
                                _o109->break_ = 1.35;
                                _o109;
                              }))
                         .put(s_high, ({
                                auto _o110 = mk<Styles>();
                                _o110->win = 4.5;
                                _o110->hunt = 3.6;
                                _o110->n = s260_;
                                _o110->press = .8;
                                _o110->line = 5.;
                                _o110->fwd = .095;
                                _o110->runs = .9;
                                _o110->width = 1.;
                                _o110->long_ = -.1;
                                _o110->hold = 0.;
                                _o110->break_ = 1.5;
                                _o110;
                              }))
                         .put(s_deep, ({
                                auto _o111 = mk<Styles>();
                                _o111->win = 5.5;
                                _o111->hunt = 1.2;
                                _o111->n = s262_;
                                _o111->press = -.8;
                                _o111->line = -7.;
                                _o111->fwd = .1;
                                _o111->runs = 1.1;
                                _o111->width = .88;
                                _o111->long_ = .4;
                                _o111->hold = -.2;
                                _o111->break_ = 1.7;
                                _o111;
                              }));
      _o92;
    });
    _o1;
  });
  DIFF = CFG->difficulty;
}
}  // namespace g
