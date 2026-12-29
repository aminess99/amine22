/* بطولة الـ16 */
#include "../menu.h"
#include "../../game/career.h"
#include "../../game/flow.h"
using namespace g; using namespace Kit; using Game::opt; using Menu::show;
static const char *RN[] = {"دور الـ16", "ربع النهائي", "نصف النهائي", "النهائي"};
static void pickTeam() {
  float y0 = header("اختر منتخبك للبطولة", [] { show("home"); }), mg = margin(), w = W - 2 * mg, fh = ctaH() + 16, y = Kit::scroll("body", mg, y0, w, H - y0 - fh); Grid g(mg, y, w, 112, 8, 8, 16); for (int i = 0; i < 16; i++) { float X, Y, c; g.at(88, X, Y, c); bool on = opt->a == i; hit(X, Y, c, 88, "pick" + std::to_string(i), [i] { opt->a = i; if (opt->b == i) opt->b = (i + 1) % 16; Game::saveOpt(); }); grad(X, Y, c, 88, on ? rgba(0xf23b4c) : pane(), on ? rgba(WINE) : pane(), 10); if (on) line(X, Y, c, 88, 10, 2, rgba(GOLD)); shirt(X + c / 2, Y + 5, 56, TEAMS[i]->home); text(TEAMS[i]->n.s() + " " + S(ovr(TEAMS[i])), X + c / 2, Y + 74, BODY, 14, on ? white() : rgba(TXT), CENTER, c - 8); }
  Grid o(mg, g.bottom() + 12, w, 230, 24, 10); Menu::diffHalf(o, true); Menu::tactics(o); Kit::scrollEnd(o.bottom() + 10); cta(mg + w - 240, H - fh + 8, 240, ctaH(), "ابدأ البطولة", HOT, "cupStart", [] { Career::cupStart((int)opt->a); show("cup"); });
}
static Menu::Reg r1("cupPick", pickTeam);
static void cupV() {
  auto c = Career::cup; bool lost = tr(c->lost), over = c->round > 3 || lost; float y0 = header(lost ? std::string("انتهى مشوارك في ") + RN[(int)c->round] : c->round > 3 ? "مبروك! الكأس " + li(TEAMS[c->me]->n.s()) : RN[(int)c->round], [] { show("home"); }), mg = margin(), w = W - 2 * mg, fh = ctaH() + 16, y = Kit::scroll("body", mg, y0, w, H - y0 - fh); float s = (w - 12) / 4; for (int i = 0; i < 4; i++) { float X = mg + w - s - i * (s + 4); bool now = i == c->round; Col b = i < c->round ? rgba(GRASS) : now ? rgba(HOT) : pane(); skew(X, y, s, 30, 8, b, b, 3); text(RN[i], X + s / 2, y + 15, now ? BOLD : BODY, 13, white(), CENTER, s - 6); }
  Grid g(mg, y + 40, w, 250, 26, 4); for (auto &f : c->fx[std::min(c->round, c->fx.len() - 1)].v()) { float X, Y, q; g.at(42, X, Y, q); bool me = f->a == c->me || f->b == c->me; grad(X, Y, q, 40, me ? rgba(0xf23b4c) : pane(), me ? rgba(WINE) : pane(), 8); Col k = me ? white() : rgba(TXT); shirt(X + q - 20, Y + 6, 30, TEAMS[f->a]->home); text(TEAMS[f->a]->n.s(), X + q - 42, Y + 21, BODY, 15, k, RIGHT, q / 2 - 74); text(f->s ? S(f->s[1]) + " - " + S(f->s[0]) : "×", X + q / 2, Y + 21, TITLE, 20, k); shirt(X + 20, Y + 6, 30, TEAMS[f->b]->home); text(TEAMS[f->b]->n.s(), X + 42, Y + 21, BODY, 15, k, LEFT, q / 2 - 74); } Kit::scrollEnd(g.bottom() + 8);
  float f = H - fh + 8; auto fresh = [] { Career::cupClear(); show("cupPick"); }; if (over) cta(mg + w - 230, f, 230, ctaH(), "بطولة جديدة", HOT, "cupNew", fresh); else { cta(mg + w - 230, f, 230, ctaH(), "العب المباراة", HOT, "cupPlay", [] { Career::cupGame = true; Career::kind = ""; Flow::begin(TEAMS[Career::cup->me], TEAMS[Career::cupRival()], {false, false, true}); }); cta(mg + w - 450, f, 210, ctaH(), "ابدأ من جديد", INK, "cupNew", fresh); }
}
static Menu::Reg r2("cup", cupV);
