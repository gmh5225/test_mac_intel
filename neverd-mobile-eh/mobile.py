"""Rebuild pinned NeverD C projections and run hosted mobile comparisons."""

import hashlib
import json
import os
import re
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
SOURCES = json.loads((ROOT / "inputs.json").read_text())
TARGETS = {
    "iphonesimulator": "aarch64-apple-ios-sim",
    "iphoneos": "aarch64-apple-ios",
    "x86_64-linux-android": "x86_64-linux-android",
    "aarch64-linux-android": "aarch64-linux-android",
}
ANDROID = "aarch64-linux-android"
BASE = "https://raw.githubusercontent.com/NeverSight/NeverD"


CASES = ("scalar", "pinned", "defer", "registered", "optimized", "fatal", "unwind", "abort")
LEVELS = {"registered", "optimized", "fatal"}
PROGRAMS = {f"{case}-{view}-O{level}": case
            for case in CASES for view in ("high", "llvm")
            for level in ([0, 2] if case in LEVELS else [2])}


def digest(path):
    h = hashlib.sha256()
    with path.open("rb") as f:
        for block in iter(lambda: f.read(1024 * 1024), b""):
            h.update(block)
    return h.hexdigest()


def get_inputs(source, target, folder):
    triple = TARGETS.get(target, target)
    folder.mkdir(parents=True)
    for name, expected in source["sha256"].items():
        if "/" in name and not name.startswith(triple + "/"):
            continue
        if name.endswith(".tar.gz") and name != target + ".tar.gz":
            continue
        revision = source.get("revisions", {}).get(name, source["commit"])
        if (not re.fullmatch("[0-9a-f]{40}", revision) or
                not re.fullmatch(r"[A-Za-z0-9._+-]+(?:/[A-Za-z0-9._+-]+)*", name) or
                ".." in Path(name).parts):
            raise ValueError(name)
        path = folder / name
        path.parent.mkdir(parents=True, exist_ok=True)
        url = f"{BASE}/{revision}/.github/mobile-eh/{name}"
        subprocess.run(["curl", "-fsSL", "--retry", "3", "-o", path, url], check=True)
        if digest(path) != expected:
            raise ValueError(f"Input checksum mismatch for {name}")


def build_rust_originals(folder, triple):
    # Use the same source, panic strategy and standard library as the C driver.
    sys.path.insert(0, str(folder))
    from tools import setup

    flags, _, _, env, version = setup(triple)
    src = folder / "fixture.rs"
    for mode in ("abort", "unwind"):
        out = folder.parents[1] / "originals" / triple / mode
        out.mkdir(parents=True)
        binary = out / "original"
        subprocess.run(flags + ["-C", "panic=" + mode, src, "-o", binary], env=env, check=True)
        receipt = dict(version, source_sha256=digest(src), original_sha256=digest(binary))
        (out / "receipt.json").write_text(json.dumps(receipt))


def collect(group, root, build, target, results, files):
    simulator = target == "iphonesimulator"
    triple = TARGETS[target]
    d = build / (triple if group == "rust" else target)
    receipt = d / ("receipt.json" if group == "rust" else "observations.json")
    data = json.loads(receipt.read_text())
    if group == "rust":
        rows = data["cases"]
    elif group == "defer":
        rows = data["records"]
    elif group == "fatal":
        rows = data["profiles"]
    else:
        rows = data
    comparisons = 0
    for row in rows:
        case = row.get("case", row.get("mode", "fatal"))
        view = row["view"]
        level = row.get("level", "-O2")
        name = f"{case}-{view}{level}"
        if group == "rust":
            original = root / "originals" / triple / case / "original"
            binary = d / f"{case}-{view}" / "translated"
        elif group == "fatal":
            original, binary = d / "original", d / view / (view + level)
        else:
            original = d / case / "original"
            binary = d / case / view / ("translated" + (level if group == "defer" else ""))
        runs = row.get("checks", row.get("runs", []))
        expected = (1 if case == "scalar" else 2) if target in ("iphonesimulator", "x86_64-linux-android") else 0
        if (len(runs) != expected or "error" in row or name in files or
                not all(r.get("match", r.get("matched")) for r in runs)):
            raise RuntimeError(name)
        comparisons += len(runs)
        if target.startswith("iphone"):
            info = subprocess.check_output(["xcrun", "vtool", "-show-build", binary], text=True)
            platform = "IOSSIMULATOR" if simulator else "IOS"
            if not any(line.split() == ["platform", platform] for line in info.splitlines()):
                raise RuntimeError(info)
        elif target == ANDROID:
            shutil.copy(original, results / ("original-" + case))
            shutil.copy(binary, results / name)
        files[name] = dict(case=case, view=view, level=level, original=digest(original),
                           translated=digest(binary), comparisons=len(runs))
    return comparisons


def main(target):
    tmp = Path(os.environ["RUNNER_TEMP"])
    results = tmp / "results"
    results.mkdir(exist_ok=True)
    if target == "x86_64-linux-android":
        if os.environ.get("ANDROID_SERIAL") != "emulator-5554" or os.environ.get("GITHUB_ACTIONS") != "true":
            raise RuntimeError("Expected the hosted Android emulator")
        for prop, expected in [("ro.kernel.qemu", "1"), ("ro.build.version.sdk", "35"),
                               ("ro.product.cpu.abi", "x86_64")]:
            actual = subprocess.check_output(["adb", "shell", "getprop", prop], text=True).strip()
            if actual != expected:
                raise RuntimeError((prop, actual))
    files = {}
    count = 0
    for group in ("basic", "defer", "fatal", "rust"):
        print(f"::group::{group} on {target}", flush=True)
        root = tmp / ("mobile-" + group)
        folder = root / ".github" / "mobile-eh"
        build = root / "build"
        source = "fatal_sim" if group == "fatal" and target == "iphonesimulator" else group
        get_inputs(SOURCES[source], target, folder)
        build.mkdir()
        if group == "rust":
            build_rust_originals(folder, TARGETS[target])
            cmd = [folder / "execute.py", TARGETS[target]]
        else:
            cmd = [folder / "replay.py", target]
        env = dict(os.environ, RUNNER_TEMP=str(build))
        try:
            subprocess.run([sys.executable, *cmd], check=True, cwd=root, env=env)
        finally:
            receipt = (build / TARGETS[target] / "receipt.json" if group == "rust"
                       else build / target / "observations.json")
            if receipt.exists():
                shutil.copyfile(receipt, results / (group + ".json"))
        count += collect(group, root, build, target, results, files)
        print("::endgroup::", flush=True)
    if {name: row["case"] for name, row in files.items()} != PROGRAMS:
        raise RuntimeError("Unexpected program matrix")
    if count != (42 if target in ("iphonesimulator", "x86_64-linux-android") else 0):
        raise RuntimeError((len(files), count))
    meta = dict(target=target, revision=os.environ["GITHUB_SHA"], programs=files, comparisons=count)
    if target == ANDROID:
        lib = Path(os.environ["ANDROID_NDK_LATEST_HOME"]) / "toolchains/llvm/prebuilt/linux-x86_64"
        path = lib / "sysroot/usr/lib" / target / "libc++_shared.so"
        shutil.copyfile(path, results / path.name)
        meta["libc++_shared.so"] = digest(path)
    (results / "summary.json").write_text(json.dumps(meta, indent=2, sort_keys=True) + "\n")
    if target == ANDROID:
        import bionic
        bionic.main(results)
        replay = json.loads((results / "comparisons.json").read_text())
        for row in replay["results"]:
            if not row["match"]:
                raise RuntimeError(row["label"])
            files[row["label"]]["comparisons"] += 1
            count += 1
        if count != 42:
            raise RuntimeError(count)
        meta.update(comparisons=count, environment=replay["environment"],
                    sdk_url=bionic.URL, sdk_sha256=bionic.SHA256)
        (results / "summary.json").write_text(json.dumps(meta, indent=2, sort_keys=True) + "\n")
    summary = f"{target} built {len(files)} translated programs and ran {count} comparisons."
    print(summary)
    with open(os.environ["GITHUB_STEP_SUMMARY"], "a") as f:
        print(summary, file=f)


if __name__ == "__main__":
    main(sys.argv[1])
