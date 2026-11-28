"""Measure MSVC Release test compilation with ordinary and precompiled GoogleTest headers."""
import hashlib
import json
import os
from pathlib import Path
import statistics
import subprocess
import sys
import time

TARGETS = ("NeverDLiftTests", "NeverDSemanticTests", "NeverDRegistrationStateTests",
           "NeverDSymbolicTests", "NeverDWindowsProcessTests")
PROJECT = Path("project").resolve()
BUILD = PROJECT / "build-compile-pilot"
REPORT = Path("msvc-compile-evidence.json").resolve()
REPO = Path(__file__).resolve().parents[2]
SOURCE = os.environ["PROJECT_SHA"]

def run(args, *, cwd=PROJECT, capture=False):
    return subprocess.run(args, cwd=cwd, check=True, text=True,
                          stdout=subprocess.PIPE if capture else None,
                          stderr=subprocess.STDOUT if capture else None)

def sha(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()

def save(value):
    temp = REPORT.with_suffix(".tmp")
    temp.write_text(json.dumps(value, indent=2) + "\n")
    temp.replace(REPORT)

def normalized(path):
    return str(path).replace("\\", "/")

def cdb():
    return json.loads((BUILD / "compile_commands.json").read_bytes())

def ninja_target(row):
    # The compile database may contain absolute outputs on Windows. Ninja
    # registers these edges relative to its build directory.
    return (Path(row["directory"]) / row["output"]).relative_to(BUILD).as_posix()

def commands(rows, target):
    marker = "/CMakeFiles/" + target + ".dir/"
    return [r for r in rows if marker in "/" + normalized(r["output"]) and
            Path(r["file"]).suffix.lower() == ".cpp" and "/unittests/" in normalized(r["file"])]

def select(rows):
    result = {}
    for target in TARGETS:
        candidates = sorted(commands(rows, target), key=lambda row: normalized(row["file"]))
        assert len(candidates) >= 8, (target, len(candidates))
        choices = [candidates[(2*i+1)*len(candidates)//16] for i in range(8)]
        for row in choices:
            key = target + "/" + normalized(Path(row["file"]).relative_to(PROJECT))
            result[key] = row
    return result

def configure(mode, cmake_file):
    command = ["cmake", "-S", str(PROJECT), "-B", str(BUILD), "-G", "Ninja",
               "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_C_COMPILER=cl", "-DCMAKE_CXX_COMPILER=cl",
               "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON", "-DBUILD_TESTING=ON", "-DNEVERD_LLVM_PREBUILT=ON",
               "-DNEVERD_ENABLE_BINARY_CORPUS_TESTS=ON", "-DNEVERD_ENABLE_DRIVER_EMULATION=ON",
               "-DNEVERD_BUILD_WEB_MCP=ON", "-DNEVERD_BUILD_PLUGINS=ON", "-DNEVERD_ENABLE_PYTHON_PLUGINS=ON",
               "-DPython3_EXECUTABLE="+sys.executable, "-DCMAKE_PROJECT_TOP_LEVEL_INCLUDES="+cmake_file.as_posix(),
               "-DNEVERD_PILOT_TEST_HEADERS="+("ON" if mode == "pch" else "OFF")]
    clang = os.environ.get("NEVERD_SOURCE_CLANG")
    if clang:
        command.append("-DNEVERD_ARM64E_TEST_CLANG_EXECUTABLE="+clang)
    run(command)

def executable_commands(data):
    return {key:{"file":row["file"], "output":row["output"], "command":row["command"],
                 "directory":row["directory"], "source_sha256":sha(Path(row["file"]))}
            for key,row in data.items()}

def timed(cmd, cwd):
    started = time.perf_counter_ns()
    try:
        run(cmd, cwd=cwd, capture=True)
    except subprocess.CalledProcessError as error:
        print(error.stdout[-5000:], flush=True)
        raise
    return (time.perf_counter_ns()-started)/1e9

def main():
    assert os.name == "nt" and run(["git","rev-parse","HEAD"],capture=True).stdout.strip()==SOURCE
    pchfile = REPO/".github/scripts/neverd-msvc-test-headers.cmake"
    evidence={"source":SOURCE,"targets":TARGETS,"headers":sha(pchfile),"configs":{},"samples":{}}
    variants={}
    for mode in ("plain","pch"):
        configure(mode,pchfile)
        rows=cdb()
        selected=select(rows)
        if mode=="plain":
            prep=[ninja_target(selected[next(k for k in selected if k.startswith(t+"/"))]) for t in TARGETS]
        else:
            prep=[ninja_target(r) for r in rows if Path(r["file"]).name=="cmake_pch.cxx" and
                  any("/CMakeFiles/"+t+".dir/" in "/"+normalized(r["output"]) for t in TARGETS)]
            assert len(prep)==len(TARGETS),prep
        run([sys.executable,"scripts/build.py",str(BUILD),"--config","Release","--parallel","4","--target",*prep])
        selected=select(cdb())
        variants[mode]=selected
        evidence["configs"][mode] = {"receipt":json.loads((BUILD/"neverd-build-receipt.json").read_bytes()),
                                     "compile_commands":executable_commands(selected)}
        save(evidence)
    assert set(variants["plain"])==set(variants["pch"]) and len(variants["plain"])==40
    for i,key in enumerate(variants["plain"]):
        local={mode:variants[mode][key] for mode in variants}
        assert local["plain"]["file"]==local["pch"]["file"]
        assert all("cmake_pch" in row["command"] if mode=="pch" else "cmake_pch" not in row["command"]
                   for mode,row in local.items()),key
        times={mode:[] for mode in local}
        order=("plain","pch","pch","plain") if i%2==0 else ("pch","plain","plain","pch")
        for mode in order:
            row=local[mode];target=Path(row["directory"])/row["output"]
            if target.exists():target.unlink()
            times[mode].append(timed(row["command"],Path(row["directory"])))
            assert target.is_file() and target.stat().st_size>0
        evidence["samples"][key]=times
        print(key, times, flush=True)
        save(evidence)
    evidence["aggregate_seconds"]={m:sum(statistics.median(t[m]) for t in evidence["samples"].values())
                                   for m in variants}
    evidence["by_target"]={t:{m:sum(statistics.median(times[m]) for name,times in evidence["samples"].items()
                               if name.startswith(t+"/")) for m in variants} for t in TARGETS}
    save(evidence)
    print(evidence["by_target"], flush=True)

if __name__=="__main__":
    main()
