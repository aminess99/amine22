/* الدوري: 8 فرق، 14 جولة ذهاباً وإياباً، وأربع درجات بصعود وهبوط */
const CLUBS = [['نجوم الميناء', '#0d3b8c', '#f3c71c', 'stripes', 'ar'], ['صقور الواحة', '#1b1b22', '#e07a17', 'sash', 'ar'], ['رياح الشمال', '#f5f5f3', '#3aa0d8', 'hoops', 'eu'], ['أبناء القلعة', '#7a1538', '#f2e3c0', 'half', 'eu'], ['برق الساحل', '#f3d21c', '#1b1b22', 'chest', 'la'], ['فرسان التل', '#0b6b3a', '#ffffff', 'stripes', 'af'], ['أمواج الخليج', '#17a398', '#0b3a4a', 'side', 'ar'], ['ذئاب الغابة', '#3a4a3a', '#b8d94a', 'chest', 'eu'], ['نسور الوادي', '#ffffff', '#c8102e', 'half', 'la'], ['رعد الجنوب', '#5b2a86', '#f0f0f0', 'sash', 'af'], ['شباب المنارة', '#e07a17', '#ffffff', 'side', 'as'], ['أسود الهضبة', '#8a5a34', '#f3c71c', 'hoops', 'af'], ['سهام الصحراء', '#d9b36a', '#7a1538', 'stripes', 'ar'], ['عمالقة الجسر', '#c8102e', '#1b1b22', 'hoops', 'la'], ['كوكب النهر', '#79b8e6', '#14306b', 'chest', 'as']];
const DIV = [null, { n: 'الدرجة الأولى', s: 84, k: 2.4 }, { n: 'الدرجة الثانية', s: 78, k: 1.7 }, { n: 'الدرجة الثالثة', s: 71, k: 1.25 }, { n: 'الدرجة الرابعة', s: 64, k: 1 }], PRIZE = [1600, 1000, 650, 450, 320, 240, 180, 120], ROUNDS = 14;
const kitPair = (a, b, pat) => { const lum = h => rgbOf(h).reduce((s, v, i) => s + v * [.3, .59, .11][i], 0), num = c => lum(c) > 140 ? '#14161c' : '#ffffff'; return { home: { a, b, pat, sh: b, so: a, num: num(a) }, away: { a: lum(a) > 170 ? '#24262e' : '#f4f4f2', b: a, pat: 'side', sh: lum(a) > 170 ? '#24262e' : '#f4f4f2', so: a, num: lum(a) > 170 ? '#ffffff' : '#14161c' } }; };
const rgbOf = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16));
const clubTeam = (i, div, sea) => { const [n, a, b, pat, r] = CLUBS[i], q = seeded(hash(n + div + sea)), s = DIV[div].s, v = () => Math.round(s + (q() - .5) * 8); return { id: `c${i}d${div}s${sea}`, n, r, att: v(), mid: v(), def: v(), ...kitPair(a, b, pat) }; };
/* جدول الجولات بطريقة الدوران */
function fixtures() { const o = [0, 1, 2, 3, 4, 5, 6, 7], R = []; for (let r = 0; r < 7; r++) { R.push([0, 1, 2, 3].map(k => (r + k) % 2 ? [o[7 - k], o[k]] : [o[k], o[7 - k]])); o.splice(1, 0, o.pop()); } return [...R, ...R.map(l => l.map(([a, b]) => [b, a]))]; }
function newLeague(div, sea, r) { const ids = CLUBS.map((_, i) => i); for (let i = ids.length - 1; i > 0; i--) { const j = r() * (i + 1) | 0;[ids[i], ids[j]] = [ids[j], ids[i]]; } return { div, sea, round: 0, clubs: ids.slice(0, 7), t: Array.from({ length: 8 }, () => ({ w: 0, d: 0, l: 0, f: 0, a: 0 })), last: [] }; }
const poisson = l => { let k = 0, p = 1; const L = Math.exp(-l); do { k++; p *= Math.random(); } while (p > L && k < 12); return k - 1; };
const simScore = (x, y) => { const d = (x - y) / 14; return [poisson(clamp(1.35 * Math.exp(d) + .12, .2, 5)), poisson(clamp(1.35 * Math.exp(-d), .2, 5))]; };
const points = t => t.w * 3 + t.d, table = L => L.t.map((t, i) => ({ i, ...t, p: points(t) })).sort((x, y) => y.p - x.p || (y.f - y.a) - (x.f - x.a) || y.f - x.f || x.i - y.i);
const leagueFx = L => fixtures()[L.round]; const myFx = L => leagueFx(L).find(f => f.includes(0));
const put = (L, i, f, a) => { const t = L.t[i]; t.f += f; t.a += a; f > a ? t.w++ : f < a ? t.l++ : t.d++; };
/* الفريق 0 هو ناديك */
function playRound(L, my, opp) {
  L.last = leagueFx(L).map(([h, a]) => { let s; if (h === 0) s = [my, opp]; else if (a === 0) s = [opp, my]; else { const S = i => ovr(clubTeam(L.clubs[i - 1], L.div, L.sea)); s = simScore(S(h) + 1.5, S(a)); } put(L, h, s[0], s[1]); put(L, a, s[1], s[0]); return [h, a, ...s]; }); L.round++; return L.round >= ROUNDS;
}
