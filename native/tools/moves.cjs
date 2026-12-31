/* الحركات المسجلة لهذه النسخة وحدها: ملف النسخة 2.23 كما هو، وفوقه حركات Mixamo التي نزّلها صاحب المشروع.
   node native/tools/mixamo.mjs ثم node native/tools/moves.cjs   →   native/anim/moves.bin
   كل حركة: أزواج [زمن اللعبة، زمن التسجيل]. ما قبل الصفر هو التحضير: يُستعمل حين يكون للاعب وقت أطول قبل الكرة */
const fs = require('fs'), path = require('path'), ROOT = path.join(__dirname, '../..'), K = require(ROOT + '/tools/football/moves.cjs'), { clip, track, smooth, face, DI, ND, mirrorPose, ERR, CON } = K, OUT = path.join(__dirname, '../anim/moves.bin'), M = {};
/* القديم كما هو */
const b0 = fs.readFileSync(ROOT + '/public/football/a/moves.bin'), n0 = b0.readUInt32LE(0), H0 = JSON.parse(b0.subarray(4, 4 + n0)), V0 = new Int16Array(b0.buffer.slice(b0.byteOffset + 4 + n0, b0.byteOffset + b0.length)); if (H0.nd !== ND) throw new Error('عدد المفاصل');
const G = 'mixamo/g_', Z = 'mixamo/z_', S = 'soccer/', J = 'shooting/', CK = JSON.parse(fs.readFileSync(ROOT + '/football-assets/documentation/contact_frames.json')), clips = {}, get = f => clips[f] ||= clip(f);
/* منحنى زمني ناعم يمر بكل الأزواج ولا يرجع إلى الوراء */
const warp = L => { const n = L.length, s = L.slice(1).map((p, i) => (p[1] - L[i][1]) / (p[0] - L[i][0])), m = L.map((_, i) => !i ? s[0] : i === n - 1 ? s[n - 2] : 2 * s[i - 1] * s[i] / (s[i - 1] + s[i] || 1)); return t => { let i = 0; while (i < n - 2 && L[i + 1][0] <= t) i++; const h = L[i + 1][0] - L[i][0], u = Math.max(0, Math.min(1, (t - L[i][0]) / h)), a = u * u, b = a * u; return (2 * b - 3 * a + 1) * L[i][1] + (b - 2 * a + u) * h * m[i] + (3 * a - 2 * b) * L[i + 1][1] + (b - a) * h * m[i + 1]; }; };
const take = (name, f, L, o = {}) => {
  const C = get(f), w = warp(L), a = L[0][0], n = Math.round((L.at(-1)[0] - a) * 60) + 1, ts = Array.from({ length: n }, (_, i) => w(a + i / 60)); let T = track(C, ts, o.yaw ?? 0, name); if (o.mir) T = T.map(mirrorPose); if (o.sm) T = smooth(T, o.sm); if (o.fix) T.forEach((p, i) => o.fix(p, a + i / 60));
  let c = CON[name]; if (c) { c = c.map(R => R.map(x => x.map(v => +(v + a).toFixed(3)))); if (o.mir) c = [c[1], c[0]]; } M[name] = { src: f.split('/').pop(), fps: 60, n: T.length, ...(a < 0 ? { pre: -a } : {}), ...(o.full ? { full: 1 } : {}), ...(c ? { con: c } : {}), T }; return T;
};
/* ركلة: الاتجاه اتجاه القدم عند الكرة. t0 لحظة اللمس في التسجيل، hit في اللعبة، k0 وk1 سرعتا ما قبلها وما بعدها */
const kick = (name, f, t0, hit, len, k0, k1, o = {}) => { const C = get(f), toe = C.M[o.mir ? 'lL' : 'lR'][3], a = C.pos(t0 - .034, toe), b = C.pos(t0 + .017, toe), P = o.pre ?? .16; return take(name, f, [[-P, t0 - (hit + P) * k0], [hit - .02, t0 - .02 * k0], [hit, t0], [hit + .04, t0 + .04 * k1], [len, t0 + (len - hit) * k1]], { yaw: o.yaw ?? -Math.atan2(b[0] - a[0], b[2] - a[2]), full: 1, ...o }); };
const at = f => CK[f].frame / 60, UP = ['sx', 'sy', 'sz', 'nx', 'ny', 'aFL', 'aFR', 'aBL', 'aBR', 'aTL', 'aTR', 'eL', 'eR', 'wL', 'wR'].map(d => DI[d]);
/* الجذع والذراعان من تسجيل، والساقان والقفزة من تسجيل آخر */
const mix = (name, low, up) => { const A = M[low].T, B = M[up].T; M[name] = { ...M[low], T: A.map((p, i) => { const q = p.slice(), r = B[Math.min(B.length - 1, i)]; for (const d of UP) q[d] = r[d]; return q; }) }; };
const only = (...a) => { for (const n of a) delete M[n]; };

/* ---- التمرير ---- */
kick('pass', S + 'side_foot_kick', 1.41, .13, .5, 1.3, 1.35); kick('passb', J + 'kick_4', 2.5, .13, .5, 1.25, 1.35); kick('passd', J + 'kick_1', 4.99, .13, .5, 1.25, 1.35); kick('drive', J + 'kick_4', 2.5, .15, .54, 1.15, 1.2);
/* قصيرة من الوقوف: التسجيل نفسه بمدى أصغر */
{ const T = kick('passc', S + 'side_foot_kick', 1.41, .13, .5, 1.45, 1.5), a = T[0]; T.forEach(p => { for (const d of ['fR', 'kR', 'hy', 'sy', 'aFL', 'aFR', 'aBL', 'fL']) p[DI[d]] = a[DI[d]] + (p[DI[d]] - a[DI[d]]) * .74; }); }
/* ---- الكرة العالية ---- */
kick('loft', J + 'kick_6', at(J + 'kick_6'), .18, .62, 1.25, 1.2); kick('loftb', Z + 'soccer_penalty_kick', .735, .18, .62, 1.05, 1.1); kick('gkick', G + 'placing_ball_2', 5.862, .18, .62, 1.1, 1.05); kick('clearb', Z + 'strike_foward_jog', .425, .15, .66, 1, 1.1, { pre: .2 });
/* ---- التسديد ---- */
/* أثناء الجري: الساق نفسها بمدى أقل من التسديدة، وتبقى كما هي لحظة الكرة */ for (const n of ['passb', 'passd']) { const T = M[n].T, c = T[Math.round((.13 + M[n].pre) * 60)]; T.forEach(p => { for (const d of ['fR', 'kR', 'nR', 'hy', 'sy', 'aFL', 'aFR']) p[DI[d]] = c[DI[d]] + (p[DI[d]] - c[DI[d]]) * .8; }); }
for (const [n, f] of [['shot', 'kick_2'], ['shotb', 'kick_5'], ['shotc', 'kick_3']]) kick(n, J + f, at(J + f), .2, .68, 1.25, 1.15);
kick('shotd', S + 'power_kick', 2.6, .2, .68, 1.15, 1.15, { mir: 1 }); kick('shote', S + 'penalty_kick_01', 6.56, .2, .68, 1.15, 1.15); kick('shotf', S + 'penalty_kick_02', 4.93, .2, .68, 1.15, 1.15); kick('shotg', Z + 'strike_foward_jog', .425, .2, .68, 1, 1.05, { pre: .15 }); kick('shoth', G + 'placing_ball_2', 5.862, .2, .68, 1.1, 1.05);
/* ---- الاستلام والرأس ---- */
take('trapr', Z + 'receive_soccerball', [[0, .4], [.46, .92]]); take('traps', Z + 'receive_soccerball', [[0, 1], [.46, 1.5]], { mir: 1 }); take('thigh', Z + 'kneeing_soccerball_2', [[0, .2], [.46, .6]]); take('chest', Z + 'header_soccerball_2', [[0, .62], [.2, 1.15], [.46, 1.6]]); take('cushion', Z + 'header_soccerball', [[0, .62], [.46, 1.15]]);
take('nod', Z + 'header_soccerball', [[0, .58], [.3, .96], [.7, 1.45]]);
take('_u', Z + 'header_soccerball', [[0, .55], [.3, .95], [.8, 1.5]]); take('_j', G + 'catch_2', [[0, .43], [.3, .82], [.62, 1.18], [.8, 1.4]]); take('_k', G + 'catch_3', [[0, 1.12], [.3, 1.5], [.62, 1.92], [.8, 2.15]]); mix('head', '_j', '_u'); mix('clearh', '_k', '_u'); only('_u', '_j', '_k');
take('bike', Z + 'scissor_kick', [[0, .42], [.3, .79], [.75, 1.3], [1.5, 2.65]]);
take('slidec', Z + 'soccer_tackle_2', [[0, .06], [.12, .36], [.5, .82], [.95, 1.6]], { fix: p => { p[DI.lift] = 0; } });
/* ---- الحارس: ارتماء طائر، وأرضي، وسدّ بالجسم، وقفزة، ومسكات. كلها إلى يساره وتُعكس ---- */
const D1 = G + 'diving_save_1', D2 = G + 'diving_save', B0 = G + 'body_block', B1 = G + 'body_block_1', B2 = G + 'body_block_2';
take('dive', D1, [[0, .54], [.36, .97], [.52, 1.13], [.78, 1.42], [1.1, 1.75], [1.9, 3.1]]); take('diveb', D2, [[0, .44], [.36, .92], [.52, 1.08], [.8, 1.42], [1.1, 1.75], [1.9, 3.05]], { mir: 1 });
take('divel', B2, [[0, .32], [.5, .84], [.78, 1.12], [1.1, 1.42], [1.9, 2.55]]); take('divem', B1, [[0, .2], [.5, .68], [.8, 1], [1.1, 1.28], [1.9, 2.35]], { mir: 1 });
take('lowa', B2, [[0, .52], [.22, .8], [.45, 1.05], [.75, 1.35], [1.5, 2.45]]); take('lowb', B1, [[0, .38], [.22, .66], [.45, .92], [.75, 1.22], [1.5, 2.2]], { mir: 1 }); take('starb', B0, [[0, .34], [.2, .68], [.45, .98], [.75, 1.3], [1.5, 2.75]]);
take('tip', G + 'miss', [[0, .4], [.28, .78], [.62, 1.16], [.8, 1.36]]); take('savehib', G + 'catch_2', [[0, .42], [.33, .82], [.68, 1.18], [1.25, 1.75]]); take('gkup', D1, [[0, 2.15], [.5, 2.85]]);
take('cradle', D1, [[0, 1], [.38, 1.4], [.75, 1.75], [2, 3.3]]); take('cradleb', D2, [[0, 1], [.4, 1.42], [.75, 1.75], [2, 3.15]], { mir: 1 }); take('cradlec', B2, [[0, .84], [.35, 1.15], [.7, 1.45], [1.9, 2.6]]); take('cradled', B1, [[0, .72], [.35, 1], [.7, 1.25], [1.9, 2.4]], { mir: 1 });
take('scoopb', G + 'scoop', [[0, .72], [.45, 1.08], [1, 1.6]]); take('claim', G + 'catch_2', [[0, .86], [.36, 1.2], [.9, 1.75]]); take('claimb', G + 'catch_3', [[0, 1.52], [.42, 1.95], [1, 2.5]]); take('catchm', G + 'catch', [[0, .38], [.75, 1.2]]); take('catchl', G + 'catch_1', [[0, .52], [.4, .9], [1, 1.6]]);
/* يداه قبل وصول الكرة: آخر .45 ثانية قبل المسك */
take('prelo', G + 'scoop', [[0, .3], [.45, .72]]); take('premid', G + 'catch', [[0, 0], [.45, .39]]); take('prehi', G + 'catch_2', [[0, .38], [.45, .84]]); take('prelow', G + 'catch_1', [[0, .1], [.45, .53]]);
take('gthrow', G + 'overhand_throw', [[0, 1.1], [.4, 1.53], [.9, 2.1]]); take('groll', G + 'pass', [[0, .76], [.36, 1.18], [.85, 1.75]]); take('punt', G + 'drop_kick', [[0, 1.52], [.5, 2.105], [1.05, 2.65]], { full: 1, yaw: .4 });
/* وقفة ثانية للحارس تتكرر */
{ const { loopify } = K, C = get(G + 'idle'), n = Math.round(4.6 * 15); const T = track(C, Array.from({ length: n }, (_, i) => i / 15), 0, 'gkb'); M.gkb = { src: 'idle', fps: 15, loop: 1, T: smooth(loopify(T, 10)) }; M.gkb.n = M.gkb.T.length; }

/* ---- السقوط والنهوض ----
   في هذه يتقلب الجسم على العشب، فتتجاوز زوايا الحوض الحدّ الذي يعمل به ناقل النسخة 2.23: نسخة منه في الذاكرة بلا هذا الحد، وتبدأ كل قطعة من وضع آخر القطعة قبلها */
const KR = (() => { const Mod = require('module'), F = ROOT + '/tools/football/moves.cjs', m = new Mod(F, module); m.filename = F; m.paths = Mod._nodeModulePaths(path.dirname(F)); const a = fs.readFileSync(F, 'utf8'), b = a.replace('hx: [-100, 170]', 'hx: [-900, 900]').replace('let p = START, e = [];', 'let p = globalThis.P0 || START, e = [];'); if (!b.includes('-900') || !b.includes('globalThis.P0')) throw new Error('تغيّر ناقل الحركات'); m._compile(b, F); return m.exports; })();
const HD = ['hx', 'hy', 'hz'].map(d => DI[d]);
/* الدوران نفسه له كتابتان، وكل زاوية تُزاد 360: نأخذ الأقرب إلى ما قبلها */
const near = (p, r) => { const w = q => HD.map((d, k) => q[k] + 360 * Math.round((r[d] - q[k]) / 360)), a = w(HD.map(d => p[d])), b = w([p[HD[0]] + 180, p[HD[1]] + 180, 180 - p[HD[2]]]), e = q => q.reduce((s, v, k) => s + Math.abs(v - r[HD[k]]), 0), c = e(a) <= e(b) ? a : b; HD.forEach((d, k) => { p[d] = c[k]; }); return p; };
/* قطع [ملف، [[زمن اللعبة، زمن التسجيل]...]] متتابعة، ومزج قصير عند كل وصلة */
const chain = (name, L, turn = 0, old = '') => {
  const N = Math.round(L.at(-1)[1].at(-1)[0] * 60) + 1, T = []; let last = null;
  const done = L.some(([f, W], k) => {
    const C = KR.clip(f), w = warp(W), t0 = W[0][0], n0 = Math.round(t0 * 60), n1 = Math.round(W.at(-1)[0] * 60), ts = Array.from({ length: n1 - n0 + 1 }, (_, i) => w(n0 / 60 + i / 60)); let yaw = old ? K.heading(C, W[0][1], W.at(-1)[1]) : 0; globalThis.P0 = null; const ru = t => { const u = Math.max(0, Math.min(1, (t - ts[0]) / (ts.at(-1) - ts[0]) * 1.7)); return turn * u * u * (3 - 2 * u); };
    if (last) { /* الاتجاه الذي يوصل القطعتين */ const ax = p => { KR.SK.solve(p, 0); return Array.from(KR.SK.R[KR.I.hips]); }, A = ax(last); let best = 9; for (let y = -Math.PI; y < Math.PI; y += .05) { const q = C.tg(C.solve(ts[0]), y), e = q.hips.reduce((s, v, j) => s + v.reduce((z, c, m) => z + (c - A[m * 3 + 1 + j]) ** 2, 0), 0); if (e < best) { best = e; yaw = y; } } console.log(name, 'وصلة', k, 'فرق', Math.sqrt(best).toFixed(2), 'اتجاه', yaw.toFixed(2)); /* الالتفاف كله أثناء الوقوع، فينهض ووجهه إلى الأمام */ if (k === 1 && !turn && Math.abs(yaw) > .2) return chain(name, L, -yaw), 1; globalThis.P0 = last.slice(); }
    const Q = KR.track(C, ts, k || old ? yaw : ru, name + k); ERR[name + k] = KR.ERR[name + k]; M[name + k] = 1; if (last) near(Q[0], last); for (let i = 1; i < Q.length; i++) near(Q[i], Q[i - 1]);
    Q.forEach((p, i) => { const j = n0 + i, o = T[j]; if (o) { const u = Math.min(1, i / Math.max(1, T.length - n0)), v = u * u * (3 - 2 * u); T[j] = o.map((x, d) => x + (p[d] - x) * v); } else T[j] = p; }); last = T.at(-1);
  }); if (done) return;
  for (const k in M) if (M[k] === 1) delete M[k]; M[name] = { src: L.map(l => l[0].split('/').pop()).join('+'), fps: 60, n: N, T: smooth(T.slice(0, N)) };
};
/* التدحرج القديم نفسه بلا حدّ الزوايا */ chain('roll', [['falling/dive_roll_2', [[0, .5], [1.1, 2.1]]]], 0, 'roll');
/* يُسقط، يتقلب على العشب، ويقوم */ chain('fallt', [[Z + 'soccer_tackle', [[0, .46], [.4, .95], [1.1, 1.75], [2.1, 2.72]]]]);
/* يطير فوق ساق خصمه ثم يقوم */ chain('falls', [[Z + 'soccer_tackle_3', [[0, .28], [.45, .83], [1, 1.2], [2.1, 2.3]]]]); M.falls.T.forEach(p => { p[DI.lift] *= .5; });
/* يتعثر بساق خصمه، ينقلب على كتفه، ويقوم من جلسته */ chain('fallu', [[Z + 'soccer_trip', [[0, .28], [.45, .72], [1.1, 1.5]]], [Z + 'standing_up', [[.98, .12], [1.3, .62], [2.1, 1.62]]]]);
/* مصاب: يتعثر، يجلس ممسكاً ساقه، ثم يقوم ببطء */ chain('hurt', [[Z + 'soccer_trip', [[0, .28], [.45, .72], [1.15, 1.5]]], [Z + 'fallen_idle', [[1, 0], [2.2, 1.2]]], [Z + 'standing_up', [[2.05, 0], [3.2, .7], [4.4, 1.64]]]]);
/* ---- دفعة C9: الدوران، التعثر، الساقطة، والعرج ---- */
const N = 'mixamo/n_', LC = 'mixamo/l_';
/* الدوران للخلف أثناء الجري: يكبح أولاً ثم يدور. الجسم هنا بلا دورانه، ومقدار الدوران لكل لقطة في yaw (من 0 إلى 1) يتبعه المحرك في العرض. المسجّل إلى اليمين يُعكس */
const pivot = (name, f, L, mir) => { const C = get(f), Q = K.qm, w = warp(L), n = Math.round(L.at(-1)[0] * 60) + 1, ts = Array.from({ length: n }, (_, i) => w(i / 60)), dir = (o, b) => { const v = K.qr(Q(o.Q[b], K.qi(C.rest.Q[b])), [0, 0, 1]); return Math.atan2(v[0], v[2]); }; let prev = 0;
  let fa = Array.from({ length: Math.ceil(C.dur * 60) }, (_, i) => { const o = C.solve(Math.min(C.dur - 1e-3, i / 60)), h = dir(o, C.M.hips), c = dir(o, C.M.chest), v = h + Math.atan2(Math.sin(c - h), Math.cos(c - h)) * .4; prev = i ? prev + Math.atan2(Math.sin(v - prev), Math.cos(v - prev)) : v; return prev; }); for (let k = 0; k < 14; k++) fa = fa.map((v, i) => (fa[Math.max(0, i - 1)] + 2 * v + fa[Math.min(fa.length - 1, i + 1)]) / 4);
  const at = t => { const x = Math.max(0, Math.min(fa.length - 1.001, t * 60)), i = Math.floor(x); return fa[i] + (fa[i + 1] - fa[i]) * (x - i); }, a = at(ts[0]), b = at(ts.at(-1)); take(name, f, L, { yaw: t => -at(t), mir, /* النقل يزيد ميل الجذع نحو 12 درجة على التسجيل: يُرفع، والساقان في مكانهما */ fix: p => { p[DI.sx] -= 7; p[DI.hx] -= 5; p[DI.fL] -= 5; p[DI.fR] -= 5; p[DI.nx] += 5; } }); /* أثناء المزج لا تُثبَّت القدم */ if (M[name].con) M[name].con = M[name].con.map(R => R.map(([a, b]) => [Math.max(.13, a), b]).filter(([a, b]) => b > a + .03)); let m = 0; M[name].yaw = ts.map(t => { m = Math.max(m, Math.min(1, at(t) / b)); return m; }).map((v, i, u) => +(v / u.at(-1)).toFixed(3)); console.log(name, 'دوران', (a * 57.3).toFixed(0), (b * 57.3).toFixed(0), M[name].yaw.filter((_, i) => i % 6 === 0).join(' ')); };
pivot('cutr', N + 'running_turn_180', [[0, .07], [.05, .09], [.2, .26], [.5, .62]], 1); /* change_direction ينحني كثيراً: لم يُستعمل */
/* تعثر وهو يجري ثم يستعيد توازنه */ take('stumbleb', N + 'jogging_stumble', [[0, .3], [.25, .58], [.8, 1.15]], { fix: p => { p[DI.sx] -= 7; p[DI.hx] -= 5; p[DI.fL] -= 5; p[DI.fR] -= 5; p[DI.nx] += 5; } });
/* كرة ساقطة من فوق الحارس أو المدافع */ kick('loftc', N + 'chip', .47, .18, .62, 1, 1.05);
/* يتعثر ويسقط على صدره ثم يقوم */ chain('fallv', [[N + 'tripping', [[0, .72], [.42, 1.15], [.85, 1.62]]], [Z + 'soccer_tackle_3', [[.74, .92], [1.15, 1.32], [2.1, 2.3]]]]);
/* قفزة الحائط */ take('wallj', LC + 'jump', [[0, .62], [.3, 1.09], [.72, 1.62]]);
/* ---- رمية التماس: الخطوة ورفع الكرة خلف الرأس، ثم الرمي بالجسم كله. تفلت عند .17 ---- */
take('throwup', Z + 'throw_in', [[0, .52], [.36, 1.04], [.62, 1.34]]); take('throwgo', Z + 'throw_in', [[0, 1.34], [.17, 1.58], [.45, 1.92], [.8, 2.4]]);
/* ---- لمسات في الهواء بالقدم والفخذ ---- */
take('trapk', Z + 'kick_soccerball_2', [[0, .19], [.46, .5]]); take('trapj', Z + 'kick_soccerball', [[0, .19], [.46, .55]], { mir: 1 }); take('thighb', Z + 'kneeing_soccerball', [[0, .32], [.2, .55], [.46, .82]], { mir: 1 });
/* ---- الحارس: خطوات جانبية، ووقفة ترقّب، وتوجيه الدفاع ---- */
const cyc = (name, f, a, b, fps, n, o = {}) => { const C = get(f), T = track(C, Array.from({ length: Math.round((b - a) * fps) }, (_, i) => a + i / fps), 0, name), R = K.loopify(T, n); M[name] = { src: f.split('/').pop(), fps, loop: 1, T: o.sm ? smooth(R, o.sm) : R, ...(o.con && CON[name] ? { con: CON[name] } : {}) }; M[name].n = M[name].T.length; };
cyc('gksl', G + 'sidestep_1', 0, .533, 60, 3, { con: 1 }); cyc('gksr', G + 'sidestep', 0, .517, 60, 3, { con: 1 }); cyc('gkc', G + 'idle_1', 0, 3.33, 15, 8, { sm: 1 }); cyc('idleo', Z + 'offensive_idle', .1, 4.6, 15, 10, { sm: 1 });
cyc('limp', N + 'injured_walking', 0, 1.0, 60, 4, { con: 1 });
take('gkwallb', G + 'directing', [[0, 2.45], [2.5, 4.95]]); take('gkwallc', G + 'directing_1', [[0, .1], [2.5, 2.75]]); take('gkcalla', G + 'directing', [[0, 4.75], [2.4, 7.3]]); take('gkcallb', G + 'directing', [[0, .1], [2.4, 2.4]]);

/* ---- ستة تصديات مصنوعة بالحساب في Blender (tools/football/blender/saves.py): الكرة عند 1.6 ثانية من الملف. الارتماء والسقوط منها، والنهوض من التسجيل ---- */
/* الجسم ممدود على جنبه: زاويتان من زوايا الحوض تدوران حول المحور نفسه، فتشردان بلا معنى ويفسد المزج. نختار أهدأ مسار لهما، والخطأ درجات قليلة */
const calm = (T, B = .5) => {
  const Z = new Array(ND).fill(0), rot = h => { HD.forEach((d, k) => { Z[d] = h[k]; }); K.SK.solve(Z, 0); return Array.from(K.SK.R[K.I.hips]); }, X = T.map(p => HD.map(d => p[d])), G = X.map(rot), n = T.length * 3, D = Math.PI / 180;
  for (let it = 0; it < 14; it++) {
    const A = Array.from({ length: n }, () => new Float64Array(8)), g = new Float64Array(n), add = (i, j, v) => { if (j >= i) A[i][j - i] += v; }; /* مصفوفة شريطية */
    X.forEach((h, i) => { const r = rot(h), J = [0, 1, 2].map(k => { const q = h.slice(); q[k] += .5; return rot(q).map((v, e) => (v - r[e]) * 2); }); for (let a = 0; a < 3; a++) { g[i * 3 + a] -= J[a].reduce((s, v, e) => s + v * (r[e] - G[i][e]), 0); for (let b = a; b < 3; b++) add(i * 3 + a, i * 3 + b, J[a].reduce((s, v, e) => s + v * J[b][e], 0)); add(i * 3 + a, i * 3 + a, 1e-7); }
      if (i) for (let a = 0; a < 3; a++) { const w = (B * D) ** 2 * (i < 2 || i > X.length - 3 ? .1 : 1), e = h[a] - X[i - 1][a], u = i * 3 + a, v = u - 3; g[u] -= w * e; g[v] += w * e; add(u, u, w); add(v, v, w); add(v, u, -w); } });
    for (let i = 0; i < n; i++) for (let j = 1; j < 8 && i + j < n; j++) { const f = A[i][j] / A[i][0]; if (!f) continue; for (let k = j; k < 8; k++) A[i + j][k - j] -= f * A[i][k]; g[i + j] -= f * g[i]; }
    for (let i = n - 1; i >= 0; i--) { for (let j = 1; j < 8 && i + j < n; j++) g[i] -= A[i][j] * g[i + j]; g[i] /= A[i][0]; }
    X.forEach((h, i) => { for (let a = 0; a < 3; a++) h[a] += Math.max(-12, Math.min(12, g[i * 3 + a])); });
  }
  let worst = 0; X.forEach((h, i) => { const r = rot(h), t = r.reduce((s, v, e) => s + v * G[i][e], 0); worst = Math.max(worst, Math.acos(Math.max(-1, Math.min(1, (t - 1) / 2))) / D); HD.forEach((d, k) => { T[i][d] = h[k]; }); }); return worst;
};
const BL = 'blender/b_', SAVE = { dmid: ['mid2', .36, .92], dmidb: ['mid1', .36, .92], dhigh: ['high2', .36, 1.12], dhighb: ['high1', .36, 1.12], dlow: ['low2', .5, .92], dlowb: ['low1', .5, .92],
  /* مبنية من لقطات مباريات (fromvideo): صدّ من مسافة قريبة، ارتماء طائر كامل، ارتماء بيد وساق خلفه، الزاوية العليا بيد واحدة، وأرضية ينزلق بعدها على صدره */ dparry: ['parry', .36, 1.08], dfly: ['fly', .36, 1.12], dkick: ['kick', .36, 1.14], dclaw: ['claw', .36, 1.16], dslide: ['slide', .5, 1.22] }, quiet = n => { console.log(n, 'تهدئة الحوض، أكبر خطأ', calm(M[n].T).toFixed(1)); M[n].T.forEach(p => { p[DI.lift] = Math.max(0, p[DI.lift] - .06); }); };
if (fs.existsSync(ROOT + '/football-assets/animations/' + BL + 'mid2.json')) {
  for (const n in SAVE) { const [f, hit, up] = SAVE[n]; chain(n, [[BL + f, [[0, 1.6 - hit], [hit, 1.6], [up, 1.6 + up - hit]]], [BL + 'kup', [[up - .12, 0], [1.9, 1.04]]]]); quiet(n); }
  /* عالية فوقه مباشرة: يد مرفوعة وهو على قدميه، ينزل على ركبته ثم يقف */ take('dpalm', BL + 'palm', [[0, 1.35], [.33, 1.68], [1.25, 2.58]]);
  { /* المدافع يحجب ساقيه وذراعه قبل اللمس في اللقطة: من وقفته إلى وضع الصدّ الواضح مباشرة */ const T = M.dpalm.T, a = 4, b = 21, A = T[a].slice(), B = near(T[b].slice(), A); for (let i = b; i < T.length; i++) near(T[i], T[i - 1]); for (let i = a + 1; i < b; i++) { const u = (i - a) / (b - a), v = u * u * (3 - 2 * u); T[i] = A.map((x, d) => x + (B[d] - x) * v); } }
  /* ومن أمسكها طائراً يكمل طيرانه نفسه ممدوداً حتى العشب، يغطيها بجسمه لحظة، ثم ينهض وهي بين يديه. الزمن من لحظة المسك، والكرة تصعد من العشب بين 1.35 و1.95 */
  for (const [n, f, up] of [['cradlem', 'mid2', .56], ['cradleh', 'high2', .8], ['cradlel', 'low2', .42]]) { chain(n, [[BL + f, [[0, 1.6], [up, 1.6 + up]]], [BL + 'kupb', [[up - .12, 0], [1.2, .42], [1.5, .72], [2, 1.19]]]]); quiet(n); const hug = M[n].T[Math.round((up + .06) * 60)].slice(); M[n].T.forEach((p, i) => { /* الذراعان تضمان الكرة إلى الصدر من لحظة المسك، حتى يبدأ النهوض */ const s3 = x => { x = Math.max(0, Math.min(1, x)); return x * x * (3 - 2 * x); }, w = s3(i / 13) * (1 - s3((i / 60 - up) / .1)), r = hug; for (const d of ['aF', 'aB', 'aT', 'e', 'w']) for (const h of 'LR') { const k = DI[d + h]; if (k !== undefined) p[k] += (r[k] - p[k]) * w; } }); }
  /* ---- أربع تسديدات وثلاث تمريرات من الأداة نفسها (kicks.py). زمن اللمس مكتوب في كل ملف ---- */
  for (const [n, t0, hit, len, k0, k1] of [['kpow', .42, .2, .68, 1.1, 1.1], ['kcurl', .42, .2, .68, 1.1, 1.1], ['klow', .42, .2, .68, 1.1, 1.1], ['kvol', .42, .16, .62, 1.2, 1.1], ['klong', .42, .18, .62, 1.15, 1.15], ['kpas', .36, .13, .5, 1.2, 1.25], ['kthr', .4, .13, .5, 1.3, 1.25]]) kick(n, BL + n, t0, hit, len, k0, k1, { yaw: 0 });
  /* ---- دفعة C18 (touches.py): أربع تمريرات قصيرة وثلاث طويلة، ثم خمسة استلامات تلمس فيها القدم الكرة عند .1 ---- */
  for (const [n, t0, hit, len, k0, k1] of [['kone', .22, .13, .5, .9, 1.1], ['kout', .36, .12, .46, 1.2, 1.2], ['kheel', .34, .13, .52, 1.15, 1.15], ['kdrv', .42, .15, .54, 1.2, 1.2], ['klol', .42, .15, .56, 1.25, 1.15], ['kswt', .42, .18, .62, 1.15, 1.15], ['kcrs', .42, .18, .62, 1.15, 1.15]]) kick(n, BL + n, t0, hit, len, k0, k1, { yaw: 0 });
  /* الاستلام مع دوران: المحرك يدير اللاعب، فنأخذ الحركة بلا دورانها */
  const hipsYaw = f => { const C = get(f), Q = K.qm; let prev = 0; const H = Array.from({ length: Math.ceil(C.dur * 60) }, (_, i) => { const o = C.solve(Math.min(C.dur - 1e-3, i / 60)), v = K.qr(Q(o.Q[C.M.hips], K.qi(C.rest.Q[C.M.hips])), [0, 0, 1]), h = Math.atan2(v[0], v[2]); return prev += Math.atan2(Math.sin(h - prev), Math.cos(h - prev)); }); return t => -H[Math.max(0, Math.min(H.length - 1, Math.round(t * 60)))]; };
  for (const n of ['tropn', 'trtrn', 'trout', 'trsol']) take(n, BL + n, [[0, .15], [.1, .24], [.48, .66]], { yaw: hipsYaw(BL + n) }); take('trchs', BL + 'trchs', [[0, .1], [.06, .17], [.46, .6]]);
}

/* ---- الكتابة: القديم ثم الجديد ---- */
const m = {}, buf = []; let off = 0; const add = (n, r, rows) => { m[n] = { ...r, off, n: rows.length }; for (const p of rows) for (const v of p) buf.push(v); off += rows.length; };
for (const n in H0.m) if (!M[n]) { const { off: o, ...r } = H0.m[n]; add(n, r, Array.from({ length: r.n }, (_, i) => V0.subarray((o + i) * ND, (o + i + 1) * ND))); }
/* في التسجيل يميل الجسم بعيداً فتضرب القدم على بعد نصف متر من جانب الحوض، والكرة في اللعبة أمام اللاعب: ننقل الحوض إلى جهة قدم الارتكاز بهذا القدر، قبل أن تثبت، ويعود فوقها بعد الضربة */
{ const HIT = { pass: .13, passb: .13, passc: .13, passd: .13, drive: .15, loft: .18, loftb: .18, loftc: .18, gkick: .18, clearb: .15, shot: .2, shotb: .2, shotc: .2, shotd: .2, shote: .2, shotf: .2, shotg: .2, shoth: .2, kpow: .2, kcurl: .2, klow: .2, klong: .18, kpas: .13, kthr: .13, kone: .13, kout: .12, kdrv: .15, klol: .15, kswt: .18, kcrs: .18 }, SK = K.SK, toe = SK.ix.toeR, ss = x => { x = Math.max(0, Math.min(1, x)); return x * x * (3 - 2 * x); };
  for (const n in HIT) { const m = M[n], h = HIT[n], P = m.pre || 0, at = t => { SK.solve(m.T[Math.max(0, Math.min(m.T.length - 1, Math.round((t + P) * 60)))], 0); return SK.P[toe]; }, a = at(h), X = Math.max(-.32, Math.min(.32, -.17 - a[0])), Z = Math.max(-.1, Math.min(.2, .3 - a[2])), L = m.T.length / 60 - P; m.T.forEach((p, i) => { const t = i / 60 - P, w = ss((t + P) / (h - .04 + P)) * (1 - ss((t - h - .1) / Math.max(.25, L - h - .12))); p[DI.px] += X * w * 100; p[DI.pz] += Z * w * 100; }); console.log(n, 'إزاحة الحوض', X.toFixed(2), Z.toFixed(2)); } }
for (const n in M) { const { T, ...r } = M[n]; add(n, r, T.map(p => p.map((v, d) => Math.max(-32767, Math.min(32767, Math.round(v * (d === DI.lift ? 1000 : 10))))))); }
let js = JSON.stringify({ nd: ND, m }); js += ' '.repeat((4 - Buffer.byteLength(js) % 4) % 4); const h = Buffer.alloc(4); h.writeUInt32LE(Buffer.byteLength(js)); fs.writeFileSync(OUT, Buffer.concat([h, Buffer.from(js), Buffer.from(Int16Array.from(buf).buffer)]));
console.log('moves.bin', (fs.statSync(OUT).size / 1024).toFixed(0), 'KB', off, 'لقطة،', Object.keys(M).length, 'حركة جديدة'); console.log('خطأ النقل بالدرجات [وسيط، 95%]', Object.entries(ERR).filter(([n]) => M[n]).map(([n, e]) => n + ' ' + e.join('/')).join('  '));
