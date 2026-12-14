# ملعب الحسن الثاني — المشروع الكامل

الفيديو النهائي: `outputs/stadium/stadium_final_v4.mp4` (4:51، 1080p30). الترجمة: `outputs/stadium/stadium_subtitles_ar.srt`.

## التركيب

| الجزء | الملفات | كيفاش كيتصيّب |
|---|---|---|
| المقدمة 3D (0:00–0:27) | `stadium/3d/hook.html` + `stadium.js` | Three.js فـ Chrome headless عبر `render.mjs`، النتيجة `hook_video_final.mp4` |
| صوت المقدمة | `stadium/vo/hook_mix2.wav` | جاهز |
| لقطات 3D ديال الجزء الرئيسي | `stadium/main/main.html?shot=<teaser|orbit|plane|night|panel>&dur=<s>` | `render.mjs`، النتيجة كتمشي لـ `hfs/full/assets/clips/` |
| الجزء الرئيسي (0:27–4:51) | `hfs/gen_full.py` كيكتب `hfs/full/` | HyperFrames 0.10.41 |
| صوت الجزء الرئيسي | `stadium/mix_full.py` (VO + موسيقى + SFX) | كيكتب `hfs/full/assets/audio.wav` |

## الأوامر

```bash
# 0) التبعيات (مرة وحدة)
cd stadium && npm install && cp -r node_modules 3d/ && cp -r node_modules main/ && cd ..
#    + ffmpeg و Chrome/Chromium (playwright)

# 1) المقدمة 3D
cd stadium/3d && PAGE=hook.html OUT=hook_video.mp4 node render.mjs && cd ../..

# 2) لقطة 3D (مثال)
cd stadium/main && PAGE='main.html?shot=panel&dur=2.7' OUT=clips/panel.mp4 node render.mjs && cd ../..

# 3) الجزء الرئيسي
cd hfs/full && python3 ../gen_full.py && cd ../../stadium && python3 mix_full.py && cd ../hfs/full
npx --yes hyperframes@0.10.41 check && npx --yes hyperframes@0.10.41 render -o ../main.mp4

# 4) التجميع
ffmpeg -i stadium/3d/hook_video.mp4 -i stadium/vo/hook_mix2.wav -i hfs/main.mp4 \
  -filter_complex "[0:v][1:a][2:v][2:a]concat=n=2:v=1:a=1[v][a]" -map "[v]" -map "[a]" \
  -c:v libx264 -crf 17 -pix_fmt yuv420p -c:a aac -b:a 256k -movflags +faststart final.mp4
```

بلا GPU: Chrome كيحتاج `--use-gl=angle --use-angle=swiftshader-webgl --enable-unsafe-swiftshader` (موجودين فـ `render.mjs`).
مع GPU (بحال Modal): بدل هاد الـ flags بـ GPU حقيقي، و`render.mjs` كيقبل `F0`/`F1` باش تقسم الصور على عدة أجهزة.

## ملاحظات
- `sfx/mixkit/` مقطوعين لـ 6.5 ثانية (الميكس كيستعمل غير أول 6 ثواني).
- `stadium/vo/gen.py` و `stadium/main/ai/muse.py` كيعيطو لـ OpenRouter بمفتاح وهمي (`Bearer x`): الپروكسي كيزيد المفتاح الحقيقي.
- حقوق الصور: `outputs/stadium/youtube_description.txt`.

## التصيّب على Modal (GPU)

`modal/render_modal.py`: صورة فيها Node 22 + Chromium (playwright) + ffmpeg + hyperframes@0.10.41 + three@0.170.0، الدوال على `T4` (بدّل بـ `STADIUM_GPU=L4`)، `min_containers=0` يعني ما كاين حتى جهاز شاعل ديما.

```bash
pip install 'modal[api-proxy-support]'          # فـ Claude Code cloud خاص python-socks باش يدوز من الپروكسي
export SSL_CERT_FILE=/root/.ccr/ca-bundle.crt    # غير فـ Claude Code cloud
modal run modal/render_modal.py::probe          # شوف واش WebGL كيمشي على NVIDIA ولا SwiftShader
modal run modal/render_modal.py::test_panel     # لقطة panel (2.7s) + الوقت لكل صورة
modal run modal/render_modal.py::full --hook-chunks 6 --main-chunks 12
```

النتيجة فـ `out_modal/final.mp4` + `out_modal/report.json` (الأوقات والتكلفة التقريبية).
`render.mjs` ولّا كيقبل `GL_ARGS` (flags ديال Chrome) و `CHROME_PATH`؛ بلاهم كيبقى على SwiftShader بحال قبل.
الجزء الرئيسي كيتقسم بـ `hyperframes render --start/--end`، والصوت ديالو كيتزاد من `assets/audio.wav` مرة وحدة من بعد الجمع.
