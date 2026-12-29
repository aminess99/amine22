/* مجموعات الأزرار: لكل حالة في المباراة أزرارها، ولا تجتمع أزرار الهجوم والدفاع */
#pragma once
#include <string>
#include <utility>
#include <vector>
namespace Ctl {
enum Key { SHOOT, PASS, THROUGH, LOB, SPRINT, SKILL, DASH, KEYS };
/* الأمر: ~ شحن قوة ثم تنفيذ عند رفع الإصبع، + يعمل ما دام مضغوطاً، وغير ذلك فوراً.
   السحبات (u أعلى، d أسفل، l r الجانبان، D أسفل بعيداً): كلمة = نوع اللعبة، > أمر آخر عند الرفع، ! أمر فوري، + يعمل أثناء السحب */
using Swipes = std::vector<std::pair<char, const char *>>;
struct Btn { const char *name = nullptr, *cmd = ""; Swipes sw; bool more = false; };
struct Set { Btn b[KEYS]; };
inline const Swipes SH{{'l', "curve"}, {'r', "curve"}, {'u', "chip"}, {'d', "low"}, {'D', "power"}}, PS{{'u', ">lob"}, {'d', "power"}, {'l', "one"}, {'r', "one"}};
inline const Btn HIGH{"عالية", "lob~", {}, true}, RUN{"اندفاع", "+sprint", {{'l', "!skill"}, {'r', "!skill"}, {'u', "!skill"}, {'d', "!skill"}}}, SHOT{"تسديد", "shoot~", SH}, PASS_{"تمرير", "pass~", {}};
/*                       SHOOT, PASS, THROUGH, LOB, SPRINT, SKILL, DASH */
inline const Set ATT{{SHOT, {"تمرير", "pass~", PS}, {"بينية", "through~", {{'u', "chip"}, {'d', "power"}}}, {"عالية", "lob~", {{'d', "low"}}, true}, RUN, {"مهارة", "skill", {}, true}, {"انطلاقة", "dash", {}, true}}};
/* الكرة معنا في ثلثنا الدفاعي: «تسديد» يصير «إبعاد» */
inline const Set OWN{{{"إبعاد", "clear"}, ATT.b[PASS], ATT.b[THROUGH], ATT.b[LOB], RUN, ATT.b[SKILL], ATT.b[DASH]}};
inline const Set DEF{{{"تدخل", "tackle", {{'d', "!slide"}, {'l', "!slide"}, {'r', "!slide"}, {'u', "!slide"}}}, {"ضغط", "+press", {{'u', "+double"}}}, {"مواجهة", "+jock"}, {"تبديل", "switch"}, {"اندفاع", "+sprint"}, {"انزلاق", "slide", {}, true}, {"ثنائي", "+double", {}, true}}};
inline const Set QUICK{{{}, {"تنفيذ سريع", "quick"}}};
/* الكرات الثابتة: لكل نوع أزراره */
inline const Set CORNER{{{"عرضية", "lob~"}, {"قصيرة", "pass~"}, {}, HIGH}}, FREE{{SHOT, PASS_, {"عالية", "lob~"}, HIGH}}, FAR_{{{"طويلة", "lob~"}, PASS_, {}, HIGH}}, THROW{{{"رمية بعيدة", "lob~"}, {"رمية", "pass~"}, {}, HIGH}};
/* كرة ثابتة للخصم: ما تضغطه هنا يعمل لحظة تنفيذها */
inline const Set WAIT{{{}, {"ضغط", "+press"}, DEF.b[THROUGH], DEF.b[LOB], DEF.b[SPRINT]}};
/* ركلات الترجيح: المسدد يصوّب بالعصا ثم يشحن. الحارس يختار جهة القفز وارتفاعه */
inline const Set PEN{{{"تسديد", "shoot~", {{'u', "chip"}, {'d', "low"}, {'D', "power"}}}}}, KEEP{{{"عالياً", "kh"}, {"يسار", "kl"}, {}, {}, {"يمين", "kr"}}}, NONE{};
/* أسماء الأزرار بالإنجليزية لمن يختارها */
inline const std::pair<const char *, const char *> EN[] = {{"تسديد", "Shoot"}, {"تمرير", "Pass"}, {"بينية", "Through"}, {"عالية", "Lofted"}, {"اندفاع", "Dash"}, {"مهارة", "Skill"}, {"انطلاقة", "Burst"}, {"إبعاد", "Clear"}, {"تنفيذ سريع", "Quick"}, {"تدخل", "Tackle"}, {"مواجهة", "Match-up"}, {"ضغط", "Pressure"}, {"تبديل", "Switch"}, {"انزلاق", "Slide"}, {"ثنائي", "Double"}, {"عرضية", "Cross"}, {"قصيرة", "Short"}, {"طويلة", "Long"}, {"رمية بعيدة", "Long throw"}, {"رمية", "Throw"}, {"عالياً", "High"}, {"يسار", "Left"}, {"يمين", "Right"}, {"مقوسة", "Curl"}, {"ساقطة", "Chip"}, {"أرضية", "Low"}, {"قوية", "Power"}, {"مرّر وانطلق", "One-two"}};
}
