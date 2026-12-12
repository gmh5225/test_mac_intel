"""Run the desktop exception fixtures on their native OS and CPU."""

import json
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys

from pinned import get_inputs

SOURCES = json.loads(Path(__file__).with_name("desktop.json").read_text())
# Each value is the number of required observations, including runtime controls.
SUITES = {
    "linux-amd64": {"fatal": 8},
    "linux-arm64": {"fatal": 8, "go-arm": 20, "linux-itanium": 62},
    "darwin-amd64": {"fatal": 8, "go-intel": 20, "intel-cxx": 48, "intel-mixed": 18},
    "darwin-arm64": {"fatal": 8},
    "windows-amd64": {"fatal": 8, "msvc-runtime": 14, "msvc-gs": 8},
    "windows-arm64": {"fatal": 8, "msvc-runtime": 6, "msvc-unwind": 14,
                      "msvc-compilers": 8, "win-go": 32, "win-rust": 16},
}


def observations(name, data):
    if name == "fatal":
        for profile in data["profiles"]:
            if "error" in profile or len(profile["checks"]) != 2:
                raise ValueError(profile)
            for check in profile["checks"]:
                yield check["match"]
    elif name.startswith("msvc-"):
        for check in data:
            yield check["match"]
    elif name == "win-go":
        for check in data["runs"]:
            yield check["matched"]
    elif name == "win-rust":
        # The historical fixture also contains four explicit unwind refusals.
        # Rebuilt FH3 unwind projections run independently under msvc-unwind.
        if sum(case.get("refusal", False) for case in data["cases"]) != 4:
            raise ValueError("Missing Windows Rust refusal controls")
        for case in data["cases"]:
            for check in case["runs"]:
                yield check["matched"]
    elif name == "linux-itanium":
        for cases in data["cases"].values():
            for check in cases:
                yield check["match"]
    elif name in ("go-arm", "go-intel"):
        for case in data["cases"].values():
            if "error" in case or set(case["checks"]) != {"ordinary", "crash"}:
                raise ValueError(case)
            for check in case["checks"].values():
                yield check["exact_output_or_crash_line_matches"]
    elif name in ("intel-cxx", "intel-mixed"):
        for case in data["cases"].values():
            for check in case["checks"]:
                yield check["match"]
    else:
        raise ValueError(name)


def run_suite(target, name, root, results):
    folder = root / ".github" / "mobile-eh"
    work = root / "work"
    work.mkdir(parents=True)
    env = dict(os.environ, RUNNER_TEMP=str(work))
    get_inputs(SOURCES[name], folder, target if name == "fatal" else None)

    def run(*args, cwd=root):
        subprocess.run([sys.executable, *args], cwd=cwd, env=env, check=True)

    receipt = work / "evidence" / "receipt.json"
    try:
        if name == "fatal":
            receipt = work / target / "observations.json"
            run(folder / "replay.py", target)
        elif name.startswith("msvc-"):
            receipt = work / "check" / "results.json"
            run(folder / "run.py", "arm64" if target.endswith("arm64") else "x64")
        elif name == "win-go":
            receipt = work / "eh" / "observations.json"
            run(folder / "replay.py")
        elif name == "win-rust":
            receipt = work / "verify" / "receipt.json"
            source = root / "reference"
            get_inputs(SOURCES["win-rust-originals"], source)
            run(source / "originals.py")
            (work / "rust").rename(root / "originals")
            shutil.copyfile(root / "originals/receipt.json", results / "rust-originals.json")
            run(folder / "qualified.py")
        elif name == "linux-itanium":
            receipt = folder / "evidence" / "receipt.json"
            run(folder / "replay.py", cwd=folder)
        elif name in ("go-arm", "go-intel"):
            host = name.split("-")[1]
            run(folder / "replay.py", host, folder / (host + ".tar.gz"), receipt.parent)
        elif name in ("intel-cxx", "intel-mixed"):
            from intel import compare
            source = root / "reference"
            get_inputs(SOURCES[name + "-originals"], source)
            if name == "intel-cxx":
                run(source / "capture.py", cwd=source)
            else:
                run(source / "capture-intel.py", source / "other-arm.tar.gz", source / "originals")
            shutil.copyfile(source / "originals/receipt.json", results / (name + "-originals.json"))
            compare(folder / "fixtures.tar.gz", source / "originals", receipt)
        else:
            raise ValueError(name)
    finally:
        if receipt.exists():
            shutil.copyfile(receipt, results / (name + ".json"))
    checks = list(observations(name, json.loads(receipt.read_text())))
    if len(checks) != SUITES[target][name] or not all(check is True for check in checks):
        raise RuntimeError(f"{name} had {sum(checks)} matches in {len(checks)} observations")
    return len(checks)


def main(target):
    cpu = platform.machine().lower().replace("x86_64", "amd64").replace("aarch64", "arm64")
    if target != f"{platform.system().lower()}-{cpu}":
        raise RuntimeError(f"Wrong host for {target}")
    tmp = Path(os.environ["RUNNER_TEMP"])
    results = tmp / "results"
    results.mkdir(exist_ok=True)
    meta = dict(target=target, revision=os.environ["GITHUB_SHA"], host=platform.platform(), suites={})
    failures = []
    for name in SUITES[target]:
        print(f"::group::{name} on {target}", flush=True)
        try:
            meta["suites"][name] = run_suite(target, name, tmp / ("eh-" + name), results)
        except Exception:
            import traceback
            traceback.print_exc()
            failures.append(name)
        finally:
            print("::endgroup::", flush=True)
            (results / "summary.json").write_text(json.dumps(meta, indent=2) + "\n")
    if failures:
        raise RuntimeError(f"Failed suites on {target}: {failures}")
    print(target, meta["suites"])


if __name__ == "__main__":
    main(sys.argv[1])
