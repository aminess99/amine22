// يحمّل محرك المباراة نفسه الذي يعمل على الهاتف. لا نسخة ثانية من القوانين.
const fs = require('fs'), vm = require('vm'), path = require('path'), D = path.join(__dirname, '../../public/football/');
const c = vm.createContext({ console, Math, performance, DataView, ArrayBuffer }), FILES = [...JSON.parse(fs.readFileSync(D + 'engine.json', 'utf8')), 'faces.js', 'netcode.js'];
vm.runInContext(FILES.map(f => fs.readFileSync(D + f, 'utf8')).join('\n') + ';globalThis.X={Match,TEAMS,FORMS,STYLES,ORDERS,CFG,AN,moodOf,encSnap,decSnap,encInputs,decInputs,quantInp,packEv,openEv,NEV,NET_V,SNAP_HZ,PRED,rosterOf,flipId}', c, { filename: 'engine' }); module.exports = c.X; module.exports.DIR = D;
