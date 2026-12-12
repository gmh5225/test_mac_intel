#!/usr/bin/env bash
set -euo pipefail

[[ "$GITHUB_ACTIONS" == true ]]
export ANDROID_SERIAL=emulator-5554
export ANDROID_AVD_HOME="$RUNNER_TEMP/avds"
export PATH="$ANDROID_HOME/platform-tools:$PATH"
echo "ANDROID_SERIAL=$ANDROID_SERIAL" >> "$GITHUB_ENV"
echo "$ANDROID_HOME/platform-tools" >> "$GITHUB_PATH"
tools="$ANDROID_HOME/cmdline-tools/latest/bin"
image='system-images;android-35;google_apis;x86_64'
sudo chown "$USER" /dev/kvm
"$tools/sdkmanager" platform-tools emulator "$image" > "$RUNNER_TEMP/sdkmanager.log"
mkdir -p "$ANDROID_AVD_HOME"
echo no | "$tools/avdmanager" create avd -n eh2995 -p "$ANDROID_AVD_HOME/eh2995.avd" -k "$image" -d pixel_5
test -s "$ANDROID_AVD_HOME/eh2995.avd/config.ini"
if [[ ! -s "$ANDROID_AVD_HOME/eh2995.ini" ]]; then
    printf 'path=%s/eh2995.avd\ntarget=android-35\n' "$ANDROID_AVD_HOME" > "$ANDROID_AVD_HOME/eh2995.ini"
fi

adb start-server
nohup "$ANDROID_HOME/emulator/emulator" -avd eh2995 -port 5554 -no-window -no-audio \
    -no-boot-anim -gpu swiftshader -no-snapshot > "$RUNNER_TEMP/emulator.log" 2>&1 &
pid=$!
for attempt in {1..120}; do
    kill -0 "$pid" || break
    if timeout 5 adb -s "$ANDROID_SERIAL" shell getprop sys.boot_completed 2>/dev/null | tr -d '\r' | grep -qx 1; then
        adb -s "$ANDROID_SERIAL" shell getprop ro.build.fingerprint
        exit 0
    fi
    sleep 3
done
tail -100 "$RUNNER_TEMP/emulator.log"
exit 1
