import React from 'react';
import {AbsoluteFill, Img, OffthreadVideo, staticFile, useCurrentFrame} from 'remotion';
import {C, cl, eo, eio, lin, back} from '../eco/util';
import {Icons, Counter, Cards, Timeline, Bar, Title, Compare, Flags, BgCtx} from './mg';
import META from './satmeta.json';

export const FPS = 30;
// eslint-disable-next-line @typescript-eslint/no-explicit-any
export type Shot = {s: number; e: number; k: string; [key: string]: any};

const GOLD = C.lime;

/* ---------- photo with Ken Burns ---------- */
const Photo: React.FC<{src: string; t: number; d: number; cam?: number[]; pos?: string; dim?: number}> = ({src, t, d, cam = [1.06, 1.16, 0, 0, 0, 0], pos = '50% 50%', dim = 0}) => {
  const k = eio(lin(t, 0, Math.max(d, 0.1)));
  const s = cam[0] + (cam[1] - cam[0]) * k;
  const x = cam[2] + (cam[3] - cam[2]) * k;
  const y = cam[4] + (cam[5] - cam[4]) * k;
  return (
    <AbsoluteFill style={{overflow: 'hidden', background: '#000'}}>
      <Img
        src={staticFile('tank/img/' + src)}
        style={{position: 'absolute', inset: 0, width: '100%', height: '100%', objectFit: 'cover', objectPosition: pos, transform: `translate(${x}%,${y}%) scale(${s})`, filter: dim ? `brightness(${1 - dim})` : undefined}}
      />
    </AbsoluteFill>
  );
};

/* ---------- satellite still map with pins / lines / boxes ---------- */
type Pin = {p: string; l?: string; at?: number; big?: boolean};
const MapShot: React.FC<{t: number; ta?: number; d: number; map: string; cam: number[]; pins?: Pin[]; lines?: [string, string, number][]; dark?: number}> = ({t, ta, d, map, cam, pins = [], lines = [], dark = 0.15}) => {
  const tp = ta ?? t;
  // eslint-disable-next-line @typescript-eslint/no-explicit-any
  const m = (META as any)[map];
  const k = eio(lin(t, 0, Math.max(d, 0.1)));
  const zoom = cam[0] + (cam[1] - cam[0]) * k;
  const fx = cam[2] + (cam[3] - cam[2]) * k;
  const fy = cam[4] + (cam[5] - cam[4]) * k;
  const s = Math.max(1920 / m.w, 1080 / m.h) * zoom;
  const left = Math.min(0, Math.max(1920 - m.w * s, 960 - fx * m.w * s));
  const top = Math.min(0, Math.max(1080 - m.h * s, 540 - fy * m.h * s));
  const P = (name: string) => [left + m.pts[name][0] * m.w * s, top + m.pts[name][1] * m.h * s];
  const tilt = 16 - 8 * k;
  return (
    <AbsoluteFill style={{overflow: 'hidden', background: '#000'}}>
     <AbsoluteFill style={{transform: `perspective(1600px) rotateX(${tilt}deg) scale(1.16)`, transformOrigin: '50% 60%'}}>
      <Img src={staticFile(`tank/sat/${map}.jpg`)} style={{position: 'absolute', left, top, width: m.w * s, height: m.h * s, filter: `brightness(${1 - dark}) saturate(1.1)`}} />
      <svg width={1920} height={1080} style={{position: 'absolute', inset: 0}}>
        {lines.map(([a, b, at], i) => {
          const [x1, y1] = P(a);
          const [x2, y2] = P(b);
          const p = eo(lin(tp, at, at + 1.2));
          const mx = (x1 + x2) / 2;
          const my = Math.min(y1, y2) - Math.hypot(x2 - x1, y2 - y1) * 0.25;
          const len = Math.hypot(x2 - x1, y2 - y1) * 1.25;
          return (
            <path key={i} d={`M${x1},${y1} Q${mx},${my} ${x2},${y2}`} fill="none" stroke={GOLD} strokeWidth={6} strokeLinecap="round" strokeDasharray={len} strokeDashoffset={len * (1 - p)} style={{filter: 'drop-shadow(0 0 8px rgba(245,184,0,.8))'}} />
          );
        })}
      </svg>
      {pins.map((pin, i) => {
        const [x, y] = P(pin.p);
        const at = pin.at ?? 0.3 + i * 0.4;
        const p = lin(tp, at, at + 0.45);
        const pulse = Math.max(0, tp - at) % 1.4;
        return (
          <div key={i} style={{position: 'absolute', left: x, top: y, opacity: cl(p * 2)}}>
            <div style={{position: 'absolute', left: -60 * lin(pulse, 0, 1.4), top: -60 * lin(pulse, 0, 1.4), width: 120 * lin(pulse, 0, 1.4), height: 120 * lin(pulse, 0, 1.4), borderRadius: '50%', border: `4px solid ${GOLD}`, opacity: 1 - lin(pulse, 0, 1.4)}} />
            <div style={{position: 'absolute', left: -14, top: -14, width: 28, height: 28, borderRadius: 14, background: GOLD, border: '4px solid #fff', transform: `scale(${back(p)})`, boxShadow: '0 0 20px rgba(0,0,0,.6)'}} />
            {pin.l ? (
              <div style={{position: 'absolute', left: 0, top: 26, transform: 'translateX(-50%)', whiteSpace: 'nowrap', background: 'rgba(10,24,48,.9)', color: '#fff', fontSize: pin.big ? 50 : 38, fontWeight: 800, padding: '6px 22px', borderRadius: 12, borderBottom: `4px solid ${GOLD}`}}>
                {pin.l}
              </div>
            ) : null}
          </div>
        );
      })}
     </AbsoluteFill>
      <AbsoluteFill style={{background: 'linear-gradient(180deg,rgba(0,0,0,.45) 0%,rgba(0,0,0,0) 22%)'}} />
      <div style={{position: 'absolute', right: 24, bottom: 14, fontSize: 18, color: 'rgba(255,255,255,.75)', fontFamily: 'sans-serif', direction: 'ltr'}}>Imagery: Esri, Maxar, Earthstar Geographics</div>
    </AbsoluteFill>
  );
};

/* ---------- satellite zoom clip (pre-rendered) with centre pin ---------- */
const SatZoom: React.FC<{t: number; d: number; src: string; len: number; l: string}> = ({t, d, src, len, l}) => {
  const rate = len / Math.max(d - 0.6, 0.5);
  const p = lin(t, d * 0.55, d * 0.55 + 0.45);
  const pulse = t % 1.4;
  return (
    <AbsoluteFill style={{background: '#000'}}>
      <OffthreadVideo src={staticFile(`tank/sat/${src}.mp4`)} playbackRate={Math.min(Math.max(rate, 0.5), 2)} muted style={{width: '100%', height: '100%'}} />
      <div style={{position: 'absolute', left: 960, top: 540, opacity: cl(p * 2)}}>
        <div style={{position: 'absolute', left: -70 * lin(pulse, 0, 1.4), top: -70 * lin(pulse, 0, 1.4), width: 140 * lin(pulse, 0, 1.4), height: 140 * lin(pulse, 0, 1.4), borderRadius: '50%', border: `5px solid ${GOLD}`, opacity: 1 - lin(pulse, 0, 1.4)}} />
        <div style={{position: 'absolute', left: -18, top: -18, width: 36, height: 36, borderRadius: 18, background: GOLD, border: '5px solid #fff', transform: `scale(${back(p)})`}} />
        <div style={{position: 'absolute', left: 0, top: 36, transform: 'translateX(-50%)', whiteSpace: 'nowrap', background: 'rgba(10,24,48,.92)', color: GOLD, fontSize: 64, fontWeight: 900, padding: '4px 30px', borderRadius: 14}}>{l}</div>
      </div>
      <div style={{position: 'absolute', right: 24, bottom: 14, fontSize: 18, color: 'rgba(255,255,255,.75)', fontFamily: 'sans-serif', direction: 'ltr'}}>Imagery: Esri, Maxar, Earthstar Geographics</div>
    </AbsoluteFill>
  );
};

/* ---------- real footage ---------- */
const Clip: React.FC<{src: string; from?: number; t: number; d: number; t0: number}> = ({src, from = 0, t, d, t0}) => {
  const s = 1.02 + 0.04 * eio(lin(t, 0, Math.max(d, 0.1)));
  return (
    <AbsoluteFill style={{background: '#000', overflow: 'hidden'}}>
      <OffthreadVideo src={staticFile(`tank/clip/${src}.mp4`)} startFrom={Math.round((from + Math.max(0, t0)) * FPS)} muted style={{width: '100%', height: '100%', objectFit: 'cover', transform: `scale(${s})`}} />
    </AbsoluteFill>
  );
};

/* ---------- overlays ---------- */
export const Badge: React.FC<{t: number; text: string; red?: boolean}> = ({t, text, red}) => {
  const p = lin(t, 0.3, 0.7);
  return (
    <div style={{position: 'absolute', top: 60, right: 70, background: red ? '#C0392B' : 'rgba(10,24,48,.9)', color: red ? '#fff' : GOLD, border: `3px solid ${red ? '#fff' : GOLD}`, fontSize: 40, fontWeight: 900, padding: '8px 28px', borderRadius: 14, transform: `scale(${back(p)}) rotate(${red ? -4 : 0}deg)`, opacity: cl(p * 2)}}>
      {text}
    </div>
  );
};

export const Lower: React.FC<{t: number; d: number; h: string; s?: string}> = ({t, d, h, s}) => {
  const p = eo(lin(t, 0.1, 0.1 + Math.min(0.6, d * 0.35)));
  const out = lin(t, d - Math.min(0.4, d * 0.15), d - 0.05);
  return (
    <div style={{position: 'absolute', right: 90, bottom: 110, display: 'flex', direction: 'ltr', opacity: cl(p * 2) * (1 - out), transform: `translateX(${(1 - p) * -40}px)`}}>
      <div style={{background: 'rgba(10,24,48,.88)', padding: '16px 32px 18px', borderRadius: '8px 0 0 8px', direction: 'rtl', textAlign: 'right', clipPath: `inset(0 0 0 ${(1 - p) * 100}%)`}}>
        <div style={{fontSize: 54, fontWeight: 900, color: '#fff', whiteSpace: 'nowrap'}}>{h}</div>
        {s ? <div style={{fontFamily: 'Almarai', fontSize: 30, color: GOLD, whiteSpace: 'nowrap', marginTop: 4}}>{s}</div> : null}
      </div>
      <div style={{width: 12, background: GOLD, borderRadius: 3}} />
    </div>
  );
};

export const Stat: React.FC<{t: number; d: number; to: number; f?: string; pre?: string; suf?: string; l: string}> = ({t, d, to, f = 'int', pre = '', suf = '', l}) => {
  const p = lin(t, 0.3, 0.8);
  const c = eo(lin(t, 0.35, Math.min(1.7, Math.max(0.8, d * 0.6))));
  const out = lin(t, d - 0.4, d - 0.15);
  const v = f === 'int' ? Math.round(to * c).toLocaleString('en-US') : (to * c).toFixed(+f);
  return (
    <div style={{position: 'absolute', left: 100, top: 170, background: 'rgba(10,24,48,.88)', border: `3px solid ${GOLD}`, borderRadius: 24, padding: '26px 50px 30px', textAlign: 'center', opacity: cl(p * 2) * (1 - out), transform: `scale(${0.6 + 0.4 * back(p)})`, boxShadow: '0 30px 80px rgba(0,0,0,.45)'}}>
      <div style={{fontSize: 120, fontWeight: 900, color: GOLD, direction: 'ltr', lineHeight: 1.1}}>{pre + v + suf}</div>
      <div style={{fontSize: 40, fontWeight: 800, color: '#fff'}}>{l}</div>
    </div>
  );
};

export const Cap: React.FC<{t: number; d: number; text: string}> = ({t, d, text}) => {
  const p = lin(t, 0.15, 0.55);
  const out = lin(t, d - 0.3, d - 0.05);
  return (
    <div style={{position: 'absolute', left: 0, right: 0, bottom: 120, textAlign: 'center', opacity: p * (1 - out), transform: `translateY(${(1 - eo(p)) * 24}px)`}}>
      <span style={{display: 'inline-block', background: 'rgba(10,24,48,.82)', color: '#fff', fontSize: 64, fontWeight: 900, padding: '10px 40px', borderRadius: 16, borderBottom: `6px solid ${GOLD}`}}>{text}</span>
    </div>
  );
};

/* ---------- chapter card (top centre) ---------- */
const Chapter: React.FC<{t: number; d: number; n: string; l: string}> = ({t, d, n, l}) => {
  const p = eo(lin(t, 0.15, 0.65));
  const out = lin(t, Math.min(2.7, d - 0.5), Math.min(3.1, d - 0.12));
  return (
    <div style={{position: 'absolute', top: 70, left: 0, right: 0, display: 'flex', justifyContent: 'center', opacity: cl(p * 1.5) * (1 - out)}}>
      <div style={{display: 'flex', alignItems: 'center', gap: 26, background: 'rgba(10,24,48,.9)', padding: '14px 40px 16px', borderRadius: 18, borderBottom: `6px solid ${GOLD}`, transform: `translateY(${(1 - p) * -40}px)`, boxShadow: '0 20px 60px rgba(0,0,0,.45)'}}>
        <div style={{fontSize: 40, fontWeight: 700, color: 'rgba(255,255,255,.7)'}}>الفصل</div>
        <div style={{fontSize: 74, fontWeight: 900, color: GOLD, direction: 'ltr', lineHeight: 1}}>{n}</div>
        <div style={{width: 4, height: 64, background: 'rgba(255,255,255,.3)'}} />
        <div style={{fontSize: 62, fontWeight: 900, color: '#fff', clipPath: `inset(0 0 0 ${(1 - eo(lin(t, 0.4, 1.0))) * 100}%)`}}>{l}</div>
      </div>
    </div>
  );
};

/* ---------- light leak sweep ---------- */
const Leak: React.FC<{t: number}> = ({t}) => {
  const p = lin(t, 0, 1.4);
  const o = Math.sin(Math.PI * p) * 0.75;
  return (
    <AbsoluteFill style={{mixBlendMode: 'screen', opacity: o, background: `radial-gradient(ellipse 60% 90% at ${-20 + 140 * p}% 40%, rgba(255,190,90,.95) 0%, rgba(255,120,40,.5) 35%, rgba(0,0,0,0) 70%)`}} />
  );
};

/* ---------- timing: how long each animation needs, and how much to speed it up to fit the shot ---------- */
// eslint-disable-next-line @typescript-eslint/no-explicit-any
export const animNeed = (shot: any): number => {
  const d = shot.e - shot.s;
  const k = shot.k;
  let need = 0;
  if (k === 'counter') need = Math.min(1.6, Math.max(0.6, d * 0.65)) + 0.3 + (shot.sub ? 0.9 : 0.5);
  if (k === 'icons') { need = 1.45; if (shot.keep !== undefined && shot.keep < shot.n) need = Math.max(need, (shot.dimAt ?? 99) + 1.0); }
  if (k === 'cards') need = 0.2 + (shot.items.length - 1) * (shot.gap ?? 0.45) + 0.5;
  if (k === 'flags') need = (shot.at0 ?? 0.2) + (shot.items.length - 1) * (shot.gap ?? 0.35) + 0.5;
  if (k === 'timeline') need = (shot.at0 ?? 0.3) + (shot.items.length - 1) * (shot.gap ?? 0.45) + 0.4;
  if (k === 'bar') need = shot.goal ? 2.9 : 1.6;
  if (k === 'compare') need = 1.3 + (Math.max(shot.a.rows.length, shot.b.rows.length) - 1) * 0.35;
  if (k === 'title') need = 1.0;
  if (k === 'map') {
    (shot.pins || []).forEach((p: {at?: number}, i: number) => { need = Math.max(need, (p.at ?? 0.3 + i * 0.4) + 0.45); });
    (shot.lines || []).forEach((l: [string, string, number]) => { need = Math.max(need, l[2] + 1.2); });
  }
  return need;
};
// >1 means the animation is played faster so that it finishes and holds ~0.6 s before the cut
// eslint-disable-next-line @typescript-eslint/no-explicit-any
export const animSpeed = (shot: any): number => {
  const d = shot.e - shot.s;
  const need = animNeed(shot);
  return need ? Math.max(1, need / Math.max(d - 0.6, 0.4)) : 1;
};

/* ---------- dispatcher ---------- */
export const ShotView: React.FC<{shot: Shot; at: number}> = ({shot, at}) => {
  const f = useCurrentFrame();
  const t = (f + at) / FPS - shot.s; // seconds since shot start
  const d = shot.e - shot.s;
  const k = shot.k;
  const sp = animSpeed(shot);
  const ta = t * sp; // animation clock (camera moves keep real time where they use d)
  let body: React.ReactNode = null;
  if (k === 'img') body = <Photo src={shot.src} t={t} d={d} cam={shot.cam} pos={shot.pos} dim={shot.dim} />;
  else if (k === 'clip') body = <Clip t0={at / FPS - shot.s} src={shot.src} from={shot.from} t={t} d={d} />;
  else if (k === 'map') body = <MapShot t={t} ta={ta} d={d} map={shot.map} cam={shot.cam} pins={shot.pins} lines={shot.lines} dark={shot.dark} />;
  else if (k === 'sat') body = <SatZoom t={t} d={d} src={shot.src} len={shot.len} l={shot.l} />;
  else if (k === 'icons') body = <Icons t={ta} d={d} n={shot.n} keep={shot.keep} dimAt={shot.dimAt} label={shot.label} />;
  else if (k === 'counter') body = <Counter t={ta} d={d} to={shot.to} f={shot.f} pre={shot.pre} suf={shot.suf} label={shot.label} sub={shot.sub} bg={shot.bg} />;
  else if (k === 'cards') body = <Cards t={ta} d={d} items={shot.items} title={shot.title} gap={shot.gap} />;
  else if (k === 'timeline') body = <Timeline t={ta} d={d} items={shot.items} hi={shot.hi} gap={shot.gap} at0={shot.at0} />;
  else if (k === 'bar') body = <Bar t={ta} d={d} from={shot.from} to={shot.to} goal={shot.goal} label={shot.label} sub={shot.sub} />;
  else if (k === 'title') body = <Title t={ta} d={d} text={shot.text} sub={shot.sub} bg={shot.bg} big={shot.big} />;
  else if (k === 'compare') body = <Compare t={ta} d={d} a={shot.a} b={shot.b} />;
  else if (k === 'flags') body = <Flags t={ta} d={d} items={shot.items} title={shot.title} gap={shot.gap} at0={shot.at0} />;
  // eslint-disable-next-line @typescript-eslint/no-explicit-any
  const ov: any = shot.ov || {};
  const fx: string = shot.fx || '';
  // punch-in with motion blur, or decaying camera shake
  let tr = '';
  let blur = 0;
  if (fx === 'punch') { const q = eo(lin(t, 0, 0.35)); tr = `scale(${1.18 - 0.18 * q})`; blur = 10 * (1 - q); }
  if (fx === 'shake') {
    const a = 16 * Math.max(0, 1 - lin(t, 0.05, 0.7)) * (t > 0.05 ? 1 : 0);
    tr = `translate(${a * Math.sin(t * 71)}px,${a * Math.cos(t * 53)}px) scale(1.03)`;
    blur = a / 8;
  }
  return (
    <AbsoluteFill>
      <AbsoluteFill style={{transform: tr || undefined, filter: blur > 0.2 ? `blur(${blur}px)` : undefined}}>
        <BgCtx.Provider value={{src: shot.bg, t, d}}>{body}</BgCtx.Provider>
      </AbsoluteFill>
      {fx === 'leak' ? <Leak t={t} /> : null}
      {ov.lower ? <Lower t={t} d={d} h={ov.lower[0]} s={ov.lower[1]} /> : null}
      {ov.stat ? <Stat t={t} d={d} {...ov.stat} /> : null}
      {ov.cap ? <Cap t={t} d={d} text={ov.cap} /> : null}
      {ov.badge ? <Badge t={t} text={ov.badge} red={ov.red} /> : null}
      {ov.chapter ? <Chapter t={t} d={d} n={ov.chapter[0]} l={ov.chapter[1]} /> : null}
    </AbsoluteFill>
  );
};
