# صافرة C++

محرك خاص بلا Unreal ولا Unity: ‏C++20 وOpenGL ES 3. اللعبة الأصلية بجافاسكربت في `public/football` باقية كما هي.

| المجلد | النظام |
|---|---|
| `src/systems/player` | اللاعبون: التحكم، المراوغة، الالتحام، الإصابات، التبديل بينهم |
| `src/systems/ball` · `passing` · `shooting` | فيزياء الكرة · التمرير · التسديد |
| `src/systems/goalkeeper` · `team` | ذكاء الحارس · ذكاء الفريق والتكتيك |
| `src/systems/match` | مدير المباراة وقوانينها |
| `src/systems/animation` | الحركات ومطابقتها |
| `src/systems/multiplayer` | مكان اللعب الجماعي (غير مبني في نسخة C++) |
| `src/controls` · `src/camera` · `src/hud` | الأزرار والعصا · الكاميرا · شاشة المباراة |
| `src/render` · `src/ui` | الرسم · الكتابة والقوائم |
| `src/render/env.cpp` · `contact.cpp` · `beams.cpp` · `post.cpp` | خريطة الانعكاس · ظلال التلامس والكشافات · حزم الضوء · ألوان البث وتمويه الحركة |
| `src/audio` | المازج، أصوات الملعب، المعلق بالعربية والإنجليزية، موسيقى القوائم |
| `src/cinema` | التقديم، الإعادة، التبديل، نهاية المباراة |
| `src/game` | سير المباراة وربط الأنظمة |
| `settings/*.json` | أرقام الكاميرات والتحكم والمباراة: تُعدَّل بلا لمس الكود |

- أول بناء: `./build_assets.sh` ثم `ANDROID_NDK=... ./build.sh` ← `build/safara-cpp.apk`
- بعد تغيير `settings/`: ‏`python3 tools/data.py && python3 -I tools/tex.py` ثم `./build.sh`
- الفحص على الحاسوب: `./run.sh out/ 1600 720 act:play act:start bot:20 shot:a` (الأوامر في `src/main_desktop.cpp`)
- شكل الصورة: `settings/graphics.json` لكل وقت (نهار، غروب، ليل، مطر). الجودات ثلاث: خفيفة ومتوسطة وعالية (`R::quality`)
- السماوات: صور HDRI حقيقية من polyhaven.com برخصة CC0، تُحضَّر بـ `tools/sky.py` إلى `art/sky_*.webp`
- الجهد والعودة خلف الكرة: `team.effort` و`team.line.deep`، والتمرير قبل وصول الخصم: `ball.decide.soon`، ورأسية الزميل: `player.air.pass`، وتقدم الحارس: `keeper.out.far`، كلها في `engine/config.js`. الأرقام من بيانات Metrica Sports المفتوحة (github.com/metrica-sports/sample-data)
- البينيات: النظام في `engine/ai/ThroughBallAI.js` وأرقامه في `CFG.ball.thru`. التجربة: `thru:0` أرضية، `thru:1` ملتفة، `thru:2` مرفوعة
- سرعة الكرة وبقاؤها في الملعب: `GRIP` و`rollV` و`loftIn` في `engine/physics/BallPhysics.js`، والأرقام في `CFG.ball.pass`. الذهاب إلى الكرة القريبة: `stepIn` في `BallSeekingAI.js`
- حركات C18: أمر `feel:0` إلى `feel:11` يعرض كل استلام أو تمريرة جديدة وحدها
- المطابقة مع نسخة جافاسكربت: `test/build.sh && test/all.sh`
- الحركات: `anim/moves.bin` خاص بهذه النسخة (زوايا مفاصل اللعبة فقط). يُصنع بـ `node tools/moves.cjs` من تسجيلات Mixamo ‏(78 حركة) محوّلة بـ `tools/mixamo.mjs`؛ ملفات FBX الأصلية لا تُرفع إلى المستودع
- مطابقة الحركة: `anim/motion.bin` يُصنع بـ `node tools/motion.cjs`: قاعدة النسخة 2.23 مع هرولات Mixamo في كل الاتجاهات والحركة الجانبية والدوران من الوقوف.
