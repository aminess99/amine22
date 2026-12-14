import http from 'node:http';
import fs from 'node:fs';
import path from 'node:path';
import { spawn } from 'node:child_process';
import { createRequire } from 'node:module';
const require = createRequire(import.meta.url);
const { chromium } = require('playwright');

const PAGE = process.env.PAGE || 'index.html', OUT = process.env.OUT || 'out.mp4', PORT = +(process.env.PORT || 8765);
const root = path.dirname(new URL(import.meta.url).pathname);
const types = { '.html': 'text/html', '.js': 'text/javascript', '.woff2': 'font/woff2', '.json': 'application/json', '.webp': 'image/webp', '.jpg': 'image/jpeg', '.png': 'image/png' };
const server = http.createServer((req, res) => {
  const p = path.join(root, decodeURIComponent(req.url.split('?')[0]));
  fs.readFile(p, (e, d) => { if (e) { res.writeHead(404); return res.end(); } res.writeHead(200, { 'Content-Type': types[path.extname(p)] || 'application/octet-stream' }); res.end(d); });
}).listen(PORT);

const only = process.argv[2]; // optional: comma list of frames for stills
const STEP = +(process.env.STEP || 1), F0 = +(process.env.F0 || 0), F1 = process.env.F1 ? +process.env.F1 : null;
// GL_ARGS: Chrome GL flags (space-separated). Default = CPU (SwiftShader). On a GPU box e.g. GL_ARGS='--use-angle=vulkan --enable-features=Vulkan'
const GL_ARGS = (process.env.GL_ARGS || '--use-gl=angle --use-angle=swiftshader-webgl --enable-unsafe-swiftshader').split(/\s+/).filter(Boolean);
const browser = await chromium.launch({ args: GL_ARGS, ...(process.env.CHROME_PATH ? { executablePath: process.env.CHROME_PATH } : {}) });
const page = await browser.newPage({ viewport: { width: 1920, height: 1080 } });
page.on('console', m => console.log('page:', m.text()));
page.on('pageerror', e => console.log('ERR', e.message));
await page.goto(`http://localhost:${PORT}/${PAGE}`);
await page.waitForFunction('window.ready === true', null, { timeout: 60000 });
const total = await page.evaluate('window.FRAMES');
console.log('gl:', await page.evaluate(() => { const g = document.createElement('canvas').getContext('webgl2'); const e = g && g.getExtension('WEBGL_debug_renderer_info'); return e ? g.getParameter(e.UNMASKED_RENDERER_WEBGL) : 'n/a'; }));

const grab = async f => {
  const b64 = await page.evaluate(async f => { await window.renderAt(f); return document.getElementById('out').toDataURL('image/jpeg', 0.95).split(',')[1]; }, f);
  return Buffer.from(b64, 'base64');
};

if (only) {
  for (const f of only.split(',').map(Number)) fs.writeFileSync(path.join(root, `still_${PAGE.replace('.html','')}_${f}.jpg`), await grab(f));
} else {
  const ff = spawn('ffmpeg', ['-y', '-f', 'image2pipe', '-framerate', String(30 / STEP), '-c:v', 'mjpeg', '-i', '-',
    '-c:v', 'libx264', '-preset', 'slow', '-crf', '17', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', path.join(root, OUT)], { stdio: ['pipe', 'ignore', 'inherit'] });
  const t0 = Date.now();
  const end = F1 ?? total;
  for (let f = F0; f < end; f += STEP) {
    ff.stdin.write(await grab(f));
    if (f % 90 === 0) console.log(`frame ${f}/${total}  ${((Date.now() - t0) / (f - F0 + 1) / 1000).toFixed(2)}s/frame`);
  }
  ff.stdin.end();
  await new Promise(r => ff.on('close', r));
  console.log('done in', ((Date.now() - t0) / 1000).toFixed(0), 's');
}
await browser.close(); server.close();
