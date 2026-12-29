/* استنتاج الأنواع: كل متغير وحقل ومعامل عقدة، والتوحيد يدمج العقدتين حين تلتقيان. أنواع أولية (num/bool/str/nul) أعلام، والباقي بنية */
let ID = 0; const LOG = { bad: [], mix: [] };
const kd = n => (n.num || n.bool ? 1 : 0) | (n.str ? 2 : 0) | (n.cls || n.fields && n.fields.size || n.dict || n.key ? 4 : 0) | (n.el || n.tup ? 8 : 0) | (n.fn ? 16 : 0), kn = n => [n.num && 'num', n.bool && 'bool', n.str && 'str', n.cls || n.fields && '{' + [...n.fields.keys()].slice(0, 8) + '}', n.dict && 'dict', n.el && 'arr', n.tup && 'tup', n.fn && 'fn'].filter(Boolean).join('|');
class Node {
  constructor(o) { this.id = ID++; this.p = null; Object.assign(this, o); }
}
const find = n => { while (n.p) { if (n.p.p) n.p = n.p.p; n = n.p; } return n; };
let where = ''; const at = w => { if (w !== undefined) where = w; return where; };
const FL = ['num', 'bool', 'str', 'nul', 'dict', 'numkey', 'hint', 'dynk'];
const mk = o => new Node(o || {}), num = () => mk({ num: 1, src: { num: where } }), bool = () => mk({ bool: 1, src: { bool: where } }), str = () => mk({ str: 1, src: { str: where } }), nul = () => mk({ nul: 1 });
const arr = (el, kind) => mk({ el: el || mk(), kind: kind || 'arr' });
const isObj = n => !!(n.el || n.tup || n.fields || n.dict || n.fn || n.ext || n.key);
let steps = 0; const changed = () => steps, touch = () => { steps++; };
function field(n, k, kind) {
  n = find(n); if (n.dict && !(n.fields && n.fields.has(k))) { return { node: dictVal(n), dict: true }; }
  if (!n.fields) { n.fields = new Map(); touch(); } let f = n.fields.get(k); if (!f) { f = { node: mk(), kind: kind || 'f' }; n.fields.set(k, f); touch(); } return f;
}
function dictVal(n) { n = find(n); if (!n.val) { n.val = mk(); touch(); } return n.val; }
/* يحوّل السجل إلى قاموس: كل الحقول من نوع واحد */
function toDict(n) { n = find(n); if (n.dict) return; n.dict = 1; touch(); const v = dictVal(n); if (n.fields) { const F = n.fields; n.fields = null; n.keys0 = [...F.keys()]; for (const f of F.values()) unify(v, f.node); } }
function collapse(n) { n = find(n); if (n.tup) { const T = n.tup; n.tup = null; if (!n.el) n.el = mk(); n.kind ||= 'arr'; touch(); for (const t of T) if (t) unify(n.el, t); } else if (!n.el && !n.str && !n.key) { n.el = mk(); n.kind ||= 'arr'; touch(); } n = find(n); return n.el || (n.el = mk()); }
function index(n, i) { n = find(n); if (n.el) return n.el; if (!n.tup) { n.tup = []; touch(); } if (!n.tup[i]) { n.tup[i] = mk(); touch(); } return n.tup[i]; }
function unify(a, b) {
  a = find(a); b = find(b); if (a === b) return a; if (b.cls && !a.cls || b.name && !a.name && !a.cls) { const t = a; a = b; b = t; }
  if (a.cls && b.cls && a.cls !== b.cls) LOG.bad.push([`صنفان ${a.cls} و${b.cls}`, where]);
  { const A = kd(a), B = kd(b); if (A && B && A !== B && true) LOG.mix.push(`${where}  ${kn(a)} + ${kn(b)}  ${JSON.stringify(a.src || {})} ${JSON.stringify(b.src || {})}`); if (A && B && !(A & B) ) return a; }
  b.p = a; touch(); if (b.name && a.name && a.name !== b.name) (LOG.merge ||= []).push(`${a.name}+${b.name} @ ${where}`);
  for (const f of FL) if (b[f]) { if (!a[f]) { a[f] = b[f]; } } if (b.src || a.src) a.src = { ...(b.src || {}), ...(a.src || {}) };
  if (b.ext) { if (a.ext && a.ext !== b.ext) LOG.bad.push([`خارجي ${a.ext}/${b.ext}`, where]); a.ext = b.ext; a.xf ||= b.xf; }
  if (b.kind && (!a.kind || a.kind === 'arr')) a.kind = b.kind; if (b.key) { if (a.key) later(a.key, b.key); else a.key = b.key; } if (b.lit) a.lit ||= b.lit; if (b.keys0) a.keys0 = [...new Set([...(a.keys0 || []), ...b.keys0])];
  const Q = []; if (b.val) { if (a.val) Q.push([a.val, b.val]); else a.val = b.val; }
  if (b.fn) { if (a.fn) { const n = Math.max(a.fn.ps.length, b.fn.ps.length); for (let i = 0; i < n; i++) if (!a.fn.ps[i]) a.fn.ps[i] = b.fn.ps[i]; else if (b.fn.ps[i]) Q.push([a.fn.ps[i], b.fn.ps[i]]); Q.push([a.fn.ret, b.fn.ret]); if (b.fn.rest) a.fn.rest = 1; if (b.fn.val) a.fn.val = 1; } else a.fn = b.fn; }
  const at1 = a.tup, bt = b.tup; if (a.el || b.el) { if (a.el && b.el) Q.push([a.el, b.el]); else a.el = a.el || b.el; a.tup = null; for (const T of [at1, bt]) if (T) for (const t of T) if (t) Q.push([a.el, t]); } else if (at1 || bt) { a.tup = at1 || bt; if (at1 && bt) { a.tup = at1.slice(); for (let i = 0; i < Math.max(at1.length, bt.length); i++) if (at1[i] && bt[i]) Q.push([at1[i], bt[i]]); else a.tup[i] = at1[i] || bt[i]; } }
  const af = a.fields, bf = b.fields; if (bf) { if (a.dict) { for (const [k, f] of bf) Q.push([dictVal(a), f.node]); (a.keys0 ||= []).push(...bf.keys()); a.fields = null; } else if (!af) a.fields = new Map(bf); else for (const [k, f] of bf) { const g = af.get(k); if (g && (g.kind === 'g') !== (f.kind === 'g')) { const [y, x] = g.kind === 'g' ? [g, f] : [f, g]; Q.push([find(y.node).fn.ret, x.node, k]); af.set(k, y); } else if (g) { Q.push([g.node, f.node, k]); if (f.kind !== 'f') { g.kind = f.kind; g.def = f.def; } } else af.set(k, f); } }
  if (a.dict && af) { a.fields = null; (a.keys0 ||= []).push(...af.keys()); for (const f of af.values()) Q.push([dictVal(a), f.node]); }
  b.fields = b.fn = b.tup = b.el = b.val = null; for (const [x, y, k] of Q) { const w = where; if (k) where += ' .' + k; unify(x, y); where = w; } return find(a);
}
const later = (a, b) => unify(a, b);
module.exports = { Node, find, mk, num, bool, str, nul, arr, field, dictVal, toDict, collapse, index, unify, LOG, at, isObj, changed, touch };
