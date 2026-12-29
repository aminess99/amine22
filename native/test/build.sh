#!/bin/bash
# يبني اختبار المطابقة: build.sh [asan]
set -e; cd "$(dirname "$0")"; B=../build/diff$1; mkdir -p $B; O="-O2"; [ "$1" = asan ] && O="-O1 -g -fsanitize=address,undefined -fno-sanitize=float-divide-by-zero"
F="-std=c++20 $O -DSAFE_MATH -ffp-contract=off -w"; cat > $B/tm.cpp <<X
#include "$PWD/gen/tmath.cpp"
$(for f in sin cos tan atan exp log asin acos; do echo "Num t_$f(Num a) { return tmx::t_$f(a); }"; done)
Num t_atan2(Num a, Num b) { return tmx::t_atan2(a, b); } Num t_pow(Num a, Num b) { return tmx::t_pow(a, b); }
X
printf '%s\n' ../src/systems/*/*.cpp ../src/js.cpp ../src/json.cpp diff.cpp $B/tm.cpp | xargs -P4 -I{} sh -c "o=$B/\$(basename {}).o; if [ ! -f \$o ] || [ {} -nt \$o ] || [ -n \"\$(find ../src/systems -name '*.h' -newer \$o | head -1)\" ] || [ ../src/js.h -nt \$o ]; then clang++ $F -c {} -o \$o; fi"
clang++ $O $B/*.o -o $B/diff; echo "$B/diff"
# الحركات
A="-I.. "; (clang++ $F -c ../src/assets/body.cpp -o $B/a_body.obj; clang++ $F -c anim.cpp -o $B/a_anim.obj) && clang++ $O $(ls $B/*.o | grep -v diff.cpp.o) $B/a_body.obj $B/a_anim.obj -o $B/anim
