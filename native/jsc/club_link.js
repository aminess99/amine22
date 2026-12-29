/* لا يُنفَّذ: يربط أنواع ما يمرره التطبيق إلى نظام النادي */
const linkClub = () => { newClub('', '', '', '', 'ar'); const p = club.men[0], T = myTeam(), L = club.lg; bestLine(''); swapLine(p.id, p.id); buy(p.id); sell(p.id); train(p.id); scoutLot(); takeScout(p.id); gift(); fanLv(1); const o = settle({ my: 0, opp: 1, kind: 'league', diff: 1, men: [p.id], goals: [p.id], assists: [p.id], quit: false }); const t = table(L), c = clubTeam(0, 1, 1), f = myFx(L); okClub(club); headed(club); club = clubIn(clubOut()); abilName(p.ab, 'gk'); price(p); xpNeed(p); rarity(1); linkMatch(null).cfg.teams = [T, c]; };
/* الحفظ: قراءة وكتابة سجلات النادي */
const clubIn = s => { const c = JSON.parse(s); return c; }, clubOut = () => JSON.stringify(club);
const abilName = (ab, k) => ab[k];
