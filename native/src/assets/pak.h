/* نظام الملفات: رزمة واحدة فيها كل ملفات اللعبة، تُقرأ في مكانها بلا نسخ */
#pragma once
#include <cstdint>
#include <cstring>
#include <string>
struct File { const uint8_t *p = nullptr; int n = 0; };
bool pakOpen(const uint8_t *p, size_t n);
/* must: سجّل خطأ إن غاب الملف */
File pakFile(const char *name, bool must = true); extern std::string pakErr;
struct Rd { const uint8_t *p; int i() { int v; memcpy(&v, p, 4); p += 4; return v; } float f() { float v; memcpy(&v, p, 4); p += 4; return v; } void fs(float *o, int n) { memcpy(o, p, n * 4); p += n * 4; } void is(int *o, int n) { memcpy(o, p, n * 4); p += n * 4; } std::string s(int n = 16) { std::string r((const char *)p); p += n; return r; } };
