import fs from 'fs'; import { feature } from 'topojson-client';
const topo = JSON.parse(fs.readFileSync('node_modules/world-atlas/countries-10m.json'));
const fc = feature(topo, topo.objects.countries);
const lon0=-5.6, lat0=35.95, kx=Math.cos(lat0*Math.PI/180)*111.32, kz=110.57;
const P=([lon,lat])=>[+((lon-lon0)*kx).toFixed(3), +(-(lat-lat0)*kz).toFixed(3)];
const B={x0:-7.6,x1:-3.6,y0:34.9,y1:37.1};
function clip(poly){ // Sutherland-Hodgman against bbox
  const edges=[[p=>p[0]>=B.x0,(a,b)=>X(a,b,B.x0)],[p=>p[0]<=B.x1,(a,b)=>X(a,b,B.x1)],[p=>p[1]>=B.y0,(a,b)=>Y(a,b,B.y0)],[p=>p[1]<=B.y1,(a,b)=>Y(a,b,B.y1)]];
  function X(a,b,x){const t=(x-a[0])/(b[0]-a[0]);return[x,a[1]+t*(b[1]-a[1])]}
  function Y(a,b,y){const t=(y-a[1])/(b[1]-a[1]);return[a[0]+t*(b[0]-a[0]),y]}
  for(const [ins,cut] of edges){const out=[];for(let i=0;i<poly.length;i++){const c=poly[i],p=poly[(i+poly.length-1)%poly.length];if(ins(c)){if(!ins(p))out.push(cut(p,c));out.push(c)}else if(ins(p))out.push(cut(p,c))}poly=out;if(!poly.length)break}
  return poly;
}
const res={};
for(const f of fc.features){ if(!['Morocco','Spain','Gibraltar'].includes(f.properties.name)) continue;
  const polys=f.geometry.type==='Polygon'?[f.geometry.coordinates]:f.geometry.coordinates;
  res[f.properties.name]=polys.map(p=>clip(p[0])).filter(p=>p.length>2).map(p=>p.map(P));
}
fs.writeFileSync('geo.json',JSON.stringify(res));
for(const k in res) console.log(k,res[k].length,res[k].map(p=>p.length));
// narrowest Spain mainland <-> Morocco mainland
const big=a=>a.reduce((m,p)=>p.length>m.length?p:m);
const S=big(res.Spain), M=big(res.Morocco); let best=[1e9];
for(const a of S) for(const b of M){const d=Math.hypot(a[0]-b[0],a[1]-b[1]); if(d<best[0]) best=[d,a,b];}
console.log('narrowest',best);
const malabata=P([-5.745,35.818]), paloma=P([-5.72,36.063]);
console.log('mal-pal', Math.hypot(malabata[0]-paloma[0],malabata[1]-paloma[1]).toFixed(1), malabata, paloma);
const near=(pt,poly)=>poly.reduce((m,p)=>{const d=Math.hypot(p[0]-pt[0],p[1]-pt[1]);return d<m[0]?[d,p]:m},[1e9]);
console.log('malabata coast',near(malabata,M),'paloma coast',near(paloma,S));
for (const [n,ll] of Object.entries({tangier:[-5.81,35.77],tarifa:[-5.604,36.013],gib:[-5.35,36.14],ceuta:[-5.32,35.888]})) console.log(n,P(ll));
