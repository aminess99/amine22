// حركات Mixamo (FBX) -> مواضع ودورانات لكل لقطة، تقرأها أداة tools/football/moves.cjs
//   node native/tools/mixamo.mjs <مجلد FBX> <XBot.fbx>       يحتاج three@0.159 (THREE_DIR)
// الناتج في football-assets/animations/mixamo وهو خارج المستودع: الرخصة تسمح باستعمالها داخل اللعبة، لا بتوزيع الملفات نفسها
import fs from 'fs'; import path from 'path'; import { fileURLToPath, pathToFileURL } from 'url';
globalThis.window = globalThis.self = globalThis; globalThis.document = { createElementNS: () => ({ addEventListener() {}, removeEventListener() {} }) };
const base = pathToFileURL(path.resolve(process.env.THREE_DIR)).href, T = await import(base + '/build/three.module.js'), { FBXLoader } = await import(base + '/examples/jsm/loaders/FBXLoader.js');
const IN = process.argv[2], OUT = path.join(path.dirname(fileURLToPath(import.meta.url)), '../../football-assets/animations/mixamo/'); fs.mkdirSync(OUT, { recursive: true });
const NAMES = ['Hips', 'Spine2', 'Head', ...['Left', 'Right'].flatMap(s => ['Arm', 'ForeArm', 'Hand', 'HandMiddle4', 'UpLeg', 'Leg', 'Foot', 'ToeBase'].map(n => s + n))], r = (v, k) => Math.round(v * k) / k;
const load = f => { const b = fs.readFileSync(f), read = n => new FBXLoader().parse(b.buffer.slice(b.byteOffset, b.byteOffset + n), ''); let g; try { g = read(b.length); } catch { g = read(b.length - b.length % 16); } /* ذيل الملف يربك القارئ أحياناً */ const B = {}; g.traverse(o => { const n = o.name.replace(/^mixamorig\d*:?/, ''); if (o.isBone && NAMES.includes(n)) B[n] ||= o; }); return [g, B]; };
const p = new T.Vector3(), q = new T.Quaternion(), grab = ([g, B]) => { g.updateMatrixWorld(true); return NAMES.flatMap(n => { B[n].getWorldPosition(p); B[n].getWorldQuaternion(q); return [r(p.x / 100, 1e4), r(p.y / 100, 1e4), r(p.z / 100, 1e4), r(q.x, 1e5), r(q.y, 1e5), r(q.z, 1e5), r(q.w, 1e5)]; }); };
const X = load(process.argv[3]), rest = grab(X), X2 = NAMES.filter(n => !X[1][n]); if (X2.length) throw new Error(X2.join());
for (const f of fs.readdirSync(IN).filter(x => /\.fbx$/i.test(x)).sort()) {
  let G; try { G = load(path.join(IN, f)); } catch (e) { console.log('لم يُقرأ', f, e.message); continue; } const miss = NAMES.filter(n => !G[1][n]), A = G[0].animations[0]; if (miss.length || !A) { console.log('تُرك', f, miss.join(' ')); continue; }
  const own = grab(G), mix = new T.AnimationMixer(G[0]); mix.clipAction(A).play(); const n = Math.floor(A.duration * 60 + .01) + 1, F = []; for (let i = 0; i < n; i++) { mix.setTime(Math.min(A.duration - 1e-4, i / 60)); F.push(grab(G)); }
  const keys = Math.max(...A.tracks.map(t => t.times.length)), y = i => rest[NAMES.indexOf(i) * 7 + 1], h = (F, i) => F[NAMES.indexOf(i) * 7 + 1];
  fs.writeFileSync(OUT + f.slice(0, -4) + '.json', JSON.stringify({ src: 'mixamo / ' + f, fps: 60, names: NAMES, rest, frames: F })); console.log(f.slice(0, -4).padEnd(28), (n / 60).toFixed(2) + 'ث', keys, 'مفتاح', (keys / A.duration).toFixed(0) + '/ث', 'ورك', h(F[0], 'Hips').toFixed(2));
}
