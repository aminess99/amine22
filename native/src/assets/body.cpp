#include "body.h"
#include "../json.h"
#include <cstring>
static uint32_t u32(const Bytes& b) { uint32_t n; memcpy(&n, b.data(), 4); return n; }
Str headOf(const Bytes& b) { return Str(std::string((const char*)b.data() + 4, u32(b))); } size_t dataAt(const Bytes& b) { return 4 + u32(b); }
static Arr<int16_t> i16(const Bytes& b) { size_t o = dataAt(b), n = (b.size() - o) / 2; std::vector<int16_t> v(n); memcpy(v.data(), b.data() + o, n * 2); return Arr<int16_t>(std::move(v)); }
/* con رقم في مقاطع الجري وقائمة في سواها: للرقم اسم آخر */
static Str cgFix(const Str& s) { std::string t = s.s(), o; o.reserve(t.size() + 16); for (size_t i = 0; i < t.size();) { if (!t.compare(i, 6, "\"con\":") && i + 6 < t.size() && isdigit((unsigned char)t[i + 6])) { o += "\"cg\":"; i += 6; } else o += t[i++]; } return Str(o); }
Ref<g::LoadBody> bodyOf(const Bytes& h, const Bytes& mv, const Bytes& mo) { return g::loadBody(headOf(h), cgFix(headOf(mv)), i16(mv), headOf(mo), i16(mo)); }
