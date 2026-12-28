#!/usr/bin/env bash
# يبني android/build/safara.apk (للتثبيت) و safara.aab (لمتجر Google Play) من public/football
# المتطلبات (Ubuntu): apt install apksigner zipalign dalvik-exchange android-sdk-platform-23 openjdk-*-jdk nodejs npm zip
# وأدوات Google تُنزَّل مرة واحدة: ./android/tools.sh
set -euo pipefail
cd "$(dirname "$0")"
JAR=${ANDROID_JAR:-/usr/lib/android-sdk/platforms/android-23/android.jar}
T=${SAFARA_TOOLS:-$PWD/tools}; RES=$T/android-36.jar; AAPT=$T/aapt2; BT=$T/bundletool.jar
bundletool() { java -cp "$BT:$T/lib/*" com.android.tools.build.bundletool.BundleToolMain "$@"; }
for f in "$RES" "$AAPT" "$BT"; do [ -f "$f" ] || { echo "ينقص $f: شغّل ./android/tools.sh"; exit 1; }; done
KEY=${SAFARA_KEYSTORE:-$PWD/safara.keystore}; export SAFARA_PASS=${SAFARA_PASS:-safara-football}
rm -rf build; mkdir -p build/assets/www/a build/three build/cls build/stub build/dex
W=build/assets/www
cp ../public/football/*.{js,css,html} fonts/*.woff2 fonts/fonts.css fonts/OFL-*.txt $W/
cp ../public/football/a/* $W/a/
for d in ai gameplay physics animation; do cp -r ../public/football/$d $W/$d; done
(cd build/three && npm pack --silent three@0.159.0 >/dev/null && tar xzf three-*.tgz package/build/three.min.js package/LICENSE)
cp build/three/package/build/three.min.js $W/; cp build/three/package/LICENSE $W/LICENSE-three.txt
sed -i -e 's#https://cdn.jsdelivr.net/npm/three@0.159.0/build/three.min.js#three.min.js#' -e 's#https://fonts.googleapis.com/css2[^"]*#fonts.css#' $W/index.html
if grep -nE '(src|href)="https?:' $W/index.html; then echo 'بقيت روابط خارجية'; exit 1; fi
javac -nowarn -Xlint:-options -source 8 -target 8 -bootclasspath "$JAR" -d build/stub $(find stubs -name '*.java')
javac -nowarn -Xlint:-options -source 8 -target 8 -encoding UTF-8 -bootclasspath "$JAR" -cp build/stub -d build/cls $(find java -name '*.java')
dalvik-exchange --dex --min-sdk-version=24 --output=build/dex/classes.dex build/cls
# إذن الإنترنت يُضاف فقط حين يكون خادم الأونلاين مفعّلاً في netcfg.js
cp AndroidManifest.xml build/AndroidManifest.xml
if grep -q "NET_SERVER = 'wss://" ../public/football/netcfg.js; then sed -i -e '/لا يطلب التطبيق إذن الإنترنت/d' -e 's#  <uses-permission android:name="android.permission.VIBRATE" />#&\n  <uses-permission android:name="android.permission.INTERNET" />#' build/AndroidManifest.xml; fi
"$AAPT" compile --dir res -o build/res.zip
link() { "$AAPT" link --auto-add-overlay -I "$RES" --manifest build/AndroidManifest.xml -A build/assets "$@" build/res.zip; }
link -o build/raw.apk
(cd build/dex && zip -q ../raw.apk classes.dex)
zipalign -f -p 4 build/raw.apk build/aligned.apk
if [ ! -f "$KEY" ]; then keytool -genkeypair -keystore "$KEY" -storetype PKCS12 -storepass:env SAFARA_PASS -alias safara -keyalg RSA -keysize 2048 -validity 20000 -dname CN=Safara; fi
apksigner sign --ks "$KEY" --ks-pass env:SAFARA_PASS --ks-key-alias safara --out build/safara.apk build/aligned.apk
apksigner verify --verbose build/safara.apk | head -5
ls -la build/safara.apk
# الحزمة: وحدة واحدة base بصيغة proto، ثم توقيع بالمفتاح نفسه (يصبح مفتاح الرفع في Google Play)
link --proto-format -o build/proto.apk
mkdir -p build/base/manifest build/base/dex; (cd build/base && unzip -q ../proto.apk && mv AndroidManifest.xml manifest/ && cp ../dex/classes.dex dex/ && zip -qr ../base.zip .)
bundletool build-bundle --modules=build/base.zip --output=build/safara.aab
jarsigner -keystore "$KEY" -storepass:env SAFARA_PASS -sigalg SHA256withRSA -digestalg SHA-256 build/safara.aab safara >/dev/null
bundletool validate --bundle=build/safara.aab >/dev/null
ls -la build/safara.aab
