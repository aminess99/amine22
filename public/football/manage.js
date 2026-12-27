/* شاشة التشكيلة والتكتيك: تغيير الخطة والأسلوب والتبديلات أثناء المباراة */
let pickSlot = -1; const LN = { gk: 'حارس', df: 'دفاع', mf: 'وسط', fw: 'هجوم' };
const rate = p => Math.round(100 * (p.ln === 'gk' ? p.gk : p.ln === 'df' ? p.def * .6 + p.pace * .2 + p.pas * .2 : p.ln === 'mf' ? p.pas * .45 + p.dri * .2 + p.pace * .15 + p.def * .2 : p.sho * .45 + p.pace * .25 + p.dri * .3));
const tacSegs = () => [['الأسلوب', 'style', Object.entries(STYLES)], ['الضغط', 'press', PRESS.map((n, i) => [i, n])], ['خط الدفاع', 'line', LINES.map((n, i) => [i, n])]].map(([t, k, l]) => `<div class="opt"><span>${t}</span>${seg(k, l)}</div>`).join('');
V.squad = () => {
  const q = m.queue[0], kit = m.kits[0], left = m.subsLeft(0), sel = pickSlot >= 0 ? m.pl[pickSlot] : null, col = v => v > .7 ? '#5fe07a' : v > .5 ? '#ffd84a' : '#ff6a5e';
  const men = m.pl.slice(0, 11).filter(p => !p.off).map(p => { const s = q.find(x => x.slot === p.i), gk = !p.i; return `<button data-a="slot" data-v="${p.i}" aria-pressed="${pickSlot === p.i}" class="${s ? 'out' : ''}" style="left:${7 + (p.base[0] + 1) / 1.64 * 84}%;top:${50 + p.base[1] * 42}%"><i style="background:${gk ? m.gkKits[0].a : kit.a};color:${gk ? '#fff' : kit.num}">${p.num}</i><span>${s ? 'يدخل ' + m.bench[0][s.k].name : p.name}</span><u><b style="width:${p.fit * 100}%;background:${col(p.fit)}"></b></u></button>`; }).join('');
  const bench = m.bench[0].map((p, k) => { const s = q.find(x => x.k === k), can = sel && (p.ln === 'gk') === (sel.i === 0); return `<button data-a="bench" data-v="${k}" class="${s ? 'q' : can && !p.gone ? 'hit' : ''}" ${p.gone || !s && !can ? 'disabled' : ''}><b>${p.num}</b><span>${p.name}${p.gone ? ' (دخل)' : s ? ' (ينتظر)' : ''}</span><small>${LN[p.ln]}</small><b>${rate(p)}</b></button>`; }).join('');
  const hint = sel ? `اختر من يدخل بدل ${sel.name}` : q.length ? 'يدخل البدلاء عند أول توقف للكرة' : left ? 'المس لاعباً في الملعب لتبديله' : 'انتهت التبديلات';
  return `<section class="panel"><header><h2>التشكيلة والتكتيك</h2><button class="x" data-a="back" aria-label="رجوع">${X}</button></header><div class="body"><div class="sq"><div><p class="hint">الشريط تحت اللاعب: لياقته</p><div class="fld">${men}</div><div class="opts">${segs.form()}${tacSegs()}</div></div><div><p class="hint">${hint}. بقي ${left} من ${SUBS}</p><div class="bn">${bench}</div></div></div></div></section>`;
};
function benchTap(k) {
  const s = m.queue[0].find(x => x.k === k); if (s) m.unsub(0, s.slot); else if (pickSlot >= 0 && m.sub(0, pickSlot, k)) pickSlot = -1; refresh();
}
