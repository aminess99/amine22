/* المرور على الشجرة: يربط كل اسم بمتغيره، ويعطي كل تعبير عقدة نوع، ويؤجل ما لا يُعرف بعد */
const Ty = require('./types.cjs'), { find, mk, num, bool, str, nul, arr, field, dictVal, toDict, collapse, index, unify, LOG, at } = Ty;
class Scope { constructor(up, fn) { this.up = up; this.v = new Map(); this.fn = fn || up && up.fn; } get(n) { for (let s = this; s; s = s.up) { const v = s.v.get(n); if (v) return v; } return null; } add(n, o) { const v = { name: n, node: mk(), set: 0, ...o }; this.v.set(n, v); return v; } }
const AM = { map: 1, filter: 1, forEach: 1, find: 1, findIndex: 1, some: 1, every: 1, reduce: 1, sort: 1, push: 1, pop: 1, shift: 1, unshift: 1, splice: 1, join: 1, fill: 1, flat: 1, flatMap: 1, reverse: 1, subarray: 1, findLast: 1 }, SM = { charCodeAt: 1, split: 1, startsWith: 1, endsWith: 1, trim: 1, replace: 1, toUpperCase: 1, padStart: 1, toLowerCase: 1 }, AMB = { slice: 1, indexOf: 1, includes: 1, at: 1, concat: 1, length: 1 };
const TA = { Float64Array: 'f64', Float32Array: 'f32', Int16Array: 'i16', Int32Array: 'i32', Uint8Array: 'u8' };
class Infer {
  constructor(opt) { this.opt = opt; this.g = new Scope(null, null); this.cls = new Map(); this.pend = []; this.errs = []; this.globals = []; this.objs = []; this.file = ''; this.fns = []; this.ext = opt.ext || {}; for (const k in this.ext) this.g.add(k, { ext: this.ext[k], extn: k, global: true }).node = this.xty(this.ext[k]); }
  /* أنواع خارجية تُكتب نصاً: num, bool, str, void, [T] مصفوفة, {T} قاموس, fn(a,b)->r, Name */
  xty(t) { if (typeof t === 'function') return t(this); const m = /^fn\((.*)\)->(.*)$/.exec(t); if (m) return mk({ fn: { ps: m[1] ? m[1].split(';').map(x => this.xty(x)) : [], ret: this.xty(m[2]), rest: 0, val: m[2] !== 'void' } }); if (t === 'num') return num(); if (t === 'bool') return bool(); if (t === 'str') return str(); if (t === 'void' || t === '?') return mk(); if (t[0] === '[') return arr(this.xty(t.slice(1, -1))); if (t[0] === '{') { const n = mk({ dict: 1, str: 0 }); n.val = this.xty(t.slice(1, -1)); return n; } if (this.cls.has(t)) return this.cls.get(t); const X = this.opt.types[t]; if (!X) throw Error('نوع خارجي ' + t); const n = mk({ ext: t, name: t, cls: t, fields: new Map() }); this.cls.set(t, n); for (const k in X) { const mm = /^(m|g) (.*)$/.exec(X[k]); n.fields.set(k, { node: this.xty(mm ? mm[2] : X[k]), kind: mm ? mm[1] === 'm' ? 'm' : 'g' : 'f' }); } return n; }
  w(n) { return this.file + ':' + (n && n.loc ? n.loc.start.line + ':' + n.loc.start.column : '?'); }
  err(n, m) { this.errs.push(this.w(n) + ' ' + m); }
  later(f) { const w = at(); this.pend.push(k => { const o = at(w), r = f(k); at(o); return r; }); }
  run() { for (let force = 0; force < 3; force++) for (let go = true; go;) { go = false; const Q = this.pend; this.pend = []; const s0 = Ty.changed(); for (const f of Q) if (!f(force)) this.pend.push(f); if (this.pend.length < Q.length || Ty.changed() !== s0) go = true; if (go && force) force = 0; } }
  program(files) { this.prog0(files); for (const t of this.tups || []) { const n = find(t); if (n.tup && n.tup.length > 1 && n.tup.every(q => q && (find(q).fields || find(q).cls))) { at('صف سجلات'); collapse(n); } } this.run(); }
  prog0(files) {
    /* أسماء عامة أولاً */
    for (const F of files) { this.file = F.name; this.hoist(F.ast.body, this.g, true); }
    for (const F of files) { this.file = F.name; for (const s of F.ast.body) this.stmt(s, this.g); }
    this.run();
  }
  hoist(body, sc, glob) {
    for (const s of body) {
      if (s.type === 'FunctionDeclaration') { const v = sc.add(s.id.name, { fnDef: s, global: glob, file: this.file }); s.v = v; if (glob) this.globals.push(v); this.fnNode(s, sc, null, v); v.node = s.t; }
      else if (s.type === 'VariableDeclaration') { for (const d of s.declarations) { this.decl(d.id, sc, { kind: s.kind, global: glob, file: this.file, init: d.init }); if (d.init && d.init.type === 'MemberExpression' && d.init.object.name === 'Math' && d.init.property.name !== 'PI') d.id.v.math = d.init.property.name; } for (const d of s.declarations) if (d.id.type === 'Identifier' && d.init && /Function/.test(d.init.type) && s.kind === 'const' && !glob && this.opt.poly.has(d.id.name)) { d.id.v.fnDef = d.init; d.id.v.sc = sc; d.id.v.lpoly = 1; } if (glob) for (const d of s.declarations) if (d.id.type === 'Identifier' && d.init && /Function/.test(d.init.type) && s.kind === 'const') { const v = d.id.v; v.fnDef = d.init; d.init.v = v; this.fnNode(d.init, sc, null, v); unify(v.node, d.init.t); } }
      else if (s.type === 'ClassDeclaration') { const n = mk({ cls: s.id.name, name: s.id.name, fields: new Map() }); this.cls.set(s.id.name, n); s.n = n; sc.add(s.id.name, { cls: s, node: n, global: glob, file: this.file }); this.classBody(s.body, n, sc); }
      else if (s.type === 'ExpressionStatement' && s.expression.type === 'CallExpression' && s.expression.callee.name === 'extend') { this.classBody(s.expression.arguments[0].body, this.cls.get('Match'), sc); }
    }
  }
  classBody(b, n, sc) { b.n = n; for (const m of b.body) { const k = m.key.name; m.n = n; m.file = this.file; this.fnNode(m.value, sc, n, null); m.value.nm = k; m.value.cls = n; const F = find(n).fields; if (m.kind === 'constructor') { F.set('constructor', { node: m.value.t, kind: 'c', def: m }); continue; } const kind = m.kind === 'get' ? 'g' : m.kind === 'set' ? 's' : 'm'; if (kind === 's') { F.set('set ' + k, { node: m.value.t, kind: 's', def: m }); const g = F.get(k); if (g) unify(g.node.fn ? g.node.fn.ret : find(g.node).fn.ret, find(m.value.t).fn.ps[0]); } else { F.set(k, { node: m.value.t, kind, def: m }); const s = F.get('set ' + k); if (s && kind === 'g') unify(find(s.node).fn.ps[0], find(m.value.t).fn.ret); } } }
  /* عقدة دالة: معاملات ونتيجة. الجسم يُستنتج لاحقاً مرة واحدة */
  fnNode(f, sc, self, v) { const s = f.sc = new Scope(sc, f); f.up = sc.fn; f.self = self || (f.type === 'ArrowFunctionExpression' ? sc.fn && sc.fn.self : null); f.ps = f.params.map((p, i) => { const q = p.type === 'AssignmentPattern' ? p.left : p.type === 'RestElement' ? p.argument : p; let n; if (q.type === 'Identifier') { const vv = s.add(q.name, { param: true, fn: f }); q.v = vv; n = vv.node; if (p.type === 'RestElement') unify(n, arr()); } else { n = mk(); q.pt = n; } return n; }); f.ret = mk(); f.file = this.file; f.t = mk({ fn: { ps: f.ps, ret: f.ret, rest: f.params.some(p => p.type === 'RestElement') ? 1 : 0, val: 0 } }); return f.t; }
  fnBody(f) { if (f.done) return; f.done = 1; this.fns.push(f); const s = f.sc; f.params.forEach((p, i) => { let q = p; if (p.type === 'AssignmentPattern') { const t = this.ex(p.right, s); unify(f.ps[i], t); q = p.left; } if (q.type !== 'Identifier' && q.type !== 'RestElement') { this.declPat(q, s, { kind: 'const' }); this.bindPat(q, f.ps[i], s); } }); if (f.body.type === 'BlockStatement') this.block(f.body, s); else { const t = this.ex(f.body, s); f.retv = 1; unify(f.ret, t); find(f.t).fn.val = 1; } }
  decl(id, sc, o) { if (id.type === 'Identifier') { id.v = sc.add(id.name, { ...o, fn: sc.fn, sc }); id.v.decl = id; if (o.global) this.globals.push(id.v); } else this.declPat(id, sc, o); }
  declPat(p, sc, o) { if (p.type === 'Identifier') return this.decl(p, sc, o); if (p.type === 'ObjectPattern') for (const q of p.properties) this.declPat(q.value || q.argument, sc, o); else if (p.type === 'ArrayPattern') for (const q of p.elements) q && this.declPat(q, sc, o); else if (p.type === 'AssignmentPattern') this.declPat(p.left, sc, o); else if (p.type === 'RestElement') this.declPat(p.argument, sc, o); else if (p.type !== 'MemberExpression') this.err(p, 'نمط ' + p.type); }
  bindPat(p, n, sc) { at(this.w(p));
    p.pt = n; if (p.type === 'Identifier') { const v = p.v || (p.v = sc.get(p.name)); if (!v) return this.err(p, 'مجهول ' + p.name); if (!p.decl) v.set++; unify(v.node, n); p.t = v.node; } else if (p.type === 'MemberExpression') { const t = this.ex(p, sc, 'set'); unify(t, n); }
    else if (p.type === 'AssignmentPattern') { unify(n, this.ex(p.right, sc)); this.bindPat(p.left, n, sc); }
    else if (p.type === 'ObjectPattern') for (const q of p.properties) { const f = this.member(n, q.key.name, q); this.bindPat(q.value, f, sc); }
    else if (p.type === 'ArrayPattern') { p.elements.forEach((q, i) => { if (!q) return; if (q.type === 'RestElement') { const r = arr(collapse(n)); this.bindPat(q.argument, r, sc); return; } const f = index(n, i); this.bindPat(q, f, sc); }); } }
  block(b, sc) { const s = b.sc = new Scope(sc); this.hoist(b.body, s); for (const q of b.body) this.stmt(q, s); }
  stmt(s, sc) {
    at(this.w(s)); s.scope = sc; switch (s.type) {
      case 'VariableDeclaration': for (const d of s.declarations) { if (d.id.type === 'Identifier' && !d.id.v) this.decl(d.id, sc, { kind: s.kind }); else if (d.id.type !== 'Identifier' && !d.id.dd) { d.id.dd = 1; } if (d.init) { if (d.id.v && d.id.v.lpoly) continue; const t = this.ex(d.init, sc); if (d.id.type === 'Identifier') { if (!d.init.fnDone) unify(d.id.v.node, t); if (sc === this.g && d.init.type === 'ObjectExpression' && s.kind === 'const') { const n = find(t); if (!n.dict && !n.name) n.name = cap(d.id.name); } } else { const mark = p => { if (p.type === 'Identifier') p.decl = 1; else if (p.type === 'ObjectPattern') p.properties.forEach(q => mark(q.value)); else if (p.type === 'ArrayPattern') p.elements.forEach(q => q && mark(q)); else if (p.type === 'AssignmentPattern') mark(p.left); else if (p.type === 'RestElement') mark(p.argument); }; mark(d.id); this.bindPat(d.id, t, sc); } } } break;
      case 'FunctionDeclaration': this.fnBody(s); break;
      case 'ClassDeclaration': this.clsBody(s.body); break;
      case 'ExpressionStatement': if (s.expression.type === 'CallExpression' && s.expression.callee.name === 'extend' && s.expression.arguments[0].type === 'ClassExpression') { this.clsBody(s.expression.arguments[0].body); break; } this.ex(s.expression, sc, 'stmt'); break;
      case 'ReturnStatement': { const f = sc.fn; if (s.argument) { const t = this.ex(s.argument, sc); f.retv = 1; find(f.t).fn.val = 1; unify(f.ret, t); } else f.ret0 = 1; break; }
      case 'IfStatement': this.ex(s.test, sc, 'cond'); this.stmt(s.consequent, sc); if (s.alternate) this.stmt(s.alternate, sc); break;
      case 'BlockStatement': this.block(s, sc); break;
      case 'ForStatement': { const q = s.sc = new Scope(sc); if (s.init) { if (s.init.type === 'VariableDeclaration') { this.hoist([s.init], q); this.stmt(s.init, q); } else this.ex(s.init, q, 'stmt'); } if (s.test) this.ex(s.test, q, 'cond'); if (s.update) this.ex(s.update, q, 'stmt'); this.stmt(s.body, q); break; }
      case 'ForOfStatement': case 'ForInStatement': { const q = s.sc = new Scope(sc), t = this.ex(s.right, sc); let el; if (s.type === 'ForInStatement') { el = mk({}); this.later(() => { const n = find(t); toDict(n); unify(el, this.keyOf(n)); return true; }); } else el = this.iter(t, s.right); const d = s.left.type === 'VariableDeclaration' ? s.left.declarations[0].id : s.left; if (s.left.type === 'VariableDeclaration') { this.decl(d, q, { kind: s.left.kind }); const mark = p => { if (p.type === 'Identifier') p.decl = 1; else if (p.type === 'ArrayPattern') p.elements.forEach(z => z && mark(z)); else if (p.type === 'ObjectPattern') p.properties.forEach(z => mark(z.value)); }; mark(d); } this.bindPat(d, el, q); this.stmt(s.body, q); break; }
      case 'WhileStatement': this.ex(s.test, sc, 'cond'); this.stmt(s.body, sc); break;
      case 'DoWhileStatement': this.stmt(s.body, sc); this.ex(s.test, sc, 'cond'); break;
      case 'SwitchStatement': { const t = this.ex(s.discriminant, sc); for (const c of s.cases) { if (c.test) { const q = this.ex(c.test, sc); unify(t, q); } for (const z of c.consequent) this.stmt(z, sc); } break; }
      case 'BreakStatement': case 'ContinueStatement': case 'EmptyStatement': break;
      default: this.err(s, 'جملة ' + s.type);
    }
  }
  clsBody(b) { for (const m of b.body) this.fnBody(m.value); }
  keyOf(n) { n = find(n); if (!n.key) n.key = n.numkey ? num() : str(); return n.key; }
  iter(t, e) { const el = mk(); this.later(force => { const n = find(t); if (n.str && !n.el) { unify(el, str()); return true; } if (n.kind === 'map') { unify(index(el, 0), n.key); unify(index(el, 1), n.val); return true; } if (n.el || n.tup || force > 0) { unify(el, collapse(n)); return true; } return false; }); return el; }
  member(n, k, e) {
    n = find(n); if (n.cls) { const f = n.fields.get(k) || field(n, k).node && n.fields.get(k); if (f.kind === 'g') return find(f.node).fn.ret; return f.node; }
    const f = field(n, k); return f.node;
  }
  /* نوع التعبير. ctx: 'cond' في شرط، 'stmt' قيمته مهملة، 'set' هدف إسناد */
  ex(e, sc, ctx) { const w0 = at(this.w(e)); e.ctx = ctx; const t = this.ex2(e, sc, ctx); e.t = t; at(w0); return t; }
  ex2(e, sc, ctx) {
    switch (e.type) {
      case 'Literal': if (e.value === null) return nul(); return typeof e.value === 'number' ? mk({ num: 1, src: { num: this.w(e) } }) : typeof e.value === 'boolean' ? bool() : mk({ str: 1, src: { str: this.w(e) } });
      case 'TemplateLiteral': for (const q of e.expressions) this.ex(q, sc); return str();
      case 'Identifier': { if (e.name === 'undefined') return nul(); if (e.name === 'NaN' || e.name === 'Infinity') return num(); const v = sc.get(e.name); if (!v) { this.err(e, 'اسم مجهول ' + e.name); return mk(); } e.v = v; v.used = 1; if (v.fn !== sc.fn && !v.global) { v.cap = 1; (sc.fn.caps ||= new Set()).add(v); } return v.node; }
      case 'ThisExpression': { const s = sc.fn && sc.fn.self; if (!s) { this.err(e, 'this'); return mk(); } return s; }
      case 'UnaryExpression': { if (e.operator === '!') { this.ex(e.argument, sc, 'cond'); return bool(); } const t = this.ex(e.argument, sc, e.operator === 'delete' ? 'set' : undefined); if (e.operator === 'typeof') return str(); if (e.operator === 'void') return nul(); if (e.operator === 'delete') return bool(); return num(); }
      case 'UpdateExpression': { const t = this.ex(e.argument, sc, 'set'); if (e.argument.type === 'Identifier') e.argument.v.set++; unify(t, num()); return num(); }
      case 'BinaryExpression': {
        const a = this.ex(e.left, sc), b = this.ex(e.right, sc), o = e.operator; if (o === 'in') { this.later(() => { if (find(b).cls) return true; toDict(b); return true; }); return bool(); }
        if (/^([<>]=?|[=!]==?)$/.test(o)) { if (/=/.test(o) && o.length > 1) this.later(f => { const x = find(a), y = find(b); if (x.str && !y.str && !Ty.isObj(y) && !y.nul) { unify(x, y); return true; } if (y.str && !x.str && !Ty.isObj(x) && !x.nul) { unify(x, y); return true; } return f > 0; }); return bool(); }
        if (o === '+') { const r = mk(); this.later(f => { const x = find(a), y = find(b); if (x.str || y.str) { unify(r, str()); return true; } if ((x.num || x.bool) && (y.num || y.bool) || f > 0) { unify(r, num()); return true; } return false; }); return r; }
        return num();
      }
      case 'LogicalExpression': {
        const o = e.operator; if (ctx === 'cond' && o !== '??') { this.ex(e.left, sc, 'cond'); this.ex(e.right, sc, 'cond'); return bool(); } if (ctx === 'stmt') { this.ex(e.left, sc, o === '??' ? undefined : 'cond'); this.ex(e.right, sc, 'stmt'); return mk(); }
        const a = this.ex(e.left, sc, o === '&&' ? 'cond' : undefined), b = this.ex(e.right, sc); if (o === '&&') return b;
        if (o === '??') { unify(a, b); return a; }
        const pureBool = x => x.type === 'BinaryExpression' && /[<>=]/.test(x.operator) || x.type === 'UnaryExpression' && x.operator === '!' || x.type === 'LogicalExpression' && x.operator === '&&' && pureBool(x.right); if (pureBool(e.left)) return b; return unify(a, b);
      }
      case 'ConditionalExpression': { this.ex(e.test, sc, 'cond'); if (ctx === 'cond') { this.ex(e.consequent, sc, 'cond'); this.ex(e.alternate, sc, 'cond'); return bool(); } if (ctx === 'stmt') { this.ex(e.consequent, sc, 'stmt'); this.ex(e.alternate, sc, 'stmt'); return mk(); } const a = this.ex(e.consequent, sc), b = this.ex(e.alternate, sc); return unify(a, b); }
      case 'SequenceExpression': { let t; e.expressions.forEach((q, i) => { t = this.ex(q, sc, i < e.expressions.length - 1 ? 'stmt' : ctx); }); return t; }
      case 'ChainExpression': return this.ex(e.expression, sc, ctx);
      case 'AssignmentExpression': {
        if (e.operator === '=') { const t = this.ex(e.right, sc); if (e.left.type === 'ArrayPattern' || e.left.type === 'ObjectPattern') { this.bindPat(e.left, t, sc); return t; } const l = this.ex(e.left, sc, 'set'); if (e.left.type === 'Identifier' && e.left.v) e.left.v.set++; at(this.w(e)); const isN = q => q.type === 'AssignmentExpression' ? isN(q.right) : q.type === 'Literal' && q.value === null || q.type === 'Identifier' && q.name === 'undefined'; if (isN(e.right)) { unify(l, t); return nul(); } return unify(l, t); }
        const l = this.ex(e.left, sc, 'set'), t = this.ex(e.right, sc); if (e.left.type === 'Identifier' && e.left.v) e.left.v.set++; if (/^(\|\||&&|\?\?)=$/.test(e.operator)) return unify(l, t); if (e.operator === '+=') { this.later(f => { const x = find(l), y = find(t); if (x.str || y.str) { unify(l, str()); return true; } if (f > 0 || x.num) { unify(l, num()); return true; } return false; }); return l; } unify(l, num()); return l;
      }
      case 'ArrowFunctionExpression': case 'FunctionExpression': if (!e.t) this.fnNode(e, sc, null, null); this.fnBody(e); return e.t;
      case 'ArrayExpression': { if (e.elements.some(q => !q || q.type === 'SpreadElement')) { const el = mk(); for (const q of e.elements) { if (!q) continue; if (q.type === 'SpreadElement') { const t = this.ex(q.argument, sc); q.t = t; unify(el, this.iter(t, q)); } else unify(el, this.ex(q, sc)); } return arr(el); } if (!e.elements.length) return mk({ tup: [], empty: 1 }); { const n = mk({ tup: e.elements.map(q => this.ex(q, sc)), kind: 'arr' }); (this.tups ||= []).push(n); return n; } }
      case 'ObjectExpression': return this.obj(e, sc);
      case 'NewExpression': return this.nw(e, sc);
      case 'MemberExpression': return this.mem(e, sc, ctx);
      case 'CallExpression': return this.call(e, sc, ctx);
      case 'ClassExpression': return mk();
      default: this.err(e, 'تعبير ' + e.type); return mk();
    }
  }
  obj(e, sc) {
    const n = e.n || (e.n = mk({ fields: new Map() })); e.sc = sc; const num0 = e.properties.length && e.properties.every(p => p.type === 'Property' && (p.computed || typeof p.key.value === 'number')) && e.properties.length;
    if (num0) { const k = mk(); n.key = k; n.val = mk(); n.dict = 1; n.fields = null; for (const p of e.properties) { unify(k, this.ex(p.key, sc)); unify(n.val, this.ex(p.value, sc)); } return n; }
    for (const p of e.properties) {
      if (p.type === 'SpreadElement') { const t = this.ex(p.argument, sc); at(this.w(p)); unify(n, t); continue; }
      const k = p.computed ? null : p.key.name ?? String(p.key.value); if (p.computed) { this.ex(p.key, sc); toDict(n); unify(dictVal(n), this.ex(p.value, sc)); continue; }
      if (p.value.type === 'FunctionExpression' && (p.method || p.kind !== 'init')) { const top = sc === this.g; this.fnNode(p.value, sc, usesThis(p.value) || top ? n : null, null); p.value.nm = k; const self = find(n); if (top) { p.value.cls = n; p.n = n; p.file = this.file; self.fields.set(k, { node: p.value.t, kind: p.kind === 'get' ? 'g' : 'm', def: p }); this.later(() => { const w = this.file; this.file = p.file; this.fnBody(p.value); this.file = w; return true; }); } else { unify(field(n, k).node, p.value.t); this.fnBody(p.value); } continue; }
      const f = field(n, k); at(this.w(p)); unify(f.node, this.ex(p.value, sc));
    }
    return n;
  }
  nw(e, sc) {
    const c = e.callee.name; if (TA[c]) { const a = e.arguments.map(q => this.ex(q, sc)); return arr(num(), TA[c]); }
    if (c === 'Array') { this.ex(e.arguments[0], sc); return arr(); }
    if (c === 'Set') { const el = mk(); if (e.arguments[0]) unify(el, this.iter(this.ex(e.arguments[0], sc))); return arr(el, 'set'); }
    if (c === 'Map') { e.arguments.forEach(q => this.ex(q, sc)); const n = mk({ kind: 'map', dict: 1 }); n.key = mk(); n.val = mk(); return n; }
    if (this.cls.has(c)) { const n = this.cls.get(c), k = find(n).fields.get('constructor'); const a = e.arguments.map(q => this.ex(q, sc)); if (k) a.forEach((t, i) => find(k.node).fn.ps[i] && unify(find(k.node).fn.ps[i], t)); return n; }
    e.arguments.forEach(q => this.ex(q, sc)); if (c === 'Error') return mk(); this.err(e, 'new ' + c); return mk();
  }
  mem(e, sc, ctx) {
    const o = e.object; if (o.type === 'Identifier' && o.name === 'Math' && !e.computed) return num(); const t = this.ex(o, sc);
    if (!e.computed) {
      const k = e.property.name; if (k === 'length') { const r = num(); this.later(f => { const n = find(t); if (n.el || n.tup || n.str || n.cls) return true; if (f > 0) { collapse(n); return true; } return false; }); return r; }
      const n = find(t); if (n.kind === 'map' || n.kind === 'set') if (k === 'size') return num(); const r = this.member(t, k, e); return r;
    }
    const pt = e.property, kt = this.ex(pt, sc), r = mk(); if (pt.type === 'Literal' && typeof pt.value === 'number') { const n = find(t); if (!n.key && !n.dict && !n.str) { return index(t, pt.value); } }
    this.later(f => { let n = find(t); const k = find(kt); if (n.str && !Ty.isObj(n)) { unify(r, str()); return true; } if (n.cls && !n.el || this.opt.dyn && this.opt.dyn(e, n)) { e.dyn = 1; const want = this.opt.dynT ? this.opt.dynT(e) : 'num'; unify(r, this.xty(want)); return true; } if (n.key || n.dict) { unify(dictVal(n), r); unify(this.keyOf(n), kt); return true; } if (k.str) { toDict(n); unify(dictVal(n), r); unify(this.keyOf(n), kt); return true; } if (n.fields && !n.el && !n.tup && !n.cls && k.num) { toDict(n); n = find(n); n.key ||= mk(); unify(n.key, num()); unify(dictVal(n), r); return true; } if (n.el || n.tup || f > 1 || f > 0 && (k.num || k.bool)) { unify(collapse(n), r); return true; } return false; });
    return r;
  }
  cb(t, args) { /* استدعاء دالة بمعاملات معروفة النوع */ const n = find(t); if (!n.fn) { n.fn = { ps: [], ret: mk(), rest: 0, val: 0 }; Ty.touch(); } const F = find(t).fn; args.forEach((a, i) => { if (F.ps[i]) unify(F.ps[i], a); }); return find(t).fn.ret; }
  call(e, sc, ctx) {
    const c = e.callee, A = e.arguments; if (c.type === 'MemberExpression' && !c.computed) {
      const o = c.object, k = c.property.name; if (o.type === 'Identifier' && !sc.get(o.name)) {
        if (o.name === 'Math') { for (const a of A) { const q = a.type === 'SpreadElement' ? a.argument : a; const t = this.ex(q, sc); a.t = t; if (a.type === 'SpreadElement') unify(collapse(t), num()); else if (!find(t).num && !find(t).bool) this.later(() => { const n = find(t); if (!Ty.isObj(n) && !n.str && !n.num) unify(n, mk({ hint: 1 })); return true; }); } return num(); }
        if (o.name === 'Object') { const T = A.map(a => this.ex(a, sc)); if (k === 'assign') { for (let i = 1; i < T.length; i++) unify(T[0], T[i]); return T[0]; } if (k === 'keys') { const r = arr(); this.later(() => { toDict(T[0]); unify(r.el ? r.el : find(r).el, this.keyOf(T[0])); return true; }); return r; } if (k === 'values') { const r = arr(); this.later(() => { toDict(T[0]); unify(find(r).el, dictVal(T[0])); return true; }); return r; } if (k === 'entries') { const el = mk({ tup: [mk(), mk()] }), r = arr(el); this.later(() => { toDict(T[0]); unify(index(el, 0), this.keyOf(T[0])); unify(index(el, 1), dictVal(T[0])); return true; }); return r; } if (k === 'fromEntries') { const n = mk({ dict: 1 }); n.val = mk(); const el = this.iter(T[0]); unify(dictVal(n), index(el, 1)); unify(this.keyOf(n), index(el, 0)); return n; } this.err(e, 'Object.' + k); return mk(); }
        if (o.name === 'Array') { if (k === 'isArray') { this.ex(A[0], sc); return bool(); } if (k === 'from') { const t = A[0].type === 'ObjectExpression' && A[0].properties[0].key.name === 'length' ? (this.ex(A[0].properties[0].value, sc), e.gen = 1, nul()) : this.ex(A[0], sc); if (A[1]) { const f = this.ex(A[1], sc); if (e.gen) this.cb(f, [nul(), num()]); else this.cb(f, [this.iter(t), num()]); return arr(find(f).fn.ret); } return arr(this.iter(t)); } }
        if (o.name === 'Number') { this.ex(A[0], sc); return bool(); } if (o.name === 'JSON' || o.name === 'Date') { A.forEach(a => this.ex(a, sc)); return o.name === 'Date' ? num() : k === 'stringify' ? str() : mk(); }
      }
      if (k === 'on' && A.length && (A[0].type === 'Literal' || A[0].type === 'ConditionalExpression')) { /* حدث: سجل واحد لكل الأحداث، والحمولة غير الحرفية في حقل باسم الحدث */
        const f = this.ex(c, sc), Ev = this.ev ||= mk({ name: 'Ev', cls: 'Ev', fields: new Map() }); this.cls.set('Ev', Ev); this.ex(A[0], sc); unify(f, mk({ fn: { ps: [str(), Ev], ret: mk(), rest: 0, val: 0 } })); e.ev = 1;
        if (A[1]) { if (A[1].type === 'ObjectExpression') unify(Ev, this.ex(A[1], sc)); else { const t = this.ex(A[1], sc); unify(field(Ev, evName(A[0])).node, t); } } return mk(); }
      const t = this.ex(o, sc); c.ot = t; const n = find(t); if (n.cls) { const f = n.fields.get(k); if (f && f.kind !== 'f') { return this.inv(e, f.node, A, sc); } if (n.ext) { this.err(e, `${n.ext}.${k}؟`); return mk(); } }
      if (n.fields && n.fields.has(k)) return this.inv(e, n.fields.get(k).node, A, sc);
      if (k === 'toFixed') { this.ex(A[0], sc); return str(); } if (k === 'toString') { A.forEach(a => this.ex(a, sc)); return str(); } if (k === 'localeCompare') { this.ex(A[0], sc); return num(); }
      if (k === 'call' || k === 'apply') { this.err(e, k); return mk(); }
      if (AM[k] || AMB[k] || SM[k] || /^(set|add|has|delete|get|clear|entries|keys|values)$/.test(k)) { e.bi = k; const T = A.map(a => { if (a.type === 'SpreadElement') { const q = this.ex(a.argument, sc); a.t = q; return q; } return this.ex(a, sc); }); return this.builtin(e, k, t, A, T); }
      return this.inv(e, this.member(t, k, e), A, sc);
    }
    if (c.type === 'Identifier') {
      const v = sc.get(c.name); if (!v) {
        if (c.name === 'copyRec') { const T = A.map(a => this.ex(a, sc)); unify(T[0], T[1]); (this.copies ||= []).push(T[0]); return mk(); } if (c.name === 'String') { this.ex(A[0], sc); return str(); } if (c.name === 'Number' || c.name === 'parseInt' || c.name === 'parseFloat') { A.forEach(a => this.ex(a, sc)); return num(); } if (c.name === 'Boolean') { this.ex(A[0], sc, 'cond'); return bool(); } if (c.name === 'isFinite' || c.name === 'isNaN') { this.ex(A[0], sc); return bool(); } this.err(e, 'دالة مجهولة ' + c.name); A.forEach(a => this.ex(a, sc)); return mk();
      }
      if (v.math) { c.v = v; e.mathk = v.math; A.forEach(a => { a.t = this.ex(a.type === 'SpreadElement' ? a.argument : a, sc); }); return num(); }
      if (v.fnDef && this.opt.poly && this.opt.poly.has(c.name)) { const f = clone(v.fnDef); f.poly = v; this.fnNode(f, v.sc || this.g, null, null); f.nm = c.name; (v.inst ||= []).push(f); const w = this.file; this.file = v.file; e.inst = f; const r = this.inv(e, f.t, A, sc); this.file = v.file; this.fnBody(f); this.file = w; c.v = v; return r; }
    }
    const t = this.ex(c, sc); return this.inv(e, t, A, sc);
  }
  inv(e, t, A, sc) {
    const T = A.map(a => { if (a.type === 'SpreadElement') { const q = this.ex(a.argument, sc); a.t = q; return null; } return this.ex(a, sc); }); let n = find(t); if (!n.fn) { n.fn = { ps: [], ret: mk(), rest: 0, val: 0 }; Ty.touch(); } const F = n.fn; e.fnT = t;
    at(this.w(e)); if (T.includes(null)) { const i0 = T.indexOf(null); A.forEach((a, i) => { if (a.type === 'SpreadElement') { const m = find(a.t); if (m.tup) { m.tup.forEach((q, j) => { if (!F.ps[i + j]) F.ps[i + j] = mk(); unify(F.ps[i + j], q); }); } else for (let j = i; j < F.ps.length; j++) unify(F.ps[j], collapse(a.t)); } else unify(F.ps[i] || (F.ps[i] = mk()), T[i]); }); return find(t).fn.ret; }
    T.forEach((a, i) => { if (F.rest && i >= F.ps.length - 1) { unify(collapse(F.ps[F.ps.length - 1]), a); return; } if (!F.ps[i]) F.ps[i] = mk(); unify(F.ps[i], a); }); return find(t).fn.ret;
  }
  builtin(e, k, t, A, T) {
    const n0 = find(t), ar = () => collapse(t), same = () => arr(ar(), find(t).kind); if (k === 'set') { if (n0.kind === 'map') { unify(n0.key, T[0]); unify(n0.val, T[1]); return mk(); } if (n0.kind && n0.kind !== 'arr') { return t; } const r = mk(); this.later(f => { const n = find(t); if (n.kind === 'map') { unify(n.key, T[0]); unify(n.val, T[1]); return true; } if (n.el || f > 0) { collapse(n); return true; } return false; }); return r; }
    if (k === 'get') { const r = mk({ nul: 1 }); this.later(f => { const n = find(t); if (n.kind === 'map' || f) { n.kind = 'map'; n.dict = 1; n.key ||= mk(); n.val ||= mk(); unify(n.key, T[0]); unify(n.val, r); return true; } return false; }); return r; }
    if (k === 'add' || k === 'has' || k === 'delete' || k === 'clear') { this.later(f => { const n = find(t); if (n.kind === 'map') { if (T[0]) unify(n.key, T[0]); return true; } if (n.kind === 'set' || f) { n.kind = 'set'; if (T[0]) unify(collapse(n), T[0]); return true; } return false; }); return k === 'add' ? t : bool(); }
    if (SM[k]) { unify(t, str()); return k === 'split' ? arr(str()) : k === 'charCodeAt' ? num() : /With/.test(k) ? bool() : str(); }
    if (AMB[k]) { const r = k === 'indexOf' ? num() : k === 'includes' ? bool() : mk(); this.later(f => { const n = find(t); if (n.str && !n.el && !n.tup) { if (k === 'indexOf' || k === 'includes') unify(T[0], str()); if (k === 'slice' || k === 'at' || k === 'concat') unify(r, str()); return true; } if (!(n.el || n.tup || f > 0)) return false; const el = collapse(t); if (k === 'slice') unify(r, arr(el, find(t).kind)); else if (k === 'at') { unify(r, el); } else if (k === 'indexOf' || k === 'includes') unify(el, T[0]); else if (k === 'concat') { T.forEach(q => { const m = find(q); if (m.el || m.tup) unify(collapse(m), el); else unify(el, m); }); unify(r, arr(el)); } return true; }); return r; }
    const el = ar(), N = num(); switch (k) {
      case 'map': return arr(this.cb(T[0], [el, N, t])); case 'filter': if (A[0].type !== 'Identifier' || A[0].name !== 'Boolean') this.cb(T[0], [el, N, t]); return arr(el); case 'forEach': this.cb(T[0], [el, N, t]); return mk(); case 'find': case 'findLast': this.cb(T[0], [el, N, t]); return el; case 'findIndex': this.cb(T[0], [el, N, t]); return num(); case 'some': case 'every': if (A[0].type !== 'Identifier' || A[0].name !== 'Boolean') this.cb(T[0], [el, N, t]); return bool();
      case 'reduce': { const acc = A[1] ? T[1] : el; const r = this.cb(T[0], [acc, el, N, t]); unify(r, acc); return r; } case 'sort': if (T[0]) this.cb(T[0], [el, el]); return t; case 'push': case 'unshift': A.forEach((a, i) => unify(el, a.type === 'SpreadElement' ? collapse(T[i]) : T[i])); return num(); case 'pop': case 'shift': return el; case 'splice': A.forEach((a, i) => i > 1 && unify(el, T[i])); return arr(el); case 'join': return str(); case 'fill': unify(el, T[0]); return t; case 'reverse': return t; case 'subarray': return t;
      case 'flat': { const r = arr(); this.later(f => { const m = find(el); if (m.el || m.tup || f > 0) { unify(find(r).el, collapse(el)); return true; } return false; }); return r; } case 'flatMap': { const q = this.cb(T[0], [el, N, t]), r = arr(); this.later(f => { const m = find(q); if (m.el || m.tup || f > 0) { unify(find(r).el, collapse(q)); return true; } return false; }); return r; }
      case 'entries': { const p = mk({ tup: [num(), el] }); return arr(p); }
    } this.err(e, 'مدمجة ' + k); return mk();
  }
}
const evName = a => 'e_' + String(a.type === 'ConditionalExpression' ? a.consequent.value : a.value).replace(/\W/g, '_');
const cap = s => s[0].toUpperCase() + s.slice(1);
const usesThis = f => { let r = false; const go = n => { if (!n || typeof n !== 'object' || r) return; if (Array.isArray(n)) return n.forEach(go); if (n.type === 'ThisExpression') { r = true; return; } if (n.type === 'FunctionExpression') return; for (const k in n) if (k !== 'loc' && typeof n[k] === 'object') go(n[k]); }; go(f.body); return r; };
const clone = n => { if (!n || typeof n !== 'object') return n; if (Array.isArray(n)) return n.map(clone); const o = Object.create(Object.getPrototypeOf(n)); for (const k of Object.keys(n)) if (!['v', 'sc', 't', 'up', 'self', 'ps', 'ret', 'done', 'caps'].includes(k)) o[k] = k === 'loc' ? n[k] : clone(n[k]); return o; };
module.exports = { evName, Infer, Scope, cap, TA };
