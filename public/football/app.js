/* حالة التطبيق والإعدادات المحفوظة وتجهيز الفريقين */
const $ = i => document.getElementById(i), ui = $('ui'), hud = $('hud');
const load = (k, d) => { try { return Object.assign(d, JSON.parse(localStorage.getItem('saf-' + k) || '{}')); } catch { return d; } }, save = (k, v) => { try { localStorage.setItem('saf-' + k, JSON.stringify(v)); } catch { } };
const opt = load('opt', { a: 0, b: 8, diff: 1, half: 120, form: '4-3-3', cam: 'wide', camc: null, intro: true, mm: true, mute: false, q: '', fps: 60, light: 'auto', wx: 'auto', stad: 'auto', voice: 'ar', music: true, style: 'balanced', press: 1, line: 1, mark: 1, who: {}, injuries: true, hand: true, hv: 0, assist: 1, asw: 'lvl', bsize: 1, sens: 1, stick: 'float', pos: {}, more: 0, blang: 'ar', padv: 0 }), cupS = load('cup', { on: false });
const pick = a => a[Math.random() * a.length | 0], shuffle = a => { for (let i = a.length - 1; i > 0; i--) { const j = Math.random() * (i + 1) | 0; [a[i], a[j]] = [a[j], a[i]]; } return a; };
if (opt.padv !== 2) { opt.pos = {}; opt.padv = 2; opt.stad = 4; opt.light = 'day'; save('opt', opt); } /* 2.7: شكل الأزرار تغيّر فالأماكن القديمة لا تناسبه، والملعب الجديد يظهر أولاً */
if (opt.hv !== 1) { opt.hand = true; opt.hv = 1; save('opt', opt); } /* 2.9: لمسة اليد جزء من القوانين. يمكن إيقافها من الإعدادات */
let W, squad, m = null, mode = 'demo', paused = false, frames = [], rep = null, demoT = 0, slow = 0, cupGame = false, recStop = 0;
/* الهواتف: لا رسوم ثلاثية الأبعاد في القائمة، ونسخة أخف داخل المباراة */
const phone = matchMedia('(pointer:coarse)').matches || (navigator.deviceMemory || 8) <= 4, safe = load('safe', { low: false, run: false }); let crashed = false;
if (safe.run) { crashed = true; safe.low = true; opt.q = 'low'; } /* لم تُغلق آخر مباراة بشكل طبيعي */
const running = v => { safe.run = v; save('safe', safe); }; running(false);
/* أربعة مستويات: lvl دقة المجسمات والخامات، pr دقة الشاشة، sh ظلال حقيقية، lod متى يُستعمل المجسم الكامل (ارتفاع اللاعب بالبكسل) */
const QL = { low: { lvl: 0, mm: 7, pr: 1, sh: 0, lod: 420 }, med: { lvl: 1, mm: 13, pr: phone ? 1.6 : 1.25, sh: 0, lod: 190 }, high: { lvl: phone ? 1 : 2, mm: 23, pr: 2, sh: 1, lod: 120 }, ultra: { lvl: 2, mm: 23, pr: 2.6, sh: 2, lod: 0 } }; opt.q = { lite: safe.low ? 'low' : 'med', hi: 'high' }[opt.q] || opt.q; if (!QL[opt.q]) opt.q = phone ? 'med' : 'high'; const Q = () => QL[opt.q] || QL.med;
/* سقف الإطارات: يترك الإطار الذي جاء قبل موعده */
const gate = { due: 0, ok(t, n) { if (!n) return true; const s = 1000 / n; if (t < this.due - 1.5) return false; this.due = Math.max(this.due + s, t - s / 2); return true; } };
Sound.on = !opt.mute;
const rgb = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16)), cd = (a, b) => { a = rgb(a); b = rgb(b); return Math.hypot(...a.map((v, i) => v - b[i])); };
let uid = 0; const shirt = k => { const c = 'c' + uid++, P = { stripes: '<path d="M34 10h8v74h-8zM50 10h8v74h-8zM66 10h8v74h-8zM18 10h8v74h-8z"/>', hoops: '<path d="M0 32h100v9H0zM0 52h100v9H0zM0 72h100v9H0z"/>', half: '<path d="M50 0h50v90H50z"/>', side: '<path d="M22 30h7v60h-7zM71 30h7v60h-7zM0 10l22 -3 -8 34H0zM100 10L78 7l8 34h14z"/>', chest: '<path d="M20 38h60v15H20z"/>', sash: '<path d="M62 0h20L38 90H18z"/>' }[k.pat] || ''; return `<svg class="k" viewBox="0 0 100 92" aria-hidden="true"><defs><clipPath id="${c}"><path d="M36 7Q50 17 64 7L84 14 97 38 82 46 77 39V86H23V39L18 46 3 38 16 14Z"/></clipPath></defs><g clip-path="url(#${c})"><path fill="${k.a}" d="M0 0h100v92H0z"/><g fill="${k.b}">${P}<path d="M36 4Q50 21 64 4L60 2H40z"/></g><path d="M66 0h34v92H70z" fill="#0000001c"/></g><path d="M36 7Q50 17 64 7L84 14 97 38 82 46 77 39V86H23V39L18 46 3 38 16 14Z" fill="none" stroke="#1f1b2e" stroke-width="2" stroke-linejoin="round"/></svg>`; };
const kitsFor = (A, B) => { const a = A.home; let b = B.home; if (cd(a.a, b.a) < 150) b = cd(a.a, B.away.a) > cd(a.a, B.home.a) ? B.away : B.home; return [a, b]; };
const G = (a, b) => ({ a, b, pat: 'half', sh: a, so: a, num: '#ffffff' }), GKS = [G('#e07a17', '#a9520a'), G('#17a398', '#0c6f68'), G('#7b3fb5', '#4f2380'), G('#c8d11f', '#8a9110')];
function build(A, B, extra) {
  const teams = [A, B].map(t => ({ ...t, squad: rosterOf(t) })), M = new Match({ teams, on: onEvent, lazy: true, ...extra });
  M.kits = kitsFor(A, B); const rank = [...GKS].sort((x, y) => Math.min(...M.kits.map(k => cd(k.a, y.a))) - Math.min(...M.kits.map(k => cd(k.a, x.a)))); M.gkKits = rank.slice(0, 2);
  const E = M.env = extra.env || envOf(opt.light, opt.wx); M.cfg.wet = E.rain; if (W.now?.light !== E.light || W.now?.rain !== E.rain) { W.env(E); const d = W.dir; squad.u.sd.value.set(d[0] / d[1], 1, d[2] / d[1]); } Sound.wetOn = E.rain;
  W.setStadium(STAD.now); squad.dress(M); W.paint([M.kits[0].a, M.kits[0].b], [M.kits[1].a, M.kits[1].b]); return M;
}
