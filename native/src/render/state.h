/* ما يتشاركه نظام الرسم: المجسمات والبرامج والصور وحالة اللقطة */
#pragma once
#include "gl.h"
#include "render.h"
#include <array>
namespace R {
constexpr int NB = 21, TW = 72;
struct MeshI { int v, nv, i, ni[3]; GLuint vao; };
inline std::vector<MeshI> hm;
inline int nHead;
inline float hScale, eyeR[4], atl[2], es[8];
inline int par[NB];
inline V3 off[NB], bP[NB];
inline M3 bR[NB];
inline float look[NP][36];
struct Mat { std::string name; int fl, dt; float col[3], rough, metal, dk, bump; GLuint tex; };
inline std::vector<Mat> mats;
struct Grp { int m, roof, i0, n; };
inline std::vector<Grp> grps;
inline float roofH[4];
inline int pat; inline V3 fan[5]; /* ألوان مشجعي الفريقين */
struct Lamp { float x, y, z, k; };
inline std::vector<Lamp> lamps;
inline int nCrowd;
inline int pr[12];
enum { POST, STAY, NET, FLAG, BOARD, BALL };
inline Prog pBody, pHead, pBodyD, pTurf, pSta, pGlow, pCrowd, pObj, pObjD, pSky, pBlob, pPick, pBlur, pLast, pMark;
inline GLuint vSta, vCrowd, vObj, vBlob, vNone, bPid, bCrowd, bBlob, vMark, bMark, ubo, btT[3], tMt, tWhite, tNoise, tHead, tHeadN, tKit, tDig, tDet, tDetN, tTurf, tTurfN, tPl, tCon, tMet, tCr, tBall, tBallN, tNet, tLed, tScr, fbScr, tSky[6], shT, shF;
inline GLuint fbo = 0, fboR = 0, scT = 0, rbC = 0, rbD = 0, blF[2], blT[2];
inline int SW = 0, SH = 0, RW = 0, RH = 0;
inline bool dirty = true, implicitMS = false;
inline int bufN = 0;
typedef void (*FTMS)(GLenum, GLenum, GLenum, GLuint, GLint, GLsizei);
typedef void (*FRSM)(GLenum, GLsizei, GLenum, GLsizei, GLsizei);
inline FTMS texMS = nullptr;
inline FRSM rbMS = nullptr;
inline bool timer = false;
inline GLuint tq[4];
inline int tqi = 0, tqn = 0;
typedef void (*FQ64)(GLuint, GLenum, uint64_t *);
inline FQ64 q64 = nullptr;
struct Uni { M4 VP, SM; float cam[4], sunD[4], sunC[4], hemS[4], hemG[4], filD[4], filC[4], fog[4], misc[4], sel[4], bnc[4], led[4], eS[4], eH[4], eG[4], opt[4], gfx[4], haz[4], wet[4]; }; inline Uni U;
constexpr int MAXI = NP; inline float bones[NP * TW * 4]; inline V3 at[NP]; inline bool shown[NP]; inline float look3k[NP]; inline M3 ballR{{1, 0, 0, 0, 1, 0, 0, 0, 1}}; inline std::vector<float> skins; inline double W = 0;
inline const M4 ID{{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}}; inline const float LAMP[3] = {0, .8f, 1}, STAND[3] = {1.1f, 1.05f, .92f * 1.28f};
inline void put4(float *d, V3 c, float w = 0) { d[0] = c.x; d[1] = c.y; d[2] = c.z; d[3] = w; }
inline void tri(int n) { st.tris += n; st.draws++; }
inline GLuint tEnv = 0; void loadEnv(); void envStep(); void uniforms(); void loadContact(); void drawContact(); void loadBeams(); void drawBeams(const float *ro); extern int stadiumNow, fansNow;
void light(); void targets(); void post(GLuint target); void loadPlayers(); void loadStadium(); void loadProps(); void loadMarks(); void sortPlayers(); void uploadPlayers(); void drawPlayers(); void drawPlayerShadows(); void drawStadium(const float *ro); void loadTargets(); void drawMarks(bool top); void clearMarks(); void drawProp(int k); void drawTurf(); void drawGoals(); void drawNets(); void drawBlobs(const float *ro); void drawHalos(); void loadRain(); void drawRain(); void loadShow(); void drawShow(); bool ledNow(GLuint &tex, float *k, float &u, float &scroll); void m4(const Prog &p, const char *n, const M4 &m); M4 ballM(); float now(); struct Hit { int s = 0; float y = 0, z = 0, a = 0, t = 9; }; inline Hit hit;
}
