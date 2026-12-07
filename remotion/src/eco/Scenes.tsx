import React from 'react';
import {AbsoluteFill, Img, Sequence, staticFile, useCurrentFrame} from 'remotion';
import {TransitionSeries, linearTiming} from '@remotion/transitions';
import {filmBurn} from '@remotion/transitions/film-burn';
import {TL, C, cl, eo, eio, back, lin, fr, sceneStart} from './util';
import {Photo, Shade, NavyBg, LowerThird, StatCard, Caption, Grain, useT, useV} from './parts';

const S = TL.scenes;

/* ============ S1 HOOK: bidonville -> Casablanca today ============ */
const T1 = 16;
const SlumShot: React.FC<{at: number}> = ({at}) => {
  const t = useT(at);
  const flick = 0.96 + 0.04 * Math.sin(t * 37) * Math.sin(t * 11.3);
  return (
    <AbsoluteFill>
      <Photo
        src="slum.jpg" posV="70% 50%" t={t} t0={0} t1={TL.sw + 0.4} cam={[1.04, 1.18, 0, -1, 0, 0.5]}
        style={{filter: `sepia(.45) saturate(.55) contrast(1.12) brightness(${0.9 * flick})`}}
      />
      <AbsoluteFill style={{background: 'radial-gradient(ellipse at center,rgba(0,0,0,0) 40%,rgba(20,10,0,.55) 100%)'}} />
      <Grain opacity={0.16} />
      <Shade />
    </AbsoluteFill>
  );
};
const CasaShot: React.FC<{at: number}> = ({at}) => {
  const t = useT(at);
  const pp = lin(t, TL.punch - 0.05, TL.punch + 0.3);
  return (
    <AbsoluteFill>
      <Photo src="casa.jpg" t={t} t0={TL.sw - 0.3} t1={S[0].t1 + 0.3} cam={[1.22, 1.04, 0, 0, 0, -1.5]} />
      <Shade />
      <AbsoluteFill style={{background: '#000', opacity: 0.4 * pp}} />
    </AbsoluteFill>
  );
};
type At = {at?: number};
export const S1: React.FC<At> = ({at = 0}) => {
  const t = useT(at);
  const abs = useCurrentFrame() + at;
  const v = useV();
  const a = S[0].a;
  // the shader (film burn) only runs during its own short window
  const s0 = fr(TL.sw) - T1 / 2;
  const bg =
    abs < s0 ? <SlumShot at={at} /> : abs >= s0 + T1 ? <CasaShot at={at} /> : (
      <Sequence from={s0 - at} durationInFrames={T1}>
        <TransitionSeries>
          <TransitionSeries.Sequence durationInFrames={T1}><SlumShot at={s0} /></TransitionSeries.Sequence>
          <TransitionSeries.Transition presentation={filmBurn({seed: 3})} timing={linearTiming({durationInFrames: T1})} />
          <TransitionSeries.Sequence durationInFrames={T1}><CasaShot at={s0} /></TransitionSeries.Sequence>
        </TransitionSeries>
      </Sequence>
    );
  const pp = lin(t, TL.punch - 0.05, TL.punch + 0.3);
  return (
    <AbsoluteFill>
      {bg}
      <Caption t={t} tin={a + 0.05} tout={TL.sw - 0.05}>
        قبل <b style={{color: C.lime}}>20</b> عام
      </Caption>
      <Caption t={t} tin={TL.sw + 0.15} tout={TL.punch - 0.12}>
        المغرب ديال <b style={{color: C.lime}}>اليوم</b>
      </Caption>
      <AbsoluteFill
        style={{
          display: 'flex', alignItems: 'center', justifyContent: 'center', fontSize: v ? 124 : 150, fontWeight: 700,
          textShadow: '0 10px 50px rgba(0,0,0,.8)', opacity: pp, transform: `scale(${1.6 - 0.6 * back(pp)})`,
          filter: `blur(${(1 - pp) * 8}px)`,
        }}
      >
        <div>
          شنو اللي <span style={{color: C.lime}}>وقع؟</span>
        </div>
      </AbsoluteFill>
    </AbsoluteFill>
  );
};

/* ============ generic photo + stat + lower third ============ */
type Cam = [number, number, number, number, number, number];
const PhotoScene: React.FC<{
  i: number; img: string; cam: Cam; posV?: string; lt: [string, string];
  stat?: {pill: string; to: number; f: string; pre?: string; label: string};
  children?: (t: number) => React.ReactNode; at?: number;
}> = ({i, img, cam, posV, lt, stat, children, at}) => {
  const from = at ?? sceneStart(i);
  const t = useT(from);
  const s = S[i];
  return (
    <AbsoluteFill>
      <Photo src={img} t={t} t0={s.t0 - 0.3} t1={s.t1 + 0.3} cam={cam} posV={posV} />
      <Shade />
      {stat ? <StatCard t={t} tin={s.a + 0.45} tout={s.t1} {...stat} /> : null}
      <LowerThird t={t} tin={s.a + 0.25} tout={s.t1} title={lt[0]} sub={lt[1]} />
      {children ? children(t) : null}
    </AbsoluteFill>
  );
};

export const S2: React.FC<At> = ({at}) => (
  <PhotoScene at={at} i={1} img="cars.jpg" cam={[1.0, 1.12, 0, -1.5, 0, 0.5]} lt={['أكبر منتج للسيارات في إفريقيا', 'طنجة · القنيطرة']}
    stat={{pill: 'طاقة الإنتاج', to: 700000, f: 'int', pre: '+', label: 'سيارة في العام'}} />
);
export const S3: React.FC<At> = ({at}) => (
  <PhotoScene at={at} i={2} img="port.jpg" cam={[1.16, 1.02, 1, -1, 0, 0]} posV="55% 50%" lt={['طنجة المتوسط', 'أكبر ميناء في البحر الأبيض المتوسط']}
    stat={{pill: '2024', to: 10.2, f: '1', label: 'مليون حاوية'}} />
);

/* ---- S4 route card ---- */
const Route: React.FC<{t: number; a: number; tout: number}> = ({t, a, tout}) => {
  const v = useV();
  const pin = lin(t, a + 0.3, a + 0.8);
  const p = eo(lin(t, a + 0.5, a + 2.3));
  const d2 = lin(t, a + 2.1, a + 2.35);
  const pt = lin(t, a + 2.35, a + 2.8);
  const out = lin(t, tout - 0.4, tout - 0.15);
  return (
    <div
      style={{
        position: 'absolute', ...(v ? {left: 160, top: 320} : {left: 120, top: 150}), width: 760, height: 220,
        background: 'rgba(10,24,48,.86)', borderRadius: 22, border: '2px solid rgba(245,184,0,.35)',
        opacity: cl(pin * 2) * (1 - out), transform: `scale(${0.6 + 0.4 * back(pin)})`,
      }}
    >
      <div style={{position: 'absolute', top: 22, left: 0, right: 0, textAlign: 'center', fontSize: 46, fontWeight: 700, color: C.lime, opacity: pt, transform: `scale(${0.7 + 0.3 * back(pt)})`}}>
        2س 10د
      </div>
      <div style={{position: 'absolute', top: 104, right: 90, height: 8, width: p * 580, borderRadius: 4, background: `linear-gradient(270deg,${C.sky},${C.lime})`}} />
      <div style={{position: 'absolute', top: 92, right: 74, width: 32, height: 32, borderRadius: '50%', background: C.lime, boxShadow: '0 0 0 8px rgba(245,184,0,.25)'}} />
      <div style={{position: 'absolute', top: 92, left: 74, width: 32, height: 32, borderRadius: '50%', background: C.lime, boxShadow: '0 0 0 8px rgba(245,184,0,.25)', opacity: d2, transform: `scale(${0.4 + 0.6 * back(d2)})`}} />
      {/* moving train dot */}
      <div style={{position: 'absolute', top: 96, right: 82 + p * 572, width: 24, height: 24, borderRadius: '50%', background: '#fff', boxShadow: `0 0 18px 6px rgba(255,255,255,.6)`, opacity: p > 0 && p < 1 ? 1 : 0}} />
      <div style={{position: 'absolute', top: 140, right: 50, fontSize: 32, fontWeight: 700}}>طنجة</div>
      <div style={{position: 'absolute', top: 140, left: 24, fontSize: 32, fontWeight: 700, opacity: d2}}>الدار البيضاء</div>
    </div>
  );
};
export const S4: React.FC<At> = ({at}) => (
  <PhotoScene at={at} i={3} img="train.jpg" cam={[1.08, 1.08, 3, -3, 0, 0]} posV="30% 50%" lt={['البراق', 'أول قطار فائق السرعة في إفريقيا']}>
    {(t) => <Route t={t} a={S[3].a} tout={S[3].t1} />}
  </PhotoScene>
);
export const S5: React.FC<At> = ({at}) => (
  <PhotoScene at={at} i={4} img="solar.jpg" cam={[1.0, 1.15, 0, 0, 0, 1]} lt={['مجمع نور · ورزازات', 'من أكبر محطات الطاقة الشمسية في العالم']} />
);

/* ---- S6 phosphate donut ---- */
export const S6: React.FC<At> = ({at}) => {
  const from = at ?? sceneStart(5);
  const t = useT(from);
  const v = useV();
  const s = S[5];
  const p = eio(lin(t, s.a + 0.7, s.a + 2.4));
  const pd = lin(t, s.a + 0.2, s.a + 0.7);
  const pl = lin(t, s.a + 1.2, s.a + 1.6);
  const glow = Math.sin(Math.PI * lin(t, s.a + 2.4, s.a + 2.9));
  return (
    <AbsoluteFill>
      <AbsoluteFill style={{transform: `scale(${1.05 + 0.1 * lin(t, s.t0, s.t1)})`, filter: 'blur(6px) brightness(.45)'}}>
        <Img src={staticFile('img/mine.jpg')} style={{width: '100%', height: '100%', objectFit: 'cover'}} />
      </AbsoluteFill>
      <NavyBg opacity={0.8} />
      <div style={{position: 'absolute', left: '50%', top: v ? '40%' : '46%', transform: `translate(-50%,-50%) scale(${0.7 + 0.3 * back(pd)})`, opacity: pd}}>
        <svg width={440} height={440} viewBox="0 0 440 440" style={{filter: `drop-shadow(0 0 ${24 * glow}px rgba(245,184,0,.8))`}}>
          <circle cx={220} cy={220} r={180} fill="none" stroke="rgba(255,255,255,.12)" strokeWidth={34} />
          <circle cx={220} cy={220} r={180} fill="none" stroke={C.lime} strokeWidth={34} strokeLinecap="round" transform="rotate(-90 220 220)" strokeDasharray={1131} strokeDashoffset={1131 * (1 - 0.7 * p)} />
        </svg>
        <div style={{position: 'absolute', inset: 0, display: 'flex', alignItems: 'center', justifyContent: 'center', fontSize: 120, fontWeight: 700, color: C.lime, direction: 'ltr'}}>
          ~{Math.round(70 * p)}%
        </div>
      </div>
      <div style={{position: 'absolute', left: 0, right: 0, top: v ? '56%' : '78%', textAlign: 'center', fontSize: 48, fontWeight: 700, opacity: pl, transform: `translateY(${(1 - eo(pl)) * 30}px)`, padding: '0 60px'}}>
        من احتياطي الفوسفاط في العالم
        <small style={{display: 'block', fontFamily: 'Almarai', fontSize: 28, color: C.sky, marginTop: 6}}>حسب التقديرات الدولية</small>
      </div>
    </AbsoluteFill>
  );
};

export const S7: React.FC<At> = ({at}) => (
  <PhotoScene at={at} i={6} img="tourism.jpg" cam={[1.03, 1.14, -1, 1, 0, 0]} lt={['السياحة', 'مراكش · جامع الفنا']}
    stat={{pill: '2024 · رقم قياسي', to: 17.4, f: '1', label: 'مليون سائح'}} />
);

/* ---- S8 2030 + question ---- */
export const S8: React.FC<At> = ({at}) => {
  const from = at ?? sceneStart(7);
  const t = useT(from);
  const v = useV();
  const s = S[7];
  const py = lin(t, s.a + 0.3, s.a + 0.75);
  const yo = lin(t, TL.q8 - 0.4, TL.q8);
  const pq = lin(t, TL.q8, TL.q8 + 0.5);
  return (
    <AbsoluteFill>
      <Photo src="stadium.jpg" t={t} t0={s.t0 - 0.3} t1={s.t1 + 0.3} cam={[1.18, 1.03, 0, 0, 1, 0]} />
      <Shade strong />
      <div
        style={{
          position: 'absolute', left: 0, right: 0, top: v ? 380 : 120, textAlign: 'center', fontSize: v ? 250 : 230, fontWeight: 700,
          letterSpacing: 6, textShadow: '0 20px 60px rgba(0,0,0,.6)', direction: 'ltr', opacity: py * (1 - yo),
          transform: `scale(${1.5 - 0.5 * eo(py)})`, filter: `blur(${(1 - py) * 10}px)`,
        }}
      >
        2030
      </div>
      <div
        style={{
          position: 'absolute', left: '50%', top: v ? '56%' : '58%', width: v ? 940 : 1180, transform: `translate(-50%,-50%) scale(${0.75 + 0.25 * back(pq)})`,
          opacity: pq, background: 'rgba(10,24,48,.92)', border: `3px solid ${C.lime}`, borderRadius: 18, padding: v ? '40px 50px' : '40px 60px', textAlign: 'center',
        }}
      >
        <div style={{position: 'absolute', top: -30, right: 40, width: 62, height: 62, borderRadius: '50%', background: C.lime, color: C.navy, fontSize: 38, fontWeight: 700, display: 'flex', alignItems: 'center', justifyContent: 'center'}}>؟</div>
        <div style={{fontFamily: 'Almarai', fontSize: 26, color: '#F5B800', marginBottom: 6}}>السؤال</div>
        <div style={{fontSize: v ? 58 : 60, fontWeight: 700, lineHeight: 1.35}}>واش هاد الصعود كيوصل للمواطن العادي؟</div>
      </div>
    </AbsoluteFill>
  );
};

/* ---- S9 CTA ---- */
const ICONS: [string, string][] = [
  ['أعجبني', 'M2 21h4V9H2v12zm20-11c0-1.1-.9-2-2-2h-6.3l1-4.6v-.3c0-.4-.2-.8-.4-1.1L13.2 1 6.6 7.6C6.2 8 6 8.5 6 9v10c0 1.1.9 2 2 2h9c.8 0 1.5-.5 1.8-1.2l3-7.1c.1-.2.2-.5.2-.7v-2z'],
  ['علّق', 'M20 2H4c-1.1 0-2 .9-2 2v18l4-4h14c1.1 0 2-.9 2-2V4c0-1.1-.9-2-2-2z'],
  ['شارك', 'M14 9V5l7 7-7 7v-4.1c-5 0-8.5 1.6-11 5.1 1-5 4-10 11-11z'],
  ['اشترك', 'M10 15l5.2-3L10 9v6zm11.6-7.8c.2.8.4 1.9.4 3.3v3c0 1.4-.2 2.5-.4 3.3-.2.7-.8 1.3-1.6 1.5-1.4.4-8 .4-8 .4s-6.6 0-8-.4c-.8-.2-1.4-.8-1.6-1.5C2.2 15 2 13.9 2 12.5v-3c0-1.4.2-2.5.4-3.3.2-.7.8-1.3 1.6-1.5C5.4 4.3 12 4.3 12 4.3s6.6 0 8 .4c.8.2 1.4.8 1.6 1.5z'],
];
export const CTA_TYPE = {start: 0.8, dur: 1.4};
export const S9: React.FC<At> = ({at}) => {
  const from = at ?? sceneStart(8);
  const t = useT(from);
  const v = useV();
  const s = S[8];
  const pc = lin(t, s.a + 0.1, s.a + 0.6);
  const txt = 'المغرب صاعد... ولكن';
  const n = Math.floor(cl((t - (s.a + CTA_TYPE.start)) / CTA_TYPE.dur) * txt.length);
  const fo = lin(t, TL.end - 0.7, TL.end);
  return (
    <AbsoluteFill style={{opacity: 1 - fo}}>
      <NavyBg />
      <div
        style={{
          position: 'absolute', left: '50%', top: v ? '36%' : '40%', width: v ? 920 : 1000, transform: `translate(-50%,-50%) translateY(${(1 - eo(pc)) * 60}px)`,
          opacity: pc, background: '#fff', borderRadius: 26, padding: '40px 50px', color: '#0A1830', boxShadow: '0 40px 90px rgba(0,0,0,.45)',
        }}
      >
        <div style={{fontSize: 30, color: '#5a6b85', fontFamily: 'Almarai', marginBottom: 10}}>كتب لينا رأيك في التعليقات</div>
        <div style={{fontSize: 64, fontWeight: 700, color: C.navy, minHeight: 90}}>
          {txt.slice(0, n)}
          <span style={{display: 'inline-block', width: 5, height: 64, background: C.lime, verticalAlign: 'middle', marginRight: 6, opacity: Math.floor(t * 2.5) % 2 ? 1 : 0.15}} />
        </div>
      </div>
      <div style={{position: 'absolute', left: 0, right: 0, top: v ? '52%' : '66%', display: 'flex', justifyContent: 'center', gap: v ? 36 : 70, direction: 'rtl'}}>
        {ICONS.map(([label, d], k) => {
          const p = lin(t, s.a + 1.4 + k * 0.22, s.a + 1.85 + k * 0.22);
          const sub = k === 3;
          return (
            <div key={k} style={{display: 'flex', flexDirection: 'column', alignItems: 'center', gap: 14, fontSize: 30, fontWeight: 700, opacity: p, transform: `translateY(${(1 - back(p)) * 50}px)`}}>
              <div style={{width: v ? 130 : 120, height: v ? 130 : 120, borderRadius: '50%', background: sub ? C.lime : '#13294D', border: '3px solid rgba(255,255,255,.15)', display: 'flex', alignItems: 'center', justifyContent: 'center', boxShadow: sub ? '0 0 0 10px rgba(245,184,0,.35)' : undefined}}>
                <svg viewBox="0 0 24 24" style={{width: 58, height: 58, fill: sub ? C.navy : '#fff'}}><path d={d} /></svg>
              </div>
              {label}
            </div>
          );
        })}
      </div>
    </AbsoluteFill>
  );
};
