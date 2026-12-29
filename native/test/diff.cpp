/* يلعب مباراة بالمحرك المترجم ويطبع بصمة كل خطوة. نظيره diff.cjs يلعب المباراة نفسها بنسخة JavaScript ويقارن */
#include "../src/systems/game.h"
#include <cstdio>
#include <cstdlib>
#include <chrono>
using namespace g; void randSeed(uint32_t); uint32_t randState();
struct Hash { uint32_t a = 2166136261u, b = 5381; void add(uint64_t v) { uint32_t x = (uint32_t)v, y = (uint32_t)(v >> 32); a = (a ^ x) * 16777619u; a = (a ^ y) * 16777619u; b = (b * 33) ^ x; b = (b * 33) ^ y; } };
static uint64_t bits(Num d) { if (d != d) return 0x7ff8000000000000ull; if (d == 0) d = 0; uint64_t u; memcpy(&u, &d, 8); return u; }
static uint64_t sh(Str s) { uint32_t h = 2166136261u; if (!tr(s)) return 0; for (unsigned char c : s.s()) h = (h ^ c) * 16777619u; return h; }
struct Dmp { Hash h; FILE* f = nullptr; const char* o = ""; void operator()(const char* n, Num v) { h.add(bits(v)); if (f) fprintf(f, "%s.%s %.17g\n", o, n, v == 0 ? 0 : v); } void operator()(const char* n, Bool v) { h.add(tr(v)); if (f) fprintf(f, "%s.%s %d\n", o, n, tr(v)); } void operator()(const char* n, Str v) { h.add(sh(v)); if (f) fprintf(f, "%s.%s %s\n", o, n, v.c()); } };
struct Nm { const char* o; void operator()(const char* n, Num) { printf("%s %s n\n", o, n); } void operator()(const char* n, Bool) { printf("%s %s b\n", o, n); } void operator()(const char* n, Str) { printf("%s %s s\n", o, n); } };
static uint32_t s2; static Num r2() { s2 += 0x6D2B79F5u; uint32_t t = (s2 ^ s2 >> 15) * (1 | s2); t = (t + (t ^ t >> 7) * (61 | t)) ^ t; return (Num)(t ^ t >> 14) / 4294967296.; }
int main(int c, char** v) {
  if (c < 2) { Match::make; auto m = mk<Match>(); m->each(Nm{"Match"}); mk<Ent>()->each(Nm{"Ent"}); mk<Po>()->each(Nm{"Po"}); mk<TeamMind>()->each(Nm{"TeamMind"}); return 0; }
  const Num seed = atof(v[1]), secs = atof(v[2]); const int hum = atoi(v[3]), ta = atoi(v[4]), tb = atoi(v[5]), diff = atoi(v[6]), mode = atoi(v[7]), dump = c > 8 ? atoi(v[8]) : -1, reps = c > 9 ? atoi(v[9]) : 1; double tot = 0;
  for (int rep = 0; rep < reps; rep++) { randSeed((uint32_t)i32(seed * 7919)); s2 = (uint32_t)(seed * 131 + 7); if (!rep) initAll();
  auto C = mk<MatchCfg>(); C->teams = decltype(C->teams)({TEAMS[ta], TEAMS[tb]}); C->human = hum; C->diff = diff; C->half = 90; int evs = 0; C->on = [&](Str, Ref<Ev>) { evs++; }; if (mode & 1) C->shoot = true; if (mode & 2) C->cup = true; if (mode & 4) C->two = true; if (mode & 8) C->wet = true; if (mode & 16) { C->solo = true; } if (mode & 32) C->assist = 2; if (mode & 64) C->assist = 0;
  auto m = Match::make(C); const char* A[] = {"pass", "through", "lob", "shoot", "slide", "tackle", "switch", "clear", "dash", "skill", "quick", "shoot", "pass"}; const char* M[] = {"", "", "", "power", "curve", "chip", "low", "heel"};
  auto t0 = std::chrono::steady_clock::now(); int n = 0; for (; n < secs * 60; n++) {
    for (int t = 0; t < 2; t++) if (tr(m->hum(t))) { auto I = m->U[t]->inp; if (r2() < .08) { Num a = r2() * 6.283185307179586; I->x = cos_(a); I->z = sin_(a); I->mag = r2() < .15 ? 0. : r2(); I->sx = I->x * I->mag; I->sy = I->z * I->mag; I->x *= I->mag; I->z *= I->mag; } if (r2() < .02) I->sprint = r2() < .6; if (r2() < .02) I->press = r2() < .5; if (r2() < .01) I->jock = r2() < .3; if (r2() < .01) I->double_ = r2() < .3; if (r2() < .03) { int k = (int)(r2() * 13), q = (int)(r2() * 8); Num p = r2(); m->cmd(Str(A[k]), p, t, Str(M[q])); } }
    m->step(1. / 60); if (m->state == Str("half")) m->secondHalf(); if (m->state == Str("goaldone")) m->afterGoal(); if (m->state == Str("end")) break;
    if (reps == 1) { Dmp o; if (n == dump) o.f = stdout; o.o = "Rand"; o("s", (Num)randState()); o.o = "Match"; m->each([&](auto a, auto b) { o(a, b); }); o.o = "Po"; m->po->each([&](auto a, auto b) { o(a, b); }); for (int t = 0; t < 2; t++) { o.o = t ? "TM1" : "TM0"; m->tm[t]->each([&](auto a, auto b) { o(a, b); }); } char nm[16]; for (int i = 0; i < 24; i++) { auto p = i < 22 ? m->pl[i] : i == 22 ? m->ref : m->ball; snprintf(nm, 16, "E%d", i); o.o = nm; p->each([&](auto a, auto b) { o(a, b); }); } if (dump < 0) printf("%08x%08x\n", o.h.a, o.h.b); if (n == dump) break; }
  } tot += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); if (reps > 1) fprintf(stderr, "%d خطوة %.0f-%.0f أحداث %d\n", n, m->score[0], m->score[1], evs); else fprintf(stderr, "%d %.0f-%.0f %d\n", n, m->score[0], m->score[1], evs); }
  if (reps > 1) fprintf(stderr, "%.3f ثانية\n", tot); return 0;
}
