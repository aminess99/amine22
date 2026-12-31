# تجربة: حركة حارس مصنوعة بالكود في Blender

لا تدخل في اللعبة. تحتاج `pip install bpy scipy pillow`، ومجلد عمل في المتغير `BL`
(انسخ إليه `ball.webp` و`crowd.webp` من `public/football/a` بصيغة png).

- `rigdump.py` : يقرأ هيكل الحارس وأوزانه إلى `rig.npz`
- `dive.py` : يحسب الحركة (مفاتيح + فيزياء مركز الثقل + تثبيت القدم واليد) إلى `mo.npz`
- `film.py A|B|C من إلى` : يصور لقطة إلى `f/`
