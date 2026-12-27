# خادم «صافرة»

الخادم يشغّل ملفات `public/football` نفسها (المحرك)، فهو الحكم الوحيد: الهاتف يرسل اتجاه العصا والأزرار فقط.

```sh
cd server/football && npm install
PORT=8090 node index.js                                   # تجربة محلية، والبيانات في الذاكرة
DATA_FILE=data.json PORT=8090 node index.js               # تجربة محلية مع حفظ في ملف
DATABASE_URL=postgres://… PORT=8090 node index.js         # التشغيل الحقيقي؛ ينشئ الجداول من schema.sql
```

ثم افتح `http://localhost:8090/?server=ws://localhost:8090`. وعند النشر ضع عنوان الخادم (`wss://…`) في `public/football/netcfg.js` وأعد بناء التطبيق.

| الملف | عمله |
|---|---|
| `index.js` | الحسابات، البحث عن خصم حسب المستوى، غرف الأصدقاء، حدود الرسائل |
| `room.js` | حساب المباراة 60 مرة/ث، تعويض التأخير، الانقطاع والعودة، النتيجة |
| `store.js` `schema.sql` | PostgreSQL، أو ملف للتجربة |
| `engine.js` | تحميل المحرك المشترك |

لا بريد ولا كلمة سر: لكل جهاز مفتاح عشوائي، والخادم يحفظ بصمته فقط (SHA-256).

الاختبار: `node tests/football/net.cjs` (وسيط يضيف 150–200 م.ث ويقطع الاتصال). ومع `DATABASE_URL` يختبر PostgreSQL.
