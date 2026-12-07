import {bundle} from '@remotion/bundler';
import {renderStill, selectComposition} from '@remotion/renderer';
import path from 'path';
const [,, comp, times, outdir] = process.argv;
const browserExecutable = '/opt/pw-browsers/chromium_headless_shell-1243/chrome-headless-shell-linux64/chrome-headless-shell';
const serveUrl = await bundle({entryPoint: path.resolve('src/index.ts')});
const composition = await selectComposition({serveUrl, id: comp, browserExecutable});
for (const t of times.split(',').map(Number)) {
  const frame = Math.min(composition.durationInFrames - 1, Math.round(t * 30));
  await renderStill({serveUrl, composition, frame, output: `${outdir}/${comp}_${t}.jpg`, imageFormat: 'jpeg', jpegQuality: 80, browserExecutable});
}
console.log('ok');
