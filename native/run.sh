#!/usr/bin/env bash
# يبني نسخة الحاسوب ويشغل أوامر الفحص: ./run.sh <مخرج> <عرض> <ارتفاع> أمر...   (ASAN=1 للفحص الدقيق). الأوامر في src/main_desktop.cpp
set -euo pipefail; O=$PWD; cd "$(dirname "$0")"; B=build/demo; T=desk; [ -n "${ASAN:-}" ] && { B=build/demo_asan; T=asan; export ASAN_OPTIONS=detect_leaks=0; }
make -s -j4 T=$T; out=$1; case $out in /*) ;; *) out=$O/$out;; esac; shift; $B build/assets/game.pak "$out" "$@"; python3 -I -c "
import sys,glob,os
from PIL import Image
for f in glob.glob(sys.argv[1]+'*.ppm'): Image.open(f).save(f[:-3]+'png'); os.remove(f)" "$out"
