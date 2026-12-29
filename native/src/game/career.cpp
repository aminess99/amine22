#include "career.h"
#include "store.h"
#include <chrono>
using namespace g; using Game::opt;
namespace Career {
std::string kind; Ref<Settle2> award; Ref<Cup> cup; bool cupGame = false;
/* ---------- النادي ---------- */
static void bare(const Arr<Ref<TraitsOf>> &l) { if (l) for (auto &p : l.v()) if (p) p->tr_ = und<Dict<Num>>(); } /* صفات مشتقة: تُحسب من جديد ولا تُحفظ */
/* ملف تالف لا يُسقط اللعبة: نتأكد أن كل ما ستلمسه موجود، ثم يفحص النظام القيم نفسها */
static bool manOk(const Ref<TraitsOf> &p) { return p && p->ab && p->look && p->look->id && p->look->id.len() >= 14 && !isU(p->look->boot) && !isU(p->name) && !isU(p->ln) && p->look->h > 100 && p->look->h < 230 && p->look->tone == p->look->tone && p->look->build == p->look->build && p->pot == p->pot && p->xp == p->xp; }
static bool shapeOk(const Ref<Club> &c) { if (!c || !c->men || !c->line || !c->lg || !c->lg->t || !c->lg->clubs || !c->lg->last || !c->hist || !c->st || isU(c->name) || isU(c->a) || isU(c->b) || isU(c->pat) || c->a.s().size() != 7 || c->b.s().size() != 7 || c->lg->clubs.len() != 7 || !(c->lg->div >= 1 && c->lg->div <= 4) || !(c->lg->round >= 0 && c->lg->round < ROUNDS)) return false; for (auto &p : c->men.v()) if (!manOk(p)) return false; for (auto &t : c->lg->t.v()) if (!t) return false; for (Num i : c->lg->clubs.v()) if (!(i >= 0 && i < CLUBS.len())) return false; for (auto &r : c->lg->last.v()) if (!r || r.len() != 4) return false; for (auto &h : c->hist.v()) if (!h || !(h->div >= 1 && h->div <= 4)) return false; if (c->mk_ && (!c->mk_->l || isU(c->mk_->key))) c->mk_ = nullptr; if (c->mk_) for (auto &p : c->mk_->l.v()) if (!manOk(p)) { c->mk_ = nullptr; break; } if (c->lot) for (auto &p : c->lot.v()) if (!manOk(p)) { c->lot = und<Arr<Ref<TraitsOf>>>(); break; } return true; }
static bool take(const std::string &s) { if (s.empty() || s[0] != '{' || !parseJ(s.c_str(), s.size()).ok) return false; Ref<Club> c = clubIn(Str(s)); if (!shapeOk(c) || !okClub(c)) return false; club = headed(c); return true; }
void load() { today = std::floor(std::chrono::duration<double>(std::chrono::system_clock::now().time_since_epoch()).count() / 86400); club = nullptr; take(Store::get("club")); clubDirty = 0; cup = mk<Cup>(); if (!Store::read("cup", cup) || !cup->fx) cup->on = false; if (cup->on) { bool ok = cup->me >= 0 && cup->me < 16 && cup->round >= 0 && cup->round <= 4 && cup->fx.len() > std::min(cup->round, 3.) ; if (ok) for (auto &r : cup->fx.v()) { if (!r) { ok = false; break; } for (auto &f : r.v()) if (!f || !(f->a >= 0 && f->a < 16 && f->b >= 0 && f->b < 16)) ok = false; } cup->on = ok; } }
static std::string text() { bare(club->men); if (club->mk_) bare(club->mk_->l); bare(club->lot); return clubOut().s(); }
void sync() { if (clubDirty != 0 && club) { clubDirty = 0; Store::put("club", text()); } }
static Str sum(const std::string &b) { return radixStr(hash(Str(b)), 36); }
std::string backup() { auto k = club->mk_; club->mk_ = nullptr; std::string b = Store::b64(text()); club->mk_ = k; return "SAF1." + sum(b).s() + "." + b; }
bool restore(std::string t) { std::string q; for (char c : t) if ((uint8_t)c > 32) q += c; size_t i = q.find('.'), j = q.find('.', i + 1); if (i == std::string::npos || j == std::string::npos || q.substr(0, i) != "SAF1" || sum(q.substr(j + 1)).s() != q.substr(i + 1, j - i - 1) || !take(Store::unb64(q.substr(j + 1)))) return false; clubDirty = 1; sync(); return true; }
Opp rival() { auto L = club->lg; auto f = myFx(L); bool h = f[0] == 0; Num o = f[h ? 1 : 0]; return {clubTeam(L->clubs[o - 1], L->div, L->sea), h}; }
/* نتيجة المباراة إلى النادي: مال وخبرة وترتيب */
void done(bool quit) {
  if (kind.empty() || kind.back() == '!' || !club) return; auto R = mk<Settle>(); R->kind = kind; R->quit = quit; R->diff = opt->diff; R->men = Arr<Num>({}); R->goals = Arr<Num>({}); R->assists = Arr<Num>({}); if (quit) { R->my = 0; R->opp = 3; } else { R->my = m->score[0]; R->opp = m->score[1]; for (int i = 0; i < 11; i++) R->men.push(m->pl[i]->man->id); for (auto &p : m->bench[0].v()) if (tr(p->gone)) R->men.push(p->man->id); for (auto &g : m->goals.v()) if (g->team == 0) { if (!tr(g->og)) R->goals.push(g->p->man->id); if (g->assist) R->assists.push(g->assist->man->id); } }
  award = settle(R); kind = quit ? "" : kind + "!"; sync();
}
/* ---------- البطولة ---------- */
static Arr<Ref<Fx>> pairs(const std::vector<Num> &o) { Arr<Ref<Fx>> r({}); for (size_t i = 0; i + 1 < o.size(); i += 2) { auto f = mk<Fx>(); bool sw = o[i + 1] == cup->me; f->a = o[i + sw]; f->b = o[i + !sw]; r.push(f); } return r; } static void keep() { Store::write("cup", cup); }
void cupStart(int me) { std::vector<Num> o; for (int i = 0; i < 16; i++) o.push_back(i); for (int i = 15; i > 0; i--) std::swap(o[i], o[(int)(rand_() * (i + 1))]); cup->on = true; cup->me = me; cup->round = 0; cup->lost = false; cup->fx = Arr<Arr<Ref<Fx>>>({pairs(o)}); keep(); } void cupClear() { cup->on = false; keep(); }
int cupRival() { for (auto &f : cup->fx[cup->round].v()) if (f->a == cup->me) return (int)f->b; return 0; }
void cupResult(Num x, Num y) { std::vector<Num> win; auto rn = cup->fx[cup->round]; for (auto &f : rn.v()) { if (f->a == cup->me) f->s = Arr<Num>({x, y}); else { Num d = (ovr(TEAMS[f->a]) - ovr(TEAMS[f->b])) / 9, p = std::max(0., rint_(1.3 + d + gauss() * 1.5)), q = std::max(0., rint_(1.3 - d + gauss() * 1.5)); if (p == q) (rand_() < .5 ? p : q)++; f->s = Arr<Num>({p, q}); } win.push_back(f->s[0] > f->s[1] ? f->a : f->b); } if (y >= x) cup->lost = true; else { cup->round++; if (cup->round < 4) cup->fx.push(pairs(win)); } keep(); }
}
