/* الواجهة والتحكم والكاميرا وحلقة اللعب */
{
  const $ = i => document.getElementById(i), ui = $('ui'), hud = $('hud');
  const load = (k, d) => { try { return Object.assign(d, JSON.parse(localStorage.getItem('saf-' + k) || '{}')); } catch { return d; } }, save = (k, v) => { try { localStorage.setItem('saf-' + k, JSON.stringify(v)); } catch { } };
  const opt = load('opt', { a: 0, b: 8, diff: 1, half: 120, form: '4-3-3', cam: 'side', mute: false, q: '' }), cupS = load('cup', { on: false });
  const pick = a => a[Math.random() * a.length | 0], shuffle = a => { for (let i = a.length - 1; i > 0; i--) { const j = Math.random() * (i + 1) | 0; [a[i], a[j]] = [a[j], a[i]]; } return a; };
  let W, squad, m = null, mode = 'demo', paused = false, frames = [], rep = null, demoT = 0, slow = 0, cupGame = false, recStop = 0;
  /* الهواتف: لا رسوم ثلاثية الأبعاد في القائمة، ونسخة أخف داخل المباراة */
  const phone = matchMedia('(pointer:coarse)').matches || (navigator.deviceMemory || 8) <= 4, safe = load('safe', { low: false, run: false }); let crashed = false;
  if (safe.run) { crashed = true; safe.low = true; opt.q = 'lite'; } /* لم تُغلق آخر مباراة بشكل طبيعي */
  const running = v => { safe.run = v; save('safe', safe); }; running(false); if (!opt.q) opt.q = phone ? 'lite' : 'hi';
  Sound.on = !opt.mute;

  /* ---------- القمصان ---------- */
  const rgb = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16)), cd = (a, b) => { a = rgb(a); b = rgb(b); return Math.hypot(...a.map((v, i) => v - b[i])); };
  let uid = 0; const shirt = k => { const c = 'c' + uid++, P = { stripes: '<path d="M34 10h8v74h-8zM50 10h8v74h-8zM66 10h8v74h-8zM18 10h8v74h-8z"/>', hoops: '<path d="M0 32h100v9H0zM0 52h100v9H0zM0 72h100v9H0z"/>', half: '<path d="M50 0h50v90H50z"/>', side: '<path d="M22 30h7v60h-7zM71 30h7v60h-7zM0 10l22 -3 -8 34H0zM100 10L78 7l8 34h14z"/>', chest: '<path d="M20 38h60v15H20z"/>', sash: '<path d="M62 0h20L38 90H18z"/>' }[k.pat] || ''; return `<svg class="k" viewBox="0 0 100 92" aria-hidden="true"><defs><clipPath id="${c}"><path d="M36 7Q50 17 64 7L84 14 97 38 82 46 77 39V86H23V39L18 46 3 38 16 14Z"/></clipPath></defs><g clip-path="url(#${c})"><path fill="${k.a}" d="M0 0h100v92H0z"/><g fill="${k.b}">${P}<path d="M36 4Q50 21 64 4L60 2H40z"/></g><path d="M66 0h34v92H70z" fill="#0000001c"/></g><path d="M36 7Q50 17 64 7L84 14 97 38 82 46 77 39V86H23V39L18 46 3 38 16 14Z" fill="none" stroke="#1f1b2e" stroke-width="2" stroke-linejoin="round"/></svg>`; };
  const kitsFor = (A, B) => { const a = A.home; let b = B.home; if (cd(a.a, b.a) < 150) b = cd(a.a, B.away.a) > cd(a.a, B.home.a) ? B.away : B.home; return [a, b]; };
  const G = (a, b) => ({ a, b, pat: 'half', sh: a, so: a, num: '#ffffff' }), GKS = [G('#e07a17', '#a9520a'), G('#17a398', '#0c6f68'), G('#7b3fb5', '#4f2380'), G('#c8d11f', '#8a9110')];
  function build(A, B, extra) {
    const teams = [A, B].map(t => ({ ...t, names: shuffle([...NAMES[t.r]]).slice(0, 11) })), M = new Match({ teams, on: onEvent, lazy: true, ...extra });
    M.kits = kitsFor(A, B); const rank = [...GKS].sort((x, y) => Math.min(...M.kits.map(k => cd(k.a, y.a))) - Math.min(...M.kits.map(k => cd(k.a, x.a)))); M.gkKits = rank.slice(0, 2);
    for (const p of M.pl) { const r = teams[p.team].r; p.look = [pick(SKIN[r]), pick(HAIR[r]), pick(['#f4f4f4', '#e5322d', '#1b1b22', '#f3c71c', '#2fb6d9'])]; }
    squad.dress(M); W.paint([M.kits[0].a, M.kits[0].b], [M.kits[1].a, M.kits[1].b]); return M;
  }

  /* ---------- الشاشات ---------- */
  const ART = (() => { const crowd = []; for (let r = 0; r < 7; r++) for (let i = 0; i < 40; i++) crowd.push(`<circle cx="${i * 15.5 + (r % 2) * 7}" cy="${92 + r * 15}" r="5" fill="${['#fff', '#b5121b', '#0b6b3a', '#f7d117', '#d9c9d6'][(i * 7 + r * 5 + (i * r) % 3) % 5]}"/>`); return `<svg class="art" viewBox="0 0 600 420" preserveAspectRatio="xMidYMid slice" aria-hidden="true"><defs><linearGradient id="sk" x2="0" y2="1"><stop stop-color="#2c2f63"/><stop offset="1" stop-color="#ee9a6b"/></linearGradient></defs><path fill="url(#sk)" d="M0 0h600v120H0z"/><path fill="#8d8298" d="M0 82h600v120H0z"/>${crowd.join('')}<path fill="#fff6e2" d="M0 62h600v9H0z"/><path fill="#4a3a55" d="M0 71h600v12H0z"/><path fill="#a51f28" d="M0 194h600v18H0z"/><path fill="#33802f" d="M0 212h600v208H0z"/><path fill="#3b9037" d="M0 232h600v26H0zM0 292h600v44H0zM0 384h600v36H0z"/><path d="M95 212L0 306M505 212l95 94M60 247h480" stroke="#fff" stroke-width="4" fill="none"/><path d="M200 212v-88h200v88" stroke="#fff" stroke-width="7" fill="none"/><path d="M${Array.from({ length: 12 }, (_, i) => `${215 + i * 15.5} 128v84M`).join('')}204 145h192M204 162h192M204 179h192M204 196h192" stroke="#ffffff90" stroke-width="1.4" fill="none"/><ellipse cx="300" cy="381" rx="48" ry="8" fill="#1c4f1b"/><circle cx="300" cy="340" r="40" fill="#fff"/><path d="M300 322l17 12-6 20h-22l-6-20zM300 300l12 6-12 9-12-9zM340 337l-4 14-10-9 3-13zM260 337l4 14 10-9-3-13zM322 373l-14 7 0-13 12-4zM278 373l14 7 0-13-12-4z" fill="#e5322d"/></svg>`; })();
  const X = '<svg viewBox="0 0 24 24"><path d="M5 5l14 14M19 5L5 19"/></svg>', AR = r => `<svg viewBox="0 0 24 24"><path d="${r ? 'M8 4l8 8-8 8' : 'M16 4l-8 8 8 8'}"/></svg>`;
  const seg = (k, list) => `<div class="seg" role="group">${list.map(([v, n]) => `<button data-a="set" data-k="${k}" data-v="${v}" aria-pressed="${String(opt[k]) === String(v)}">${n}</button>`).join('')}</div>`;
  const segs = { diff: () => `<div class="opt"><span>الصعوبة</span>${seg('diff', DIFF.map((d, i) => [i, d.n]))}</div>`, half: () => `<div class="opt"><span>مدة المباراة</span>${seg('half', [[120, '4 دقائق'], [180, '6 دقائق'], [300, '10 دقائق']])}</div>`, form: () => `<div class="opt"><span>خطتك</span>${seg('form', Object.keys(FORMS).map(f => [f, `<bdi dir="ltr">${f}</bdi>`]))}</div>` };
  let view = '';
  function show(v) {
    view = v; ui.innerHTML = v ? V[v]() : ''; hud.hidden = !!v || mode !== 'play'; if (v) release();
  }
  const teamCol = k => { const t = TEAMS[opt[k]], q = kitsFor(TEAMS[opt.a], TEAMS[opt.b])[k === 'a' ? 0 : 1]; return `<div class="tm"><button class="ar" data-a="team" data-k="${k}" data-v="-1" aria-label="الفريق السابق">${AR(1)}</button><div class="mid">${shirt(q)}<h3>${t.n}</h3><small>${k === 'a' ? 'فريقك' : 'الخصم'}</small><div class="rate">${[['هجوم', t.att], ['وسط', t.mid], ['دفاع', t.def]].map(([n, v]) => `<span>${n}</span><div><i style="width:${(v - 55) * 2.3}%"></i></div><b>${v}</b>`).join('')}</div></div><button class="ar" data-a="team" data-k="${k}" data-v="1" aria-label="الفريق التالي">${AR(0)}</button></div>`; };
  const RN = ['دور الـ16', 'ربع النهائي', 'نصف النهائي', 'النهائي'];
  const V = {
    home: () => `<section class="home">${phone ? ART : ''}<div class="side"><h1>صافرة</h1><p>كرة قدم 11 ضد 11. المنتخبات بأسماء لاعبين خيالية.</p>${crashed ? '<p class="note">توقفت اللعبة في المرة السابقة، لذلك ستعمل الآن بأخف وضع.</p>' : ''}<button class="go" data-a="go" data-v="quick">مباراة سريعة</button><button data-a="cup">${cupS.on ? 'أكمل البطولة' : 'بطولة الـ16'}</button><button data-a="go" data-v="shoot">ركلات ترجيح</button><button data-a="train">تدريب</button><button data-a="go" data-v="how">طريقة اللعب</button><button data-a="go" data-v="opts">الإعدادات</button></div></section>`,
    quick: () => pickV('مباراة سريعة', 'quick'), shoot: () => pickV('ركلات ترجيح', 'shoot'),
    cupPick: () => `<section class="panel"><header><h2>اختر منتخبك للبطولة</h2><button class="x" data-a="go" data-v="home" aria-label="رجوع">${X}</button></header><div class="body"><div class="grid">${TEAMS.map((t, i) => `<button data-a="set" data-k="a" data-v="${i}" aria-pressed="${opt.a === i}">${shirt(t.home)}${t.n} ${ovr(t)}</button>`).join('')}</div><div class="opts">${segs.diff()}${segs.half()}${segs.form()}</div></div><div class="foot"><button class="cta" data-a="cupStart">ابدأ البطولة</button></div></section>`,
    cup: () => { const c = cupS, over = c.round > 3 || c.lost, list = c.fx[Math.min(c.round, c.fx.length - 1)]; return `<section class="panel"><header><h2>${c.lost ? 'انتهى مشوارك في ' + RN[c.round] : c.round > 3 ? 'مبروك! الكأس لـ' + TEAMS[c.me].n : RN[c.round]}</h2><button class="x" data-a="go" data-v="home" aria-label="رجوع">${X}</button></header><div class="body"><div class="steps">${RN.map((r, i) => `<span class="${i < c.round ? 'ok' : i === c.round ? 'on' : ''}">${r}</span>`).join('')}</div><ul class="fx">${list.map(f => `<li class="${f.a === c.me || f.b === c.me ? 'me' : ''}">${shirt(TEAMS[f.a].home)}<span>${TEAMS[f.a].n}</span><b>${f.s ? f.s[1] + ' - ' + f.s[0] : '×'}</b><span>${TEAMS[f.b].n}</span>${shirt(TEAMS[f.b].home)}</li>`).join('')}</ul></div><div class="foot">${over ? '<button class="cta" data-a="cupNew">بطولة جديدة</button>' : '<button class="cta" data-a="cupPlay">العب المباراة</button><button class="cta alt" data-a="cupNew">ابدأ من جديد</button>'}</div></section>`; },
    opts: () => `<section class="panel"><header><h2>الإعدادات</h2><button class="x" data-a="back" aria-label="رجوع">${X}</button></header><div class="body"><div class="opts">${m && mode === 'play' ? '' : segs.diff() + segs.half() + segs.form()}<div class="opt"><span>الكاميرا</span>${seg('cam', [['side', 'جانبية'], ['far', 'بعيدة'], ['tall', 'خلف الهجوم']])}</div><div class="opt"><span>الصوت</span>${seg('mute', [[false, 'مفعّل'], [true, 'صامت']])}</div><div class="opt"><span>جودة الرسوم</span>${seg('q', [['lite', 'خفيفة'], ['hi', 'عالية']])}</div></div></div></section>`,
    how: () => `<section class="panel"><header><h2>طريقة اللعب</h2><button class="x" data-a="back" aria-label="رجوع">${X}</button></header><div class="body"><dl class="how">${[['الحركة', 'المس يسار الشاشة واسحب، أو <kbd>الأسهم</kbd>'], ['تمرير', 'لمسة قصيرة للقريب، واضغط مطولاً للبعيد <kbd>J</kbd>'], ['تسديد', 'قوة متوسطة تلف الكرة، وقوة عالية أسرع وأقل دقة. واجه المرمى أولاً <kbd>K</kbd>'], ['بينية', 'مرّرها لمن يرفع يده وينطلق خلف الدفاع <kbd>I</kbd>'], ['عالية', 'عرضية أو تمريرة طويلة <kbd>L</kbd>'], ['ركض', 'اضغط مطولاً، ويستهلك اللياقة <kbd>Shift</kbd>'], ['مهارة', 'للأمام: مقص. للجانب: قطع مفاجئ. للخلف: سحب الكرة <kbd>U</kbd>'], ['ضغط', 'في الدفاع: اضغط مطولاً لملاحقة الكرة <kbd>J</kbd>'], ['انزلاق', 'يقطع الكرة، لكن المخالفة قد تكلفك بطاقة <kbd>K</kbd>'], ['ضغط ثنائي', 'يستدعي زميلاً للضغط معك <kbd>I</kbd>'], ['تبديل', 'ينقلك إلى أقرب لاعب <kbd>L</kbd>'], ['الركلات', 'وجّه بعصا الحركة، ثم اضغط تسديد. وأنت الحارس: ثبّت العصا نحو جهة القفز']].map(([a, b]) => `<div><dt>${a}</dt><dd>${b}</dd></div>`).join('')}</dl></div></section>`,
    pause: () => `<div class="dim"><div class="card"><h2>${m.cfg.solo ? 'التدريب متوقف' : 'المباراة متوقفة'}</h2><button class="cta" data-a="resume">متابعة</button><div class="row"><button class="cta alt" data-a="go" data-v="opts">الإعدادات</button><button class="cta alt" data-a="go" data-v="how">طريقة اللعب</button></div><button class="cta alt" data-a="quit">${cupGame ? 'انسحاب وخسارة المباراة' : m.cfg.solo ? 'إنهاء التدريب' : 'إنهاء المباراة'}</button></div></div>`,
    half: () => `<div class="dim"><div class="card">${head('نهاية الشوط الأول')}${stat()}<button class="cta" data-a="second">الشوط الثاني</button></div></div>`,
    end: () => `<div class="dim"><div class="card">${head(m.winner < 0 ? 'تعادل' : m.winner === 0 ? 'فزت بالمباراة' : 'خسرت المباراة')}${m.cfg.shoot ? '' : stat()}<div class="row">${cupGame ? '<button class="cta" data-a="cupNext">متابعة البطولة</button>' : '<button class="cta" data-a="again">مباراة أخرى</button><button class="cta alt" data-a="menu">القائمة</button>'}</div></div></div>`,
  };
  const pickV = (t, go) => `<section class="panel"><header><h2>${t}</h2><button class="x" data-a="go" data-v="home" aria-label="رجوع">${X}</button></header><div class="body"><div class="vs">${teamCol('a')}<span class="d">ضد</span>${teamCol('b')}</div><div class="opts">${segs.diff()}${go === 'quick' ? segs.half() + segs.form() : ''}</div></div><div class="foot"><button class="cta" data-a="start" data-v="${go}">ابدأ</button><button class="cta alt" data-a="rand">خصم عشوائي</button></div></section>`;
  const head = t => { const [A, B] = m.teams, P = m.pens && m.pens.over ? m.pens.s : null, gl = k => m.goals.filter(g => g.team === k).map(g => `<div>${g.p.name}${g.og ? ' (في مرماه)' : ''} ${g.min}'</div>`).join(''); return `<h2>${t}</h2><div class="res"><div>${shirt(m.kits[0])}<h3>${A.n}</h3></div><div class="d">${m.cfg.shoot ? P[1] + ' - ' + P[0] : m.score[1] + ' - ' + m.score[0]}</div><div>${shirt(m.kits[1])}<h3>${B.n}</h3></div></div>${P && !m.cfg.shoot ? `<div style="text-align:center">بركلات الترجيح <bdi dir="ltr">${P[1]} - ${P[0]}</bdi></div>` : ''}<div class="gl"><div>${gl(0)}</div><div>${gl(1)}</div></div>`; };
  const stat = () => { const [a, b] = m.stats, tp = a.poss + b.poss || 1, pa = Math.round(a.poss / tp * 100), ac = s => s.pass ? Math.round(Math.min(1, s.ok / s.pass) * 100) : 0; return `<div class="sb">${[['الاستحواذ', pa, 100 - pa, '%'], ['التسديدات', a.shots, b.shots], ['على المرمى', a.on, b.on], ['دقة التمرير', ac(a), ac(b), '%'], ['التصديات', a.save, b.save], ['الأخطاء', a.foul, b.foul], ['الركنيات', a.corner, b.corner]].map(([n, x, y, u = '']) => `<b>${x}${u}</b><span>${n}</span><b>${y}${u}</b><div><i style="width:${x + y ? x / (x + y) * 100 : 50}%"></i><i style="flex:1"></i></div>`).join('')}</div>`; };
  const A = {
    go: v => show(v), back: () => show(mode === 'play' ? 'pause' : 'home'),
    set: (v, k) => { opt[k] = v === 'true' ? true : v === 'false' ? false : isNaN(v) ? v : +v; if (k === 'mute') Sound.mute(opt.mute); if (k === 'q') { if (v === 'hi') safe.low = false; save('safe', safe); quality(); } if (k === 'a' && opt.a === opt.b) opt.b = (opt.b + 1) % 16; save('opt', opt); refresh(); },
    team: (v, k) => { const o = k === 'a' ? 'b' : 'a'; do opt[k] = (opt[k] + +v + 16) % 16; while (opt[k] === opt[o]); save('opt', opt); refresh(); },
    rand: () => { do opt.b = Math.random() * 16 | 0; while (opt.b === opt.a); save('opt', opt); refresh(); },
    train: () => { cupGame = false; begin(opt.a, opt.b, { solo: true }); }, start: v => { cupGame = false; begin(opt.a, opt.b, { shoot: v === 'shoot' }); }, again: () => begin(opt.a, opt.b, { shoot: m.cfg.shoot }),
    resume: () => { paused = false; show(''); }, quit: () => { if (cupGame) { cupResult(0, 3); cupGame = false; menu(); show('cup'); } else menu(); }, menu: () => menu(),
    second: () => { show(''); m.secondHalf(); paused = false; },
    cup: () => show(cupS.on ? 'cup' : 'cupPick'), cupNew: () => { cupS.on = false; save('cup', cupS); show('cupPick'); },
    cupStart: () => { const o = shuffle(TEAMS.map((_, i) => i)); Object.assign(cupS, { on: true, me: opt.a, round: 0, lost: false, fx: [pairs(o)] }); save('cup', cupS); show('cup'); },
    cupPlay: () => { const f = cupS.fx[cupS.round].find(f => f.a === cupS.me || f.b === cupS.me); cupGame = true; begin(cupS.me, f.a === cupS.me ? f.b : f.a, { cup: true }); },
    cupNext: () => { const w = m.winner === 0, P = m.pens; cupResult(m.score[0] + (P && w ? 1 : 0), m.score[1] + (P && !w ? 1 : 0)); cupGame = false; menu(); show('cup'); },
  };
  const refresh = () => { const b = ui.querySelector('.body'), t = b ? b.scrollTop : 0, f = document.activeElement?.dataset, q = f?.a ? `[data-a="${f.a}"][data-k="${f.k}"][data-v="${f.v}"]` : ''; show(view); const n = ui.querySelector('.body'); if (n) n.scrollTop = t; if (q) ui.querySelector(q)?.focus({ preventScroll: true }); };
  const pairs = o => { const r = []; for (let i = 0; i < o.length; i += 2) r.push(o[i + 1] === cupS.me ? { a: o[i + 1], b: o[i] } : { a: o[i], b: o[i + 1] }); return r; };
  function cupResult(x, y) {
    const c = cupS, win = []; for (const f of c.fx[c.round]) { if (f.a === c.me) f.s = [x, y]; else { const d = (ovr(TEAMS[f.a]) - ovr(TEAMS[f.b])) / 9; let p = Math.max(0, Math.round(1.3 + d + gauss() * 1.5)), q = Math.max(0, Math.round(1.3 - d + gauss() * 1.5)); if (p === q) Math.random() < .5 ? p++ : q++; f.s = [p, q]; } win.push(f.s[0] > f.s[1] ? f.a : f.b); }
    if (y >= x) c.lost = true; else { c.round++; if (c.round < 4) c.fx.push(pairs(win)); } save('cup', c);
  }
  ui.addEventListener('click', e => { const b = e.target.closest('[data-a]'); if (!b) return; Sound.start(); Sound.ui(); A[b.dataset.a](b.dataset.v, b.dataset.k); });

  /* ---------- بدء المباراة ---------- */
  function begin(a, b, extra) {
    Sound.start(); if (!W) { mode = 'load'; ui.innerHTML = `<section class="home">${ART}<div class="side"><h1>صافرة</h1><p class="wait">جارٍ تجهيز الملعب…</p></div></section>`; }
    if (matchMedia('(pointer:coarse)').matches) { const d = document.documentElement; d.requestFullscreen?.().then(() => screen.orientation?.lock?.('landscape').catch(() => { })).catch(() => { }); }
    if (!W) { const go = () => setTimeout(() => { if (world()) begin2(a, b, extra); }, 60); Promise.all([HUMAN.load(), Promise.race([document.fonts?.load('40px Lalezar', 'صافرة') || 0, new Promise(r => setTimeout(r, 1500))]).catch(() => { })]).then(go, noAssets); return; }
    begin2(a, b, extra);
  }
  function begin2(a, b, extra) {
    running(true); $('gl').hidden = false; mode = 'play'; paused = false; frames = []; rep = null; $('big').hidden = true; $('pens').hidden = true; const ff = Object.keys(FORMS);
    m = build(TEAMS[a], TEAMS[b], { human: 0, diff: opt.diff, half: opt.half, forms: [opt.form, pick(ff)], ...extra }); m.begin();
    $('na').textContent = m.teams[0].n; $('nb').textContent = m.teams[1].n; $('ka').style.background = m.kits[0].a; $('kb').style.background = m.kits[1].a; show(''); wipe(); Sound.whistle(1); score();
    $('perf').hidden = !extra.solo; $('board').hidden = !!extra.solo; perf.reset(); toast(extra.solo ? 'تدريب حر: تحرّك وسدّد' : extra.shoot ? 'ركلات الترجيح' : `${m.teams[0].n} ضد ${m.teams[1].n}`, 2200);
  }
  function menu() { mode = 'demo'; paused = false; rep = null; $('big').hidden = true; $('pens').hidden = true; $('skip').hidden = true; running(false); crashed = false; if (phone) { mode = 'idle'; m = null; $('gl').hidden = true; hud.hidden = true; } else demo(); show('home'); }
  function demo() { let a = Math.random() * 16 | 0, b; do b = Math.random() * 16 | 0; while (b === a); m = build(TEAMS[a], TEAMS[b], { human: -1, half: 300, diff: 2, forms: ['4-3-3', '4-4-2'] }); m.begin(); }
  const score = () => { $('sc').textContent = m.score[0] + ' - ' + m.score[1]; };
  let tt; function toast(s, ms = 1500, c = '') { if (mode !== 'play') return; const t = $('toast'); t.textContent = s; t.className = 'on ' + c; clearTimeout(tt); tt = setTimeout(() => t.className = c, ms); }
  function wipe() { const w = $('wipe'); w.classList.remove('go'); void w.offsetWidth; w.classList.add('go'); }
  const buzz = n => { try { navigator.vibrate?.(n); } catch { } };
  const TX = { throw: 'رمية تماس', corner: 'ركنية', goalkick: 'ركلة مرمى', freekick: 'ركلة حرة', pen: 'ركلة جزاء!' };
  function onEvent(e, d) {
    if (mode !== 'play') return; /* العرض الخلفي صامت */
    if (e === 'kick') { Sound.kick(d.pow); if (d.p.team === 0) buzz(d.kind === 'shot' ? 25 : 8); if (d.kind === 'shot') Sound.cheer(.12, .8); }
    else if (e === 'bounce') Sound.bounce(d); else if (e === 'post') { Sound.post(); Sound.cheer(.4, 1.2); toast('في القائم!'); }
    else if (e === 'whistle') Sound.whistle(d); else if (e === 'tackle') { Sound.tone(110, 50, .1, .3); } else if (e === 'bump') Sound.tone(76, 42, .09, Math.min(.3, d * .04));
    else if (e === 'save') { Sound.cheer(.38, 1.2); toast('تصدٍّ رائع!'); } else if (e === 'net') { W.hitNet(d); }
    else if (e === 'dead') { const i = d.info; if (i?.offside) { Sound.whistle(1); toast('تسلل'); } else if (i?.foul) { Sound.whistle(1); Sound.cheer(.2, .9); buzz(40); toast(i.card === 'red' ? `بطاقة حمراء: ${i.p.name}` : i.card ? `بطاقة صفراء: ${i.p.name}` : d.type === 'pen' ? 'ركلة جزاء!' : 'خطأ', 1900, i.card === 'red' ? 'red' : i.card || ''); } else toast(`${TX[d.type]} لـ${m.teams[d.team].n}`, 1200); }
    else if (e === 'cut') wipe(); else if (e === 'set') { if (d.type === 'kickoff') { frames = []; if (m.st === 0) Sound.whistle(1); } camSnap = true; }
    else if (e === 'goal') { recStop = 1.5; Sound.whistle(1); Sound.cheer(d.team === 0 ? 1.1 : .5, 4.5); buzz([60, 40, 120]); joy = d.team === 0 ? 1 : .5; score(); const b = $('big'); b.innerHTML = `<span class="d">${d.og ? 'هدف عكسي' : 'هدف!'}</span><p><b>${d.p.name}</b>الدقيقة ${d.min}${d.assist ? `، صناعة ${d.assist.name}` : ''}</p>`; b.hidden = false; }
    else if (e === 'soloEnd') { if (d) { Sound.whistle(1); Sound.cheer(.5, 2); toast('هدف!'); } } else if (e === 'goalDone') { $('big').hidden = true; if (frames.length > 60) startReplay(); else endReplay(); }
    else if (e === 'half') { paused = true; setTimeout(() => mode === 'play' && show('half'), 900); }
    else if (e === 'pensNext') { toast('تعادل: إلى ركلات الترجيح', 2500); const M = m; setTimeout(() => { if (m === M && mode === 'play') { wipe(); setTimeout(() => m === M && M.startShootout(), 300); } }, 1800); }
    else if (e === 'pen') { camSnap = true; Sound.whistle(1); if (d.so) { pensUI(); if (m.pens.n[0] + m.pens.n[1] > 0) wipe(); } toast(d.human ? 'وجّه بالعصا، ثم اضغط تسديد' : d.keep ? 'ثبّت العصا نحو جهة القفز' : '', 2600); }
    else if (e === 'penRes') { pensUI(); const g = d.out === 'goal'; if (d.out !== 'save') toast(g ? 'هدف!' : 'ضاعت!'); Sound.cheer(g ? .7 : .4, 1.6); buzz(50); joy = g ? .7 : .2; }
    else if (e === 'end') { const w = m.winner; Sound.cheer(w === 0 ? 1 : .4, 4); joy = w === 0 ? 1 : 0; const M = m; setTimeout(() => { if (m === M && mode === 'play') { paused = true; $('pens').hidden = true; show('end'); } }, 1500); }
  }
  function pensUI() { const P = m.pens, q = $('pens'), n = Math.max(5, P.r[0].length, P.r[1].length); q.hidden = false; q.innerHTML = [0, 1].map(t => `<div><b>${m.teams[t].n}</b>${Array.from({ length: n }, (_, i) => `<i class="${P.r[t][i] === undefined ? '' : P.r[t][i] ? 'g' : 'm'}"></i>`).join('')}</div>`).join(''); }

  /* ---------- التحكم ---------- */
  const st = { id: null, ox: 0, oy: 0, x: 0, y: 0 }, keys = {}, held = {}, IC = { pass: 'M4 12h14M13 6l6 6-6 6', shoot: 'M3 5h18v14M3 5v14M8 19l6-7M14 12h-4M14 12v4', through: 'M4 19L18 5M10 5h8v8M4 11v8h8', lob: 'M3 18Q12 0 20 15M20 15l-6-1M20 15l1-6', sprint: 'M5 5l7 7-7 7M12 5l7 7-7 7', skill: 'M18 8a7 7 0 1 0 1 6M19 4v5h-5', press: 'M12 3v11M7 10l5 5 5-5M5 20h14', slide: 'M3 19h18M5 14l8-3 7 4M11 6h.01', two: 'M8 4v10M4 10l4 4 4-4M16 4v10M12 10l4 4 4-4M4 20h16', sw: 'M4 8h14l-4-4M20 16H6l4 4' };
  const BT = ['shoot', 'pass', 'through', 'lob', 'sprint', 'skill'], ATT = { shoot: ['shoot', 'تسديد'], pass: ['pass', 'تمرير'], through: ['through', 'بينية'], lob: ['lob', 'عالية'], sprint: ['sprint', 'ركض'], skill: ['skill', 'مهارة'] }, DEF = { shoot: ['slide', 'انزلاق'], pass: ['press', 'ضغط'], through: ['two', 'ثنائي'], lob: ['sw', 'تبديل'], sprint: ['sprint', 'ركض'], skill: null }, PEN = { shoot: ['shoot', 'تسديد'] }, NONE = {};
  let set = null; const attacking = () => { const b = m.ball; if (m.cfg.solo) return true; if (m.state === 'set') return m.sp.team === 0; return b.owner ? b.owner.team === 0 : b.lastTeam === 0; };
  function pads() { const s = m.state === 'pen' ? (m.pen.human ? PEN : NONE) : attacking() ? ATT : DEF; if (s === set) return; set = s; for (const k of Object.keys(held)) if (k !== 'sprint') delete held[k]; for (const k of BT) { const b = $('b-' + k), q = s[k]; b.hidden = !q; b.classList.toggle('dn', !!held[k]); if (q) { b.children[0].innerHTML = `<path d="${IC[q[0]]}"/>`; b.children[1].textContent = q[1]; } } }
  const down = k => { if (!m || mode !== 'play' || paused || rep || view || held[k] !== undefined) return; Sound.start(); held[k] = 0; $('b-' + k).classList.add('dn'); if (set === DEF) { if (k === 'shoot') m.cmd('slide'); if (k === 'lob') m.cmd('switch'); } if (k === 'skill' && set === ATT) m.cmd('skill'); };
  const up = k => { if (held[k] === undefined) return; const t = held[k]; delete held[k]; $('b-' + k).classList.remove('dn'); if (!m || paused || rep) return; if (set === ATT && ['pass', 'through', 'lob', 'shoot'].includes(k) || set === PEN && k === 'shoot') m.cmd(k, power(t, k)); };
  const power = (t, k) => clamp(k === 'shoot' ? .12 + t / .95 : t / .7, 0, 1);
  function release() { for (const k in held) { delete held[k]; $('b-' + k).classList.remove('dn'); } st.id = null; st.x = st.y = 0; for (const k in keys) keys[k] = false; }
  for (const k of BT) { const b = $('b-' + k); b.addEventListener('pointerdown', e => { e.preventDefault(); try { b.setPointerCapture(e.pointerId); } catch { } down(k); }); for (const n of ['pointerup', 'pointercancel']) b.addEventListener(n, () => up(k)); b.addEventListener('contextmenu', e => e.preventDefault()); }
  const T = $('touch'), SK = $('stick'); T.addEventListener('pointerdown', e => { if (mode !== 'play') return; if (st.id !== null || e.clientX > innerWidth * .56) return; st.id = e.pointerId; try { T.setPointerCapture(e.pointerId); } catch { } st.ox = clamp(e.clientX, 70, innerWidth); st.oy = clamp(e.clientY, 80, innerHeight - 68); st.x = st.y = 0; });
  T.addEventListener('pointermove', e => { if (e.pointerId !== st.id) return; let x = (e.clientX - st.ox) / 52, y = (e.clientY - st.oy) / 52; const l = Math.hypot(x, y); if (l > 1) { if (l > 1.5) { st.ox += (x - x / l * 1.5) * 52; st.oy += (y - y / l * 1.5) * 52; } x /= l; y /= l; } st.x = x; st.y = y; }); for (const n of ['pointerup', 'pointercancel']) T.addEventListener(n, e => { if (e.pointerId === st.id) { st.id = null; st.x = st.y = 0; } });
  const KM = { KeyJ: 'pass', KeyK: 'shoot', KeyI: 'through', KeyL: 'lob', ShiftLeft: 'sprint', ShiftRight: 'sprint', KeyU: 'skill', Space: 'pass' };
  addEventListener('keydown', e => { if (e.repeat) { if (!view) e.preventDefault(); return; } if (e.code === 'Escape' || e.code === 'KeyP') { if (rep) endReplay(); else if (mode === 'play' && !view) doPause(); else if (view === 'pause') A.resume(); else if (['opts', 'how', 'quick', 'shoot', 'cup', 'cupPick'].includes(view)) A.back(); return; } if (view) return; if (rep && (e.code === 'Space' || e.code === 'Enter')) { endReplay(); return; } keys[e.code] = true; if (KM[e.code]) { e.preventDefault(); down(KM[e.code]); } else if (e.code.startsWith('Arrow')) e.preventDefault(); });
  addEventListener('keyup', e => { keys[e.code] = false; if (KM[e.code]) up(KM[e.code]); }); addEventListener('blur', release);
  const doPause = () => { if (m.state === 'end' || m.state === 'half') return; paused = true; show('pause'); };
  $('bpause').addEventListener('click', doPause); addEventListener('pagehide', () => running(false)); document.addEventListener('visibilitychange', () => { if (mode === 'play') running(!document.hidden); if (document.hidden) { if (mode === 'play' && !view && !rep) doPause(); Sound.ctx?.suspend(); } else Sound.ctx?.resume(); });
  $('skip').addEventListener('click', () => endReplay()); document.addEventListener('touchmove', e => { if (!e.target.closest('.body,.card,.side')) e.preventDefault(); }, { passive: false });
  const portrait = () => innerHeight > innerWidth, tall = () => portrait() || opt.cam === 'tall';
  function input(h) {
    let x = st.x, y = st.y; const k = (a, b) => (keys[a] || keys[b] ? 1 : 0); const kx = k('ArrowRight', 'KeyD') - k('ArrowLeft', 'KeyA'), ky = k('ArrowDown', 'KeyS') - k('ArrowUp', 'KeyW'); if (kx || ky) { const l = Math.hypot(kx, ky); x = kx / l; y = ky / l; }
    const I = m.inp, d = m.dir[0] || 1; I.sx = x; I.sy = y; I.mag = Math.min(1, Math.hypot(x, y)); if (tall()) { I.x = -y * d; I.z = x * d; } else { I.x = x; I.z = y; }
    for (const q in held) held[q] += h; I.sprint = held.sprint !== undefined; I.press = set === DEF && held.pass !== undefined; I.double = set === DEF && held.through !== undefined;
    const c = set === ATT || set === PEN ? ['shoot', 'pass', 'lob', 'through'].find(q => held[q] !== undefined) : null, P = $('pow'); P.style.opacity = c ? 1 : 0; if (c) { const v = power(held[c], c); P.firstElementChild.style.width = v * 100 + '%'; P.className = c === 'shoot' && v > .9 ? 'hi' : ''; }
    const px = st.id !== null ? st.ox : (portrait() ? 92 : 104), py = st.id !== null ? st.oy : innerHeight - (portrait() ? 100 : 98); SK.style.transform = `translate(${px}px,${py}px)`; SK.firstElementChild.style.transform = `translate(${x * 46}px,${y * 46}px)`; SK.style.opacity = st.id !== null ? 1 : .55;
  }

  /* ---------- الإعادة ---------- */
  const F = 10; const snap = () => { const a = new Float32Array(23 * F + 4); for (let i = 0; i < 23; i++) { const p = m.pl[i] || m.ref; a.set([p.off ? NaN : p.x, p.z, p.rot, p.ph, p.sp, p.an, p.at, p.side, p.dive ? p.dive.y : 1, (p.mv | 0) + (p.call > 0 ? 10 : 0) + (p.look ? 20 : 0)], i * F); } a.set([m.ball.x, m.ball.y, m.ball.z, m.ball.owner ? m.ball.owner.id : -1], 23 * F); return a; };
  let acc = 0; const record = h => { acc += h; if (acc < 1 / 30) return; acc = 0; if (m.state === 'goal' && (recStop -= 1 / 30) < 0) return; if (m.state === 'play' || m.state === 'goal' || m.state === 'pen') { frames.push(snap()); if (frames.length > 200) frames.shift(); } };
  function startReplay() { wipe(); setTimeout(() => { if (mode !== 'play') return; rep = { t: Math.max(0, frames.length - 175), s: Math.sign(m.ball.x) || 1, v: Math.random() * 2 | 0 }; $('skip').hidden = false; }, 280); }
  function endReplay() { const was = rep; rep = null; $('skip').hidden = true; if (was) wipe(); if (m.state === 'goaldone') { m.afterGoal(); camSnap = true; } frames = []; }
  const s0 = {}; function drawSnap(f, g, k) { squad.an.own = f[23 * F + 3]; for (let i = 0; i < 23; i++) { const o = i * F; if (isNaN(f[o])) { squad.hide(i); continue; } const L = q => f[o + q] + (g[o + q] - f[o + q]) * k, same = f[o + 5] === g[o + 5]; s0.x = L(0); s0.z = L(1); s0.rot = f[o + 2] + angd(g[o + 2], f[o + 2]) * k; s0.ph = L(3); s0.sp = L(4); s0.an = f[o + 5]; s0.at = same && g[o + 6] >= f[o + 6] ? L(6) : f[o + 6]; s0.side = f[o + 7]; s0.dy = f[o + 8]; const e = f[o + 9]; s0.mv = e % 10; s0.call = Math.floor(e / 10) % 2; s0.look = e >= 20; squad.pose(i, s0, time); } squad.flush(); const o = 23 * F, b = { x: f[o] + (g[o] - f[o]) * k, y: f[o + 1] + (g[o + 1] - f[o + 1]) * k, z: f[o + 2] + (g[o + 2] - f[o + 2]) * k }; return b; }

  /* ---------- الكاميرا ---------- */
  const cam = { p: null, l: null }; let camSnap = true, joy = 0, time = 0; const v3 = (x, y, z) => new THREE.Vector3(x, y, z);
  function camera(h, b) {
    let P, L, fov, k = 3.2; const por = portrait(), d = (m.dir[0]) || 1, c = W.cam;
    if (mode === 'demo') { const a = time * .05 + 1; P = v3(Math.sin(a) * 36, 9 + Math.sin(time * .07) * 3, Math.cos(a) * 25); L = v3(b.x * .55, 1, b.z * .5); fov = por ? 58 : 40; k = 1.2; if (!por) { const f = L.clone().sub(P).normalize(); L.add(v3(-f.z, 0, f.x).multiplyScalar(9)); } else L.y -= 11; }
    else if (rep) { const s = rep.s; if (rep.v) { P = v3(s * 58.5, 5.2, 9); L = v3(b.x, b.y, b.z); } else { P = v3(b.x * .8 - s * 3, 3.4, b.z + 13); L = v3(b.x, Math.max(.8, b.y), b.z); } fov = por ? 58 : 34; k = 5; }
    else if (m.state === 'pen' || m.pens) { const Q = m.pen, s = Q.s, u = 41.5 * s; if (Q.keep) { P = v3(u - 7.5 * s, 2.6, 0); } else P = v3(u - 6.6 * s, 2.3, -.5 * s); L = v3(52.5 * s, 1.35, 0); fov = por ? 62 : 36; k = 8; }
    else if (m.state === 'goal' && m.st > .9) { const p = m.gl.p; P = v3(p.x - Math.sign(p.x) * 5.5, 2.3, p.z - Math.sign(p.z || 1) * 7); L = v3(p.x, 1.2, p.z); fov = por ? 56 : 36; k = 3; }
    else {
      let fx = b.x, fz = b.z; if (m.state === 'goal') { fx = clamp(fx, -50, 50); }
      if (tall()) { fx = clamp(fx, -47, 47); const near = por ? 19 : 17; P = v3(fx - d * near, por ? 17 : 12.5, fz * .72); L = v3(fx + d * 5, 0, fz * .8); fov = por ? 56 : 42; }
      else { const far = opt.cam === 'far'; fx = clamp(fx + (m.ball.owner ? m.dir[m.ball.owner.team] * 5 : 0), -47, 47); P = v3(fx * .97, far ? 19 : 13.6, fz * .74 + (far ? 41 : 31)); L = v3(fx, 0, fz * .74 - (far ? 6 : 4.6)); fov = 31; }
      if (m.state === 'set' && m.sp.type === 'corner' && !tall()) { P.y += 2; }
    }
    if (!cam.p || camSnap) { cam.p = P; cam.l = L; camSnap = false; } else { const q = 1 - Math.exp(-h * k); cam.p.lerp(P, q); cam.l.lerp(L, q); }
    c.position.copy(cam.p); c.lookAt(cam.l); if (Math.abs(c.fov - fov) > .05) { c.fov += (fov - c.fov) * (camSnap ? 1 : 1 - Math.exp(-h * 5)); c.updateProjectionMatrix(); }
  }
  let lastState = ''; const rd = $('radar'), rc = rd.getContext('2d');
  function radar() { const por = portrait(), w = rd.clientWidth * 2, h = rd.clientHeight * 2; if (rd.width !== w || rd.height !== h) { rd.width = w; rd.height = h; } const c = rc, d = m.dir[0] || 1, T2 = tall(), X = (x, z) => T2 ? (por ? [(z * d + 34) / 68 * w, (52.5 - x * d) / 105 * h] : [(x * d + 52.5) / 105 * w, (z * d + 34) / 68 * h]) : [(x + 52.5) / 105 * w, (z + 34) / 68 * h]; c.fillStyle = '#1f3d22'; c.fillRect(0, 0, w, h); c.strokeStyle = '#ffffff88'; c.lineWidth = 2; c.strokeRect(1, 1, w - 2, h - 2); c.beginPath(); if (por) { c.moveTo(0, h / 2); c.lineTo(w, h / 2); } else { c.moveTo(w / 2, 0); c.lineTo(w / 2, h); } c.stroke();
    for (const p of m.pl) { if (p.off) continue; const [x, y] = X(p.x, p.z), me = p === m.ctl; c.beginPath(); c.arc(x, y, me ? 8 : 5.5, 0, 7); c.fillStyle = m.kits[p.team].a; c.fill(); c.lineWidth = me ? 4 : 1.5; const ask = p.team === 0 && p.call > 0 && !me; if (ask) c.lineWidth = 4; c.strokeStyle = me ? '#fff' : ask ? '#ffe94a' : '#0009'; c.stroke(); } const [x, y] = X(m.ball.x, m.ball.z); c.beginPath(); c.arc(x, y, 4.5, 0, 7); c.fillStyle = '#ffe94a'; c.fill(); }
  const pv = v3(0, 0, 0), stick = (el, x, y, z, k = '-50%') => { pv.set(x, y, z).project(W.cam); const on = pv.z < 1 && Math.abs(pv.x) < 1.05 && Math.abs(pv.y) < 1.05; el.style.transform = `translate(${((pv.x + 1) / 2 * innerWidth).toFixed(1)}px,${((1 - pv.y) / 2 * innerHeight).toFixed(1)}px) translate(-50%,${k})`; return on; };
  function tags() {
    const p = m.ctl, on = mode === 'play' && !rep && !view && p && !p.off && ['play', 'set', 'dead'].includes(m.state), w = $('who'), g = $('mate'), P = $('pow'), t = passTo;
    w.style.visibility = on && stick(w, p.x, 2.68, p.z, '-104%') ? 'visible' : 'hidden'; const gt = on && t && stick(g, t.x, 2.62, t.z, '-104%'); g.style.visibility = gt ? 'visible' : 'hidden'; if (gt && g.dataset.n !== t.name) { g.dataset.n = t.name; g.textContent = t.name; }
    if (m.state === 'pen' || !on) P.style.transform = `translate(${innerWidth / 2}px,${innerHeight * .8}px) translate(-50%,-50%)`; else stick(P, p.x, -.32, p.z);
  }
  let passTo = null;
  function marks() {
    passTo = null; W.hideMarks(); if (mode !== 'play' || rep) return; const p = m.ctl; if (m.state === 'pen') { const Q = m.pen; if (Q.human && Q.ph !== 'fly' && Q.ph !== 'done') { W.ret.visible = true; W.ret.position.set(52.5 * Q.s, Q.ay, Q.az * Q.s); } return; }
    if (!p || p.off || !['play', 'set', 'dead'].includes(m.state)) return; W.ring.visible = W.arrow.visible = true; W.ring.position.set(p.x, 0, p.z); W.arrow.position.set(p.x, 2.2 + Math.sin(time * 5) * .05, p.z); W.arrow.quaternion.copy(W.cam.quaternion); W.mate.quaternion.copy(W.cam.quaternion);
    if (m.state === 'set' && m.sp.team === 0) { W.aim.visible = true; W.aim.position.set(m.ball.x, 0, m.ball.z); W.aim.rotation.y = m.sp.aim; }
    const I = m.inp; if (m.state === 'play' && m.ball.owner === p && p.i) { const a = I.mag > .25 ? [I.x, I.z] : [Math.sin(p.rot), Math.cos(p.rot)], t = m.pickTarget(p, a[0], a[1], 9 + (held.pass || 0) * 30); if (t) { passTo = t; W.tgt.visible = true; W.tgt.position.set(t.x, 0, t.z); W.lane.visible = true; const b = m.ball, dx = t.x - b.x, dz = t.z - b.z, d = Math.hypot(dx, dz); W.lane.position.set(b.x, 0, b.z); W.lane.rotation.y = Math.atan2(dx, dz); W.lane.scale.set(1, 1, Math.max(.1, d - .7)); W.run.visible = t.sp > 2.5; W.run.position.set(t.x + Math.sin(t.rot) * 1.6, 0, t.z + Math.cos(t.rot) * 1.6); W.run.rotation.y = t.rot; W.mate.visible = true; W.mate.position.set(t.x, 2.2, t.z); } }
  }

  /* ---------- الحلقة ---------- */
  /* قياس السلاسة: المتوسط، وأسوأ 1% من الإطارات */
  const perf = { a: [], t: 0, reset() { this.a = []; this.t = 0; }, add(d) { if (d <= 0 || d > 1) return; this.a.push(d); if (this.a.length > 1800) this.a.shift(); this.t += d; if (this.t > .5) { this.t = 0; if (!$('perf').hidden) this.show(); } },
    stat() { const s = [...this.a].sort((x, y) => x - y), n = s.length; return n < 60 ? null : { avg: Math.round(n / s.reduce((x, y) => x + y, 0)), low: Math.round(1 / s[Math.min(n - 1, n * .99 | 0)]) }; },
    show() { const r = this.stat(), p = m && m.ctl; $('perf').innerHTML = r ? `<div><b>${r.avg}</b> إطار/ث</div><span>أبطأ لحظة ${r.low}</span><span>السرعة ${p ? (p.sp * 3.6).toFixed(0) : 0} كم/س</span><span>الأهداف ${m ? m.score[0] : 0}</span>` : 'جارٍ القياس…'; } };
  let last = 0, fps = 0, fn = 0; const quality = () => { if (!W) return; const hi = opt.q === 'hi'; W.shadows(hi); squad.real(hi); W.ratio(Math.min(devicePixelRatio || 1, hi ? 2 : safe.low ? 1.1 : phone ? 1.6 : 1.25)); };
  function frame(t) {
    requestAnimationFrame(frame); if (!m || !W || mode === 'idle' || mode === 'load') { last = t; return; } const raw = (t - last) / 1000, h = Math.min(.05, raw || .016); last = t; time += h;
    if (mode === 'play' && !paused && !document.hidden) perf.add(raw); fps += raw; if (++fn === 90) { const a = fps / 90; if (a > .024 && a < .3 && mode === 'play' && !document.hidden) { if (W.pr > 1.05) W.ratio(Math.max(1, W.pr - .3)); else if (a > .034) { W.shadows(false); squad.real(false); } } fps = fn = 0; }
    if (mode === 'play' && !rep && !paused) { pads(); input(h); }
    if (!paused && !rep) { const n = Math.ceil(h / .0168); for (let i = 0; i < n; i++) { m.step(h / n); if (mode === 'play') record(h / n); if (paused) break; } if (mode === 'demo') { if (m.state === 'half') m.secondHalf(); if (m.state === 'goaldone') { m.afterGoal(); } if (m.state === 'end' && m.st > 2) demo(); } }
    let b = m.ball; if (rep) { const i = Math.floor(rep.t), f = frames[i], g = frames[Math.min(i + 1, frames.length - 1)]; if (!f || i >= frames.length - 1) endReplay(); else { b = drawSnap(f, g, rep.t - i); rep.t += h * 30 * (frames.length - rep.t < 85 ? .5 : .95); } }
    if (!rep) { b = m.ball; squad.an.own = b.owner ? b.owner.id : -1; for (let i = 0; i < 23; i++) { const p = m.pl[i] || m.ref; if (p.off || p.ref && (m.pens || m.cfg.solo)) { squad.hide(i); continue; } p.dy = p.dive ? p.dive.y : 1; squad.pose(i, p, time); } squad.flush(); }
    W.setBall(b, h); squad.ballBlob(b); marks(); camera(h, b); joy = Math.max(0, joy - h * .16); W.u.joy.value = Math.max(joy, m.excite * .22); Sound.crowd(paused ? 0 : Math.max(m.excite, joy)); W.draw(h, clamp(b.x, -44, 44), clamp(b.z, -28, 28)); tags();
    if (mode === 'play' && fn % 3 === 0) { radar(); const mi = m.pens ? 90 : m.min, cap = m.half * 45, x = Math.min(mi, cap), s = `${String(x | 0).padStart(2, '0')}:${String((x % 1) * 60 | 0).padStart(2, '0')}`; $('ck').textContent = m.pens ? 'ترجيح' : mi > cap ? `${cap}+${Math.ceil(mi - cap)}` : s; const p = m.ctl; if (p) { $('wn').textContent = p.name; $('ws').style.width = p.stam * 100 + '%'; } const pn = m.state === 'pen' || !!m.pens; hud.className = m.state.startsWith('goal') || m.state === 'end' ? 'calm' : ''; rd.hidden = pn; hud.hidden = !!view || !!rep; }
  }
  const size = () => { if (!W) return; W.size(innerWidth, innerHeight); camSnap = true; };
  const fail = t => { running(false); mode = 'idle'; m = null; hud.hidden = true; ui.innerHTML = `<section class="home">${ART}<div class="side"><h1>صافرة</h1><p>${t}</p><button class="go" data-a="reload">إعادة التشغيل</button></div></section>`; };
  A.reload = () => location.reload(); const noAssets = () => fail('تعذر تحميل ملفات اللاعبين. تحقق من الاتصال، ثم أعد التشغيل.');
  function world() {
    if (W) return true;
    try {
      running(true); W = new World($('gl'), safe.low ? 0 : phone ? 1 : 2); squad = new Squad(W.s, W.lvl); quality(); size();
      $('gl').addEventListener('webglcontextlost', e => { e.preventDefault(); safe.low = true; opt.q = 'lite'; save('opt', opt); save('safe', safe); fail('أوقف الهاتف الرسوم لأن الذاكرة ممتلئة. أغلق بعض التبويبات، ثم أعد التشغيل. ستعمل اللعبة بأخف وضع.'); });
      return true;
    } catch (e) { console.error(e); W = null; fail('تعذر تشغيل الرسوم ثلاثية الأبعاد. حدّث المتصفح، ثم أعد التشغيل.'); return false; }
  }
  /* زر الرجوع في تطبيق أندرويد: يعيد false حين يكون الخروج هو المطلوب */
  const back = () => {
    if (rep) endReplay(); else if (view === 'home' || mode === 'idle' && !view) return false; else if (mode === 'play' && !view) doPause(); else if (view === 'pause') A.resume(); else if (['opts', 'how', 'quick', 'shoot', 'cup', 'cupPick'].includes(view)) A.back();
    return true;
  };
  addEventListener('resize', size); window.SAF = { get m() { return m; }, get W() { return W; }, get mode() { return mode; }, get rep() { return rep; }, perf, opt, A, safe, back }; requestAnimationFrame(frame);
  if (phone) { mode = 'idle'; $('gl').hidden = true; show('home'); }
  else HUMAN.load().then(() => { if (!world()) return; running(false); demo(); show('home'); document.fonts?.load('40px Lalezar', 'صافرة').then(() => W.reboard()).catch(() => { }); }, noAssets);
}
