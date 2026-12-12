import hashlib
import json
import subprocess as sp

from openblas import prepare as openblas
from vlc import cases as vlc_cases
from paired import attribute


def group(r, w, base, build, lib, ice, flags, save, config, cases):
    run = lambda *args: sp.run(args, check=True)
    get = lambda *args: sp.check_output(args, text=True).strip()
    read = lambda path: json.loads(path.read_bytes())
    src = read(r / "source.json")
    patch = r/"base.patch"
    assert hashlib.sha256(patch.read_bytes()).hexdigest() == src["base"]["sha256"]
    if patch.stat().st_size:
        run("git", "-C", base, "apply", "--index", patch)
    assert get("git", "-C", base, "write-tree") == src["base"]["tree"]
    save("cpu", read_json(get("lscpu", "--json")))
    blas, blas_meta = openblas(w, read(r / "openblas.json"))
    vlc, vlc_meta = vlc_cases(w, read(r / "vlc.json"))
    save("inputs", dict(openblas=blas_meta, vlc=vlc_meta))
    run("cmake", "-S", build.parent / "project", "-B", build, "-DCMAKE_C_FLAGS=-gline-tables-only")
    run("cmake", "--build", build, "--target", "capstone_static",
        "capstone_x86_printer_access", "--parallel", "4")
    archive, = build.rglob("libcapstone_x86_printer_access.a")
    wrap = ["-Wl,--wrap=" + name for name in ("X86_get_op_access", "X86_option",
            "X86_postprinter", "X86_scanNativeBatch", "X86_decodeRegisterFallback32",
            "X86_decodeATT32VectorMiss", "X86_getInstructionAfterExtensions", "X86_get_insn_id", "cs_option")]
    linker = [archive, *wrap, "-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld")]
    driver_flags = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-DFIRST_BYTE", "-I", base, "-I", base / "include"]
    exe_hash = {}
    for dialect in ("intel", "att"):
        exe = w / dialect
        run(*driver_flags, r / (dialect + "-driver.cpp"), lib, *flags, *linker, "-o", exe)
        exe_hash[dialect] = hashlib.sha256(exe.read_bytes()).hexdigest()
    targets = {"intel/" + name: cases[name + "/0"][1:] for name in ("libmvec-amd64", "putty-complete")}
    targets.update({"att/" + name: vlc[name] for name in ("vlc-x264-sse2", "vlc-avcodec-avx2")})
    targets["att/libmvec-amd64"] = cases["libmvec-amd64/0"][1:]
    attribute(r, w, targets, save)
    save("complete", dict(complete=True,source=src, exe_hash=exe_hash, cases=sorted(targets)))


def read_json(text):
    return json.loads(text)
