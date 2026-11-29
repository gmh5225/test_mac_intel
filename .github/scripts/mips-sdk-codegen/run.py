"""Measure object emission by the published and candidate SDKs on the same runner."""
from pathlib import Path
import gzip
import hashlib
import json
import os
import platform
import random
import shutil
import statistics
import subprocess
import tempfile

CASES = [
    # The published r21 selector cannot compile the microMIPS version.
    ("global-address", "n32", "mips64r6", ""),
    ("select", "n32", "mips64r2", ""),
    ("micromips64-scalar", "n32", "mips64r2", "+micromips"),
    ("select", "o32", "mips32r2", "+micromips"),
    ("o32-fp-conditions", "o32", "mips32r2", "+micromips,+fpxx,+nooddspreg"),
    ("micromips64r6-scalar", "n64", "mips64r6", "+micromips"),
    ("mul", "n64", "mips64r6", ""),
]
TRIPLES = {"o32": "mipsel-linux-gnu", "n32": "mips64-linux-gnuabin32",
           "n64": "mips64el-linux-gnuabi64"}
# Each position and each directed predecessor occurs once in four rounds.
ORDERS = [
    ("base", "new", "repeat", "r21"), ("new", "r21", "base", "repeat"),
    ("r21", "repeat", "new", "base"), ("repeat", "base", "r21", "new"),
]


def digest(path):
    with path.open("rb") as data:
        return hashlib.file_digest(data, "sha256").hexdigest()


def write(path, value):
    path.write_text(json.dumps(value, indent=2) + "\n", encoding="utf-8")


def output(args):
    return subprocess.check_output(args, text=True).strip()


def summarize(rows):
    results = {}
    for baseline, candidate in [("r21", "new"), ("base", "new"), ("base", "repeat")]:
        ratios = [100 * (sum(row[candidate] for row in group)
                         / sum(row[baseline] for row in group) - 1) for group in rows]
        rng = random.Random(2375)
        boot = sorted(statistics.median(rng.choices(ratios, k=len(ratios))) for _ in range(8000))
        results[baseline + "/" + candidate] = {"median_percent": statistics.median(ratios),
                                                "interval_95": [boot[199], boot[-200]]}
    return results


def main():
    root = Path.cwd()
    recipe = Path(__file__).resolve().parent
    evidence = root / "codegen-evidence"
    evidence.mkdir(exist_ok=True)
    cfg = json.loads((recipe / "pins.json").read_bytes())
    system = platform.system()
    windows = system == "Windows"
    host = {"system": system, "processor": platform.processor()}
    if system == "Linux":
        available = sorted(os.sched_getaffinity(0))
        os.sched_setaffinity(0, {available[0]})
        host.update(available=available, cpu=available[0], topology=output(["lscpu", "--json"]))
    package = {"Linux": "neverd-llvm-linux-x86_64", "Windows": "neverd-llvm-windows-x64",
               "Darwin": "neverd-llvm-macos-arm64"}[system]
    filename = package + (".zip" if windows else ".tar.xz")
    inputs = root / "fork" / "llvm/test/CodeGen/Mips"
    assert output(["git", "-C", root / "fork", "rev-parse", "HEAD"]) == cfg["new"]["source"]
    def input_path(stem):
        return (recipe if stem == "o32-fp-conditions" else inputs) / (stem + ".ll")

    for name, sha in cfg["inputs"].items():
        actual = digest(input_path(name))
        assert actual == sha, (name, actual, sha)
    with tempfile.TemporaryDirectory(dir=os.environ["RUNNER_TEMP"]) as temp:
        work = Path(temp)
        exes = {}
        identity = {"platform": platform.platform(), "host": host, "archives": {}, "buildinfo": {},
                    "executables": {}, "driver": digest(recipe / "emit.cpp"), "input_ir": cfg["inputs"]}
        for tag in ("r21", "base", "new"):
            sdk_parent = work / ("sdk-" + tag)
            sdk_parent.mkdir()
            bundle = root / "packages" / tag / filename
            if tag == "r21":
                bundle = sdk_parent / filename
                url = ("https://github.com/NeverSight/llvm-project/releases/download/"
                       "neverd-llvm-v23.0.0-r21/" + filename)
                subprocess.run(["curl", "--fail", "--location", "--retry", "3", "--silent",
                                "--show-error", "--output", bundle, url], check=True)
            sha = digest(bundle)
            assert sha == cfg[tag]["packages"][filename], (tag, sha)
            subprocess.run(["cmake", "-E", "tar", "xf", bundle], cwd=sdk_parent, check=True)
            sdk = sdk_parent / package
            info = (sdk / "BUILDINFO.txt").read_text(encoding="utf-8-sig")
            assert "llvm_commit: " + cfg[tag]["source"] in info.splitlines()
            assert "build_type: Release" in info.splitlines()
            build = work / ("build-" + tag)
            subprocess.run(["cmake", "-S", recipe, "-B", build, "-G", "Ninja",
                            "-DCMAKE_BUILD_TYPE=Release",
                            "-DCMAKE_C_COMPILER=" + ("clang-cl" if windows else "clang"),
                            "-DCMAKE_CXX_COMPILER=" + ("clang-cl" if windows else "clang++"),
                            "-DLLVM_DIR=" + str(sdk / "lib/cmake/llvm")], check=True)
            subprocess.run(["cmake", "--build", build, "--target", "emit-object"], check=True)
            exe = build / ("emit-object.exe" if windows else "emit-object")
            deps = output((["dumpbin", "/dependents"] if windows else
                           ["otool", "-L"] if system == "Darwin" else ["ldd"]) + [exe])
            assert "libllvm" not in deps.lower() and "not found" not in deps.lower()
            exes[tag] = exe
            identity["archives"][tag] = sha
            identity["buildinfo"][tag] = info
            identity["executables"][tag] = digest(exe)
            shutil.rmtree(sdk_parent)
        exes["repeat"] = exes["base"]
        write(evidence / "identity.json", identity)
        rows, objects = [], {}
        sample = work / "result.o"

        def command(tag, case, repeat):
            stem, abi, cpu, features = case
            return [exes[tag], input_path(stem), TRIPLES[abi], cpu, abi, features,
                    str(repeat), sample]

        def verify(case):
            name = "-".join(case[:2])
            sha = digest(sample)
            assert objects.setdefault(name, sha) == sha, name

        for i in range(16):
            cases = list(enumerate(CASES))
            random.Random(330 + i // 2).shuffle(cases)
            if i % 2:
                cases.reverse()
            row = {}
            for index, case in cases:
                pair = {}
                for tag in ORDERS[(i + index) % 4]:
                    seconds = float(output(command(tag, case, 128)))
                    assert seconds > 0, (case, seconds)
                    verify(case)
                    pair[tag] = seconds
                row["-".join(case[:2])] = pair
            rows.append(row)
            if i % 4 == 3:
                print("Completed timing round", i + 1, flush=True)
        write(evidence / "timing.json",
              {"rounds": rows, "objects": objects, "compilations": 128, "warmups": 3,
               "aggregate": summarize([list(r.values()) for r in rows]),
               "per_case": {name: summarize([[row[name]] for row in rows]) for name in objects}})
        # r21 rejects this particular GOT load. Compare the two revisions
        # which both produce the same microMIPS object, keeping it separate
        # from the common six-input timing above.
        case = ("global-address", "n32", "mips64r6", "+micromips")
        extra_rows, extra_object = [], None
        for i in range(18):
            order = ("base", "new", "repeat") if i % 2 == 0 else ("repeat", "new", "base")
            shift = i // 2 % 3
            row = {}
            for tag in order[shift:] + order[:shift]:
                row[tag] = float(output(command(tag, case, 128)))
                sha = digest(sample)
                if extra_object is None:
                    extra_object = sha
                assert row[tag] > 0 and extra_object == sha
            extra_rows.append(row)
        write(evidence / "micro-got.json", {"rounds": extra_rows, "object": extra_object})
        if system == "Linux":
            counts = {}
            trace = work / "trace.out"
            for case in CASES:
                key = "-".join(case[:2])
                values = {}
                for tag in ("r21", "base", "new", "repeat"):
                    subprocess.run(["valgrind", "--tool=callgrind", "--collect-atstart=no",
                                    "--toggle-collect=LLVMTargetMachineEmitToMemoryBuffer",
                                    "--callgrind-out-file=" + str(trace),
                                    *command(tag, case, 2)], check=True)
                    verify(case)
                    lines = trace.read_text().splitlines()
                    assert "events: Ir" in lines
                    count, = [int(line.split()[1]) for line in lines if line.startswith("summary:")]
                    assert count > 100000
                    values[tag] = count
                    with gzip.open(evidence / (key + "-" + tag + ".callgrind.gz"), "wb") as out:
                        with trace.open("rb") as data:
                            shutil.copyfileobj(data, out)
                counts[key] = values
            write(evidence / "instructions.json", counts)


if __name__ == "__main__":
    main()
