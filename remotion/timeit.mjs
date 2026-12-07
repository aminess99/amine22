import {bundle} from '@remotion/bundler';
import {renderStill, selectComposition, openBrowser} from '@remotion/renderer';
import path from 'path';
const [,, comp, frames] = process.argv;
const browserExecutable = '/opt/pw-browsers/chromium_headless_shell-1243/chrome-headless-shell-linux64/chrome-headless-shell';
const serveUrl = await bundle({entryPoint: path.resolve('src/index.ts')});
const puppeteerInstance = await openBrowser('chrome', {browserExecutable});
const composition = await selectComposition({serveUrl, id: comp, puppeteerInstance});
for (const f of frames.split(',').map(Number)) {
  for (let k = 0; k < 2; k++) {
    const s = Date.now();
    await renderStill({serveUrl, composition, frame: f, output: `/tmp/claude-0/s/734917250050/scratchpad/ti.jpg`, imageFormat: 'jpeg', puppeteerInstance});
    if (k) console.log(`frame ${f}: ${Date.now() - s} ms`);
  }
}
await puppeteerInstance.close({silent: true});
