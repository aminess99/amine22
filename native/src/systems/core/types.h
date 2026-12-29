/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "strings.h"
namespace g {
struct Match;
struct Ev;
struct CFGT;
struct ANT;
struct ABNT;
struct TRAITST;
struct REFEREET;
struct TUNET;
struct POSST;
struct TAC0T;
struct COMBOT;
struct MatchCfg;
struct Diff;
struct Adv;
struct Ent;
struct Po;
struct SetPiece;
struct Pens;
struct Pend;
struct ShotBy;
struct Goal;
struct Pen;
struct Info;
struct E_sub;
struct TK;
struct Nation;
struct Ovr;
struct Ball;
struct Duel;
struct Keeper;
struct Player;
struct Root;
struct Rules;
struct Team;
struct StepBall;
struct TraitsOf;
struct FaceOf;
struct FixHead;
struct Sim;
struct Cam;
struct Cine;
struct Stick;
struct Pad;
struct Charge;
struct Dash;
struct Tackle;
struct Jockey;
struct Sprint;
struct Through;
struct Foot;
struct ASTT;
struct OrdersFor;
struct SKILLST;
struct DIVET;
struct Mine;
struct Inp;
struct Buf;
struct Rolls;
struct Situation;
struct Plan;
struct AimPass;
struct PassTo;
struct AimThrough;
struct ShotPlan;
struct Guess;
struct Late;
struct Stat;
struct Tk;
struct Wind;
struct NextSkill;
struct Eye;
struct Cush;
struct Roll;
struct Dive;
struct Rel;
struct Vol;
struct Touch;
struct Grab;
struct SafeG;
struct Hit;
struct Won;
struct TeamMind;
struct Go;
struct Field;
struct Pass;
struct Shot;
struct Cross;
struct Clear;
struct Net;
struct Decide;
struct Weights;
struct Contain;
struct Front;
struct Foul;
struct Shoulder;
struct Battle;
struct Pull;
struct Stumble;
struct Brave;
struct Air;
struct Rise;
struct Dive2;
struct Reach;
struct Save;
struct Out;
struct Back;
struct Feet;
struct Again;
struct Sweep;
struct Reflex;
struct Cross2;
struct Grip;
struct Parry;
struct Speed;
struct Accel;
struct Fatigue;
struct Air2;
struct Brake;
struct Turn;
struct Reaction;
struct Control;
struct Dribble;
struct Contact;
struct Touch2;
struct Stop;
struct RunUp;
struct Adv2;
struct Lost;
struct Red;
struct Quick;
struct Injury;
struct Chase;
struct Press;
struct Line;
struct Adapt;
struct Support;
struct Mark;
struct Runs;
struct Rest;
struct Orders;
struct Situation2;
struct Look;
struct Presets;
struct Sliders;
struct Portrait;
struct Blend;
struct Shots;
struct Pen2;
struct Queue;
struct Turn2;
struct Style;
struct Bal;
struct First;
struct Contact2;
struct Trust;
struct Rush;
struct Slide;
struct Bike;
struct Dive3;
struct Styles;
struct Wide;
struct Zoom;
struct Stadium;
struct Broadcast;
struct Vertical;
struct Style2;
struct Rec;
struct Match : Obj {
  Ref<MatchCfg> cfg;
  Fun<void(Str, Ref<Ev>)> on;
  Num human = NaN_, half = NaN_, t = NaN_, added = NaN_, lost = NaN_, has = NaN_, hasT = NaN_, pathAge = NaN_, tick = NaN_, st = NaN_, first = NaN_,
      excite = NaN_, flip = NaN_, online = NaN_, turn = NaN_, revT = NaN_;
  Bool two, cut;
  Ref<Diff> D;
  Arr<Ref<Mine>> U;
  Arr<Ref<Nation>> teams;
  Arr<Num> score, dir, used;
  Arr<Ref<Late>> late;
  Ref<Adv> adv;
  Arr<Ref<Stat>> stats;
  Arr<Ref<Goal>> goals;
  Arr<Ref<Ent>> pl, path, last;
  Ref<Ent> ref, ball, gdP, plP, lastShooter;
  Ref<Po> po;
  Arr<Ref<TeamMind>> tm;
  Arr<Arr<Ref<Ent>>> chase, alive, bench;
  Str state;
  Ref<SetPiece> sp;
  Ref<Pens> pens;
  Arr<Ref<Field>> fields;
  Ref<Pend> pend;
  Ref<ShotBy> shotBy;
  Dict<Arr<Num>> count;
  Arr<Arr<Ref<Queue>>> queue;
  Ref<Goal> gl;
  Ref<Pen> pen;
  Arr<Ref<TAC0T>> tac, tac0;
  Arr<Ref<E_sub>> subLog;
  Arr<Ref<Plan>> plans;
  static Ref<Match> make(Ref<MatchCfg> c) {
    auto o = mk<Match>();
    o->ctor(c);
    return o;
  }
  void ctor(Ref<MatchCfg> c);
  Ref<Ent> makePlayer(Num t, Num i, Num who, Str ln);
  Bool hum(Num t);
  Ref<Mine> get_mine();
  Ref<Inp> get_inp();
  Ref<Buf> get_buf();
  void set_buf(Ref<Buf> v);
  Ref<Ent> get_ctl();
  void set_ctl(Ref<Ent> v);
  Num get_ctlT();
  void set_ctlT(Num v);
  Num get_help();
  void set_help(Num v);
  void take(Num t, Ref<Ent> p);
  void begin();
  void startSolo();
  void soloBall();
  void soloEnd(Bool goal);
  Arr<Arr<Num>> formOf(Num t);
  Arr<Ref<Ent>> act(Num t);
  Ref<Ent> gkOf(Num t);
  Arr<Ref<Ent>> field(Num t);
  Num get_len();
  Num get_extra();
  Num get_cap();
  Num get_min();
  Num mult(Ref<Ent> p);
  Num top(Ref<Ent> p);
  void place(Ref<Ent> p, Num x, Num z, Num rot);
  void setState(Str s);
  void resetBall(Num x, Num z);
  void step(Num h);
  void endHalf();
  void secondHalf();
  void idle(Num h, Ref<Ent> but);
  void play(Num h);
  void refMove(Num h);
  Num get_winner();
  void own(Ref<Ent> p, Str how);
  void free();
  void turnover(Ref<Ent> p, Str how);
  void possession(Num h);
  void holder();
  void anim(Ref<Ent> p, Num a, Num side);
  void stance(Num h);
  void react(Ref<Ent> p, Num mv);
  void drop(Ref<Ent> p, Ref<Ent> by);
  void downed(Ref<Ent> p, Num s);
  Str rootName(Ref<Ent> p);
  Num rootWarp(Str name, Num dist, Num t, Num from);
  Bool rootCarry(Ref<Ent> p, Num h);
  Arr<Num> rootAim(Ref<Ent> p, Num tx, Num tz);
  void bodies(Num h);
  void battle(Ref<Ent> p, Ref<Ent> q, Num nx, Num nz, Num d, Num h);
  void grab(Ref<Ent> c, Ref<Ent> a, Num h);
  void avoid(Ref<Ent> p, Ref<Ent> q, Num dx, Num dz, Num h);
  void setv(Ref<Ent> p, Num x, Num z, Num s);
  void go(Ref<Ent> p, Num x, Num z, Num s, Num tol);
  void move(Ref<Ent> p, Num h);
  Tup<Ref<Ent>, Num> near(Num x, Num z, Arr<Ref<Ent>> list, Ref<Ent> skip);
  Num pressure(Ref<Ent> p);
  Bool wantsHead(Ref<Ent> p);
  void leap(Num h);
  void jostle(Ref<Ent> q);
  void fling(Ref<Ent> b);
  Bool wantsVolley(Ref<Ent> p, Ref<Ent>);
  void contact();
  void overhead(Ref<Ent> p);
  Bool volley(Ref<Ent> p, Num v);
  Bool handball(Ref<Ent> p, Num v);
  Bool body(Ref<Ent> p);
  void deflect(Ref<Ent> p);
  void kick(Ref<Ent> p, Num vx, Num vy, Num vz, Str kind, Ref<Ent> target, Num top, Num side);
  Bool backPass(Ref<Ent> p);
  void gain(Ref<Ent> p, Str by, Str part);
  Num nextWay(Ref<Ent> p, Bool hu, Num near);
  Bool rolls(Ref<Ent> p, Num sk, Ref<Rolls> T);
  void dribble(Ref<Ent> p, Num h);
  void carry(Num h);
  void cmd(Str a, Num pow, Num t, Str mod);
  void exec(Ref<Ent> p, Str a, Num pow, Str mod);
  Bool dash(Ref<Ent> p);
  void userMove(Ref<Ent> p, Num h);
  void drive(Ref<Ent> p, Num h);
  void strike(Ref<Ent> p, Num mv, Num ang, Fun<Num()> fn, Num dir, Num far);
  void windUp(Ref<Ent> p, Num h);
  Num finish(Ref<Ent> p, Num dir, Num mv);
  Num footFor(Ref<Ent> p, Num dir);
  Num offLine(Num t);
  void kickoff(Num team);
  void beginSet(Str type, Num team, Ref<Ent> taker);
  void dead(Str type, Num team, Num x, Num z, Ref<Info> info);
  void feelings(Str type, Num team, Ref<Info> info);
  void rest(Arr<Tup<Ref<Ent>, Num, Num>> L, Num t0);
  void signal(Num mv, Num aim);
  Bool hurry(Num h);
  void showCard();
  void arrange();
  void foul(Ref<Ent> p, Ref<Ent> v);
  Bool advantage(Ref<Ent> p, Ref<Ent> v, Str card);
  void advEnd();
  void advStep(Num h);
  Num frame();
  void hitPost();
  Num lines();
  void netOut();
  Num net();
  void goal(Num side);
  void party(Num h);
  void afterGoal();
  void doSet(Num h);
  void runUp(Num mv, Fun<Num()> fn, Num dir);
  void startShootout();
  void nextPen();
  void startPen(Num team, Bool so);
  void penCmd(Str a, Num pow, Num t, Str mod);
  void doPen(Num h);
  void penKick();
  void penFly(Num h);
  void penOpen();
  void penNext();
  Bool injuries();
  void knock(Ref<Ent> p, Num base);
  void strain(Ref<Ent> p, Num h);
  void injure(Ref<Ent> p, Num lvl, Str why);
  void dropBall(Ref<Ent> p);
  Num replace(Num t, Ref<Ent> p);
  void think(Num h);
  void brain(Num t);
  Bool inBox(Ref<Ent> o, Num t);
  Arr<Num> anchor(Ref<Ent> p, Bool attacking);
  void put(Ref<Ent> p, Num x, Num z, Num v, Str role);
  SetK<Ref<Ent>> assign(Arr<Arr<Num>> spots, Arr<Ref<Ent>> pool, Fun<Num(Ref<Ent>, Arr<Num>)> cost, Num max, Fun<void(Ref<Ent>, Arr<Num>)> give);
  Num behind(Num t, Num lx, Ref<Ent> but);
  Arr<Num> space(Ref<Ent> p, Arr<Arr<Num>> pts, Ref<Ent> c, Arr<Ref<Ent>> foes, Arr<Ref<Ent>> plan, Num s, Num line, Str near);
  Dict<Num> roles(Num t);
  void initTactics();
  Ref<Situation> situation(Num t);
  Ref<Plan> plan(Num t);
  void setForm(Num t, Str name);
  void setTac(Num t, Ref<TAC0T> o);
  Str order(Ref<Ent> p);
  Bool setOrder(Num t, Num slot, Str k);
  Num subsLeft(Num t);
  Bool sub(Num t, Num slot, Num k);
  void unsub(Num t, Num slot);
  void makeSubs();
  void coachOrders(Num t, Num d);
  void review();
  void aiBall(Ref<Ent> p, Num h);
  void giveGo(Ref<Ent> p, Ref<Ent> m, Num chance);
  Bool decide(Ref<Ent> p, Num T, Num s, Arr<Ref<Ent>> foes, Num dg, Ref<Ent> no, Num nd, Ref<Diff> D);
  void aiOff(Ref<Ent> p, Num h);
  Arr<Ref<Ent>> predict();
  Num eta(Ref<Ent> p, Num x, Num z);
  Ref<Ent> meet(Ref<Ent> p);
  Num chance(Ref<Ent> p, Ref<Ent> foe);
  void seek();
  Bool blind(Ref<Ent> p);
  void attack(Num t, Num s, Ref<Ent> c, Arr<Ref<Ent>> all, Arr<Ref<Ent>> foes);
  Num lane(Num ax, Num az, Num bx, Num bz, Arr<Ref<Ent>> foes, Num t);
  Num worth(Num lx, Num z);
  Num passChance(Ref<Ent> p, Ref<Ent> m, Num x, Num z, Bool high, Arr<Ref<Ent>> foes, Num press);
  Ref<Ent> pickTarget(Ref<Ent> p, Num ax, Num az, Num ideal, Bool through, Num cone);
  void pass(Ref<Ent> p, Num ax, Num az, Num pow, Str type, Str mod);
  Ref<AimPass> aimPass(Ref<Ent> p, Num ax, Num az, Num pow, Str type, Str mod);
  Str passStyle(Ref<Ent> p, Num dir, Num far, Num ft);
  Num bendSide(Ref<Ent> p, Num dx, Num dz, Num d);
  void passTo(Ref<Ent> p, Ref<Ent> m, Str type, Num ax, Num az, Num ideal, Bool free, Str mod, Ref<PassTo> spot);
  Ref<PassTo> throughSpot(Ref<Ent> p, Ref<Ent> m, Num ax, Num az, Num ideal, Bool high);
  Ref<AimThrough> aimThrough(Ref<Ent> p, Num ax, Num az, Num pow, Num ideal, Str mod);
  void shield(Ref<Ent> p, Ref<Ent> o, Num d);
  Arr<Num> skillBall(Ref<Ent> p, Num k, Num w);
  Num pickSkill(Ref<Ent> p, Num rel, Num d, Bool flick);
  void skill(Ref<Ent> p, Num x, Num z, Str mod);
  void shoot(Ref<Ent> p, Num pow, Num az, Str kind, Str mod, Num aim);
  Num offBal(Ref<Ent> p, Str kind);
  Num xg(Ref<Ent> p);
  Ref<ShotPlan> shotPlan(Ref<Ent> p);
  void header(Ref<Ent> p);
  void defend(Num t, Num s, Ref<Ent> c, Arr<Ref<Ent>> all, Arr<Ref<Ent>> foes);
  void pressing(Num t, Num s, Ref<Ent> c, Arr<Ref<Ent>> all, Arr<Ref<Ent>> foes, Fun<void(Ref<Ent>, Num, Num, Num, Str)> put, SetK<Ref<Ent>> left,
                Num L);
  Num edge(Ref<Ent> o, Ref<Ent> p);
  Num duel(Ref<Ent> o, Ref<Ent> p, Str kind);
  void clear(Ref<Ent> p, Num x, Num z, Bool head);
  void brave(Ref<Ent> p, Num z);
  void lunge(Ref<Ent> p, Num dir);
  void slideIn(Ref<Ent> o, Num fx, Num fz, Num w);
  void slideBlock(Ref<Ent> p);
  void contain(Ref<Ent> p, Ref<Ent> o, Ref<Inp> I_, Num top);
  Bool tackle(Ref<Ent> p);
  void tackleHit(Ref<Ent> p, Num h);
  void steal(Ref<Ent> o, Ref<Ent> p, Num keep);
  void slide(Ref<Ent> p);
  void slideHit(Ref<Ent> p);
  void keepThrow(Ref<Ent> p);
  void release(Ref<Ent> p, Num mv, Num dir, Fun<Num()> fn);
  void sight(Ref<Ent> gk, Ref<Ent> by);
  Ref<Guess> guess(Ref<Ent> p, Ref<Ent> q, Num t);
  void keeper(Ref<Ent> p, Num h);
  Num diveKind(Ref<Ent> p, Num dz, Num y);
  Num diveAt(Ref<Ent> p, Num dz, Num y);
  Num gap(Ref<Ent> p, Num dz, Num y);
  void dive(Ref<Ent> p, Num dz, Num y, Num t);
  void smother(Ref<Ent> p, Ref<Ent> o, Num q, Num gap);
  Bool punch(Ref<Ent> p);
  void spill(Ref<Ent> p, Num v);
  Bool slip(Ref<Ent> p, Num v);
  Bool keeperZone(Ref<Ent> p, Ref<Ent> q);
  void hold(Ref<Ent> p, Num how);
  Bool save(Ref<Ent> p, Num dx, Num dz, Num d, Num v);
  void switchCtl(Bool manual, Num t);
  Ref<Ent> nextCtl(Num t, Bool manual);
  void autoSwitch(Num t);
  template <class F>
  void each(F f) {
    f("human", human);
    f("half", half);
    f("t", t);
    f("added", added);
    f("lost", lost);
    f("has", has);
    f("hasT", hasT);
    f("pathAge", pathAge);
    f("tick", tick);
    f("st", st);
    f("first", first);
    f("excite", excite);
    f("flip", flip);
    f("online", online);
    f("turn", turn);
    f("revT", revT);
    f("two", two);
    f("cut", cut);
    f("state", state);
  }
};
struct Ev : Obj {
  Bool e_soloEnd, down, quick, win, fail;
  Num e_added = NaN_, e_whistle = NaN_, e_half = NaN_, e_bounce = NaN_, e_bump = NaN_, pow = NaN_, team = NaN_, z = NaN_, y = NaN_, sd = NaN_,
      vel = NaN_, lvl = NaN_, slot = NaN_, back = NaN_, n = NaN_;
  Ref<Ent> p, q, e_bike, e_dive_head, e_half_volley, e_touch, e_first, e_dash, e_quick, v, e_advBack, e_save, e_healed, e_clear, e_tackle, e_release,
      e_again, e_reflex, e_rush, e_punch, e_spill, e_catch, e_feet;
  Str e_restart, kind, type, out, why, k;
  Ref<SetPiece> e_set;
  Ref<Info> info;
  Ref<Goal> e_goal, e_goalDone;
  Ref<Pen> e_pen;
  Ref<E_sub> e_sub;
};
struct CFGT : Obj {
  Ref<Ball> ball;
  Arr<Ref<Diff>> difficulty;
  Ref<Duel> duel;
  Ref<Keeper> keeper;
  Ref<Player> player;
  Ref<Root> root;
  Ref<Rules> rules;
  Ref<Team> team;
};
struct ANT : Obj {
  Num run = NaN_, kick = NaN_, slide = NaN_, dive = NaN_, head = NaN_, party = NaN_, throwin = NaN_, hold = NaN_, poke = NaN_, fall = NaN_,
      spin = NaN_, sad = NaN_, cut = NaN_, hop = NaN_, bump = NaN_, knee = NaN_, punch = NaN_, card = NaN_, sig = NaN_;
};
struct ABNT : Obj {
  Str pace, sho, pas, dri, def, gk, sta;
};
struct TRAITST : Obj {
  Str acc, str, bal, agg, pos, rea, com, wf, awr, vis;
};
struct REFEREET : Obj {
  Num tile = NaN_, head = NaN_, eye = NaN_, style = NaN_, tone = NaN_, h = NaN_, build = NaN_;
  Str skin, hair, boot;
  Arr<Num> beard, id;
};
struct TUNET : Obj {
  Ref<Sim> sim;
  Ref<Cam> cam;
  Ref<Cine> cine;
  Ref<Stick> stick;
  Ref<Pad> pad;
  Ref<Charge> charge;
  Arr<Ref<ASTT>> assist;
  Ref<Dash> dash;
  Ref<Tackle> tackle;
  Ref<Jockey> jockey;
  Dict<Ref<Shots>> shots;
  Dict<Ref<Pen2>> pen;
  Ref<Sprint> sprint;
  Ref<Through> through;
  Ref<Foot> foot;
  Num passHard = NaN_, hand = NaN_;
};
struct POSST : Obj {
  Str CONTROL, LOOSE, AIR, PASS, SHOT, RECEIVE, TACKLE, INTERCEPT;
};
struct TAC0T : Obj {
  Str style;
  Num press = NaN_, line = NaN_, mark = NaN_;
  NDict<Str> who;
  void copy(const TAC0T& o) {
    style = o.style;
    press = o.press;
    line = o.line;
    mark = o.mark;
    who = o.who;
  }
  void merge(const TAC0T& o) {
    if (!isU(o.style)) style = o.style;
    if (!isU(o.press)) press = o.press;
    if (!isU(o.line)) line = o.line;
    if (!isU(o.mark)) mark = o.mark;
    if (!isU(o.who)) who = o.who;
  }
};
struct COMBOT : Obj {
  Num at = NaN_, max = NaN_, fail = NaN_, win = NaN_, stam = NaN_;
};
struct MatchCfg : Obj {
  Num human = NaN_, diff = NaN_, half = NaN_, assist = NaN_;
  Arr<Str> forms;
  Bool cup, shoot, two, lazy, solo, wet, hand, adv, injuries, coach;
  Fun<void(Str, Ref<Ev>)> on;
  Str asw;
  Arr<Ref<Nation>> teams;
  Arr<Ref<TAC0T>> tac;
  void copy(const MatchCfg& o) {
    human = o.human;
    diff = o.diff;
    half = o.half;
    forms = o.forms;
    cup = o.cup;
    shoot = o.shoot;
    assist = o.assist;
    on = o.on;
    two = o.two;
    asw = o.asw;
    teams = o.teams;
    lazy = o.lazy;
    solo = o.solo;
    wet = o.wet;
    hand = o.hand;
    adv = o.adv;
    injuries = o.injuries;
    tac = o.tac;
    coach = o.coach;
  }
  void merge(const MatchCfg& o) {
    if (!isU(o.human)) human = o.human;
    if (!isU(o.diff)) diff = o.diff;
    if (!isU(o.half)) half = o.half;
    if (!isU(o.forms)) forms = o.forms;
    if (!isU(o.cup)) cup = o.cup;
    if (!isU(o.shoot)) shoot = o.shoot;
    if (!isU(o.assist)) assist = o.assist;
    if (!isU(o.on)) on = o.on;
    if (!isU(o.two)) two = o.two;
    if (!isU(o.asw)) asw = o.asw;
    if (!isU(o.teams)) teams = o.teams;
    if (!isU(o.lazy)) lazy = o.lazy;
    if (!isU(o.solo)) solo = o.solo;
    if (!isU(o.wet)) wet = o.wet;
    if (!isU(o.hand)) hand = o.hand;
    if (!isU(o.adv)) adv = o.adv;
    if (!isU(o.injuries)) injuries = o.injuries;
    if (!isU(o.tac)) tac = o.tac;
    if (!isU(o.coach)) coach = o.coach;
  }
};
struct Diff : Obj {
  Str n;
  Num spd = NaN_, react = NaN_, read = NaN_, tack = NaN_, think = NaN_, err = NaN_, press = NaN_, loose = NaN_;
};
struct Adv : Obj {
  Num team = NaN_, t = NaN_, x = NaN_, z = NaN_, x0 = NaN_;
  Str card;
  Ref<Ent> p, v;
};
struct Ent : Obj {
  Bool off, wall, sent, look, feet, wound, hands, weak, inNet, shotOn, wset, gone, rest, slid, ref;
  Num x = NaN_, z = NaN_, i = NaN_, run = NaN_, id = NaN_, vx = NaN_, vz = NaN_, rea = NaN_, team = NaN_, tx = NaN_, tz = NaN_, wl = NaN_, rot = NaN_,
      an = NaN_, sp = NaN_, at = NaN_, t = NaN_, y = NaN_, mv = NaN_, side = NaN_, jolt = NaN_, jump = NaN_, str = NaN_, bal = NaN_, lean = NaN_,
      leanT = NaN_, call = NaN_, mark = NaN_, fit = NaN_, stam = NaN_, gd = NaN_, gk = NaN_, vy = NaN_, lastTeam = NaN_, dri = NaN_, pas = NaN_,
      yel = NaN_, pace = NaN_, sho = NaN_, hurt = NaN_, ws = NaN_, wx = NaN_, wz = NaN_, mass = NaN_, agg = NaN_, pull = NaN_, shield = NaN_,
      stun = NaN_, pullN = NaN_, pullF = NaN_, hand = NaN_, spr = NaN_, slow = NaN_, foot = NaN_, cd = NaN_, dash = NaN_, face = NaN_, qx = NaN_,
      qz = NaN_, skillCd = NaN_, boost = NaN_, dashCd = NaN_, tkCd = NaN_, cutCd = NaN_, acc = NaN_, tu = NaN_, ph = NaN_, faceT = NaN_, sta = NaN_,
      bk = NaN_, dh = NaN_, pos = NaN_, tried = NaN_, tall = NaN_, awr = NaN_, blk = NaN_, nut = NaN_, holdT = NaN_, tf = NaN_, com = NaN_, wf = NaN_,
      think = NaN_, keep = NaN_, hold = NaN_, safe = NaN_, dd = NaN_, tapT = NaN_, taps = NaN_, ts = NaN_, sway = NaN_, swA = NaN_, wy = NaN_,
      knuck = NaN_, knuck2 = NaN_, kick = NaN_, t0 = NaN_, bt = NaN_, isShot = NaN_, duel = NaN_, who = NaN_, num = NaN_, def = NaN_, vis = NaN_,
      win = NaN_, tv = NaN_, setT = NaN_, hurtT = NaN_, util = NaN_, sx = NaN_, sz = NaN_, wait = NaN_, slack = NaN_, roleT = NaN_, cov = NaN_,
      cross = NaN_, combo = NaN_, sa = NaN_, hopT = NaN_, react = NaN_, reactKick = NaN_, reflex = NaN_, rushT = NaN_, fell = NaN_, aim = NaN_;
  Str ln, role, runK, kind, sty, name, act, last_pass, last_skill, mod, how;
  Arr<Num> base, runTo;
  Ref<Tk> tk;
  Ref<Wind> wind;
  Ref<NextSkill> nextSkill;
  Ref<Eye> eye;
  Ref<Ent> passBy, last, target, assist, owner, touchBy, mp, gave;
  SetK<Num> flags;
  Ref<Cush> cush;
  Ref<Roll> roll;
  Ref<Dive> dive;
  Ref<Rel> rel;
  Ref<Vol> vol;
  Ref<Touch> touch;
  Ref<Rolls> tch;
  Ref<Grab> grab;
  Ref<SafeG> safeG;
  Ref<TraitsOf> man;
  Ref<FaceOf> look3;
  Ref<Hit> hit;
  void copy(const Ent& o) {
    off = o.off;
    x = o.x;
    z = o.z;
    i = o.i;
    run = o.run;
    id = o.id;
    vx = o.vx;
    vz = o.vz;
    rea = o.rea;
    ln = o.ln;
    base = o.base;
    team = o.team;
    role = o.role;
    tx = o.tx;
    tz = o.tz;
    wall = o.wall;
    wl = o.wl;
    rot = o.rot;
    an = o.an;
    sp = o.sp;
    at = o.at;
    tk = o.tk;
    wind = o.wind;
    nextSkill = o.nextSkill;
    t = o.t;
    y = o.y;
    mv = o.mv;
    side = o.side;
    jolt = o.jolt;
    jump = o.jump;
    str = o.str;
    bal = o.bal;
    lean = o.lean;
    leanT = o.leanT;
    runTo = o.runTo;
    runK = o.runK;
    call = o.call;
    mark = o.mark;
    fit = o.fit;
    stam = o.stam;
    sent = o.sent;
    gd = o.gd;
    gk = o.gk;
    eye = o.eye;
    kind = o.kind;
    passBy = o.passBy;
    flags = o.flags;
    vy = o.vy;
    last = o.last;
    lastTeam = o.lastTeam;
    target = o.target;
    dri = o.dri;
    pas = o.pas;
    yel = o.yel;
    pace = o.pace;
    sho = o.sho;
    hurt = o.hurt;
    ws = o.ws;
    wx = o.wx;
    wz = o.wz;
    mass = o.mass;
    agg = o.agg;
    pull = o.pull;
    shield = o.shield;
    stun = o.stun;
    pullN = o.pullN;
    pullF = o.pullF;
    cush = o.cush;
    roll = o.roll;
    hand = o.hand;
    look = o.look;
    spr = o.spr;
    slow = o.slow;
    foot = o.foot;
    cd = o.cd;
    dive = o.dive;
    rel = o.rel;
    dash = o.dash;
    face = o.face;
    qx = o.qx;
    qz = o.qz;
    skillCd = o.skillCd;
    boost = o.boost;
    dashCd = o.dashCd;
    tkCd = o.tkCd;
    feet = o.feet;
    cutCd = o.cutCd;
    acc = o.acc;
    tu = o.tu;
    ph = o.ph;
    faceT = o.faceT;
    sta = o.sta;
    vol = o.vol;
    bk = o.bk;
    dh = o.dh;
    pos = o.pos;
    tried = o.tried;
    tall = o.tall;
    awr = o.awr;
    blk = o.blk;
    assist = o.assist;
    wound = o.wound;
    nut = o.nut;
    hands = o.hands;
    holdT = o.holdT;
    sty = o.sty;
    weak = o.weak;
    tf = o.tf;
    com = o.com;
    wf = o.wf;
    touch = o.touch;
    tch = o.tch;
    think = o.think;
    keep = o.keep;
    hold = o.hold;
    safe = o.safe;
    dd = o.dd;
    tapT = o.tapT;
    taps = o.taps;
    grab = o.grab;
    ts = o.ts;
    sway = o.sway;
    swA = o.swA;
    wy = o.wy;
    knuck = o.knuck;
    knuck2 = o.knuck2;
    owner = o.owner;
    kick = o.kick;
    inNet = o.inNet;
    t0 = o.t0;
    bt = o.bt;
    isShot = o.isShot;
    safeG = o.safeG;
    shotOn = o.shotOn;
    touchBy = o.touchBy;
    duel = o.duel;
    who = o.who;
    man = o.man;
    look3 = o.look3;
    name = o.name;
    num = o.num;
    def = o.def;
    vis = o.vis;
    win = o.win;
    tv = o.tv;
    setT = o.setT;
    wset = o.wset;
    hurtT = o.hurtT;
    gone = o.gone;
    mp = o.mp;
    gave = o.gave;
    act = o.act;
    util = o.util;
    sx = o.sx;
    sz = o.sz;
    wait = o.wait;
    slack = o.slack;
    rest = o.rest;
    roleT = o.roleT;
    cov = o.cov;
    cross = o.cross;
    last_pass = o.last_pass;
    combo = o.combo;
    last_skill = o.last_skill;
    hit = o.hit;
    mod = o.mod;
    slid = o.slid;
    sa = o.sa;
    hopT = o.hopT;
    react = o.react;
    reactKick = o.reactKick;
    reflex = o.reflex;
    rushT = o.rushT;
    fell = o.fell;
    how = o.how;
    ref = o.ref;
    aim = o.aim;
  }
  void merge(const Ent& o) {
    if (!isU(o.off)) off = o.off;
    if (!isU(o.x)) x = o.x;
    if (!isU(o.z)) z = o.z;
    if (!isU(o.i)) i = o.i;
    if (!isU(o.run)) run = o.run;
    if (!isU(o.id)) id = o.id;
    if (!isU(o.vx)) vx = o.vx;
    if (!isU(o.vz)) vz = o.vz;
    if (!isU(o.rea)) rea = o.rea;
    if (!isU(o.ln)) ln = o.ln;
    if (!isU(o.base)) base = o.base;
    if (!isU(o.team)) team = o.team;
    if (!isU(o.role)) role = o.role;
    if (!isU(o.tx)) tx = o.tx;
    if (!isU(o.tz)) tz = o.tz;
    if (!isU(o.wall)) wall = o.wall;
    if (!isU(o.wl)) wl = o.wl;
    if (!isU(o.rot)) rot = o.rot;
    if (!isU(o.an)) an = o.an;
    if (!isU(o.sp)) sp = o.sp;
    if (!isU(o.at)) at = o.at;
    if (!isU(o.tk)) tk = o.tk;
    if (!isU(o.wind)) wind = o.wind;
    if (!isU(o.nextSkill)) nextSkill = o.nextSkill;
    if (!isU(o.t)) t = o.t;
    if (!isU(o.y)) y = o.y;
    if (!isU(o.mv)) mv = o.mv;
    if (!isU(o.side)) side = o.side;
    if (!isU(o.jolt)) jolt = o.jolt;
    if (!isU(o.jump)) jump = o.jump;
    if (!isU(o.str)) str = o.str;
    if (!isU(o.bal)) bal = o.bal;
    if (!isU(o.lean)) lean = o.lean;
    if (!isU(o.leanT)) leanT = o.leanT;
    if (!isU(o.runTo)) runTo = o.runTo;
    if (!isU(o.runK)) runK = o.runK;
    if (!isU(o.call)) call = o.call;
    if (!isU(o.mark)) mark = o.mark;
    if (!isU(o.fit)) fit = o.fit;
    if (!isU(o.stam)) stam = o.stam;
    if (!isU(o.sent)) sent = o.sent;
    if (!isU(o.gd)) gd = o.gd;
    if (!isU(o.gk)) gk = o.gk;
    if (!isU(o.eye)) eye = o.eye;
    if (!isU(o.kind)) kind = o.kind;
    if (!isU(o.passBy)) passBy = o.passBy;
    if (!isU(o.flags)) flags = o.flags;
    if (!isU(o.vy)) vy = o.vy;
    if (!isU(o.last)) last = o.last;
    if (!isU(o.lastTeam)) lastTeam = o.lastTeam;
    if (!isU(o.target)) target = o.target;
    if (!isU(o.dri)) dri = o.dri;
    if (!isU(o.pas)) pas = o.pas;
    if (!isU(o.yel)) yel = o.yel;
    if (!isU(o.pace)) pace = o.pace;
    if (!isU(o.sho)) sho = o.sho;
    if (!isU(o.hurt)) hurt = o.hurt;
    if (!isU(o.ws)) ws = o.ws;
    if (!isU(o.wx)) wx = o.wx;
    if (!isU(o.wz)) wz = o.wz;
    if (!isU(o.mass)) mass = o.mass;
    if (!isU(o.agg)) agg = o.agg;
    if (!isU(o.pull)) pull = o.pull;
    if (!isU(o.shield)) shield = o.shield;
    if (!isU(o.stun)) stun = o.stun;
    if (!isU(o.pullN)) pullN = o.pullN;
    if (!isU(o.pullF)) pullF = o.pullF;
    if (!isU(o.cush)) cush = o.cush;
    if (!isU(o.roll)) roll = o.roll;
    if (!isU(o.hand)) hand = o.hand;
    if (!isU(o.look)) look = o.look;
    if (!isU(o.spr)) spr = o.spr;
    if (!isU(o.slow)) slow = o.slow;
    if (!isU(o.foot)) foot = o.foot;
    if (!isU(o.cd)) cd = o.cd;
    if (!isU(o.dive)) dive = o.dive;
    if (!isU(o.rel)) rel = o.rel;
    if (!isU(o.dash)) dash = o.dash;
    if (!isU(o.face)) face = o.face;
    if (!isU(o.qx)) qx = o.qx;
    if (!isU(o.qz)) qz = o.qz;
    if (!isU(o.skillCd)) skillCd = o.skillCd;
    if (!isU(o.boost)) boost = o.boost;
    if (!isU(o.dashCd)) dashCd = o.dashCd;
    if (!isU(o.tkCd)) tkCd = o.tkCd;
    if (!isU(o.feet)) feet = o.feet;
    if (!isU(o.cutCd)) cutCd = o.cutCd;
    if (!isU(o.acc)) acc = o.acc;
    if (!isU(o.tu)) tu = o.tu;
    if (!isU(o.ph)) ph = o.ph;
    if (!isU(o.faceT)) faceT = o.faceT;
    if (!isU(o.sta)) sta = o.sta;
    if (!isU(o.vol)) vol = o.vol;
    if (!isU(o.bk)) bk = o.bk;
    if (!isU(o.dh)) dh = o.dh;
    if (!isU(o.pos)) pos = o.pos;
    if (!isU(o.tried)) tried = o.tried;
    if (!isU(o.tall)) tall = o.tall;
    if (!isU(o.awr)) awr = o.awr;
    if (!isU(o.blk)) blk = o.blk;
    if (!isU(o.assist)) assist = o.assist;
    if (!isU(o.wound)) wound = o.wound;
    if (!isU(o.nut)) nut = o.nut;
    if (!isU(o.hands)) hands = o.hands;
    if (!isU(o.holdT)) holdT = o.holdT;
    if (!isU(o.sty)) sty = o.sty;
    if (!isU(o.weak)) weak = o.weak;
    if (!isU(o.tf)) tf = o.tf;
    if (!isU(o.com)) com = o.com;
    if (!isU(o.wf)) wf = o.wf;
    if (!isU(o.touch)) touch = o.touch;
    if (!isU(o.tch)) tch = o.tch;
    if (!isU(o.think)) think = o.think;
    if (!isU(o.keep)) keep = o.keep;
    if (!isU(o.hold)) hold = o.hold;
    if (!isU(o.safe)) safe = o.safe;
    if (!isU(o.dd)) dd = o.dd;
    if (!isU(o.tapT)) tapT = o.tapT;
    if (!isU(o.taps)) taps = o.taps;
    if (!isU(o.grab)) grab = o.grab;
    if (!isU(o.ts)) ts = o.ts;
    if (!isU(o.sway)) sway = o.sway;
    if (!isU(o.swA)) swA = o.swA;
    if (!isU(o.wy)) wy = o.wy;
    if (!isU(o.knuck)) knuck = o.knuck;
    if (!isU(o.knuck2)) knuck2 = o.knuck2;
    if (!isU(o.owner)) owner = o.owner;
    if (!isU(o.kick)) kick = o.kick;
    if (!isU(o.inNet)) inNet = o.inNet;
    if (!isU(o.t0)) t0 = o.t0;
    if (!isU(o.bt)) bt = o.bt;
    if (!isU(o.isShot)) isShot = o.isShot;
    if (!isU(o.safeG)) safeG = o.safeG;
    if (!isU(o.shotOn)) shotOn = o.shotOn;
    if (!isU(o.touchBy)) touchBy = o.touchBy;
    if (!isU(o.duel)) duel = o.duel;
    if (!isU(o.who)) who = o.who;
    if (!isU(o.man)) man = o.man;
    if (!isU(o.look3)) look3 = o.look3;
    if (!isU(o.name)) name = o.name;
    if (!isU(o.num)) num = o.num;
    if (!isU(o.def)) def = o.def;
    if (!isU(o.vis)) vis = o.vis;
    if (!isU(o.win)) win = o.win;
    if (!isU(o.tv)) tv = o.tv;
    if (!isU(o.setT)) setT = o.setT;
    if (!isU(o.wset)) wset = o.wset;
    if (!isU(o.hurtT)) hurtT = o.hurtT;
    if (!isU(o.gone)) gone = o.gone;
    if (!isU(o.mp)) mp = o.mp;
    if (!isU(o.gave)) gave = o.gave;
    if (!isU(o.act)) act = o.act;
    if (!isU(o.util)) util = o.util;
    if (!isU(o.sx)) sx = o.sx;
    if (!isU(o.sz)) sz = o.sz;
    if (!isU(o.wait)) wait = o.wait;
    if (!isU(o.slack)) slack = o.slack;
    if (!isU(o.rest)) rest = o.rest;
    if (!isU(o.roleT)) roleT = o.roleT;
    if (!isU(o.cov)) cov = o.cov;
    if (!isU(o.cross)) cross = o.cross;
    if (!isU(o.last_pass)) last_pass = o.last_pass;
    if (!isU(o.combo)) combo = o.combo;
    if (!isU(o.last_skill)) last_skill = o.last_skill;
    if (!isU(o.hit)) hit = o.hit;
    if (!isU(o.mod)) mod = o.mod;
    if (!isU(o.slid)) slid = o.slid;
    if (!isU(o.sa)) sa = o.sa;
    if (!isU(o.hopT)) hopT = o.hopT;
    if (!isU(o.react)) react = o.react;
    if (!isU(o.reactKick)) reactKick = o.reactKick;
    if (!isU(o.reflex)) reflex = o.reflex;
    if (!isU(o.rushT)) rushT = o.rushT;
    if (!isU(o.fell)) fell = o.fell;
    if (!isU(o.how)) how = o.how;
    if (!isU(o.ref)) ref = o.ref;
    if (!isU(o.aim)) aim = o.aim;
  }
  template <class F>
  void each(F f) {
    f("off", off);
    f("wall", wall);
    f("sent", sent);
    f("look", look);
    f("feet", feet);
    f("wound", wound);
    f("hands", hands);
    f("weak", weak);
    f("inNet", inNet);
    f("shotOn", shotOn);
    f("wset", wset);
    f("gone", gone);
    f("rest", rest);
    f("slid", slid);
    f("ref", ref);
    f("x", x);
    f("z", z);
    f("i", i);
    f("run", run);
    f("id", id);
    f("vx", vx);
    f("vz", vz);
    f("rea", rea);
    f("team", team);
    f("tx", tx);
    f("tz", tz);
    f("wl", wl);
    f("rot", rot);
    f("an", an);
    f("sp", sp);
    f("at", at);
    f("t", t);
    f("y", y);
    f("mv", mv);
    f("side", side);
    f("jolt", jolt);
    f("jump", jump);
    f("str", str);
    f("bal", bal);
    f("lean", lean);
    f("leanT", leanT);
    f("call", call);
    f("mark", mark);
    f("fit", fit);
    f("stam", stam);
    f("gd", gd);
    f("gk", gk);
    f("vy", vy);
    f("lastTeam", lastTeam);
    f("dri", dri);
    f("pas", pas);
    f("yel", yel);
    f("pace", pace);
    f("sho", sho);
    f("hurt", hurt);
    f("ws", ws);
    f("wx", wx);
    f("wz", wz);
    f("mass", mass);
    f("agg", agg);
    f("pull", pull);
    f("shield", shield);
    f("stun", stun);
    f("pullN", pullN);
    f("pullF", pullF);
    f("hand", hand);
    f("spr", spr);
    f("slow", slow);
    f("foot", foot);
    f("cd", cd);
    f("dash", dash);
    f("face", face);
    f("qx", qx);
    f("qz", qz);
    f("skillCd", skillCd);
    f("boost", boost);
    f("dashCd", dashCd);
    f("tkCd", tkCd);
    f("cutCd", cutCd);
    f("acc", acc);
    f("tu", tu);
    f("ph", ph);
    f("faceT", faceT);
    f("sta", sta);
    f("bk", bk);
    f("dh", dh);
    f("pos", pos);
    f("tried", tried);
    f("tall", tall);
    f("awr", awr);
    f("blk", blk);
    f("nut", nut);
    f("holdT", holdT);
    f("tf", tf);
    f("com", com);
    f("wf", wf);
    f("think", think);
    f("keep", keep);
    f("hold", hold);
    f("safe", safe);
    f("dd", dd);
    f("tapT", tapT);
    f("taps", taps);
    f("ts", ts);
    f("sway", sway);
    f("swA", swA);
    f("wy", wy);
    f("knuck", knuck);
    f("knuck2", knuck2);
    f("kick", kick);
    f("t0", t0);
    f("bt", bt);
    f("isShot", isShot);
    f("duel", duel);
    f("who", who);
    f("num", num);
    f("def", def);
    f("vis", vis);
    f("win", win);
    f("tv", tv);
    f("setT", setT);
    f("hurtT", hurtT);
    f("util", util);
    f("sx", sx);
    f("sz", sz);
    f("wait", wait);
    f("slack", slack);
    f("roleT", roleT);
    f("cov", cov);
    f("cross", cross);
    f("combo", combo);
    f("sa", sa);
    f("hopT", hopT);
    f("react", react);
    f("reactKick", reactKick);
    f("reflex", reflex);
    f("rushT", rushT);
    f("fell", fell);
    f("aim", aim);
    f("ln", ln);
    f("role", role);
    f("runK", runK);
    f("kind", kind);
    f("sty", sty);
    f("name", name);
    f("act", act);
    f("last_pass", last_pass);
    f("last_skill", last_skill);
    f("mod", mod);
    f("how", how);
  }
};
struct Po : Obj {
  Str s, prev, how;
  Num since = NaN_, team = NaN_, t = NaN_, at = NaN_, seq = NaN_, gap = NaN_;
  Ref<Ent> by;
  Ref<Won> won;
  Bool air, free, ready;
  Arr<Ref<Ent>> near;
  Arr<Num> dist;
  template <class F>
  void each(F f) {
    f("s", s);
    f("prev", prev);
    f("how", how);
    f("since", since);
    f("team", team);
    f("t", t);
    f("at", at);
    f("seq", seq);
    f("gap", gap);
    f("air", air);
    f("free", free);
    f("ready", ready);
  }
};
struct SetPiece : Obj {
  Str type;
  Ref<Ent> taker;
  Num aim = NaN_, team = NaN_, wait = NaN_;
  Bool quick;
  Arr<Tup<Ref<Ent>, Num, Num>> re;
  Ref<Go> go;
  template <class F>
  void each(F f) {
    f("type", type);
    f("aim", aim);
    f("team", team);
    f("wait", wait);
    f("quick", quick);
  }
};
struct Pens : Obj {
  Bool over;
  Num win = NaN_, turn = NaN_;
  Arr<Arr<Num>> r;
  Arr<Num> n, s;
};
struct Pend : Obj {
  Str type, card;
  Ref<Ent> p, by;
  Bool hurt, want, quick;
  Arr<Tup<Ref<Ent>, Num, Num>> re;
  Num team = NaN_, x = NaN_, z = NaN_;
};
struct ShotBy : Obj {
  Num t = NaN_;
  Ref<Ent> p;
  Bool saved, on;
};
struct Goal : Obj {
  Num team = NaN_, min = NaN_, plus = NaN_, style = NaN_, fin = NaN_;
  Ref<Ent> p, assist;
  Bool og;
};
struct Pen : Obj {
  Num team = NaN_, s = NaN_, t = NaN_, az = NaN_, ay = NaN_, wait = NaN_, pow = NaN_, dz = NaN_;
  Bool so, human, keep, tested;
  Ref<Ent> k, gk;
  Str ph, res, mod;
  template <class F>
  void each(F f) {
    f("team", team);
    f("s", s);
    f("t", t);
    f("az", az);
    f("ay", ay);
    f("wait", wait);
    f("pow", pow);
    f("dz", dz);
    f("so", so);
    f("human", human);
    f("keep", keep);
    f("tested", tested);
    f("ph", ph);
    f("res", res);
    f("mod", mod);
  }
};
struct Info : Obj {
  Bool foul, hand, offside, late, back;
  Str card;
  Ref<Ent> p, v;
  void copy(const Info& o) {
    foul = o.foul;
    hand = o.hand;
    card = o.card;
    p = o.p;
    offside = o.offside;
    late = o.late;
    v = o.v;
    back = o.back;
  }
  void merge(const Info& o) {
    if (!isU(o.foul)) foul = o.foul;
    if (!isU(o.hand)) hand = o.hand;
    if (!isU(o.card)) card = o.card;
    if (!isU(o.p)) p = o.p;
    if (!isU(o.offside)) offside = o.offside;
    if (!isU(o.late)) late = o.late;
    if (!isU(o.v)) v = o.v;
    if (!isU(o.back)) back = o.back;
  }
};
struct E_sub : Obj {
  Num team = NaN_, min = NaN_;
  Ref<Ent> out, on;
};
struct TK : Obj {
  Str a, b, pat, sh, so, num;
};
struct Nation : Obj {
  Str id, n, r;
  Num att = NaN_, mid = NaN_, def = NaN_;
  Ref<TK> home, away;
  Arr<Ref<TraitsOf>> squad;
};
struct Ovr : Obj {
  Num att = NaN_, mid = NaN_, def = NaN_;
};
struct Ball : Obj {
  Ref<Pass> pass;
  Ref<Shot> shot;
  Ref<Cross> cross;
  Ref<Clear> clear;
  Ref<Net> net;
  Ref<Decide> decide;
};
struct Duel : Obj {
  Ref<Weights> weights;
  Num stand = NaN_, slide = NaN_, rate = NaN_, readUser = NaN_, rateUser = NaN_, ratePress = NaN_, rateJockey = NaN_;
  Ref<Contain> contain;
  Ref<Front> front;
  Ref<Foul> foul;
  Ref<Shoulder> shoulder;
  Ref<Battle> battle;
  Ref<Pull> pull;
  Ref<Stumble> stumble;
  Ref<Brave> brave;
  Ref<Air> air;
  Ref<Rise> rise;
};
struct Keeper : Obj {
  Num react = NaN_, reactRange = NaN_, reactSkill = NaN_, see = NaN_, screen = NaN_, skill = NaN_, throw_ = NaN_, inside = NaN_, gather = NaN_,
      safe = NaN_;
  Ref<Dive2> dive;
  Ref<Reach> reach;
  Ref<Save> save;
  Ref<Out> out;
  Ref<Back> back;
  Ref<Feet> feet;
  Ref<Again> again;
  Ref<Sweep> sweep;
  Ref<Reflex> reflex;
  Ref<Cross2> cross;
  Arr<Num> hold;
  Ref<Grip> grip;
  Ref<Parry> parry;
};
struct Player : Obj {
  Ref<Speed> speed;
  Ref<Accel> accel;
  Ref<Fatigue> fatigue;
  Ref<Air2> air;
  Ref<Brake> brake;
  Ref<Turn> turn;
  Ref<Reaction> reaction;
  Ref<Control> control;
  Ref<Dribble> dribble;
  Ref<Contact> contact;
  Ref<Touch2> touch;
};
struct Root : Obj {
  Num step = NaN_;
  Dict<Arr<Num>> carry, aim, side, ahead;
  Ref<Stop> stop;
};
struct Rules : Obj {
  Ref<RunUp> runUp;
  Ref<Adv2> adv;
  Ref<Lost> lost;
  Ref<Red> red;
  Num throwIn = NaN_, ownGoal = NaN_, kickoff = NaN_;
  Ref<Quick> quick;
  Ref<Injury> injury;
};
struct Team : Obj {
  Ref<Chase> chase;
  Ref<Press> press;
  Ref<Line> line;
  Ref<Adapt> adapt;
  Ref<Support> support;
  Ref<Mark> mark;
  Ref<Runs> runs;
  Ref<Rest> rest;
  Ref<Orders> orders;
  Ref<Situation2> situation;
  Dict<Ref<Styles>> styles;
};
struct StepBall : Obj {
  Fun<void()> bounce;
  Fun<Num(Num)> sub;
};
struct TraitsOf : Obj {
  Ref<FaceOf> look;
  Num id = NaN_, ovr = NaN_, age = NaN_, num = NaN_;
  Str name, ln, reg;
  Dict<Num> ab, tr_;
};
struct FaceOf : Obj {
  Bool dark;
  Num head = NaN_, tile = NaN_, eye = NaN_, style = NaN_, tone = NaN_, h = NaN_, build = NaN_;
  Str skin, hair, boot;
  Arr<Num> beard, id;
};
struct FixHead : Obj {
  Ref<Look> look;
  Str reg;
  Num id = NaN_;
};
struct Sim : Obj {
  Num step = NaN_, max = NaN_;
};
struct Cam : Obj {
  Ref<Presets> presets;
  Ref<Sliders> sliders;
  Ref<Portrait> portrait;
  Num lead = NaN_, ballLead = NaN_, toward = NaN_, rush = NaN_, seen = NaN_, crowd = NaN_, zoomOut = NaN_, zoomIn = NaN_, maxOut = NaN_,
      boxFrom = NaN_, boxFull = NaN_, tilt = NaN_, lift = NaN_, swoop = NaN_;
  Ref<Blend> blend;
};
struct Cine : Obj {
  Num intro = NaN_, kick = NaN_, kickRise = NaN_, goalB = NaN_, end = NaN_, shake = NaN_, sub = NaN_, repFrom = NaN_, repSlow = NaN_, repSpeed = NaN_,
      repSlowSpeed = NaN_;
};
struct Stick : Obj {
  Arr<Num> R, smooth;
  Num dead = NaN_, curve = NaN_;
};
struct Pad : Obj {
  Num dbl = NaN_, drag = NaN_, far = NaN_, tap = NaN_, keys = NaN_;
};
struct Charge : Obj {
  Arr<Num> shoot, pass;
};
struct Dash : Obj {
  Num t = NaN_, v = NaN_, acc = NaN_, cd = NaN_, stam = NaN_, min = NaN_, loose = NaN_;
};
struct Tackle : Obj {
  Num t = NaN_, reach = NaN_, miss = NaN_, cd = NaN_, far = NaN_, foul = NaN_;
};
struct Jockey : Obj {
  Num gap = NaN_, v = NaN_, near = NaN_, cut = NaN_;
};
struct Sprint : Obj {
  Num jog = NaN_, up = NaN_, down = NaN_;
};
struct Through : Obj {
  Arr<Num> lead, wide;
  Num margin = NaN_, lane = NaN_, dir = NaN_, slow = NaN_, fast = NaN_, arr = NaN_;
};
struct Foot : Obj {
  Num turn = NaN_, near = NaN_, err = NaN_, v = NaN_, pass = NaN_;
};
struct ASTT : Obj {
  Str n;
  Num cone = NaN_, passErr = NaN_, shotErr = NaN_, lane = NaN_, powMix = NaN_, auto_ = NaN_, gap = NaN_, press = NaN_;
  Bool corner;
};
struct OrdersFor : Obj {
  Str ln;
  Arr<Num> base;
};
struct SKILLST : Obj {
  Str k, n;
  Arr<Num> win;
  Num req = NaN_, base = NaN_;
};
struct DIVET : Obj {
  Num ext = NaN_, at = NaN_;
};
struct Mine : Obj {
  Ref<Buf> buf;
  Ref<Inp> inp;
  Ref<Ent> ctl;
  Num ctlT = NaN_, help = NaN_;
  Arr<Tup<Ref<Ent>, Num>> seen;
  Str asw;
  Bool away;
};
struct Inp : Obj {
  Num x = NaN_, z = NaN_, sx = NaN_, sy = NaN_, mag = NaN_;
  Bool sprint, press, double_, jock;
};
struct Buf : Obj {
  Num t = NaN_, pow = NaN_;
  Str a, mod;
};
struct Rolls : Obj {
  Num t = NaN_, a = NaN_, d = NaN_;
  Str k;
};
struct Situation : Obj {
  Str phase;
  Num mind = NaN_, lead = NaN_;
  Bool final;
};
struct Plan : Obj {
  Bool counter, keep, wings, final;
  Num mind = NaN_, width = NaN_, at = NaN_, lead = NaN_, press = NaN_, line = NaN_, fwd = NaN_, runs = NaN_, long_ = NaN_, hold = NaN_, tight = NaN_;
  Ref<TAC0T> c;
  Str style, phase;
};
struct AimPass : Obj {
  Ref<Ent> m;
  Num ideal = NaN_, x = NaN_, z = NaN_;
  Bool free;
  Ref<PassTo> spot;
};
struct PassTo : Obj {
  Num margin = NaN_, x = NaN_, z = NaN_, arr = NaN_, v = NaN_, tr_ = NaN_, tb = NaN_, lane = NaN_;
};
struct AimThrough : Obj {
  Ref<Ent> m;
  Ref<PassTo> spot;
};
struct ShotPlan : Obj {
  Num az = NaN_, pow = NaN_;
  Str mod;
};
struct Guess : Obj {
  Num z = NaN_, y = NaN_;
};
struct Late : Obj {
  Str card;
  Ref<Ent> p;
};
struct Stat : Obj {
  Num shots = NaN_, on = NaN_, pass = NaN_, ok = NaN_, poss = NaN_, foul = NaN_, corner = NaN_, off = NaN_, save = NaN_, yel = NaN_, red = NaN_;
};
struct Tk : Obj {
  Num t = NaN_;
};
struct Wind : Obj {
  Num t = NaN_;
  Fun<Num()> fn;
};
struct NextSkill : Obj {
  Num x = NaN_, z = NaN_;
  Str mod;
};
struct Eye : Obj {
  Num z = NaN_, y = NaN_;
};
struct Cush : Obj {
  Num t = NaN_, vx = NaN_, vz = NaN_;
};
struct Roll : Obj {
  Num t = NaN_, n = NaN_, s = NaN_, f = NaN_;
};
struct Dive : Obj {
  Num y = NaN_, ext = NaN_;
};
struct Rel : Obj {
  Num dir = NaN_, t = NaN_;
  Fun<void()> fn;
};
struct Vol : Obj {
  Num k = NaN_;
  Bool go;
};
struct Touch : Obj {
  Str k, q;
  Num foot = NaN_;
  Bool weak;
};
struct Grab : Obj {
  Num t = NaN_, x = NaN_, y = NaN_, z = NaN_;
};
struct SafeG : Obj {
  Num k = NaN_, t = NaN_, team = NaN_;
};
struct Hit : Obj {
  Num x = NaN_, y = NaN_;
  Bool first;
};
struct Won : Obj {
  Ref<Ent> p;
  Str how;
  Num at = NaN_, x = NaN_;
};
struct TeamMind : Obj {
  Num L = NaN_, runT = NaN_, lost = NaN_, brain = NaN_, seen = NaN_, bias = NaN_, star = NaN_;
  Str mode;
  Bool trig;
  NDict<Num> thr;
  Ref<Ent> out;
  template <class F>
  void each(F f) {
    f("L", L);
    f("runT", runT);
    f("lost", lost);
    f("brain", brain);
    f("seen", seen);
    f("bias", bias);
    f("star", star);
    f("mode", mode);
    f("trig", trig);
  }
};
struct Go : Obj {
  Num t = NaN_, dir = NaN_, mv = NaN_;
  Fun<Num()> fn;
};
struct Field : Obj {
  Arr<Ref<Ent>> of, list;
};
struct Pass : Obj {
  Num oneTouch = NaN_, err = NaN_, max = NaN_, arrive = NaN_, air = NaN_, through = NaN_, pressed = NaN_;
  Ref<Turn2> turn;
  Ref<Style> style;
};
struct Shot : Obj {
  Num err = NaN_, base = NaN_, power = NaN_, head = NaN_, headPower = NaN_;
  Dict<Ref<Style2>> style;
  Ref<Bal> bal;
  Ref<Shots> volley, half;
  Ref<First> first;
  Ref<Contact2> contact;
};
struct Cross : Obj {
  Num air = NaN_, curl = NaN_, wide = NaN_, deep = NaN_, low = NaN_;
};
struct Clear : Obj {
  Num min = NaN_, max = NaN_, t = NaN_, near = NaN_;
};
struct Net : Obj {
  Num depth = NaN_, give = NaN_;
};
struct Decide : Obj {
  Num shot = NaN_, far = NaN_, farCost = NaN_, pass = NaN_, risk = NaN_, swap = NaN_, giveGo = NaN_, noise = NaN_, min = NaN_;
  Ref<Trust> trust;
  Ref<Rush> rush;
};
struct Weights : Obj {
  Num def = NaN_, str = NaN_, bal = NaN_, speed = NaN_, timing = NaN_, angle = NaN_, tired = NaN_, body = NaN_;
};
struct Contain : Obj {
  Num per = NaN_, min = NaN_, max = NaN_, gap = NaN_, sprint = NaN_;
};
struct Front : Obj {
  Num sprint = NaN_, k = NaN_, max = NaN_, turn = NaN_;
};
struct Foul : Obj {
  Num back = NaN_, side = NaN_, near = NaN_, reach = NaN_;
};
struct Shoulder : Obj {
  Num min = NaN_, str = NaN_, lose = NaN_, foul = NaN_;
};
struct Battle : Obj {
  Num reach = NaN_, from = NaN_, ball = NaN_, push = NaN_, str = NaN_, bal = NaN_, mass = NaN_, stam = NaN_, owner = NaN_, slow = NaN_, jolt = NaN_;
};
struct Pull : Obj {
  Num from = NaN_, rate = NaN_, t = NaN_, rest = NaN_, hold = NaN_, foul = NaN_;
};
struct Stumble : Obj {
  Num min = NaN_, fall = NaN_, bal = NaN_, stun = NaN_;
};
struct Brave : Obj {
  Num far = NaN_, side = NaN_, base = NaN_, awr = NaN_, reach = NaN_, stop = NaN_, glance = NaN_;
  Ref<Slide> slide;
};
struct Air : Obj {
  Num height = NaN_, str = NaN_, timing = NaN_, pos = NaN_, room = NaN_, push = NaN_;
};
struct Rise : Obj {
  Num slow = NaN_, near = NaN_, quick = NaN_, stun = NaN_, foul = NaN_;
};
struct Dive2 : Obj {
  Num from = NaN_, base = NaN_, gk = NaN_;
};
struct Reach : Obj {
  Num stand = NaN_, dive = NaN_, front = NaN_;
};
struct Save : Obj {
  Num base = NaN_, speed = NaN_, wide = NaN_, fly = NaN_, far = NaN_, gk = NaN_, from = NaN_, time = NaN_, max = NaN_;
};
struct Out : Obj {
  Num k = NaN_, min = NaN_, max = NaN_, shot = NaN_, near = NaN_, slope = NaN_;
};
struct Back : Obj {
  Num over = NaN_, line = NaN_, v = NaN_, from = NaN_;
};
struct Feet : Obj {
  Num far = NaN_, cost = NaN_;
};
struct Again : Obj {
  Num near = NaN_, at = NaN_;
};
struct Sweep : Obj {
  Num margin = NaN_, far = NaN_, bold = NaN_;
};
struct Reflex : Obj {
  Num far = NaN_, t = NaN_, base = NaN_, rea = NaN_, gk = NaN_, wide = NaN_;
};
struct Cross2 : Obj {
  Num margin = NaN_;
};
struct Grip : Obj {
  Num v = NaN_, k = NaN_, fly = NaN_;
};
struct Parry : Obj {
  Num p = NaN_, v = NaN_, keep = NaN_, up = NaN_;
};
struct Speed : Obj {
  Num base = NaN_, pace = NaN_, tired = NaN_;
};
struct Accel : Obj {
  Num user = NaN_, ai = NaN_, fade = NaN_, skill = NaN_, cut = NaN_, root = NaN_, turnFrom = NaN_, turnUser = NaN_, turnAi = NaN_;
};
struct Fatigue : Obj {
  Num acc = NaN_, react = NaN_, pass = NaN_, touch = NaN_;
};
struct Air2 : Obj {
  Num from = NaN_, to = NaN_, acc = NaN_, land = NaN_, end = NaN_, nod = NaN_;
  Ref<Bike> bike;
  Ref<Dive3> dive;
};
struct Brake : Obj {
  Num user = NaN_, ai = NaN_;
};
struct Turn : Obj {
  Num normal = NaN_, fast = NaN_, gain = NaN_;
};
struct Reaction : Obj {
  Num turn = NaN_, near = NaN_, step = NaN_, slow = NaN_, fast = NaN_;
};
struct Control : Obj {
  Num reach = NaN_, steal = NaN_, front = NaN_, meet = NaN_, closing = NaN_, body = NaN_, bodyTop = NaN_, head = NaN_, plant = NaN_, heel = NaN_,
      cushion = NaN_, absorb = NaN_, step = NaN_, push = NaN_, perSpeed = NaN_, loose = NaN_, lag = NaN_, lagRun = NaN_;
};
struct Dribble : Obj {
  Num from = NaN_, drag = NaN_, turn = NaN_, over = NaN_, under = NaN_, reach = NaN_, lose = NaN_, time = NaN_, perSpeed = NaN_, chase = NaN_,
      fetch = NaN_, press = NaN_, tight = NaN_, acc = NaN_, ahead = NaN_, reachPer = NaN_, err = NaN_, dash = NaN_, max = NaN_;
};
struct Contact : Obj {
  Num push = NaN_, ahead = NaN_, room = NaN_, steer = NaN_;
};
struct Touch2 : Obj {
  Num free = NaN_, rate = NaN_, max = NaN_, running = NaN_, pressed = NaN_, weak = NaN_, chest = NaN_, thigh = NaN_, head = NaN_, human = NaN_,
      time = NaN_, away = NaN_;
};
struct Stop : Obj {
  Num base = NaN_, fade = NaN_;
};
struct RunUp : Obj {
  Num t = NaN_, back = NaN_, near = NaN_;
};
struct Adv2 : Obj {
  Num t = NaN_, keep = NaN_, gain = NaN_, from = NaN_, win = NaN_;
};
struct Lost : Obj {
  Num base = NaN_, goal = NaN_, sub = NaN_, card = NaN_, foul = NaN_, pen = NaN_, max = NaN_;
};
struct Red : Obj {
  Num last = NaN_, lastFrom = NaN_, slide = NaN_;
};
struct Quick : Obj {
  Num near = NaN_, at = NaN_, min = NaN_, wait = NaN_, far = NaN_, ai = NaN_, counter = NaN_, mind = NaN_;
};
struct Injury : Obj {
  Num foul = NaN_, slide = NaN_, fall = NaN_, tired = NaN_, serious = NaN_, muscle = NaN_, sprint = NaN_, fit = NaN_, knock = NaN_, down = NaN_,
      lost = NaN_, slow = NaN_, limp = NaN_;
};
struct Chase : Obj {
  Num logit = NaN_, giveUp = NaN_;
};
struct Press : Obj {
  Num shadow = NaN_, counter = NaN_, counterZone = NaN_, cover = NaN_, coverBox = NaN_, lane = NaN_, guard = NaN_;
};
struct Line : Obj {
  Num k = NaN_, back = NaN_, min = NaN_, max = NaN_, drop = NaN_, step = NaN_, trackFrom = NaN_, track = NaN_, hurry = NaN_, flat = NaN_, out = NaN_;
};
struct Adapt : Obj {
  Num from = NaN_, learn = NaN_, need = NaN_, share = NaN_, shift = NaN_, tight = NaN_;
};
struct Support : Obj {
  Num wide = NaN_, turn = NaN_, free = NaN_, open = NaN_, clear = NaN_, lane = NaN_, trap = NaN_;
};
struct Mark : Obj {
  Num zone = NaN_, mix = NaN_, man = NaN_;
};
struct Runs : Obj {
  Arr<Num> every;
  Num max = NaN_, decoy = NaN_, underlap = NaN_, drop = NaN_;
};
struct Rest : Obj {
  Num min = NaN_;
};
struct Orders : Obj {
  Num max = NaN_, press = NaN_, up = NaN_, wait = NaN_, tight = NaN_;
};
struct Situation2 : Obj {
  Num final = NaN_, lead = NaN_, trail = NaN_, counter = NaN_, mates = NaN_;
};
struct Look : Obj {
  Num head = NaN_, tile = NaN_;
  Bool dark;
};
struct Presets : Obj {
  Ref<Wide> wide;
  Ref<Zoom> zoom;
  Ref<Stadium> stadium;
  Ref<Broadcast> broadcast;
  Ref<Vertical> vertical;
};
struct Sliders : Obj {
  Tup<Num, Num, Num, Str> h, d, a, fov, zoom, follow, smooth;
};
struct Portrait : Obj {
  Num h = NaN_, d = NaN_, fov = NaN_, track = NaN_;
};
struct Blend : Obj {
  Num goalA = NaN_, goalB = NaN_, card = NaN_, play = NaN_, kick = NaN_, end = NaN_, pen = NaN_;
};
struct Shots : Obj {
  Num v = NaN_, err = NaN_, wind = NaN_, side = NaN_;
};
struct Pen2 : Obj {
  Num v = NaN_, err = NaN_;
};
struct Queue : Obj {
  Num slot = NaN_, k = NaN_;
};
struct Turn2 : Obj {
  Num free = NaN_, wait = NaN_, max = NaN_, err = NaN_, soft = NaN_, risk = NaN_, near = NaN_, step = NaN_, stepMax = NaN_;
};
struct Style : Obj {
  Num skill = NaN_, heel = NaN_, heelOdds = NaN_, heelFar = NaN_, heelMax = NaN_, outFar = NaN_, outSpin = NaN_, dinkFar = NaN_, drive = NaN_,
      curl = NaN_, curlMin = NaN_, curlMax = NaN_, curlNear = NaN_, curlSkill = NaN_;
};
struct Bal : Obj {
  Num sway = NaN_, jolt = NaN_, time = NaN_, gap = NaN_;
};
struct First : Obj {
  Num v = NaN_, err = NaN_;
};
struct Contact2 : Obj {
  Num side = NaN_, top = NaN_, loss = NaN_;
};
struct Trust : Obj {
  Num pass = NaN_, lob = NaN_, through = NaN_;
};
struct Rush : Obj {
  Num time = NaN_, other = NaN_, trust = NaN_, far = NaN_, fwd = NaN_;
};
struct Slide : Obj {
  Num try_ = NaN_, far = NaN_, max = NaN_, side = NaN_, v = NaN_;
};
struct Bike : Obj {
  Num goal = NaN_, low = NaN_, high = NaN_, near = NaN_, back = NaN_, room = NaN_, try_ = NaN_;
};
struct Dive3 : Obj {
  Num goal = NaN_, low = NaN_, high = NaN_, near = NaN_, far = NaN_, body = NaN_, reach = NaN_, try_ = NaN_, top = NaN_;
};
struct Styles : Obj {
  Str n;
  Num press = NaN_, line = NaN_, fwd = NaN_, runs = NaN_, width = NaN_, long_ = NaN_, hold = NaN_, break_ = NaN_;
};
struct Wide : Obj {
  Str n, view;
  Num h = NaN_, d = NaN_, a = NaN_, fov = NaN_, zoom = NaN_, follow = NaN_, smooth = NaN_, box = NaN_, spread = NaN_, pan = NaN_, track = NaN_;
};
struct Zoom : Obj {
  Str n, view;
  Num h = NaN_, d = NaN_, a = NaN_, fov = NaN_, zoom = NaN_, follow = NaN_, smooth = NaN_, box = NaN_, spread = NaN_, pan = NaN_, track = NaN_;
};
struct Stadium : Obj {
  Str n, view;
  Num h = NaN_, d = NaN_, a = NaN_, fov = NaN_, zoom = NaN_, follow = NaN_, smooth = NaN_, box = NaN_, spread = NaN_, pan = NaN_, track = NaN_;
};
struct Broadcast : Obj {
  Str n, view;
  Num h = NaN_, d = NaN_, a = NaN_, fov = NaN_, zoom = NaN_, follow = NaN_, smooth = NaN_, box = NaN_, spread = NaN_, pan = NaN_, track = NaN_;
};
struct Vertical : Obj {
  Str n, view;
  Num h = NaN_, d = NaN_, a = NaN_, fov = NaN_, zoom = NaN_, follow = NaN_, smooth = NaN_, box = NaN_, spread = NaN_, pan = NaN_, track = NaN_;
};
struct Style2 : Obj {
  Num v = NaN_, err = NaN_, near = NaN_, far = NaN_, try_ = NaN_, sho = NaN_, side = NaN_, dri = NaN_, wf = NaN_, sp = NaN_, room = NaN_, turn = NaN_,
      bal = NaN_, stun = NaN_;
};
struct Rec : Obj {
  Ref<Ent> m;
  Str t;
};
}  // namespace g
