#!/usr/bin/env bash
# للبناء بعد تغيير settings/ وحده: python3 tools/data.py && python3 -I tools/tex.py
# يحضّر native/build/assets/game.pak من ملفات اللعبة. يحتاج: node + playwright، python3-pil وfonttools وbrotli، astcenc، وthree.min.js من android/build
set -euo pipefail; cd "$(dirname "$0")"; export NODE_PATH=${NODE_PATH:-$(npm root -g)}
node tools/match.cjs "${1:-51}" "${2:-100}" "${3:-0,8}"; node tools/bake.cjs; node tools/paint.cjs; python3 tools/data.py; python3 -I tools/tex.py
