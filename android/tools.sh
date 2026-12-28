#!/usr/bin/env bash
# ينزّل أدوات Google الرسمية إلى android/tools: منصة Android 16 وaapt2 وbundletool ومكتباته، ويتحقق من بصمة كل ملف
set -euo pipefail
cd "$(dirname "$0")"; mkdir -p tools; cd tools
G=https://dl.google.com/android; A=9.5.3-16666295; B=1.18.3
get() { curl -sSf --retry 3 -o "$2.part" "$1"; echo "$3  $2.part" | sha1sum -c --quiet; mv "$2.part" "$2"; }
sha() { curl -sSf "$1.sha1" | cut -c1-40; }
P=$G/repository/platform-36_r02.zip; X=$G/maven2/com/android/tools/build
get $P platform.zip 2c1a80dd4d9f7d0e6dd336ec603d9b5c55a6f576
get $X/aapt2/$A/aapt2-$A-linux.jar aapt2.jar "$(sha $X/aapt2/$A/aapt2-$A-linux.jar)"
get $X/bundletool/$B/bundletool-$B.jar bundletool.jar "$(sha $X/bundletool/$B/bundletool-$B.jar)"
unzip -qojp platform.zip '*/android.jar' > android-36.jar
unzip -qop aapt2.jar aapt2 > aapt2; chmod +x aapt2
# مكتبات bundletool كما في ملفه pom
C=https://repo1.maven.org/maven2; mkdir -p lib
for f in com/google/protobuf/protobuf-java/3.22.3/protobuf-java-3.22.3 com/google/protobuf/protobuf-java-util/3.22.3/protobuf-java-util-3.22.3 com/google/dagger/dagger/2.28.3/dagger-2.28.3 com/google/guava/guava/32.0.1-jre/guava-32.0.1-jre com/google/guava/failureaccess/1.0.1/failureaccess-1.0.1 javax/inject/javax.inject/1/javax.inject-1 org/bitbucket/b_c/jose4j/0.9.5/jose4j-0.9.5 org/slf4j/slf4j-api/1.7.30/slf4j-api-1.7.30 com/google/code/gson/gson/2.8.9/gson-2.8.9; do
  [ -s "lib/${f##*/}.jar" ] || get $C/$f.jar "lib/${f##*/}.jar" "$(sha $C/$f.jar)"
done
V=7.3.0-alpha07-8248216; get $X/aapt2-proto/$V/aapt2-proto-$V.jar lib/aapt2-proto.jar "$(sha $X/aapt2-proto/$V/aapt2-proto-$V.jar)"
rm platform.zip aapt2.jar; ls -la
