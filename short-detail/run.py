from pathlib import Path
import hashlib
import json
import os
import re
import subprocess as sp
import tempfile

root = Path(os.environ["GITHUB_WORKSPACE"])
src = root / "capstone-src"
inputs = root / "short-detail"
evidence = root / "short-detail-evidence"
evidence.mkdir()
report = {}
manifest = json.loads((inputs / "manifest.json").read_text())

def get(*argv):
    return sp.check_output(argv, text=True).strip()

def save(name, obj):
    (evidence / name).write_text(json.dumps(obj, indent=2) + "\n")

assert get("git", "-C", src, "rev-parse", "HEAD") == manifest["parent"]
assert hashlib.sha256((inputs / "candidate.patch").read_bytes()).hexdigest() == manifest["patch"]
sp.run(["git", "-C", src, "apply", "--index", inputs / "candidate.patch"], check=True)
assert get("git", "-C", src, "write-tree") == manifest["tree"]
assert get("uname", "-m") == "x86_64"
report["source"] = manifest
report["cpu"] = next(v["data"] for v in json.loads(get("lscpu", "--json"))["lscpu"] if v["field"] == "Model name:")

with tempfile.TemporaryDirectory(prefix="capstone-short-native-") as tmp:
    work = Path(tmp)
    (work / "CMakeLists.txt").write_text(f'''
cmake_minimum_required(VERSION 3.24)
project(ShortRecordEquivalence C)
add_subdirectory("{src}" capstone)
add_executable(verify "{inputs / "verify.c"}")
target_compile_definitions(verify PRIVATE CAPSTONE_HAS_X86)
target_include_directories(verify PRIVATE "{src}")
target_link_libraries(verify PRIVATE capstone_static m)
''')
    sp.run(["cmake", "-G", "Ninja", "-S", work, "-B", work / "build",
            "-DCMAKE_BUILD_TYPE=Release", "-DCAPSTONE_BUILD_SHARED_LIBS=OFF",
            "-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF", "-DCAPSTONE_BUILD_TESTS=OFF",
            "-DCAPSTONE_BUILD_CSTOOL=OFF", "-DCAPSTONE_USE_DEFAULT_ALLOC=ON",
            *["-DCAPSTONE_" + name + "_SUPPORT=ON" for name in
              ("ARM", "AARCH64", "MIPS", "PPC", "X86", "RISCV")]], check=True)
    exe = work / "build" / "verify"
    sp.run(["cmake", "--build", work / "build", "--target", "verify", "--parallel", "4"], check=True)
    disassembly = get("objdump", "--disassemble=decode_att32_short", exe)
    assert re.search(r"\brep\s+stos ", disassembly) or "rep stosq" in disassembly
    output = get(exe)
    print(output, flush=True)
    assert output == "61440 first-byte records agree\n61440 iterator records agree"
    report["verification"] = output
    report["checked_repeated_store"] = True
    report["build_bytes"] = sum(f.stat().st_size for f in work.rglob("*") if f.is_file())
report["cleanup"] = not work.exists()
save("verification.json", report)

