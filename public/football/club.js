/* ناديك: التشكيلة والرصيد والسوق والمكافآت والإحصاءات. منطق فقط، بلا رسم */
const CLUB_V = 1, SQ_MAX = 30, LOT = 8; let club = null;
const slotsOf = f => [...FORMS[f].map((q, i) => lineOf(i, q)), ...BENCH], dayOf = () => Math.floor(Date.now() / 864e5), byId = id => club.men.find(p => p.id === id);
function newClub(name, a, b, pat, reg) {
  const seed = Math.random() * 4294967295 >>> 0, r = seeded(seed), used = new Set(), men = []; for (const ln of [...LINEUP, ...BENCH, 'mf', 'df']) men.push(rookie(r, ln, 60 + r() * 7 | 0, used, r() < .6 ? reg : null)); men.push(rookie(r, 'fw', 73, used, reg));
  club = { v: CLUB_V, seed, name, a, b, pat, reg, coins: 800, xp: 0, scout: 1, men, line: [], n: 0, lg: newLeague(4, 1, r), st: { p: 0, w: 0, d: 0, l: 0, f: 0, a: 0, cup: 0 }, day: 0, mk: null, hist: [] }; bestLine('4-3-3'); saveClub(); return club;
}
const saveClub = () => save('club', club);
/* نتحقق من الحفظ قبل استعماله: ملف تالف لا يُسقط اللعبة */
const okClub = c => !!c && c.v === CLUB_V && Array.isArray(c.men) && c.men.length >= 18 && c.men.every(p => p && p.id !== undefined && p.ab && ABIL.every(k => p.ab[k] >= 30 && p.ab[k] <= 99) && p.look && Array.isArray(p.look.id) && LN[p.ln] && p.ovr <= 98) && Array.isArray(c.line) && c.line.length === 18 && new Set(c.line).size === 18 && c.line.every(i => c.men.some(p => p.id === i)) && c.lg && c.lg.t.length === 8 && c.coins >= 0 && c.st;
const loadClub = () => { const c = load('club', {}); club = okClub(c) ? headed(c) : null; };
const headed = c => { c.men.forEach(fixHead); if (c.mk && c.mk.l) c.mk.l.forEach(fixHead); return c; };
const fitTo = (p, ln) => p.ln === ln ? p.ovr : (p.ln === 'gk') !== (ln === 'gk') ? p.ovr - 40 : p.ovr - 10;
function bestLine(f) { const S = slotsOf(f), left = [...club.men], line = []; for (const ln of S) { left.sort((x, y) => (y.ln === ln) - (x.ln === ln) || fitTo(y, ln) - fitTo(x, ln) || y.ovr - x.ovr); line.push(left.shift().id); } club.line = line; }
const swapLine = (x, y) => { const L = club.line, i = L.indexOf(x), j = L.indexOf(y); if (i >= 0) L[i] = y; if (j >= 0) L[j] = x; };
function myTeam() {
  const men = club.line.map(byId), S = slotsOf(opt.form), av = l => { const q = men.slice(0, 11).filter((_, i) => S[i] === l || l === 'df' && S[i] === 'gk'); return Math.round(q.reduce((s, p) => s + p.ovr, 0) / q.length); };
  return { id: 'club', n: club.name, r: club.reg, att: av('fw'), mid: av('mf'), def: av('df'), ...kitPair(club.a, club.b, club.pat), squad: men };
}
/* السوق: يتجدد كل يوم وبعد كل جولة */
function market() {
  const key = dayOf() + '-' + club.st.p; if (club.mk && club.mk.key === key) return club.mk.l; const r = seeded(hash(club.seed + key)), used = new Set(club.men.map(p => p.name)), base = ovr(myTeam());
  club.mk = { key, l: Array.from({ length: LOT }, (_, i) => rookie(r, ['gk', 'df', 'df', 'mf', 'mf', 'fw', 'fw', LINEUP[r() * 11 | 0]][i], Math.round(clamp(base - 4 + r() * 9 + (r() < .12 ? 6 : 0), 58, 92)), used)) }; saveClub(); return club.mk.l;
}
function buy(id) { const l = market(), i = l.findIndex(p => p.id === id), p = l[i]; if (!p) return 'غير متاح'; if (club.men.length >= SQ_MAX) return 'القائمة ممتلئة: بع لاعباً أولاً'; if (club.coins < price(p)) return 'الرصيد لا يكفي'; club.coins -= price(p); club.men.push(p); l.splice(i, 1); saveClub(); return ''; }
function sell(id) { const p = byId(id); if (!p) return 'غير موجود'; if (club.line.includes(id)) return 'أخرجه من القائمة الأساسية والبدلاء أولاً'; if (club.men.length <= 18) return 'يلزمك 18 لاعباً على الأقل'; club.coins += sellPrice(p); club.men = club.men.filter(q => q !== p); saveClub(); return ''; }
function train(id) { const p = byId(id); if (!p) return 'غير موجود'; if (p.ovr >= p.pot) return 'بلغ أقصى مستواه'; if (club.coins < trainCost(p)) return 'الرصيد لا يكفي'; club.coins -= trainCost(p); levelUp(p); saveClub(); return ''; }
/* الكشّاف: ثلاثة مرشحين مجاناً، تختار واحداً */
function scoutLot() { if (club.lot) return club.lot; if (club.scout < 1) return null; const r = seeded(hash(club.seed + 'k' + club.st.p + club.scout)), used = new Set(club.men.map(p => p.name)), b = ovr(myTeam()); club.scout--; club.lot = ['df', 'mf', 'fw'].map(ln => rookie(r, ln, Math.round(clamp(b + 1 + r() * 6, 60, 91)), used)); saveClub(); return club.lot; }
function takeScout(id) { const p = club.lot?.find(p => p.id === id); if (!p) return 'غير متاح'; if (club.men.length >= SQ_MAX) return 'القائمة ممتلئة: بع لاعباً أولاً'; club.men.push(p); club.lot = null; saveClub(); return ''; }
const giftReady = () => club.day !== dayOf(); function gift() { if (!giftReady()) return 0; club.day = dayOf(); club.coins += 150; saveClub(); return 150; }
const fanLv = x => 1 + Math.floor(Math.sqrt(x / 60));
/* بعد المباراة: مال وخبرة وترتيب. تُستدعى مرة واحدة لكل مباراة */
function settle(R) {
  const { my, opp, kind, diff = 1, men = [], goals = [], assists = [], quit } = R, w = my > opp, dr = my === opp, k = [.7, 1, 1.25, 1.5][diff] * (kind === 'league' ? DIV[club.lg.div].k : .6), out = { coins: quit ? 0 : Math.round(((w ? 360 : dr ? 200 : 120) + Math.min(5, my) * 20) * k / 10) * 10, up: [], end: null }, S = club.st;
  club.coins += out.coins; S.p++; w ? S.w++ : dr ? S.d++ : S.l++; S.f += my; S.a += opp; club.xp += quit ? 0 : w ? 30 : dr ? 18 : 10; if (w && S.w % 5 === 0) { club.scout++; out.scout = true; }
  if (!quit) for (const id of new Set(men)) { const p = byId(id); if (!p) continue; const g = goals.filter(x => x === id).length, a = assists.filter(x => x === id).length; p.app++; p.g += g; p.a += a; if (gainXp(p, Math.round((18 + (w ? 8 : 0) + g * 12 + a * 8) * (p.age < 24 ? 1.3 : 1)))) out.up.push(p); }
  if (kind === 'league') { const L = club.lg; if (playRound(L, my, opp)) { const T = table(L), pos = T.findIndex(t => !t.i), prize = Math.round(PRIZE[pos] * DIV[L.div].k / 10) * 10, nd = clamp(L.div + (pos < 2 ? -1 : pos > 5 ? 1 : 0), 1, 4); club.coins += prize; if (!pos) { S.cup++; club.scout++; } out.end = { pos: pos + 1, prize, from: L.div, to: nd }; club.hist.unshift({ sea: L.sea, div: L.div, pos: pos + 1, p: T[pos].p }); club.hist.length = Math.min(club.hist.length, 12); club.lg = { ...newLeague(nd, L.sea + 1, Math.random), prev: { t: L.t, clubs: L.clubs, div: L.div, sea: L.sea } }; club.men.forEach(p => p.age < 36 && p.age++); } }
  saveClub(); return out;
}
/* نسخة احتياطية نصية مع رقم تحقق */
const backup = () => { const s = JSON.stringify({ ...club, mk: null }), b = btoa(unescape(encodeURIComponent(s))); return `SAF1.${hash(b).toString(36)}.${b}`; };
function restore(t) { try { const [v, h, b] = String(t).trim().split('.'); if (v !== 'SAF1' || hash(b).toString(36) !== h) return false; const c = JSON.parse(decodeURIComponent(escape(atob(b)))); if (!okClub(c)) return false; club = headed(c); saveClub(); return true; } catch { return false; } }
