// ترتيب ملفات المحرك مكتوب مرة واحدة في public/football/engine.json، ومنه يقرأ الجميع. src(['club']) يضيف ملفات بعد المحرك
const fs = require('fs'), path = require('path'), D = path.join(__dirname, '../../public/football/'), E = JSON.parse(fs.readFileSync(D + 'engine.json', 'utf8'));
module.exports = { D, E, src: (more = []) => [...E, ...more.map(f => f + '.js')].map(f => fs.readFileSync(D + f, 'utf8')).join('\n') };
