#!/usr/bin/env bash
# يبني native/build/safara-cpp.apk (تجربة C++) لمعالجات arm64 و arm. يحتاج NDK r27 في ANDROID_NDK، وأدوات android/tools.sh، وgame.pak من build_assets.sh
set -euo pipefail; cd "$(dirname "$0")"; unset JAVA_TOOL_OPTIONS _JAVA_OPTIONS
NDK=${ANDROID_NDK:?مسار NDK}; L=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin; G=$NDK/sources/android/native_app_glue; T=${SAFARA_TOOLS:-$PWD/../android/tools}; [ -f build/assets/game.pak ] || ./build_assets.sh
rm -rf build/apk; mkdir -p build/apk/lib/arm64-v8a build/apk/lib/armeabi-v7a build/obj
one() { # هدف مجلد
  "$L/$1-clang" -O2 -fPIC -I"$G" -c "$G/android_native_app_glue.c" -o build/obj/glue-$2.o
  "$L/$1-clang++" -std=c++17 -O3 -ffast-math -fno-finite-math-only -fPIC -fvisibility=hidden -fno-exceptions -fno-rtti -Wall -Wno-misleading-indentation -Ibuild -I"$G" src/game.cpp src/main_android.cpp build/obj/glue-$2.o -shared -static-libstdc++ -u ANativeActivity_onCreate -Wl,--gc-sections -Wl,-z,max-page-size=16384 -Wl,--no-undefined -Wl,-s -landroid -llog -lEGL -lGLESv3 -o build/apk/lib/$2/libsafara.so; }
one aarch64-linux-android24 arm64-v8a & A=$!; one armv7a-linux-androideabi24 armeabi-v7a & B=$!; wait $A; wait $B
"$T/aapt2" compile --dir res -o build/res1.zip; "$T/aapt2" compile --dir ../android/res -o build/res2.zip
"$T/aapt2" link --auto-add-overlay -I "$T/android-36.jar" --manifest AndroidManifest.xml -A build/assets -0 pak build/res2.zip build/res1.zip -o build/raw.apk
(cd build/apk && zip -q9rD ../raw.apk lib); zipalign -f 4 build/raw.apk build/aligned.apk
KEY=${SAFARA_KEYSTORE:-$PWD/../android/safara.keystore}; export SAFARA_PASS=${SAFARA_PASS:-safara-football}
apksigner sign --ks "$KEY" --ks-pass env:SAFARA_PASS --ks-key-alias safara --out build/safara-cpp.apk build/aligned.apk; apksigner verify --verbose build/safara-cpp.apk | head -4; ls -la build/safara-cpp.apk
