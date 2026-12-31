/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
#include "strings.h"
namespace g {
struct Match;
struct MotionDB;
struct Skeleton;
struct Animator;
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
struct UPRT;
struct DIPT;
struct STEPT;
struct BENDT;
struct MOODT;
struct Sim;
struct Club;
struct MatchCfg;
struct Diff;
struct Adv;
struct Ent;
struct Po;
struct SetPiece;
struct Pens;
struct Drill;
struct Pend;
struct ShotBy;
struct Goal;
struct Pen;
struct Lay;
struct Info;
struct E_sub;
struct TK;
struct Nation;
struct Ball;
struct Duel;
struct Keeper;
struct Player;
struct Root;
struct Rules;
struct Team;
struct Drill2;
struct StepBall;
struct TraitsOf;
struct FaceOf;
struct Sim2;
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
struct GAITST;
struct ACTT;
struct CapAct;
struct CapAct2;
struct LoadBody;
struct MmWish;
struct MmWish2;
struct Ba;
struct DIVT;
struct NewLeague;
struct Points;
struct Mk;
struct St;
struct Settle;
struct Settle2;
struct Mine;
struct Inp;
struct Buf;
struct Rolls;
struct Soon;
struct OpenDrill;
struct Situation;
struct Plan;
struct AimPass;
struct PassTo;
struct ThruTry;
struct AimThrough;
struct ShotPlan;
struct Guess;
struct Late;
struct Stat;
struct Tk;
struct Wind;
struct NextSkill;
struct Emo;
struct Eye;
struct Cush;
struct Dive;
struct Rel;
struct Vol;
struct Touch;
struct Fst;
struct Cat;
struct Grab;
struct SafeG;
struct Hit;
struct Won;
struct TeamMind;
struct Go;
struct Field;
struct Clip;
struct Plant;
struct Pass;
struct Thru;
struct Shot;
struct Cross;
struct Clear;
struct Net;
struct Decide;
struct Instinct;
struct Tight;
struct Weights;
struct Contain;
struct Front;
struct Foul;
struct Shoulder;
struct Battle;
struct Pull;
struct Stumble;
struct Lunge;
struct Brave;
struct Air;
struct Rise;
struct Dive2;
struct Look;
struct Reach;
struct Save;
struct Touch2;
struct Out;
struct Back;
struct Feet;
struct Again;
struct Sweep;
struct Reflex;
struct Cross2;
struct Grip;
struct Block;
struct Parry;
struct Speed;
struct Accel;
struct Fatigue;
struct Puff;
struct Air2;
struct Brake;
struct Turn;
struct Reaction;
struct Control;
struct Dribble;
struct Contact;
struct Touch3;
struct Stop;
struct RunUp;
struct Adv2;
struct Lost;
struct Red;
struct Throw;
struct Quick;
struct Injury;
struct Crowd;
struct Chase;
struct Press;
struct Line;
struct Adapt;
struct Support;
struct Mark;
struct Runs;
struct Rest;
struct Effort;
struct Orders;
struct Situation2;
struct Free;
struct Presets;
struct Sliders;
struct Portrait;
struct Blend;
struct Shots;
struct Pen2;
struct Rig;
struct TA;
struct Prev;
struct Hist;
struct End;
struct Queue;
struct Stay;
struct Inside;
struct Near;
struct Weight;
struct Turn2;
struct Style;
struct Bal;
struct First;
struct Contact2;
struct Trust;
struct Rush;
struct Soon2;
struct Slide;
struct Far;
struct Late2;
struct Eta;
struct Pass2;
struct Bike;
struct Dive3;
struct Wait;
struct Still;
struct Low;
struct Idle;
struct Ways;
struct Step;
struct Catch;
struct Deep;
struct Fake;
struct Styles;
struct Wide;
struct Zoom;
struct Stadium;
struct Broadcast;
struct Vertical;
struct Lk;
struct Style2;
struct Rec;
struct Rec2;
struct Rec3;
struct Rec4;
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
  Ref<Drill> dr;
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
  void aroundKeeper(Ref<Ent> k, Num h);
  void bodies(Num h);
  Num brawn(Ref<Ent> a);
  void battle(Ref<Ent> p, Ref<Ent> q, Num nx, Num nz, Num d, Num h);
  void grab(Ref<Ent> c, Ref<Ent> a, Num h);
  void avoid(Ref<Ent> p, Ref<Ent> q, Num dx, Num dz, Num h);
  void apart(Num h);
  void hunt(Ref<Ent> p, Ref<Ent> q, Num v);
  void setv(Ref<Ent> p, Num x, Num z, Num s);
  void go(Ref<Ent> p, Num x, Num z, Num s, Num tol);
  Num gasp(Ref<Ent> p);
  void breath(Ref<Ent> p, Num h);
  void move(Ref<Ent> p, Num h);
  Bool isLow(Ref<Ent> k);
  Num lieFore(Ref<Ent> k);
  Num lieBack(Ref<Ent> k);
  Bool lieAhead(Ref<Ent> k);
  void tumble(Num h);
  void trips(Ref<Ent> q, Ref<Ent> k, Num v);
  Num legRoom(Ref<Ent> p, Num dx, Num dz, Num d);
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
  void lungeAt(Ref<Ent> p, Num dx, Num dz, Num mv);
  Bool brush(Ref<Ent> p, Num d, Num v, Num R);
  void graze(Ref<Ent> p);
  void nick(Ref<Ent> p);
  void deflect(Ref<Ent> p);
  void kick(Ref<Ent> p, Num vx, Num vy, Num vz, Str kind, Ref<Ent> target, Num top, Num side);
  Bool backPass(Ref<Ent> p);
  void gain(Ref<Ent> p, Str by, Str part);
  Num nextWay(Ref<Ent> p, Bool hu, Num near);
  Num shaken(Ref<Ent> p);
  void firstTouch(Ref<Ent> p, Num dir, Num err, Num foot, Str how);
  Bool rolls(Ref<Ent> p, Num sk, Ref<Rolls> T);
  void dribble(Ref<Ent> p, Num h);
  Bool soon(Ref<Ent> p, Ref<Soon> R, Num foot, Num h);
  void carry(Num h);
  void cmd(Str a, Num pow, Num t, Str mod);
  void exec(Ref<Ent> p, Str a, Num pow, Str mod);
  Bool dash(Ref<Ent> p);
  void userMove(Ref<Ent> p, Num h);
  void drive(Ref<Ent> p, Num h);
  void strike(Ref<Ent> p, Num mv, Num ang, Fun<Num()> fn, Num dir, Num far, Str kd);
  Num passKind(Ref<Ent> p, Num mv, Num dir, Num far, Str kd);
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
  Num lines(Num k);
  void netOut();
  Num net(Num k);
  Num cloth(Num d, Num v, Num k);
  void goal(Num side);
  void party(Num h);
  void afterGoal();
  void doSet(Num h);
  Bool throwIn(Ref<SetPiece> S, Ref<Ent> p, Num h);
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
  void startDrill();
  void nextDrill();
  Num sideOf();
  Arr<Num> cornerSpot();
  Arr<Num> freeSpot();
  void openDrill(Num A, Ref<OpenDrill> C, Bool men);
  void drillStep(Num h);
  void drillDead(Num team, Ref<Info> info);
  void drillEnd(Str res);
  void drillTally(Str res);
  void drillRest(Num h);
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
  Num openGap(Num ax, Num az, Num bx, Num bz, Arr<Ref<Ent>> foes);
  Arr<Num> space(Ref<Ent> p, Arr<Arr<Num>> pts, Ref<Ent> c, Arr<Ref<Ent>> foes, Arr<Ref<Ent>> plan, Num s, Num line, Str near);
  Dict<Num> roles(Num t);
  void initTactics();
  Ref<Situation> situation(Num t, Num win);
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
  Num closing(Ref<Ent> p, Ref<Ent> o, Num d);
  void giveGo(Ref<Ent> p, Ref<Ent> m, Num chance);
  Bool decide(Ref<Ent> p, Num T, Num s, Arr<Ref<Ent>> foes, Num dg, Ref<Ent> no, Num nd, Ref<Diff> D);
  void aiOff(Ref<Ent> p, Num h);
  Arr<Ref<Ent>> predict();
  Num eta(Ref<Ent> p, Num x, Num z);
  Ref<Ent> meet(Ref<Ent> p);
  Bool stepIn(Ref<Ent> p);
  Num chance(Ref<Ent> p, Ref<Ent> foe);
  void seek();
  Bool blind(Ref<Ent> p);
  void attack(Num t, Num s, Ref<Ent> c, Arr<Ref<Ent>> all, Arr<Ref<Ent>> foes);
  Num lane(Num ax, Num az, Num bx, Num bz, Arr<Ref<Ent>> foes, Num t);
  Num worth(Num lx, Num z);
  Num weigh(Ref<Ent> m, Num d, Num near, Ref<Ent> p);
  Num passChance(Ref<Ent> p, Ref<Ent> m, Num x, Num z, Bool high, Arr<Ref<Ent>> foes, Num press);
  Ref<Ent> pickTarget(Ref<Ent> p, Num ax, Num az, Num ideal, Bool through, Num cone);
  void pass(Ref<Ent> p, Num ax, Num az, Num pow, Str type, Str mod);
  Ref<AimPass> aimPass(Ref<Ent> p, Num ax, Num az, Num pow, Str type, Str mod);
  Num roomTo(Num x, Num z, Num dx, Num dz);
  Num rollT(Num d, Num v0, Num v1);
  Str passStyle(Ref<Ent> p, Num dir, Num far, Num ft);
  Num bendSide(Ref<Ent> p, Num dx, Num dz, Num d);
  void passTo(Ref<Ent> p, Ref<Ent> m, Str type, Num ax, Num az, Num ideal, Bool free, Str mod, Ref<PassTo> spot);
  Ref<PassTo> throughSpot(Ref<Ent> p, Ref<Ent> m, Num ax, Num az, Num ideal, Num mode);
  Ref<ThruTry> thruTry(Num ux, Num uz, Num d, Num v0, Num kind, Num wy, Arr<Ref<Ent>> foes);
  Num chipTime(Num d);
  Ref<AimThrough> aimThrough(Ref<Ent> p, Num ax, Num az, Num pow, Num ideal, Num mode);
  void thruRun(Ref<Ent> m, Num x, Num z, Num t);
  void thruMark(Ref<Ent> m, Num x, Num z);
  Bool thru();
  Ref<Ent> meetThru(Ref<Ent> p);
  void chaseThru(Ref<Ent> p, Num top);
  Bool letRun(Ref<Ent> p);
  Bool coverThru(Ref<Ent> p, Num top, Bool first);
  void shield(Ref<Ent> p, Ref<Ent> o, Num d);
  Arr<Num> skillBall(Ref<Ent> p, Num k, Num w);
  Num pickSkill(Ref<Ent> p, Num rel, Num d, Bool flick);
  void skill(Ref<Ent> p, Num x, Num z, Str mod);
  void shoot(Ref<Ent> p, Num pow, Num az, Str kind, Str mod, Num aim);
  Num offBal(Ref<Ent> p, Str kind);
  Num xg(Ref<Ent> p);
  Ref<ShotPlan> shotPlan(Ref<Ent> p);
  void header(Ref<Ent> p);
  Ref<Ent> headTo(Ref<Ent> p);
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
  Num diveLook(Ref<Ent> p, Num mv, Num az, Num y, Num t);
  void dive(Ref<Ent> p, Num dz, Num y, Num t);
  void squirm(Ref<Ent> p, Num dz, Num v);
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
  template <class Fn_>
  void each(Fn_ f_) {
    f_("human", human);
    f_("half", half);
    f_("t", t);
    f_("added", added);
    f_("lost", lost);
    f_("has", has);
    f_("hasT", hasT);
    f_("pathAge", pathAge);
    f_("tick", tick);
    f_("st", st);
    f_("first", first);
    f_("excite", excite);
    f_("flip", flip);
    f_("online", online);
    f_("turn", turn);
    f_("revT", revT);
    f_("two", two);
    f_("cut", cut);
    f_("state", state);
  }
};
struct MotionDB : Obj {
  Bool ok;
  Arr<int16_t> v;
  Num W = NaN_, n = NaN_, fps = NaN_, nb = NaN_, best = NaN_, cost = NaN_, last = NaN_, seen = NaN_;
  Arr<Ref<Clip>> clips;
  Arr<int32_t> end, beg;
  Arr<uint8_t> can;
  Arr<float> F, lo, hi;
  static Ref<MotionDB> make(Str js, Arr<int16_t> v0) {
    auto o = mk<MotionDB>();
    o->ctor(js, v0);
    return o;
  }
  void ctor(Str js, Arr<int16_t> v0);
  Num dist(Num j, Arr<Num> q);
  Num pick(Arr<Num> q, Num skip, Num max);
  Arr<Num> pose(Num f, Num mir, Arr<Num> o);
  Arr<Num> vel(Num f, Num mir, Arr<Num> o);
  Num con(Num f, Num mir, Num s);
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("ok", ok);
    f_("v", v);
    f_("W", W);
    f_("n", n);
    f_("fps", fps);
    f_("nb", nb);
    f_("best", best);
    f_("cost", cost);
    f_("last", last);
    f_("seen", seen);
    f_("clips", clips);
    f_("end", end);
    f_("beg", beg);
    f_("can", can);
    f_("F", F);
    f_("lo", lo);
    f_("hi", hi);
  }
};
struct Skeleton : Obj {
  Arr<Num> par;
  Arr<Arr<Num>> off, R, P, bR, bP;
  Arr<Str> names;
  Dict<Num> ix;
  Arr<Tup<Num, Arr<Num>, Num>> cp;
  static Ref<Skeleton> make(Ref<LoadBody> h) {
    auto o = mk<Skeleton>();
    o->ctor(h);
    return o;
  }
  void ctor(Ref<LoadBody> h);
  Num solve(Arr<Num> p, Num yaw, Num scale);
};
struct Animator : Obj {
  Ref<Skeleton> sk;
  Dict<Ref<CapAct>> mv;
  Arr<Ref<Plant>> g, bg;
  Dict<Ref<CapAct2>> act;
  Num bq = NaN_, own = NaN_, calm = NaN_, gph = NaN_, scan = NaN_, gy = NaN_;
  Ref<Lay> lay;
  Arr<Ref<MmWish>> st;
  Arr<Num> a, b, c0, q, tv, idf;
  Ref<Ent> ball;
  Ref<MotionDB> mm;
  Bool lock;
  Arr<uint8_t> hot;
  Arr<Arr<Arr<Num>>> gf;
  static Ref<Animator> make(Ref<LoadBody> h) {
    auto o = mk<Animator>();
    o->ctor(h);
    return o;
  }
  void ctor(Ref<LoadBody> h);
  Num gaitCost(Ref<MmWish> S, Arr<Num> q, Num v, Num leg, Num back, Bool own);
  void match(Num i, Ref<MmWish2> s, Ref<MmWish> S, Num dt, Num sp, Num leg, Num back, Bool own, Num jump);
  void toeq(Ref<MmWish> S, Arr<Num> q);
  void feet(Ref<MmWish> S, Ref<MmWish2> s, Num y, Num scale, Num dt, Num jump, Num cL, Num cR, Num au);
  Arr<Ref<Plant>> burst(Dict<Ref<CapAct>> mv, Num n);
  void plant(Ref<Plant> c, Ref<GAITST> g, Num n);
  Num gait(Num sp, Num ph, Arr<Num> o);
  void push(Ref<MmWish> S, Ref<MmWish2> s, Arr<Num> o, Num yaw, Num scale, Bool end);
  void reach(Ref<MmWish> S, Arr<Num> o, Num yaw, Str h, Num X, Num Y, Num Z, Num q, Arr<Num> cap);
  void gloves(Ref<MmWish> S, Ref<MmWish2> s, Arr<Num> o, Num yaw, Num scale, Num dt, Str name);
  void grip(Ref<MmWish2> s, Arr<Num> o, Num yaw, Num py, Num scale);
  void nearHip(Arr<Num> o, Arr<Num> r);
  void armTo(Arr<Num> o, Num yaw, Str h, Num X, Num Y, Num Z, Num q);
  void legTo(Ref<MmWish> S, Ref<MmWish2> s, Arr<Num> o, Num yaw, Num scale, Num dt, Str name, Bool own);
  void meet(Ref<MmWish> S, Ref<MmWish2> s, Arr<Num> o, Num yaw, Num scale, Num dt, Str name, Bool own);
  Num pivot(Num i, Ref<MmWish2> s, Ref<MmWish> S, Num dt, Num jump);
  Num pose(Num i, Ref<MmWish2> s, Num time, Num scale);
};
struct Ev : Obj {
  Bool e_soloEnd, down, quick, win, fail;
  Num e_added = NaN_, e_whistle = NaN_, e_half = NaN_, e_bounce = NaN_, e_bump = NaN_, pow = NaN_, team = NaN_, z = NaN_, y = NaN_, sd = NaN_,
      vel = NaN_, lvl = NaN_, slot = NaN_, back = NaN_, n = NaN_;
  Ref<Ent> p, e_hop, q, e_bike, e_dive_head, e_half_volley, e_graze, e_touch, e_first, e_dash, e_quick, v, e_advBack, e_save, e_healed, e_clear,
      e_tackle, e_release, e_again, e_reflex, e_rush, e_punch, e_spill, e_catch, e_feet;
  Str e_restart, kind, type, out, e_drill, why, k;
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
  Ref<Drill2> drill;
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
  Ref<Sim2> sim;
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
struct UPRT : Obj {
  Num base = NaN_, acc = NaN_, brake = NaN_, jock = NaN_, ball = NaN_, k = NaN_;
};
struct DIPT : Obj {
  Num from = NaN_, k = NaN_, max = NaN_;
};
struct STEPT : Obj {
  Num h0 = NaN_, h1 = NaN_, v = NaN_, near = NaN_, reach = NaN_, gap = NaN_, up = NaN_, lift = NaN_, k = NaN_, solo = NaN_, ahead = NaN_, lead = NaN_;
};
struct BENDT : Obj {
  Num calm = NaN_, ready = NaN_, walk = NaN_, run = NaN_, cut = NaN_, k = NaN_;
};
struct MOODT : Obj {
  Num none = NaN_, joy = NaN_, shout = NaN_, effort = NaN_, sad = NaN_, wow = NaN_, angry = NaN_, tired = NaN_;
};
struct Sim : Obj {
  Arr<Ref<MmWish2>> vw;
  Num acc = NaN_, k = NaN_, n = NaN_;
  Ref<Match> m;
  Arr<Ref<TA>> A;
  Ref<Ba> ba;
  Ref<Ent> vb;
  Ref<Ent> view(Bool raw);
  Num run(Num h, Fun<Bool(Num)> each);
  void store();
  Ref<MmWish2> at(Ref<MmWish2> p);
};
struct Club : Obj {
  Arr<Ref<TraitsOf>> men, lot;
  Ref<Mk> mk_;
  Num v = NaN_, coins = NaN_, seed = NaN_, xp = NaN_, scout = NaN_, n = NaN_, day = NaN_;
  Arr<Num> line;
  Ref<NewLeague> lg;
  Ref<St> st;
  Str name, a, b, pat, reg;
  Arr<Ref<Hist>> hist;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("men", men);
    f_("lot", lot);
    f_("mk", mk_);
    f_("v", v);
    f_("coins", coins);
    f_("seed", seed);
    f_("xp", xp);
    f_("scout", scout);
    f_("n", n);
    f_("day", day);
    f_("line", line);
    f_("lg", lg);
    f_("st", st);
    f_("name", name);
    f_("a", a);
    f_("b", b);
    f_("pat", pat);
    f_("reg", reg);
    f_("hist", hist);
  }
};
struct MatchCfg : Obj {
  Num human = NaN_, diff = NaN_, half = NaN_, assist = NaN_, side = NaN_, far = NaN_;
  Arr<Str> forms;
  Bool cup, shoot, two, lazy, solo, wet, hand, adv, injuries, coach;
  Fun<void(Str, Ref<Ev>)> on;
  Str asw, drill;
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
    drill = o.drill;
    solo = o.solo;
    wet = o.wet;
    hand = o.hand;
    adv = o.adv;
    side = o.side;
    far = o.far;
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
    if (!isU(o.drill)) drill = o.drill;
    if (!isU(o.solo)) solo = o.solo;
    if (!isU(o.wet)) wet = o.wet;
    if (!isU(o.hand)) hand = o.hand;
    if (!isU(o.adv)) adv = o.adv;
    if (!isU(o.side)) side = o.side;
    if (!isU(o.far)) far = o.far;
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
  Num id = NaN_, x = NaN_, z = NaN_, y = NaN_, vx = NaN_, vz = NaN_, vy = NaN_, i = NaN_, run = NaN_, rea = NaN_, team = NaN_, tx = NaN_, tz = NaN_,
      wl = NaN_, rot = NaN_, an = NaN_, sp = NaN_, at = NaN_, t = NaN_, mv = NaN_, side = NaN_, jolt = NaN_, jump = NaN_, str = NaN_, bal = NaN_,
      lean = NaN_, leanT = NaN_, call = NaN_, mark = NaN_, fit = NaN_, stam = NaN_, rushT = NaN_, roleT = NaN_, pullN = NaN_, pull = NaN_,
      tapT = NaN_, lowHit = NaN_, lowAt = NaN_, tripAt = NaN_, gd = NaN_, gk = NaN_, late = NaN_, lastTeam = NaN_, dri = NaN_, pas = NaN_,
      puff = NaN_, yel = NaN_, pace = NaN_, sho = NaN_, hurt = NaN_, ws = NaN_, wx = NaN_, wz = NaN_, hand = NaN_, spr = NaN_, mass = NaN_,
      agg = NaN_, shield = NaN_, stun = NaN_, pullF = NaN_, slow = NaN_, foot = NaN_, cd = NaN_, dash = NaN_, face = NaN_, qx = NaN_, qz = NaN_,
      skillCd = NaN_, boost = NaN_, dashCd = NaN_, tkCd = NaN_, cutCd = NaN_, acc = NaN_, pl0 = NaN_, tu = NaN_, ph = NaN_, faceT = NaN_, sta = NaN_,
      lowT = NaN_, bk = NaN_, dh = NaN_, pos = NaN_, tried = NaN_, tall = NaN_, awr = NaN_, blk = NaN_, nut = NaN_, grz = NaN_, holdT = NaN_,
      kd = NaN_, got = NaN_, flow = NaN_, tf = NaN_, com = NaN_, wf = NaN_, think = NaN_, keep = NaN_, hold = NaN_, safe = NaN_, dd = NaN_,
      stp = NaN_, taps = NaN_, ts = NaN_, sway = NaN_, swA = NaN_, wy = NaN_, knuck = NaN_, knuck2 = NaN_, kick = NaN_, reb = NaN_, bt = NaN_,
      t0 = NaN_, isShot = NaN_, thK = NaN_, duel = NaN_, thk = NaN_, who = NaN_, num = NaN_, def = NaN_, vis = NaN_, win = NaN_, tv = NaN_,
      setT = NaN_, stretch = NaN_, netK = NaN_, hurtT = NaN_, soonT = NaN_, util = NaN_, sx = NaN_, sz = NaN_, wait = NaN_, shAt = NaN_, sh0 = NaN_,
      fake = NaN_, slack = NaN_, cov = NaN_, cross = NaN_, thX = NaN_, thZ = NaN_, combo = NaN_, sa = NaN_, hopT = NaN_, react = NaN_,
      reactKick = NaN_, reflex = NaN_, fell = NaN_, aim = NaN_;
  Ref<Ent> owner, passBy, last, target, assist, thR, touchBy, mp, gave, cue;
  Bool off, wall, sent, ref, look, feet, slid, wound, hands, weak, inNet, shotOn, wset, gone, rest;
  Str ln, role, runK, kind, sty, name, act, last_pass, last_skill, mod, how;
  Arr<Num> base, runTo;
  Ref<Tk> tk;
  Ref<Wind> wind;
  Ref<NextSkill> nextSkill;
  Ref<Emo> emo;
  Ref<Eye> eye;
  SetK<Num> flags;
  Ref<Cush> cush;
  Ref<Dive> dive;
  Ref<Rel> rel;
  Ref<Soon> roll;
  Ref<Vol> vol;
  Ref<Touch> touch;
  Ref<Rolls> tch;
  Ref<Fst> fst;
  Ref<Cat> cat_;
  Ref<Grab> grab;
  Ref<SafeG> safeG;
  Ref<TraitsOf> man;
  Ref<FaceOf> look3;
  Ref<Hit> hit;
  void copy(const Ent& o) {
    id = o.id;
    x = o.x;
    z = o.z;
    y = o.y;
    owner = o.owner;
    vx = o.vx;
    vz = o.vz;
    vy = o.vy;
    off = o.off;
    i = o.i;
    run = o.run;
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
    rushT = o.rushT;
    roleT = o.roleT;
    pullN = o.pullN;
    pull = o.pull;
    tapT = o.tapT;
    lowHit = o.lowHit;
    lowAt = o.lowAt;
    tripAt = o.tripAt;
    sent = o.sent;
    gd = o.gd;
    emo = o.emo;
    ref = o.ref;
    gk = o.gk;
    late = o.late;
    eye = o.eye;
    kind = o.kind;
    passBy = o.passBy;
    flags = o.flags;
    last = o.last;
    lastTeam = o.lastTeam;
    target = o.target;
    dri = o.dri;
    pas = o.pas;
    puff = o.puff;
    yel = o.yel;
    pace = o.pace;
    sho = o.sho;
    hurt = o.hurt;
    ws = o.ws;
    wx = o.wx;
    wz = o.wz;
    cush = o.cush;
    hand = o.hand;
    look = o.look;
    spr = o.spr;
    mass = o.mass;
    agg = o.agg;
    shield = o.shield;
    stun = o.stun;
    pullF = o.pullF;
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
    roll = o.roll;
    acc = o.acc;
    pl0 = o.pl0;
    tu = o.tu;
    ph = o.ph;
    faceT = o.faceT;
    sta = o.sta;
    slid = o.slid;
    lowT = o.lowT;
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
    grz = o.grz;
    hands = o.hands;
    holdT = o.holdT;
    sty = o.sty;
    kd = o.kd;
    got = o.got;
    flow = o.flow;
    weak = o.weak;
    tf = o.tf;
    com = o.com;
    wf = o.wf;
    touch = o.touch;
    tch = o.tch;
    fst = o.fst;
    cat_ = o.cat_;
    think = o.think;
    keep = o.keep;
    hold = o.hold;
    safe = o.safe;
    dd = o.dd;
    stp = o.stp;
    taps = o.taps;
    grab = o.grab;
    ts = o.ts;
    sway = o.sway;
    swA = o.swA;
    wy = o.wy;
    knuck = o.knuck;
    knuck2 = o.knuck2;
    kick = o.kick;
    inNet = o.inNet;
    reb = o.reb;
    bt = o.bt;
    t0 = o.t0;
    isShot = o.isShot;
    safeG = o.safeG;
    shotOn = o.shotOn;
    thK = o.thK;
    thR = o.thR;
    touchBy = o.touchBy;
    duel = o.duel;
    thk = o.thk;
    mp = o.mp;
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
    stretch = o.stretch;
    netK = o.netK;
    hurtT = o.hurtT;
    gone = o.gone;
    soonT = o.soonT;
    gave = o.gave;
    cue = o.cue;
    act = o.act;
    util = o.util;
    sx = o.sx;
    sz = o.sz;
    wait = o.wait;
    shAt = o.shAt;
    sh0 = o.sh0;
    fake = o.fake;
    slack = o.slack;
    rest = o.rest;
    cov = o.cov;
    cross = o.cross;
    last_pass = o.last_pass;
    thX = o.thX;
    thZ = o.thZ;
    combo = o.combo;
    last_skill = o.last_skill;
    hit = o.hit;
    mod = o.mod;
    sa = o.sa;
    hopT = o.hopT;
    react = o.react;
    reactKick = o.reactKick;
    reflex = o.reflex;
    fell = o.fell;
    how = o.how;
    aim = o.aim;
  }
  void merge(const Ent& o) {
    if (!isU(o.id)) id = o.id;
    if (!isU(o.x)) x = o.x;
    if (!isU(o.z)) z = o.z;
    if (!isU(o.y)) y = o.y;
    if (!isU(o.owner)) owner = o.owner;
    if (!isU(o.vx)) vx = o.vx;
    if (!isU(o.vz)) vz = o.vz;
    if (!isU(o.vy)) vy = o.vy;
    if (!isU(o.off)) off = o.off;
    if (!isU(o.i)) i = o.i;
    if (!isU(o.run)) run = o.run;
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
    if (!isU(o.rushT)) rushT = o.rushT;
    if (!isU(o.roleT)) roleT = o.roleT;
    if (!isU(o.pullN)) pullN = o.pullN;
    if (!isU(o.pull)) pull = o.pull;
    if (!isU(o.tapT)) tapT = o.tapT;
    if (!isU(o.lowHit)) lowHit = o.lowHit;
    if (!isU(o.lowAt)) lowAt = o.lowAt;
    if (!isU(o.tripAt)) tripAt = o.tripAt;
    if (!isU(o.sent)) sent = o.sent;
    if (!isU(o.gd)) gd = o.gd;
    if (!isU(o.emo)) emo = o.emo;
    if (!isU(o.ref)) ref = o.ref;
    if (!isU(o.gk)) gk = o.gk;
    if (!isU(o.late)) late = o.late;
    if (!isU(o.eye)) eye = o.eye;
    if (!isU(o.kind)) kind = o.kind;
    if (!isU(o.passBy)) passBy = o.passBy;
    if (!isU(o.flags)) flags = o.flags;
    if (!isU(o.last)) last = o.last;
    if (!isU(o.lastTeam)) lastTeam = o.lastTeam;
    if (!isU(o.target)) target = o.target;
    if (!isU(o.dri)) dri = o.dri;
    if (!isU(o.pas)) pas = o.pas;
    if (!isU(o.puff)) puff = o.puff;
    if (!isU(o.yel)) yel = o.yel;
    if (!isU(o.pace)) pace = o.pace;
    if (!isU(o.sho)) sho = o.sho;
    if (!isU(o.hurt)) hurt = o.hurt;
    if (!isU(o.ws)) ws = o.ws;
    if (!isU(o.wx)) wx = o.wx;
    if (!isU(o.wz)) wz = o.wz;
    if (!isU(o.cush)) cush = o.cush;
    if (!isU(o.hand)) hand = o.hand;
    if (!isU(o.look)) look = o.look;
    if (!isU(o.spr)) spr = o.spr;
    if (!isU(o.mass)) mass = o.mass;
    if (!isU(o.agg)) agg = o.agg;
    if (!isU(o.shield)) shield = o.shield;
    if (!isU(o.stun)) stun = o.stun;
    if (!isU(o.pullF)) pullF = o.pullF;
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
    if (!isU(o.roll)) roll = o.roll;
    if (!isU(o.acc)) acc = o.acc;
    if (!isU(o.pl0)) pl0 = o.pl0;
    if (!isU(o.tu)) tu = o.tu;
    if (!isU(o.ph)) ph = o.ph;
    if (!isU(o.faceT)) faceT = o.faceT;
    if (!isU(o.sta)) sta = o.sta;
    if (!isU(o.slid)) slid = o.slid;
    if (!isU(o.lowT)) lowT = o.lowT;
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
    if (!isU(o.grz)) grz = o.grz;
    if (!isU(o.hands)) hands = o.hands;
    if (!isU(o.holdT)) holdT = o.holdT;
    if (!isU(o.sty)) sty = o.sty;
    if (!isU(o.kd)) kd = o.kd;
    if (!isU(o.got)) got = o.got;
    if (!isU(o.flow)) flow = o.flow;
    if (!isU(o.weak)) weak = o.weak;
    if (!isU(o.tf)) tf = o.tf;
    if (!isU(o.com)) com = o.com;
    if (!isU(o.wf)) wf = o.wf;
    if (!isU(o.touch)) touch = o.touch;
    if (!isU(o.tch)) tch = o.tch;
    if (!isU(o.fst)) fst = o.fst;
    if (!isU(o.cat_)) cat_ = o.cat_;
    if (!isU(o.think)) think = o.think;
    if (!isU(o.keep)) keep = o.keep;
    if (!isU(o.hold)) hold = o.hold;
    if (!isU(o.safe)) safe = o.safe;
    if (!isU(o.dd)) dd = o.dd;
    if (!isU(o.stp)) stp = o.stp;
    if (!isU(o.taps)) taps = o.taps;
    if (!isU(o.grab)) grab = o.grab;
    if (!isU(o.ts)) ts = o.ts;
    if (!isU(o.sway)) sway = o.sway;
    if (!isU(o.swA)) swA = o.swA;
    if (!isU(o.wy)) wy = o.wy;
    if (!isU(o.knuck)) knuck = o.knuck;
    if (!isU(o.knuck2)) knuck2 = o.knuck2;
    if (!isU(o.kick)) kick = o.kick;
    if (!isU(o.inNet)) inNet = o.inNet;
    if (!isU(o.reb)) reb = o.reb;
    if (!isU(o.bt)) bt = o.bt;
    if (!isU(o.t0)) t0 = o.t0;
    if (!isU(o.isShot)) isShot = o.isShot;
    if (!isU(o.safeG)) safeG = o.safeG;
    if (!isU(o.shotOn)) shotOn = o.shotOn;
    if (!isU(o.thK)) thK = o.thK;
    if (!isU(o.thR)) thR = o.thR;
    if (!isU(o.touchBy)) touchBy = o.touchBy;
    if (!isU(o.duel)) duel = o.duel;
    if (!isU(o.thk)) thk = o.thk;
    if (!isU(o.mp)) mp = o.mp;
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
    if (!isU(o.stretch)) stretch = o.stretch;
    if (!isU(o.netK)) netK = o.netK;
    if (!isU(o.hurtT)) hurtT = o.hurtT;
    if (!isU(o.gone)) gone = o.gone;
    if (!isU(o.soonT)) soonT = o.soonT;
    if (!isU(o.gave)) gave = o.gave;
    if (!isU(o.cue)) cue = o.cue;
    if (!isU(o.act)) act = o.act;
    if (!isU(o.util)) util = o.util;
    if (!isU(o.sx)) sx = o.sx;
    if (!isU(o.sz)) sz = o.sz;
    if (!isU(o.wait)) wait = o.wait;
    if (!isU(o.shAt)) shAt = o.shAt;
    if (!isU(o.sh0)) sh0 = o.sh0;
    if (!isU(o.fake)) fake = o.fake;
    if (!isU(o.slack)) slack = o.slack;
    if (!isU(o.rest)) rest = o.rest;
    if (!isU(o.cov)) cov = o.cov;
    if (!isU(o.cross)) cross = o.cross;
    if (!isU(o.last_pass)) last_pass = o.last_pass;
    if (!isU(o.thX)) thX = o.thX;
    if (!isU(o.thZ)) thZ = o.thZ;
    if (!isU(o.combo)) combo = o.combo;
    if (!isU(o.last_skill)) last_skill = o.last_skill;
    if (!isU(o.hit)) hit = o.hit;
    if (!isU(o.mod)) mod = o.mod;
    if (!isU(o.sa)) sa = o.sa;
    if (!isU(o.hopT)) hopT = o.hopT;
    if (!isU(o.react)) react = o.react;
    if (!isU(o.reactKick)) reactKick = o.reactKick;
    if (!isU(o.reflex)) reflex = o.reflex;
    if (!isU(o.fell)) fell = o.fell;
    if (!isU(o.how)) how = o.how;
    if (!isU(o.aim)) aim = o.aim;
  }
  template <class Fn_>
  void each(Fn_ f_) {
    f_("id", id);
    f_("x", x);
    f_("z", z);
    f_("y", y);
    f_("vx", vx);
    f_("vz", vz);
    f_("vy", vy);
    f_("i", i);
    f_("run", run);
    f_("rea", rea);
    f_("team", team);
    f_("tx", tx);
    f_("tz", tz);
    f_("wl", wl);
    f_("rot", rot);
    f_("an", an);
    f_("sp", sp);
    f_("at", at);
    f_("t", t);
    f_("mv", mv);
    f_("side", side);
    f_("jolt", jolt);
    f_("jump", jump);
    f_("str", str);
    f_("bal", bal);
    f_("lean", lean);
    f_("leanT", leanT);
    f_("call", call);
    f_("mark", mark);
    f_("fit", fit);
    f_("stam", stam);
    f_("rushT", rushT);
    f_("roleT", roleT);
    f_("pullN", pullN);
    f_("pull", pull);
    f_("tapT", tapT);
    f_("lowHit", lowHit);
    f_("lowAt", lowAt);
    f_("tripAt", tripAt);
    f_("gd", gd);
    f_("gk", gk);
    f_("late", late);
    f_("lastTeam", lastTeam);
    f_("dri", dri);
    f_("pas", pas);
    f_("puff", puff);
    f_("yel", yel);
    f_("pace", pace);
    f_("sho", sho);
    f_("hurt", hurt);
    f_("ws", ws);
    f_("wx", wx);
    f_("wz", wz);
    f_("hand", hand);
    f_("spr", spr);
    f_("mass", mass);
    f_("agg", agg);
    f_("shield", shield);
    f_("stun", stun);
    f_("pullF", pullF);
    f_("slow", slow);
    f_("foot", foot);
    f_("cd", cd);
    f_("dash", dash);
    f_("face", face);
    f_("qx", qx);
    f_("qz", qz);
    f_("skillCd", skillCd);
    f_("boost", boost);
    f_("dashCd", dashCd);
    f_("tkCd", tkCd);
    f_("cutCd", cutCd);
    f_("acc", acc);
    f_("pl0", pl0);
    f_("tu", tu);
    f_("ph", ph);
    f_("faceT", faceT);
    f_("sta", sta);
    f_("lowT", lowT);
    f_("bk", bk);
    f_("dh", dh);
    f_("pos", pos);
    f_("tried", tried);
    f_("tall", tall);
    f_("awr", awr);
    f_("blk", blk);
    f_("nut", nut);
    f_("grz", grz);
    f_("holdT", holdT);
    f_("kd", kd);
    f_("got", got);
    f_("flow", flow);
    f_("tf", tf);
    f_("com", com);
    f_("wf", wf);
    f_("think", think);
    f_("keep", keep);
    f_("hold", hold);
    f_("safe", safe);
    f_("dd", dd);
    f_("stp", stp);
    f_("taps", taps);
    f_("ts", ts);
    f_("sway", sway);
    f_("swA", swA);
    f_("wy", wy);
    f_("knuck", knuck);
    f_("knuck2", knuck2);
    f_("kick", kick);
    f_("reb", reb);
    f_("bt", bt);
    f_("t0", t0);
    f_("isShot", isShot);
    f_("thK", thK);
    f_("duel", duel);
    f_("thk", thk);
    f_("who", who);
    f_("num", num);
    f_("def", def);
    f_("vis", vis);
    f_("win", win);
    f_("tv", tv);
    f_("setT", setT);
    f_("stretch", stretch);
    f_("netK", netK);
    f_("hurtT", hurtT);
    f_("soonT", soonT);
    f_("util", util);
    f_("sx", sx);
    f_("sz", sz);
    f_("wait", wait);
    f_("shAt", shAt);
    f_("sh0", sh0);
    f_("fake", fake);
    f_("slack", slack);
    f_("cov", cov);
    f_("cross", cross);
    f_("thX", thX);
    f_("thZ", thZ);
    f_("combo", combo);
    f_("sa", sa);
    f_("hopT", hopT);
    f_("react", react);
    f_("reactKick", reactKick);
    f_("reflex", reflex);
    f_("fell", fell);
    f_("aim", aim);
    f_("off", off);
    f_("wall", wall);
    f_("sent", sent);
    f_("ref", ref);
    f_("look", look);
    f_("feet", feet);
    f_("slid", slid);
    f_("wound", wound);
    f_("hands", hands);
    f_("weak", weak);
    f_("inNet", inNet);
    f_("shotOn", shotOn);
    f_("wset", wset);
    f_("gone", gone);
    f_("rest", rest);
    f_("ln", ln);
    f_("role", role);
    f_("runK", runK);
    f_("kind", kind);
    f_("sty", sty);
    f_("name", name);
    f_("act", act);
    f_("last_pass", last_pass);
    f_("last_skill", last_skill);
    f_("mod", mod);
    f_("how", how);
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
  template <class Fn_>
  void each(Fn_ f_) {
    f_("s", s);
    f_("prev", prev);
    f_("how", how);
    f_("since", since);
    f_("team", team);
    f_("t", t);
    f_("at", at);
    f_("seq", seq);
    f_("gap", gap);
    f_("air", air);
    f_("free", free);
    f_("ready", ready);
  }
};
struct SetPiece : Obj {
  Ref<Ent> taker;
  Str type;
  Num aim = NaN_, team = NaN_, wait = NaN_, x0 = NaN_;
  Bool quick;
  Arr<Tup<Ref<Ent>, Num, Num>> re;
  Ref<Go> go;
  template <class Fn_>
  void each(Fn_ f_) {
    f_("type", type);
    f_("aim", aim);
    f_("team", team);
    f_("wait", wait);
    f_("x0", x0);
    f_("quick", quick);
  }
};
struct Pens : Obj {
  Bool over;
  Num win = NaN_, turn = NaN_;
  Arr<Arr<Num>> r;
  Arr<Num> n, s;
};
struct Drill : Obj {
  Num team = NaN_, n = NaN_, ok = NaN_, run = NaN_, best = NaN_, t = NaN_, lost = NaN_;
  Str kind, res;
  Bool win;
};
struct Pend : Obj {
  Str type, card;
  Ref<Ent> p, by;
  Bool slow, hurt, want, quick;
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
  template <class Fn_>
  void each(Fn_ f_) {
    f_("team", team);
    f_("s", s);
    f_("t", t);
    f_("az", az);
    f_("ay", ay);
    f_("wait", wait);
    f_("pow", pow);
    f_("dz", dz);
    f_("so", so);
    f_("human", human);
    f_("keep", keep);
    f_("tested", tested);
    f_("ph", ph);
    f_("res", res);
    f_("mod", mod);
  }
};
struct Lay : Obj {
  Arr<Num> brake, start, turnL, turnR, guard, drib;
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
  void copy(const Nation& o) {
    id = o.id;
    n = o.n;
    att = o.att;
    mid = o.mid;
    def = o.def;
    r = o.r;
    home = o.home;
    away = o.away;
    squad = o.squad;
  }
  void merge(const Nation& o) {
    if (!isU(o.id)) id = o.id;
    if (!isU(o.n)) n = o.n;
    if (!isU(o.att)) att = o.att;
    if (!isU(o.mid)) mid = o.mid;
    if (!isU(o.def)) def = o.def;
    if (!isU(o.r)) r = o.r;
    if (!isU(o.home)) home = o.home;
    if (!isU(o.away)) away = o.away;
    if (!isU(o.squad)) squad = o.squad;
  }
};
struct Ball : Obj {
  Ref<Pass> pass;
  Ref<Thru> thru;
  Ref<Shot> shot;
  Ref<Cross> cross;
  Ref<Clear> clear;
  Ref<Net> net;
  Ref<Decide> decide;
};
struct Duel : Obj {
  Num patient = NaN_, stand = NaN_, slide = NaN_, rate = NaN_, readUser = NaN_, rateUser = NaN_, ratePress = NaN_, rateJockey = NaN_;
  Ref<Instinct> instinct;
  Ref<Tight> tight;
  Ref<Weights> weights;
  Ref<Contain> contain;
  Ref<Front> front;
  Ref<Foul> foul;
  Ref<Shoulder> shoulder;
  Ref<Battle> battle;
  Ref<Pull> pull;
  Ref<Stumble> stumble;
  Ref<Lunge> lunge;
  Ref<Brave> brave;
  Ref<Air> air;
  Ref<Rise> rise;
};
struct Keeper : Obj {
  Num react = NaN_, reactRange = NaN_, reactSkill = NaN_, see = NaN_, screen = NaN_, skill = NaN_, throw_ = NaN_, inside = NaN_, gather = NaN_,
      safe = NaN_;
  Ref<Dive2> dive;
  Ref<Look> look;
  Ref<Reach> reach;
  Ref<Save> save;
  Ref<Touch2> touch;
  Ref<Out> out;
  Ref<Back> back;
  Ref<Feet> feet;
  Ref<Again> again;
  Ref<Sweep> sweep;
  Ref<Reflex> reflex;
  Ref<Cross2> cross;
  Arr<Num> hold;
  Ref<Grip> grip;
  Ref<Block> block;
  Ref<Parry> parry;
};
struct Player : Obj {
  Ref<Speed> speed;
  Ref<Accel> accel;
  Ref<Fatigue> fatigue;
  Ref<Puff> puff;
  Ref<Air2> air;
  Ref<Brake> brake;
  Ref<Turn> turn;
  Ref<Reaction> reaction;
  Ref<Control> control;
  Ref<Dribble> dribble;
  Ref<Contact> contact;
  Ref<Touch3> touch;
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
  Ref<Throw> throw_;
  Ref<Quick> quick;
  Ref<Injury> injury;
};
struct Team : Obj {
  Ref<Crowd> crowd;
  Ref<Chase> chase;
  Ref<Press> press;
  Ref<Line> line;
  Ref<Adapt> adapt;
  Ref<Support> support;
  Ref<Mark> mark;
  Ref<Runs> runs;
  Ref<Rest> rest;
  Ref<Effort> effort;
  Ref<Orders> orders;
  Ref<Situation2> situation;
  Dict<Ref<Styles>> styles;
};
struct Drill2 : Obj {
  Num after = NaN_, limit = NaN_, lost = NaN_, away = NaN_;
  Ref<Free> free;
  Ref<OpenDrill> duel, dribble;
};
struct StepBall : Obj {
  Fun<void()> bounce;
  Fun<Num(Num)> sub;
};
struct TraitsOf : Obj {
  Num ovr = NaN_, id = NaN_, age = NaN_, pot = NaN_, lv = NaN_, xp = NaN_, app = NaN_, g = NaN_, a = NaN_, num = NaN_;
  Str ln, reg, name;
  Ref<FaceOf> look;
  Dict<Num> ab, tr_;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("ovr", ovr);
    f_("id", id);
    f_("age", age);
    f_("pot", pot);
    f_("lv", lv);
    f_("xp", xp);
    f_("app", app);
    f_("g", g);
    f_("a", a);
    f_("num", num);
    f_("ln", ln);
    f_("reg", reg);
    f_("name", name);
    f_("look", look);
    f_("ab", ab);
    f_("tr", tr_);
  }
};
struct FaceOf : Obj {
  Bool dark;
  Num head = NaN_, tile = NaN_, eye = NaN_, style = NaN_, tone = NaN_, h = NaN_, build = NaN_;
  Arr<Num> id, beard;
  Str skin, hair, boot;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("dark", dark);
    f_("head", head);
    f_("tile", tile);
    f_("eye", eye);
    f_("style", style);
    f_("tone", tone);
    f_("h", h);
    f_("build", build);
    f_("id", id);
    f_("beard", beard);
    f_("skin", skin);
    f_("hair", hair);
    f_("boot", boot);
  }
};
struct Sim2 : Obj {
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
struct GAITST : Obj {
  Num air = NaN_, len = NaN_, lean = NaN_, v = NaN_, a = NaN_, ab = NaN_, e = NaN_, e2 = NaN_, hy = NaN_, hz = NaN_, sl = NaN_, sy = NaN_, con = NaN_,
      mid = NaN_, bob = NaN_;
  Arr<Arr<Num>> f, k, n;
  void copy(const GAITST& o) {
    air = o.air;
    len = o.len;
    f = o.f;
    k = o.k;
    n = o.n;
    lean = o.lean;
    v = o.v;
    a = o.a;
    ab = o.ab;
    e = o.e;
    e2 = o.e2;
    hy = o.hy;
    hz = o.hz;
    sl = o.sl;
    sy = o.sy;
    con = o.con;
    mid = o.mid;
    bob = o.bob;
  }
  void merge(const GAITST& o) {
    if (!isU(o.air)) air = o.air;
    if (!isU(o.len)) len = o.len;
    if (!isU(o.f)) f = o.f;
    if (!isU(o.k)) k = o.k;
    if (!isU(o.n)) n = o.n;
    if (!isU(o.lean)) lean = o.lean;
    if (!isU(o.v)) v = o.v;
    if (!isU(o.a)) a = o.a;
    if (!isU(o.ab)) ab = o.ab;
    if (!isU(o.e)) e = o.e;
    if (!isU(o.e2)) e2 = o.e2;
    if (!isU(o.hy)) hy = o.hy;
    if (!isU(o.hz)) hz = o.hz;
    if (!isU(o.sl)) sl = o.sl;
    if (!isU(o.sy)) sy = o.sy;
    if (!isU(o.con)) con = o.con;
    if (!isU(o.mid)) mid = o.mid;
    if (!isU(o.bob)) bob = o.bob;
  }
};
struct ACTT : Obj {
  Arr<Tup<Num, Dict<Num>>> keys;
  Num upper = NaN_, loop = NaN_;
};
struct CapAct : Obj {
  Arr<Arr<Num>> T;
  Num fps = NaN_, loop = NaN_, lf = NaN_, pre = NaN_, full = NaN_, n = NaN_, off = NaN_, len = NaN_, cg = NaN_;
  Arr<Arr<Arr<Num>>> con;
  Arr<Num> yaw, mean;
  void copy(const CapAct& o) {
    T = o.T;
    fps = o.fps;
    loop = o.loop;
    lf = o.lf;
    con = o.con;
    pre = o.pre;
    yaw = o.yaw;
    full = o.full;
    mean = o.mean;
    n = o.n;
    off = o.off;
    len = o.len;
    cg = o.cg;
  }
  void merge(const CapAct& o) {
    if (!isU(o.T)) T = o.T;
    if (!isU(o.fps)) fps = o.fps;
    if (!isU(o.loop)) loop = o.loop;
    if (!isU(o.lf)) lf = o.lf;
    if (!isU(o.con)) con = o.con;
    if (!isU(o.pre)) pre = o.pre;
    if (!isU(o.yaw)) yaw = o.yaw;
    if (!isU(o.full)) full = o.full;
    if (!isU(o.mean)) mean = o.mean;
    if (!isU(o.n)) n = o.n;
    if (!isU(o.off)) off = o.off;
    if (!isU(o.len)) len = o.len;
    if (!isU(o.cg)) cg = o.cg;
  }
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("T", T);
    f_("fps", fps);
    f_("loop", loop);
    f_("lf", lf);
    f_("pre", pre);
    f_("full", full);
    f_("n", n);
    f_("off", off);
    f_("len", len);
    f_("cg", cg);
    f_("con", con);
    f_("yaw", yaw);
    f_("mean", mean);
  }
};
struct CapAct2 : Obj {
  Num len = NaN_, loop = NaN_, cap = NaN_, full = NaN_;
  Arr<Arr<Arr<Num>>> con;
  Arr<Num> yaw;
  SetK<Num> used;
  Fun<Arr<Num>(Num, Arr<Num>)> smp;
};
struct LoadBody : Obj {
  Ref<Rig> rig;
  Arr<Arr<Num>> bind;
  Dict<Ref<CapAct>> moves;
  Ref<MotionDB> motion;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("rig", rig);
    f_("bind", bind);
    f_("moves", moves);
    f_("motion", motion);
  }
};
struct MmWish : Obj {
  Num mf = NaN_, mm = NaN_, mt = NaN_, mc = NaN_, t = NaN_, ph = NaN_, sp = NaN_, vx = NaN_, vz = NaN_, ax = NaN_, az = NaN_, yaw = NaN_, y = NaN_,
      fy = NaN_, look = NaN_, lq = NaN_, ct = NaN_, ca = NaN_, cn = NaN_, cuw = NaN_, lp = NaN_, bm = NaN_, ex = NaN_, exo = NaN_, exv = NaN_,
      dr = NaN_, ask = NaN_, w = NaN_, yr = NaN_, mir = NaN_, x = NaN_, z = NaN_, ry = NaN_, gc2 = NaN_, gY = NaN_, pR = NaN_, pL = NaN_, rf = NaN_,
      rc = NaN_, sl = NaN_, gx = NaN_, gy2 = NaN_, gz = NaN_, gh = NaN_, gm = NaN_, gq = NaN_, gc = NaN_, gX = NaN_, gZ = NaN_, dt = NaN_, pvL = NaN_,
      pvR = NaN_, kl = NaN_, ks = NaN_, rk = NaN_, kr = NaN_, kx = NaN_, ky = NaN_, kz = NaN_, kt = NaN_, kf = NaN_, rt = NaN_, rx = NaN_, rz = NaN_,
      vl = NaN_, vf = NaN_, want = NaN_, cold = NaN_, me = NaN_, va = NaN_, vc = NaN_, back = NaN_, bk = NaN_, pw = NaN_, pt = NaN_, shf = NaN_,
      shp = NaN_, gkt = NaN_, bu = NaN_, jk = NaN_, rd = NaN_, io = NaN_, wt = NaN_, sd = NaN_, ln = NaN_, pul = NaN_, shd = NaN_, gs = NaN_,
      lm = NaN_, jmp = NaN_, fkt = NaN_, fka = NaN_, fkq = NaN_, gw = NaN_, glo = NaN_, gup = NaN_, gsd = NaN_, al = NaN_, at = NaN_, k0t = NaN_,
      k0 = NaN_, kd = NaN_, gd = NaN_, yo = NaN_, yk = NaN_, yl = NaN_, tw = NaN_;
  Arr<Num> tf, tv, tl, off, src, sv, ov, ld, rl, rv, rb, cl;
  Arr<Ref<Lk>> lk;
  Str key, dv, rh, kn, vb, vn, pn, k2, k0k;
  Arr<float> fc;
  Bool g2, gT;
};
struct MmWish2 : Obj {
  Num kd = NaN_, sp = NaN_, i = NaN_, dy = NaN_, dk = NaN_, ws = NaN_, wx = NaN_, wz = NaN_, x = NaN_, z = NaN_, an = NaN_, tf = NaN_, ph = NaN_,
      id = NaN_, mv = NaN_, at = NaN_, vx = NaN_, vz = NaN_, side = NaN_, cd = NaN_, dive = NaN_, stun = NaN_, rot = NaN_, hurt = NaN_, lean = NaN_,
      gd = NaN_, call = NaN_, team = NaN_, foot = NaN_;
  Ref<Soon> roll;
  Bool look, off, ref;
};
struct Ba : Obj {
  Num x = NaN_, y = NaN_, z = NaN_;
};
struct DIVT : Obj {
  Str n;
  Num s = NaN_, k = NaN_;
};
struct NewLeague : Obj {
  Arr<Ref<Points>> t;
  Num round = NaN_, div = NaN_, sea = NaN_;
  Arr<Num> clubs;
  Arr<Arr<Num>> last;
  Ref<Prev> prev;
  void copy(const NewLeague& o) {
    t = o.t;
    round = o.round;
    clubs = o.clubs;
    div = o.div;
    sea = o.sea;
    last = o.last;
    prev = o.prev;
  }
  void merge(const NewLeague& o) {
    if (!isU(o.t)) t = o.t;
    if (!isU(o.round)) round = o.round;
    if (!isU(o.clubs)) clubs = o.clubs;
    if (!isU(o.div)) div = o.div;
    if (!isU(o.sea)) sea = o.sea;
    if (!isU(o.last)) last = o.last;
    if (!isU(o.prev)) prev = o.prev;
  }
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("t", t);
    f_("round", round);
    f_("div", div);
    f_("sea", sea);
    f_("clubs", clubs);
    f_("last", last);
    f_("prev", prev);
  }
};
struct Points : Obj {
  Num i = NaN_, p = NaN_, f = NaN_, a = NaN_, w = NaN_, d = NaN_, l = NaN_;
  void copy(const Points& o) {
    i = o.i;
    p = o.p;
    f = o.f;
    a = o.a;
    w = o.w;
    d = o.d;
    l = o.l;
  }
  void merge(const Points& o) {
    if (!isU(o.i)) i = o.i;
    if (!isU(o.p)) p = o.p;
    if (!isU(o.f)) f = o.f;
    if (!isU(o.a)) a = o.a;
    if (!isU(o.w)) w = o.w;
    if (!isU(o.d)) d = o.d;
    if (!isU(o.l)) l = o.l;
  }
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("i", i);
    f_("p", p);
    f_("f", f);
    f_("a", a);
    f_("w", w);
    f_("d", d);
    f_("l", l);
  }
};
struct Mk : Obj {
  Arr<Ref<TraitsOf>> l;
  Str key;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("l", l);
    f_("key", key);
  }
};
struct St : Obj {
  Num p = NaN_, w = NaN_, d = NaN_, l = NaN_, f = NaN_, a = NaN_, cup = NaN_;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("p", p);
    f_("w", w);
    f_("d", d);
    f_("l", l);
    f_("f", f);
    f_("a", a);
    f_("cup", cup);
  }
};
struct Settle : Obj {
  Num my = NaN_, opp = NaN_, diff = NaN_;
  Str kind;
  Arr<Num> men, goals, assists;
  Bool quit;
};
struct Settle2 : Obj {
  Num coins = NaN_;
  Arr<Ref<TraitsOf>> up;
  Ref<End> end;
  Bool scout;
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
  Num t = NaN_, a = NaN_, d = NaN_, vy = NaN_;
  Str k;
};
struct Soon : Obj {
  Num due = NaN_, n = NaN_, t = NaN_, f = NaN_, s = NaN_, w = NaN_, a = NaN_, e = NaN_, k = NaN_;
};
struct OpenDrill : Obj {
  Arr<Num> x, men;
  Num z = NaN_, mates = NaN_, back = NaN_;
};
struct Situation : Obj {
  Str phase;
  Num mind = NaN_, lead = NaN_;
  Bool final;
};
struct Plan : Obj {
  Bool counter, keep, wings, final;
  Num mind = NaN_, width = NaN_, at = NaN_, hunt = NaN_, lead = NaN_, press = NaN_, line = NaN_, fwd = NaN_, runs = NaN_, long_ = NaN_, hold = NaN_,
      tight = NaN_;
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
  Num x = NaN_, z = NaN_, margin = NaN_, lane = NaN_, k = NaN_, arr = NaN_, wy = NaN_, v = NaN_, tr_ = NaN_, tb = NaN_;
};
struct ThruTry : Obj {
  Num t = NaN_, gap = NaN_, v = NaN_;
};
struct AimThrough : Obj {
  Ref<PassTo> spot;
  Ref<Ent> m;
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
  Num come = NaN_, t = NaN_, c = NaN_, w = NaN_;
  Fun<Num()> fn;
};
struct NextSkill : Obj {
  Num x = NaN_, z = NaN_;
  Str mod;
};
struct Emo : Obj {
  Num v = NaN_, t = NaN_;
};
struct Eye : Obj {
  Num z = NaN_, y = NaN_;
};
struct Cush : Obj {
  Num t = NaN_, vx = NaN_, vz = NaN_;
};
struct Dive : Obj {
  Num y = NaN_, ext = NaN_, k = NaN_;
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
struct Fst : Obj {
  Num t = NaN_, vx = NaN_, vz = NaN_;
};
struct Cat : Obj {
  Num t = NaN_, a = NaN_, e = NaN_, f = NaN_;
  Str how;
};
struct Grab : Obj {
  Num t = NaN_, y = NaN_, x = NaN_, z = NaN_;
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
  template <class Fn_>
  void each(Fn_ f_) {
    f_("L", L);
    f_("runT", runT);
    f_("lost", lost);
    f_("brain", brain);
    f_("seen", seen);
    f_("bias", bias);
    f_("star", star);
    f_("mode", mode);
    f_("trig", trig);
  }
};
struct Go : Obj {
  Num t = NaN_, dir = NaN_, mv = NaN_;
  Fun<Num()> fn;
};
struct Field : Obj {
  Arr<Ref<Ent>> of, list;
};
struct Clip : Obj {
  Num off = NaN_, n = NaN_;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("off", off);
    f_("n", n);
  }
};
struct Plant : Obj {
  Arr<Arr<Num>> fr;
  Arr<Num> y;
  Num air = NaN_, len = NaN_, con = NaN_;
};
struct Pass : Obj {
  Num oneTouch = NaN_, err = NaN_, max = NaN_, arrive = NaN_, free = NaN_, lag = NaN_, air = NaN_, through = NaN_, pressed = NaN_;
  Ref<Stay> stay;
  Ref<Inside> inside;
  Ref<Near> near;
  Ref<Weight> weight;
  Ref<Turn2> turn;
  Ref<Style> style;
};
struct Thru : Obj {
  Num tries = NaN_, look = NaN_, deep = NaN_, behind = NaN_, fast = NaN_, slow = NaN_, early = NaN_, curlMin = NaN_, curlSkill = NaN_, chipMin = NaN_,
      chipSkill = NaN_, curl = NaN_, wait = NaN_, away = NaN_, clear = NaN_, gap = NaN_, curlCost = NaN_, chipCost = NaN_, sweep = NaN_, flee = NaN_,
      keep = NaN_, land = NaN_, bounce = NaN_, back = NaN_, over = NaN_, react = NaN_, air = NaN_, up = NaN_, soon = NaN_, save = NaN_, edge = NaN_,
      out = NaN_, turn = NaN_, idle = NaN_, safe = NaN_, risk = NaN_, grab = NaN_, jog = NaN_, hold = NaN_, reach = NaN_, let = NaN_, near = NaN_,
      goal = NaN_, flow = NaN_, body = NaN_, cueWorth = NaN_;
  Arr<Num> cue;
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
  Num back = NaN_, air = NaN_, curl = NaN_, wide = NaN_, deep = NaN_, low = NaN_;
};
struct Clear : Obj {
  Num min = NaN_, max = NaN_, t = NaN_, near = NaN_;
};
struct Net : Obj {
  Num depth = NaN_, give = NaN_, stiff = NaN_, damp = NaN_, back = NaN_, slow = NaN_, rub = NaN_, max = NaN_;
};
struct Decide : Obj {
  Num shot = NaN_, far = NaN_, farCost = NaN_, pass = NaN_, risk = NaN_, swap = NaN_, giveGo = NaN_, noise = NaN_, min = NaN_, face = NaN_,
      keep = NaN_, early = NaN_;
  Ref<Trust> trust;
  Ref<Rush> rush;
  Ref<Soon2> soon;
};
struct Instinct : Obj {
  Num t = NaN_, body = NaN_, late = NaN_;
};
struct Tight : Obj {
  Num gap = NaN_, k = NaN_, min = NaN_, max = NaN_;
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
  Num win = NaN_, reach = NaN_, from = NaN_, ball = NaN_, push = NaN_, str = NaN_, bal = NaN_, mass = NaN_, stam = NaN_, owner = NaN_, slow = NaN_,
      jolt = NaN_;
};
struct Pull : Obj {
  Num from = NaN_, rate = NaN_, t = NaN_, rest = NaN_, hold = NaN_, foul = NaN_;
};
struct Stumble : Obj {
  Num min = NaN_, fall = NaN_, bal = NaN_, stun = NaN_;
};
struct Lunge : Obj {
  Num keep = NaN_, acc = NaN_;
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
struct Look : Obj {
  Num low = NaN_, high = NaN_, top = NaN_, palm = NaN_, near = NaN_, late = NaN_, wide = NaN_;
};
struct Reach : Obj {
  Num stand = NaN_, dive = NaN_, front = NaN_;
};
struct Save : Obj {
  Num base = NaN_, speed = NaN_, wide = NaN_, fly = NaN_, far = NaN_, gk = NaN_, from = NaN_, time = NaN_, max = NaN_;
};
struct Touch2 : Obj {
  Num late = NaN_, chest = NaN_, stand = NaN_, dive = NaN_;
  Arr<Num> keep, side;
};
struct Out : Obj {
  Num close = NaN_, gap = NaN_, most = NaN_, k = NaN_, min = NaN_, max = NaN_, shot = NaN_, near = NaN_, slope = NaN_;
  Ref<Far> far;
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
  Num last = NaN_, beat = NaN_, weak = NaN_, far = NaN_, t = NaN_, base = NaN_, rea = NaN_, gk = NaN_, wide = NaN_;
};
struct Cross2 : Obj {
  Num margin = NaN_;
};
struct Grip : Obj {
  Num v = NaN_, k = NaN_, fly = NaN_;
};
struct Block : Obj {
  Num bad = NaN_, gk = NaN_, fast = NaN_, a0 = NaN_, a1 = NaN_, v0 = NaN_, v1 = NaN_, rush = NaN_;
};
struct Parry : Obj {
  Num p = NaN_, v = NaN_, keep = NaN_, up = NaN_;
};
struct Speed : Obj {
  Num base = NaN_, pace = NaN_, tired = NaN_;
};
struct Accel : Obj {
  Num user = NaN_, ai = NaN_, fade = NaN_, skill = NaN_, cut = NaN_, root = NaN_, heavy = NaN_, plant0 = NaN_, plantT = NaN_, turnFrom = NaN_,
      turnUser = NaN_, turnAi = NaN_;
  Ref<Late2> late;
  Ref<Eta> eta;
};
struct Fatigue : Obj {
  Num acc = NaN_, react = NaN_, pass = NaN_, touch = NaN_;
};
struct Puff : Obj {
  Num v = NaN_, t = NaN_, back = NaN_, chase = NaN_, low = NaN_, pass = NaN_, shot = NaN_, skill = NaN_, dash = NaN_, ai = NaN_;
};
struct Air2 : Obj {
  Num from = NaN_, to = NaN_, acc = NaN_, land = NaN_, end = NaN_, nod = NaN_;
  Ref<Pass2> pass;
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
  Num shy = NaN_, last = NaN_, come = NaN_, side = NaN_, pull = NaN_, turn = NaN_, near = NaN_, step = NaN_, slow = NaN_, fast = NaN_;
};
struct Control : Obj {
  Num reach = NaN_, stretch = NaN_, toe = NaN_, graze = NaN_, ready = NaN_, steal = NaN_, front = NaN_, meet = NaN_, closing = NaN_, body = NaN_,
      bodyTop = NaN_, head = NaN_, plant = NaN_, heel = NaN_, cushion = NaN_, absorb = NaN_, step = NaN_, adjust = NaN_, plantTurn = NaN_,
      push = NaN_, perSpeed = NaN_, loose = NaN_, lag = NaN_, lagRun = NaN_;
  Ref<Wait> wait;
};
struct Dribble : Obj {
  Num from = NaN_, drag = NaN_, turn = NaN_, over = NaN_, under = NaN_, reach = NaN_, lose = NaN_, lost = NaN_, free = NaN_, time = NaN_,
      perSpeed = NaN_, chase = NaN_, fetch = NaN_, press = NaN_, tight = NaN_, acc = NaN_, ahead = NaN_, reachPer = NaN_, err = NaN_, dash = NaN_,
      max = NaN_, lift = NaN_, sideFoot = NaN_, shaken = NaN_;
  Ref<Still> still;
};
struct Contact : Obj {
  Ref<Low> low;
  Num leg = NaN_, legT = NaN_, legV = NaN_, keeper = NaN_, gap = NaN_, push = NaN_, ahead = NaN_, room = NaN_, steer = NaN_;
  Ref<Idle> idle;
};
struct Touch3 : Obj {
  Num body = NaN_, trap = NaN_, err = NaN_, mid = NaN_, skill = NaN_, fast = NaN_, absorb = NaN_, hold = NaN_, run = NaN_, settle = NaN_,
      ahead = NaN_, side = NaN_, pop = NaN_, wild = NaN_, again = NaN_, steer = NaN_, turnIn = NaN_, near = NaN_, gain = NaN_, top = NaN_,
      heavy = NaN_, shaken = NaN_, running = NaN_, pressed = NaN_, weak = NaN_, chest = NaN_, thigh = NaN_, head = NaN_, human = NaN_, time = NaN_;
  Ref<Ways> ways;
  Ref<Step> step;
  Ref<Catch> catch_;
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
struct Throw : Obj {
  Num back = NaN_, run = NaN_, whip = NaN_;
};
struct Quick : Obj {
  Num near = NaN_, at = NaN_, min = NaN_, wait = NaN_, far = NaN_, ai = NaN_, counter = NaN_, mind = NaN_;
};
struct Injury : Obj {
  Num foul = NaN_, slide = NaN_, fall = NaN_, tired = NaN_, serious = NaN_, muscle = NaN_, sprint = NaN_, fit = NaN_, knock = NaN_, down = NaN_,
      lost = NaN_, slow = NaN_, limp = NaN_;
};
struct Crowd : Obj {
  Num att = NaN_, def = NaN_, leave = NaN_;
};
struct Chase : Obj {
  Num hunt = NaN_, close = NaN_, mine = NaN_, logit = NaN_, giveUp = NaN_;
};
struct Press : Obj {
  Num shadow = NaN_, counter = NaN_, counterZone = NaN_, cover = NaN_, coverBox = NaN_, lane = NaN_, guard = NaN_, settle = NaN_, calm = NaN_,
      read = NaN_, tilt = NaN_;
};
struct Line : Obj {
  Num k = NaN_, back = NaN_, min = NaN_, max = NaN_, drop = NaN_, step = NaN_, trackFrom = NaN_, track = NaN_, hurry = NaN_, flat = NaN_, out = NaN_,
      up = NaN_;
  Ref<Deep> deep;
};
struct Adapt : Obj {
  Num from = NaN_, learn = NaN_, need = NaN_, share = NaN_, shift = NaN_, tight = NaN_;
};
struct Support : Obj {
  Num wide = NaN_, turn = NaN_, free = NaN_, open = NaN_, clear = NaN_, lane = NaN_, trap = NaN_, ahead = NaN_, reach = NaN_, grow = NaN_, hid = NaN_,
      hide = NaN_, move = NaN_, stay = NaN_, many = NaN_, near = NaN_, far = NaN_, lead = NaN_, wake = NaN_, pace = NaN_;
};
struct Mark : Obj {
  Num zone = NaN_, mix = NaN_, man = NaN_;
};
struct Runs : Obj {
  Arr<Num> every;
  Num max = NaN_, decoy = NaN_, underlap = NaN_, drop = NaN_;
  Ref<Fake> fake;
};
struct Rest : Obj {
  Num min = NaN_;
};
struct Effort : Obj {
  Num walk = NaN_, free = NaN_, k = NaN_, run = NaN_, near = NaN_, far = NaN_, plus = NaN_, wake = NaN_, back = NaN_;
};
struct Orders : Obj {
  Num max = NaN_, press = NaN_, up = NaN_, wait = NaN_, tight = NaN_;
};
struct Situation2 : Obj {
  Num final = NaN_, lead = NaN_, trail = NaN_, counter = NaN_, mates = NaN_;
};
struct Free : Obj {
  Arr<Num> dist, wide;
  Num mid = NaN_, box = NaN_;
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
struct Rig : Obj {
  Arr<Num> parent;
  Arr<Arr<Num>> off;
  Arr<Str> bones;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("parent", parent);
    f_("off", off);
    f_("bones", bones);
  }
};
struct TA : Obj {
  Ref<Ent> p;
  Num x = NaN_, z = NaN_, rot = NaN_, ph = NaN_, sp = NaN_, an = NaN_, at = NaN_;
  Bool off;
};
struct Prev : Obj {
  Arr<Ref<Points>> t;
  Arr<Num> clubs;
  Num div = NaN_, sea = NaN_;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("t", t);
    f_("clubs", clubs);
    f_("div", div);
    f_("sea", sea);
  }
};
struct Hist : Obj {
  Num sea = NaN_, div = NaN_, pos = NaN_, p = NaN_;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("sea", sea);
    f_("div", div);
    f_("pos", pos);
    f_("p", p);
  }
};
struct End : Obj {
  Num pos = NaN_, prize = NaN_, from = NaN_, to = NaN_;
};
struct Queue : Obj {
  Num slot = NaN_, k = NaN_;
};
struct Stay : Obj {
  Num n = NaN_, spin = NaN_, back = NaN_, air = NaN_, short_ = NaN_, max = NaN_;
};
struct Inside : Obj {
  Num goal = NaN_, side = NaN_, stop = NaN_, min = NaN_, k = NaN_, lob = NaN_;
};
struct Near : Obj {
  Num t = NaN_, min = NaN_, max = NaN_, mate = NaN_, far = NaN_, from = NaN_, reach = NaN_, v = NaN_, user = NaN_, away = NaN_;
};
struct Weight : Obj {
  Num near = NaN_, far = NaN_, from = NaN_, over = NaN_, press = NaN_, tight = NaN_, open = NaN_, calm = NaN_, run = NaN_, err = NaN_, bal = NaN_,
      skill = NaN_, mid = NaN_, swing = NaN_;
};
struct Turn2 : Obj {
  Num free = NaN_, wait = NaN_, max = NaN_, err = NaN_, soft = NaN_, risk = NaN_, near = NaN_, step = NaN_, stepMax = NaN_;
};
struct Style : Obj {
  Num skill = NaN_, heel = NaN_, heelOdds = NaN_, heelFar = NaN_, heelMax = NaN_, outFar = NaN_, outSpin = NaN_, dinkFar = NaN_, drive = NaN_,
      low = NaN_, far = NaN_, lowAir = NaN_, lowLand = NaN_, lowBack = NaN_, dinkBack = NaN_, beyond = NaN_, curl = NaN_, curlMin = NaN_,
      curlMax = NaN_, curlNear = NaN_, curlSkill = NaN_;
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
struct Soon2 : Obj {
  Num from = NaN_, to = NaN_, v = NaN_, full = NaN_, gain = NaN_, react = NaN_, every = NaN_, settle = NaN_, hold = NaN_, late = NaN_, most = NaN_,
      wait = NaN_;
};
struct Slide : Obj {
  Num try_ = NaN_, far = NaN_, max = NaN_, side = NaN_, v = NaN_;
};
struct Far : Obj {
  Num from = NaN_, k = NaN_, lose = NaN_, max = NaN_;
};
struct Late2 : Obj {
  Num from = NaN_, to = NaN_, user = NaN_, ai = NaN_, skill = NaN_, boost = NaN_;
};
struct Eta : Obj {
  Num mid = NaN_, low = NaN_, high = NaN_;
};
struct Pass2 : Obj {
  Num near = NaN_, far = NaN_, open = NaN_, lane = NaN_, fwd = NaN_, min = NaN_, deep = NaN_, safe = NaN_, press = NaN_, v = NaN_, clear = NaN_,
      clearT = NaN_, turn = NaN_;
};
struct Bike : Obj {
  Num goal = NaN_, low = NaN_, high = NaN_, near = NaN_, back = NaN_, room = NaN_, try_ = NaN_;
};
struct Dive3 : Obj {
  Num goal = NaN_, low = NaN_, high = NaN_, near = NaN_, far = NaN_, body = NaN_, reach = NaN_, try_ = NaN_, top = NaN_;
};
struct Wait : Obj {
  Num near = NaN_, at = NaN_, in = NaN_, k = NaN_, slow = NaN_, max = NaN_, v = NaN_, absorb = NaN_, pass = NaN_, shot = NaN_;
};
struct Still : Obj {
  Num at = NaN_, free = NaN_, rest = NaN_, t = NaN_, v = NaN_, max = NaN_;
};
struct Low : Obj {
  Num r = NaN_, air = NaN_, run = NaN_, see = NaN_, hop = NaN_, skill = NaN_, push = NaN_, stop = NaN_, trip = NaN_, bal = NaN_, fall = NaN_;
};
struct Idle : Obj {
  Num room = NaN_, low = NaN_, v = NaN_;
};
struct Ways : Obj {
  Num sp = NaN_, v = NaN_, open = NaN_, half = NaN_, side = NaN_, near = NaN_, calm = NaN_, sole = NaN_;
};
struct Step : Obj {
  Num at = NaN_, v = NaN_, k = NaN_, a = NaN_;
};
struct Catch : Obj {
  Num v = NaN_, at = NaN_, near = NaN_, max = NaN_;
};
struct Deep : Obj {
  Num from = NaN_, to = NaN_, line = NaN_, mid = NaN_, gap = NaN_;
};
struct Fake : Obj {
  Num near = NaN_, t = NaN_, v = NaN_, odds = NaN_;
};
struct Styles : Obj {
  Str n;
  Num win = NaN_, hunt = NaN_, press = NaN_, line = NaN_, fwd = NaN_, runs = NaN_, width = NaN_, long_ = NaN_, hold = NaN_, break_ = NaN_;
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
struct Lk : Obj {
  Num ox = NaN_, oz = NaN_, on = NaN_, px = NaN_, pz = NaN_, w = NaN_, up = NaN_, x = NaN_, z = NaN_, sx = NaN_, sz = NaN_;
};
struct Style2 : Obj {
  Num v = NaN_, err = NaN_, near = NaN_, far = NaN_, try_ = NaN_, sho = NaN_, side = NaN_, dri = NaN_, wf = NaN_, sp = NaN_, room = NaN_, turn = NaN_,
      bal = NaN_, stun = NaN_;
};
struct Rec : Obj {
  Ref<Ent> m;
  Str t;
};
struct Rec2 : Obj {
  Num v = NaN_, d = NaN_, x = NaN_, z = NaN_, tr_ = NaN_, tf = NaN_;
};
struct Rec3 : Obj {
  Num nd = NaN_;
  Dict<Ref<CapAct>> m;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("nd", nd);
    f_("m", m);
  }
};
struct Rec4 : Obj {
  Num nd = NaN_, w = NaN_, fps = NaN_;
  Arr<Ref<Clip>> c;
  template <class Fn_>
  void jf(Fn_ f_) {
    f_("nd", nd);
    f_("w", w);
    f_("fps", fps);
    f_("c", c);
  }
};
}  // namespace g
