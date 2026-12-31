# أنظمة اللعبة
كل نظام مجلد مستقل، وله ترويسة واحدة (`<النظام>.h`). مولّدة من `public/football` بأداة `native/jsc`: عدّل المصدر ثم أعد التوليد.

| المجلد | المسؤولية |
|---|---|
| `player/` Player System | الحركة والمراوغة والالتحام والقوائم والإصابات وأوامر المستخدم وتبديل اللاعب |
| `ball/` Ball Physics System | الطيران والارتداد والدوران والاستلام وحالة الاستحواذ |
| `passing/` Passing System | التمرير والبينيات |
| `shooting/` Shooting System | التسديد ونوعه |
| `goalkeeper/` Goalkeeper AI | التمركز والارتماء والتوزيع |
| `team/` Team AI | التكتيك والقرار والضغط والدفاع والتحرك بلا كرة |
| `match/` Match Manager | الوقت والحالات والقوانين والركلات الثابتة، وتمارين التدريب (`Training`) |
| `multiplayer/` Multiplayer System | محجوز، موقوف الآن |
| `settings/` | كل الأرقام القابلة للضبط (من `config/*.json` و`tune.js`) والفرق |
| `core/` | السجلات المشتركة والنصوص |

    cd native/jsc && node jsc.cjs emit          # توليد
    cd native/test && ./build.sh && ./all.sh 1 12 60   # مطابقة رقماً برقم مع نسخة JavaScript
