/* الضوء: نهار وغروب وليل */
#include "state.h"
namespace R {
void light() {
  struct L { unsigned fog; float far; unsigned hs, hg; float hi; unsigned sc; float si; V3 sd; unsigned fc; float fi, ex, lamp, stand; unsigned bnc, eS, eH, eG; float eL; };
  static const L A[3] = {{0xb7cde0, 460, 0xe6f1ff, 0x5a7a48, 2.05f, 0xfff1d6, 4.1f, {-24, 44, 25}, 0xcfe0ff, .55f, 1, 0, 1.1f, 0x6f7468, 0x7fb0de, 0x8f8f8a, 0x3d6a26, 0}, {0x5a4a63, 380, 0xdfe6ff, 0x3f6a35, 1.7f, 0xfff3df, 3, {-14, 46, 26}, 0xa9b8ff, .9f, 1.08f, .8f, 1.05f, 0x5b4c4c, 0x4b4a78, 0x5a4a4e, 0x3d6a26, 5}, {0x141a2e, 330, 0xb4c6ff, 0x1f4a26, 1.2f, 0xeaf1ff, 3.1f, {-10, 48, 20}, 0xb9c8ff, 1.35f, 1.12f, 1, .92f * 1.28f, 0x4a5058, 0x0a1022, 0x2c2b33, 0x1c3a16, 11}};
  const L &e = A[lightMode]; bool wet = rain > 0; static const unsigned GR[3] = {0x8d97a0, 0x4d4a58, 0x141822}; auto grey = [&](unsigned h) { V3 a = hex(h), b = hex(GR[lightMode]); return wet ? a + (b - a) * .72f : a; }; float hi = e.hi * (wet ? 1.02f : 1), si = e.si * (wet ? lightMode == 0 ? .42f : .8f : 1); put4(U.fog, grey(e.fog), wet ? e.far * .72f : e.far); put4(U.hemS, hex(e.hs) * hi); put4(U.hemG, hex(e.hg) * hi); put4(U.sunC, hex(e.sc) * si); U.opt[2] = wet; put4(U.sunD, norm(e.sd)); put4(U.filC, hex(e.fc) * e.fi); put4(U.filD, norm({30, 25, -40})); U.misc[1] = e.ex; U.misc[2] = lightMode == 2; U.misc[3] = lightMode == 0 && !wet; U.sel[0] = lightMode == 0; U.sel[1] = lightMode == 1; U.sel[2] = lightMode == 2; U.sel[3] = std::min(1.f, joy); put4(U.bnc, hex(e.bnc)); V3 a = hex(0x101a44); put4(U.led, (a + (V3{1, 1, 1} - a) * .22f) * (lightMode == 2 ? .11f : 0)); put4(U.eS, grey(e.eS), e.eL); put4(U.eH, hex(e.eH)); put4(U.eG, hex(e.eG)); U.opt[1] = pat; U.opt[3] = 0;
}
}
