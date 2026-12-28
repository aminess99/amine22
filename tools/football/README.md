# أصول لاعبي «صافرة»

## النماذج الحالية (منذ 2.3): Microsoft Rocketbox، رخصة MIT

```sh
git clone https://github.com/microsoft/Microsoft-Rocketbox     # كبيرة: يكفي مجلدات الأسماء الواردة في rocket/heads.py
npm i three@0.159.0 meshoptimizer@0.20.0 ; pip install numpy scipy pillow trimesh embreex
cd tools/football/rocket
ROCKETBOX=<النسخة> node dump.mjs <raw/> <ملفات *_facial.fbx>    # يعمل من مجلد فيه three
RAW=<raw/> ROCKETBOX=<النسخة> NODE_LIBS=<node_modules> LIB_PKL=<lib.pkl> python3 build.py ../../../public/football/a
THREE_MIN=<three.min.js r159> node render.cjs faces faces.png    # صور البطاقات، ثم تُحفظ a/faces.webp
THREE_MIN=<three.min.js r159> node render.cjs kits kits.png
LIB_PKL=<lib.pkl> KITS=kits.png GAME_A=../../../public/football/a python3 library.py ../../../football-assets/players
THREE_DIR=<node_modules/three> node check.cjs ../../../football-assets/players <تقرير.json>
```

## الملاعب (منذ 2.5): عمل أصلي، CC0

```sh
pip install numpy pillow trimesh embreex ; cd tools/football/stadium
python3 build.py ../../../public/football/a ../../../football-assets/stadiums [1 2 3]   # نسخة اللعبة ونسخة المكتبة
python3 ../env/make.py ../../../public/football/a                                         # صور الكرة والعشب والإسمنت والمعدن
python3 blender_check.py <ملف.glb> <خرج.glb>                                            # يحتاج: pip install bpy
THREE_DIR=<node_modules/three r159> node check.cjs ../../../football-assets/stadiums <تقرير.json> <صورة.png>
```

## الحركات

```sh
python3 mocap.py              # ينزّل تسجيلات CMU و100STYLE المختارة
node moves.cjs                # a/moves.bin: الأفعال (تسديد، تصدٍّ، سقوط...) ودورتا المشي والجري
node motion.cjs               # a/motion.bin: قاعدة Motion matching
node root.cjs ; node config.cjs   # config/root.json: مسار الجسم داخل الأفعال
```

## النماذج القديمة (حتى 2.2): MakeHuman

بقي منها صور الجمهور وهيكل العظام (`rocket/rig.json`).

تبني هذه السكربتات ملفات `public/football/a/` من بيانات MakeHuman (رخصة CC0) الموجودة في حزمة npm ‏`ara3d-data@1.4.0`.

```sh
pip install numpy scipy pillow fast-simplification trimesh embreex
npm pack ara3d-data@1.4.0        # فكّها في مجلد جديد
export ARA3D_DATA=<المجلد>/package/assets THREE_MIN=<three.min.js r159>
cd tools/football
python3 make.py raw                              # الجسم والملابس والإظلال
python3 export.py ../../public/football/a        # human.bin + skin.jpg + hair.webp
python3 shirt.py  ../../public/football/a        # قناع القميص
python3 crowd.py && node crowdshot.cjs           # الجمهور (يحتاج playwright)
```

التعليق الصوتي: `voice.py` (الشرح والرخص داخله). يحتاج نموذجي Piper المذكورين، ويكتب `voice-ar.bin` و`voice-en.bin`.

## الأصوات والتوثيق ونسخة الويب (منذ 2.6)

```sh
python3 sound.py <الأصول الخام> ../../football-assets/audio ../../public/football/a <مؤقت>   # قص تسجيلات Freesound ومزجها، والرخص في جدول SRC
python3 commentary.py                                    # جمل التعليق ملفات OGG مستقلة
node tuning.cjs [--check]                                # gameplay_tuning.json من المحرك، أو مقارنته به
node soccer_glb.mjs ../../football-assets/animations     # حركات Rohr إلى GLB (محلية فقط)
node optimize.mjs ../../football-assets 3                # Meshopt وKTX2 إلى football-assets/web
python3 docs.py                                          # الرخص والفهارس وCREDITS.md
THREE_DIR=<three@0.159> node check_all.cjs ../../football-assets ../../football-assets/documentation/library_check.json
```

الأصول الخام: ملف لكل رقم في `SRC` (مثل `237678.flac`) من صفحة الصوت `https://freesound.org/s/<الرقم>/`، أو من مجموعتي FSD50K وfreesound-laion-640k على Hugging Face.
