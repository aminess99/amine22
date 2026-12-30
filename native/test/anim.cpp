/* يلعب مباراة ويحسب وضعية كل لاعب بنظام الحركات المترجم، ويطبع بصمة كل خطوة. نظيره anim.cjs */
#include "../src/assets/body.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace g; void randSeed(uint32_t); uint32_t randState();
static Bytes rd(std::string p) { FILE* f = fopen(p.c_str(), "rb"); if (!f) { perror(p.c_str()); exit(1); } Bytes b; fseek(f, 0, 2); b.resize(ftell(f)); rewind(f); if (fread(b.data(), 1, b.size(), f)) {} fclose(f); return b; }
int main(int c, char** v) {
  std::string D = v[1]; const Num seed = atof(v[2]), secs = atof(v[3]); const int mode_ = atoi(v[4]), dump = c > 5 ? atoi(v[5]) : -1; randSeed((uint32_t)i32(seed * 7919)); initAll(); auto t0 = std::chrono::steady_clock::now();
  auto h = bodyOf(rd(D + "human.bin"), rd(D + "../../../native/anim/moves.bin"), rd(D + "../../../native/anim/motion.bin")); auto an = Animator::make(h); fprintf(stderr, "تحميل %.2f ث\n", std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count()); g::time = 0;
  auto C = mk<MatchCfg>(); C->teams = decltype(C->teams)({TEAMS[(int)seed % 16], TEAMS[((int)seed + 5) % 16]}); C->human = -1; C->diff = 2; C->half = 90; C->on = [](Str, Ref<Ev>) {}; if (mode_ & 1) C->shoot = true; if (mode_ & 2) C->wet = true; m = Match::make(C); double tot = 0; int N0 = 0;
  for (int n = 0; n < secs * 60; n++) {
    g::time += 1. / 60; sim->run(1. / 60, und<Fun<Bool(Num)>>()); if (m->state == Str("half")) m->secondHalf(); if (m->state == Str("goaldone")) m->afterGoal(); if (m->state == Str("end")) break;
    auto b = sim->view(false); an->ball = b; an->own = tr(b->owner) ? b->owner->id : -1.; uint32_t H = 2166136261u; auto add = [&](const char* nm, int i, int k, Num x) { float f = (float)x; if (f == 0) f = 0; uint32_t u; memcpy(&u, &f, 4); if (x != x) u = 0x7fc00000; H = (H ^ u) * 16777619u; if (n == dump) printf("%d.%s%d %.9g\n", i, nm, k, f); };
    for (int i = 0; i < 23; i++) { auto s = sim->vw[i]; if (tr(s->off)) continue; Num L = i < 22 ? m->pl[i]->look3->h : REFEREE->h; auto a = std::chrono::steady_clock::now(); Num y = an->pose(i, s, g::time, L / 171.7); tot += std::chrono::duration<double>(std::chrono::steady_clock::now() - a).count(); N0++; add("y", i, 0, y); add("mood", i, 0, moodOf(m, i < 22 ? m->pl[i] : m->ref, g::time)); for (int k = 0; k < 21; k++) for (int q = 0; q < 3; q++) add("P", i, k * 3 + q, an->sk->P[k][q]); for (int k = 0; k < 21; k++) for (int q = 0; q < 9; q++) add("R", i, k * 9 + q, an->sk->R[k][q]); }
    if (dump < 0) printf("%08x\n", H); if (n == dump) break;
  } fprintf(stderr, "%d-%d، %.1f ميكروثانية للوضعية\n", (int)m->score[0], (int)m->score[1], tot / N0 * 1e6); return 0;
}
