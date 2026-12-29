/* نظام الملفات: ملف الجسم (human.bin) والحركات المسجلة (moves.bin وmotion.bin) إلى سجلات نظام الحركات */
#pragma once
#include "../systems/game.h"
#include <vector>
using Bytes = std::vector<uint8_t>;
/* الملف: طول (4 بايت) ثم وصف JSON ثم البيانات */
Str headOf(const Bytes& b); size_t dataAt(const Bytes& b);
Ref<g::LoadBody> bodyOf(const Bytes& human, const Bytes& moves, const Bytes& motion);
