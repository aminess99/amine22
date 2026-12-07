import React from 'react';
import {AbsoluteFill, Img, staticFile, useCurrentFrame, useVideoConfig} from 'remotion';
import {C, cl, eo, eio, back, lin, FPS} from './util';

export const useV = () => {
  const {width, height} = useVideoConfig();
  return height > width;
};
// absolute time in seconds inside a scene that starts at absolute frame `from`
export const useT = (from: number) => (useCurrentFrame() + from) / FPS;

/* ---------- Ken Burns photo ---------- */
export const Photo: React.FC<{
  src: string; t: number; t0: number; t1: number;
  cam: [number, number, number, number, number, number];
  pos?: string; posV?: string; style?: React.CSSProperties;
}> = ({src, t, t0, t1, cam, pos = '50% 50%', posV, style}) => {
  const v = useV();
  const k = eio(lin(t, t0, t1));
  const s = cam[0] + (cam[1] - cam[0]) * k;
  const x = cam[2] + (cam[3] - cam[2]) * k;
  const y = cam[4] + (cam[5] - cam[4]) * k;
  return (
    <AbsoluteFill style={{overflow: 'hidden'}}>
      <Img
        src={staticFile('img/' + src)}
        style={{
          position: 'absolute', left: '-4%', top: '-4%', width: '108%', height: '108%',
          objectFit: 'cover', objectPosition: v && posV ? posV : pos,
          transform: `translate(${x}%,${y}%) scale(${s})`, ...style,
        }}
      />
    </AbsoluteFill>
  );
};

export const Shade: React.FC<{strong?: boolean}> = ({strong}) => (
  <AbsoluteFill
    style={{
      background: strong
        ? 'rgba(0,10,30,.38)'
        : 'linear-gradient(0deg,rgba(0,10,25,.75) 0%,rgba(0,10,25,.18) 40%,rgba(0,0,0,0) 62%)',
    }}
  />
);

export const NavyBg: React.FC<{opacity?: number}> = ({opacity = 1}) => (
  <AbsoluteFill style={{opacity}}>
    <AbsoluteFill style={{background: `radial-gradient(ellipse at 50% 40%,#032550 0%,${C.navy} 45%,${C.navy2} 100%)`}} />
    <AbsoluteFill
      style={{
        backgroundImage:
          'linear-gradient(rgba(48,168,216,.07) 1px,transparent 1px),linear-gradient(90deg,rgba(48,168,216,.07) 1px,transparent 1px)',
        backgroundSize: '80px 80px',
      }}
    />
  </AbsoluteFill>
);

/* ---------- Lower third ---------- */
export const LowerThird: React.FC<{t: number; tin: number; tout: number; title: string; sub: string}> = ({
  t, tin, tout, title, sub,
}) => {
  const v = useV();
  const p = eo(lin(t, tin, tin + 0.6));
  const out = lin(t, tout - 0.35, tout - 0.1);
  const lp = lin(t, tin + 0.15, tin + 0.7);
  return (
    <div
      style={{
        position: 'absolute', display: 'flex', flexDirection: 'row', alignItems: 'stretch', direction: 'ltr',
        ...(v ? {left: 0, right: 0, margin: '0 auto', width: 'max-content', bottom: 520} : {right: 90, bottom: 110}),
        opacity: cl(p * 2) * (1 - out), transform: `translateX(${(1 - p) * -50}px)`,
      }}
    >
      <div
        style={{
          background: 'rgba(1,20,43,.84)', padding: '18px 30px 20px', borderRadius: '6px 0 0 6px',
          clipPath: `inset(0 0 0 ${(1 - p) * 100}%)`, direction: 'rtl', textAlign: 'right',
        }}
      >
        <div style={{fontSize: v ? 58 : 52, fontWeight: 700, lineHeight: 1.25, whiteSpace: 'nowrap'}}>{title}</div>
        <div style={{fontFamily: 'Almarai', fontSize: v ? 30 : 28, color: C.lime, marginTop: 4, whiteSpace: 'nowrap', opacity: lp}}>
          {sub}
        </div>
      </div>
      <div style={{width: 10, background: C.lime, borderRadius: 3, transform: `scaleY(${eo(lin(t, tin, tin + 0.35))})`}} />
    </div>
  );
};

/* ---------- Stat card with counter ---------- */
const fmt = (v: number, f: string) => (f === 'int' ? Math.round(v).toLocaleString('en-US') : v.toFixed(+f));
export const StatCard: React.FC<{
  t: number; tin: number; tout: number; pill: string; to: number; f: string; pre?: string; label: string;
}> = ({t, tin, tout, pill, to, f, pre = '', label}) => {
  const v = useV();
  const p = lin(t, tin, tin + 0.55);
  const cnt = eo(lin(t, tin + 0.05, tin + 1.45));
  const done = lin(t, tin + 1.45, tin + 1.7);
  const out = lin(t, tout - 0.4, tout - 0.15);
  return (
    <div
      style={{
        position: 'absolute', ...(v ? {left: 0, right: 0, margin: '0 auto', width: 'max-content', top: 300} : {left: 110, top: 120}),
        background: 'rgba(1,25,55,.86)', border: `2px solid rgba(180,227,20,${0.35 + 0.5 * Math.sin(Math.PI * done)})`,
        borderRadius: 22, padding: '34px 54px 36px', textAlign: 'center', boxShadow: '0 30px 80px rgba(0,0,0,.45)',
        opacity: cl(p * 2.2) * (1 - out), transform: `scale(${0.6 + 0.4 * back(p)})`,
      }}
    >
      <div style={{display: 'inline-block', background: C.lime, color: '#06203a', fontSize: 24, fontWeight: 700, padding: '4px 20px', borderRadius: 30, marginBottom: 8}}>
        {pill}
      </div>
      <div
        style={{
          fontSize: v ? 132 : 124, fontWeight: 700, color: C.lime, lineHeight: 1.15, direction: 'ltr',
          transform: `scale(${1 + 0.06 * Math.sin(Math.PI * done)})`,
        }}
      >
        {pre + fmt(to * cnt, f)}
      </div>
      <div style={{fontSize: 36, fontWeight: 700, marginTop: 2}}>{label}</div>
    </div>
  );
};

/* ---------- Hook captions ---------- */
export const Caption: React.FC<{t: number; tin: number; tout: number; children: React.ReactNode}> = ({t, tin, tout, children}) => {
  const v = useV();
  const p = lin(t, tin, tin + 0.4);
  const o = lin(t, tout - 0.2, tout);
  return (
    <div
      style={{
        position: 'absolute', left: 0, right: 0, bottom: v ? 560 : 150, textAlign: 'center', fontWeight: 700,
        fontSize: v ? 76 : 66, textShadow: '0 4px 24px rgba(0,0,0,.75)', opacity: p * (1 - o),
        transform: `translateY(${(1 - eo(p)) * 30}px)`,
      }}
    >
      <span style={{display: 'block', margin: '0 auto 18px', width: 90 * eo(p), height: 8, borderRadius: 4, background: C.lime}} />
      {children}
    </div>
  );
};

/* ---------- global overlays ---------- */
export const Grain: React.FC<{opacity?: number}> = ({opacity = 0.08}) => {
  const f = useCurrentFrame();
  const {width, height} = useVideoConfig();
  return (
    <AbsoluteFill style={{opacity, mixBlendMode: 'overlay', pointerEvents: 'none'}}>
      <svg width={width} height={height}>
        <filter id={`g${f}`}>
          <feTurbulence type="fractalNoise" baseFrequency="0.85" numOctaves={2} seed={f % 97} stitchTiles="stitch" />
          <feColorMatrix type="saturate" values="0" />
        </filter>
        <rect width="100%" height="100%" filter={`url(#g${f})`} />
      </svg>
    </AbsoluteFill>
  );
};

export const Vignette: React.FC = () => (
  <AbsoluteFill style={{background: 'radial-gradient(ellipse at center,rgba(0,0,0,0) 55%,rgba(0,0,0,.42) 100%)', pointerEvents: 'none'}} />
);

export const Mark: React.FC = () => {
  const v = useV();
  return (
    <div
      style={{
        position: 'absolute', top: v ? 70 : 44, left: v ? 60 : 54, width: 54, height: 54, borderRadius: '50%',
        border: `5px solid ${C.lime}`, opacity: 0.9, display: 'flex', alignItems: 'center', justifyContent: 'center',
      }}
    >
      <div style={{width: 24, height: 24, borderRadius: '50%', background: C.blue}} />
    </div>
  );
};
