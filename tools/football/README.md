# أصول لاعبي «صافرة»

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
