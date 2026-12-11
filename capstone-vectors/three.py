from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib
import json
import math
import os
import platform
import random
import shutil
import subprocess as sp

import neon


def group(root, work, source, build, archive, _iced, flags, save, _config, _cases):
    def get(*args):
        return sp.check_output(args, text=True).strip()

    def run(*args):
        sp.run(args, check=True)

    digest = lambda data: hashlib.sha256(data).hexdigest()
    spec = json.loads((root / "source.json").read_bytes())
    host = platform.machine()
    assert host == "x86_64"
    save("cpu", json.loads(get("lscpu", "--json")))
    original = None
    bridge = work / "thumb-option.c"
    bridge.write_text("""#include <capstone/capstone.h>
CAPSTONE_EXPORT cs_err cs_probe_thumb_option(csh h, cs_opt_type opt, size_t value) {
    return cs_option(h, opt, value);
}
""")
    for stage, node in spec.items():
        assert get("git", "-C", source, "write-tree") == node["from_tree"]
        patch = root / (stage + ".patch")
        assert digest(patch.read_bytes()) == node["sha256"]
        if patch.stat().st_size:
            run("git", "-C", source, "apply", "--index", patch)
        assert get("git", "-C", source, "write-tree") == node["tree"]
        run("cmake", "--build", build, "--target", "capstone_static",
            "capstone_x86_printer_access", "--parallel", "4")
        objects = {name: digest(sp.check_output(["ar", "p", archive, name]))
                   for name in get("ar", "t", archive).splitlines()}
        if original is None:
            original = objects
        else:
            assert original.keys() == objects.keys()
            assert {name for name in original if original[name] != objects[name]} == {"ARMMapping.c.o"}
        helper, = build.rglob("libcapstone_x86_printer_access.a")
        layout = source / "arch/X86/X86PrinterAccess.ld"
        wrap = ("X86_get_op_access", "X86_option", "X86_postprinter", "cs_option",
                "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss",
                "X86_getInstructionAfterExtensions", "X86_get_insn_id")
        links = [*flags, helper, "-Wl,-T," + str(layout), "-Wl,--undefined=X86_disasmIterText",
                 *("-Wl,--wrap=" + n for n in wrap)]
        binary = work / ("thumb-" + stage)
        run("clang++", "-O3", "-std=c++17", "-I", source / "include", root / "thumb.cpp",
            archive, *links, "-o", binary)
        shutil.copyfile(binary, binary.with_name(binary.name + "-copy"))
        with binary.open("rb") as stream:
            image = ELFFile(stream)
            names = ("getThumbScanInstruction", "getA32ScanInstruction", "ARM_getInstruction",
                     "ARM_selectA32ScanDecoder", "X86_disasmIter32", "cs_disasm_iter",
                     "RISCV_getInstruction", "AArch64_getInstruction", "PPC_getInstruction", "Mips_getInstruction")
            symbols = {s.name: [s["st_value"], s["st_size"]]
                       for s in image.get_section_by_name(".symtab").iter_symbols()
                       if s.name in names and s["st_size"]}
            assert ("getThumbScanInstruction" in symbols) == (stage == "entry")
            save("symbols-" + stage, symbols)
        run("clang", "-shared", "-fPIC", "-I", source / "include", bridge,
            "-Wl,--whole-archive", archive, "-Wl,--no-whole-archive",
            *links, "-lm", "-o", work / (stage + ".so"))

    domain = work / "thumb-domain"
    run("clang++", "-O2", "-std=c++20", "-I", source / "include",
        root / "thumb-domain.cpp", "-ldl", "-o", domain)
    attempts = int(get(domain, work / "base.so", work / "entry.so"))
    assert attempts == 4 * (2 + 3 + 3) * 65536 + 2
    save("exact", {"comparisons": attempts})

    jpeg = json.loads((root / "neon-input.json").read_bytes())["code"]["t"]
    code = neon.collect()["t"]
    assert len(code) == jpeg["bytes"] and digest(code) == jpeg["sha256"]
    binary = work / "jpeg-thumb.text"
    binary.write_bytes(code)
    region_path = work / "jpeg-thumb.tsv"
    region_path.write_text("".join(f"{r['offset']} {r['bytes']}\n" for r in jpeg["regions"]))
    tags = ["base", "base-copy", "entry", "entry-copy"]
    active = work / "active-benchmark"
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    result = {}
    for mode in (0, 64):
        for detail in (0, 1, 2):
            key = f"{mode}/{detail}"

            def measure(tag, repeat):
                active.unlink(missing_ok=True)
                os.link(work / ("thumb-" + tag), active)
                vals = list(map(int, get("setarch", host, "-R", active, binary, region_path,
                                         str(mode), str(detail), str(repeat)).split()))
                assert len(vals) == 6 and min(vals[:2]) > 0
                return vals

            initial = measure("base", 1)
            assert initial[2] > 4000
            for tag in tags:
                assert measure(tag, 1)[2:] == initial[2:]
            reps = max(1, math.ceil(10e6 / initial[0]))
            expected = measure("base", reps)[2:]
            blocks = []
            rng = random.Random(key + os.environ["GITHUB_RUN_ID"] + os.environ["RUNNER_NAME"])
            for _ in range(19):
                rng.shuffle(tags)
                block = {tag: [0, 0] for tag in tags}
                for tag in tags + tags[::-1]:
                    row = measure(tag, reps)
                    assert row[2:] == expected
                    for n in (0, 1):
                        block[tag][n] += row[n]
                blocks.append(block)
            result[key] = dict(blocks=blocks, records=initial[2:])
    save("thumb", result)
    save("complete", dict(complete=True, source=spec, comparisons=attempts, cases=len(result)))
