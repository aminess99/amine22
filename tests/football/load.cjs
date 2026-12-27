// يحمّل محرك المباراة كما يحمّله المتصفح: سكربتات عادية في نطاق واحد
const fs = require('fs'), vm = require('vm'), path = require('path'), D = path.join(__dirname, '../../public/football/');
const c = vm.createContext({ console, Math, performance }); vm.runInContext(['data', 'sim'].map(f => fs.readFileSync(D + f + '.js', 'utf8')).join('\n') + ';globalThis.X = { Match, TEAMS, AN, DIFF, stepBall }', c); module.exports = c.X;
