import React from 'react';
import {AbsoluteFill, interpolate, spring, staticFile, useCurrentFrame, useVideoConfig} from 'remotion';
const font = new FontFace('Cairo', `url(${staticFile('fonts/Cairo.ttf')})`);
font.load().then(f => document.fonts.add(f));
export const Hello: React.FC = () => {
  const f = useCurrentFrame(); const {fps} = useVideoConfig();
  const s = spring({frame: f, fps, config: {damping: 12}});
  const o = interpolate(f, [0, 15], [0, 1], {extrapolateRight: 'clamp'});
  return (
    <AbsoluteFill style={{background: 'radial-gradient(#032550,#011937 60%,#00142B)', justifyContent: 'center', alignItems: 'center', direction: 'rtl', fontFamily: 'Cairo'}}>
      <div style={{fontSize: 140, fontWeight: 700, color: '#fff', opacity: o, transform: `scale(${0.6 + 0.4 * s})`}}>
        المغرب <span style={{color: '#B4E314'}}>صاعد</span>
      </div>
    </AbsoluteFill>
  );
};
