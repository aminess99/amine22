/* FBX -> ملف خام: رؤوس غير مفهرسة + أوزان + تعابير مختارة */
import fs from 'fs';globalThis.window=globalThis.self=globalThis;const mk=()=>({addEventListener(){},removeEventListener(){},set src(v){}});globalThis.document={createElementNS:mk,createElement:mk};console.warn=()=>{};
const T=await import('three');const {FBXLoader}=await import('three/examples/jsm/loaders/FBXLoader.js');
const R=process.env.ROCKETBOX+'/',O=process.argv[2];
for(const f of process.argv.slice(3)){const b=fs.readFileSync(R+f),g=new FBXLoader().parse(b.buffer.slice(b.byteOffset,b.byteOffset+b.length),'');g.updateMatrixWorld(true);let m;g.traverse(o=>{if(o.isSkinnedMesh)m=o});
const G=m.geometry,A=G.attributes,n=A.position.count,v=new T.Vector3();
const J={n,name:f.split('/').pop().replace('_facial.fbx',''),groups:G.groups.map(x=>[x.materialIndex,x.start,x.count]),mats:[].concat(m.material).map(x=>x.name),bones:m.skeleton.bones.map(x=>{x.getWorldPosition(v);return [x.name,x.parent?.name,v.toArray()]}),bind:m.bindMatrix.elements,mw:m.matrixWorld.elements,morphs:Object.keys(m.morphTargetDictionary),arr:[]};
const P=[];const put=(k,a)=>{J.arr.push([k,a.constructor.name,a.length]);P.push(Buffer.from(a.buffer,a.byteOffset,a.byteLength))};
put('P',new Float32Array(A.position.array));put('N',new Float32Array(A.normal.array));put('uv',new Float32Array(A.uv.array));put('si',new Uint16Array(A.skinIndex.array));put('sw',new Float32Array(A.skinWeight.array));
const M=G.morphAttributes.position,D=new Float32Array(M.length*n*3);M.forEach((a,i)=>D.set(a.array,i*n*3));J.rel=G.morphTargetsRelative;put('M',D);
const h=Buffer.from(JSON.stringify(J));const L=Buffer.alloc(4);L.writeUInt32LE(h.length);fs.writeFileSync(O+'/'+J.name+'.raw',Buffer.concat([L,h,...P]));console.log(J.name,n,M.length,J.rel)}
