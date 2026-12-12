#!/usr/bin/env bash
set -euo pipefail

cd "$RUNNER_TEMP"
xcrun simctl list devices available --json > sims.json
id=$(python3 - <<'PY'
import json
devices = json.load(open("sims.json"))["devices"]
print(next(d["udid"] for runtime, models in devices.items() if ".iOS-18-5" in runtime
           for d in models if d["isAvailable"] and "iPhone" in d["name"]))
PY
)
echo "SIMULATOR_UDID=$id" >> "$GITHUB_ENV"
xcrun simctl bootstatus "$id" -b

# The first launch can take longer than a fixture deadline on a cold simulator.
echo '#include <stdio.h>' > ready.c
echo 'int main(void) { puts("simulator-ready"); }' >> ready.c
xcrun --sdk iphonesimulator clang -target arm64-apple-ios16.0-simulator \
    -isysroot "$(xcrun --sdk iphonesimulator --show-sdk-path)" ready.c -o ready
codesign --force --sign - ready
xcrun simctl spawn "$id" "$PWD/ready" | tee ready.log
grep -qx simulator-ready ready.log
