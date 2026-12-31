# تجربة: حركة حارس مصنوعة بالكود في Blender

التجربة الأولى (`film.py`) فيديو فقط. وتصديات `saves.py` الستة تدخل اللعبة عبر `native/tools/moves.cjs`. تحتاج `pip install bpy scipy pillow`، ومجلد عمل في المتغير `BL`
(انسخ إليه `ball.webp` و`crowd.webp` من `public/football/a` بصيغة png).

- `rigdump.py` : يقرأ هيكل الحارس وأوزانه إلى `rig.npz`
- `dive.py` : يحسب الحركة (مفاتيح + فيزياء مركز الثقل + تثبيت القدم واليد) إلى `mo.npz`
- `film.py A|B|C من إلى` : يصور لقطة إلى `f/`
- `saves.py mid2|mid1|high2|high1|low2|low1` : تصدية واحدة إلى `b_<الاسم>.json` بصيغة التسجيلات (مجلد الخرج في `OUT`، واللعبة تقرؤه من `football-assets/animations/blender/`). الكرة عند الثانية 1.6
