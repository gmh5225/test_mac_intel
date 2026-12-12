#!/usr/bin/env bash
set -euo pipefail
src="$PWD/neverd-android-test"
out="$RUNNER_TEMP/package"
tools="$ANDROID_HOME/build-tools/35.0.0"
sdk="$ANDROID_HOME/platforms/android-35/android.jar"
mkdir -p "$out" "$RUNNER_TEMP/android-app"
cd "$RUNNER_TEMP/android-app"
mkdir -p classes assets lib/arm64-v8a
package="org.neverd.compare.run${GITHUB_RUN_ID}"
cat >AndroidManifest.xml <<EOF
<manifest xmlns:android="http://schemas.android.com/apk/res/android" package="$package">
  <uses-sdk android:minSdkVersion="29" android:targetSdkVersion="35" />
  <application android:allowBackup="false" android:testOnly="true"
      android:extractNativeLibs="true" android:label="NeverD ARM64 test" />
  <instrumentation android:name="org.neverd.compare.Compare"
      android:targetPackage="$package" />
</manifest>
EOF
python3 - <<'PY'
import hashlib, json, os, shutil
from pathlib import Path
p=Path(os.environ['RUNNER_TEMP'])/'results'
data=json.loads((p/'summary.json').read_text())
assert data['target']=='aarch64-linux-android' and len(data['programs'])==22
def copy(name, dest, sha):
    f=p/name
    assert hashlib.sha256(f.read_bytes()).hexdigest()==sha
    shutil.copyfile(f, Path('lib/arm64-v8a')/dest)
for name, info in data['programs'].items():
    original='original-'+info['case']
    copy(original, 'lib'+original+'.so', info['original'])
    copy(name, 'lib'+name+'.so', info['translated'])
copy('libc++_shared.so', 'libc++_shared.so', data['libc++_shared.so'])
Path('assets/tests.txt').write_text(''.join(f"{key} {info['case']}\n" for key,info in data['programs'].items()))
PY
"$tools/aapt2" link --manifest AndroidManifest.xml -I "$sdk" -A assets -o raw.apk
javac -source 8 -target 8 -bootclasspath "$sdk" -d classes "$src/Compare.java"
"$tools/d8" --min-api 29 --lib "$sdk" classes/org/neverd/compare/*.class
zip -q raw.apk classes.dex lib/arm64-v8a/*.so
"$tools/zipalign" -f 4 raw.apk aligned.apk
# A throwaway key scoped to this job and test-only package.
export TEST_STORE_PASS="$(openssl rand -hex 24)"
keytool -genkeypair -keystore ephemeral.p12 -storepass:env TEST_STORE_PASS \
    -alias fixture -keyalg RSA -keysize 2048 -validity 7 -dname "CN=NeverD Test"
"$tools/apksigner" sign --ks ephemeral.p12 --ks-pass env:TEST_STORE_PASS --out "$out/compare.apk" aligned.apk
"$tools/apksigner" verify "$out/compare.apk"
"$tools/aapt2" dump permissions "$out/compare.apk" > "$out/permissions.txt"
if grep -q uses-permission "$out/permissions.txt"; then exit 1; fi
cp "$RUNNER_TEMP/results/summary.json" "$out/"
echo "$package" > "$out/package.txt"
cd "$out"
sha256sum compare.apk > compare.sha256
