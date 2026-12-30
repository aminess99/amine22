#!/usr/bin/env bash
# يبني native/build/safara-cpp.apk لمعالجات arm64 و arm. يحتاج NDK r27 في ANDROID_NDK، وأدوات android/tools.sh، وgame.pak من build_assets.sh
set -euo pipefail; cd "$(dirname "$0")"; unset JAVA_TOOL_OPTIONS _JAVA_OPTIONS; : "${ANDROID_NDK:?مسار NDK}"; T=${SAFARA_TOOLS:-$PWD/../android/tools}; [ -f build/assets/game.pak ] || ./build_assets.sh
make -s -j4 android
"$T/aapt2" compile --dir res -o build/res1.zip; "$T/aapt2" compile --dir ../android/res -o build/res2.zip
"$T/aapt2" link --auto-add-overlay -I "$T/android-36.jar" --manifest AndroidManifest.xml -A build/assets -0 pak build/res2.zip -R build/res1.zip -o build/raw.apk
(cd build/apk && zip -q9rD ../raw.apk lib); zipalign -f 4 build/raw.apk build/aligned.apk
KEY=${SAFARA_KEYSTORE:-$PWD/../android/safara.keystore}; export SAFARA_PASS=${SAFARA_PASS:-safara-football}
apksigner sign --ks "$KEY" --ks-pass env:SAFARA_PASS --ks-key-alias safara --out build/safara-cpp.apk build/aligned.apk; apksigner verify --verbose build/safara-cpp.apk | head -4; ls -la build/safara-cpp.apk
