# ربط Habibi-TTS بموقعك على Replit

Replit ما فيهش كرت شاشة، لذلك النموذج يشتغل على **Modal** (سيرفر GPU تدفع فيه غير على الثواني اللي خدم فيها)، وموقعك على Replit يعيّط ليه.

```
الزبون ← موقعك على Replit (/api/tts) ← Modal GPU (Habibi) ← ملف صوت WAV
```

## الخطوة 1: حساب Modal
1. سجّل في https://modal.com (كاين رصيد مجاني شهري حسب الخطة، شوف صفحة الأسعار ديالهم).

## الخطوة 2: صوت مرجعي
1. سجّل مقطع صوت نقي **6 حتى 10 ثواني** (بلا موسيقى ولا ضجيج)، سمّيه `karim.wav`، وحطّو فمجلد `habibi_server/voices/`.
2. فملف `voices/voices.json` بدّل النص بالكلام اللي قلتي فالتسجيل **بالضبط**.
3. تقدر تزيد أصوات أخرى بنفس الطريقة (اسم جديد + ملف + نص).

> استعمل غير أصوات عندك الحق فيها (صوتك أو بموافقة كتابية من صاحب الصوت).

## الخطوة 3: النشر من Replit Shell
افتح **Shell** فـ Replit (فين كاين هاد المجلد) واكتب:
```bash
pip install modal
modal setup                     # كيعطيك رابط، افتحو ووافق
modal secret create habibi-api-key API_KEY=اكتب_هنا_مفتاح_طويل_وسري
cd habibi_server
modal deploy habibi_api.py
```
فالأخير كيبان ليك رابط بحال:
`https://xxxx--habibi-tts-api-habibitts-web.modal.run`

## الخطوة 4: Secrets فـ Replit
فـ **Tools ← Secrets** زيد:
- `HABIBI_URL` = الرابط اللي ظهر
- `HABIBI_API_KEY` = نفس المفتاح اللي حطيتي فالخطوة 3

## الخطوة 5: الربط مع الموقع
فمجلد `replit_examples/`:
- `node_example.js` إلا كان موقعك Node.js / Express
- `python_example.py` إلا كان موقعك Python / Flask
- `frontend_example.html` مثال لواجهة: نص + اختيار اللهجة + زر + مشغّل الصوت

## الـ API
| الطريقة | الرابط | الوصف |
|---|---|---|
| GET | `/health` | فحص |
| GET | `/voices` | الأصوات واللهجات المتاحة |
| POST | `/tts` | `{"text","dialect","voice","speed"}` ← WAV |
| POST | `/tts-clone` | form-data: `text, dialect, ref_text, speed` + ملف `ref_audio` ← WAV |

كل الطلبات خاصها الهيدر `x-api-key`.

## اللهجات المفعّلة (مسموح تجاريًا، Apache-2.0)
`MSA` الفصحى، `EGY` المصرية، `IRQ` العراقية، `MAR` المغربية، `ALG` الجزائرية.

النموذج الموحّد والسعودية والإماراتية **ماشي مفعّلين** حيت الرخصة ديالهم غير تجارية (CC-BY-NC-SA).

## ملاحظات
- أول طلب بعد مدة كياخد **1 حتى 3 دقايق** (تشغيل السيرفر وتحميل النموذج). من بعد كيولي سريع، والسيرفر كيبقى شاعل 5 دقايق بعد آخر طلب.
- الثمن: GPU نوع L4، كتخلص غير على الوقت اللي خدام فيه. شوف الأسعار فـ modal.com/pricing.
- إلا بغيتي تبدّل الـ GPU ولا الوقت: عدّل `gpu="L4"` و `scaledown_window` فـ `habibi_api.py`.
