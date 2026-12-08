from elftools.elf.elffile import ELFFile
from hashlib import sha256
import json
import math
import os
import random
import shutil
import subprocess as sp

from openblas import prepare as openblas
from vlc import cases as vlc_cases


def group(r, w, base, build, lib, ice, flags, save, config, cases):
    def run(*args):
        sp.run(args, check=True)

    def get(*args):
        return sp.check_output(args, text=True).strip()

    read = lambda p: json.loads(p.read_bytes())
    source = read(r / "source.json")
    assert tuple(source) == ("base", "entry")
    save("cpu", json.loads(get("lscpu", "--json")))
    blas, blas_meta = openblas(w, read(r / "openblas.json"))
    vlc, vlc_meta = vlc_cases(w, read(r / "vlc.json"))
    selected = {k: cases[k + "/0"][1:] for k in ("libmvec-amd64", "putty-complete", "openssl-expanded", "putty-32-0.85")}
    selected.update({k: (blas | vlc)[k] for k in ("openblas-i386-nehalem", "openblas-i386-core2", "vlc-avcodec-avx2", "vlc-x264-sse2")})
    save("inputs", dict(openblas=blas_meta, vlc=vlc_meta))
    wrappers = ["-Wl,--wrap=" + n for n in ("X86_get_op_access", "X86_option", "X86_postprinter",
                "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss")]
    wrappers.append("-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld"))
    dialects = ("intel", "att")
    drivers = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    for route in dialects:
        run(*drivers, "-c", r / (route + "-driver.cpp"), "-o", w / (route + ".o"))
    run(*drivers, r / "intel-only.cpp", ice, *flags, "-o", w / "fast")
    images = {}
    for tag, node in source.items():
        run("git", "-C", base, "read-tree", "--reset", "-u", "HEAD")
        patch = r / (tag + ".patch")
        assert sha256(patch.read_bytes()).hexdigest() == node["sha256"]
        if patch.stat().st_size:
            run("git", "-C", base, "apply", "--index", patch)
        assert get("git", "-C", base, "write-tree") == node["tree"]
        run("cmake", "--build", build, "--parallel", "4", "--target", "capstone_static", "capstone_x86_printer_access")
        helper, = build.rglob("libcapstone_x86_printer_access.a")
        for route in dialects:
            run("clang++", w / (route + ".o"), lib, *flags, helper, *wrappers, "-o", w / (route + "-" + tag))
        unit = w / ("unit-x86-simple-output-" + tag)
        run("clang", "-std=c11", "-O2", "-DCAPSTONE_HAS_X86", "-I", base / "include",
            base / "tests/unit/x86_simple_output.c", lib, *flags, helper, *wrappers, "-o", unit)
        run(unit)
        save("unit-x86-simple-output-" + tag, dict(passed=True))
        targets = ("X86_writeMemoryOutput", "X86_writeVectorOutput", "X86_writeEvexMemoryDispatch",
                   "X86_writeEvexFmaMemory64", "X86_writeVexOutputMiss", "X86_decodeOutputMiss64",
                   "X86_getInstruction")
        tracer = w / ("tracer-" + tag)
        run("clang", "-O2", "-std=c11", "-I", base, "-I", base / "include", "-DTRACK_WRITERS", "-DCOUNT_FORMS",
            r / "routes.c", lib, *flags, helper, *wrappers, *("-Wl,--wrap=" + n for n in targets),
            "-o", tracer)
        report = {}
        for workload, dialect in (("openssl-expanded", "intel"), ("libmvec-amd64", "intel"), ("putty-complete", "intel"),
                                  ("openblas-i386-nehalem", "intel"), ("openblas-i386-nehalem", "att"),
                                  ("openblas-i386-core2", "intel"), ("openblas-i386-core2", "att"),
                                  ("vlc-avcodec-avx2", "intel"), ("vlc-avcodec-avx2", "att"),
                                  ("vlc-x264-sse2", "intel"), ("vlc-x264-sse2", "att"),
                                  ("putty-32-0.85", "intel"), ("putty-32-0.85", "att")):
            buf, index, bits = selected[workload]
            output = get(tracer, buf, index, bits, dialect).splitlines()
            forms = [list(map(int, line.split()[1:])) for line in output if line.startswith("form ")]
            save(workload + "-" + dialect + "-forms-" + tag, forms)
            output = [line for line in output if not line.startswith("form ")]
            misses, header, rows = output[:-len(targets)-1], output[-len(targets)-1], output[-len(targets):]
            records = [list(map(int, row.split())) for row in rows]
            missed = []
            for row in misses:
                marker, family, insn, address, encoding, text = row.split(" ", 5)
                assert marker == "miss"
                mnemonic, op_str = text.split("\t", 1)
                missed.append([int(family), int(insn), address, encoding, mnemonic, op_str])
            assert len(missed) == records[-1][2], (workload, len(missed), records[-1])
            save(workload + "-" + dialect + "-misses-" + tag, missed)
            assert len(records) == len(targets) and records[1][0] == 1
            shared = records[1][1:3]
            expected = workload in ("openssl-expanded", "libmvec-amd64")
            if expected and bits == "64":
                assert shared[1] > 0
            if dialect == "att":
                assert shared == [0, 0], (workload, shared)
            report[workload + "/" + dialect] = [header, shared, records[-1][1:3]]
        save("shared-writer-coverage-" + tag, report)

        with (w / ("intel-" + tag)).open("rb") as f:
            elf = ELFFile(f)
            sections = {s.name: [s["sh_addr"], s["sh_size"], sha256(s.data()).hexdigest()]
                        for s in elf.iter_sections() if s["sh_flags"] & 2}
            wanted = {"printOperand", "X86_register_map", "X86_Intel_printInst",
                      "X86_Intel_printInstructionPrechecked", "X86_reg_access", "tryOutput64",
                      "X86_disasmIter32", "X86_disasmIterText", "ARM_getInstruction", "AArch64_getInstruction",
                      "PPC_getInstruction", "Mips_getInstruction", "RISCV_getInstruction", "writePackedMemory"}
            functions = {}
            for s in elf.get_section_by_name(".symtab").iter_symbols():
                if s.name in wanted and s["st_size"]:
                    functions.setdefault(s.name, []).append([s["st_value"], s["st_size"]])
            images[tag] = dict(sections=sections, functions=functions)
    save("images", images)
    save("complete", dict(complete=True, source=source))
