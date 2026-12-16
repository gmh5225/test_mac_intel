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
    assert tuple(source) == ('base', 'entry')
    save("cpu", json.loads(get("lscpu", "--json")))
    from inputs16 import extra
    ext=extra(r,w,save)
    selected={n:(bin,ix,'16') for n,(_,bin,ix) in ext.items()}
    obj=w/'scalar16.o'
    text=obj.with_suffix('.text')
    run('clang','-O2','-ffreestanding','-fno-vectorize','-fno-slp-vectorize','-m16','-c',r/'scalar.c','-o',obj)
    run('objcopy','-O','binary','-j','.text',obj,text)
    save("scalar16",dict(sha256=sha256(text.read_bytes()).hexdigest(),size=text.stat().st_size))
    ix=w/'scalar16.tsv'
    ix.write_text(f'0 {text.stat().st_size} 4096\n')
    selected['scalar16']=(text,ix,'16')
    assert len(selected)==4
    wrappers = ["-Wl,--wrap=" + n for n in ("X86_get_op_access", "X86_option", "X86_postprinter",
                "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss", "cs_option")]
    wrappers.append("-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld"))
    dialects = ("intel","att")
    drivers = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    for route in dialects:
        run(*drivers, "-DBOUNDED_TEXT_SIZE", "-c", r / (route + "-driver.cpp"), "-o", w / (route + ".o"))
    run(*drivers, r / "gas.cpp", ice, *flags, "-o", w / "gas")
    images = {}
    locations={}
    for tag, node in source.items():
        assert get("git","-C",base,"write-tree")==node["from_tree"]
        patch = r / (tag + ".patch")
        assert sha256(patch.read_bytes()).hexdigest() == node["sha256"]
        if patch.stat().st_size:
            run("git", "-C", base, "apply", "--index", patch)
        assert get("git", "-C", base, "write-tree") == node["tree"]
        run("cmake", "--build", build, "--parallel", "4", "--target", "capstone_static", "capstone_x86_printer_access")
        helper, = build.rglob("libcapstone_x86_printer_access.a")
        interpose = ["-Wl,--wrap=X86_getInstructionAfterExtensions"]
        interpose += ["-Wl,--wrap=X86_get_insn_id"]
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
            if tag == 'entry':
                assert elf.get_section_by_name(".symtab").get_symbol_by_name("__wrap_X86_getInstructionAfterExtensions")
                assert elf.get_section_by_name(".symtab").get_symbol_by_name("decodeScanResultFallback")
            wanted = {"X86_disasmIterText16", "X86_disasmIterIntel16", "X86_disasmIterATT16", "legacy16Memory", "printOperand", "X86_register_map", "X86_Intel_printInst",
                      "X86_Intel_printInstructionPrechecked", "X86_reg_access", "tryOutput64",
                      "X86_disasmIter32", "X86_disasmIterText", "X86_writeGatherOutput64",
                      "cs_disasm_iter", "__wrap_cs_disasm_iter", "X86_readAMD64RepeatScanRecord", "X86_decodeGenericScanWithPE32", "readFirst64", "X86_scanBatch", "scanBatch32", "scanBatch64", "readModRM",
                      "X86_decodeOutputMiss64", "ARM_getInstruction", "AArch64_getInstruction",
                      "PPC_getInstruction", "Mips_getInstruction", "RISCV_getInstruction", "writePackedMemory"}
            functions = {}
            for s in elf.get_section_by_name(".symtab").iter_symbols():
                if s.name in wanted and s["st_size"]:
                    functions.setdefault(s.name, []).append([s["st_value"], s["st_size"]])
            images[tag] = dict(sections=sections, functions=functions)
        locations[tag]={}
        for dial in dialects:
            with (w/(dial+'-'+tag)).open('rb') as f:
                elf = ELFFile(f)
                loc=locations[tag][dial]={}
                for sym in elf.get_section_by_name(".symtab").iter_symbols():
                    if sym.name not in ('X86_selectLegacy16', 'X86_disasmIterPacked16', 'X86_disasmIterExtended16', 'x86Legacy16Scan', 'x86Legacy16Groups', 'x86Legacy16ModRM', 'legacy16_plans', 'legacy16_rows', 'legacy16Unsigned', 'legacy16Hex', 'legacy16Number', 'legacy16Far') or not sym['st_size']:continue
                    sect=elf.get_section(sym['st_shndx'])
                    at=sym['st_value']-sect['sh_addr']
                    sz=sym['st_size']
                    chunk=sect.data()[at:at+sz]
                    assert len(chunk)==sz and sym.name not in loc
                    loc[sym.name]=[sym['st_value'],sz,sha256(chunk).hexdigest(),sect.name]
                assert set(('X86_selectLegacy16', 'X86_disasmIterPacked16', 'X86_disasmIterExtended16', 'x86Legacy16Scan', 'x86Legacy16Groups', 'x86Legacy16ModRM', 'legacy16_plans', 'legacy16_rows')).issubset(loc),list(loc)
    save('locations',locations)
    save("images", images)
    for stage in source:
        for route in dialects:
            binary = w / (route + "-" + stage)
            copy = binary.with_name(binary.name + "-copy")
            shutil.copy2(binary, copy)
            assert sha256(binary.read_bytes()).digest() == sha256(copy.read_bytes()).digest()

    from collections import Counter
    code=(base/'arch/X86/X86Legacy16Output.h').read_text()
    (w/'legacy16-read.h').write_text('#define X86_LEGACY16_SCAN\n#include "X86GenBatchPrimary.inc"\n'+code[:code.index('/* The projection already carries')])
    run('clang','-std=gnu11','-O2','-DNDEBUG','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-DCAPSTONE_X86_COMPACT_SCALAR_ROWS','-I',base,'-I',base/'arch/X86','-I',base/'include','-I',w,r/'coverage.c',lib,*flags,helper,*wrappers,*interpose,'-o',w/'coverage')
    census={}
    for name,(buf,index,_) in selected.items():
        rows=get(w/'coverage',buf,index).splitlines()
        missed=[x.split(' ',1)[1] for x in rows if x.startswith("0 ")]
        census[name]=dict(count=len(rows),missed=len(missed),by_name=Counter(m.split()[0] for m in missed).most_common(),forms=Counter(m.split()[1][:8] for m in missed).most_common(100))
    save('coverage',census)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    times = {}
    executing = w / 'active-benchmark'
    for name, (buf, index, bits) in selected.items():
        for route in dialects:
            for mode in ((0, 1, 2) if route == "intel" else (1, 2)):
                key = f"{name}/{route}/{mode}"
                order = []
                order.append("iced")
                order.extend("public-"+t for t in source)
                order.extend("public-"+t+"-copy" for t in source)

                def play(tag, n):
                    if tag == "iced":
                        exe, engine = w / "gas", ("fast" if route == "intel" else "gas")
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
                assert len({tuple(v[2:]) for k,v in runs.items() if k.startswith("public-")}) <= 1, key
                assert all(z[2:5] == runs["public-base"][2:5] for z in runs.values()), key
                reps = max(1, math.ceil(40e6 / min(v[0] for v in runs.values())))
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
    assert len(times) == 20
    save("complete", dict(complete=True, source=source))
