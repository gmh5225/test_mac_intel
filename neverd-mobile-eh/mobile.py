"""Rebuild pinned NeverD C projections and run the Simulator comparisons."""

import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
SOURCES = json.loads((ROOT / "inputs.json").read_text())
TARGETS = {
    "iphonesimulator": "aarch64-apple-ios-sim",
    "iphoneos": "aarch64-apple-ios",
    "aarch64-linux-android": "aarch64-linux-android",
}
ANDROID = "aarch64-linux-android"
BASE = "https://raw.githubusercontent.com/NeverSight/NeverD"


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def get_inputs(group, target, folder):
    source = SOURCES[group]
    rust = TARGETS[target]
    folder.mkdir(parents=True)
    for name, expected in source["sha256"].items():
        if "/" in name and not name.startswith(rust + "/"):
            continue
        if name.endswith(".tar.gz") and name != target + ".tar.gz":
            continue
        if Path(name).is_absolute() or ".." in Path(name).parts:
            raise ValueError(name)
        path = folder / name
        path.parent.mkdir(parents=True, exist_ok=True)
        revision = source["commit"]
        if name == ANDROID + ".tar.gz" and "android" in source:
            revision = source["android"]["commit"]
            expected = source["android"]["sha256"]
        url = f"{BASE}/{revision}/.github/mobile-eh/{name}"
        subprocess.run(["curl", "-fsSL", "--retry", "3", "-o", path, url], check=True)
        if digest(path) != expected:
            raise ValueError(f"Input checksum mismatch for {group}/{name}")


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
    shutil.copyfile(receipt, results / (group + ".json"))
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
        expected = (1 if case == "scalar" else 2) if simulator else 0
        if (len(runs) != expected or "error" in row or name in files or
                not all(r.get("match", r.get("matched")) for r in runs)):
            raise RuntimeError(name)
        comparisons += len(runs)
        if target != ANDROID:
            info = subprocess.check_output(["xcrun", "vtool", "-show-build", binary], text=True)
            platform = "IOSSIMULATOR" if simulator else "IOS"
            if not any(line.split() == ["platform", platform] for line in info.splitlines()):
                raise RuntimeError(info)
        else:
            shutil.copyfile(original, results / ("original-" + case))
            shutil.copyfile(binary, results / name)
        files[name] = dict(case=case, view=view, level=level, original=digest(original),
                           translated=digest(binary), comparisons=len(runs))
    return comparisons


def main(target):
    tmp = Path(os.environ["RUNNER_TEMP"])
    results = tmp / "results"
    results.mkdir()
    files = {}
    count = 0
    for group in ("basic", "defer", "fatal", "rust"):
        print(f"::group::{group} on {target}", flush=True)
        root = tmp / ("mobile-" + group)
        folder = root / ".github" / "mobile-eh"
        build = root / "build"
        source = "fatal_sim" if group == "fatal" and target == "iphonesimulator" else group
        get_inputs(source, target, folder)
        build.mkdir()
        if group == "rust":
            build_rust_originals(folder, TARGETS[target])
            cmd = [folder / "execute.py", TARGETS[target]]
        else:
            cmd = [folder / "replay.py", target]
        env = dict(os.environ, RUNNER_TEMP=str(build))
        subprocess.run([sys.executable, *cmd], check=True, cwd=root, env=env)
        count += collect(group, root, build, target, results, files)
        print("::endgroup::", flush=True)
    if len(files) != 22 or count != (42 if target == "iphonesimulator" else 0):
        raise RuntimeError((len(files), count))
    meta = dict(target=target, revision=os.environ["GITHUB_SHA"], programs=files, comparisons=count)
    if target == ANDROID:
        lib = Path(os.environ["ANDROID_NDK_LATEST_HOME"]) / "toolchains/llvm/prebuilt/linux-x86_64"
        path = lib / "sysroot/usr/lib" / target / "libc++_shared.so"
        shutil.copyfile(path, results / path.name)
        meta["libc++_shared.so"] = digest(path)
    (results / "summary.json").write_text(json.dumps(meta, indent=2, sort_keys=True) + "\n")
    summary = f"{target} built {len(files)} translated programs and ran {count} comparisons."
    print(summary)
    with open(os.environ["GITHUB_STEP_SUMMARY"], "a") as f:
        print(summary, file=f)


if __name__ == "__main__":
    main(sys.argv[1])
