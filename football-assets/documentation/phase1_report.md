# المرحلة 1: حركات Motion Capture المجانية

**النتيجة:** 93 حركة مسجلة من بشر، نُزّلت فعلاً وفُحصت. كلها تُحمَّل وتعمل في three.js r159 عبر `GLTFLoader` و`AnimationMixer`.
الجري والتوقف والدوران والتسديد والسقوط والنهوض متوفرة. **المراوغة والاستلام والرأسية والانزلاق وارتماء الحارس غير متوفرة في المصادر المفتوحة التي وصلنا إليها.**

## المصادر المستعملة

| المصدر | الترخيص | تجاري | ما أخذناه |
|---|---|---|---|
| [CMU Graphics Lab](https://mocap.cs.cmu.edu/) عبر [نسخة GLB](https://huggingface.co/datasets/rxr1/cmu-mocap-glb) | «free for all uses»، يُسمح داخل منتج يباع، ويُمنع بيع بيانات الحركة وحدها | نعم | 83 حركة |
| [100STYLE](https://www.ianxmason.com/100style/) عبر [نسخة GLB](https://huggingface.co/datasets/codepawl/100style-glb) | CC BY 4.0، مع ذكر «The 100STYLE Dataset - Ian Mason» | نعم | 10 حركات |

نص شروط CMU قُرئ من نسخة منقولة ([LICENSE.md](https://huggingface.co/datasets/EntVista/metrixel-cmu-mocap-clean/blob/main/LICENSE.md))، لأن موقع CMU غير متاح من بيئة العمل. يُراجع الموقع الأصلي قبل النشر.

## ما وجدناه وما ينقص

✓ متوفر، ◐ جزئي، ✗ غير موجود.

| القسم | ✓ | ◐ | ✗ |
|---|---|---|---|
| الجري | Idle, Walking, Jogging, Running, Acceleration, Deceleration, Stop, Turn 90, Side, Backward | Sprinting (أعلى سرعة 4.7 م/ث، واللاعب الحقيقي 7–9)، Turn 45 (انحراف 15–40°) | Turn 180 |
| الكرة | Powerful Shot، Right Foot | Long Pass (من التسديدات)، Volley (ركلات بلا كرة)، Jumping Header (قفز بلا كرة)، Left Foot (بعكس اليمنى) | Slow/Fast Dribbling, Ball Control, First Touch, Chest, Thigh, Short Pass, Through Pass, Curved Shot, Standing Header |
| المهارات | | | كلها |
| الالتحام | Trip, Falling Forward, Falling Backward, Getting Up | Shoulder Challenge (اصطدام أثناء المشي)، Interception، Falling Sideways | Sliding Tackle |
| الحارس | Side Steps | Idle, Catching, Throwing, Goal Kick | كل الارتماءات، Punching |
| الاحتفالات | Goal, Running, Protest, Sadness | Disappointment | Team Celebration |

## ما يسد النقص

| المصدر | الترخيص | الحالة |
|---|---|---|
| [Anderson Rohr – Soccer](https://andersonrohr.gumroad.com/l/mocap_pack5): 21 حركة FBX بسرعة 60 إطاراً، فيها مراوغة وتنطيط وركلات وجزاء واحتفالات وتصديات حارس | مجاني تجارياً بلا ذكر المصدر؛ يُمنع إعادة نشر الحزمة منفصلة | **لم يُنزَّل**: Gumroad يحتاج تنزيلاً يدوياً |
| [Rokoko – 12 رياضية](https://www.rokoko.com/resources/rokoko-mocap-12-free-sports-animations) | مجاني تجارياً حسب صفحتهم | لم يُنزَّل، ولم نتأكد أن فيها كرة قدم |
| [Mixamo](https://www.mixamo.com/): حركات مساعدة | مجاني داخل الألعاب؛ يُمنع توزيع الملفات الخام | لم يُنزَّل: يحتاج حساب Adobe |
| ما لا يوجد في أي مصدر | — | نبقي حركاتنا المكتوبة الحالية، وهي تغطي هذه الحالات |

ملفات Rohr وMixamo الخام **لا توضع في هذا المستودع لأنه عام**؛ تُدمج في ملف اللعبة فقط.

## مصادر مرفوضة

| المصدر | السبب |
|---|---|
| Cosindra | مولَّدة بالذكاء الاصطناعي (NVIDIA Kimodo) وليست مسجلة من بشر. ترخيصها تجاري، فتبقى احتياطاً |
| BONES-SEED | يحتاج رخصة تجارية منفصلة ويمنع إعادة التوزيع |
| OmniContact (فيه ركل كرة)، eyesjapan، Bandai-Namco | CC BY-NC: غير تجاري |
| LAFAN1 | النسخ المرخّصة منه NC أو بلا ترخيص واضح |
| حزم CGTrader لكرة القدم | مدفوعة أو ترخيصها غير واضح |
| `CMU 104_01` | فيها قفزة خاطئة في التسجيل (16 م/ث)؛ حُذفت |

## الفحص

- إطار لمس الكرة **تقدير آلي**: أقصى سرعة للقدم في التسديدات، وأعلى نقطة في القفز. لا توجد كرة مسجلة في البيانات.
- سرعة القدم في التسديدات الست: 9.4 إلى 11.8 م/ث، وكلها باليمنى.
- هيكلان عظميان: CMU و100STYLE، ووضعيتهما المرجعية في `animations/skeleton/`.
- شُوهدت 36 حركة رسماً متتابعاً (`preview_*.png`)، وفُحصت البقية آلياً فقط.

## الملفات

`clips.json` الاختيار · `animation_manifest.json` المدة والسرعة والدوران · `contact_frames.json` · `asset_licenses.csv` · الحركات نفسها يعيد تنزيلها `python3 tools/football/mocap.py`.

## ما دخل اللعبة (2.1)

`node tools/football/moves.cjs` ينقل التسجيلات إلى هيكل لاعبينا ويكتب `public/football/a/moves.bin` (43 ك.ب). الخطأ الوسطي في اتجاه الأطراف نحو درجة أو أقل.

| في اللعبة | التسجيل |
|---|---|
| المشي والجري (حتى نحو 3.6 م/ث) | 07_01، 09_01 |
| الجري الأسرع | الجذع والذراعان من 09_01 مكبّرة، والساقان من منحنياتنا |
| ثلاث تسديدات وتمريرة طويلة | 10_02، 10_06، 10_03، 11_01 |
| التعثر والتدحرج، والسقوط على الظهر | 128_11، 90_17 (النهوض من منحنياتنا) |
| الوقوف المسترخي والمتأهب | 111_28، 140_07 |
| الانطلاق والكبح والانعطاف والمواجهة | متوسط وضعية الجسم من 23 تسجيلاً، فوق خطوة الجري نفسها |

جُرّبت ولم تصلح: 79_69 و79_71 (فرح وحزن بوقفة مائلة)، و127_24 (وقوف على اليدين).

## ما دخل اللعبة (2.2): حزمة كرة القدم

المصدر: [Anderson Rohr – Free mocap pack 05: Soccer](https://andersonrohr.gumroad.com/l/mocap_pack5). مجانية للمشاريع التجارية، بلا ذكر إلزامي للمصدر، ويُمنع إعادة توزيع الملفات نفسها أو بيعها. لذلك بقيت الملفات الأصلية والمحوّلة خارج المستودع، وفي اللعبة زوايا مفاصل مقصوصة على هيكل لاعبينا فقط.

التحويل: `THREE_DIR=<مجلد three@0.159> node tools/football/fbx.mjs <مجلد ملفات iclone>` ثم `node tools/football/moves.cjs`.

| في اللعبة | الملف |
|---|---|
| ثلاث تسديدات جديدة (صارت ستاً) | 09 Power Kick (معكوسة إلى اليمنى)، 10 و11 Penalty Kick |
| التمريرة القصيرة | 08 Side Foot Kick |
| افتكاك الكرة (حركتان) | 18 و19 Defending |
| وقفة المدافع المواجه | 18 Defending 01 |
| خداع المراوغ، وانحناء الجسم مع الكرة | 02 Dribble 02، ومتوسط 01 و02 و03 |
| الحارس: الانتظار، تصدٍّ عالٍ، تصدٍّ منخفض، التقاط من الأرض ومن الهواء | 15 و16 و17 Goalkeeper Save |
| رمية التماس | 07 Throw In |
| ثلاثة احتفالات | 12 و13 و14 Goal Celebration |
| الحكم يرفع البطاقة | 20 و21 Card |

لم تُستعمل: 04 و05 و06 Juggling (تنطيط).
