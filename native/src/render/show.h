/* عرض ما بعد الهدف: ألعاب نارية فوق المدرج، ونوافير شرر خلف المرمى، ولوحات تشتعل بلون الفريق، وفلاشات المصورين */
#pragma once
#include "../mathx.h"
#include <string>
namespace R {
constexpr int LEDW = 1024, LEDH = 64;
void celebrate(int side, const std::string &a, const std::string &b, bool full); /* side: المرمى الذي دخلته الكرة. full: هدف لفريقك */ void calm(); void showStep(float h);
unsigned ledFbo(); /* صورة لوحات الهدف: يرسمها نظام الواجهة */ float ledTime(); /* كم مضى على الهدف، سالب: لا شيء */
void flash(V3 at, float size = 1); /* ومضة لقطة واحدة */
}
