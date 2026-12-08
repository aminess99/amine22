import React from 'react';
import {AbsoluteFill, Img, staticFile} from 'remotion';
import {C, cl, eo, lin, back} from '../eco/util';
import {NavyBg} from '../eco/parts';

/* All MG components receive `t` = seconds since the shot started and `d` = shot duration. */
type P = {t: number; d: number};
const GOLD = C.lime;
const fadeIn = (t: number, a = 0, b = 0.45) => eo(lin(t, a, b));

/* Background for MG shots: a dimmed, slowly moving photo when the shot has one, else navy. */
export const BgCtx = React.createContext<{src?: string; t: number; d: number}>({t: 0, d: 1});
const Bg: React.FC = () => {
  const {src, t, d} = React.useContext(BgCtx);
  if (!src) return <NavyBg />;
  return (
    <AbsoluteFill style={{overflow: 'hidden', background: '#000'}}>
      <Img src={staticFile('tank/img/' + src)} style={{width: '100%', height: '100%', objectFit: 'cover', transform: `scale(${1.06 + 0.08 * (t / Math.max(d, 1))})`, filter: 'brightness(.42) saturate(.9) blur(3px)'}} />
      <AbsoluteFill style={{background: 'radial-gradient(ellipse at 50% 50%,rgba(10,24,48,.25) 0%,rgba(10,24,48,.7) 100%)'}} />
    </AbsoluteFill>
  );
};

export const TankIcon: React.FC<{size: number; color: string; opacity?: number}> = ({size, color, opacity = 1}) => (
  <svg width={size} height={size * 0.62} viewBox="0 0 100 62" style={{opacity}}>
    <rect x="34" y="10" width="34" height="16" rx="5" fill={color} />
    <rect x="62" y="15" width="36" height="5" rx="2" fill={color} />
    <rect x="8" y="26" width="84" height="16" rx="5" fill={color} />
    <rect x="4" y="42" width="92" height="16" rx="8" fill={color} opacity={0.85} />
  </svg>
);

/* Grid of N tank icons; after `dimAt` seconds, all but `keep` go grey. */
export const Icons: React.FC<P & {n: number; keep?: number; dimAt?: number; label?: string; cols?: number}> = ({
  t, n, keep, dimAt = 99, label, cols = 15,
}) => {
  const size = n > 200 ? 40 : 62;
  return (
    <AbsoluteFill>
      <Bg />
      <AbsoluteFill style={{alignItems: 'center', justifyContent: 'center', flexDirection: 'column', gap: 30}}>
        <div style={{display: 'grid', gridTemplateColumns: `repeat(${n > 200 ? 30 : cols}, ${size}px)`, gap: n > 200 ? 8 : 14, direction: 'ltr'}}>
          {Array.from({length: n}).map((_, i) => {
            const appear = fadeIn(t, (i / n) * 1.2, (i / n) * 1.2 + 0.25);
            const dead = keep !== undefined && i >= keep ? lin(t, dimAt + ((i - keep) / (n - keep)) * 0.8, dimAt + ((i - keep) / (n - keep)) * 0.8 + 0.2) : 0;
            const col = dead > 0.5 ? '#3A4660' : GOLD;
            return (
              <div key={i} style={{transform: `scale(${0.4 + 0.6 * appear})`, opacity: appear * (1 - 0.6 * dead)}}>
                <TankIcon size={size} color={col} />
              </div>
            );
          })}
        </div>
        {label ? (
          <div style={{fontSize: 64, fontWeight: 800, color: '#fff', opacity: fadeIn(t, 0.6, 1.1), textShadow: '0 4px 20px rgba(0,0,0,.6)'}}>
            {label}
          </div>
        ) : null}
      </AbsoluteFill>
    </AbsoluteFill>
  );
};

const fmt = (v: number, f: string) => (f === 'int' ? Math.round(v).toLocaleString('en-US') : v.toFixed(+f));

/* Big counter on navy (or over a dimmed photo when bg given). */
export const Counter: React.FC<P & {to: number; f?: string; pre?: string; suf?: string; label: string; sub?: string; bg?: string}> = ({
  t, d, to, f = 'int', pre = '', suf = '', label, sub, bg,
}) => {
  const end = Math.min(1.6, Math.max(0.6, d * 0.65));
  const c = eo(lin(t, 0.15, end));
  const pop = Math.sin(Math.PI * lin(t, end, end + 0.3));
  return (
    <AbsoluteFill>
      {bg ? (
        <AbsoluteFill>
          <Img src={staticFile('tank/img/' + bg)} style={{width: '100%', height: '100%', objectFit: 'cover', transform: `scale(${1.05 + 0.06 * t / 5})`, filter: 'brightness(.4) blur(2px)'}} />
        </AbsoluteFill>
      ) : (
        <Bg />
      )}
      <AbsoluteFill style={{alignItems: 'center', justifyContent: 'center', flexDirection: 'column'}}>
        <div style={{fontSize: 210, fontWeight: 900, color: GOLD, direction: 'ltr', lineHeight: 1.05, transform: `scale(${(0.7 + 0.3 * back(lin(t, 0, 0.5))) * (1 + 0.06 * pop)})`, textShadow: '0 10px 50px rgba(0,0,0,.5)'}}>
          {pre}
          {fmt(to * c, f)}
          {suf}
        </div>
        <div style={{fontSize: 70, fontWeight: 800, color: '#fff', opacity: fadeIn(t, 0.3, 0.8), marginTop: 10}}>{label}</div>
        {sub ? <div style={{fontFamily: 'Almarai', fontSize: 40, color: GOLD, opacity: fadeIn(t, 0.7, 1.2), marginTop: 16}}>{sub}</div> : null}
      </AbsoluteFill>
    </AbsoluteFill>
  );
};

/* Sequential cards (2–5). */
export const Cards: React.FC<P & {items: {h: string; s?: string; flag?: string; icon?: string; bad?: boolean}[]; title?: string; gap?: number}> = ({
  t, items, title, gap = 0.45,
}) => (
  <AbsoluteFill>
    <Bg />
    <AbsoluteFill style={{alignItems: 'center', justifyContent: 'center', flexDirection: 'column', gap: 60}}>
      {title ? <div style={{fontSize: 72, fontWeight: 900, color: '#fff', opacity: fadeIn(t, 0, 0.4)}}>{title}</div> : null}
      <div style={{display: 'flex', gap: 40, direction: 'rtl'}}>
        {items.map((it, i) => {
          const p = lin(t, 0.2 + i * gap, 0.2 + i * gap + 0.5);
          return (
            <div
              key={i}
              style={{
                width: items.length > 3 ? 340 : 440, minHeight: 300, background: 'rgba(10,24,48,.92)', borderRadius: 26,
                border: `3px solid ${it.bad ? '#C0392B' : GOLD}`, padding: '40px 28px', textAlign: 'center',
                opacity: cl(p * 2), transform: `translateY(${(1 - eo(p)) * 60}px) scale(${0.85 + 0.15 * back(p)})`,
                boxShadow: '0 30px 80px rgba(0,0,0,.45)', display: 'flex', flexDirection: 'column', alignItems: 'center', gap: 18,
              }}
            >
              {it.flag ? <Img src={staticFile(`tank/flags/${it.flag}.png`)} style={{width: 150, borderRadius: 8, boxShadow: '0 6px 20px rgba(0,0,0,.4)'}} /> : null}
              {it.icon ? <div style={{fontSize: 90, lineHeight: 1}}>{it.icon}</div> : null}
              <div style={{fontSize: 54, fontWeight: 900, color: it.bad ? '#FF6B5B' : GOLD, lineHeight: 1.2}}>{it.h}</div>
              {it.s ? <div style={{fontFamily: 'Almarai', fontSize: 40, color: '#fff', lineHeight: 1.4}}>{it.s}</div> : null}
            </div>
          );
        })}
      </div>
    </AbsoluteFill>
  </AbsoluteFill>
);

/* Horizontal timeline; items light up in order. */
export const Timeline: React.FC<P & {items: {y: string; l: string}[]; hi?: number; gap?: number; at0?: number}> = ({t, items, hi, gap = 0.45, at0 = 0.3}) => {
  const n = items.length;
  const prog = eo(lin(t, at0 - 0.2, at0 + 0.1 + (n - 1) * gap));
  return (
    <AbsoluteFill>
      <Bg />
      <AbsoluteFill style={{alignItems: 'center', justifyContent: 'center'}}>
        <div style={{position: 'relative', width: 1600, height: 400, direction: 'ltr'}}>
          <div style={{position: 'absolute', left: 0, top: 190, width: 1600, height: 8, background: 'rgba(255,255,255,.15)', borderRadius: 4}} />
          <div style={{position: 'absolute', left: 0, top: 190, width: 1600 * prog, height: 8, background: GOLD, borderRadius: 4}} />
          {items.map((it, i) => {
            const x = (i / (n - 1)) * 1560 + 20;
            const p = lin(t, at0 + i * gap, at0 + 0.4 + i * gap);
            const cur = Math.max(0, Math.min(n - 1, Math.floor((t - at0) / gap)));
            const on = hi === undefined ? true : i === cur;
            return (
              <div key={i} style={{position: 'absolute', left: x - 140, top: 0, width: 280, textAlign: 'center', opacity: cl(p * 2) * (on ? 1 : 0.45)}}>
                <div style={{fontSize: 64, fontWeight: 900, color: on ? GOLD : '#fff', height: 150, display: 'flex', alignItems: 'flex-end', justifyContent: 'center'}}>{it.y}</div>
                <div style={{width: 36, height: 36, borderRadius: 18, background: on ? GOLD : '#fff', margin: '22px auto', transform: `scale(${back(p)})`, boxShadow: on ? `0 0 30px ${GOLD}` : 'none'}} />
                <div style={{fontSize: 44, fontWeight: 800, color: '#fff', direction: 'rtl', lineHeight: 1.3, textShadow: '0 3px 14px rgba(0,0,0,.7)'}}>{it.l}</div>
              </div>
            );
          })}
        </div>
      </AbsoluteFill>
    </AbsoluteFill>
  );
};

/* Progress bar a% -> b% */
export const Bar: React.FC<P & {from: number; to: number; goal?: number; label: string; sub?: string}> = ({t, from, to, goal, label, sub}) => {
  const shown = from + (to - from) * eo(lin(t, 0.3, 1.6));
  return (
    <AbsoluteFill>
      <Bg />
      <AbsoluteFill style={{alignItems: 'center', justifyContent: 'center', flexDirection: 'column', gap: 40}}>
        <div style={{fontSize: 68, fontWeight: 900, color: '#fff'}}>{label}</div>
        <div style={{width: 1400, height: 90, background: 'rgba(255,255,255,.1)', borderRadius: 45, overflow: 'hidden', direction: 'ltr', position: 'relative'}}>
          <div style={{width: `${shown}%`, height: '100%', background: `linear-gradient(90deg,${GOLD},#FFD54A)`, borderRadius: 45}} />
          <div style={{position: 'absolute', left: `${goal ?? to}%`, top: 0, bottom: 0, borderLeft: '6px dashed #fff', opacity: fadeIn(t, 2.4, 2.9)}} />
        </div>
        <div style={{fontSize: 150, fontWeight: 900, color: GOLD, direction: 'ltr'}}>
          {Math.round(shown)}%{goal ? <span style={{fontSize: 70, color: '#fff', opacity: fadeIn(t, 2.4, 2.9)}}>{'  →  ' + goal + '%'}</span> : null}
        </div>
        {sub ? <div style={{fontFamily: 'Almarai', fontSize: 40, color: '#fff', opacity: fadeIn(t, 1, 1.5)}}>{sub}</div> : null}
      </AbsoluteFill>
    </AbsoluteFill>
  );
};

/* Big statement text, optionally over a dimmed image. */
export const Title: React.FC<P & {text: string; sub?: string; bg?: string; big?: boolean}> = ({t, d, text, sub, bg, big}) => {
  const p = eo(lin(t, 0.05, 0.6));
  return (
    <AbsoluteFill>
      {bg ? (
        <Img src={staticFile('tank/img/' + bg)} style={{width: '100%', height: '100%', objectFit: 'cover', transform: `scale(${1.08 + 0.06 * (t / Math.max(d, 1))})`, filter: 'brightness(.32)'}} />
      ) : (
        <Bg />
      )}
      <AbsoluteFill style={{alignItems: 'center', justifyContent: 'center', flexDirection: 'column', padding: 120}}>
        <div style={{width: 140 * p, height: 10, background: GOLD, borderRadius: 5, marginBottom: 40}} />
        <div style={{fontSize: big ? 120 : 84, fontWeight: 900, color: '#fff', textAlign: 'center', lineHeight: 1.35, whiteSpace: 'pre-line', opacity: p, transform: `translateY(${(1 - p) * 40}px)`, textShadow: '0 6px 30px rgba(0,0,0,.6)'}}>
          {text}
        </div>
        {sub ? <div style={{fontSize: 52, fontWeight: 700, color: GOLD, marginTop: 30, opacity: fadeIn(t, 0.5, 1)}}>{sub}</div> : null}
      </AbsoluteFill>
    </AbsoluteFill>
  );
};

/* Two-column comparison with images. */
export const Compare: React.FC<P & {a: {img: string; h: string; rows: string[]}; b: {img: string; h: string; rows: string[]}}> = ({t, a, b}) => {
  const col = (s: {img: string; h: string; rows: string[]}, i: number) => {
    const p = lin(t, 0.1 + i * 0.35, 0.6 + i * 0.35);
    return (
      <div style={{width: 800, opacity: cl(p * 2), transform: `translateY(${(1 - eo(p)) * 50}px)`}}>
        <div style={{height: 430, borderRadius: 24, overflow: 'hidden', border: `4px solid ${GOLD}`}}>
          <Img src={staticFile('tank/img/' + s.img)} style={{width: '100%', height: '100%', objectFit: 'cover', transform: `scale(${1.05 + 0.03 * t})`}} />
        </div>
        <div style={{fontSize: 64, fontWeight: 900, color: GOLD, textAlign: 'center', margin: '24px 0 10px'}}>{s.h}</div>
        {s.rows.map((r, k) => (
          <div key={k} style={{fontSize: 40, fontWeight: 700, color: '#fff', textAlign: 'center', lineHeight: 1.6, opacity: fadeIn(t, 0.9 + k * 0.35, 1.3 + k * 0.35)}}>
            {r}
          </div>
        ))}
      </div>
    );
  };
  return (
    <AbsoluteFill>
      <Bg />
      <AbsoluteFill style={{alignItems: 'center', justifyContent: 'center', flexDirection: 'row', gap: 80, direction: 'rtl'}}>
        {col(a, 0)}
        <div style={{fontSize: 80, fontWeight: 900, color: '#fff', opacity: fadeIn(t, 0.5, 0.9)}}>VS</div>
        {col(b, 1)}
      </AbsoluteFill>
    </AbsoluteFill>
  );
};

/* Row of flags with labels. */
export const Flags: React.FC<P & {items: {flag: string; l: string; dim?: boolean}[]; title?: string; gap?: number; at0?: number}> = ({t, items, title, gap = 0.35, at0 = 0.2}) => (
  <AbsoluteFill>
    <Bg />
    <AbsoluteFill style={{alignItems: 'center', justifyContent: 'center', flexDirection: 'column', gap: 70}}>
      {title ? <div style={{fontSize: 72, fontWeight: 900, color: '#fff', opacity: fadeIn(t)}}>{title}</div> : null}
      <div style={{display: 'flex', gap: 70, direction: 'rtl'}}>
        {items.map((it, i) => {
          const p = lin(t, at0 + i * gap, at0 + 0.5 + i * gap);
          return (
            <div key={i} style={{textAlign: 'center', opacity: cl(p * 2) * (it.dim ? 0.35 : 1), transform: `scale(${0.7 + 0.3 * back(p)})`}}>
              <Img src={staticFile(`tank/flags/${it.flag}.png`)} style={{width: 300, borderRadius: 12, boxShadow: '0 14px 40px rgba(0,0,0,.5)'}} />
              <div style={{fontSize: 48, fontWeight: 800, color: '#fff', marginTop: 24}}>{it.l}</div>
            </div>
          );
        })}
      </div>
    </AbsoluteFill>
  </AbsoluteFill>
);
