/* تخصيص التحكم: وضع اللعب، حجم الأزرار وأماكنها، حساسية العصا */
const padOpts = () => `<div class="opt"><span>المساعدة</span>${seg('assist', TUNE.assist.map((a, i) => [i, a.n]))}<p class="hint">${['التمرير والتسديد يختاران الأفضل، والضغط والتبديل تلقائيان.', 'أنت تختار الاتجاه والقوة، واللعبة تصحح القليل.', 'الكرة تذهب حيث تشير العصا وبالقوة التي ضغطتها، والتبديل بيدك.'][opt.assist] || ''}</p></div><div class="opt duo"><span>تبديل اللاعب في الدفاع</span>${seg('asw', [['lvl', 'حسب المساعدة'], ['on', 'تلقائي'], ['half', 'أقل'], ['off', 'يدوي']])}</div><div class="opt"><span>حساسية العصا</span>${seg('sens', [[0, 'هادئة'], [1, 'عادية'], [2, 'سريعة']])}</div><div class="opt"><span>عصا الحركة</span>${seg('stick', [['float', 'تتبع إصبعك'], ['fixed', 'ثابتة']])}</div><div class="opt"><span>حجم الأزرار</span>${seg('bsize', [[0, 'صغير'], [1, 'عادي'], [2, 'كبير']])}</div><div class="opt"><span>لغة الأزرار</span>${seg('blang', [['ar', 'عربي'], ['en', 'English']])}</div><div class="opt"><span>أزرار إضافية</span>${seg('more', [[0, 'لا'], [1, 'نعم']])}<p class="hint">تظهر عالية ومهارة وانطلاقة وانزلاق وثنائي بجانب الأزرار الأساسية. وكلها تعمل بالسحب دون إظهارها.</p></div><div class="opt"><span>أماكن الأزرار</span><div class="seg"><button data-a="pad">رتّبها بنفسك</button></div></div>`;
let padSel = 'shoot', drag = null;
/* الإزاحة تُحفظ كنسبة من الشاشة لتبقى صحيحة إذا تغيّر الهاتف */
function applyPad() {
  const k = padK = portrait() ? clamp(innerWidth / 440, .74, 1.2) : clamp(innerHeight / 400, .84, 1.55); $('pad').style.setProperty('--k', k); for (const b of BT) { const [x, y, s] = opt.pos[b] || [0, 0, 1], e = $('b-' + b).style; e.setProperty('--x', x * innerWidth / k + 'px'); e.setProperty('--y', y * innerHeight / k + 'px'); e.setProperty('--s', s * [.85, 1, 1.15][opt.bsize]); $('b-' + b).classList.toggle('sel', view === 'pad' && b === padSel); }
}
V.pad = () => `<div class="lay"><div class="bar"><p>اسحب أي زر إلى مكانه. المس زراً ثم غيّر حجمه.</p><button data-a="padSize" data-v="1.1">أكبر</button><button data-a="padSize" data-v="0.91">أصغر</button><button data-a="padReset">الوضع الأصلي</button><button class="ok" data-a="back">تم</button></div></div>`;
function padEdit(on) {
  if (document.body.classList.contains('edit') === on) return; document.body.classList.toggle('edit', on); hud.hidden = false;
  if (on) { fillPads(opt.more ? ATT : { ...ATT, lob: DEF.lob }); const [x, y] = stickHome(); SK.style.transform = `translate(${x}px,${y}px) scale(${Math.max(1, padK)})`; SK.style.opacity = 1; } set = null; applyPad();
}
function padSize(f) { const p = opt.pos[padSel] || [0, 0, 1]; opt.pos[padSel] = [p[0], p[1], clamp(p[2] * f, .7, 1.6)]; save('opt', opt); applyPad(); }
for (const b of BT) {
  const e = $('b-' + b); e.addEventListener('pointerdown', v => { if (view !== 'pad') return; const p = opt.pos[b] || [0, 0, 1], r = e.getBoundingClientRect(); padSel = b; drag = { b, id: v.pointerId, x: v.clientX, y: v.clientY, p: [...p], r }; applyPad(); });
  e.addEventListener('pointermove', v => { if (!drag || drag.id !== v.pointerId || drag.b !== b) return; const { r, p } = drag, dx = clamp(v.clientX - drag.x, 4 - r.left, innerWidth - 4 - r.right), dy = clamp(v.clientY - drag.y, 60 - r.top, innerHeight - 4 - r.bottom); opt.pos[b] = [p[0] + dx / innerWidth, p[1] + dy / innerHeight, p[2]]; applyPad(); });
  for (const n of ['pointerup', 'pointercancel']) e.addEventListener(n, () => { if (drag && drag.b === b) { drag = null; save('opt', opt); } });
}
addEventListener('resize', applyPad);
