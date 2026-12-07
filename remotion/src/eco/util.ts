import TL from './timeline.json';

export {TL};
export const FPS = 30;
export const cl = (x: number, a = 0, b = 1) => Math.max(a, Math.min(b, x));
export const lin = (t: number, a: number, b: number) => cl((t - a) / (b - a));
export const eo = (x: number) => 1 - Math.pow(1 - x, 3);
export const eio = (x: number) => (x < 0.5 ? 4 * x * x * x : 1 - Math.pow(-2 * x + 2, 3) / 2);
export const back = (x: number) => {
  const c1 = 1.70158, c3 = c1 + 1;
  return 1 + c3 * Math.pow(x - 1, 3) + c1 * Math.pow(x - 1, 2);
};
export const C = {
  navy: '#011937', navy2: '#00142B', lime: '#B4E314', sky: '#30A8D8', blue: '#1848D8', red: '#E0283C',
};

// Scene boundaries in seconds (b[i] = start of scene i, last = end)
export const B: number[] = [...TL.scenes.map((s) => s.t0), TL.end];
// Transition length (frames) between scene i and i+1, must be even
export const TR: number[] = [18, 16, 14, 20, 18, 16, 18, 16];
export const fr = (s: number) => Math.round(s * FPS);
// Frame at which each scene's <Sequence> starts (absolute)
export const sceneStart = (i: number) => (i === 0 ? 0 : fr(B[i]) - TR[i - 1] / 2);
export const sceneLen = (i: number) => {
  const tin = i === 0 ? 0 : TR[i - 1] / 2;
  const tout = i === 8 ? 0 : TR[i] / 2;
  return fr(B[i + 1]) - fr(B[i]) + tin + tout;
};
export const TOTAL = fr(TL.end);
