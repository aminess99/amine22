/* بطاقات اللاعبين: الندرة والسعر والتدريب والخبرة. لا شيء يُشترى بمال حقيقي */
const RAR = [[0, 'عادي', '#8b8794'], [70, 'مميز', '#2f7fb8'], [77, 'نخبة', '#c9931a'], [85, 'أسطورة', '#8a2be2']], rarity = o => RAR.reduce((r, x) => o >= x[0] ? x : r);
const GROW = { gk: ['gk', 'gk', 'gk', 'pas'], df: ['def', 'def', 'pas', 'pace'], mf: ['pas', 'dri', 'def', 'pas'], fw: ['sho', 'dri', 'pace', 'sho'] }, OVR_MAX = 95;
/* الصغير في السن يتطور أكثر */
const potOf = (o, age, r) => Math.min(OVR_MAX, o + Math.round(clamp((30 - age) * .9, 1, 10) + r * 4));
const price = p => Math.round(120 * 1.155 ** (p.ovr - 60) * (1.25 - (p.age - 19) * .035) * (1 + (p.pot - p.ovr) * .012) / 10) * 10, sellPrice = p => Math.round(price(p) * .055) * 10;
const trainCost = p => Math.round(80 * 1.13 ** (p.ovr - 60) / 10) * 10, xpNeed = p => 60 + (p.lv || 0) * 25;
const card = (p, r) => ({ id: p.id, name: p.name, ln: p.ln, reg: p.reg, ab: { ...p.ab }, look: p.look, age: p.age, ovr: p.ovr, pot: potOf(p.ovr, p.age, r), lv: 0, xp: 0, app: 0, g: 0, a: 0 });
/* مستوى واحد = نقطة في التقييم */
function levelUp(p) {
  if (p.ovr >= p.pot) return false; const goal = p.ovr + 1, k = GROW[p.ln]; for (let i = 0; i < 40 && rating(p.ln, p.ab) < goal; i++) { const a = k[i % k.length]; p.ab[a] = Math.min(98, p.ab[a] + 1); } p.ovr = Math.max(goal, rating(p.ln, p.ab)); p.lv = (p.lv || 0) + 1; return true;
}
function gainXp(p, n) { let up = 0; p.xp += n; while (p.xp >= xpNeed(p) && p.ovr < p.pot) { p.xp -= xpNeed(p); levelUp(p); up++; } if (p.ovr >= p.pot) p.xp = 0; return up; }
/* لاعب جديد بتقييم مطلوب */
function rookie(r, ln, want, used, reg) {
  reg = reg || ['ar', 'af', 'la', 'eu', 'as'][r() * 5 | 0]; const free = NAMES[reg].filter(n => !used.has(n)), name = (free.length ? free : NAMES[reg])[r() * (free.length || NAMES[reg].length) | 0]; used.add(name);
  const id = r() * 4294967295 >>> 0; let lo = 35, hi = 99, man; for (let i = 0; i < 9; i++) { const v = (lo + hi) / 2; man = makeMan(id, name, ln, { r: reg, att: v, mid: v, def: v }); if (man.ovr < want) lo = v; else hi = v; } return card(man, r());
}
