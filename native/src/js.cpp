#include "js.h"
#include <unordered_map>
#include <string_view>
#include <cstdio>
#include <cstdlib>
const StrO* strIntern(const char* p, size_t n) { static std::unordered_map<std::string_view, StrO*> M; std::string_view k(p, n); auto it = M.find(k); if (it != M.end()) return it->second; StrO* o = new StrO{std::string(p, n), true}; for (char c : o->s) if (c & 128) o->ascii = false; M.emplace(std::string_view(o->s), o); return o; }
/* مواضع بداية كل حرف */
static std::vector<int> cps(const std::string& s) { std::vector<int> v; for (size_t i = 0; i < s.size(); i++) if ((s[i] & 0xC0) != 0x80) v.push_back((int)i); v.push_back((int)s.size()); return v; }
Num Str::len() const { return !p ? 0 : p->ascii ? (Num)p->s.size() : (Num)cps(p->s).size() - 1; }
Str Str::slice(Num a, Num b) const { if (!p) return *this; std::vector<int> v; Num n = len(); if (b != b) b = n; if (a < 0) a = std::max(0., n + a); if (b < 0) b = std::max(0., n + b); a = std::min(a, n); b = std::min(b, n); if (b <= a) return Str(""); if (p->ascii) return Str(p->s.substr((size_t)a, (size_t)(b - a))); v = cps(p->s); int x = v[(size_t)a], y = v[(size_t)b]; return Str(p->s.substr((size_t)x, (size_t)(y - x))); }
Num Str::code(Num i) const { std::string c = slice(i, i + 1).s(); if (c.empty()) return NaN_; unsigned char a = (unsigned char)c[0]; if (a < 128) return a; auto q = [&](size_t k) { return (unsigned char)c[k] & 63; }; if (a < 224) return (a & 31) << 6 | q(1); if (a < 240) return (a & 15) << 12 | q(1) << 6 | q(2); int u = ((a & 7) << 18 | q(1) << 12 | q(2) << 6 | q(3)) - 65536; return 0xD800 + (u >> 10); }
Str Str::trim() const { const auto& a = s(); size_t i = 0, j = a.size(); while (i < j && (unsigned char)a[i] <= 32) i++; while (j > i && (unsigned char)a[j - 1] <= 32) j--; return Str(a.substr(i, j - i)); }
Str Str::replace(Str a, Str b) const { std::string t = s(); auto k = t.find(a.s()); if (k != std::string::npos) t.replace(k, a.s().size(), b.s()); return Str(t); }
Str Str::padStart(Num n, Str f) const { std::string t = s(); Num l = len(); while (l++ < n) t = f.s() + t; return Str(t); }
Str Str::upper() const { std::string t = s(); for (char& c : t) if (c >= 'a' && c <= 'z') c = (char)(c - 32); return Str(t); }
Str numStr(Num d) {
  if (d != d) return "NaN"; if (d == 0) return "0"; if (std::isinf(d)) return d > 0 ? "Infinity" : "-Infinity"; char b[64]; if (d == trunc(d) && fabs(d) < 1e15) { snprintf(b, 64, "%lld", (long long)d); return b; }
  for (int k = 1; k <= 17; k++) { snprintf(b, 64, "%.*e", k - 1, d); if (strtod(b, nullptr) == d) break; } std::string m; int e = atoi(strchr(b, 'e') + 1); for (char* c = b; *c != 'e'; c++) if (*c >= '0' && *c <= '9') m += *c; std::string o; int n = (int)m.size(), k = e + 1;
  if (k > 0 && k <= 21) o = n <= k ? m + std::string((size_t)(k - n), '0') : m.substr(0, (size_t)k) + "." + m.substr((size_t)k); else if (k > -6 && k <= 0) o = "0." + std::string((size_t)-k, '0') + m; else o = m.substr(0, 1) + (n > 1 ? "." + m.substr(1) : "") + "e" + (e < 0 ? "-" : "+") + std::to_string(abs(e)); return (d < 0 ? "-" : "") + o;
}
Str fixedStr(Num d, Num n) { char b[64]; if (d != d) return "NaN"; int k = n == n ? (int)n : 0; Num f = std::pow(10., k), r = floor(fabs(d) * f + .5) / f; snprintf(b, 64, "%.*f", k, d < 0 && r > 0 ? -r : r); return b; }
Num strNum(Str s) { Str t = s.trim(); if (!s.p) return NaN_; if (t.s().empty()) return 0; char* e; Num d = strtod(t.c(), &e); return *e ? NaN_ : d; }
Num parseInt_(Str s, Num base) { if (!s.p) return NaN_; char* e; const char* c = s.c(); long long v = strtoll(c, &e, (int)base); return e == c ? NaN_ : (Num)v; }
Str radixStr(Num d, Num base) { if (base == 10) return numStr(d); long long v = (long long)d; bool g = v < 0; if (g) v = -v; std::string o; do { int k = (int)(v % (int)base); o = (char)(k < 10 ? '0' + k : 'a' + k - 10) + o; v /= (int)base; } while (v); return (g ? "-" : "") + o; }
int keyInt(Str s) { const auto& a = s.s(); if (a.empty() || a.size() > 9 || (a[0] == '0' && a.size() > 1)) return -1; int v = 0; for (char c : a) { if (c < '0' || c > '9') return -1; v = v * 10 + c - '0'; } return v; }
Arr<Str> strSplit(Str s, Str sep) { std::vector<Str> o; const auto &a = s.s(), &b = sep.s(); if (b.empty()) return strChars(s); size_t i = 0; for (;;) { size_t k = a.find(b, i); if (k == std::string::npos) { o.push_back(a.substr(i)); break; } o.push_back(a.substr(i, k - i)); i = k + b.size(); } return Arr<Str>(std::move(o)); }
Arr<Str> strChars(Str s) { std::vector<Str> o; auto v = cps(s.s()); for (size_t i = 0; i + 1 < v.size(); i++) o.push_back(s.s().substr((size_t)v[i], (size_t)(v[i + 1] - v[i]))); return Arr<Str>(std::move(o)); }
static uint32_t rs = 1; static Num rnd0() { rs = rs + 0x6D2B79F5u; uint32_t t = (rs ^ rs >> 15) * (1 | rs); t = (t + (t ^ t >> 7) * (61 | t)) ^ t; return (Num)(t ^ t >> 14) / 4294967296.; }
Num (*rand_)() = rnd0; void randSeed(uint32_t s) { rs = s; } uint32_t randState() { return rs; }
