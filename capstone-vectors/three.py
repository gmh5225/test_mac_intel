import hashlib
import json
import math
import os
import random
import subprocess as sp


def group(r, w, base, build, lib, ice, flags, save, config, cases):
    run = lambda *args: sp.run(args, check=True)
    get = lambda *args: sp.check_output(args, text=True).strip()
    src = json.loads((r / "source.json").read_bytes())
    assert get("git", "-C", base, "write-tree") == src["base"]["tree"]
    save("cpu", json.loads(get("lscpu", "--json")))
    run("cmake", "--build", build, "--target", "capstone_x86_printer_access", "--parallel", "4")
    archive, = build.rglob("libcapstone_x86_printer_access.a")

    compile_args = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    wrap = ["-Wl,--wrap=" + name for name in ("X86_get_op_access", "X86_option",
            "X86_postprinter", "X86_scanNativeBatch", "X86_decodeRegisterFallback32",
            "X86_decodeATT32VectorMiss")]
    linker = [archive, *wrap, "-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld")]
    run("cmake", "-S", build.parent / "project", "-B", build, "-DCMAKE_C_FLAGS=-gline-tables-only")
    run("cmake", "--build", build, "--target", "capstone_static",
        "capstone_x86_printer_access", "--parallel", "4")
    assert tuple(src) == ("base", "entry")
    for label, node in src.items():
        patch = r / (label + ".patch")
        assert hashlib.sha256(patch.read_bytes()).hexdigest() == node["sha256"]
        if patch.stat().st_size:
            run("git", "-C", base, "apply", "--index", patch)
            run("cmake", "--build", build, "--target", "capstone_static",
                "capstone_x86_printer_access", "--parallel", "4")
        assert get("git", "-C", base, "write-tree") == node["tree"]
        for tag in ("standard", "bounded"):
            defs = ["-DBOUNDED_TEXT_SIZE"] if tag != "standard" else []
            activate = ["-Wl,--undefined=X86_linkFixedIntel64"] if label == "entry" else []
            run(*compile_args, *defs, r / "intel-driver.cpp", lib, *flags, *linker, *activate,
                "-o", w / (label + "-" + tag))
    run(*compile_args, r / "intel-only.cpp", ice, *flags, "-o", w / "ice")
    from openblas import prepare
    blas, info = prepare(w, json.loads((r/"openblas.json").read_text()))
    save("openblas-inputs", info)
    cases.update({name+"/0":(0,*data) for name,data in blas.items()})
    from vlc import cases as vlc_cases
    media, metadata = vlc_cases(w, json.loads((r/"vlc.json").read_text()))
    save("vlc-inputs", metadata)
    cases.update({name+"/0":(0,*data) for name,data in media.items()})
    from pc_profile import attribute
    use = {"libmvec-amd64": (1, 2), "putty-complete": (1, 2), "openssl-expanded": (2,)}
    attribute(r, w, {name: cases[name + "/0"][1:] for name in use}, use, w/"ice", save)
    save("complete", dict(complete=True,source=src))
