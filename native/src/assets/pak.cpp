#include "pak.h"
static const uint8_t *pak = nullptr; std::string pakErr;
bool pakOpen(const uint8_t *p, size_t n) { pakErr.clear(); if (n < 8 || memcmp(p, "SFPK", 4)) { pakErr = "رزمة تالفة"; return false; } pak = p; return true; }
File pakFile(const char *name, bool must) { int c; memcpy(&c, pak + 4, 4); for (int i = 0; i < c; i++) { const uint8_t *e = pak + 8 + i * 40; if (!strncmp((const char *)e, name, 32)) { int o, n; memcpy(&o, e + 32, 4); memcpy(&n, e + 36, 4); return {pak + o, n}; } } if (must) pakErr = std::string("ملف ناقص: ") + name; return {}; }
