/* الحفظ على الجهاز: كل سجل ملف JSON واحد. الكتابة إلى ملف مؤقت ثم استبدال، فلا يتلف الحفظ إن انقطعت */
#pragma once
#include "../json.h"
#include <string>
namespace Store {
extern std::string dir; /* فارغ: لا حفظ */ bool put(const char *name, const std::string &s); std::string get(const char *name);
template <class T> void write(const char *n, const T &v) { std::string o; outJ(o, v); put(n, o); } template <class T> bool read(const char *n, T &v) { std::string s = get(n); return !s.empty() && s[0] == '{' && mergeJ(v, s); }
std::string b64(const std::string &s); std::string unb64(const std::string &s);
}
