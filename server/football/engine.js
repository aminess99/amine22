// يحمّل محرك المباراة نفسه الذي يعمل على الهاتف. لا نسخة ثانية من القوانين.
const fs = require('fs'), vm = require('vm'), path = require('path'), D = path.join(__dirname, '../../public/football/');
const c = vm.createContext({ console, Math, performance, DataView, ArrayBuffer }), FILES = ['data', 'physics', 'roster', 'tune', 'match', 'actions', 'ai', 'keeper', 'rules', 'tactics', 'faces', 'netcode'];
vm.runInContext(FILES.map(f => fs.readFileSync(D + f + '.js', 'utf8')).join('\n') + ';globalThis.X={Match,TEAMS,FORMS,STYLES,AN,moodOf,encSnap,decSnap,encInputs,decInputs,quantInp,packEv,openEv,NEV,NET_V,SNAP_HZ,PRED,rosterOf,flipId}', c, { filename: 'engine' }); module.exports = c.X; module.exports.DIR = D;
