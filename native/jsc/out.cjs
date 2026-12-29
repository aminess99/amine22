/* تقسيم الناتج: gen.h فيه السجلات والدوال الصغيرة، وملف cpp لكل ملف JavaScript */
const fs = require('fs'), path = require('path'), { find, isObj } = require('./types.cjs');
exports.out = (E, esc, mode) => {
  const { I, files, cfg } = E, dir = path.join(__dirname, cfg.dir || '../src/gen'); fs.mkdirSync(dir, { recursive: true }); esc(files.map(f => f.ast)); for (const v of I.globals) for (const f of v.inst || []) esc(f); for (const f of I.fns) { if (f.poly) esc(f); }
  E.nameAll(); for (const k of E.used) E.used.add(k);
  const NS = cfg.ns || 'g', con = new Map(), num = e => { if (e.type === 'Literal' && typeof e.value === 'number') return e.value; if (e.type === 'UnaryExpression' && e.operator === '-') { const a = num(e.argument); return a === null ? null : -a; } if (e.type === 'Identifier' && e.v && con.has(e.v)) return con.get(e.v); if (e.type === 'MemberExpression' && !e.computed && e.object.name === 'Math' && e.property.name === 'PI') return Math.PI; if (e.type === 'BinaryExpression' && /^[-+*/]$/.test(e.operator)) { const a = num(e.left), b = num(e.right); return a === null || b === null ? null : e.operator === '+' ? a + b : e.operator === '-' ? a - b : e.operator === '*' ? a * b : a / b; } return null; };
  const P = {}; let S = 'all', protos, gl, inl; const cpp = [], inits = [], tag = f => f.replace(/\.js$/, '').replace(/[^A-Za-z0-9]/g, '_');
  const fnDef = (f, name, cls, st) => `${E.retT(f)} ${cls ? cls + '::' : ''}${name}(${E.sig(f)})`;
  for (const F of files) {
    S = cfg.sys ? cfg.sys(F.name) : 'all'; ({ protos, gl, inl } = P[S] || { protos: '', gl: '', inl: '' }); E.tmp = 0; E.F = F; E.file = F.name; E.ci = 0; E.cfrom = 0; let o = '', init = ''; const prev = { end: 0 };
    const lead = s => { let r = ''; for (const c of F.com) if (c.start >= prev.end && c.end <= s.start) r += `/*${c.value.replace(/\s+$/, '')}*/\n`; prev.end = s.end; E.ci = F.com.findIndex(c => c.start >= s.start); if (E.ci < 0) E.ci = F.com.length; E.cfrom = s.start; return r; };
    const method = (m, cn, k) => { const n = find(m.n || m.value.cls); E.selfN = n; E.self = null; const f = m.value, C = cn; const nm = m.kind === 'get' ? 'get_' + k : m.kind === 'set' ? 'set_' + k : m.kind === 'constructor' ? 'ctor' : E.id(k); o += lead(m) + `${fnDef(f, nm, C)} {${E.body(f)}}\n`; E.selfN = null; };
    const cls = (b, cn) => { prev.end = b.start; for (const m of b.body) method(m, cn, m.key.name); };
    const poly = (v) => { for (const f of v.inst || []) { const n = `${E.id(v.name)}_${v.inst.indexOf(f)}`; protos += `${fnDef(f, n)};\n`; o += `${fnDef(f, n)} {${E.body(f)}}\n`; } };
    for (const s of F.ast.body) {
      if (s.type === 'FunctionDeclaration') { const v = s.v; const c = lead(s); if (cfg.poly.has(s.id.name)) { poly(v); continue; } const h = fnDef(s, E.id(s.id.name)); protos += h + ';\n'; const b = `${h} {${E.body(s)}}\n`; if (b.length < 420) inl += 'inline ' + b; else o += c + b; if (b.length < 420) protos = protos.replace(h + ';', 'inline ' + h + ';'); continue; }
      if (s.type === 'ClassDeclaration') { o += lead(s); cls(s.body, E.sname(s.n)); continue; }
      if (s.type === 'ExpressionStatement' && s.expression.type === 'CallExpression' && s.expression.callee.name === 'extend') { const b = s.expression.arguments[0].body; o += lead(s); cls(b, E.sname(b.n)); prev.end = s.end; continue; }
      if (s.type === 'VariableDeclaration') {
        const c = lead(s); let vi = ''; for (const d of s.declarations) {
          if (d.id.type !== 'Identifier') { const L = []; const g = p => { if (p.type === 'Identifier') L.push(p.v); else if (p.type === 'ObjectPattern') p.properties.forEach(q => g(q.value)); else if (p.type === 'ArrayPattern') p.elements.forEach(q => q && g(q)); else if (p.type === 'AssignmentPattern') g(p.left); }; g(d.id); for (const v of L) { gl += `extern ${E.ty(v.node)} ${E.vn(v)};\n`; o += `${E.ty(v.node)} ${E.vn(v)};\n`; } E.glob = 1; E.dk = ''; vi += '  { ' + E.destr(d.id, d.init, { x: d.init.type === 'ArrayExpression' ? null : E.ex(d.init), n: d.init.t }) + ' }\n'; E.glob = 0; continue; }
          const v = d.id.v; if (v.math) continue; if (d.init && v.fnDef === d.init) { if (cfg.poly.has(v.name)) { poly(v); continue; } const f = d.init, h = fnDef(f, E.vn(v)); const b = `${h} {${E.body(f)}}\n`; if (b.length < 420) { protos += 'inline ' + h + ';\n'; inl += 'inline ' + b; } else { protos += h + ';\n'; o += b; } continue; }
          const T = E.ty(v.node), q = d.init && s.kind === 'const' && T === 'Num' ? num(d.init) : null; if (q !== null) { con.set(v, q); gl += `inline constexpr Num ${E.vn(v)} = ${E.numlit(q)};\n`; continue; }
          gl += `extern ${T} ${E.vn(v)};\n`; o += `${T} ${E.vn(v)};\n`; if (d.init) {
            E.glob = 1; const n = find(v.node); vi += `  ${E.vn(v)} = ${E.to(d.init, v.node)};\n`; E.glob = 0;
            if (d.init.type === 'ObjectExpression' && n.fields && !n.dict) { const cn = E.sname(n); prev.end = d.init.start; for (const p of d.init.properties) if (p.type === 'Property' && find(n).fields.get(p.key.name) && find(n).fields.get(p.key.name).kind !== 'f') { p.kind = p.kind === 'init' ? 'method' : p.kind; method(p, cn, p.key.name); } prev.end = s.end; }
          }
        } if (vi) init += c + vi; else o = c + o === o ? o : o; continue;
      }
      if (s.type === 'IfStatement' || s.type === 'ExpressionStatement' || s.type === 'ForOfStatement' || s.type === 'ForStatement' || s.type === 'BlockStatement') { lead(s); E.glob = 1; init += '  ' + E.stmt(s) + '\n'; E.glob = 0; continue; } E.warn(s, 'أعلى الملف ' + s.type);
    }
    P[S] = { protos, gl, inl }; const t = tag(F.name.replace(cfg.sys ? /^.*\//  : /^$/, '')); inits.push(t); cpp.push([cfg.sys ? S + '/' + t : t, `/* مولّد من ${F.name} بأداة native/jsc: لا تعدّله هنا */\n#include "${cfg.sys ? '../game.h' : 'gen.h'}"\nnamespace ${NS} {\n${o}void init_${t}() {\n${init}}\n}\n`]);
  }
  /* ما يصل إليه JSON: زائر لكل حقوله */
  const JS = new Set(); { const Q = [...E.jsons || []], seen = new Set(); while (Q.length) { const n = find(Q.pop()); if (!n || seen.has(n)) continue; seen.add(n); if (n.fields && !n.dict) { JS.add(n); for (const f of n.fields.values()) if (f.kind === 'f') Q.push(f.node); } for (const x of [n.el, n.val, n.key, ...(n.tup || [])]) if (x) Q.push(x); } }
  /* السجلات */
  let st = '', fw = ''; for (let i = 0; i < E.structs.length; i++) {
    const n = E.structs[i], s = E.names.get(n); if (cfg.cpp && cfg.cpp[n.ext]) continue; fw += `struct ${s}; `; let F = '', M = '', L = []; const by = new Map();
    for (const [k, f] of n.fields) { if (f.kind === 'f') { const T = E.ty(f.node, k); if (!by.has(T)) by.set(T, []); by.get(T).push(E.fld(k)); L.push(E.fld(k)); } else if (f.def) { const q = f.def.value, c = k === 'constructor'; M += `  ${f.kind === 'c' ? `static Ref<${s}> make(${E.sig(q)}) { auto o = mk<${s}>(); o->ctor(${find(q.t).fn.ps.map((_, i) => { const p = q.params[i]; return p && p.type === 'Identifier' ? E.vn(p.v) : '_p' + i; }).join(', ')}); return o; } void ctor(${E.sig(q)})` : `${E.retT(q)} ${f.kind === 'g' ? 'get_' + k : f.kind === 's' ? k.replace('set ', 'set_') : E.id(k)}(${E.sig(q)})`};\n`; } }
    const und = T => T === 'Num' ? ' = NaN_' : ''; for (const [T, K] of by) F += `  ${T.startsWith('Fun') ? K.map(k => `${T} ${k};`).join(' ') : `${T} ${K.map(k => k + und(T)).join(', ')};`}\n`;
    const mg = (E.merges && [...E.merges].map(find).includes(n)) ? `  void copy(const ${s}& o) { ${L.map(k => `${k} = o.${k};`).join(' ')} }\n  void merge(const ${s}& o) { ${L.map(k => `if (!isU(o.${k})) ${k} = o.${k};`).join(' ')} }\n` : ''; const ea = (cfg.each || []).includes(s) ? `  template <class Fn_> void each(Fn_ f_) { ${[...by].filter(([T]) => /^(Num|Bool|Str)$/.test(T)).flatMap(([T, K]) => K.map(k => `f_("${k}", ${k});`)).join(' ')} }\n` : ''; const jv = JS.has(n) ? `  template <class Fn_> void jf(Fn_ f_) { ${[...by].filter(([T]) => !T.startsWith('Fun')).flatMap(([T, K]) => K.map(k => { const key = [...n.fields.keys()].find(q => E.fld(q) === k); return `f_("${key}", ${k});`; })).join(' ')} }\n` : ''; st += `struct ${s} : Obj {\n${F}${M}${mg}${ea}${jv}};\n`;
  }
  let dyn = ''; for (const [n, T] of (E.dyns || new Map()).values()) dyn += `inline ${T}& dynf_${T.replace(/\W/g, '')}(const Ref<${E.names.get(find(n))}>& o, Str k) { static ${T} none; ${[...find(n).fields].filter(([, f]) => f.kind === 'f' && E.ty(f.node) === T).map(([k]) => `if (k == ${E.S(k)}) return o->${E.fld(k)};`).join(' ')} none = und<${T}>(); return none; }\n`;
  const lit = s => '"' + s.replace(/\\/g, '\\\\').replace(/"/g, '\\"').replace(/\n/g, '\\n') + '"', ss = [...E.strs].map(([s, k]) => `inline const Str ${k}{${lit(s)}};`).join('\n');
  const head = '/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */\n#pragma once\n', ns = b => `namespace ${NS} {\n${b}}\n`, tail = `${inits.map(t => `void init_${t}();`).join(' ')}\ninline void initAll() { ${inits.map(t => `init_${t}();`).join(' ')} }\n`, keep = new Set();
  /* الترتيب بمسافات وأسطر إن وُجد clang-format */
  const cf = process.env.CLANG_FORMAT || 'clang-format', fmt = s => { if (s.length > 4e5 || s.split('\n').some(l => l.length > 3e4)) return s; try { return require('child_process').execFileSync(cf, ['--style=file:' + path.join(__dirname, '../src/systems/.clang-format')], { input: s, encoding: 'utf8', maxBuffer: 1 << 28, timeout: 9000, stdio: ['pipe', 'pipe', 'ignore'] }); } catch { return s; } };
  const put = (f, s) => { s = fmt(s); keep.add(f); const p = path.join(dir, f); fs.mkdirSync(path.dirname(p), { recursive: true }); if (!fs.existsSync(p) || fs.readFileSync(p, 'utf8') !== s) fs.writeFileSync(p, s); };
  if (cfg.sys) {
    const K = Object.keys(P); put('core/strings.h', head + `#include "${cfg.inc || '../../json.h'}"\n` + ns(`inline const Str sE{""};\n${ss}\n`)); put('core/types.h', head + '#include "strings.h"\n' + ns(`${fw}\n${st}`)); put('core/fields.h', head + '#include "types.h"\n' + ns(dyn));
    for (const k of K) { put(`${k}/${k}.h`, head + '#include "../core/types.h"\n' + ns(P[k].gl + P[k].protos)); if (P[k].inl) put(`${k}/${k}.inl.h`, head + ns(P[k].inl)); }
    put('game.h', head + '#include "core/types.h"\n#include "core/fields.h"\n' + K.map(k => `#include "${k}/${k}.h"\n`).join('') + K.filter(k => P[k].inl).map(k => `#include "${k}/${k}.inl.h"\n`).join('') + ns(tail));
  } else put('gen.h', head + `#include "${cfg.inc || '../js.h'}"\n` + ns(`inline const Str sE{""};\n${ss}\n${fw}\n${st}${Object.values(P).map(p => p.gl).join('')}${Object.values(P).map(p => p.protos).join('')}${dyn}${Object.values(P).map(p => p.inl).join('')}${tail}`));
  for (const [t, s] of cpp) put(t + '.cpp', s); const sweep = d => { for (const f of fs.readdirSync(path.join(dir, d), { withFileTypes: true })) { const r = d ? d + '/' + f.name : f.name; if (f.isDirectory()) sweep(r); else if (/\.(cpp|h)$/.test(f.name) && !keep.has(r) && fs.readFileSync(path.join(dir, r), 'utf8').slice(0, 200).includes('مولّد')) fs.unlinkSync(path.join(dir, r)); } }; sweep('');
  console.log('كُتب', keep.size, 'ملفاً؛ سجلات', E.structs.length, 'تنبيهات', E.warns.length); console.log([...new Set(E.warns)].slice(0, +process.argv[3] || 60).join('\n'));
};
