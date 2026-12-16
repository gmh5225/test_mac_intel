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
    assert tuple(source) == ("base","entry")
    save("cpu", json.loads(get("lscpu", "--json")))
    blas, blas_meta = openblas(w, read(r / "openblas.json"))
    vlc, vlc_meta = vlc_cases(w, read(r / "vlc.json"))
    selected = {k: cases[k + "/0"][1:] for k in ("putty-32-0.85", "jpeg-avx2-i386", "libmvec-amd64", "putty-complete")}
    selected.update({k: (blas | vlc)[k] for k in ("openblas-i386-nehalem", "openblas-i386-core2", "vlc-avcodec-avx2", "vlc-x264-sse2", "vlc-avcodec-sse2")})
    save("inputs", dict(openblas=blas_meta, vlc=vlc_meta))
    wrappers = ["-Wl,--wrap=" + n for n in ("X86_get_op_access", "X86_option", "X86_postprinter",
                "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss", "cs_option")]
    wrappers.append("-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld"))
    dialects = ("intel","att")
    drivers = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    for route in dialects:
        run(*drivers, "-DBOUNDED_TEXT_SIZE", "-c", r / (route + "-driver.cpp"), "-o", w / (route + ".o"))
    run(*drivers, r / "gas.cpp", ice, *flags, "-o", w / "gas")
    run(*drivers, "-DBOUNDED_TEXT_SIZE", "-c", r/"census.cpp", "-o", w/"census.o")
    images = {}
    counts = {};links={};orig={}
    for key,(buf,idx,bits) in selected.items():
        orig[key]=[sha256(buf.read_bytes()).hexdigest(),sha256(idx.read_bytes()).hexdigest(),int(bits)]
    save('origins',orig)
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
        run("clang++",w/"census.o",lib,*flags,helper,*wrappers,*interpose,
            "-Wl,--wrap=X86_writeLegacyVectorOutput32","-Wl,--wrap=X86_decodeOutputMiss32","-o",w/("census-"+tag))
        if tag=="entry":
            test=w/"verify-clear"
            # The product writer is local. Expose just that symbol in a disposable
            # copy for the dirty-record test, never in either timed executable.
            tmp=w/"guard-test.a"
            run("objcopy","--globalize-symbol=clearScalarDetail",lib,tmp)
            run("ranlib",tmp)
            run("clang", "-std=c11","-O2","-I",base/"include",r/"verify-clear.c",tmp,*flags,helper,*wrappers,*interpose,"-o",test)
            result=list(map(int,get(test).split()))
            tmp.unlink()
            unit=w/"origin.o"
            units=[n for n in get("ar","t",lib).splitlines()if n.endswith("X86Sse64Output.c.o")]
            assert len(units)==1
            unit.write_bytes(sp.check_output(["ar","p",lib,units[0]]))
            payload={}
            for key,path in [("unit",unit),("test",test),("timed",w/"intel-entry")]:
                with path.open("rb") as fp:
                    ef=ELFFile(fp)
                    f,=ef.get_section_by_name(".symtab").get_symbol_by_name("clearDetailAVX2")
                    sc=ef.get_section(f["st_shndx"])
                    start=f["st_value"]-sc["sh_addr"]
                    payload[key]=sha256(sc.data()[start:start+f["st_size"]]).hexdigest()
            assert len(set(payload.values()))==1
            save("payload",payload)
            assert len(result)==5 and result[0]==(8192-result[2])//result[3]+1 and result[1]==624
            body=get("objdump","-d","--disassemble=clearDetailAVX2",w/"intel-entry")
            assert "memset" not in body and body.count("vmov")>=19 and "vzeroupper" in body
            cp=get("objdump","-d","--disassemble=selectScalarClear",w/"intel-entry")
            assert cp.count("cpuid")==3 and cp.count("xgetbv")==1
            save("clear",dict(result=result,code=body,selector=cp))
        counts[tag]={}; links[tag]={}
        for name,(buf,index,bits) in selected.items():
            if int(bits)!=32:continue
            for m in (1,2):
                def once(exe):
                    return list(map(int,get("setarch","x86_64","-R",exe,"capstone",str(m),"1",buf,index,bits).split()))
                fields=once(w/("census-"+tag))
                assert len(fields)==12 and fields[8:]==once(w/("intel-"+tag))[2:]
                counts[tag][name+"/"+str(m)]=dict(miss=fields[:3],vector=fields[3:6],values=fields[8:])
        save("counters",counts)
        for route in dialects:
            binary=w/(route+"-"+tag)
            with binary.open('rb') as stream:
                image=ELFFile(stream);symtab=image.get_section_by_name('.symtab')
                allocated={z.name:[z["sh_addr"],z["sh_size"],sha256(z.data()).hexdigest()]for z in image.iter_sections()if z["sh_flags"]&2}
                wanted={"X86_writeLegacyVectorOutput32","X86_disasmIterPrepared32","tryOutput32","writeIntel32Vector","X86_writeVectorOutput","X86_decodeOutputMiss32","__wrap_X86_decodeRegisterFallback32","x86_i386_modrm_plans"}
                symbols={}
                wanted.update(("X86_clearScalarDetail","clearDetailAVX2","X86_writeSimpleDetail","X86_writeMemoryOutput","tryScalarOutput64","writePackedMemory","PPC_getInstruction","AArch64_getInstruction"))
                if tag=="entry":
                    assert not symtab.get_symbol_by_name("__cpu_indicator_init")
                    assert not symtab.get_symbol_by_name("__cpu_model")
                    wanted.update(("selectScalarClear","clearScalarDetail","writeScalarDetail64"))
                for name in wanted:
                    matches=symtab.get_symbol_by_name(name) or []
                    for item in matches:
                        if not item["st_size"] or not isinstance(item['st_shndx'],int):continue
                        z=image.get_section(item['st_shndx'])
                        start=item["st_value"]-z["sh_addr"]
                        payload=z.data()[start:start+item["st_size"]]
                        symbols.setdefault(name,[]).append([item['st_value'],len(payload),sha256(payload).hexdigest()])
                        if name=="x86_i386_modrm_plans":
                            assert len(payload)==1024
                            data=[int.from_bytes(payload[i:i+2],"little") for i in range(0,1024,2)]
                            assert [j for j,x in enumerate(data[256:]) if x==2047]==sorted([31]+([16, 17, 20, 21, 40, 41, 84, 85, 86, 87, 88, 89, 92, 93, 94, 95, 198]))
                assert {"X86_writeLegacyVectorOutput32","tryOutput32","writeIntel32Vector","x86_i386_modrm_plans"}<=symbols.keys()
                links[tag][route]=dict(sha=sha256(binary.read_bytes()).hexdigest(),sections=allocated,symbols=symbols)
        save('linked-routes',links)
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
            wanted = {"printOperand", "X86_register_map", "X86_Intel_printInst",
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
    save("images", images)
    assert counts['base']==counts['entry']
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
            for mode in ((0, 1, 2) if route == "intel" else (1, 2)):
                key = f"{name}/{route}/{mode}"
                order = list(source) + [t+"-copy" for t in source]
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
                assert len({tuple(runs[t][2:]) for t in source}) == 1, key
                assert all(z[2:5] == runs["base"][2:5] for z in runs.values()), key
                reps = max(1, math.ceil(24e6 / min(v[0] for v in runs.values())))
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
                times[key] = dict(reps=reps, one={k:z[2:] for k,z in runs.items()}, records=records, blocks=blocks)
    save("timings", times)
    assert len(times) == 45
    save("complete", dict(complete=True, source=source))
