import React from 'react';
import {AbsoluteFill, Html5Audio as Audio, Sequence, staticFile, interpolate, useCurrentFrame} from 'remotion';
import {loadFont} from '@remotion/fonts';
import {TransitionSeries, linearTiming, TransitionPresentation} from '@remotion/transitions';
import {crossZoom} from '@remotion/transitions/cross-zoom';
import {crosswarp} from '@remotion/transitions/crosswarp';
import {pushCut} from '@remotion/transitions/push-cut';
import {filmBurn} from '@remotion/transitions/film-burn';
import {zoomBlur} from '@remotion/transitions/zoom-blur';
import {blurSlide} from '@remotion/transitions/blur-slide';
import {Grain, Vignette, Mark} from '../eco/parts';
import {ShotView, Shot, FPS, animSpeed} from './shots';
import DATA from './shots.json';

loadFont({family: 'Cairo', url: staticFile('fonts/Cairo.ttf'), weight: '200 1000'});
loadFont({family: 'Almarai', url: staticFile('fonts/Almarai.ttf')});

const fr = (s: number) => Math.round(s * FPS);
const SHOTS = DATA.shots as Shot[];
const SECS = DATA.sections;
export const TANK_FRAMES = fr(DATA.end);
const XF = 6; // crossfade frames inside a section
const T = 16; // shader transition frames between sections

// eslint-disable-next-line @typescript-eslint/no-explicit-any
const TRANS: TransitionPresentation<any>[] = [
  crossZoom({}), crosswarp({}), pushCut({flashColor: '#ffffff', flashOpacity: 0.6}), filmBurn({seed: 3}),
  zoomBlur({}), blurSlide({direction: 'from-right'}), crossZoom({}), filmBurn({seed: 11}),
];

// index of first shot of each section (except the first)
const firstIdx = SHOTS.map((s, i) => (i > 0 && SHOTS[i - 1].sec !== s.sec ? i : -1)).filter((i) => i > 0);
const isFirst = new Set(firstIdx);
const isLast = new Set(firstIdx.map((i) => i - 1));

const FadeIn: React.FC<{n: number; children: React.ReactNode}> = ({n, children}) => {
  const f = useCurrentFrame();
  return <AbsoluteFill style={{opacity: n ? interpolate(f, [0, n], [0, 1], {extrapolateRight: 'clamp'}) : 1}}>{children}</AbsoluteFill>;
};

/* ---------------- sound ---------------- */
const PEAK: Record<string, number> = {
  whoosh_deep: 0.49, whoosh_fast: 0.25, whoosh_swipe: 0.06, whoosh_k: 0.21, whoosh_air: 0.07,
  impact: 0.38, impact_big: 0.22, impact_soft: 0.15, boom_low: 0, riser: 1.98, riser_energy: 0.82,
  ding: 0.07, pling: 0.08, pop: 0.04, pop2: 0.09, click: 0.17, typing: 0,
  cannon1: 0.02, cannon3: 0.02, metal: 0.03, tracks: 0, abrams: 0,
};
type Cue = {s: string; t: number; v: number; len?: number};
const CUES: Cue[] = [];
const W = ['whoosh_deep', 'whoosh_k', 'whoosh_fast', 'whoosh_air'];
firstIdx.forEach((i, k) => CUES.push({s: W[k % 4], t: SHOTS[i].s, v: 0.5}));
SHOTS.forEach((sh, i) => {
  const d = sh.e - sh.s;
  const ov = sh.ov || {};
  const sp = animSpeed(sh); // animations are sped up to fit short shots: keep their sounds on the beat
  const A = (x: number) => sh.s + x / sp;
  if (sh.k === 'counter') { CUES.push({s: 'impact_soft', t: sh.s + 0.05, v: 0.35}, {s: 'pop', t: sh.s + 0.15, v: 0.3}); if (d > 1.8) CUES.push({s: 'ding', t: A(Math.min(1.6, d * 0.65)), v: 0.25}); }
  if (sh.k === 'icons') { CUES.push({s: 'pop2', t: sh.s + 0.1, v: 0.3}); if (sh.keep !== undefined && sh.keep < sh.n) CUES.push({s: 'impact', t: A(sh.dimAt), v: 0.4}); }
  if (sh.k === 'cards' || sh.k === 'flags') sh.items.forEach((_: unknown, j: number) => { const tt = A((sh.k === 'cards' ? 0.2 : sh.at0 ?? 0.2) + j * (sh.gap ?? (sh.k === 'cards' ? 0.45 : 0.35))); if (tt < sh.e) CUES.push({s: 'pop2', t: tt, v: 0.2}); });
  if (sh.k === 'title') CUES.push({s: 'whoosh_swipe', t: sh.s + 0.05, v: 0.3});
  if (sh.k === 'sat') CUES.push({s: 'whoosh_air', t: sh.s + 0.1, v: 0.35}, {s: 'pling', t: sh.s + d * 0.55, v: 0.3});
  if (sh.k === 'map') (sh.pins || []).forEach((p: {at?: number}) => CUES.push({s: 'pling', t: A(p.at ?? 0.3), v: 0.25}));
  if (sh.k === 'timeline') sh.items.forEach((_: unknown, j: number) => CUES.push({s: 'click', t: A((sh.at0 ?? 0.3) + j * (sh.gap ?? 0.45)), v: 0.35}));
  if (sh.k === 'bar') CUES.push({s: 'riser_energy', t: A(1.6), v: 0.2});
  if (ov.badge) CUES.push({s: ov.red ? 'impact_soft' : 'pop', t: sh.s + 0.3, v: 0.25});
  if (ov.stat) CUES.push({s: 'pop', t: sh.s + 0.3, v: 0.3}, {s: 'ding', t: sh.s + Math.min(1.7, Math.max(0.8, d * 0.6)), v: 0.2});
  if (ov.chapter) CUES.push({s: 'impact_soft', t: sh.s + 0.2, v: 0.4});
  if (sh.fx === 'shake') CUES.push({s: 'impact', t: sh.s + 0.05, v: 0.5});
  if (sh.fx === 'punch') CUES.push({s: 'impact_big', t: sh.s, v: 0.55}, {s: 'boom_low', t: sh.s, v: 0.5});
  if (sh.fx === 'leak') CUES.push({s: 'riser', t: sh.s, v: 0.22}, {s: 'impact_soft', t: sh.s + 0.05, v: 0.3});
  if (sh.k === 'img' && /welder|barrel|hull|grind|weld|sparks/.test(sh.src)) CUES.push({s: 'metal', t: sh.s + 0.15, v: 0.16});
  if (sh.k === 'clip' && sh.src !== 'honor' && sh.src !== 'paladin') CUES.push({s: 'tracks', t: sh.s, v: 0.13, len: d});
  if (sh.k === 'clip' && sh.src === 'paladin') CUES.push({s: 'cannon3', t: sh.s + 0.8, v: 0.22});
  if (/tank_fire|wheeled_fire|far_target|antidrone_gun/.test(sh.src || '')) CUES.push({s: 'cannon1', t: sh.s + 0.08, v: 0.25});
  if (/engine_bench|engine_smoke|engine_bay/.test(sh.src || '')) CUES.push({s: 'abrams', t: sh.s, v: 0.1, len: d});
  // soft whoosh on every ordinary cut
  if (i > 0 && !isFirst.has(i) && !sh.fx && sh.k !== 'title') CUES.push({s: i % 2 ? 'whoosh_swipe' : 'whoosh_air', t: sh.s, v: 0.1});
});
CUES.push({s: 'boom_low', t: 0.02, v: 0.3});
CUES.push({s: 'riser', t: SHOTS.filter((x) => x.sec === 3).slice(-1)[0].s + 0.5, v: 0.3});
CUES.push({s: 'impact_big', t: SHOTS.filter((x) => x.sec === 9 && x.k === 'title')[0].s + 0.1, v: 0.5});
// drop whooshes that land on top of another cue
const CUE2 = CUES.filter((c) => !(c.v <= 0.1 && /whoosh/.test(c.s) && CUES.some((o) => o !== c && o.v > 0.1 && Math.abs(o.t - c.t) < 0.25)));

const Sfx: React.FC<{c: Cue}> = ({c}) => (
  <Sequence from={Math.max(0, fr(c.t - (PEAK[c.s] ?? 0)))} durationInFrames={c.len ? Math.max(1, fr(c.len)) : undefined} layout="none">
    <Audio src={staticFile(['cannon1', 'cannon3', 'metal', 'tracks', 'abrams'].includes(c.s) ? `tank/sfx/${c.s}.wav` : `sfx/${c.s}.wav`)} volume={c.v} />
  </Sequence>
);

/* ---------------- music: one bed per section, ducked under the voice ---------------- */
const voice = SECS.map((s) => [s.a, s.a + s.d]);
// short "breath" of silence just before big numbers
const DIPS = SHOTS.filter((x) => x.k === 'counter' || x.fx === 'punch').map((x) => x.s);
const duckAt = (t: number) => {
  let dist = 99;
  for (const [a, b] of voice) dist = Math.min(dist, t < a ? a - t : t > b ? t - b : 0);
  let v = interpolate(dist, [0, 0.4], [0.16, 0.4], {extrapolateRight: 'clamp'});
  for (const x of DIPS) if (t > x - 0.5 && t < x + 0.1) v *= interpolate(t, [x - 0.5, x - 0.35, x - 0.05, x + 0.1], [1, 0.15, 0.15, 1], {extrapolateLeft: 'clamp', extrapolateRight: 'clamp'});
  return v;
};
const BEDS: {sec: number; f: string; off: number; gain: number}[] = [
  {sec: 1, f: 'pulse', off: 0, gain: 1}, {sec: 2, f: 'dark_n', off: 20, gain: 1}, {sec: 3, f: 'heroic', off: 0, gain: 0.9},
  {sec: 4, f: 'strings', off: 0, gain: 1}, {sec: 5, f: 'dark_n', off: 300, gain: 1}, {sec: 6, f: 'rumble', off: 0, gain: 1.1},
  {sec: 7, f: 'pulse', off: 40, gain: 1}, {sec: 8, f: 'heroic', off: 30, gain: 0.9}, {sec: 9, f: 'epicloop', off: 0, gain: 0.85},
];
const Bed: React.FC<{b: (typeof BEDS)[number]}> = ({b}) => {
  const sec = SECS.find((x) => x.i === b.sec)!;
  const next = SECS.find((x) => x.i === b.sec + 1);
  const start = Math.max(0, sec.a - 0.6);
  const end = next ? next.a + 0.9 : DATA.end;
  const len = end - start;
  return (
    <Sequence from={fr(start)} durationInFrames={fr(len)} layout="none">
      <Audio src={staticFile(`tank/music/${b.f}.mp3`)} loop trimBefore={fr(b.off)}
        volume={(f) => {
          const tl = f / FPS;
          const fade = interpolate(tl, [0, 1.0, len - 1.4, len], [0, 1, 1, 0], {extrapolateLeft: 'clamp', extrapolateRight: 'clamp'});
          const end2 = b.sec === 9 ? interpolate(start + tl, [DATA.end - 3, DATA.end], [1, 0], {extrapolateLeft: 'clamp', extrapolateRight: 'clamp'}) : 1;
          return duckAt(start + tl) * fade * end2 * b.gain;
        }} />
    </Sequence>
  );
};

/* ---------------- ambience: room tone of the place on screen ---------------- */
type Seg = {a: string; s: number; e: number};
const AMB: Seg[] = [];
SHOTS.forEach((sh) => {
  const a = sh.amb as string | null;
  if (!a) return;
  const last = AMB[AMB.length - 1];
  if (last && last.a === a && sh.s - last.e < 0.3) last.e = sh.e;
  else AMB.push({a, s: sh.s, e: sh.e});
});
const AMBV: Record<string, number> = {factory: 0.5, desert: 0.55, port: 0.5, room: 0.6};
const Amb: React.FC<{g: Seg; k: number}> = ({g, k}) => {
  const len = g.e - g.s + 0.4;
  return (
    <Sequence from={fr(Math.max(0, g.s - 0.2))} durationInFrames={fr(len)} layout="none">
      <Audio src={staticFile(`tank/amb/${g.a}.mp3`)} loop trimBefore={fr((k * 13.7) % 30)}
        volume={(f) => AMBV[g.a] * interpolate(f / FPS, [0, 0.4, len - 0.4, len], [0, 1, 1, 0], {extrapolateLeft: 'clamp', extrapolateRight: 'clamp'})} />
    </Sequence>
  );
};

export const Tank: React.FC = () => (
  <AbsoluteFill style={{background: '#000', fontFamily: 'Cairo, Almarai, sans-serif', color: '#fff', direction: 'rtl'}}>
    <AbsoluteFill style={{filter: 'contrast(1.05) saturate(1.06)'}}>
      {SHOTS.map((sh, i) => {
        let from = fr(sh.s);
        let to = fr(sh.e);
        let xf = XF;
        if (i === 0) xf = 0;
        if (isFirst.has(i)) { from += T / 2; xf = 0; }
        else if (i > 0) from -= XF;
        if (isLast.has(i)) to -= T / 2;
        if (to - from < 2) return null;
        return (
          <Sequence key={'s' + i} from={from} durationInFrames={to - from}>
            <FadeIn n={xf}>
              <ShotView shot={sh} at={from} />
            </FadeIn>
          </Sequence>
        );
      })}
      {firstIdx.map((i, j) => {
        const st = fr(SHOTS[i].s) - T / 2;
        return (
          <Sequence key={'t' + j} from={st} durationInFrames={T}>
            <TransitionSeries>
              <TransitionSeries.Sequence durationInFrames={T}><ShotView shot={SHOTS[i - 1]} at={st} /></TransitionSeries.Sequence>
              <TransitionSeries.Transition presentation={TRANS[j % TRANS.length]} timing={linearTiming({durationInFrames: T})} />
              <TransitionSeries.Sequence durationInFrames={T}><ShotView shot={SHOTS[i]} at={st} /></TransitionSeries.Sequence>
            </TransitionSeries>
          </Sequence>
        );
      })}
    </AbsoluteFill>
    <Vignette />
    <Grain opacity={0.06} />
    <Mark />
    {SECS.map((s) => (
      <Sequence key={'v' + s.i} from={fr(s.a)} layout="none">
        <Audio src={staticFile(`tank/voice_n/s${s.i}.wav`)} volume={1} />
      </Sequence>
    ))}
    {BEDS.map((b) => <Bed key={'m' + b.sec} b={b} />)}
    {AMB.map((g, k) => <Amb key={'a' + k} g={g} k={k} />)}
    {CUE2.map((c, k) => <Sfx key={'x' + k} c={c} />)}
  </AbsoluteFill>
);
