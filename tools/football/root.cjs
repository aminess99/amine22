// Root motion: يقيس كيف تتغير سرعة الجسم داخل كل حركة ويكتب public/football/config/root.json، ثم شغّل config.cjs
//   python3 tools/football/mocap.py && node tools/football/root.cjs && node tools/football/config.cjs
// rec = مقيس من تسجيل. القيم الأخرى مكتوبة يدوياً لأن حركتها نفسها مكتوبة يدوياً (لا تسجيل لها عندنا).
const fs = require('fs'), path = require('path'), { clip, face, heading } = require('./moves.cjs'), OUT = path.join(__dirname, '../../public/football/config/root.json'), J = JSON.parse(fs.readFileSync(path.join(__dirname, '../../football-assets/documentation/contact_frames.json')));
const ST = .05, S = 'soccer/', r2 = x => +x.toFixed(2);
/* سرعة الجسم [أمام، يسار] كل .05 ث من زمن اللعبة. map: زمن اللعبة ← زمن التسجيل */
const vel = (C, len, map, yaw) => { const cs = Math.cos(yaw), sn = Math.sin(yaw), at = t => { const p = C.pos(Math.max(0, Math.min(C.dur, map(t))), C.M.hips); return [-p[0] * sn + p[2] * cs, p[0] * cs + p[2] * sn]; }, o = []; for (let t = 0; t <= len + 1e-6; t += ST) { const a = at(t - .05), b = at(t + .05); o.push([(b[0] - a[0]) / .1, (b[1] - a[1]) / .1]); } return o; };
const seg = (f, a, b, len, yaw) => { const C = clip(f); return vel(C, len, t => a + (b - a) * t / len, typeof yaw === 'number' ? face(C, yaw) : heading(C, a, b)); };
const kick = (f, t0, hit, len, pre, post, left) => { const C = clip(f), toe = C.M[left ? 'lL' : 'lR'][3], a = C.pos(t0 - .034, toe), b = C.pos(t0 + .017, toe); return vel(C, len, t => t0 + (t < hit ? (t - hit) * pre : (t - hit) * post), -Math.atan2(b[0] - a[0], b[2] - a[2])); };
const ck = f => kick('shooting/' + f, J['shooting/' + f].frame / 60, .2, .64, 1.5, 1.2), mean = L => L[0].map((_, i) => [0, 1].map(k => L.reduce((s, x) => s + x[i][k], 0) / L.length));
/* نسبة إلى سرعة البداية؛ keep = ما يبقى من السرعة دائماً لأن لاعبنا أسرع من ممثل التسجيل */
const norm = (V, keep = 0, k = 0, lo = .02) => { const v = V.map(x => Math.abs(x[k])), m = Math.max(...v.slice(0, 3)); return v.map(x => r2(Math.max(lo, keep + (1 - keep) * Math.min(1.15, x / m)))); }, fade = (a, n) => a.map((v, i) => { const u = (a.length - 1 - i) / n; return r2(u < 1 ? .02 + (v - .02) * u * u * (3 - 2 * u) : v); });
const shots = mean([ck('kick_2'), ck('kick_5'), ck('kick_3'), kick(S + 'power_kick', 2.6, .2, .64, 1.3, 1.2, 1), kick(S + 'penalty_kick_01', 6.56, .2, .64, 1.3, 1.2), kick(S + 'penalty_kick_02', 4.93, .2, .64, 1.3, 1.2)]), loft = kick('shooting/kick_6', J['shooting/kick_6'].frame / 60, .18, .58, 1.5, 1.2), pass = kick(S + 'side_foot_kick', 1.41, .13, .44, 2, 1.6);
const feint = seg(S + 'dribble_02', 7.42, 8.12, .46, 7.75), hi = seg(S + 'goalkeeper_save_01', 4.88, 6.13, 1.25, 4.8), lo = seg(S + 'goalkeeper_save_02', 3.08, 4.33, 1.25, 2.9), poke = seg(S + 'defending_02', 7.33, 7.85, .4, 7.33);
const back = a => a.map((v, i) => { const u = i / (a.length - 1); return r2(u > .7 ? v + (1 - v) * (u - .7) / .3 : v); }), max = a => { const m = Math.max(...a); return a.map(v => r2(v / m)); };
const o = {
  _: 'مسار الجسم داخل الحركات القصيرة، كل 0.05 ثانية. يقرؤه الهاتف والخادم معاً. مولّد من tools/football/root.cjs. carry = يُضرب في سرعة الجسم نفسها، aim = يُضرب في السرعة التي يطلبها اللاعب، side وahead = متر في الثانية',
  step: ST,
  carry: {
    dhead: [1, 1, 1, 1, 1, 1, .98, .95, .9, .78, .6, .42, .28, .18, .12, .08, .05, .04, .03, .02, .02],
    slide: [1, .97, .93, .89, .85, .81, .76, .69, .6, .5, .39, .28, .19, .12, .07, .05, .03, .02, .02],
    dive: [.62, .88, 1.03, 1.08, 1.08, 1.06, 1.04, 1.01, .98, .94, .88, .78, .62, .45, .31, .2, .12, .07, .04, .03, .02, .02, .02],
    savehi: fade(norm(hi, .15, 1), 19), savelo: fade(norm(lo, .3, 1), 19),
    legsave: [1, 1, .95, .8, .6, .42, .28, .18, .1, .06, .04, .02, .02], star: [1, 1, .9, .72, .52, .34, .2, .1, .05, .02, .02], tip: [.7, .9, 1, 1, .98, .94, .86, .74, .58, .4, .25, .14, .08, .04, .02],
    slideb: [1, 1, .96, .9, .82, .72, .6, .48, .36, .26, .18, .12, .08, .05, .03, .02, .02, .02, .02], smoth: [.9, 1, 1, .95, .85, .7, .5, .32, .18, .1, .05, .03, .02], tipb: [1, 1, .95, .9, .85, .78, .7, .6, .48, .36, .25, .16, .1, .06, .03, .02],
    fall: [1, .97, .9, .8, .67, .53, .4, .29, .2, .13, .08, .05, .03, .02], roll: fade(norm(seg('falling/dive_roll_2', .5, 2.1, 1.1)), 8), slip: norm(seg('falling/slip', 2.62, 3.72, .62, 2.2)),
    poke: max(poke.map(v => Math.max(.25, v[0]))),
  },
  aim: {
    pass: back(norm(pass, .62)), shot: back(norm(shots, .42)), loft: back(norm(loft, .42)), feint: back(norm(feint, .35)),
    spin: [1, .94, .86, .78, .72, .72, .78, .88, .98, 1.06, 1.1], step: [1, .96, .9, .84, .82, .84, .9, .97, 1.03, 1.08, 1.1, 1.1], drag: [.5, .25, .08, 0, 0, .1, .3, .55, .8, .95, 1], double: [1, .95, .9, .88, .9, .95, 1, 1.05, 1.08], sole: [.85, .7, .55, .5, .52, .62, .78, .92, 1, 1.02], nut: [1, .98, .96, .98, 1.04, 1.1, 1.14, 1.14, 1.1], elast: [.96, .92, .88, .86, .9, .98, 1.06, 1.12, 1.14, 1.12, 1.1], cruyff: [.6, .4, .22, .1, .06, .1, .24, .45, .7, .9, 1, 1], stopgo: [.8, .4, .12, .04, .04, .12, .45, .8, 1.05, 1.18, 1.2], fake: [.55, .36, .26, .22, .26, .4, .62, .82, .95, 1],
  },
  side: { elast: [0, -.4, -.7, -.3, .8, 2, 2.3, 1.7, .8, .2, 0], feint: feint.map(v => r2(v[1])), double: [0, -.3, -.5, .2, 1.5, 2.6, 2.4, 1.3, .4], sole: [0, .5, 1.3, 2, 2.3, 2.1, 1.5, .8, .3, 0], nut: [0, 0, .4, 1.2, 2, 2.1, 1.4, .6, 0], step: [0, -.35, -.6, -.55, -.2, .25, .55, .6, .45, .25, .1, 0], spin: [0, .25, .5, .6, .55, .4, .25, .1, 0, 0, 0] },
  ahead: { drag: [0, -.5, -1.1, -1.5, -1.5, -1.1, -.6, -.2, 0, 0, 0] },
  stop: { base: 1.12, fade: .38 },
};
fs.writeFileSync(OUT, '{\n' + Object.entries(o).map(([k, v]) => `  "${k}": ${v && typeof v === 'object' && !('base' in v) ? '{\n' + Object.entries(v).map(([a, b]) => `    "${a}": ${JSON.stringify(b)}`).join(',\n') + '\n  }' : JSON.stringify(v)}`).join(',\n') + '\n}\n');
for (const g of ['carry', 'aim', 'side']) for (const k in o[g]) console.log(g, k.padEnd(7), o[g][k].join(' '), '| مسافة لكل 1 م/ث', (o[g][k].reduce((a, b) => a + b, 0) * ST).toFixed(2));
