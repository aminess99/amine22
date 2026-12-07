import React from 'react';
import {AbsoluteFill, Html5Audio as Audio, Sequence, staticFile, interpolate} from 'remotion';
import {loadFont} from '@remotion/fonts';
import {TransitionSeries, linearTiming, TransitionPresentation} from '@remotion/transitions';
import {crossZoom} from '@remotion/transitions/cross-zoom';
import {crosswarp} from '@remotion/transitions/crosswarp';
import {pushCut} from '@remotion/transitions/push-cut';
import {filmBurn} from '@remotion/transitions/film-burn';
import {zoomBlur} from '@remotion/transitions/zoom-blur';
import {blurSlide} from '@remotion/transitions/blur-slide';
import {TL, FPS, B, TR, fr, TOTAL} from './util';
import {Grain, Vignette, Mark} from './parts';
import {S1, S2, S3, S4, S5, S6, S7, S8, S9, CTA_TYPE} from './Scenes';

loadFont({family: 'Cairo', url: staticFile('fonts/Cairo.ttf'), weight: '200 1000'});
loadFont({family: 'Almarai', url: staticFile('fonts/Almarai.ttf')});

const SCENES = [S1, S2, S3, S4, S5, S6, S7, S8, S9];
// eslint-disable-next-line @typescript-eslint/no-explicit-any
const TRANS: TransitionPresentation<any>[] = [
  crossZoom({}),
  crosswarp({}),
  pushCut({flashColor: '#ffffff', flashOpacity: 0.7}),
  filmBurn({seed: 7}),
  zoomBlur({}),
  blurSlide({direction: 'from-right'}),
  crossZoom({}),
  blurSlide({direction: 'from-bottom'}),
];

/* ---------------- sound design ---------------- */
// peak offset (s) inside each file, so the loudest moment lands on the cue
const PEAK: Record<string, number> = {
  whoosh_deep: 0.49, whoosh_fast: 0.25, whoosh_swipe: 0.06, whoosh_k: 0.21, whoosh_air: 0.07,
  impact: 0.38, impact_big: 0.22, impact_soft: 0.15, boom_low: 0, riser: 1.98, riser_energy: 0.82,
  ding: 0.07, pling: 0.08, pop: 0.04, pop2: 0.09, click: 0.17, typing: 0,
};
type Cue = {s: string; t: number; v: number; len?: number; trim?: number};
const S = TL.scenes;
const A = (i: number) => S[i].a;
const CUES: Cue[] = [
  {s: 'boom_low', t: 0.02, v: 0.5},
  {s: 'whoosh_deep', t: TL.sw, v: 0.55},
  {s: 'impact_big', t: TL.punch, v: 0.7},
  // scene transitions
  {s: 'whoosh_deep', t: B[1], v: 0.55},
  {s: 'whoosh_fast', t: B[2], v: 0.6},
  {s: 'whoosh_swipe', t: B[3], v: 0.5}, {s: 'impact_soft', t: B[3], v: 0.22},
  {s: 'whoosh_k', t: B[4], v: 0.55},
  {s: 'whoosh_deep', t: B[5], v: 0.5},
  {s: 'whoosh_air', t: B[6], v: 0.5},
  {s: 'whoosh_deep', t: B[7], v: 0.5},
  {s: 'whoosh_fast', t: B[8], v: 0.55},
  // stat cards (pop in, ding when the counter lands) + lower thirds
  ...[1, 2, 6].flatMap((i) => [
    {s: 'pop', t: A(i) + 0.5, v: 0.45},
    {s: 'ding', t: A(i) + 1.9, v: 0.3},
    {s: 'pop2', t: A(i) + 0.27, v: 0.22},
  ]),
  // S4 route
  {s: 'pop2', t: A(3) + 0.27, v: 0.22},
  {s: 'pop', t: A(3) + 0.32, v: 0.4},
  {s: 'whoosh_fast', t: A(3) + 1.4, v: 0.25},
  {s: 'ding', t: A(3) + 2.35, v: 0.3},
  // S5
  {s: 'pop2', t: A(4) + 0.27, v: 0.25},
  // S6 donut
  {s: 'pop', t: A(5) + 0.25, v: 0.4},
  {s: 'riser', t: A(5) + 2.4, v: 0.3},
  {s: 'ding', t: A(5) + 2.42, v: 0.35},
  // S8
  {s: 'impact', t: A(7) + 0.35, v: 0.55},
  {s: 'pop2', t: TL.q8 + 0.05, v: 0.35}, {s: 'impact_soft', t: TL.q8 + 0.05, v: 0.25},
  // S9 CTA
  {s: 'pop', t: A(8) + 0.12, v: 0.4},
  {s: 'typing', t: A(8) + CTA_TYPE.start, v: 0.45, trim: 0.15, len: CTA_TYPE.dur + 0.1},
  ...[0, 1, 2, 3].map((k) => ({s: 'click', t: A(8) + 1.45 + k * 0.22, v: 0.5})),
  {s: 'pling', t: A(8) + 1.45 + 3 * 0.22 + 0.12, v: 0.3},
];

const Sfx: React.FC<{c: Cue}> = ({c}) => {
  const start = fr(c.t - PEAK[c.s]);
  return (
    <Sequence from={Math.max(0, start)} durationInFrames={c.len ? fr(c.len) : undefined} layout="none">
      <Audio src={staticFile(`sfx/${c.s}.wav`)} volume={c.v} trimBefore={c.trim ? fr(c.trim) : undefined} />
    </Sequence>
  );
};

// music ducks under the narration
const voiceIntervals = S.map((s) => [s.a, s.a + s.d]);
const musicVol = (f: number) => {
  const t = f / FPS;
  let dist = 99;
  for (const [a, b] of voiceIntervals) dist = Math.min(dist, t < a ? a - t : t > b ? t - b : 0);
  const duck = interpolate(dist, [0, 0.35], [0.12, 0.3], {extrapolateRight: 'clamp'});
  const fade = interpolate(t, [0, 0.8, TL.end - 1.4, TL.end], [0, 1, 1, 0], {extrapolateLeft: 'clamp', extrapolateRight: 'clamp'});
  return duck * fade;
};

export const Eco: React.FC = () => {
  return (
    <AbsoluteFill style={{background: '#000', fontFamily: 'Cairo, Almarai, sans-serif', color: '#fff', direction: 'rtl'}}>
      <AbsoluteFill style={{filter: 'contrast(1.06) saturate(1.08)'}}>
        {/* plain scene bodies (fast) */}
        {SCENES.map((Comp, i) => {
          const from = i === 0 ? 0 : fr(B[i]) + TR[i - 1] / 2;
          const to = i === 8 ? TOTAL : fr(B[i + 1]) - TR[i] / 2;
          return (
            <Sequence key={'s' + i} from={from} durationInFrames={to - from}>
              <Comp at={from} />
            </Sequence>
          );
        })}
        {/* shader transitions, mounted only for their own few frames */}
        {TRANS.map((pres, j) => {
          const T = TR[j];
          const st = fr(B[j + 1]) - T / 2;
          const A1 = SCENES[j], B1 = SCENES[j + 1];
          return (
            <Sequence key={'t' + j} from={st} durationInFrames={T}>
              <TransitionSeries>
                <TransitionSeries.Sequence durationInFrames={T}><A1 at={st} /></TransitionSeries.Sequence>
                <TransitionSeries.Transition presentation={pres} timing={linearTiming({durationInFrames: T})} />
                <TransitionSeries.Sequence durationInFrames={T}><B1 at={st} /></TransitionSeries.Sequence>
              </TransitionSeries>
            </Sequence>
          );
        })}
      </AbsoluteFill>
      <Vignette />
      <Grain />
      <Mark />
      {/* narration */}
      {S.map((s, i) => (
        <Sequence key={'v' + i} from={fr(s.a)} layout="none">
          <Audio src={staticFile(`voice/s${i + 1}.wav`)} volume={1} />
        </Sequence>
      ))}
      <Audio src={staticFile('music/corp.wav')} volume={musicVol} trimAfter={TOTAL + 10} />
      {CUES.map((c, k) => (
        <Sfx key={'x' + k} c={c} />
      ))}
    </AbsoluteFill>
  );
};
export const ECO_FRAMES = TOTAL;
export {B};
