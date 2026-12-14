// Export everything the Blender port needs from stadium/3d/hook.html:
//   blender/data/scene.json   trees, parking, phone lights, roads (exact same random layout)
//   blender/data/states.json  per-frame camera + state (810 frames)
//   blender/tex/*.png         canvas textures (seats, pitch, ground, roof lines, banknote)
//   blender/hud/NNNN.png      2D layer (text, photos, flashes) on transparent background
// Usage (from projects/stadium): node blender/export.mjs [--no-hud]
import http from 'node:http';
import fs from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';
const require = createRequire(import.meta.url);
const { chromium } = require('playwright');

const here = path.dirname(new URL(import.meta.url).pathname);
const root = path.join(here, '..', 'stadium', '3d');
const types = { '.html': 'text/html', '.js': 'text/javascript', '.woff2': 'font/woff2', '.webp': 'image/webp', '.jpg': 'image/jpeg', '.png': 'image/png' };
const server = http.createServer((req, res) => {
  const p = path.join(root, decodeURIComponent(req.url.split('?')[0]));
  fs.readFile(p, (e, d) => { if (e) { res.writeHead(404); return res.end(); } res.writeHead(200, { 'Content-Type': types[path.extname(p)] || 'application/octet-stream' }); res.end(d); });
}).listen(8766);

const noHud = process.argv.includes('--no-hud');
for (const d of ['data', 'tex', 'hud']) fs.mkdirSync(path.join(here, d), { recursive: true });

const browser = await chromium.launch({ args: ['--use-gl=angle', '--use-angle=swiftshader-webgl', '--enable-unsafe-swiftshader'] });
const page = await browser.newPage({ viewport: { width: 1920, height: 1080 } });
page.on('pageerror', e => console.log('ERR', e.message));
await page.goto('http://localhost:8766/hook.html?hud=1');
await page.waitForFunction('window.ready === true', null, { timeout: 60000 });

const sc = await page.evaluate(() => window.dumpScene());
for (const [k, v] of Object.entries(sc.tex)) fs.writeFileSync(path.join(here, 'tex', `${k}.png`), Buffer.from(v.split(',')[1], 'base64'));
delete sc.tex;
fs.writeFileSync(path.join(here, 'data', 'scene.json'), JSON.stringify(sc));

const total = await page.evaluate('window.FRAMES'), states = [];
const t0 = Date.now();
for (let f = 0; f < total; f++) {
  const png = await page.evaluate(async ([f, skip]) => { await window.renderAt(f); return skip ? null : document.getElementById('out').toDataURL('image/png').split(',')[1]; }, [f, noHud]);
  states.push(await page.evaluate(() => window.lastState));
  if (!noHud && png) fs.writeFileSync(path.join(here, 'hud', String(f).padStart(4, '0') + '.png'), Buffer.from(png, 'base64'));
  if (f % 90 === 0) console.log(`frame ${f}/${total}  ${((Date.now() - t0) / (f + 1) / 1000).toFixed(2)}s/frame`);
}
fs.writeFileSync(path.join(here, 'data', 'states.json'), JSON.stringify(states));
console.log('done', states.length, 'states');
await browser.close(); server.close();
