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
                "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss",
                "X86_getInstructionAfterExtensions", "X86_get_insn_id", "cs_option")]
    wrappers.append("-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld"))
    dialects = ("att",)
    drivers = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    for route in dialects:
        run(*drivers, "-DBOUNDED_TEXT_SIZE", "-c", r / (route + "-driver.cpp"), "-o", w / (route + ".o"))
    run(*drivers, r / "intel-only.cpp", ice, *flags, "-o", w / "fast")
    images = {}
    for tag, node in source.items():
        patch = r / (tag + ".patch")
        assert sha256(patch.read_bytes()).hexdigest() == node["sha256"]
        if patch.stat().st_size:
            run("git", "-C", base, "apply", "--index", patch)
        assert get("git", "-C", base, "write-tree") == node["tree"]
        run("cmake", "--build", build, "--parallel", "4", "--target", "capstone_static", "capstone_x86_printer_access")
        helper, = build.rglob("libcapstone_x86_printer_access.a")
        interpose = ["-Wl,--wrap=X86_decodePublicFullRecord"] if tag == "entry" else []
        for route in dialects:
            run("clang++", w / (route + ".o"), lib, *flags, helper, *wrappers, *interpose, "-o", w / (route + "-" + tag))
        unit = w / ("unit-x86-simple-output-" + tag)
        run("clang", "-std=c11", "-O2", "-DCAPSTONE_HAS_X86", "-I", base / "include",
            base / "tests/unit/x86_simple_output.c", lib, *flags, helper, *wrappers, *interpose, "-o", unit)
        run(unit)
        save("unit-x86-simple-output-" + tag, dict(passed=True))
        with (w / ("att-" + tag)).open("rb") as f:
            elf = ELFFile(f)
            sections = {s.name: [s["sh_addr"], s["sh_size"], sha256(s.data()).hexdigest()]
                        for s in elf.iter_sections() if s["sh_flags"] & 2}
            wanted = {"printOperand", "X86_register_map", "X86_Intel_printInst",
                      "X86_Intel_printInstructionPrechecked", "X86_reg_access", "tryOutput64",
                      "X86_disasmIter32", "X86_disasmIterText", "X86_writeGatherOutput64",
                      "X86_decodeOutputMiss64", "ARM_getInstruction", "AArch64_getInstruction",
                      "PPC_getInstruction", "Mips_getInstruction", "RISCV_getInstruction", "writePackedMemory"}
            for symbol in ("__wrap_X86_decodePublicFullRecord", "X86_routePublicATT32", "X86_tryPublicATT32Text"):
                value = elf.get_section_by_name(".symtab").get_symbol_by_name(symbol)
                assert (tag == "entry") == bool(value and value[0]["st_value"]), (symbol, value)
            if tag == "entry":
                symtab = elf.get_section_by_name(".symtab")
                leaf = symtab.get_symbol_by_name("X86_tryPublicATT32Text")[0]
                canonical = symtab.get_symbol_by_name("cs_decode_full_insn")[0]
                assert leaf["st_value"] != canonical["st_value"]
            functions = {}
            for s in elf.get_section_by_name(".symtab").iter_symbols():
                if s.name in wanted and s["st_size"]:
                    functions.setdefault(s.name, []).append([s["st_value"], s["st_size"]])
            images[tag] = dict(sections=sections, functions=functions)
    save("images", images)
    for stage in source:
        for route in dialects:
            binary = w / (route + "-" + stage)
            copy = binary.with_name(binary.name + "-copy")
            shutil.copy2(binary, copy)
            assert sha256(binary.read_bytes()).digest() == sha256(copy.read_bytes()).digest()

    times = {}
    executing = w / 'active-benchmark'
    for name, (buf, index, bits) in selected.items():
        for route in dialects:
            if route == "att" and name not in selected:
                continue
            for mode in ((0, 1, 2) if route == "intel" else (1, 2)):
                key = f"{name}/{route}/{mode}"
                order = list(source) + ["base-copy", "entry-copy"]
                if mode:
                    order.extend(("iced", "public-base", "public-base-copy", "public-entry", "public-entry-copy"))

                def play(tag, n):
                    if tag == "iced":
                        exe, engine = w / "fast", "fast"
                    elif tag.startswith("public-"):
                        exe, engine = w / (route + "-" + tag.removeprefix("public-")), "capstone"
                    else:
                        exe, engine = w / (route + "-" + tag), "private"
                    executing.unlink(missing_ok=True)
                    os.link(exe, executing)
                    row = list(map(int, get("setarch", "x86_64", "-R", executing, engine,
                                            str(mode), str(n), buf, index, bits).split()))
                    assert len(row) == 6 and min(row[:2]) > 0
                    return row

                runs = {k: play(k, 1) for k in order}
                assert all(runs[k][2:] == runs["base"][2:] for k in source), key
                assert runs["public-base"][2:] == runs["public-entry"][2:], key
                assert all(z[2:5] == runs["base"][2:5] for z in runs.values()), key
                reps = max(1, math.ceil(8e6 / min(v[0] for v in runs.values())))
                records = {k: play(k, reps)[2:] for k in order}
                rng = random.Random(key + os.environ["GITHUB_RUN_ID"] + os.environ["RUNNER_NAME"])
                blocks = []
                for _ in range(19):
                    rng.shuffle(order)
                    block = {k: [0, 0] for k in order}
                    for tag in order + order[::-1]:
                        row = play(tag, reps)
                        assert row[2:] == records[tag]
                        for c in (0, 1):
                            block[tag][c] += row[c]
                    blocks.append(block)
                times[key] = dict(reps=reps, records=records, blocks=blocks)
    save("timings", times)
    assert len(times) == 16
    save("complete", dict(complete=True, source=source))
