/* إخراج C++ من الشجرة بعد معرفة الأنواع */
const fs = require('fs'), path = require('path'), { find, isObj } = require('./types.cjs'), { cap, evName } = require('./infer.cjs');
const RES = new Set('break continue for while do if else return and or not xor new delete int long short char float double bool auto register signed unsigned void struct union class enum typename template using namespace operator this static extern const default switch case goto try catch throw near_ far_ asm inline friend private public protected virtual volatile true false sizeof typedef typeid export import module requires concept Num Str Bool Arr Dict NDict DictK MapK SetK Ref Tup TupO Obj ArrO Und und mk tr isU cat gen toS toN max_ min_ main std linux unix I errno signbit assert stdin stdout stderr NULL EOF'.split(' '));
const KT = { f64: 'Num', f32: 'float', i16: 'int16_t', i32: 'int32_t', u8: 'uint8_t' };
class Emit {
  constructor(I, files, cfg) { this.I = I; this.files = files; this.cfg = cfg; this.names = new Map(); this.structs = []; this.tmp = 0; this.strs = new Map(); this.warns = []; this.inl = cfg.inline || new Set(); this.used = new Set(); }
  warn(e, m) { this.warns.push(`${this.file}:${e && e.loc ? e.loc.start.line + ':' + e.loc.start.column : '?'} ${m}`); }
  id(n) { return RES.has(n) || this.used.has(n) ? n + '_' : n.replace(/\$/g, 'S_'); }
  /* ---------- الأنواع ---------- */
  sname(n, hint) { n = find(n); let s = this.names.get(n); if (s) return s; s = n.cls || Object.hasOwn(this.cfg.names, hint || '') && this.cfg.names[hint] || n.name || hint || 'Rec'; s = cap(s.replace(/[^A-Za-z0-9_]/g, '_')); if (s.length < 2 || RES.has(s)) s = 'T' + s; if (!n.cls && this.I.g.v.has(s)) s += 'T'; if (!n.cls) s = s + (s.endsWith('_') ? '' : ''); let k = s, i = 2; while (this.used.has(k)) k = s + i++; this.used.add(k); this.names.set(n, k); this.structs.push(n); return k; }
  ty(n, h) {
    n = find(n); if (n.cty) return n.cty; if (n.cls || n.fields) return n.ext ? this.cfg.cpp[n.ext] || `Ref<${n.ext}>` : `Ref<${this.sname(n, h)}>`; if (n.kind === 'map') return `MapK<${this.ty(n.key, h + 'K')}, ${this.ty(n.val, h + 'V')}>`; if (n.kind === 'set') return `SetK<${this.ty(n.el, h)}>`;
    if (n.dict || n.val) { const k = n.key ? find(n.key) : null; return `${k && k.num && !k.str ? 'NDict' : 'Dict'}<${this.ty(n.val, h)}>`; }
    if (n.el) return `Arr<${KT[n.kind] && !this.obj(n.el) ? KT[n.kind] : this.ty(n.el, h)}>`; if (n.tup) { if (n.busy) return 'Num'; n.busy = 1; const T = Array.from(n.tup, t => t ? this.ty(t, h) : 'Num'); n.busy = 0; return T.every(t => t === T[0]) ? `Arr<${T[0] || 'Num'}>` : `Tup<${T.join(', ')}>`; }
    if (n.fn) return `Fun<${n.fn.val ? this.ty(n.fn.ret, h) : 'void'}(${n.fn.ps.map(p => this.ty(p, h)).join(', ')})>`; if (n.str) return 'Str'; if (n.num) return 'Num'; if (n.bool) return 'Bool'; return 'Num';
  }
  obj(n) { return isObj(find(n)); }
  isTup(n) { return this.ty(n).startsWith('Tup<'); }
  /* تسمية السجلات من مواضعها: المتغير أو الحقل الذي وُجدت فيه أول مرة */
  nameAll() {
    const seen = new Set(), Q = []; const go = (n, h) => { n = find(n); if (seen.has(n)) return; seen.add(n); if ((n.cls || n.fields) && !n.ext) this.sname(n, h); Q.push([n, h]); };
    for (const n of this.I.cls.values()) go(n, n.cls); for (const v of this.I.globals) go(v.node, v.name); for (let i = 0; i < Q.length; i++) { const [n, h] = Q[i]; if (n.el) go(n.el, h.replace(/s$/, '')); if (n.val) go(n.val, h); if (n.key) go(n.key, h); if (n.tup) n.tup.forEach((t, k) => t && go(t, h)); if (n.fn) { n.fn.ps.forEach(p => go(p, h)); go(n.fn.ret, h.replace(/^get/, '')); } if (n.fields) for (const [k, f] of n.fields) go(f.node, this.cfg.names[(n.cls || this.names.get(n)) + '.' + k] || (k === 'constructor' ? 'ctor' : k)); if (i === Q.length - 1) for (const f of this.I.fns) { for (const v of f.sc.v.values()) go(v.node, v.name); if (f.t) go(f.t, f.nm || 'fn'); } }
  }
  /* ---------- أدوات ---------- */
  T() { return '_' + (++this.tmp); }
  S(s) { if (s === '') return 'sE'; let k = this.strs.get(s); if (!k) { k = /^[A-Za-z0-9_]+$/.test(s) ? 's_' + s : 's' + this.strs.size + '_'; this.strs.set(s, k); } return k; }
  numlit(v) { if (v === Infinity) return 'INFINITY'; let s = String(v); if (/^-?\d+$/.test(s)) s += '.'; return s.replace(/^(-?)0\./, '$1.').replace(/^(-?)\.$/, '$10.'); }
  isNull(e) { return e.type === 'Literal' && e.value === null || e.type === 'Identifier' && e.name === 'undefined' || e.type === 'UnaryExpression' && e.operator === 'void'; }
  isBoolE(e) { return e.type === 'BinaryExpression' && /^([<>]=?|[=!]==?|in)$/.test(e.operator) || e.type === 'UnaryExpression' && e.operator === '!' || e.type === 'Literal' && typeof e.value === 'boolean' || e.type === 'LogicalExpression' && e.operator !== '??' && this.isBoolE(e.left) && this.isBoolE(e.right); }
  /* النوع الحقيقي لما يُخرجه التعبير */
  et(e) { return this.isNull(e) ? 'null' : e.t ? this.ty(e.t) : 'void'; }
  /* تعبير محوّل إلى نوع العقدة t */
  to(e, t) { return this.toT(e, this.ty(t)); }
  toT(e, T) {
    if (this.isNull(e)) return `und<${T}>()`; if (T === 'Bool' && this.isBoolE(e)) return `Bool(${this.strip(this.cond(e))})`; if (e.type === 'ConditionalExpression' && !e.dead) { return `(${this.cond(e.test)} ? ${this.toT(e.consequent, T)} : ${this.toT(e.alternate, T)})`; } if (e.type === 'LogicalExpression') return this.logic(e, T); if (e.type === 'SequenceExpression') return `(${e.expressions.map((q, i) => i < e.expressions.length - 1 ? this.voidE(q) : this.toT(q, T)).join(', ')})`;
    if (e.type === 'ArrayExpression' && /^(Arr|Tup)</.test(T)) return this.arr(e, T); const x = this.ex(e), E = this.et(e); return this.conv(x, E, T, e);
  }
  conv(x, E, T, e) {
    if (E === T || E === 'null') return x; if (T === 'Num') return E === 'Bool' ? `(Num)(${x})` : E === 'Str' ? (this.warn(e, 'نص إلى عدد'), `toN(${x})`) : /^(Ref|Arr|Dict|NDict|Tup|MapK|SetK|Fun)/.test(E) ? (this.warn(e, `${E} إلى عدد`), `(tr(${x}) ? 1. : 0.)`) : x; if (T === 'Str') return E === 'Num' || E === 'Bool' ? `toS(${x})` : x; if (T === 'Bool') return E === 'Num' ? `Bool(${x})` : `Bool(tr(${x}))`;
    if ((E === 'Num' || E === 'Bool') && /^(Ref|Arr|Dict|NDict|Tup|MapK|SetK|Fun)/.test(T)) return /^\(*(undefined|nullptr)\)*$/.test(x) ? `und<${T}>()` : `((void)(${x}), und<${T}>())`; return x;
  }
  logic(e, T) {
    const o = e.operator, a = e.left, b = e.right, A = this.et(a); if (T === 'Bool' && o !== '??') return o === '&&' ? `Bool(${this.cond(a)} && ${this.cond(b)})` : A === 'Bool' && !this.isBoolE(a) ? this.orv(e, T) : `Bool(${this.cond(a)} || ${this.cond(b)})`;
    if (o === '&&') { if (T === 'Num' && A === 'Num' && !this.isBoolE(a)) { const t = this.T(); return `({ Num ${t} = ${this.ex(a)}; tr(${t}) ? ${this.toT(b, T)} : ${t}; })`; } return `(${this.cond(a)} ? ${this.toT(b, T)} : ${T === 'Num' ? '0.' : T === 'Str' ? 'sE' : `und<${T}>()`})`; }
    if (o === '||' && this.isBoolE(a)) return `(${this.cond(a)} ? ${T === 'Num' ? '1.' : this.warn(e, 'منطقي || ' + T) || `und<${T}>()`} : ${this.toT(b, T)})`; return this.orv(e, T);
  }
  orv(e, T) { const t = this.T(), a = e.left, b = e.right; return `({ ${T} ${t} = ${this.toT(a, T)}; ${e.operator === '??' ? `isU(${t}) ? ${this.toT(b, T)} : ${t}` : `tr(${t}) ? ${t} : ${this.toT(b, T)}`}; })`; }
  cond(e) {
    if (e.type === 'LogicalExpression' && e.operator !== '??') return `(${this.cond(e.left)} ${e.operator} ${this.cond(e.right)})`; if (e.type === 'UnaryExpression' && e.operator === '!') return `!${this.cond(e.argument)}`; if (this.isBoolE(e)) return this.ex(e); if (e.type === 'ConditionalExpression') return `(${this.cond(e.test)} ? ${this.cond(e.consequent)} : ${this.cond(e.alternate)})`; if (e.type === 'SequenceExpression') return `(${e.expressions.map((q, i) => i < e.expressions.length - 1 ? this.voidE(q) : this.cond(q)).join(', ')})`; if (this.isNull(e)) return 'false'; if (e.type === 'ChainExpression') return `tr(${this.chain(e)})`; return `tr(${this.ex(e)})`;
  }
  voidE(e) { if (e.type === 'LogicalExpression' && e.operator !== '??') return `(${e.operator === '&&' ? '' : '!'}${this.cond(e.left)} ? (void)(${this.voidE(e.right)}) : (void)0)`; if (e.type === 'ConditionalExpression') return `(${this.cond(e.test)} ? (void)(${this.voidE(e.consequent)}) : (void)(${this.voidE(e.alternate)}))`; return `(void)(${this.ex(e)})`; }
  /* ---------- التعابير ---------- */
  num(e) { return this.toT(e, 'Num'); }
  ex(e) {
    switch (e.type) {
      case 'Literal': return e.value === null ? 'nullptr' : typeof e.value === 'number' ? this.numlit(e.value) : typeof e.value === 'boolean' ? String(e.value) : this.S(e.value);
      case 'TemplateLiteral': { const p = []; e.quasis.forEach((q, i) => { if (q.value.cooked) p.push(this.S(q.value.cooked)); if (e.expressions[i]) p.push(this.ex(e.expressions[i])); }); return `cat(${p.join(', ')})`; }
      case 'Identifier': return this.ident(e);
      case 'ThisExpression': return this.self || 'this';
      case 'UnaryExpression': { const o = e.operator, a = e.argument; if (o === '!') return `!${this.cond(a)}`; if (o === '-') { if (a.type === 'Literal') return '-' + this.ex(a); return `-${this.par(a, this.num(a))}`; } if (o === '+') return this.et(a) === 'Str' ? `toN(${this.ex(a)})` : this.num(a); if (o === '~') return `(Num)(~i32(${this.num(a)}))`; if (o === 'delete') { const q = a.type === 'MemberExpression' ? a : null, D = this.ex(q.object); return `${D}.del(${q.computed ? this.key(q) : this.S(q.property.name)})`; } if (o === 'typeof') { const E = this.et(a); this.warn(e, 'typeof ' + E); return this.S(E === 'Num' ? 'number' : E === 'Str' ? 'string' : E === 'Bool' ? 'boolean' : 'object'); } this.warn(e, o); return '0'; }
      case 'UpdateExpression': { const a = e.argument; if (this.isSet(a)) return this.asg(a, '=', `${this.ex(a)} ${e.operator[0]} 1.`); const l = this.lv(a); return e.prefix ? `${e.operator}${l}` : `${l}${e.operator}`; }
      case 'BinaryExpression': return this.bin(e);
      case 'LogicalExpression': return this.logic(e, this.ty(e.t));
      case 'ConditionalExpression': { const T = this.ty(e.t); return this.toT(e, T); }
      case 'SequenceExpression': return `(${e.expressions.map((q, i) => i < e.expressions.length - 1 ? this.voidE(q) : this.ex(q)).join(', ')})`;
      case 'ChainExpression': return this.chain(e);
      case 'AssignmentExpression': return this.assign(e);
      case 'ArrowFunctionExpression': case 'FunctionExpression': return this.lambda(e);
      case 'ArrayExpression': return this.arr(e, this.ty(e.t));
      case 'ObjectExpression': return this.object(e);
      case 'NewExpression': return this.nw(e);
      case 'MemberExpression': return this.mem(e);
      case 'CallExpression': return this.call(e);
    } this.warn(e, 'تعبير ' + e.type); return '0';
  }
  par(e, x) { return /^(BinaryExpression|AssignmentExpression|ConditionalExpression|UnaryExpression)$/.test(e.type) && x[0] !== '(' || /^-/.test(x) || e.type === 'BinaryExpression' ? `(${x})` : x; }
  ident(e) { if (e.name === 'undefined') return 'nullptr'; if (e.name === 'NaN') return 'NaN_'; if (e.name === 'Infinity') return 'INFINITY'; const v = e.v; if (!v) return e.name; if (v.global && this.selfN && find(this.selfN).fields && find(this.selfN).fields.has(e.name)) return '::' + (this.cfg.ns || 'g') + '::' + this.id(e.name); return this.vn(v); }
  vn(v) { return this.id(v.name); }
  bin(e) {
    const o = e.operator, a = e.left, b = e.right, A = this.et(a), B = this.et(b);
    if (/^[=!]==?$/.test(o)) { const q = o[0] === '='; if (this.isNull(a) || this.isNull(b)) { const z = this.isNull(b) ? a : b; return `${q ? '' : '!'}isU(${this.toT(z, this.et(z))})`; } if (A === 'Bool' !== (B === 'Bool') && (A === 'Num' || B === 'Num')) return `(${this.num(a)} ${q ? '==' : '!='} ${this.num(b)})`; if (A === 'Bool') return `(${this.ex(a)} ${q ? '==' : '!='} ${this.ex(b)})`; if (A !== B) { if (A === 'Str' || B === 'Str') return `(${this.toT(a, 'Str')} ${q ? '==' : '!='} ${this.toT(b, 'Str')})`; this.warn(e, `مقارنة ${A} مع ${B}`); return q ? 'false' : 'true'; } return `(${this.ex(a)} ${q ? '==' : '!='} ${this.ex(b)})`; }
    if (/^[<>]=?$/.test(o)) { if (A === 'Str' && B === 'Str') return `(${this.ex(a)}.s() ${o} ${this.ex(b)}.s())`; return `(${this.num(a)} ${o} ${this.num(b)})`; }
    if (o === 'in') return `${this.ex(b)}.has(${this.keyT(a, find(b.t))})`; if (o === '+' && (A === 'Str' || B === 'Str')) { const f = []; const go = q => { if (q.type === 'BinaryExpression' && q.operator === '+' && this.et(q) === 'Str') { go(q.left); go(q.right); } else f.push(this.isNull(q) ? this.S(String(q.value)) : this.ex(q)); }; go(a); go(b); return `cat(${f.join(', ')})`; }
    const x = this.num(a), y = this.num(b); if (o === '%') return `fmod(${x}, ${y})`; if (o === '**') return b.type === 'Literal' && b.value === 2 && /^[\w.>-]+$/.test(x) ? `(${x} * ${x})` : b.type === 'Literal' && b.value === 2 ? `({ Num _q = ${x}; _q * _q; })` : `pow_(${x}, ${y})`; if (/^(\||&|\^|<<|>>|>>>)$/.test(o)) { if (o === '|' && b.type === 'Literal' && b.value === 0) return `(Num)i32(${x})`; if (o === '>>>') return `(Num)(u32(${x}) >> (u32(${y}) & 31))`; if (o === '<<') return `(Num)(int32_t)(u32(${x}) << (u32(${y}) & 31))`; if (o === '>>') return `(Num)(i32(${x}) >> (u32(${y}) & 31))`; return `(Num)(i32(${x}) ${o} i32(${y}))`; }
    const P = { '+': 1, '-': 1, '*': 2, '/': 2 }, w = (q, s, r) => q.type === 'BinaryExpression' && (P[q.operator] < P[o] || r && P[q.operator] <= P[o]) || r && s[0] === '-' || /^(AssignmentExpression)$/.test(q.type) || q.type === 'BinaryExpression' && !P[q.operator] ? `(${s})` : s; return `${w(a, x)} ${o} ${w(b, y, 1)}`;
  }
  /* مفتاح قاموس */
  keyT(k, n) { const q = n.key ? find(n.key) : null; return this.toT(k, q && q.num && !q.str ? 'Num' : 'Str'); }
  key(e) { return this.keyT(e.property, find(e.object.t)); }
  fld(k) { return this.id(k); }
  /* هل للحقل دالة ضبط؟ */
  isSet(e) { if (e.type !== 'MemberExpression' || e.computed) return false; const n = find(e.object.t); if (!n.cls || !n.fields) return false; const f = n.fields.get(e.property.name); return f && f.kind === 'g' && n.fields.has('set ' + e.property.name); }
  lv(e) {
    if (e.type === 'Identifier') return this.ident(e); if (e.type !== 'MemberExpression') { this.warn(e, 'هدف ' + e.type); return '_'; }
    const o = e.object, n = find(o.t), O = this.ex(o); if (e.computed) { if (e.dyn) return this.dynAt(e, O, n); if (n.dict || n.val) return `${O}.w(${this.key(e)})`; if (this.isTup(n)) return `${O}->_${e.property.value}`; if (e.property.type === 'Literal') return `${O}.w(${e.property.value})`; return `${O}.w(${this.num(e.property)})`; }
    if (n.dict) return `${O}.w(${this.S(e.property.name)})`; return `${this.pt(O)}->${this.fld(e.property.name)}`;
  }
  pt(O) { return O; }
  dynAt(e, O, n) { const s = this.names.get(n), T = this.ty(e.t); (this.dyns ||= new Map()).set(s + '|' + T, [n, T]); return `dynf_${T.replace(/\W/g, '')}(${O}, ${this.toT(e.property, 'Str')})`; }
  mem(e, O) {
    const o = e.object; if (o.type === 'Identifier' && !o.v && o.name === 'Math') return { PI: 'M_PI', SQRT2: 'M_SQRT2', LN2: 'M_LN2', E: 'M_E' }[e.property.name]; if (o.type === 'Identifier' && !o.v && o.name === 'Number') return e.property.name === 'MAX_SAFE_INTEGER' ? '9007199254740991.' : '0';
    if (!e.computed && o.type === 'Identifier' && o.v && o.v.global && this.inl.has(o.name)) { const p = o.v.init.properties.find(q => (q.key.name ?? q.key.value) === e.property.name); if (p) return this.ex(p.value); }
    const n = find(o.t); O ??= this.ex(o); if (e.computed) { if (e.dyn) return this.dynAt(e, O, n); if (n.str && !isObj(n)) return `${O}.chr(${this.num(e.property)})`; if (n.dict || n.val) return `${O}[${this.key(e)}]`; if (this.isTup(n)) { if (e.property.type !== 'Literal') this.warn(e, 'فهرس صف متغير'); return `${O}->_${e.property.value}`; } if (e.property.type === 'Literal') return `${O}[${e.property.value}]`; return `${O}[${this.num(e.property)}]`; }
    const k = e.property.name; if (k === 'length' && !(n.fields && n.fields.has('length'))) { if (this.isTup(n)) return this.numlit(n.tup.length); return `${O}.len()`; } if (k === 'size' && (n.kind === 'map' || n.kind === 'set')) return `${O}.size()`; if (n.dict) return `${O}[${this.S(k)}]`;
    const f = n.fields && n.fields.get(k); if (!f) { this.warn(e, `حقل ${k} في ${this.ty(n)}`); return '0'; } if (f.kind === 'g') return n.ext ? `${O}->${this.fld(k)}()` : `${O}->get_${k}()`; if (f.kind === 'm') return this.bound(e, O, k, f); return `${O}->${this.fld(k)}`;
  }
  bound(e, O, k, f) { const F = find(f.node).fn, p = F.ps.map((q, i) => `${this.ty(q)} a${i}`); return `[=](${p.join(', ')}) { return ${O}->${this.fld(k)}(${F.ps.map((_, i) => 'a' + i).join(', ')}); }`; }
  /* سلسلة ?. : يتوقف التقييم عند أول غائب */
  chain(e) {
    const T = this.ty(e.t), go = q => { if (q.type === 'MemberExpression') { if (q.optional) { const O = this.ex2c(q.object, go), t = this.T(); this.chs.push([t, O]); return this.mem(q, t); } return this.mem(q, this.ex2c(q.object, go)); } if (q.type === 'CallExpression') { if (q.optional) { const c = this.ex2c(q.callee, go), t = this.T(); this.chs.push([t, c]); return this.args(q, t); } return this.call(q, q.callee.type === 'MemberExpression' ? this.ex2c(q.callee.object, go) : null); } return this.ex(q); };
    const s = this.chs; this.chs = []; const x = go(e.expression), C = this.chs; this.chs = s; const vd = !e.t || e.ctx === 'stmt'; let r = vd ? `(void)(${x})` : x; for (let i = C.length - 1; i >= 0; i--) r = vd ? `({ auto ${C[i][0]} = ${C[i][1]}; if (tr(${C[i][0]})) ${r}; })` : `({ auto ${C[i][0]} = ${C[i][1]}; isU(${C[i][0]}) ? und<${T}>() : ${r}; })`; return r;
  }
  ex2c(q, go) { return q.type === 'MemberExpression' || q.type === 'CallExpression' ? go(q) : this.ex(q); }
  asg(l, op, x) { return `${this.ex(l.object)}->set_${l.property.name}(${x})`; }
  assign(e) {
    const l = e.left, o = e.operator; if (l.type === 'ArrayPattern' || l.type === 'ObjectPattern') return `({ ${this.destr(l, e.right)} })`; const T = this.et(l);
    if (l.type === 'MemberExpression' && !l.computed && l.property.name === 'length') return `${this.ex(l.object)}.setLen(${this.num(e.right)})`;
    if (o === '=') { let r = this.toT(e.right, this.isKT(l) ? 'Num' : T); if (this.isNull(e.right) || e.right.type === 'AssignmentExpression' && this.nullChain(e.right)) { if (e.right.type === 'AssignmentExpression') return `(${this.ex(e.right)}, ${this.lv(l)} = und<${T}>())`; r = `und<${T}>()`; } if (this.isSet(l)) return this.asg(l, '=', r); if (e.right.type === 'AssignmentExpression' && r[0] !== '(') r = `(${r})`; return e.ctx === 'stmt' ? `${this.lv(l)} = ${r}` : `(${this.lv(l)} = ${r})`; }
    if (/^(\|\||&&|\?\?)=$/.test(o)) { const t = this.T(); if (this.isSet(l)) this.warn(e, 'ضابط ' + o); return `({ auto& ${t} = ${this.lv(l)}; if (${o === '||=' ? `!tr(${t})` : o === '&&=' ? `tr(${t})` : `isU(${t})`}) ${t} = ${this.toT(e.right, T)}; ${t}; })`; }
    const b = o.slice(0, -1); if (this.isSet(l)) return this.asg(l, '=', this.bin({ type: 'BinaryExpression', operator: b, left: l, right: e.right, t: e.t, loc: e.loc })); if (T === 'Str') return `(${this.lv(l)} = cat(${this.lv(l)}, ${this.ex(e.right)}))`; if (/^[-+*/]$/.test(b) && T === 'Num') { const s = `${this.lv(l)} ${o} ${this.num(e.right)}`; return e.ctx === 'stmt' ? s : `(${s})`; } return `(${this.lv(l)} = ${this.bin({ type: 'BinaryExpression', operator: b, left: l, right: e.right, t: e.t, loc: e.loc })})`;
  }
  isKT(l) { if (l.type !== 'MemberExpression' || !l.computed) return false; const n = find(l.object.t); return n.el && KT[n.kind]; }
  nullChain(e) { return e.type === 'AssignmentExpression' ? e.operator === '=' && this.nullChain(e.right) : this.isNull(e); }
  /* تفكيك: { a, b } و [x, y] */
  destr(p, init, x0) {
    const out = [], go = (p, x, n, own) => {
      if (p.type === 'Identifier') { const T = this.ty(p.v.node); out.push(own === 'decl' ? `${T} ${this.vn(p.v)} = ${this.conv(x, this.ty(n), T, p)};` : `${this.vn(p.v)} = ${x};`); return; } if (p.type === 'MemberExpression') { out.push(`${this.lv(p)} = ${x};`); return; }
      if (p.type === 'AssignmentPattern') { const t = this.T(), T = this.ty(n); out.push(`${T} ${t} = ${x}; if (isU(${t})) ${t} = ${this.toT(p.right, T)};`); go(p.left, t, n, own); return; }
      let v = x; if (!/^[\w]+$/.test(x)) { v = this.T(); out.push(`auto ${v} = ${x};`); } n = find(n);
      if (p.type === 'ObjectPattern') for (const q of p.properties) { const k = q.key.name, f = n.dict ? null : n.fields.get(k); if (n.dict) go(q.value, `${v}[${this.S(k)}]`, n.val, own); else go(q.value, f.kind === 'g' ? `${v}->get_${k}()` : f.kind === 'm' ? this.bound(q, v, k, f) : `${v}->${this.fld(k)}`, f.kind === 'g' ? find(f.node).fn.ret : f.node, own); }
      else p.elements.forEach((q, i) => { if (!q) return; if (q.type === 'RestElement') return go(q.argument, `${v}.slice(${i})`, n, own); const tup = this.isTup(n); go(q, tup ? `${v}->_${i}` : `${v}[${i}]`, tup ? n.tup[i] : n.el || n.tup[i], own); });
    };
    const own = x0 && x0.assign || !x0 && init ? '' : 'decl';
    if (init && init.type === 'ArrayExpression' && p.type === 'ArrayPattern' && !init.elements.some(q => q.type === 'SpreadElement')) { const own = this.dk; const t = init.elements.map((q, i) => { const pt = p.elements[i]; if (!pt) { out.push(`(void)(${this.ex(q)});`); return ''; } const s = pt.type === 'AssignmentPattern' ? pt.left : pt; if (own === 'decl' && pt.type === 'Identifier') { out.push(`${this.ty(pt.v.node)} ${this.vn(pt.v)} = ${this.to(q, pt.v.node)};`); return ''; } const v = this.T(); out.push(`auto ${v} = ${this.to(q, pt.pt || pt.t || q.t)};`); return v; }); p.elements.forEach((q, i) => { if (q && t[i]) go(q, t[i], q.pt || q.t || init.elements[i].t, own); }); return out.join(' '); }
    go(p, x0 && x0.x || this.ex(init), x0 && x0.n || p.pt || init.t, this.dk); return out.join(' ');
  }
  arr(e, T) {
    if (T.startsWith('Tup<')) { const t = this.T(), n = find(e.t); if (!e.elements.length) return `mk<TupO${T.slice(3)}>()`; const P = this.tupTs(T); return `({ auto ${t} = mk<TupO${T.slice(3)}>(); ${e.elements.map((q, i) => `${t}->_${i} = ${this.toT(q, P[i])};`).join(' ')} ${t}; })`; }
    const E = T.slice(4, -1), L = KT_NUM.has(E) ? 'Num' : E; if (!e.elements.length) return `${T}({})`; if (e.elements.some(q => !q || q.type === 'SpreadElement')) { const S = e.elements; if (S.length === 1 && S[0].type === 'SpreadElement') return `${this.iterA(S[0])}.copy()`; const t = this.T(); return `({ ${T} ${t}({}); ${S.map(q => !q ? `${t}.push(und<${E}>());` : q.type === 'SpreadElement' ? `${t}.pushA(${this.iterA(q)});` : `${t}.push(${this.toT(q, L)});`).join(' ')} ${t}; })`; }
    return `${T}({${e.elements.map(q => this.toT(q, L)).join(', ')}})`;
  }
  tupTs(T) { const s = T.slice(4, -1), r = []; let d = 0, c = ''; for (const ch of s) { if (ch === '<' || ch === '(') d++; if (ch === '>' || ch === ')') d--; if (ch === ',' && !d) { r.push(c.trim()); c = ''; } else c += ch; } r.push(c.trim()); return r; }
  /* ما يُنشر أو يُكرَّر عليه: مصفوفة أو مجموعة أو نص */
  iterA(q) { const a = q.type === 'SpreadElement' ? q.argument : q; return this.iterX(this.ex(a), a.t); }
  iterX(x, t) { const n = find(t); if (n.kind === 'set') return `${x}.arr()`; if (n.str && !isObj(n)) return `strChars(${x})`; return x; }
  object(e) {
    const n = find(e.t), T = this.ty(n); if (n.dict || n.val) { const k = n.key ? find(n.key) : null, V = this.ty(n.val), nk = k && k.num && !k.str; let r = `${T}::make()`; for (const p of e.properties) { if (p.type === 'SpreadElement') r += `.merge(${this.ex(p.argument)})`; else r += `.put(${p.computed ? this.toT(p.key, nk ? 'Num' : 'Str') : nk ? this.numlit(+(p.key.name ?? p.key.value)) : this.S(String(p.key.name ?? p.key.value))}, ${this.toT(p.value, V)})`; } return r; }
    const s = this.sname(n), t = '_o' + (++this.tmp); let r = `({ auto ${t} = mk<${s}>(); `; e.properties.forEach((p, i) => { if (p.type === 'SpreadElement') { const c = p.argument, X = this.ex(c); if (this.isNull(c)) return; r += i ? `if (auto _m = ${X}) ${t}->merge(*_m); ` : `if (auto _m = ${X}) ${t}->copy(*_m); `; (this.merges ||= new Set()).add(n); return; } const k = p.key.name ?? String(p.key.value), f = n.fields.get(k); if (f.kind !== 'f') return; r += `${t}->${this.fld(k)} = ${this.to(p.value, f.node)}; `; }); return r + `${t}; })`;
  }
  nw(e) {
    const c = e.callee.name, a = e.arguments; if ({ Float64Array: 1, Float32Array: 1, Int16Array: 1, Int32Array: 1, Uint8Array: 1 }[c]) { const T = this.ty(e.t), E = T.slice(4, -1); if (a[0].type === 'ArrayExpression') return this.arr(a[0], T); const A = this.et(a[0]); if (/^Arr/.test(A)) { const t = this.T(); return `({ auto ${t} = ${this.ex(a[0])}; auto ${t}n = arrN<${E}>(${t}.len(), 0); ${t}n.set(${t}); ${t}n; })`; } return `arrN<${E}>(${this.num(a[0])}, 0)`; }
    if (c === 'Array') { const T = this.ty(e.t); return `arrN<${T.slice(4, -1)}>(${this.num(a[0])})`; } if (c === 'Set') return a[0] ? `${this.ty(e.t)}::of(${this.iterA(a[0])})` : `${this.ty(e.t)}::make()`; if (c === 'Map') return `${this.ty(e.t)}::make()`;
    const n = this.I.cls.get(c); if (n) { const k = find(n).fields.get('constructor'); return `${this.sname(n)}::make(${k ? this.argl(a, find(k.node).fn) : ''})`; } this.warn(e, 'new ' + c); return '0';
  }
  argl(A, F) {
    const o = [], P = F.ps; for (let i = 0; i < A.length; i++) { const a = A[i]; if (F.rest && i >= P.length - 1) { const T = this.ty(P[P.length - 1]); if (a.type === 'SpreadElement') { o.push(this.ex(a.argument)); return o.join(', '); } o.push(`${T}({${A.slice(i).map(q => this.toT(q, T.slice(4, -1))).join(', ')}})`); return o.join(', '); } if (!P[i]) { this.warn(a, 'معامل زائد'); continue; } if (a.type === 'SpreadElement') { const n = find(a.argument.t), t = this.T(), k = n.tup ? n.tup.length : P.length - i; this.pre = [t, this.ex(a.argument)]; for (let j = 0; j < Math.min(k, P.length - i); j++) o.push(this.conv(this.isTup(n) ? `${t}->_${j}` : `${t}[${j}]`, this.isTup(n) ? this.ty(n.tup[j]) : this.ty(n.el || n.tup[j]), this.ty(P[i + j]), a)); i += k - 1; for (let j = i + 1; j < P.length; j++) if (!A[j]) o.push(`und<${this.ty(P[j])}>()`); return o.join(', '); } o.push(this.to(a, P[i])); }
    for (let i = A.length; i < P.length; i++) o.push(F.rest && i === P.length - 1 ? `${this.ty(P[i])}({})` : `und<${this.ty(P[i])}>()`); return o.join(', ');
  }
  args(e, f) { const s = this.pre; this.pre = null; const a = this.argl(e.arguments, find(e.fnT).fn), p = this.pre; this.pre = s; const r = `${f}(${a})`; return p ? `({ auto ${p[0]} = ${p[1]}; ${r}; })` : r; }
  call(e, O) {
    const c = e.callee, A = e.arguments; if (e.mathk) return this.math(e, e.mathk, A); if (e.inst) { const f = e.inst; return this.args(e, `${this.id(f.nm)}_${this.instN(f)}`); }
    if (c.type === 'MemberExpression' && !c.computed) {
      const o = c.object, k = c.property.name; if (o.type === 'Identifier' && !o.v) {
        if (o.name === 'Math') return this.math(e, k, A); if (o.name === 'Object') return this.objf(e, k, A); if (o.name === 'Array') { if (k === 'isArray') return /^(Arr|Tup)/.test(this.et(A[0])) ? 'true' : 'false'; const R = this.ty(e.t).slice(4, -1); if (e.gen) { const n = this.num(A[0].properties[0].value); return A[1] ? `gen<${R}>(${n}, ${this.ex(A[1])})` : `arrN<${R}>(${n})`; } const x = this.iterA(A[0]); return A[1] ? `${x}.template map<${R}>(${this.ex(A[1])})` : `${x}.copy()`; }
        if (o.name === 'Number') { const x = this.ex(A[0]), t = this.T(); if (this.et(A[0]) !== 'Num') return 'false'; return k === 'isInteger' ? `({ Num ${t} = ${x}; ${t} == trunc(${t}) && !std::isinf(${t}); })` : `std::isfinite(${x})`; } if (o.name === 'Date') return 'now_()'; if (o.name === 'JSON') (this.jsons ||= new Set()).add(k === 'parse' ? e.t : A[0].t); if (o.name === 'JSON') return k === 'parse' ? `fromJ<${this.ty(e.t)}>(${this.ex(A[0])})` : `toJ(${this.ex(A[0])})`;
      }
      const n = find(o.t); O ??= this.ex(o); if (e.ev) { const Ev = find(this.I.ev), t = this.T(); const nm = this.toT(A[0], 'Str'); if (!A[1]) return `${O}->on(${nm}, nullptr)`; if (A[1].type === 'ObjectExpression') return `${O}->on(${nm}, ${this.object(A[1])})`; const f = Ev.fields.get(evName(A[0])); return `${O}->on(${nm}, ({ auto ${t} = mk<Ev>(); ${t}->${evName(A[0])} = ${this.to(A[1], f.node)}; ${t}; }))`; }
      if (e.bi) return this.builtin(e, k, O, n, A); if (k === 'toFixed') return `fixedStr(${O}, ${A[0] ? this.num(A[0]) : '0.'})`; if (k === 'toString') return A[0] ? `radixStr(${O}, ${this.num(A[0])})` : `toS(${O})`; if (k === 'localeCompare') return `(Num)${O}.s().compare(${this.ex(A[0])}.s())`;
      const f = n.fields && n.fields.get(k); if (f && f.kind !== 'f') return this.args(e, f.kind === 'g' ? `${O}->get_${k}()` : `${O}->${this.fld(k)}`); if (n.dict) return this.args(e, `${O}[${this.S(k)}]`); return this.args(e, `${O}->${this.fld(k)}`);
    }
    if (c.type === 'Identifier' && !c.v) { const x = A[0]; switch (c.name) { case 'copyRec': (this.merges ||= new Set()).add(find(x.t)); return `${this.ex(x)}->copy(*${this.ex(A[1])})`; case 'String': return `toS(${this.ex(x)})`; case 'Number': case 'parseFloat': return `toN(${this.ex(x)})`; case 'parseInt': return `parseInt_(${A.map(a => this.ex(a)).join(', ')})`; case 'Boolean': return `Bool(${this.cond(x)})`; case 'isFinite': return `std::isfinite(${this.num(x)})`; case 'isNaN': return `isU(${this.num(x)})`; } this.warn(e, 'دالة ' + c.name); return '0'; }
    return this.args(e, c.type === 'Identifier' ? this.ident(c) : this.ex(c));
  }
  math(e, k, A) {
    const M = { max: 'max_', min: 'min_', round: 'rint_', sign: 'sign_', hypot: 'hypot_', abs: 'fabs', floor: 'floor', ceil: 'ceil', trunc: 'trunc', sqrt: 'sqrt', imul: 'imul', sin: 'sin_', cos: 'cos_', tan: 'tan_', atan: 'atan_', atan2: 'atan2_', exp: 'exp_', log: 'log_', pow: 'pow_', asin: 'asin_', acos: 'acos_' }; if (k === 'random') return 'rand_()'; if (!M[k]) { this.warn(e, 'Math.' + k); return '0'; }
    if (A.some(a => a.type === 'SpreadElement')) { const s = A.find(a => a.type === 'SpreadElement'), x = this.iterA(s), r = A.filter(a => a !== s).map(a => this.num(a)), f = { max: 'maxA', min: 'minA', hypot: 'hypotA' }[k]; if (k === 'hypot' && r.length) this.warn(e, 'hypot مختلط'); return r.length ? `${M[k]}(${r.join(', ')}, ${f}(${x}))` : `${f}(${x})`; } return `${M[k]}(${A.map(a => this.num(a)).join(', ')})`;
  }
  objf(e, k, A) {
    const n = find(A[0].t); if (k === 'keys') return `${this.ex(A[0])}.keys()`; if (k === 'values') return `${this.ex(A[0])}.values()`; if (k === 'entries') return `${this.ex(A[0])}.template entries<${this.ty(e.t).slice(4, -1)}>()`;
    if (k === 'fromEntries') { const D = this.ty(e.t), t = this.T(), el = find(find(A[0].t).el), tp = this.isTup(el); return `({ auto ${t} = ${D}::make(); auto _l = ${this.ex(A[0])}; for (auto& _e : _l.v()) ${t}.w(${tp ? '_e->_0' : '_e[0]'}) = ${tp ? '_e->_1' : '_e[1]'}; ${t}; })`; }
    if (k === 'assign') { const t = this.T(); let r = `({ auto ${t} = ${this.ex(A[0])}; `; for (const a of A.slice(1)) { if (n.dict) r += `${t}.merge(${this.ex(a)}); `; else if (a.type === 'ObjectExpression') for (const p of a.properties) { if (p.type === 'SpreadElement') { r += `if (auto _m = ${this.ex(p.argument)}) ${t}->merge(*_m); `; (this.merges ||= new Set()).add(n); continue; } const f = n.fields.get(p.key.name); r += f.kind === 'g' ? `${t}->set_${p.key.name}(${this.to(p.value, find(f.node).fn.ret)}); ` : `${t}->${this.fld(p.key.name)} = ${this.to(p.value, f.node)}; `; } else { r += `if (auto _m = ${this.ex(a)}) ${t}->merge(*_m); `; (this.merges ||= new Set()).add(n); } } return r + `${t}; })`; } this.warn(e, 'Object.' + k); return '0';
  }
  /* دالة تُمرَّر لدوال المصفوفات */
  cbf(a, n) { if (a.type === 'Identifier' && !a.v && a.name === 'Boolean') return '[](auto& x) { return tr(x); }'; if (a.type === 'Identifier' && !a.v) { this.warn(a, 'دالة ' + a.name); } if (a.type === 'MemberExpression' && a.object.name === 'Math') return `[](Num x) { return ${this.math(a, a.property.name, [])}`.replace('()', '(x)') + '; }'; if (a.type === 'Identifier' && a.v && a.v.fnDef) return this.ident(a); return this.ex(a); }
  builtin(e, k, O, n, A) {
    const X = i => this.ex(A[i]); if (n.kind === 'map') { const K = this.ty(n.key), V = this.ty(n.val); switch (k) { case 'get': return `${O}.get(${this.toT(A[0], K)})`; case 'set': return `${O}.set(${this.toT(A[0], K)}, ${this.toT(A[1], V)})`; case 'has': return `${O}.has(${this.toT(A[0], K)})`; case 'delete': return `${O}.del(${this.toT(A[0], K)})`; case 'clear': return `${O}.clear()`; case 'values': return `${O}.values()`; case 'keys': return `${O}.keys()`; } }
    if (n.kind === 'set') { const T = this.ty(n.el); switch (k) { case 'add': return `${O}.add(${this.toT(A[0], T)})`; case 'has': return `${O}.has(${this.toT(A[0], T)})`; case 'delete': return `${O}.del(${this.toT(A[0], T)})`; case 'clear': return `${O}.clear()`; } }
    if (n.str && !isObj(n)) switch (k) { case 'charCodeAt': return `${O}.code(${this.num(A[0])})`; case 'slice': return `${O}.slice(${A.map(a => this.num(a)).join(', ')})`; case 'at': return `${O}.slice(${this.num(A[0])}${A[0].type === 'UnaryExpression' ? '' : ', 1'})`; case 'split': return `strSplit(${O}, ${X(0)})`; case 'startsWith': return `${O}.starts(${X(0)})`; case 'endsWith': return `${O}.ends(${X(0)})`; case 'trim': return `${O}.trim()`; case 'includes': return `${O}.includes(${X(0)})`; case 'indexOf': return `${O}.indexOf(${X(0)})`; case 'padStart': return `${O}.padStart(${this.num(A[0])}, ${X(1)})`; case 'toUpperCase': return `${O}.upper()`; case 'replace': return `${O}.replace(${X(0)}, ${X(1)})`; }
    const AT = this.ty(n), E = AT.slice(4, -1), L = KT_NUM.has(E) ? 'Num' : E, R = () => this.ty(e.t).slice(4, -1); if (AT.startsWith('Tup')) { this.warn(e, `صف .${k}`); }
    switch (k) {
      case 'map': return `${O}.template map<${R()}>(${this.cbf(A[0])})`; case 'filter': if (A[0].type === 'Identifier' && !A[0].v) return `${O}.filterT()`; return `${O}.filter(${this.cbf(A[0])})`; case 'forEach': return `${O}.each(${this.cbf(A[0])})`; case 'find': case 'findLast': case 'findIndex': return `${O}.${k}(${this.cbf(A[0])})`; case 'some': case 'every': if (A[0].type === 'Identifier' && !A[0].v) return `${O}.${k}T()`; return `${O}.${k}(${this.cbf(A[0])})`;
      case 'reduce': return A[1] ? `${O}.template reduce<${this.ty(e.t)}>(${this.cbf(A[0])}, ${this.to(A[1], e.t)})` : `${O}.reduce1(${this.cbf(A[0])})`; case 'sort': return A[0] ? `${O}.sort(${this.cbf(A[0])})` : (this.warn(e, 'فرز بلا مقارنة'), O); case 'push': if (A.length === 1 && A[0].type !== 'SpreadElement') return `${O}.push(${this.toT(A[0], L)})`; { const t = this.T(); return `({ auto ${t} = ${O}; ${A.map(a => a.type === 'SpreadElement' ? `${t}.pushA(${this.iterA(a)});` : `${t}.push(${this.toT(a, L)});`).join(' ')} ${t}.len(); })`; }
      case 'unshift': return `${O}.unshift(${this.toT(A[0], L)})`; case 'pop': case 'shift': case 'reverse': return `${O}.${k}()`; case 'splice': return `${O}.splice(${A.slice(0, 2).map(a => this.num(a)).join(', ')}${A.length > 2 ? `, {${A.slice(2).map(a => this.toT(a, L)).join(', ')}}` : ''})`; case 'join': return `${O}.join(${A[0] ? X(0) : ''})`; case 'fill': return `${O}.fill(${this.toT(A[0], L)}${A.slice(1).map(a => ', ' + this.num(a)).join('')})`; case 'subarray': case 'slice': return `${O}.slice(${A.map(a => this.num(a)).join(', ')})`; case 'indexOf': case 'includes': return `${O}.${k}(${this.toT(A[0], L)})`; case 'at': return `${O}.at(${this.num(A[0])})`;
      case 'concat': return O + A.map(a => { const T = this.et(a); return /^(Arr|Tup)/.test(T) && T !== L ? `.cat(${this.ex(a)})` : `.catE(${this.toT(a, L)})`; }).join(''); case 'flat': return `${O}.template flat<${R()}>()`; case 'flatMap': return `${O}.template map<${this.ty(find(find(e.t).el).id === undefined ? e.t : e.t)}>(${this.cbf(A[0])}).template flat<${R()}>()`; case 'entries': return `${O}.template entries<${R()}>()`; case 'set': return `${O}.set(${this.ex(A[0])}${A[1] ? ', ' + this.num(A[1]) : ''})`; case 'keys': return `gen<Num>(${O}.len(), [](Num, Num i) { return i; })`;
    } this.warn(e, 'مدمجة ' + k); return '0';
  }
  /* ---------- الدوال ---------- */
  instN(f) { const v = f.poly; return v.inst.indexOf(f); }
  sig(f, extra) { const P = find(f.t).fn.ps; return P.map((n, i) => { const p = f.params[i]; if (!p) return this.ty(n); const q = p.type === 'AssignmentPattern' ? p.left : p.type === 'RestElement' ? p.argument : p; return `${this.ty(n)} ${q.type === 'Identifier' ? this.vn(q.v) : '_p' + i}`; }).join(', '); }
  retT(f) { return find(f.t).fn.val ? this.ty(f.ret) : 'void'; }
  body(f, ind) {
    const sv = [this.fn, this.dk]; this.fn = f; let o = ''; f.params.forEach((p, i) => { let q = p; if (p.type === 'AssignmentPattern') { q = p.left; const nm = q.type === 'Identifier' ? this.vn(q.v) : '_p' + i, T = this.ty(f.ps[i]); o += ` if (isU(${nm})) ${nm} = ${this.toT(p.right, T)};`; } if (q.type === 'ObjectPattern' || q.type === 'ArrayPattern') { this.dk = 'decl'; o += ' ' + this.destr(q, null, { x: '_p' + i, n: f.ps[i] }); } });
    const R = this.retT(f); if (f.body.type === 'BlockStatement') { o += this.stmts(f.body.body, ind); if (R !== 'void' && !this.ends(f.body)) o += ` return und<${R}>();`; } else o += R === 'void' ? ` ${this.ex(f.body)};` : this.ty(f.body.t || f.ret) === 'Num' && this.voidCall(f.body) ? ` ${this.ex(f.body)}; return und<${R}>();` : ` return ${this.to(f.body, f.ret)};`; [this.fn, this.dk] = sv; return o + ' ';
  }
  voidCall(e) { return e.type === 'CallExpression' && e.fnT && find(e.fnT).fn && !find(e.fnT).fn.val; }
  ends(b) { const s = b.type === 'BlockStatement' ? b.body[b.body.length - 1] : b; return !!s && (s.type === 'ReturnStatement' || s.type === 'IfStatement' && s.alternate && this.ends(s.consequent) && this.ends(s.alternate)); }
  lambda(f, cp) { const wh = this.file + ':' + f.loc.start.line; if (this.cfg.byref.has(wh)) f.esc = 0; if (f.esc && !this.cfg.okcopy.has(wh)) for (const v of f.caps || []) if (v.set) this.warn(f, `نسخة من متغير يتغير: ${v.name}`); return `[${cp || (f.esc ? (this.selfN || this.self ? '=, this' : '=') : this.glob ? '' : '&')}](${this.sig(f)}) -> ${this.retT(f)}${f.esc ? ' ' : ' '}{${this.body(f, 0)}}`.replace(/\) -> /, f.esc ? ') mutable -> ' : ') -> '); }
  /* ---------- الجمل ---------- */
  stmts(L, ind) { let o = ''; for (const s of L) if (s.type === 'FunctionDeclaration') o += ' ' + this.localFn(s, s.id.v || s.v); for (const s of L) if (s.type !== 'FunctionDeclaration') o += this.com(s) + ' ' + this.stmt(s); return o; }
  localFn(f, v) { f.nm = f.id.name; return `${this.ty(f.t)} ${this.id(f.id.name)}; ${this.id(f.id.name)} = [&](${this.sig(f)}) -> ${this.retT(f)} {${this.body(f)}};`; }
  com(s) { const C = this.F.com; let o = ''; while (this.ci < C.length && C[this.ci].start < s.start) { const c = C[this.ci++]; if (c.end > this.cfrom) o += ` /*${c.value.replace(/\s+/g, ' ')}*/`; } return o; }
  block(s) { return s.type === 'BlockStatement' ? `{${this.stmts(s.body)} }` : `{ ${this.stmt(s)} }`; }
  stmt(s) {
    switch (s.type) {
      case 'VariableDeclaration': return s.declarations.map(d => this.decl(d, s.kind)).join(' ');
      case 'ExpressionStatement': return this.estmt(s.expression);
      case 'ReturnStatement': { const R = this.retT(this.fn); if (!s.argument) return R === 'void' ? 'return;' : `return und<${R}>();`; if (R === 'void') return `{ ${this.estmt(s.argument)} return; }`; if (this.voidCall(s.argument)) return `{ ${this.ex(s.argument)}; return und<${R}>(); }`; return `return ${this.toT(s.argument, R)};`; }
      case 'IfStatement': return `if (${this.strip(this.cond(s.test))}) ${this.block(s.consequent)}${s.alternate ? ` else ${s.alternate.type === 'IfStatement' ? this.stmt(s.alternate) : this.block(s.alternate)}` : ''}`;
      case 'BlockStatement': return this.block(s);
      case 'ForStatement': { let pre = '', init = ''; if (s.init) { if (s.init.type === 'VariableDeclaration') { const D = s.init.declarations, T = new Set(D.map(d => d.id.type === 'Identifier' ? this.ty(d.id.v.node) : '?')); if (T.size === 1 && !T.has('?')) init = `${[...T][0]} ${D.map(d => `${this.vn(d.id.v)} = ${d.init ? this.to(d.init, d.id.v.node) : `und<${[...T][0]}>()`}`).join(', ')}`; else pre = this.stmt(s.init); } else init = this.voidE(s.init); } const r = `for (${init}; ${s.test ? this.strip(this.cond(s.test)) : ''}; ${s.update ? this.upd(s.update) : ''}) ${this.block(s.body)}`; return pre ? `{ ${pre} ${r} }` : r; }
      case 'ForOfStatement': { const a = this.T(), i = this.T(), t = find(s.right.t); let d = s.left.type === 'VariableDeclaration' ? s.left.declarations[0].id : s.left; if (t.kind === 'map') this.warn(s, 'for على Map'); const x = this.iterX(this.ex(s.right), t), E = `${a}.v()[${i}]`, n = t.kind === 'set' ? t.el : t.str && !isObj(t) ? null : t.el || t.tup && t.tup[0]; if (/^Tup/.test(this.ty(t))) this.warn(s, 'for على صف ' + this.ty(t)); let b; if (d.type === 'Identifier') b = s.left.type === 'VariableDeclaration' ? `auto ${this.vn(d.v)} = ${E};` : `${this.vn(d.v)} = ${E};`; else { const k = this.dk; this.dk = 'decl'; b = this.destr(d, null, { x: E, n }); this.dk = k; } const B = s.body.type === 'BlockStatement' ? this.stmts(s.body.body) : ' ' + this.stmt(s.body); if (d.type === 'Identifier' && s.left.type === 'VariableDeclaration') b = `${this.ty(d.v.node)} ${this.vn(d.v)} = ${E};`; return `{ auto ${a} = ${x}; for (size_t ${i} = 0; ${i} < ${a}.n(); ${i}++) { ${b}${B} } }`; }
      case 'ForInStatement': { const a = this.T(), i = this.T(), d = s.left.declarations[0].id; return `{ auto ${a} = ${this.ex(s.right)}.keys(); for (size_t ${i} = 0; ${i} < ${a}.n(); ${i}++) { ${this.ty(d.v.node)} ${this.vn(d.v)} = ${a}.v()[${i}]; ${this.block(s.body)} } }`; }
      case 'WhileStatement': return `while (${this.strip(this.cond(s.test))}) ${this.block(s.body)}`; case 'DoWhileStatement': return `do ${this.block(s.body)} while (${this.cond(s.test)});`;
      case 'BreakStatement': return 'break;'; case 'ContinueStatement': return 'continue;'; case 'EmptyStatement': return ';'; case 'FunctionDeclaration': return '';
      case 'SwitchStatement': { const t = this.T(), k = this.T(); let o = `{ auto ${t} = ${this.ex(s.discriminant)}; int ${k} = -1;`; s.cases.forEach((c, i) => { if (c.test) o += ` ${i ? 'else ' : ''}if (${t} == ${this.toT(c.test, this.et(s.discriminant))}) ${k} = ${i};`; }); const df = s.cases.findIndex(c => !c.test); if (df >= 0) o += ` if (${k} < 0) ${k} = ${df};`; o += ` switch (${k}) {`; s.cases.forEach((c, i) => { o += ` case ${i}: {`; o += this.stmts(c.consequent); o += ' }' + (i < s.cases.length - 1 && !(c.consequent.length && /^(Break|Return|Continue)/.test(c.consequent[c.consequent.length - 1].type)) ? ' [[fallthrough]];' : ''); }); return o + ' } }'; }
      case 'ThrowStatement': case 'TryStatement': this.warn(s, s.type); return s.block ? this.block(s.block) : '';
    } this.warn(s, 'جملة ' + s.type); return '';
  }
  strip(x) { if (x[0] !== '(' || x[1] === '{') return x; let d = 0; for (let i = 0; i < x.length; i++) { if (x[i] === '(') d++; else if (x[i] === ')' && !--d) return i === x.length - 1 ? x.slice(1, -1) : x; } return x; }
  upd(e) { return e.type === 'SequenceExpression' ? e.expressions.map(q => this.upd(q)).join(', ') : e.type === 'UpdateExpression' ? this.ex(e) : `(void)(${this.ex(e)})`; }
  estmt(e) {
    if (e.type === 'LogicalExpression' && e.operator !== '??') return `if (${e.operator === '&&' ? this.strip(this.cond(e.left)) : '!' + this.cond(e.left)}) { ${this.estmt(e.right)} }`; if (e.type === 'ConditionalExpression') return `if (${this.strip(this.cond(e.test))}) { ${this.estmt(e.consequent)} } else { ${this.estmt(e.alternate)} }`; if (e.type === 'SequenceExpression') return e.expressions.map(q => this.estmt(q)).join(' ');
    if (e.type === 'AssignmentExpression' && (e.left.type === 'ArrayPattern' || e.left.type === 'ObjectPattern')) { const k = this.dk; this.dk = ''; const r = `{ ${this.destr(e.left, e.right)} }`; this.dk = k; return r; } e.ctx = 'stmt'; let x = this.ex(e); if (/^\((?!\{|void)/.test(x)) x = this.strip(x); return x + ';';
  }
  decl(d, kind) {
    if (d.id.type !== 'Identifier') { const k = this.dk; this.dk = 'decl'; const r = this.destr(d.id, d.init, { x: d.init.type === 'ArrayExpression' ? null : this.ex(d.init), n: d.init.t }); this.dk = k; return r; } const v = d.id.v; if (v.math) return ''; if (v.lpoly) return (v.inst || []).map((f, i) => `auto ${this.id(v.name)}_${i} = [&](${this.sig(f)}) -> ${this.retT(f)} {${this.body(f)}};`).join(' ');
    const T = this.ty(v.node), nm = this.vn(v); if (!d.init) return `${T} ${nm} = und<${T}>();`; if (/Function/.test(d.init.type)) { const f = d.init; if (f.sc && this.selfRef(f, v) || kind !== 'const') return `${T} ${nm}; ${nm} = ${this.lambda(f)};`; return `auto ${nm} = ${this.lambda(f)};`; } return `${T} ${nm} = ${this.to(d.init, v.node)};`;
  }
  selfRef(f, v) { let r = false; const go = n => { if (r || !n || typeof n !== 'object') return; if (Array.isArray(n)) return n.forEach(go); if (n.type === 'Identifier' && n.v === v) { r = true; return; } if (n.type) for (const k in n) if (!'loc,t,v,sc,up,self,ps,ret,fnT,caps,inst,n,pt'.split(',').includes(k)) go(n[k]); }; go(f.body); return r; }
}
const KT_NUM = new Set(['float', 'int16_t', 'int32_t', 'uint8_t']);
/* الدوال التي تعيش بعد انتهاء النطاق: تُحفظ في حقل أو تُعاد، فتأخذ نسخة من متغيراتها */
function escapes(I) {
  const done = new Set(), mark = e => { if (!e) return; if (/^(Arrow)?FunctionExpression$/.test(e.type)) { e.esc = 1; return; } if (e.type === 'ConditionalExpression') { mark(e.consequent); mark(e.alternate); } if (e.type === 'LogicalExpression') { mark(e.left); mark(e.right); } if (e.type === 'Identifier' && e.v && !e.v.global && e.v.decl && e.v.init) { e.v.escv = 1; if (/Function/.test(e.v.init.type)) e.v.init.esc = 1; } };
  /* معامل دالة: هل يُحفظ أم يُنادى فقط؟ */
  const uses = new Map(), only = (f, i) => { const p = f.params[i], v = p && (p.type === 'AssignmentPattern' ? p.left : p).v; if (!v) return true; if (uses.has(v)) return uses.get(v); let ok = true; const w = (n, cal, inn) => { if (!ok || !n || typeof n !== 'object') return; if (Array.isArray(n)) return n.forEach(q => w(q, 0, inn)); if (!n.type) return; if (/Function/.test(n.type)) inn = 1; if (n.type === 'Identifier' && n.v === v && (!cal || inn)) { ok = false; return; } for (const k in n) if (!'loc,t,v,sc,up,self,ps,ret,fnT,caps,pt,scope,node'.split(',').includes(k)) w(n[k], n.type === 'CallExpression' && k === 'callee' || n.type === 'LogicalExpression' && k === 'left' || n.type === 'IfStatement' && k === 'test', inn); }; w(f.body); uses.set(v, ok); return ok; };
  const go = n => { if (!n || typeof n !== 'object' || done.has(n)) return; done.add(n); if (n.type === 'CallExpression' && n.fnT && !n.bi) n.arguments.forEach((a, i) => { if (/Function/.test(a.type) || a.type === 'Identifier' && a.v && a.v.init && /Function/.test(a.v.init.type) || /Cond|Logical/.test(a.type)) { const T = find(n.fnT); if (I.fns.some(f => find(f.t) === T && !only(f, i))) mark(a); } }); if (Array.isArray(n)) return n.forEach(go); if (!n.type) return; if (n.type === 'Property' && n.value) mark(n.value); if (n.type === 'AssignmentExpression' && n.left.type === 'MemberExpression') mark(n.right); if (n.type === 'ReturnStatement') mark(n.argument); if (n.type === 'ArrowFunctionExpression' && n.body.type !== 'BlockStatement') mark(n.body); if (n.type === 'ArrayExpression') n.elements.forEach(mark); if (n.type === 'CallExpression' && n.callee.type === 'MemberExpression' && n.callee.property.name === 'push') n.arguments.forEach(mark); if (n.type === 'NewExpression') n.arguments.forEach(mark); for (const k in n) if (!'loc,t,v,sc,up,self,ps,ret,fnT,caps,pt,scope,node'.split(',').includes(k) && typeof n[k] === 'object') go(n[k]); };
  return go;
}
exports.Emit = Emit; exports.escapes = escapes;
exports.emit = (I, files, cfg, mode) => require('./out.cjs').out(new Emit(I, files, cfg), escapes(I), mode);
