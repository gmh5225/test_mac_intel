"""Run public i386 startup projections against the Windows UCRT."""
import hashlib
import os
import pathlib
import subprocess
import concurrent.futures
root = pathlib.Path(__file__).resolve().parent
programs = sorted(root.glob("*.c"))
assert len(programs) == 48
def check(job):
    src, mode = job
    name = src.stem + "-" + mode
    obj, exe = name + ".obj", name + ".exe"
    subprocess.run(["clang-cl", "/nologo", "/w", "/MD", "/TC", "/clang:-m32",
                    "/clang:-fno-builtin", "/clang:-fno-strict-aliasing",
                    "/clang:-fno-omit-frame-pointer", "/" + mode, "/Fo" + obj,
                    "/Fe" + exe, str(src)], check=True)
    p = pathlib.Path(exe).resolve()
    raw = p.read_bytes()
    offset = int.from_bytes(raw[60:64], "little")
    assert raw[offset:offset+6] == b"PE\x00\x00L\x01"
    result = subprocess.run([str(p)],timeout=20)
    assert result.returncode == 0,(name,result.returncode)
    count = 14 if src.stem.endswith("-image") else 10
    sha = hashlib.sha256(src.read_bytes().replace(b"\r\n", b"\n")).hexdigest()
    print("OK_UCRT", src.stem, mode, count, sha, hashlib.sha256(raw).hexdigest(),flush=True)
    return count
with concurrent.futures.ThreadPoolExecutor(3) as pool:
    counts = list(pool.map(check, [(src,opt) for src in programs for opt in ("Od","O2")]))
assert sum(counts) == 1152
print("TOTAL_UCRT",len(counts),sum(counts))
