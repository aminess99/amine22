/* آلة حالات الحركة في المحرك: الحركة الحالية وزمنها وجهتها */
extend(class {
  anim(p, a, side) { p.an = a; p.at = 0; p.mv = 0; if (a === AN.kick) p.side = side || p.foot || 1; if (a !== AN.kick) p.wind = null; if (side) p.side = side; }
  /* رد فعل يظهر والكرة ميتة: 1 يداه على رأسه، 2 يحتج، 3 يصفق */
  react(p, mv) { if (!p || p.off || p.an || !p.i || p.stun > 0) return; this.anim(p, AN.sad); p.mv = mv; }
  /* سقوط: من يركض يتعثر ويتدحرج، ومن يُضرب من أمامه يسقط على ظهره */
  drop(p, by) { this.anim(p, AN.fall); const f = by ? Math.sin(p.rot) * (by.x - p.x) + Math.cos(p.rot) * (by.z - p.z) : 0; p.side = Math.random() < .5 ? 1 : -1; p.mv = p.sp > 3.2 ? 1 : f > .25 ? 2 : 0; }
});
