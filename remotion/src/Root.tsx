import React from 'react';
import {Composition} from 'remotion';
import {Hello} from './Hello';
export const RemotionRoot: React.FC = () => (
  <>
    <Composition id="Hello" component={Hello} durationInFrames={90} fps={30} width={1920} height={1080} />
    <Composition id="HelloShort" component={Hello} durationInFrames={90} fps={30} width={1080} height={1920} />
  </>
);
