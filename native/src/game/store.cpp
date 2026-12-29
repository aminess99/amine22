#include "store.h"
#include <cstdio>
namespace Store {
std::string dir; static std::string path(const char *n) { return dir + "/saf-" + n + ".json"; }
bool put(const char *n, const std::string &s) { if (dir.empty()) return false; std::string p = path(n), t = p + ".tmp"; FILE *f = fopen(t.c_str(), "wb"); if (!f) return false; bool ok = fwrite(s.data(), 1, s.size(), f) == s.size(); ok = !fflush(f) && ok; ok = !fclose(f) && ok; if (!ok) { remove(t.c_str()); return false; } return !rename(t.c_str(), p.c_str()); }
std::string get(const char *n) { std::string o; if (dir.empty()) return o; FILE *f = fopen(path(n).c_str(), "rb"); if (!f) return o; char b[4096]; size_t k; while ((k = fread(b, 1, sizeof b, f)) > 0 && o.size() < 4000000) o.append(b, k); fclose(f); return o; }
static const char *A = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
std::string b64(const std::string &s) { std::string o; for (size_t i = 0; i < s.size(); i += 3) { uint32_t v = (uint8_t)s[i] << 16 | (i + 1 < s.size() ? (uint8_t)s[i + 1] << 8 : 0) | (i + 2 < s.size() ? (uint8_t)s[i + 2] : 0); o += A[v >> 18]; o += A[v >> 12 & 63]; o += i + 1 < s.size() ? A[v >> 6 & 63] : '='; o += i + 2 < s.size() ? A[v & 63] : '='; } return o; }
std::string unb64(const std::string &s) { std::string o; uint32_t v = 0; int n = 0; for (char c : s) { const char *q = c && c != '=' ? strchr(A, c) : nullptr; if (!q) { if (c == '=') break; return ""; } v = v << 6 | (uint32_t)(q - A); n += 6; if (n >= 8) { n -= 8; o += (char)(v >> n & 255); } } return o; }
}
