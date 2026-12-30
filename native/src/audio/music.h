/* موسيقى القوائم: لحن أصلي يُعزف مرة واحدة في الذاكرة ثم يدور */
#pragma once
#include "mixer.h"
namespace Music { std::unique_ptr<Mix::Clip> render(); }
