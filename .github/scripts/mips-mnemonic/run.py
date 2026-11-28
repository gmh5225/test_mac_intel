"""Measure the actual candidate package and two published packages with the stock driver."""
from pathlib import Path
import gzip
import json
import os
import platform
import shutil
import subprocess
import tempfile

from compare import assembly_flags, compare, digest, inputs

REVISIONS = {"r17": "93a7e578d2b105139e938d1da8b502d0689a25a0",
             "r18": "7941990111b5e6c3510c222b6f695377d4a5f0de",
             "candidate": os.environ["LLVM_REVISION"]}
ARCHIVES = {
    "Linux": ["589d35764bb0ba41971d5785b7c2df19e94c9b1cb30fed1a20ac0ceca8d709f4",
              "df734c00f29da8249a1ebb776d2ed675befa72332f25dd5b52b05a39f0327ffe"],
    "Darwin": ["021eee406e9a7f66b5f855ec11683800ef510ccca531e0c4e7f6b1b3cf1fa4b2",
               "aca36f37ac7d2c1093581228c4e8cbe3f8b031509927183fb39461613078fb84"],
    "Windows": ["9adc3d1d90692a1f2b0ccde70d6d004029e07e4836d5c02ed81708efed3f4441",
                "2c9f19ea398d61cfe5776ca89c66e40c357d40c304b6fb911c81af288cab1d6d"],
}


def check(args, cwd=None):
    return subprocess.check_output(args, cwd=cwd, text=True, errors="replace").strip()


def write(file, value):
    file.write_text(json.dumps(value, indent=2) + "\n", encoding="utf-8")


def instruction_counts(exes, directory, evidence, objects):
    totals = {}
    for kind, code in {"empty": ".text\n", **inputs()}.items():
        source = directory / "trace.s"
        source.write_bytes(code.encode())
        summary = {}
        for version, exe in exes.items():
            trace, obj = directory / "trace.out", directory / "trace.o"
            subprocess.run(["valgrind", "--tool=callgrind", "--callgrind-out-file=" + str(trace),
                            exe, *assembly_flags(kind),
                            source, "-o", obj], check=True)
            sha = digest(obj)
            assert objects.setdefault(kind, sha) == sha, (kind, sha)
            with gzip.open(evidence / (kind + "-" + version + ".callgrind.gz"), "wb") as compressed:
                with trace.open("rb") as stream:
                    shutil.copyfileobj(stream, compressed)
            summary[version], = [int(line.split()[1]) for line in trace.read_text().splitlines()
                                 if line.startswith("summary:")]
        totals[kind] = summary
    write(evidence / "instruction-counts.json", totals)


def main():
    system = platform.system()
    windows = system == "Windows"
    root = Path.cwd()
    recipe = Path(__file__).resolve().parent
    evidence = root / "mnemonic-evidence"
    evidence.mkdir()
    temp = Path(os.environ["RUNNER_TEMP"])
    package = os.environ["PACKAGE_NAME"]
    filename = package + (".zip" if windows else ".tar.xz")
    driver_tree = check(["git", "rev-parse", "HEAD:llvm/tools/llvm-mc"])
    assert driver_tree == "fe2dd646d45346aaf30951c0d3f3741bc9e39680"
    assert check(["git", "rev-parse", "HEAD"]) == REVISIONS["candidate"]
    sidecar = (root / (filename + ".sha256")).read_text(encoding="utf-8-sig").split()
    assert sidecar == [digest(root / filename), filename]
    identity = {"source": REVISIONS, "driver_tree": driver_tree, "host": platform.platform(),
                "archive_sha256": {}, "buildinfo": {}}
    with tempfile.TemporaryDirectory(dir=temp, prefix="mips-sdk-") as work:
        work = Path(work)
        exes = {}
        for number, (version, revision) in enumerate(REVISIONS.items()):
            staging = work / "staging"
            if version == "candidate":
                sdk = temp / "pkg" / package
                sha = sidecar[0]
            else:
                staging.mkdir()
                archive = staging / filename
                uri = ("https://github.com/NeverSight/llvm-project/releases/download/"
                       f"neverd-llvm-v23.0.0-{version}/{filename}")
                subprocess.run(["curl", "--fail", "--location", "--retry", "3", "--silent",
                                "--show-error", "--output", archive, uri], check=True)
                sha = digest(archive)
                assert sha == ARCHIVES[system][number], (version, sha)
                subprocess.run(["cmake", "-E", "tar", "xf", filename], check=True, cwd=staging)
                sdk = staging / package
            metadata = (sdk / "BUILDINFO.txt").read_text(encoding="utf-8-sig")
            assert "llvm_commit: " + revision in metadata.splitlines()
            assert "build_type: Release" in metadata.splitlines()
            identity["archive_sha256"][version] = sha
            identity["buildinfo"][version] = metadata
            build = work / version
            cc = "clang-cl" if windows else "clang"
            cxx = "clang-cl" if windows else "clang++"
            subprocess.run(["cmake", "-S", recipe, "-B", build, "-G", "Ninja",
                            "-DCMAKE_BUILD_TYPE=Release", f"-DCMAKE_C_COMPILER={cc}",
                            f"-DCMAKE_CXX_COMPILER={cxx}", "-DMC_SOURCE=" + str(root / "llvm/tools/llvm-mc"),
                            "-DLLVM_DIR=" + str(sdk / "lib/cmake/llvm")], check=True)
            subprocess.run(["cmake", "--build", build, "--parallel", "2", "--target", "llvm-mc"], check=True)
            driver = build / ("llvm-mc.exe" if windows else "llvm-mc")
            version_text = check([driver, "--version"])
            assert "mipsel" in version_text.lower()
            (evidence / (version + "-version.txt")).write_text(version_text)
            dependencies = check((["dumpbin", "/dependents"] if windows else ["otool", "-L"]
                                  if system == "Darwin" else ["ldd"]) + [driver])
            assert "libllvm" not in dependencies.lower() and "not found" not in dependencies.lower()
            (evidence / (version + "-dependencies.txt")).write_text(dependencies)
            exes[version] = driver
            if staging.exists():
                shutil.rmtree(staging)
        write(evidence / "identity.json", identity)
        results = evidence / "pairs.json"
        reference = {"branches": "4adfb3d63922c3d460e5bde74e9fff5557101e58955621aab25263c30079936f",
                     "arithmetic": "cb42ddebdb61cd4adc87d782be99bb06a60f4e6fe1702e44c99ae6ec69570330"}
        compare(exes, results, reference)
        if system == "Linux":
            instruction_counts(exes, work, evidence, json.loads(results.read_bytes())["objects"])


if __name__ == "__main__":
    main()
