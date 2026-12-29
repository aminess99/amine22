/* التحكم باللمس والفأرة ولوحة المفاتيح. الأزرار تتبدل حسب حالة المباراة، ولا تجتمع أزرار الهجوم والدفاع */
const st = { id: null, ox: 0, oy: 0, x: 0, y: 0 }, keys = {}, held = {};
/* أماكن الأزرار: الأربعة الكبيرة shoot وthrough وpass وsprint، ثم lob (مكان «تبديل»)، والأخيران يظهران من الإعدادات */
const BT = ['shoot', 'pass', 'through', 'lob', 'sprint', 'skill', 'dash'];
/* كل زر: [الاسم، بالإنجليزية، الأمر، السحبات، إضافي؟]. الأمر: ~ شحن قوة ثم تنفيذ عند رفع الإصبع، + يعمل ما دام مضغوطاً، وغير ذلك فوراً.
   السحبات (u أعلى، d أسفل، l r الجانبان، D أسفل بعيداً): كلمة = نوع اللعبة، > أمر آخر عند الرفع، ! أمر فوري، + يعمل أثناء السحب */
const SH = { l: 'curve', r: 'curve', u: 'chip', d: 'low', D: 'power' }, PS = { u: '>lob', d: 'power', l: 'one', r: 'one' }, HIGH = ['عالية', 'Lofted', 'lob~', , 1], AIR = ['عالية', 'Lofted', 'lob~', { d: 'low' }, 1], RUN = ['اندفاع', 'Dash', '+sprint', { l: '!skill', r: '!skill', u: '!skill', d: '!skill' }];
const ATT = { shoot: ['تسديد', 'Shoot', 'shoot~', SH], through: ['بينية', 'Through', 'through~', { u: 'chip', d: 'power' }], pass: ['تمرير', 'Pass', 'pass~', PS], sprint: RUN, lob: AIR, skill: ['مهارة', 'Skill', 'skill', , 1], dash: ['انطلاقة', 'Burst', 'dash', , 1] };
/* الكرة معنا في ثلثنا الدفاعي: «تسديد» يصير «إبعاد» */
const OWN = { ...ATT, shoot: ['إبعاد', 'Clear', 'clear'] }, QUICK = { pass: ['تنفيذ سريع', 'Quick', 'quick'] };
const DEF = { shoot: ['تدخل', 'Tackle', 'tackle', { d: '!slide', l: '!slide', r: '!slide', u: '!slide' }], through: ['مواجهة', 'Match-up', '+jock'], pass: ['ضغط', 'Pressure', '+press', { u: '+double' }], lob: ['تبديل', 'Switch', 'switch'], sprint: ['اندفاع', 'Dash', '+sprint'], skill: ['انزلاق', 'Slide', 'slide', , 1], dash: ['ثنائي', 'Double', '+double', , 1] };
/* الكرات الثابتة: لكل نوع أزراره */
const LONG = n => [...n, 'lob~'], SETS = {
  corner: { shoot: LONG(['عرضية', 'Cross']), pass: ['قصيرة', 'Short', 'pass~'], lob: HIGH },
  freekick: { shoot: ['تسديد', 'Shoot', 'shoot~', SH], through: LONG(['عالية', 'Lofted']), pass: ['تمرير', 'Pass', 'pass~'], lob: HIGH },
  far: { shoot: LONG(['طويلة', 'Long']), pass: ['تمرير', 'Pass', 'pass~'], lob: HIGH },
  throw: { shoot: LONG(['رمية بعيدة', 'Long throw']), pass: ['رمية', 'Throw', 'pass~'], lob: HIGH },
};
SETS.goalkick = SETS.kickoff = SETS.far;
/* كرة ثابتة للخصم: ما تضغطه هنا يعمل لحظة تنفيذها */
const WAIT = { through: DEF.through, pass: ['ضغط', 'Pressure', '+press'], lob: DEF.lob, sprint: DEF.sprint };
/* ركلات الترجيح: المسدد يصوّب بالعصا ثم يشحن. الحارس يختار جهة القفز وارتفاعه */
const PEN = { shoot: ['تسديد', 'Shoot', 'shoot~', { u: 'chip', d: 'low', D: 'power' }] }, KEEP = { shoot: ['عالياً', 'High', 'kh'], pass: ['يسار', 'Left', 'kl'], sprint: ['يمين', 'Right', 'kr'] }, NONE = {};
const FN = { curve: 'مقوسة', chip: 'ساقطة', low: 'أرضية', power: 'قوية', one: 'مرّر وانطلق', '>lob': 'عالية' }, FE = { curve: 'Curl', chip: 'Chip', low: 'Low', power: 'Power', one: 'One-two', '>lob': 'Lofted' };
let set = null; const attacking = () => { const b = m.ball; if (m.cfg.solo) return true; return b.owner ? b.owner.team === 0 : b.lastTeam === 0; };
const ownThird = () => { const x = m.ball.x * (m.dir[0] || 1); return !m.cfg.solo && x < (set === OWN ? -21 : -25); };
const setPad = (type, team) => team !== 0 ? WAIT : type === 'freekick' ? Math.hypot(52.5 * m.dir[0] - m.ball.x, m.ball.z) > 38 ? SETS.far : SETS.freekick : SETS[type] || SETS.far;
function padFor() {
  if (m.state === 'pen') { const Q = m.pen; return !Q || Q.ph === 'fly' || Q.ph === 'done' ? NONE : Q.human ? PEN : Q.keep ? KEEP : NONE; }
  if (m.state === 'set' && m.sp) return setPad(m.sp.type, m.sp.team); if (m.state === 'dead') return m.dq && m.dq.quick && m.dq.team === 0 && !m.dq.sent ? QUICK : NONE; if (m.state !== 'play' && !m.cfg.solo) return NONE; if (!attacking()) return DEF;
  /* لا يتبدل معنى الزر وإصبعك عليه */
  const own = ownThird() ? OWN : ATT; return own !== set && (set === ATT || set === OWN) && Object.keys(held).some(k => k !== 'sprint') ? set : own;
}
function pads() { const s = padFor(); if (s !== set) fillPads(s); }
const shown = q => !!q && (!q[4] || !!opt.more), label = q => q[opt.blang === 'en' ? 1 : 0];
/* عند فقد الكرة يبقى الإصبع نافعاً: «تمرير» يصير ضغطاً. وعند كسبها تُلغى الضغطة حتى لا تمرر دون قصد */
function fillPads(s) {
  set = s; kd.x = kd.y = 0; for (const k of Object.keys(held)) if (k !== 'sprint' && !((s === DEF || s === WAIT) && s[k] && s[k][2][0] === '+')) delete held[k]; for (const k in dg) { dg[k].f = ''; dg[k].ox = dg[k].x; dg[k].oy = dg[k].y; }
  for (const k of pid.values()) if (held[k] === undefined && s[k]?.[2][0] === '+') held[k] = 0; /* إصبع ما زال على زر يعمل بالضغط المستمر */
  for (const k of BT) { const b = $('b-' + k), q = s[k]; b.hidden = !shown(q); b.classList.toggle('dn', !b.hidden && held[k] !== undefined); b.classList.remove('lock'); b.dataset.f = ''; if (b.hidden) continue; const f = q[3] || {}, t = label(q); b.children[0].textContent = t; b.children[0].className = t.length > 6 ? 'long' : ''; b.dataset.ar = k === 'sprint' ? '' : Object.keys(f).join(''); }
  applyPad();
}
const act = (k, S = set) => S && S[k] ? S[k][2] : '';
/* padK: مقياس الأزرار والعصا حسب الشاشة، تحسبه applyPad */
let padK = 1;
/* dg: أين الإصبع بالنسبة إلى مكان لمسه، وأي سحبة اختار. kd: قرار الحارس */
const dg = {}, kd = { x: 0, y: 0 }; let tapT = -9, kt = 0;
const live = () => m && mode === 'play' && !paused && !rep && !view && !cine.k;
const down = k => {
  if (!live() || held[k] !== undefined) return; const a = act(k); if (!a) return; Sound.start(); held[k] = 0; $('b-' + k).classList.add('dn');
  if (a[0] === 'k') { if (a === 'kh') kd.y = kd.y ? 0 : -1; else { const x = a === 'kr' ? 1 : -1; kd.x = kd.x === x ? 0 : x; } for (const q of ['shoot', 'pass', 'sprint']) $('b-' + q).classList.toggle('lock', { kh: kd.y < 0, kl: kd.x < 0, kr: kd.x > 0 }[act(q)] || false); }
  else if (!/[~+]/.test(a)) { m.cmd(a); if (a === 'quick' && m.dq) { m.dq.sent = true; toast('تنفيذ سريع', 700); } }
  if (k === 'sprint' && a === '+sprint') { const now = performance.now() / 1000; if (now - tapT < TUNE.pad.dbl) { m.cmd('dash'); tapT = -9; } else tapT = now; } /* لمستان على الاندفاع: انطلاقة */
};
const up = k => { const b = $('b-' + k); b.dataset.f = ''; if (held[k] === undefined) { delete dg[k]; return; } const t = held[k], a = act(k), w = flick(k); delete held[k]; delete dg[k]; b.classList.remove('dn'); if (!m || paused || rep || cine.k) return; if (a.endsWith('~')) { const v = power(t, k); if (w[0] === '>') m.cmd(w.slice(1), v); else m.cmd(a.slice(0, -1), v, undefined, w); } };
/* نوع اللعبة من سحب الإصبع عن الزر وهو مضغوط. وعلى لوحة المفاتيح: Q مقوسة، E ساقطة، T أرضية، R قوية */
const dirOf = d => { const D = TUNE.pad.drag, X = d.x - d.ox, Y = d.y - d.oy, x = Math.abs(X), y = Math.abs(Y); return x < D && y < D ? '' : x > y ? X > 0 ? 'r' : 'l' : Y < 0 ? 'u' : Y > TUNE.pad.far ? 'D' : 'd'; };
function flick(k) { const f = set?.[k]?.[3]; if (!f) return ''; const has = v => Object.values(f).includes(v) ? v : ''; for (const [c, v] of [['KeyQ', 'curve'], ['KeyE', 'chip'], ['KeyT', 'low'], ['KeyR', 'power']]) if (keys[c] && has(v)) return v; const d = dg[k] && dirOf(dg[k]); return d ? f[d] || (d === 'D' ? f.d : '') || '' : ''; }
function dragged(k) { const d = dg[k]; if (!d || held[k] === undefined) return; const w = flick(k), dir = w ? dirOf(d) : ''; $('b-' + k).dataset.f = dir === 'D' ? 'd' : dir; if (w[0] === '!' && live()) { if (d.f !== 'x') m.cmd(w.slice(1), .4, undefined, w === '!skill' ? skillWay(dir) : ''); d.f = k === 'sprint' ? '' : 'x'; d.ox = d.x; d.oy = d.y; $('b-' + k).dataset.f = ''; } }
/* سحبة المهارة: اتجاهها على الشاشة يصير اتجاهاً بالنسبة إلى جري اللاعب: أمام أو خلف أو يمين أو يسار */
const skillWay = c => { const p = m.ctl, X = { l: -1, r: 1 }[c] || 0, Y = { u: -1, d: 1, D: 1 }[c] || 0, d = m.dir[0] || 1, a = angd(tall() ? Math.atan2(-Y * d, X * d) : Math.atan2(X, Y), p.rot), A = Math.abs(a); return A < .7 ? 'f' : A > 2.3 ? 'b' : a > 0 ? 'l' : 'r'; };
const power = (t, k) => { const [a, b] = TUNE.charge[act(k) === 'shoot~' ? 'shoot' : 'pass']; return clamp(a + t / b, 0, 1); };
/* ما الذي يشحنه اللاعب الآن؟ للرسم فوق الملعب */
function charging() { const k = ['shoot', 'pass', 'lob', 'through'].find(q => held[q] !== undefined && act(q).endsWith('~')); if (!k) return null; const w = flick(k); return { k, v: power(held[k], k), a: w[0] === '>' ? w.slice(1) : act(k).slice(0, -1), w }; }
function release() { for (const k of BT) { delete held[k]; delete dg[k]; $('b-' + k).classList.remove('dn'); $('b-' + k).dataset.f = ''; } st.id = null; st.x = st.y = 0; for (const k in keys) keys[k] = false; }
/* كل إصبع مستقل: رقمه يبقى مربوطاً بالزر الذي لمسه حتى يُرفع، ولو خرج عنه */
const pid = new Map(); for (const k of BT) { const b = $('b-' + k); b.innerHTML = '<span></span><i class="u"></i><i class="d"></i><i class="l"></i><i class="r"></i>'; b.addEventListener('pointerdown', e => { if (e.button > 0) return; e.preventDefault(); try { b.setPointerCapture(e.pointerId); } catch { } pid.set(e.pointerId, k); dg[k] = { x: e.clientX, y: e.clientY, ox: e.clientX, oy: e.clientY, f: '' }; down(k); }); b.addEventListener('contextmenu', e => e.preventDefault()); }
addEventListener('pointermove', e => { const k = pid.get(e.pointerId); if (!k || !dg[k]) return; dg[k].x = e.clientX; dg[k].y = e.clientY; dragged(k); }); for (const n of ['pointerup', 'pointercancel']) addEventListener(n, e => { const k = pid.get(e.pointerId); if (!k) return; pid.delete(e.pointerId); if (n === 'pointercancel') delete held[k]; else if (dg[k]) { dg[k].x = e.clientX; dg[k].y = e.clientY; dragged(k); /* سحبة خاطفة قد تصل كلها مع رفع الإصبع */ } up(k); if (n === 'pointercancel') $('b-' + k).classList.remove('dn'); });
const T = $('touch'), SK = $('stick'); T.addEventListener('pointerdown', e => { if (mode !== 'play') return; if (st.id !== null || e.button > 0 || e.clientX > innerWidth * .56) return; st.id = e.pointerId; try { T.setPointerCapture(e.pointerId); } catch { } [st.ox, st.oy] = opt.stick === 'fixed' ? stickHome() : [clamp(e.clientX, 70, innerWidth), clamp(e.clientY, 80, innerHeight - 68)]; st.x = st.y = 0; });
T.addEventListener('pointermove', e => { if (e.pointerId !== st.id) return; const R = TUNE.stick.R[opt.sens] * Math.max(1, padK); let x = (e.clientX - st.ox) / R, y = (e.clientY - st.oy) / R; const l = Math.hypot(x, y); if (l > 1) { if (l > 1.5 && opt.stick === 'float') { st.ox += (x - x / l * 1.5) * R; st.oy += (y - y / l * 1.5) * R; } x /= l; y /= l; } st.x = x; st.y = y; }); for (const n of ['pointerup', 'pointercancel']) T.addEventListener(n, e => { if (e.pointerId === st.id) { st.id = null; st.x = st.y = 0; } });
const KM = { KeyJ: 'pass', KeyK: 'shoot', KeyI: 'through', KeyL: 'lob', ShiftLeft: 'sprint', ShiftRight: 'sprint', KeyU: 'skill', KeyO: 'dash', Space: 'pass' };
addEventListener('keydown', e => { if (e.repeat) { if (!view) e.preventDefault(); return; } if (e.code === 'Escape' || e.code === 'KeyP') { if (skipNow()) { } else if (mode === 'play' && !view) doPause(); else if (view === 'pause') A.resume(); else if (PANELS.includes(view)) A.back(); return; } if (view) return; if ((rep || cine.k === 'intro') && (e.code === 'Space' || e.code === 'Enter')) { skipNow(); return; } keys[e.code] = true; if (KM[e.code]) { e.preventDefault(); down(KM[e.code]); } else if (e.code.startsWith('Arrow')) e.preventDefault(); });
addEventListener('keyup', e => { keys[e.code] = false; if (KM[e.code]) up(KM[e.code]); }); addEventListener('blur', release);
const doPause = () => { if (m.state === 'end' || m.state === 'half') return; paused = !m.online; show('pause'); };
$('bpause').addEventListener('click', doPause); addEventListener('pagehide', () => running(false)); document.addEventListener('visibilitychange', () => { if (mode === 'play') running(!document.hidden); if (document.hidden) { if (mode === 'play' && !view && !rep) doPause(); Sound.ctx?.suspend(); } else Sound.ctx?.resume(); });
const skipNow = () => { if (cine.k === 'intro') cineStop(); else if (cine.k === 'sub') cineSubEnd(); else if (rep) endReplay(); else return false; return true; }; $('skip').addEventListener('click', skipNow); document.addEventListener('touchmove', e => { if (!e.target.closest('.body,.card,.side,.sheet')) e.preventDefault(); }, { passive: false });
const stickHome = () => { const k = Math.max(1, padK); return portrait() ? [92 * k, innerHeight - 100 * k] : [104 * k, innerHeight - 98 * k]; };
const portrait = () => innerHeight > innerWidth, tall = () => portrait() || camCfg().view === 'goal';
/* العصا: منطقة ميتة، ومنحنى يجعل المشي سهلاً، وتنعيم قصير للاتجاه لا يؤخر الانعطاف الحاد */
const sf = { x: 0, y: 0 };
function shape(x, y, h) {
  const S = TUNE.stick, l = Math.hypot(x, y), g = l < S.dead ? 0 : Math.pow(Math.min(1, (l - S.dead) / (1 - S.dead)), S.curve) / l, X = x * g, Y = y * g, back = X * sf.x + Y * sf.y < 0 || !g; const k = back ? 1 : 1 - Math.exp(-h / S.smooth[opt.sens] * (1 + 1.6 * Math.min(1, Math.hypot(X - sf.x, Y - sf.y)))) /* تغيير كبير في الاتجاه يصل أسرع، والاهتزاز الصغير يبقى منعماً */;
  sf.x += (X - sf.x) * k; sf.y += (Y - sf.y) * k; return [sf.x, sf.y];
}
function input(h) {
  let x = st.x, y = st.y; const k = (a, b) => (keys[a] || keys[b] ? 1 : 0); const kx = k('ArrowRight', 'KeyD') - k('ArrowLeft', 'KeyA'), ky = k('ArrowDown', 'KeyS') - k('ArrowUp', 'KeyW'); kt = kx || ky ? Math.min(1, kt + h / TUNE.pad.keys) : 0; if (kx || ky) { const l = Math.hypot(kx, ky) / (.4 + .6 * kt); x = kx / l; y = ky / l; } if (set === KEEP && Math.hypot(x, y) < .35) { x = kd.x; y = kd.y; }
  const rx = x, ry = y, I = m.inp, d = m.dir[0] || 1; [x, y] = shape(x, y, h); I.sx = x; I.sy = y; I.mag = Math.min(1, Math.hypot(x, y)); if (tall()) { I.x = -y * d; I.z = x * d; } else { I.x = x; I.z = y; }
  for (const q in held) held[q] += h; const on = n => { for (const q in held) if (act(q) === '+' + n || flick(q) === '+' + n) return true; return false; }; I.sprint = on('sprint'); I.press = on('press'); I.double = on('double'); I.jock = on('jock');
  const c = charging(), P = $('pow'); P.style.opacity = c ? 1 : 0; if (c) { P.firstElementChild.style.width = c.v * 100 + '%'; P.className = c.a === 'shoot' && c.v > .9 ? 'hi' : ''; P.lastElementChild.textContent = (opt.blang === 'en' ? FE : FN)[c.w] || ''; $('b-' + c.k).style.setProperty('--p', c.v.toFixed(3)); }
  { const p = m.ctl; $('b-dash').classList.toggle('cool', (set === ATT || set === OWN) && !!p && (p.dashCd > 0 || p.stam < TUNE.dash.min)); $('b-skill').classList.toggle('cool', (set === ATT || set === OWN) && !!p && p.skillCd > 0); $('b-sprint').classList.toggle('cool', act('sprint') === '+sprint' && !!p && p.stam < TUNE.dash.min); }
  const [hx, hy] = stickHome(), px = st.id !== null ? st.ox : hx, py = st.id !== null ? st.oy : hy; SK.style.transform = `translate(${px}px,${py}px) scale(${Math.max(1, padK)})`; SK.firstElementChild.style.transform = `translate(${rx * 46}px,${ry * 46}px)`; SK.style.opacity = st.id !== null ? 1 : .55;
}
