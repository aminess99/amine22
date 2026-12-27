/* التحكم باللمس ولوحة المفاتيح */
const st = { id: null, ox: 0, oy: 0, x: 0, y: 0 }, keys = {}, held = {}, IC = { pass: 'M4 12h14M13 6l6 6-6 6', shoot: 'M3 5h18v14M3 5v14M8 19l6-7M14 12h-4M14 12v4', through: 'M4 19L18 5M10 5h8v8M4 11v8h8', lob: 'M3 18Q12 0 20 15M20 15l-6-1M20 15l1-6', sprint: 'M5 5l7 7-7 7M12 5l7 7-7 7', skill: 'M18 8a7 7 0 1 0 1 6M19 4v5h-5', press: 'M12 3v11M7 10l5 5 5-5M5 20h14', slide: 'M3 19h18M5 14l8-3 7 4M11 6h.01', two: 'M8 4v10M4 10l4 4 4-4M16 4v10M12 10l4 4 4-4M4 20h16', sw: 'M4 8h14l-4-4M20 16H6l4 4', tackle: 'M4 19l7-7M9 6l9 9M15 4l5 5M4 12v7h7', jock: 'M12 21V10M7 14l5-5 5 5M5 4h14', dash: 'M3 8h7M3 12h5M3 16h7M12 5l8 7-8 7' };
const BT = ['shoot', 'pass', 'through', 'lob', 'sprint', 'skill', 'dash'];
/* كل زر: [الرسم، الاسم، الأمر]. الأمر يذهب إلى المحرك عند اللمس، أو عند رفع الإصبع إن كان له شحن قوة. ما يبدأ بـ + يعمل ما دام مضغوطاً */
const ATT = { shoot: ['shoot', 'تسديد', 'shoot~'], pass: ['pass', 'تمرير', 'pass~'], through: ['through', 'بينية', 'through~'], lob: ['lob', 'عالية', 'lob~'], sprint: ['sprint', 'ركض', '+sprint'], skill: ['skill', 'مهارة', 'skill'], dash: ['dash', 'اندفاع', 'dash'] };
const DEF = { shoot: ['tackle', 'تدخل', 'tackle'], pass: ['press', 'ضغط', '+press'], through: ['two', 'ثنائي', '+double'], lob: ['sw', 'تبديل', 'switch'], sprint: ['sprint', 'ركض', '+sprint'], skill: ['slide', 'انزلاق', 'slide'], dash: ['jock', 'تراجع', '+jock'] };
const PEN = { shoot: ['shoot', 'تسديد', 'shoot~'] }, NONE = {};
let set = null; const attacking = () => { const b = m.ball; if (m.cfg.solo) return true; if (m.state === 'set') return m.sp.team === 0; return b.owner ? b.owner.team === 0 : b.lastTeam === 0; };
function pads() { const s = m.state === 'pen' ? (m.pen.human ? PEN : NONE) : attacking() ? ATT : DEF; if (s === set) return; fillPads(s); }
/* عند فقد الكرة يبقى الإصبع نافعاً: «تمرير» يصير ضغطاً. وعند كسبها تُلغى الضغطة حتى لا تمرر دون قصد */
function fillPads(s) { set = s; for (const k of Object.keys(held)) if (k !== 'sprint' && !(s === DEF && DEF[k][2][0] === '+')) delete held[k]; sm.x = sm.y = 0; for (const k of BT) { const b = $('b-' + k), q = s[k]; b.hidden = !q; b.classList.toggle('dn', held[k] !== undefined); if (q) { b.children[0].innerHTML = `<path d="${IC[q[0]]}"/>`; b.children[1].textContent = q[1]; } } applyPad(); }
const act = (k, S = set) => S && S[k] ? S[k][2] : '';
let tapT = -9;
const down = k => {
  if (!m || mode !== 'play' || paused || rep || view || cine.k || held[k] !== undefined) return; Sound.start(); held[k] = 0; $('b-' + k).classList.add('dn'); const a = act(k); if (a && !/[~+]/.test(a)) m.cmd(a);
  if (k === 'sprint') { const now = performance.now() / 1000; if (now - tapT < TUNE.pad.dbl) { m.cmd('dash'); tapT = -9; } else tapT = now; } /* لمستان على الركض: اندفاع */
};
const up = k => { if (held[k] === undefined) return; const t = held[k], a = act(k), w = k === 'shoot' ? shotMod() : ''; delete held[k]; $('b-' + k).classList.remove('dn'); if (k === 'shoot') sm.x = sm.y = 0; if (!m || paused || rep || cine.k) return; if (a.endsWith('~')) m.cmd(a.slice(0, -1), power(t, k), undefined, w); };
/* نوع التسديدة: اسحب إصبعك عن الزر وأنت ضاغط. للجانب مقوسة، لأعلى ساقطة، لأسفل قوية. أو Q وE وR مع K */
const sm = { x: 0, y: 0 }, SHOT = { curve: 'مقوسة', chip: 'ساقطة', power: 'قوية' };
const shotMod = () => { if (m?.state === 'pen') return ''; const D = TUNE.pad.drag, X = Math.abs(sm.x), Y = Math.abs(sm.y); return keys.KeyQ || X > D && X > Y ? 'curve' : keys.KeyE || sm.y < -D ? 'chip' : keys.KeyR || sm.y > D ? 'power' : ''; };
const power = (t, k) => { const [a, b] = TUNE.charge[k === 'shoot' ? 'shoot' : 'pass']; return clamp(a + t / b, 0, 1); };
function release() { for (const k in held) { delete held[k]; $('b-' + k).classList.remove('dn'); } st.id = null; st.x = st.y = 0; for (const k in keys) keys[k] = false; }
for (const k of BT) { const b = $('b-' + k); b.addEventListener('pointerdown', e => { e.preventDefault(); try { b.setPointerCapture(e.pointerId); } catch { } b.px = e.clientX; b.py = e.clientY; down(k); }); if (k === 'shoot') b.addEventListener('pointermove', e => { if (held.shoot === undefined) return; sm.x = e.clientX - b.px; sm.y = e.clientY - b.py; }); for (const n of ['pointerup', 'pointercancel']) b.addEventListener(n, () => up(k)); b.addEventListener('contextmenu', e => e.preventDefault()); }
const T = $('touch'), SK = $('stick'); T.addEventListener('pointerdown', e => { if (mode !== 'play') return; if (st.id !== null || e.clientX > innerWidth * .56) return; st.id = e.pointerId; try { T.setPointerCapture(e.pointerId); } catch { } [st.ox, st.oy] = opt.stick === 'fixed' ? stickHome() : [clamp(e.clientX, 70, innerWidth), clamp(e.clientY, 80, innerHeight - 68)]; st.x = st.y = 0; });
T.addEventListener('pointermove', e => { if (e.pointerId !== st.id) return; const R = TUNE.stick.R[opt.sens]; let x = (e.clientX - st.ox) / R, y = (e.clientY - st.oy) / R; const l = Math.hypot(x, y); if (l > 1) { if (l > 1.5 && opt.stick === 'float') { st.ox += (x - x / l * 1.5) * R; st.oy += (y - y / l * 1.5) * R; } x /= l; y /= l; } st.x = x; st.y = y; }); for (const n of ['pointerup', 'pointercancel']) T.addEventListener(n, e => { if (e.pointerId === st.id) { st.id = null; st.x = st.y = 0; } });
const KM = { KeyJ: 'pass', KeyK: 'shoot', KeyI: 'through', KeyL: 'lob', ShiftLeft: 'sprint', ShiftRight: 'sprint', KeyU: 'skill', KeyO: 'dash', Space: 'pass' };
addEventListener('keydown', e => { if (e.repeat) { if (!view) e.preventDefault(); return; } if (e.code === 'Escape' || e.code === 'KeyP') { if (skipNow()) { } else if (mode === 'play' && !view) doPause(); else if (view === 'pause') A.resume(); else if (PANELS.includes(view)) A.back(); return; } if (view) return; if ((rep || cine.k === 'intro') && (e.code === 'Space' || e.code === 'Enter')) { skipNow(); return; } keys[e.code] = true; if (KM[e.code]) { e.preventDefault(); down(KM[e.code]); } else if (e.code.startsWith('Arrow')) e.preventDefault(); });
addEventListener('keyup', e => { keys[e.code] = false; if (KM[e.code]) up(KM[e.code]); }); addEventListener('blur', release);
const doPause = () => { if (m.state === 'end' || m.state === 'half') return; paused = !m.online; show('pause'); };
$('bpause').addEventListener('click', doPause); addEventListener('pagehide', () => running(false)); document.addEventListener('visibilitychange', () => { if (mode === 'play') running(!document.hidden); if (document.hidden) { if (mode === 'play' && !view && !rep) doPause(); Sound.ctx?.suspend(); } else Sound.ctx?.resume(); });
const skipNow = () => { if (cine.k === 'intro') cineStop(); else if (rep) endReplay(); else return false; return true; }; $('skip').addEventListener('click', skipNow); document.addEventListener('touchmove', e => { if (!e.target.closest('.body,.card,.side,.sheet')) e.preventDefault(); }, { passive: false });
const stickHome = () => portrait() ? [92, innerHeight - 100] : [104, innerHeight - 98];
const portrait = () => innerHeight > innerWidth, tall = () => portrait() || camCfg().view === 'goal';
/* العصا: منطقة ميتة، ومنحنى يجعل المشي سهلاً، وتنعيم قصير للاتجاه لا يؤخر الانعطاف الحاد */
const sf = { x: 0, y: 0 };
function shape(x, y, h) {
  const S = TUNE.stick, l = Math.hypot(x, y), g = l < S.dead ? 0 : Math.pow(Math.min(1, (l - S.dead) / (1 - S.dead)), S.curve) / l, X = x * g, Y = y * g, back = X * sf.x + Y * sf.y < 0 || !g; const k = back ? 1 : 1 - Math.exp(-h / S.smooth[opt.sens]);
  sf.x += (X - sf.x) * k; sf.y += (Y - sf.y) * k; return [sf.x, sf.y];
}
function input(h) {
  let x = st.x, y = st.y; const k = (a, b) => (keys[a] || keys[b] ? 1 : 0); const kx = k('ArrowRight', 'KeyD') - k('ArrowLeft', 'KeyA'), ky = k('ArrowDown', 'KeyS') - k('ArrowUp', 'KeyW'); if (kx || ky) { const l = Math.hypot(kx, ky); x = kx / l; y = ky / l; }
  const rx = x, ry = y, I = m.inp, d = m.dir[0] || 1; [x, y] = shape(x, y, h); I.sx = x; I.sy = y; I.mag = Math.min(1, Math.hypot(x, y)); if (tall()) { I.x = -y * d; I.z = x * d; } else { I.x = x; I.z = y; }
  for (const q in held) held[q] += h; const on = n => { for (const q in held) if (act(q) === '+' + n) return true; return false; }; I.sprint = on('sprint'); I.press = on('press'); I.double = on('double'); I.jock = on('jock');
  const c = ['shoot', 'pass', 'lob', 'through'].find(q => held[q] !== undefined && act(q).endsWith('~')), P = $('pow'); P.style.opacity = c ? 1 : 0; if (c) { const v = power(held[c], c), w = c === 'shoot' ? shotMod() : ''; P.firstElementChild.style.width = v * 100 + '%'; P.className = c === 'shoot' && v > .9 ? 'hi' : ''; P.lastElementChild.textContent = SHOT[w] || ''; }
  { const p = m.ctl; $('b-dash').classList.toggle('cool', set === ATT && !!p && (p.dashCd > 0 || p.stam < TUNE.dash.min)); $('b-skill').classList.toggle('cool', set === ATT && !!p && p.skillCd > 0); }
  const [hx, hy] = stickHome(), px = st.id !== null ? st.ox : hx, py = st.id !== null ? st.oy : hy; SK.style.transform = `translate(${px}px,${py}px)`; SK.firstElementChild.style.transform = `translate(${rx * 46}px,${ry * 46}px)`; SK.style.opacity = st.id !== null ? 1 : .55;
}
