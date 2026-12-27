/* مستويات التفصيل: مؤشرات أقل على الرؤوس نفسها. الدخل: JSON [{p:[...],i:[...],t:[أهداف]}] */
import fs from 'fs';import {pathToFileURL} from 'url';const {MeshoptSimplifier:M}=await import(pathToFileURL(process.env.NODE_LIBS+'/meshoptimizer/index.module.js').href);await M.ready;
const J=JSON.parse(fs.readFileSync(process.argv[2]));fs.writeFileSync(process.argv[3],JSON.stringify(J.map(m=>m.t.map(n=>{const [r,e]=M.simplify(new Uint32Array(m.i),new Float32Array(m.p),3,Math.min(m.i.length,n*3),1,[]);return Array.from(r)}))));
