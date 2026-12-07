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
import {ShotView, Shot, FPS} from './shots';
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
SHOTS.forEach((sh) => {
  const d = sh.e - sh.s;
  if (sh.k === 'counter') { CUES.push({s: 'pop', t: sh.s + 0.15, v: 0.35}); if (d > 1.8) CUES.push({s: 'ding', t: sh.s + 1.65, v: 0.28}); }
  if (sh.k === 'icons') { CUES.push({s: 'pop2', t: sh.s + 0.1, v: 0.3}); if (sh.keep !== undefined) CUES.push({s: 'impact', t: sh.s + sh.dimAt, v: 0.45}); }
  if (sh.k === 'cards' || sh.k === 'flags') sh.items.forEach((_: unknown, j: number) => { const tt = sh.s + 0.2 + j * (sh.gap ?? 0.35); if (tt < sh.e) CUES.push({s: 'pop2', t: tt, v: 0.22}); });
  if (sh.k === 'title') CUES.push({s: 'whoosh_swipe', t: sh.s + 0.05, v: 0.3});
  if (sh.k === 'sat') CUES.push({s: 'whoosh_air', t: sh.s + 0.1, v: 0.35}, {s: 'pling', t: sh.s + (sh.e - sh.s) * 0.55, v: 0.3});
  if (sh.k === 'map') (sh.pins || []).forEach((p: {at?: number}) => CUES.push({s: 'pling', t: sh.s + (p.at ?? 0.3), v: 0.25}));
  if (sh.k === 'timeline') sh.items.forEach((_: unknown, j: number) => CUES.push({s: 'click', t: sh.s + 0.3 + j * 0.45, v: 0.35}));
  if (sh.ov && sh.ov.badge) CUES.push({s: sh.ov.red ? 'impact_soft' : 'pop', t: sh.s + 0.3, v: 0.25});
  if (sh.ov && sh.ov.stat) CUES.push({s: 'pop', t: sh.s + 0.3, v: 0.3}, {s: 'ding', t: sh.s + 1.7, v: 0.22});
  if (sh.k === 'img' && /welder|barrel|factory_line|armor/.test(sh.src)) CUES.push({s: 'metal', t: sh.s + 0.15, v: 0.18});
});
// hand-placed accents
CUES.push({s: 'boom_low', t: 0.02, v: 0.5});
CUES.push({s: 'impact_big', t: SHOTS.find((x) => x.k === 'img' && x.src === 'hangar_reveal.jpg' && x.sec === 1 && x.dim)!.s, v: 0.6});
CUES.push({s: 'abrams', t: SHOTS.find((x) => x.src === 'dv_9709624.jpg')!.s, v: 0.18, len: 6});
CUES.push({s: 'cannon3', t: SHOTS.find((x) => x.src === 'dv_9709624.jpg')!.s + 3.2, v: 0.25});
CUES.push({s: 'riser', t: SHOTS.filter((x) => x.sec === 3).slice(-1)[0].s + 0.5, v: 0.3});
CUES.push({s: 'impact_big', t: SHOTS.filter((x) => x.sec === 9 && x.k === 'title')[0].s + 0.1, v: 0.5});

const Sfx: React.FC<{c: Cue}> = ({c}) => (
  <Sequence from={Math.max(0, fr(c.t - (PEAK[c.s] ?? 0)))} durationInFrames={c.len ? fr(c.len) : undefined} layout="none">
    <Audio src={staticFile(['cannon1', 'cannon3', 'metal', 'tracks', 'abrams'].includes(c.s) ? `tank/sfx/${c.s}.wav` : `sfx/${c.s}.wav`)} volume={c.v} />
  </Sequence>
);

const voice = SECS.map((s) => [s.a, s.a + s.d]);
const musicVol = (f: number) => {
  const t = f / FPS;
  let dist = 99;
  for (const [a, b] of voice) dist = Math.min(dist, t < a ? a - t : t > b ? t - b : 0);
  const duck = interpolate(dist, [0, 0.4], [0.13, 0.32], {extrapolateRight: 'clamp'});
  const fade = interpolate(t, [0, 1.5, DATA.end - 3, DATA.end], [0, 1, 1, 0], {extrapolateLeft: 'clamp', extrapolateRight: 'clamp'});
  return duck * fade;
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
        <Audio src={staticFile(`tank/voice/s${s.i}.wav`)} volume={1} />
      </Sequence>
    ))}
    <Audio src={staticFile('tank/music/dark.mp3')} volume={musicVol} trimBefore={fr(20)} />
    {CUES.map((c, k) => <Sfx key={'x' + k} c={c} />)}
  </AbsoluteFill>
);
