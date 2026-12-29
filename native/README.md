# تجربة «صافرة» بلغة C++

نسخة صغيرة منفصلة للمقارنة على الهاتف مع اللعبة الحالية (JavaScript). لا تمسّ `public/football` بشيء.

- `src/game.cpp` الرسم واللعب، `src/shaders.h` برامج البطاقة، `src/main_android.cpp` مدخل الهاتف، `src/main_desktop.cpp` تشغيل بلا شاشة للفحص.
- المباراة المعروضة **مسجّلة من محرك اللعبة نفسه** (`tools/match.cjs`)، وليست ذكاءً اصطناعياً مكتوباً بـ C++. زر «العب بيدك» وحده تفاعلي: لاعب وكرة وحارس.
- النماذج والملعب والصور من ملفات اللعبة (`tools/bake.cjs`، `paint.cjs`، `tex.py`).

```bash
./build_assets.sh                       # يصنع build/assets/game.pak
./run.sh out 1280 592 0,1,1,1,0,20,3    # صورة: كاميرا,نسخ,ضوء,جودة,لعب,ثانية,لقطات
ASAN=1 ./run.sh out 320 148 fuzz 400    # لمس عشوائي مع فحص الذاكرة
./run.sh out 1280 592 hand 1            # يلعب وحده ويعد الأهداف
./run.sh out 1280 592 bench             # زمن حساب اللاعبين
ANDROID_NDK=... ./build.sh              # build/safara-cpp.apk
```
