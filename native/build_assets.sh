#!/usr/bin/env bash
# يحضّر native/build/assets/game.pak من ملفات اللعبة. يحتاج: node + playwright، python3-pil، astcenc، وthree.min.js من android/build
set -euo pipefail; cd "$(dirname "$0")"; export NODE_PATH=${NODE_PATH:-$(npm root -g)}
node tools/match.cjs "${1:-51}" "${2:-100}" "${3:-0,8}"; node tools/bake.cjs; node tools/paint.cjs; python3 -I tools/tex.py
