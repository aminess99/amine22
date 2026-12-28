/* لغة الشبكة المشتركة بين الهاتف والخادم. نفس الملف يعمل في الجهتين */
const NET_V = 5, SNAP_HZ = 30, STATES = ['idle', 'play', 'dead', 'set', 'goal', 'goaldone', 'half', 'end', 'pen', 'solo'], PHS = ['aim', 'run', 'fly', 'done'], KINDS = ['', 'pass', 'lob', 'shot', 'head', 'loose', 'through', 'clear'];
/* ما يلزم الهاتف ليتوقع حركة لاعبه بدقة */
const PRED = ['x', 'z', 'vx', 'vz', 'rot', 'ph', 'at', 'stun', 'boost', 'faceT', 'face', 'tu', 'cutCd', 'dash', 'hand', 'stam', 'fit', 'wx', 'wz', 'ws', 'spr'], TAU = Math.PI * 2;
const SNAP_LEN = 52 + 23 * 17 + PRED.length * 4, INP_LEN = 6;
const P_OFF = 52, E_OFF = P_OFF + 23 * 17, wrap = a => ((a % TAU) + TAU) % TAU;
function encSnap(m, side, time, ack, moods) {
  const B = new ArrayBuffer(SNAP_LEN), v = new DataView(B), b = m.ball, u = m.U[side], q = (o, x) => v.setInt16(o, clamp(Math.round(x * 500), -32767, 32767), true);
  v.setUint8(0, 1); v.setUint32(1, time, true); v.setUint32(5, ack, true); v.setUint8(9, STATES.indexOf(m.state)); v.setFloat32(10, m.st, true); v.setUint8(14, m.half); v.setFloat32(15, m.t, true); v.setUint8(19, m.score[0]); v.setUint8(20, m.score[1]); v.setUint8(21, u.ctl ? u.ctl.id : 255);
  q(22, b.x); q(24, b.y); q(26, b.z); q(28, b.vx); q(30, b.vy); q(32, b.vz); v.setUint8(34, b.owner ? b.owner.id : 255); v.setUint8(35, b.lastTeam); v.setUint8(36, (b.inNet ? 1 : 0) | Math.max(0, KINDS.indexOf(b.kind)) << 1); v.setUint8(37, b.target ? b.target.id : 255);
  const P = m.pen, S = m.sp; v.setFloat32(38, m.state === 'pen' ? P.az : S ? S.aim : 0, true); v.setFloat32(42, m.state === 'pen' ? P.ay : 0, true); v.setUint8(46, P ? PHS.indexOf(P.ph) : 0); v.setUint8(47, clamp(m.excite * 255 | 0, 0, 255)); v.setUint32(48, b.kick, true);
  for (let i = 0; i < 23; i++) {
    const p = m.pl[i] || m.ref, o = P_OFF + i * 17; v.setUint8(o, (p.off ? 1 : 0) | (p.call > 0 ? 2 : 0) | (p.look ? 4 : 0) | (p.side > 0 ? 8 : 0) | (p.hurt || 0) << 4); q(o + 1, p.x); q(o + 3, p.z); v.setUint16(o + 5, wrap(p.rot) / TAU * 65535, true); v.setUint16(o + 7, wrap(p.ph) / TAU * 65535, true); v.setUint8(o + 9, clamp(p.sp * 20, 0, 255)); v.setUint8(o + 10, p.an); v.setUint16(o + 11, clamp(p.at * 100, 0, 65535), true); v.setUint8(o + 13, (p.mv | 0) | (moods ? moods(m, p, time / 1000) : 0) << 4); v.setUint8(o + 14, p.dive ? clamp(p.dive.y * 80, 0, 255) : 80); v.setUint8(o + 15, clamp((p.stam || 0) * 255, 0, 255)); v.setUint8(o + 16, clamp((p.fit || 0) * 255, 0, 255));
  }
  const c = u.ctl; PRED.forEach((k, i) => v.setFloat32(E_OFF + i * 4, c && c[k] || 0, true)); return B;
}
/* الضيف (الفريق 1) يرى نفسه الفريق 0: نقلب الأرقام وندور الملعب نصف دورة */
const flipId = (i, side) => side && i < 22 ? (i + 11) % 22 : i;
function decSnap(B, side) {
  const v = new DataView(B), f = side ? -1 : 1, q = o => v.getInt16(o, true) / 500, turn = side ? Math.PI : 0, id = o => { const i = v.getUint8(o); return i === 255 ? -1 : flipId(i, side); };
  const s = { time: v.getUint32(1, true), ack: v.getUint32(5, true), state: STATES[v.getUint8(9)], st: v.getFloat32(10, true), half: v.getUint8(14), t: v.getFloat32(15, true), score: side ? [v.getUint8(20), v.getUint8(19)] : [v.getUint8(19), v.getUint8(20)], ctl: id(21), ball: { x: q(22) * f, y: q(24), z: q(26) * f, vx: q(28) * f, vy: q(30), vz: q(32) * f, owner: id(34), lastTeam: side ? 1 - v.getUint8(35) : v.getUint8(35), inNet: !!(v.getUint8(36) & 1), kind: KINDS[v.getUint8(36) >> 1], target: id(37), kick: v.getUint32(48, true) }, aim: v.getFloat32(38, true), ay: v.getFloat32(42, true), ph: PHS[v.getUint8(46)], excite: v.getUint8(47) / 255, pl: new Array(23), me: {} };
  if (s.state !== 'pen') s.aim += turn;
  for (let i = 0; i < 23; i++) { const o = P_OFF + i * 17, g = v.getUint8(o), mm = v.getUint8(o + 13); s.pl[flipId(i, side)] = { off: !!(g & 1), call: g & 2 ? 1 : 0, look: !!(g & 4), side: g & 8 ? 1 : -1, hurt: g >> 4 & 3, x: q(o + 1) * f, z: q(o + 3) * f, rot: v.getUint16(o + 5, true) / 65535 * TAU + turn, ph: v.getUint16(o + 7, true) / 65535 * TAU, sp: v.getUint8(o + 9) / 20, an: v.getUint8(o + 10), at: v.getUint16(o + 11, true) / 100, mv: mm & 15, mood: mm >> 4, dy: v.getUint8(o + 14) / 80, stam: v.getUint8(o + 15) / 255, fit: v.getUint8(o + 16) / 255 }; }
  PRED.forEach((k, i) => { let x = v.getFloat32(E_OFF + i * 4, true); if (side && (k === 'x' || k === 'z' || k === 'vx' || k === 'vz' || k === 'wx' || k === 'wz')) x = -x; if (side && (k === 'rot' || k === 'face')) x += Math.PI; s.me[k] = x; }); return s;
}
/* أمر حركة واحد لكل خطوة 1/60 من الثانية: ستة بايتات. الضيف يقلب الاتجاه قبل الإرسال */
function encInputs(list, side) { const B = new ArrayBuffer(6 + list.length * INP_LEN), v = new DataView(B), f = side ? -1 : 1; v.setUint8(0, 2); v.setUint8(1, list.length); v.setUint32(2, list[0].seq, true); list.forEach((I, i) => { const o = 6 + i * INP_LEN, c = x => clamp(Math.round(x * 127), -127, 127); v.setInt8(o, c(I.x * f)); v.setInt8(o + 1, c(I.z * f)); v.setInt8(o + 2, c(I.sx)); v.setInt8(o + 3, c(I.sy)); v.setUint8(o + 4, clamp(Math.round(I.mag * 255), 0, 255)); v.setUint8(o + 5, (I.sprint ? 1 : 0) | (I.press ? 2 : 0) | (I.double ? 4 : 0) | (I.jock ? 8 : 0)); }); return B; }
/* نفس التقريب في الجهتين، حتى يطابق التوقع حساب الخادم */
const quantInp = I => { const c = x => clamp(Math.round(x * 127), -127, 127) / 127; return { x: c(I.x), z: c(I.z), sx: c(I.sx), sy: c(I.sy), mag: clamp(Math.round(I.mag * 255), 0, 255) / 255, sprint: !!I.sprint, press: !!I.press, double: !!I.double, jock: !!I.jock }; };
function decInputs(v) {
  if (v.byteLength < 6) return null; const n = v.getUint8(1), s = v.getUint32(2, true); if (!n || n > 12 || v.byteLength !== 6 + n * INP_LEN) return null; const L = [];
  for (let i = 0; i < n; i++) { const o = 6 + i * INP_LEN, c = k => Math.max(-127, v.getInt8(o + k)) / 127, g = v.getUint8(o + 5); let x = c(0), z = c(1); const l = Math.hypot(x, z); if (l > 1.02) { x /= l; z /= l; } L.push({ seq: s + i, x, z, sx: c(2), sy: c(3), mag: Math.min(1, v.getUint8(o + 4) / 255), sprint: !!(g & 1), press: !!(g & 2), double: !!(g & 4), jock: !!(g & 8) }); } return L;
}
/* الأحداث: نرسل رقم اللاعب بدل كائنه */
const NEV = new Set(['kick', 'skill', 'slide', 'dash', 'first', 'bump', 'tackle', 'block', 'catch', 'save', 'punch', 'spill', 'rush', 'cut', 'whistle', 'bounce', 'post', 'net', 'set', 'dead', 'goal', 'goalDone', 'half', 'end', 'pen', 'penRes', 'sub', 'restart', 'pensNext', 'second', 'added', 'adv', 'advBack', 'quick', 'clear', 'reflex', 'stumble', 'injury', 'healed']);
const packEv = d => { if (d === null || typeof d !== 'object') return typeof d === 'number' ? Math.round(d * 100) / 100 : d; if (d.man) return { $p: d.id }; const o = {}; for (const k in d) { const x = d[k]; if (typeof x !== 'function' && k !== 'mark') o[k] = packEv(x); } return o; };
const openEv = (d, m, side) => { if (d === null || typeof d !== 'object') return d; if ('$p' in d) return m.pl[flipId(d.$p, side)]; const o = {}; for (const k in d) o[k] = openEv(d[k], m, side); if (side) { if (typeof o.team === 'number') o.team = 1 - o.team; if (typeof o.aim === 'number') o.aim += Math.PI; if (typeof o.s === 'number') o.s = -o.s; if ('y' in o && typeof o.z === 'number') o.z = -o.z; } return o; };
