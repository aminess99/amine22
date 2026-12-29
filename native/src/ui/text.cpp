#include "text.h"
#include "../assets/pak.h"
#include "../../third_party/harfbuzz/hb.h"
#include <GLES3/gl3.h>
#include <unordered_map>
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#include "../../third_party/stb/stb_truetype.h"
#pragma clang diagnostic pop
namespace Text {
/* لكل خط ملفان: العربي واللاتيني. رقم الملف = الخط×2 + (لاتيني) */
static const char *FN[] = {"lalezar_ar.ttf", "lalezar_la.ttf", "readex_ar.ttf", "readex_la.ttf", "readexb_ar.ttf", "readexb_la.ttf"}; constexpr int NF = 6;
static struct Face { stbtt_fontinfo i; hb_font_t *h = nullptr; float em; } fa[NF]; static GLuint at = 0; static int px_ = 1, py_ = 1, rowH = 0; static std::unordered_map<uint64_t, G> gl; static std::unordered_map<std::string, Line> ln[NF / 2];
bool init(std::string &err) {
  for (int k = 0; k < NF; k++) { File f = pakFile(FN[k]); if (!f.p || !stbtt_InitFont(&fa[k].i, f.p, 0)) { err = std::string("خط: ") + FN[k]; return false; } if (!fa[k].h) { hb_blob_t *b = hb_blob_create((const char *)f.p, f.n, HB_MEMORY_MODE_READONLY, nullptr, nullptr); hb_face_t *c = hb_face_create(b, 0); fa[k].h = hb_font_create(c); hb_font_set_scale(fa[k].h, 1000, 1000); hb_face_destroy(c); hb_blob_destroy(b); } fa[k].em = stbtt_ScaleForMappingEmToPixels(&fa[k].i, 1); }
  glGenTextures(1, &at); glBindTexture(GL_TEXTURE_2D, at); glTexStorage2D(GL_TEXTURE_2D, 1, GL_R8, AT, AT); for (GLenum e : {GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER}) glTexParameteri(GL_TEXTURE_2D, e, GL_LINEAR); for (GLenum e : {GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T}) glTexParameteri(GL_TEXTURE_2D, e, GL_CLAMP_TO_EDGE); clear(); return true;
}
void quit() { if (at) glDeleteTextures(1, &at); at = 0; gl.clear(); } unsigned tex() { return at; } void clear() { gl.clear(); px_ = py_ = 1; rowH = 0; }
void metrics(int f, float &a, float &d) { int A, D, L; stbtt_GetFontVMetrics(&fa[f * 2].i, &A, &D, &L); a = A * fa[f * 2].em; d = -D * fa[f * 2].em; }
/* صنف الحرف: 1 عربي، 2 لاتيني، 3 رقم، 0 محايد */
static int cls(uint32_t c) { if ((c >= 0x600 && c <= 0x6FF && !(c >= 0x660 && c <= 0x669)) || (c >= 0x750 && c <= 0x77F) || (c >= 0xFB50 && c <= 0xFEFF)) return 1; if ((c >= '0' && c <= '9') || (c >= 0x660 && c <= 0x669)) return 3; if ((c | 32) >= 'a' && (c | 32) <= 'z') return 2; return c >= 0xC0 && c < 0x250 ? 2 : 0; }
const Line &shape(std::string_view sv, int font) {
  auto &M = ln[font]; std::string s(sv); auto it = M.find(s); if (it != M.end()) return it->second; if (M.size() > 600) M.clear(); Line &L = M[s];
  struct C { uint32_t c; int k, lv, f; }; std::vector<C> v; for (size_t i = 0; i < s.size();) { uint8_t b = s[i]; int n = b < 0x80 ? 1 : b < 0xE0 ? 2 : b < 0xF0 ? 3 : 4; uint32_t c = n == 1 ? b : b & (0xFF >> (n + 1)); for (int q = 1; q < n && i + q < s.size(); q++) c = c << 6 | (s[i + q] & 63); i += n; if (c == 0x200E || c == 0x200F) continue; v.push_back({c, cls(c), 0, 0}); }
  int n = (int)v.size(); if (!n) return L; /* اتجاه السطر من أول حرف له اتجاه */ bool rtl = false; for (auto &c : v) if (c.k == 1 || c.k == 2) { rtl = c.k == 1; break; }
  for (int i = 1; i + 1 < n; i++) if (!v[i].k && v[i - 1].k == 3 && v[i + 1].k == 3 && strchr(":.,/", (int)v[i].c) && v[i].c < 128) v[i].k = 3; for (int i = 0; i < n; i++) if (v[i].k == 3) { if (i + 1 < n && (v[i + 1].c == '%' || v[i + 1].c == '+')) v[i + 1].k = 3; if (i && v[i - 1].c == '+') v[i - 1].k = 3; }
  for (int i = 0; i < n;) { if (v[i].k) { v[i].lv = v[i].k == 1 ? 1 : rtl ? 2 : 0; i++; continue; } int j = i; while (j < n && !v[j].k) j++; auto R = [&](int q) { return q < 0 || q >= n ? rtl : v[q].k == 1 || (v[q].k == 3 && rtl); }; bool a = R(i - 1), b = R(j); int e = a == b ? (a ? 1 : rtl ? 2 : 0) : rtl ? 1 : 0; for (; i < j; i++) v[i].lv = e; }
  /* الخط: الملف العربي لحروفه، وما عداها من اللاتيني إن وُجد فيه */
  for (auto &c : v) { auto has = [&](int f) { return stbtt_FindGlyphIndex(&fa[font * 2 + f].i, c.c) != 0; }; if (c.k == 0 && c.c >= 0x300 && c.c < 0x700) c.f = 0; else c.f = c.k == 1 ? 0 : has(1) ? 1 : 0; }
  struct Run { int a, b; }; std::vector<Run> r; for (int i = 0; i < n;) { int j = i; while (j < n && v[j].lv == v[i].lv && v[j].f == v[i].f) j++; r.push_back({i, j}); i = j; }
  /* ترتيب المقاطع: من اليمين في السطر العربي، والمقاطع اللاتينية المتتالية تحفظ ترتيبها */
  std::vector<Run> o; if (rtl) { for (int i = (int)r.size() - 1; i >= 0;) { int j = i; while (j >= 0 && v[r[j].a].lv == 2) j--; if (j < i) { for (int q = j + 1; q <= i; q++) o.push_back(r[q]); i = j; } else o.push_back(r[i--]); } } else { for (int i = 0; i < (int)r.size();) { int j = i; while (j < (int)r.size() && v[r[j].a].lv == 1) j++; if (j > i) { for (int q = j - 1; q >= i; q--) o.push_back(r[q]); i = j; } else o.push_back(r[i++]); } }
  static hb_buffer_t *B = hb_buffer_create(); float x = 0; std::vector<uint32_t> t; for (auto &q : o) { t.clear(); for (int i = q.a; i < q.b; i++) t.push_back(v[i].c); bool R = v[q.a].lv == 1; int f = font * 2 + v[q.a].f; hb_buffer_clear_contents(B); hb_buffer_add_utf32(B, t.data(), (int)t.size(), 0, (int)t.size()); hb_buffer_set_direction(B, R ? HB_DIRECTION_RTL : HB_DIRECTION_LTR); bool ar = false; for (uint32_t c : t) ar |= cls(c) == 1; hb_buffer_set_script(B, ar ? HB_SCRIPT_ARABIC : HB_SCRIPT_LATIN); hb_shape(fa[f].h, B, nullptr, 0);
    unsigned m; auto *I = hb_buffer_get_glyph_infos(B, &m); auto *P = hb_buffer_get_glyph_positions(B, &m); for (unsigned i = 0; i < m; i++) { L.g.push_back({(uint16_t)f, (uint16_t)I[i].codepoint, (x + P[i].x_offset) / 1000, -P[i].y_offset / 1000.f}); x += P[i].x_advance; } } L.w = x / 1000; return L;
}
const G *glyph(int f, int id, int px) {
  uint64_t k = (uint64_t)f << 40 | (uint64_t)id << 16 | (uint64_t)px; auto it = gl.find(k); if (it != gl.end()) return &it->second; float s = fa[f].em * px; int x0, y0, x1, y1; stbtt_GetGlyphBitmapBox(&fa[f].i, id, s, s, &x0, &y0, &x1, &y1); int w = x1 - x0, h = y1 - y0; G g{0, 0, 0, 0, (float)x0, (float)y0};
  if (w > 0 && h > 0) { if (w > AT - 2 || h > AT - 2) return &(gl[k] = g); if (px_ + w + 1 > AT) { px_ = 1; py_ += rowH + 1; rowH = 0; } if (py_ + h + 1 > AT) return nullptr; static std::vector<uint8_t> b; b.assign(w * h, 0); stbtt_MakeGlyphBitmap(&fa[f].i, b.data(), w, h, w, s, s, id); glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, at); glPixelStorei(GL_UNPACK_ALIGNMENT, 1); glTexSubImage2D(GL_TEXTURE_2D, 0, px_, py_, w, h, GL_RED, GL_UNSIGNED_BYTE, b.data()); glPixelStorei(GL_UNPACK_ALIGNMENT, 4); g = {px_, py_, w, h, (float)x0, (float)y0}; px_ += w + 1; rowH = std::max(rowH, h); }
  return &(gl[k] = g);
}
}
