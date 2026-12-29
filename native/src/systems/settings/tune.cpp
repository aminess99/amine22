/* مولّد من tune.js بأداة native/jsc: لا تعدّله هنا */
#include "../game.h"
namespace g {
Ref<TUNET> TUNE;
void init_tune() {
  /* كل أرقام الكاميرا والتحكم والمساعدة في مكان واحد. غيّر رقماً هنا فيتغير في اللعبة والخادم معاً.
     المسافات بالمتر، والزوايا بالدرجات، والأزمنة بالثواني.*/
  TUNE = ({
    auto _o1 = mk<TUNET>();
    _o1->sim = ({
      auto _o2 = mk<Sim2>();
      _o2->step = 1. / 60.;
      _o2->max = 4.;
      _o2;
    });
    _o1->cam = ({
      auto _o3 = mk<Cam>();
      _o3->presets = ({
        auto _o4 = mk<Presets>();
        _o4->wide = ({
          auto _o5 = mk<Wide>();
          _o5->n = s307_;
          _o5->view = s_side;
          _o5->h = 15.5;
          _o5->d = 31.;
          _o5->a = 7.;
          _o5->fov = 31.;
          _o5->zoom = 1.;
          _o5->follow = 6.;
          _o5->smooth = .35;
          _o5->box = .2;
          _o5->spread = 1.;
          _o5->pan = 0.;
          _o5->track = .82;
          _o5;
        });
        _o4->zoom = ({
          auto _o6 = mk<Zoom>();
          _o6->n = s308_;
          _o6->view = s_side;
          _o6->h = 11.5;
          _o6->d = 25.5;
          _o6->a = 15.;
          _o6->fov = 32.;
          _o6->zoom = 1.;
          _o6->follow = 6.5;
          _o6->smooth = .35;
          _o6->box = .26;
          _o6->spread = .75;
          _o6->pan = 0.;
          _o6->track = .88;
          _o6;
        });
        _o4->stadium = ({
          auto _o7 = mk<Stadium>();
          _o7->n = s309_;
          _o7->view = s_side;
          _o7->h = 25.;
          _o7->d = 46.;
          _o7->a = 0.;
          _o7->fov = 30.;
          _o7->zoom = 1.;
          _o7->follow = 5.;
          _o7->smooth = .5;
          _o7->box = .1;
          _o7->spread = .35;
          _o7->pan = 0.;
          _o7->track = .64;
          _o7;
        });
        _o4->broadcast = ({
          auto _o8 = mk<Broadcast>();
          _o8->n = s310_;
          _o8->view = s_side;
          _o8->h = 19.;
          _o8->d = 41.;
          _o8->a = 0.;
          _o8->fov = 26.;
          _o8->zoom = 1.;
          _o8->follow = 5.5;
          _o8->smooth = .45;
          _o8->box = .3;
          _o8->spread = .7;
          _o8->pan = .62;
          _o8->track = .55;
          _o8;
        });
        _o4->vertical = ({
          auto _o9 = mk<Vertical>();
          _o9->n = s311_;
          _o9->view = s_goal;
          _o9->h = 13.;
          _o9->d = 18.;
          _o9->a = 0.;
          _o9->fov = 42.;
          _o9->zoom = 1.;
          _o9->follow = 6.;
          _o9->smooth = .3;
          _o9->box = .12;
          _o9->spread = .6;
          _o9->pan = 0.;
          _o9->track = .76;
          _o9;
        });
        _o4;
      });
      _o3->sliders = ({
        auto _o10 = mk<Sliders>();
        _o10->h = ({
          auto _11 = mk<TupO<Num, Num, Num, Str>>();
          _11->_0 = 6.;
          _11->_1 = 30.;
          _11->_2 = .5;
          _11->_3 = s313_;
          _11;
        });
        _o10->d = ({
          auto _12 = mk<TupO<Num, Num, Num, Str>>();
          _12->_0 = 14.;
          _12->_1 = 52.;
          _12->_2 = 1.;
          _12->_3 = s314_;
          _12;
        });
        _o10->a = ({
          auto _13 = mk<TupO<Num, Num, Num, Str>>();
          _13->_0 = 0.;
          _13->_1 = 25.;
          _13->_2 = 1.;
          _13->_3 = s315_;
          _13;
        });
        _o10->fov = ({
          auto _14 = mk<TupO<Num, Num, Num, Str>>();
          _14->_0 = 22.;
          _14->_1 = 55.;
          _14->_2 = 1.;
          _14->_3 = s316_;
          _14;
        });
        _o10->zoom = ({
          auto _15 = mk<TupO<Num, Num, Num, Str>>();
          _15->_0 = .7;
          _15->_1 = 1.6;
          _15->_2 = .05;
          _15->_3 = s317_;
          _15;
        });
        _o10->follow = ({
          auto _16 = mk<TupO<Num, Num, Num, Str>>();
          _16->_0 = 2.;
          _16->_1 = 12.;
          _16->_2 = .5;
          _16->_3 = s318_;
          _16;
        });
        _o10->smooth = ({
          auto _17 = mk<TupO<Num, Num, Num, Str>>();
          _17->_0 = 0.;
          _17->_1 = 1.;
          _17->_2 = .05;
          _17->_3 = s319_;
          _17;
        });
        _o10;
      });
      _o3->portrait = ({
        auto _o18 = mk<Portrait>();
        _o18->h = 1.5;
        _o18->d = 1.2;
        _o18->fov = 1.34;
        _o18->track = .94;
        _o18;
      });
      _o3->lead = 4.5;
      _o3->ballLead = .28;
      _o3->toward = .5;
      _o3->rush = 1.6;
      _o3->seen = .74;
      _o3->crowd = 7.;
      _o3->zoomOut = .75;
      _o3->zoomIn = 1.25;
      _o3->maxOut = 1.32;
      _o3->boxFrom = 20.;
      _o3->boxFull = 40.;
      _o3->tilt = .145;
      _o3->lift = 3.5;
      _o3->swoop = 27.;
      _o3->blend = ({
        auto _o19 = mk<Blend>();
        _o19->goalA = 1.4;
        _o19->goalB = 1.3;
        _o19->card = .8;
        _o19->play = .9;
        _o19->kick = 0.;
        _o19->end = 0.;
        _o19->pen = .8;
        _o19;
      });
      _o3;
    });
    _o1->cine = ({
      auto _o20 = mk<Cine>();
      _o20->intro = 8.2;
      _o20->kick = .9;
      _o20->kickRise = 2.;
      _o20->goalB = 2.75;
      _o20->end = 7.6;
      _o20->shake = 3.4;
      _o20->sub = 2.9;
      _o20->repFrom = 135.;
      _o20->repSlow = 58.;
      _o20->repSpeed = .95;
      _o20->repSlowSpeed = .45;
      _o20;
    });
    _o1->stick = ({
      auto _o21 = mk<Stick>();
      _o21->R = Arr<Num>({66., 52., 40.});
      _o21->dead = .1;
      _o21->curve = 1.2;
      _o21->smooth = Arr<Num>({.07, .045, .025});
      _o21;
    });
    _o1->pad = ({
      auto _o22 = mk<Pad>();
      _o22->dbl = .35;
      _o22->drag = 26.;
      _o22->far = 74.;
      _o22->tap = .16;
      _o22->keys = .2;
      _o22;
    });
    _o1->charge = ({
      auto _o23 = mk<Charge>();
      _o23->shoot = Arr<Num>({.12, .95});
      _o23->pass = Arr<Num>({0., .7});
      _o23;
    });
    _o1->assist = Arr<Ref<ASTT>>({({
                                    auto _o24 = mk<ASTT>();
                                    _o24->n = s320_;
                                    _o24->cone = 1.2;
                                    _o24->passErr = .45;
                                    _o24->shotErr = .7;
                                    _o24->lane = 8.5;
                                    _o24->powMix = 0.;
                                    _o24->auto_ = .7;
                                    _o24->gap = 1.5;
                                    _o24->press = 2.;
                                    _o24->corner = Bool(true);
                                    _o24;
                                  }),
                                  ({
                                    auto _o25 = mk<ASTT>();
                                    _o25->n = s321_;
                                    _o25->cone = 1.;
                                    _o25->passErr = .8;
                                    _o25->shotErr = .95;
                                    _o25->lane = 6.;
                                    _o25->powMix = .45;
                                    _o25->auto_ = 1.1;
                                    _o25->gap = 2.5;
                                    _o25->press = 1.;
                                    _o25->corner = Bool(false);
                                    _o25;
                                  }),
                                  ({
                                    auto _o26 = mk<ASTT>();
                                    _o26->n = s322_;
                                    _o26->cone = .3;
                                    _o26->passErr = 1.;
                                    _o26->shotErr = 1.1;
                                    _o26->lane = 0.;
                                    _o26->powMix = 1.;
                                    _o26->auto_ = 0.;
                                    _o26->gap = 0.;
                                    _o26->press = 0.;
                                    _o26->corner = Bool(false);
                                    _o26;
                                  })});
    _o1->dash = ({
      auto _o27 = mk<Dash>();
      _o27->t = .5;
      _o27->v = 1.17;
      _o27->acc = 1.5;
      _o27->cd = 1.35;
      _o27->stam = .035;
      _o27->min = .3;
      _o27->loose = 1.35;
      _o27;
    });
    _o1->tackle = ({
      auto _o28 = mk<Tackle>();
      _o28->t = .16;
      _o28->reach = 1.45;
      _o28->miss = .42;
      _o28->cd = .7;
      _o28->far = 3.4;
      _o28->foul = .3;
      _o28;
    });
    _o1->jockey = ({
      auto _o29 = mk<Jockey>();
      _o29->gap = 2.3;
      _o29->v = .74;
      _o29->near = 10.;
      _o29->cut = 1.35;
      _o29;
    });
    _o1->shots = Dict<Ref<Shots>>::make()
                     .put(s_power, ({
                            auto _o30 = mk<Shots>();
                            _o30->v = 1.13;
                            _o30->err = 1.3;
                            _o30->wind = .1;
                            _o30;
                          }))
                     .put(s_curve, ({
                            auto _o31 = mk<Shots>();
                            _o31->v = .9;
                            _o31->side = 92.;
                            _o31->err = .95;
                            _o31;
                          }))
                     .put(s_chip, ({
                            auto _o32 = mk<Shots>();
                            _o32->v = .62;
                            _o32->err = 1.;
                            _o32;
                          }))
                     .put(s_low, ({
                            auto _o33 = mk<Shots>();
                            _o33->v = 1.03;
                            _o33->err = .92;
                            _o33;
                          }));
    _o1->pen = Dict<Ref<Pen2>>::make()
                   .put(s_power, ({
                          auto _o34 = mk<Pen2>();
                          _o34->v = 1.12;
                          _o34->err = 1.35;
                          _o34;
                        }))
                   .put(s_low, ({
                          auto _o35 = mk<Pen2>();
                          _o35->v = .97;
                          _o35->err = .8;
                          _o35;
                        }))
                   .put(s_chip, ({
                          auto _o36 = mk<Pen2>();
                          _o36->v = 1.;
                          _o36->err = .8;
                          _o36;
                        }));
    _o1->sprint = ({
      auto _o37 = mk<Sprint>();
      _o37->jog = 5.3;
      _o37->up = .45;
      _o37->down = .6;
      _o37;
    });
    _o1->through = ({
      auto _o38 = mk<Through>();
      _o38->lead = Arr<Num>({3., 5., 8., 11., 14., 18.});
      _o38->wide = Arr<Num>({-7., -3.5, 0., 3.5, 7.});
      _o38->margin = 1.6;
      _o38->lane = 2.4;
      _o38->dir = 1.7;
      _o38->slow = 7.;
      _o38->fast = 11.;
      _o38->arr = 12.;
      _o38;
    });
    _o1->foot = ({
      auto _o39 = mk<Foot>();
      _o39->turn = .6;
      _o39->near = 1.7;
      _o39->err = 1.22;
      _o39->v = .95;
      _o39->pass = 1.15;
      _o39;
    });
    _o1->passHard = 1.22;
    _o1->hand = .28;
    _o1;
  });
}
}  // namespace g
