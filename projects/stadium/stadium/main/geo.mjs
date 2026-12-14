import fs from 'node:fs';
import { feature } from 'topojson-client';
const topo = JSON.parse(fs.readFileSync('node_modules/world-atlas/countries-10m.json'));
const fc = feature(topo, topo.objects.countries);
const keep = { '504': 'MA', '724': 'ES', '620': 'PT', '012': 'DZ', '250': 'FR', '732': 'EH', '478': 'MR' };
const out = [];
for (const f of fc.features) {
  const id = keep[f.id]; if (!id) continue;
  const polys = f.geometry.type === 'Polygon' ? [f.geometry.coordinates] : f.geometry.coordinates;
  for (const p of polys) { const ring = p[0].filter(([x, y]) => x > -20 && x < 6 && y > 20 && y < 46); if (ring.length > 10) out.push({ id, ring: ring.map(([x, y]) => [+x.toFixed(3), +y.toFixed(3)]) }); }
}
fs.writeFileSync('map.json', JSON.stringify(out)); console.log(out.length, out.map(o => o.id + ':' + o.ring.length).join(' '));
