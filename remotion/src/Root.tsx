import React from 'react';
import {Composition} from 'remotion';
import {Hello} from './Hello';
import {Eco, ECO_FRAMES} from './eco/Eco';
import {Tank, TANK_FRAMES} from './tank/Tank';
export const RemotionRoot: React.FC = () => (
  <>
    <Composition id="Eco" component={Eco} durationInFrames={ECO_FRAMES} fps={30} width={1920} height={1080} />
    <Composition id="EcoShort" component={Eco} durationInFrames={ECO_FRAMES} fps={30} width={1080} height={1920} />
    <Composition id="Hello" component={Hello} durationInFrames={90} fps={30} width={1920} height={1080} />
    <Composition id="HelloShort" component={Hello} durationInFrames={90} fps={30} width={1080} height={1920} />
    <Composition id="Tank" component={Tank} durationInFrames={TANK_FRAMES} fps={30} width={1920} height={1080} />
  </>
);
