/* يجمع public/football/config/*.json في config.js الذي تقرؤه اللعبة والخادم. عدّل ملفات JSON ثم:
     node tools/football/config.cjs           يكتب config.js
     node tools/football/config.cjs --check   يفحص أن config.js مطابق لملفات JSON (ضمن الاختبارات) */
const fs = require('fs'), path = require('path'), D = path.join(__dirname, '../../public/football/'), F = fs.readdirSync(D + 'config').filter(f => f.endsWith('.json')).sort(), o = {};
for (const f of F) { const j = JSON.parse(fs.readFileSync(D + 'config/' + f, 'utf8')); delete j._; o[f.slice(0, -5)] = j; const bad = (v, k) => typeof v === 'number' ? !Number.isFinite(v) && console.error('قيمة غير صالحة', f, k) : v && typeof v === 'object' && Object.entries(v).forEach(([a, b]) => bad(b, k + '.' + a)); bad(j, ''); }
const s = `/* مولّد من config/*.json. لا تعدّله هنا: عدّل ملفات JSON ثم شغّل node tools/football/config.cjs */\nconst CFG = {\n${Object.entries(o).map(([k, v]) => `  ${k}: ${JSON.stringify(v)},`).join('\n')}\n};\nconst DIFF = CFG.difficulty;\n`;
if (process.argv[2] === '--check') { const same = fs.readFileSync(D + 'config.js', 'utf8') === s; console.log(same ? 'config.js مطابق لملفات JSON' : 'config.js قديم: شغّل node tools/football/config.cjs'); process.exit(same ? 0 : 1); }
fs.writeFileSync(D + 'config.js', s); console.log('config.js', F.length, 'ملفات');
