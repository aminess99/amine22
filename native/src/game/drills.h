/* تمارين التدريب: الاسم، والشرح في القائمة، والتلميح أول التمرين، ورسالة كل نتيجة. قواعدها في engine/gameplay/Training.js */
#pragma once
#include "state.h"
namespace Drills {
struct Drill { const char *id, *name, *sub, *hint; };
inline const Drill LIST[] = {
  {"freekick", "ضربات حرة", "فوق الحائط أو حوله", "وجّه بالعصا، ثم اضغط تسديد واسحب لنوعها"},
  {"corner", "ركنيات", "عرضية إلى رأس زميلك", "وجّه بالعصا، ثم اضغط عرضية"},
  {"pen", "ركلات جزاء", "سدّد إلى الزاوية", ""},
  {"keep", "صدّ ركلات الجزاء", "أنت الحارس", ""},
  {"duel", "انفراد بالحارس", "سجّل قبل أن يلحقوا بك", "وحدك أمام الحارس: سجّل"},
  {"dribble", "مراوغة", "تجاوز مدافعَين وسجّل", "تجاوز المدافعَين وسجّل"},
  {"defend", "دفاع", "اقطع الكرة قبل التسديد", "اقطع الكرة قبل أن يسدد"},
  {"", "تدريب حر", "ملعب فارغ وكرة", "تدريب حر: تحرّك وسدّد"}};
inline const Drill *find(const std::string &id) { for (auto &d : LIST) if (id == d.id) return &d; return nullptr; }
inline std::string result(const std::string &kind, const std::string &r) {
  bool def = kind == "defend", gk = kind == "keep"; if (r == "goal") return def || gk ? "هدف عليك" : "هدف!"; if (r == "time") return def ? "صمدت!" : "انتهى الوقت"; if (r == "foul") return def ? "خطأ عليك" : "خطأ على لاعبك، تُعاد المحاولة"; if (r == "offside") return "تسلل";
  if (r == "miss") return def ? "خرجت الكرة، أحسنت" : gk ? "سدّدها خارج المرمى" : kind == "pen" ? "خارج المرمى" : "خرجت الكرة"; if (def) return "قطعت الكرة!"; if (r == "save") return gk ? "تصدٍّ رائع!" : "تصدّى لها الحارس"; return "ضاعت الكرة"; }
}
