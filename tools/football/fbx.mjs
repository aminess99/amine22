// يحوّل ملفات FBX (هيكل mixamorig) إلى مواضع ودورانات جاهزة لأداة moves.cjs
//   node tools/football/fbx.mjs <مجلد ملفات FBX>        يحتاج three@0.159 (متغير THREE_DIR = مجلد الحزمة)
// الناتج في football-assets/animations/soccer/ وهو خارج المستودع: رخصة الحزمة تمنع إعادة توزيع الملفات نفسها
import fs from 'fs'; import path from 'path'; import { fileURLToPath, pathToFileURL } from 'url';
globalThis.window = globalThis.self = globalThis; globalThis.document = { createElementNS: () => ({ addEventListener() {}, removeEventListener() {} }) };
const base = pathToFileURL(path.resolve(process.env.THREE_DIR || 'node_modules/three')).href, T = await import(base + '/build/three.module.js'), { FBXLoader } = await import(base + '/examples/jsm/loaders/FBXLoader.js');
const IN = process.argv[2], OUT = path.join(path.dirname(fileURLToPath(import.meta.url)), '../../football-assets/animations/soccer/'); fs.mkdirSync(OUT, { recursive: true });
const NAMES = ['Hips', 'Spine2', 'Head', ...['Left', 'Right'].flatMap(s => ['Arm', 'ForeArm', 'Hand', 'HandMiddle4', 'UpLeg', 'Leg', 'Foot', 'ToeBase'].map(n => s + n))], r = (v, k) => Math.round(v * k) / k;
for (const f of fs.readdirSync(IN).filter(x => /\.fbx$/i.test(x)).sort()) {
  const m = f.match(/(\d\d)_([A-Za-z_\d]+?)(?:_iclone)?\.fbx$/i); if (!m) continue; const b = fs.readFileSync(path.join(IN, f)), g = new FBXLoader().parse(b.buffer.slice(b.byteOffset, b.byteOffset + b.length), ''), B = {}; g.traverse(o => { const n = o.name.replace(/^mixamorig/, ''); if (o.isBone && NAMES.includes(n)) B[n] ||= o; });
  const miss = NAMES.filter(n => !B[n]); if (miss.length) { console.log('تُرك', f, 'ينقصه', miss.join(' ')); continue; }
  const p = new T.Vector3(), q = new T.Quaternion(), grab = () => { g.updateMatrixWorld(true); return NAMES.flatMap(n => { B[n].getWorldPosition(p); B[n].getWorldQuaternion(q); return [r(p.x / 100, 1e4), r(p.y / 100, 1e4), r(p.z / 100, 1e4), r(q.x, 1e5), r(q.y, 1e5), r(q.z, 1e5), r(q.w, 1e5)]; }); };
  const rest = grab(), A = g.animations[0], mix = new T.AnimationMixer(g); mix.clipAction(A).play(); const n = Math.floor(A.duration * 60) + 1, F = []; for (let i = 0; i < n; i++) { mix.setTime(Math.min(A.duration - 1e-4, i / 60)); F.push(grab()); }
  const name = m[2].toLowerCase(); fs.writeFileSync(OUT + name + '.json', JSON.stringify({ src: 'Anderson Rohr – Free mocap pack 05: Soccer / ' + m[1] + '_' + m[2], fps: 60, names: NAMES, rest, frames: F })); console.log(name, n, 'لقطة');
}
