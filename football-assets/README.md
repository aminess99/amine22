# football-assets — مكتبة أصول «صافرة»

602 ملفاً، لكل ملف صف في `documentation/asset_licenses.csv`. كلها مجانية وصالحة لمنتج تجاري. **قبل النشر انسخ `documentation/CREDITS.md`** في صفحة «عن اللعبة».

| المجلد | المحتوى |
|---|---|
| `players/` | لاعبون بثلاثة مستويات تفصيل، رؤوس، شعر، أحذية، أطقم |
| `stadiums/` | أربعة ملاعب أصلية |
| `audio/` | `crowd` و`goals` و`ball` و`referee` (OGG)، و`commentary/{ar,en}` مع النصوص في `index.json` |
| `animations/` | 113 حركة مسجلة. **ليست في المستودع لأنه عام**: `mocap.py` يعيد تنزيل 93 منها، و20 تُبنى من ملفات Rohr بـ`fbx.mjs` ثم `soccer_glb.mjs` |
| `web/` | نسخة مضغوطة من كل GLB بالمسار نفسه: استعملها في المتصفح والهاتف |
| `documentation/` | الرخص، الفهرس، إطارات اللمس، أرقام اللعب، التقارير |

## التحميل في three.js

```js
import { GLTFLoader } from 'three/addons/loaders/GLTFLoader.js';
import { KTX2Loader } from 'three/addons/loaders/KTX2Loader.js';
import { MeshoptDecoder } from 'three/addons/libs/meshopt_decoder.module.js';
import * as SkeletonUtils from 'three/addons/utils/SkeletonUtils.js';

const loader = new GLTFLoader()
  .setMeshoptDecoder(MeshoptDecoder)
  .setKTX2Loader(new KTX2Loader().setTranscoderPath('/basis/').detectSupport(renderer)); // انسخ examples/jsm/libs/basis

const lod = new THREE.LOD();
for (const [i, distance] of [[0, 0], [1, 14], [2, 40]]) {
  const { scene } = await loader.loadAsync(`web/players/lod${i}/player_01.glb`);
  lod.addLevel(SkeletonUtils.clone(scene), distance);
}
```

هياكل الحركات (CMU و100STYLE وRohr) تختلف عن هيكل اللاعب: تحتاج نقلاً (retarget) كما في `tools/football/moves.cjs`.
