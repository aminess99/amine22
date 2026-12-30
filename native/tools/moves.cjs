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
take('slidec', Z + 'soccer_tackle_2', [[0, .06], [.12, .36], [.5, .82], [.95, 1.6]], { fix: p => { p[DI.lift] = 0; } }); take('falls', Z + 'soccer_tackle_3', [[0, .28], [.45, .83], [1, 1.2], [2.1, 2.3]], { fix: p => { p[DI.lift] *= .5; } });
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

/* ---- الكتابة: القديم ثم الجديد ---- */
const m = {}, buf = []; let off = 0; const add = (n, r, rows) => { m[n] = { ...r, off, n: rows.length }; for (const p of rows) for (const v of p) buf.push(v); off += rows.length; };
for (const n in H0.m) if (!M[n]) { const { off: o, ...r } = H0.m[n]; add(n, r, Array.from({ length: r.n }, (_, i) => V0.subarray((o + i) * ND, (o + i + 1) * ND))); }
/* في التسجيل يميل الجسم بعيداً فتضرب القدم على بعد نصف متر من جانب الحوض، والكرة في اللعبة أمام اللاعب: ننقل الحوض إلى جهة قدم الارتكاز بهذا القدر، قبل أن تثبت، ويعود فوقها بعد الضربة */
{ const HIT = { pass: .13, passb: .13, passc: .13, passd: .13, drive: .15, loft: .18, loftb: .18, gkick: .18, clearb: .15, shot: .2, shotb: .2, shotc: .2, shotd: .2, shote: .2, shotf: .2, shotg: .2, shoth: .2 }, SK = K.SK, toe = SK.ix.toeR, ss = x => { x = Math.max(0, Math.min(1, x)); return x * x * (3 - 2 * x); };
  for (const n in HIT) { const m = M[n], h = HIT[n], P = m.pre || 0, at = t => { SK.solve(m.T[Math.max(0, Math.min(m.T.length - 1, Math.round((t + P) * 60)))], 0); return SK.P[toe]; }, a = at(h), X = Math.max(-.32, Math.min(.32, -.17 - a[0])), Z = Math.max(-.1, Math.min(.2, .3 - a[2])), L = m.T.length / 60 - P; m.T.forEach((p, i) => { const t = i / 60 - P, w = ss((t + P) / (h - .04 + P)) * (1 - ss((t - h - .1) / Math.max(.25, L - h - .12))); p[DI.px] += X * w * 100; p[DI.pz] += Z * w * 100; }); console.log(n, 'إزاحة الحوض', X.toFixed(2), Z.toFixed(2)); } }
for (const n in M) { const { T, ...r } = M[n]; add(n, r, T.map(p => p.map((v, d) => Math.max(-32767, Math.min(32767, Math.round(v * (d === DI.lift ? 1000 : 10))))))); }
let js = JSON.stringify({ nd: ND, m }); js += ' '.repeat((4 - Buffer.byteLength(js) % 4) % 4); const h = Buffer.alloc(4); h.writeUInt32LE(Buffer.byteLength(js)); fs.writeFileSync(OUT, Buffer.concat([h, Buffer.from(js), Buffer.from(Int16Array.from(buf).buffer)]));
console.log('moves.bin', (fs.statSync(OUT).size / 1024).toFixed(0), 'KB', off, 'لقطة،', Object.keys(M).length, 'حركة جديدة'); console.log('خطأ النقل بالدرجات [وسيط، 95%]', Object.entries(ERR).filter(([n]) => M[n]).map(([n, e]) => n + ' ' + e.join('/')).join('  '));
