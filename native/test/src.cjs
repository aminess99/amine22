/* مصدر المحرك الذي تُترجم منه نسخة C++: ملفات native/engine فوق public/football */
const fs = require('fs'), path = require('path'), D = path.join(__dirname, '../../public/football/'), N = path.join(__dirname, '../engine/'), E = JSON.parse(fs.readFileSync(D + 'engine.json', 'utf8')).flatMap(f => f === 'physics/PlayerCollision.js' ? [f, 'physics/ContactReactions.js'] : [f]); /* نظام أضيف في نسخة C++ */
const read = x => fs.readFileSync(fs.existsSync(N + x) ? N + x : D + x, 'utf8');
module.exports = { D, E, read, src: (more = []) => [...E, ...more.map(f => f + '.js')].map(read).join('\n') };
