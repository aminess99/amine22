/* قائمة كل منتخب: 18 لاعباً ثابتين. الاسم والوجه والقدرات تُشتق من بذرة، فاللاعب نفسه يظهر في كل مباراة */
const seeded = s => () => { s = s + 0x6D2B79F5 | 0; let t = Math.imul(s ^ s >>> 15, 1 | s); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };
const hash = s => { let h = 2166136261; for (const c of String(s)) h = Math.imul(h ^ c.charCodeAt(0), 16777619); return h >>> 0; };
const ABIL = ['pace', 'sho', 'pas', 'dri', 'def', 'gk', 'sta'], ABN = { pace: 'السرعة', sho: 'التسديد', pas: 'التمرير', dri: 'المراوغة', def: 'الدفاع', gk: 'الحراسة', sta: 'التحمل' };
const LINEUP = ['gk', 'df', 'df', 'df', 'df', 'mf', 'mf', 'mf', 'fw', 'fw', 'fw'], AXES = 14;
/* الرؤوس المناسبة لكل منطقة (أرقامها في human.bin)، ولصاحب البشرة الداكنة */
const HEADS = { eu: [0, 1, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12], ar: [3, 10, 12, 16, 17, 20, 27, 31, 1, 19, 8], la: [18, 19, 17, 27, 2, 20, 3, 31, 10, 6], as: [13, 14, 15, 26, 28, 29], af: [21, 22, 23, 24, 25, 30] }, HEAD_REF = 11;
/* القدرات من 100 حسب مركز اللاعب وقوة منتخبه */
function abilities(ln, T, r, less = 0) {
  const v = x => Math.round(clamp(x - less + (r() + r() - 1) * 7, 40, 97));
  return { pace: v(ln === 'fw' ? T.att + 3 : ln === 'mf' ? T.mid : ln === 'gk' ? 62 : T.def - 2), sho: v(ln === 'fw' ? T.att + 2 : ln === 'mf' ? T.att - 5 : ln === 'gk' ? 45 : T.att - 18), pas: v(ln === 'mf' ? T.mid + 3 : ln === 'gk' ? T.mid - 14 : T.mid - 4), dri: v(ln === 'df' ? T.mid - 9 : ln === 'gk' ? 52 : T.att), def: v(ln === 'df' ? T.def + 3 : ln === 'mf' ? T.def - 5 : ln === 'gk' ? 55 : T.def - 20), gk: ln === 'gk' ? v(T.def) : 45, sta: v(ln === 'gk' ? 70 : ln === 'mf' ? 84 : 79) };
}
/* صفات أدق تُشتق من البذرة والقدرات والبنية والعمر، فلا تتغير من مباراة إلى أخرى: التسارع والقوة والتوازن والشراسة والتمركز ورد الفعل والهدوء والقدم الضعيفة والوعي الدفاعي والرؤية */
const TRAITS = { acc: 'التسارع', str: 'القوة', bal: 'التوازن', agg: 'الشراسة', pos: 'التمركز', rea: 'رد الفعل', com: 'الهدوء', wf: 'القدم الضعيفة', awr: 'الوعي الدفاعي', vis: 'الرؤية' };
function traitsOf(man) {
  if (man.tr) return man.tr; const a = man.ab, L = man.look, ln = man.ln, r = seeded(hash('t' + man.id)), n = k => (r() + r() - 1) * k, v = x => Math.round(clamp(x, 35, 97)), o = man.ovr || rating(ln, a), age = man.age || 25, main = ln === 'gk' ? a.gk : ln === 'df' ? a.def : ln === 'mf' ? a.pas : a.sho;
  const T = { acc: v(a.pace - (L.h - 180) * .5 + n(7)), str: v(66 + (L.h - 178) * .9 + L.build * 9 + (ln === 'df' ? 6 : ln === 'mf' ? -2 : 0) + n(9)), bal: v(74 + (a.dri - 75) * .35 - (L.h - 180) * .75 + n(9)), agg: v({ gk: 50, df: 74, mf: 69, fw: 60 }[ln] + n(18)), pos: v(main - 1 + n(8)), rea: v((o + main) / 2 + n(9)), com: v(o + (age - 25) * .8 + n(9)), wf: v(62 + a.dri * .1 + n(24)), awr: v(a.def + n(6)), vis: v(a.pas + n(8)) };
  Object.defineProperty(man, 'tr', { value: T, configurable: true }); return T; /* غير معدود: لا يُحفظ مع لاعبي النادي */
}
const rating = (ln, a) => Math.round(ln === 'gk' ? a.gk * .8 + a.pas * .08 + a.pace * .04 + 7 : ln === 'df' ? a.def * .6 + a.pace * .2 + a.pas * .2 : ln === 'mf' ? a.pas * .45 + a.dri * .2 + a.pace * .15 + a.def * .2 : a.sho * .45 + a.pace * .25 + a.dri * .3);
/* الشكل: بشرة وعينان وشعر ولحية وملامح وطول وبنية */
function faceOf(seed, reg, ln) {
  const r = seeded(seed ^ 0x51ed27), pk = a => a[r() * a.length | 0], skin = pk(SKIN[reg]), c = parseInt(skin.slice(1), 16), lum = ((c >> 16) * .3 + (c >> 8 & 255) * .59 + (c & 255) * .11) / 255, dark = lum < .4, tan = lum < .56, g = () => clamp((r() + r() + r() - 1.5) * .95, -1.1, 1.1);
  const tile = dark ? 5 + (r() * 3 | 0) : tan ? 4 : reg === 'as' ? 3 : r() * 3 | 0, id = Array.from({ length: AXES }, g); id[0] = dark ? .9 + r() * .5 : tan ? .35 : -.1; id[1] = reg === 'as' ? .9 + r() * .4 : r() * .25; id[2] = reg === 'eu' && !dark ? .6 + r() * .5 : reg === 'ar' || reg === 'la' ? .3 : 0; id[3] = Math.max(-.4, r() * 1.8 - .7);
  const q = r(), style = dark ? (q < .42 ? 0 : q < .66 ? 4 : q < .9 ? 1 : 6) : q < .1 ? 0 : q < .36 ? 1 : q < .64 ? 2 : q < .69 ? 3 : q < .95 ? 5 : 6, bd = r(), beard = bd < (reg === 'as' ? .75 : .38) ? [r() * .22, 0] : bd < .62 ? [.3 + r() * .15, .1] : bd < .84 ? [.68, .3] : [.12, .7];
  const pool = dark ? HEADS.af : HEADS[reg], head = pool[seed % pool.length]; return { tile, dark, head, skin, hair: pk(HAIR[reg]), eye: dark || reg === 'as' ? pk([2, 3]) : reg === 'eu' ? pk([0, 1, 4, 5, 6, 7]) : pk([0, 2, 3, 6]), style, beard, id, tone: .9 + r() * .2, boot: pk(['#f4f4f4', '#e5322d', '#1b1b22', '#f3c71c', '#2fb6d9', '#7be04a']), h: Math.round((ln === 'gk' ? 189 : ln === 'df' ? 184 : ln === 'mf' ? 177 : 180) + g() * 5), build: g() * .6 + (ln === 'df' ? .25 : ln === 'mf' ? -.1 : 0) };
}
/* لاعب محفوظ من نسخة أقدم بلا رقم وجه: نختار له وجهاً ثابتاً من مجموعته */
function fixHead(p) { const L = p.look; if (!(Number.isInteger(L.head) && L.head >= 0 && L.head < 32)) { L.dark = L.tile >= 5; const pool = L.dark ? HEADS.af : HEADS[p.reg] || HEADS.eu; L.head = pool[hash(String(p.id)) % pool.length]; } return p; }
function makeMan(seed, name, ln, T, less = 0) {
  const r = seeded(seed), ab = abilities(ln, T, r, less), look = faceOf(seed, T.r, ln); return { id: seed, name, ln, reg: T.r, ab, look, ovr: rating(ln, ab), age: 19 + (r() * 14 | 0) };
}
const _ros = {};
function rosterOf(T) {
  if (T.squad) return T.squad; if (_ros[T.id]) return _ros[T.id]; const h = hash(T.id), r = seeded(h), names = [...NAMES[T.r]]; for (let i = names.length - 1; i > 0; i--) { const j = r() * (i + 1) | 0; [names[i], names[j]] = [names[j], names[i]]; }
  const men = [...LINEUP, ...BENCH].map((ln, i) => makeMan(hash(T.id + i), names[i], ln, T, i < 11 ? 0 : 3)), use = {};
  /* لا يتكرر وجه في الفريق ما دام في منطقته وجه لم يُستعمل */
  for (const p of men) { const L = p.look, pool = L.dark ? HEADS.af : HEADS[T.r], k = pool.indexOf(L.head); let b = L.head; for (let i = 0; i < pool.length; i++) { const h = pool[(k + i) % pool.length]; if ((use[h] || 0) < (use[b] || 0)) b = h; } L.head = b; use[b] = (use[b] || 0) + 1; }
  return _ros[T.id] = men;
}
const REFEREE = { tile: 1, head: HEAD_REF, skin: '#d9a679', hair: '#17110e', eye: 0, style: 1, beard: [.1, 0], id: new Array(AXES).fill(0), tone: 1, boot: '#111111', h: 181, build: 0 };
