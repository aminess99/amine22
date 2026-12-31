const EN = require('../../public/football/engine.json');
/* رقع نصية قبل الترجمة: الاسم الواحد الذي يحمل نوعين في JavaScript يأخذ اسمين */
const VP = require('./patches.cjs'), all = (a, b) => [a, b, 1];
/* كل ملف في نظامه: مجلد مستقل تحت native/src/systems */
const SYS = {
  player: ['gameplay/PlayerController', 'animation/AnimationController', 'animation/RootMotion', 'physics/PlayerCollision', 'physics/ContactReactions', 'physics/InteractionSystem', 'gameplay/InjurySystem', 'ai/PlayerAI', 'ai/DribblingAI', 'ai/TacklingAI', 'ai/PlayerSwitchingAI', 'roster'],
  ball: ['physics/BallPhysics', 'gameplay/BallController', 'gameplay/PossessionManager', 'ai/BallSeekingAI'],
  passing: ['ai/PassingAI', 'ai/ThroughBallAI'], shooting: ['ai/ShootingAI'], goalkeeper: ['ai/GoalkeeperAI'],
  team: ['ai/TeamAI', 'ai/TeamCoordinationAI', 'ai/TacticalAI', 'ai/DecisionSystem', 'ai/OffBallMovementAI', 'ai/DefensiveAI', 'ai/PressingAI'],
  animation: ['animation/MotionController', 'animation/BodyLayers', 'animation/MotionMatching', 'animation/AnimationBlending', '@human', 'faces', 'sim'],
  match: ['gameplay/MatchManager', 'gameplay/MatchRules', 'gameplay/Training', '@link', '@state'], settings: ['config', 'tune', 'data'], club: ['cards', 'league', 'club', '@club_state', '@club_link'],
};
module.exports = {
  dir: '../src/systems', sys: f => { const k = f.replace(/\.js$/, ''); return Object.keys(SYS).find(s => SYS[s].includes(k)) || 'other'; },
  files: [...EN.flatMap(f => f === 'physics/PlayerCollision.js' ? [f, 'physics/ContactReactions.js'] : f === 'gameplay/MatchRules.js' ? [f, 'gameplay/Training.js'] : [f]), '@link.js', 'animation/MotionController.js', '@human.js', 'animation/BodyLayers.js', 'animation/MotionMatching.js', 'animation/AnimationBlending.js', 'faces.js', '@state.js', 'sim.js', '@club_state.js', 'cards.js', 'league.js', 'club.js', '@club_link.js'],
  patch: { ...VP,
    'club.js': [['slotsOf(opt.form)', 'slotsOf(clubForm)'], ["const saveClub = () => save('club', club);", 'const saveClub = () => { clubDirty = 1; };'], ["const loadClub = () => { const c = load('club', {}); club = okClub(c) ? headed(c) : null; };", ''], ['Math.floor(Date.now() / 864e5)', 'today'], ["const backup = () => { const s = JSON.stringify({ ...club, mk: null }), b = btoa(unescape(encodeURIComponent(s))); return `SAF1.${hash(b).toString(36)}.${b}`; };", ''], ["function restore(t) { try { const [v, h, b] = String(t).trim().split('.'); if (v !== 'SAF1' || hash(b).toString(36) !== h) return false; const c = JSON.parse(decodeURIComponent(escape(atob(b)))); if (!okClub(c)) return false; club = headed(c); saveClub(); return true; } catch { return false; } }", '']],
    'roster.js': [["Object.defineProperty(man, 'tr', { value: T, configurable: true });", 'man.tr = T;']],
     
    'gameplay/MatchManager.js': [['p.face = null', 'p.face = 0']],
    'gameplay/MatchRules.js': [all('y: b.y, s, v: Math', 'y: b.y, sd: s, vel: Math'), all('y: b.y, s, v }', 'y: b.y, sd: s, vel: v }')], 'ai/TacklingAI.js': [['if (this.past && d', 'if (false && d'], ['const g = this.past(p.team); if (g && g.o === o && g.y < .7) d = Math.min(d, at(g.x, g.z));', '']], 'gameplay/InjurySystem.js': [['slot: p.i, k }', 'slot: p.i, back: k }']],
  },
  /* دوال تبقى مرجعاً لأنها لا تعيش بعد نطاقها، ودوال نسختها صحيحة لأن المتغير لا يتغير بعد إنشائها */
  byref: new Set(['physics/BallPhysics.js:70', 'physics/BallPhysics.js:80', 'gameplay/MatchRules.js:258']), okcopy: new Set(['ai/GoalkeeperAI.js:11', 'roster.js:2', 'gameplay/PlayerController.js:29', 'gameplay/PlayerController.js:35', 'gameplay/PlayerController.js:37', 'gameplay/PlayerController.js:38']),
  gpatch: [all('b.safe', 'b.safeG')],
  each: ['Match', 'Ent', 'Po', 'TeamMind', 'Pen', 'SetPiece'],
  drop: { 'gameplay/MatchManager.js': ['const extend ='] },
  names: { TEAMS: 'Nation',  'Match.ref': 'Ent', 'Match.ball': 'Ent', 'Match.gdP': 'Ent', 'Ev.p': 'Ent', 'Match.path': 'Ent', 'Match.pend': 'Pend', 'Match.dr': 'Drill', 'Match.pen': 'Pen', 'Match.gl': 'Goal', 'Match.goals': 'Goal', 'Ev.e_goal': 'Goal', 'Ev.e_set': 'SetPiece', 'Ev.e_pen': 'Pen', 'Match.pl': 'Ent', 'Match.cfg': 'MatchCfg', 'Match.sp': 'SetPiece', 'Match.tm': 'TeamMind', 'Match.D': 'Diff', 'Match.U': 'User' }, inline: new Set(['AN', 'POSS', 'DI']), cpp: {},
  types: {}, ext: {}, poly: new Set(['pk']),
  dyn: e => e.object.type === 'MemberExpression' && e.object.property.name === 'duel',
};
