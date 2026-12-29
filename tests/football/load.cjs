// يحمّل محرك المباراة كما يحمّله المتصفح: سكربتات عادية في نطاق واحد
const fs = require('fs'), vm = require('vm'), path = require('path'), D = path.join(__dirname, '../../public/football/');
const c = vm.createContext({ console, Math, performance }); vm.runInContext(require('./files.cjs').src() + ';globalThis.X = { Match, TEAMS, AN, stepBall, HIT, FORMS, aimBall, bendAim, TUNE, DIFF, CFG, ORDERS }', c); module.exports = c.X;
