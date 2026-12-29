#!/usr/bin/env bash
# يبني نسخة الحاسوب ويصوّر مشاهد للفحص: ./run.sh <مخرج> <عرض> <ارتفاع> مشهد...   (ASAN=1 للفحص الدقيق)
set -euo pipefail; O=$PWD; cd "$(dirname "$0")"; F="-O2"; B=build/demo; [ -n "${ASAN:-}" ] && { F="-g -O1 -fsanitize=address,undefined"; B=build/demo_asan; export ASAN_OPTIONS=detect_leaks=0; }
if [ ! -x $B ] || [ -n "$(find src build/labels.h -newer $B)" ]; then g++ -std=c++17 $F -Wall -Wno-misleading-indentation -Ibuild src/game.cpp src/main_desktop.cpp -o $B -lEGL -lGLESv2; fi
out=$1; case $out in /*) ;; *) out=$O/$out;; esac; shift; $B build/assets/game.pak "$out" "$@"; python3 -I -c "
import sys,glob
from PIL import Image
for f in glob.glob(sys.argv[1]+'*.ppm'): Image.open(f).save(f[:-3]+'png'); __import__('os').remove(f)" "$out"
