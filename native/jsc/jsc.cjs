/* مترجم صغير من JavaScript اللعبة إلى C++.  node jsc.cjs [فحص] */
const fs = require('fs'), path = require('path'), ac = require('./acorn'), { Infer } = require('./infer.cjs'), Ty = require('./types.cjs'), cfg = require(process.env.CFG || './config.cjs'), { find } = Ty;
const D = path.join(__dirname, cfg.base || '../../public/football/'), N = path.join(__dirname, '../engine/'), files = [];
/* ملف في native/engine يحل محل نظيره الأصلي: تطوير نسخة C++ لا يغيّر لعبة جافاسكربت */
const own = f => !process.env.ORIG && !cfg.base && fs.existsSync(N + f) ? N + f : D + f;
for (const f of cfg.files) { let src = fs.readFileSync(f[0] === '@' ? path.join(__dirname, f.slice(1)) : own(f), 'utf8'); for (const [a, b] of cfg.gpatch) src = src.split(a).join(b); for (const [a, b, al] of cfg.patch[f] || []) { if (!src.includes(a)) { if (al) continue; throw Error(`رقعة ${f}: ${a}`); } src = al ? src.split(a).join(b) : src.replace(a, () => b); } const com = [], ast = ac.parse(src, { ecmaVersion: 2022, locations: true, onComment: com }); ast.body = ast.body.filter(s => !(s.type === 'IfStatement' && src.slice(s.start, s.end).startsWith('if (typeof module')) && !(cfg.drop[f] || []).some(d => src.slice(s.start, s.end).startsWith(d))); files.push({ name: f, src, ast, com }); }
const I = new Infer(cfg); I.program(files);
if (process.argv[2] !== 'emit') { console.log('أخطاء', I.errs.length, '| تعارض', Ty.LOG.bad.length); console.log(I.errs.slice(0, 40).join('\n')); console.log(Ty.LOG.bad.slice(0, 20)); console.log('خلط', Ty.LOG.mix.length, '\n' + [...new Set(Ty.LOG.mix)].join('\n')); console.log((Ty.LOG.merge || []).slice(0, 30).join('\n')); }
module.exports = { I, files, cfg };
if (require.main === module && process.argv[2]) { require('./emit.cjs').emit(I, files, cfg, process.argv[2]); }
