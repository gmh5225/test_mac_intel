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
    selected.update({k:v for k,v in blas.items() if k.startswith('openblas-amd64-')})
    selected["openssl-expanded"]=cases["openssl-expanded/0"][1:]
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
    run(*drivers,"-DBOUNDED_TEXT_SIZE","-c",r/"att-count.cpp","-o",w/"att-count.o")
    access = {}
    src = (r/"census.cpp").read_text()
    src = src.replace("int main(int argc,char **argv) {",'struct cs_struct;\nstatic unsigned long long accesses, missing;\nextern "C" const uint8_t *cs_counted_access(cs_struct *, unsigned, uint64_t *);\nextern "C" const uint8_t *__wrap_X86_get_op_access(cs_struct *h, unsigned id, uint64_t *flags) {\n    ++accesses;\n    const auto *entry = cs_counted_access(h, id, flags);\n    missing += entry == nullptr;\n    return entry;\n}\n'+ "int main(int argc,char **argv) {")
    src = src.replace("miss={}; vector32={};", "miss={}; vector32={}; accesses=missing=0;")
    src = src.replace("    for(const auto &c:{miss,vector32})", '    std::printf("%llu %llu ",accesses,missing); for(const auto &c:{miss,vector32})')
    (w/"access.cpp").write_text(src)
    run(*drivers,"-I",r,"-DBOUNDED_TEXT_SIZE","-c",w/"access.cpp","-o",w/"access.o")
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
        # Never instrument either timed program. Alias just one symbol in
        # a private archive to let the census forward to the original code.
        copied = w/("probe-"+tag+".a")
        run("objcopy","--redefine-sym","__wrap_X86_get_op_access=cs_counted_access",helper,copied)
        run("clang++", w/"access.o",lib,*flags,copied,*wrappers,*interpose,
            "-Wl,--wrap=X86_writeLegacyVectorOutput32","-Wl,--wrap=X86_decodeOutputMiss32",
            "-o",w/("access-"+tag))
        access[tag] = {}
        for name,(buf,index,bits) in selected.items():
            if int(bits)!=32:continue
            for m in (1,2):
                k=name+"/"+str(m)
                control=counts[tag][k]
                for engine in ("capstone","private"):
                    row = list(map(int,get("setarch","x86_64","-R",w/("access-"+tag),
                                           engine,str(m),"1",buf,index,bits).split()))
                    assert len(row)==14 and row[10:]==control["values"],(k,row)
                    assert row[0]>=row[1]>=0
                    if engine=="capstone":
                        assert row[2:8]==control["miss"]+control["vector"]
                    access[tag][k+"/"+engine]=dict(calls=row[0],null=row[1],
                                                  miss=row[2:5],vector=row[5:8],values=row[10:])
        save('access',access)

        for route in dialects:
            binary=w/(route+"-"+tag)
            with binary.open('rb') as stream:
                image=ELFFile(stream);symtab=image.get_section_by_name('.symtab')
                allocated={z.name:[z["sh_addr"],z["sh_size"],sha256(z.data()).hexdigest()]for z in image.iter_sections()if z["sh_flags"]&2}
                wanted={"X86_writeLegacyVectorOutput32","X86_disasmIterPrepared32","tryOutput32","writeIntel32Vector","X86_writeVectorOutput","X86_decodeOutputMiss32","__wrap_X86_decodeRegisterFallback32","x86_i386_modrm_plans"}
                symbols={}
                wanted.update(("X86_writeAdmittedVector64","X86_writeAdmittedMemory64","X86_decodeIntel64ScalarMiss","X86_decodeOutputMiss64","X86_writeVexOutputMiss","X86_writeMemoryOutput","tryOutput64","tryScalarOutput64","writePackedMemory","X86_disasmIterIntelPrepared64","PPC_getInstruction","AArch64_getInstruction","X86_writeVectorOutput","writeVex2Output64","X86_writeSimpleDetail"))
                wanted.update(("X86_disasmIterPacked64","X86_disasmIterPacked32","X86_readEvexScanPlan","X86_readEvexScanPlanPacked","X86_decodeEarlyEVEXScan","readEvexFmaRecord64","cs_disasm_iter_default","readPrimary","readVex2Plan","X86_decodeIntel64SseMiss","X86_selectLegacy16","writeScalarRegisters64"))
                wanted.update(('plain_evex_rows','plain_evex_opcodes','plain_evex_prefixes','tryATTEvexRegister','X86_writePlainEvexRegisters','writeATTVexOutput','writeATTRoundedRegisters','att_vex_transfer_rows','att_vex_transfer_plans','att_vex_broadcast_memory','x86_simple_registers','writeATTEvexMemory','vex_register_widths','vex_register_rows','att64_plans','writeATT64OutputMiss','X86_disasmIterATT64','X86_decodeATT64ScalarMiss','tryATT64Output','writeATTVexMemory','writeATTEvexBroadcastMemory'))
                wanted.update(('writeATT64RexStack','writeATT64Shift','writeATT64VexPermute','writeATT64OutputMiss','writeATTVexOutput','writeATTRoundedRegisters','tryATTEvexRegister','X86_disasmIterATT64','X86_decodeATT64ScalarMiss'))
                wanted.update(('X86_vex_shift_plans','X86_evex_shift_plans','X86_vex_shift_rows','X86_evex_shift_rows'))
                wanted.update(('X86_writeVSIBOutput64','X86_writeGatherOutput64','decodeIntel64RegisterMiss','X86_disasmIterPrepared32','X86_disasmIterPacked32','cs_disasm_iter_default'))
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
                assert 'X86_writeGatherOutput64' in symbols
                assert ('X86_writeVSIBOutput64' in symbols)==(tag=='entry')
                assert ('.cs_x86_amd64_scatter' in allocated)==(tag=='entry')
                links[tag][route]=dict(sha=sha256(binary.read_bytes()).hexdigest(),sections=allocated,symbols=symbols)
        save('linked-routes',links)
        if tag=="entry":
            for route in dialects:
                a=links['base'][route]['sections'];b=links['entry'][route]['sections']
                save("shift-layout-"+route,dict(new=sorted(set(b)-set(a)),lost=sorted(set(a)-set(b)),
                    changed={k:[a[k][:2],b[k][:2]]for k in a.keys()&b.keys()if a[k][:2]!=b[k][:2]},
                    common_code=[k for k in ("AArch64_getInstruction","PPC_getInstruction","Mips_getInstruction","RISCV_getInstruction","X86_disasmIterPrepared32","X86_disasmIterPacked32")if links['base'][route]['symbols'].get(k) and links['base'][route]['symbols'].get(k)==links['entry'][route]['symbols'].get(k)]))

        probes=["-Wl,--wrap=cs_decode_full_insn","-Wl,--wrap=X86_decodeATT64ScalarMiss"]
        probe=w/("att-count-"+tag)
        run("clang++",w/"att-count.o",lib,*flags,helper,*wrappers,*interpose,*probes,"-o",probe)
        stats={}
        for name,(buf,index,bits)in selected.items():
            if int(bits)!=64:continue
            for m in (1,2):
                key=name+"/"+str(m)
                for engine in ("capstone","private"):
                    args=[engine,str(m),'1',buf,index,bits]
                    expected=list(map(int,get(w/('att-'+tag),*args).split()[2:]))
                    rows=get(probe,*args).splitlines()
                    assert list(map(int,rows[0].split()[2:]))==expected
                    groups=[]
                    for row in rows[1:]:
                        path,lead,op,mem,count=row.split('\t')
                        groups.append([int(path),lead,op,int(mem),int(count)])
                    obs=dict(fields=expected,groups=groups)
                    if engine=='capstone':stats[key]=obs
                    else:assert obs==stats[key]
        save("att-"+tag,stats)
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

    assert access['base'] == access['entry']
    assert len(access['entry']) == 28
    targets = sorted(k+'/intel/2' for k,v in selected.items() if int(v[2])==32)
    assert len(targets)==7
    if '9V45' in get("lscpu"):
        crossover(w, selected, source, links, get, save, targets)
    else:
        assert '8573C' in get("lscpu")
    if "8573C" not in get("lscpu"):
        save("complete", dict(complete=True, source=source))
        return
    selected={k:v for k,v in selected.items()if int(v[2])==64}
    assert len(selected)==6
    times = {}
    checks={}
    def eligible(buf,index,bits):
        records=[]
        for binary,engine in [(w/'intel-base','capstone'),(w/'intel-entry','capstone'),(w/'gas','fast')]:
            records.append(list(map(int,get(binary,engine,'0','1',buf,index,bits).split()[2:])))
        assert records[0]==records[1]
        return records
    for name,args in selected.items():
        checks[name]=eligible(*args)
    save('boundaries',checks)
    assert all(len({tuple(v[:3])for v in z})==1 for z in checks.values())

    executing = w / 'active-benchmark'
    for name, (buf, index, bits) in selected.items():
        for route in dialects:
            for mode in ((0, 1, 2) if route == "intel" else (1, 2)):
                key = f"{name}/{route}/{mode}"
                if key not in ('openblas-amd64-core2/intel/1', 'openblas-amd64-skylakex/intel/1'):
                    continue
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
                accounted = {'openblas-amd64-skylakex/intel/2': 117275, 'openblas-amd64-skylakex/att/2': 78939}.get(key, 0)
                def check(result, count):
                    assert len(result)==9
                    assert all(row[:3]==result["base"][:3]for row in result.values())
                    for variant,row in result.items():
                        if variant=="iced":continue
                        delta=count*accounted if "entry" in variant else 0
                        assert row[3]==(result["base"][3]+delta)%(1<<64), (key,variant,row)
                check({k:z[2:] for k,z in runs.items()},1)
                reps = max(1, math.ceil(90e6 / min(v[0] for v in runs.values())))
                records = {k: play(k, reps)[2:] for k in order}
                check(records,reps)
                rng = random.Random(key + os.environ["GITHUB_RUN_ID"] + os.environ["RUNNER_NAME"])
                blocks = []
                for _ in range(41):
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
    assert len(times) == 2
    save("complete", dict(complete=True, source=source))

"""Use four permanent files with source assignment reversed within every block."""
def crossover(w, selected, source, links, get, save, keys):
    from hashlib import sha256
    from statistics import median
    import random, math, os, json

    assert len(os.sched_getaffinity(0)) == 1
    assert tuple(source) == ("base", "entry")
    binaries = [(w / ("intel-" + tag)).read_bytes() for tag in source]
    digests = [sha256(x).hexdigest() for x in binaries]
    assert digests == [v['intel']['sha'] for v in links.values()]
    assert len(set(digests)) == 2
    slots = [w / ("cross-" + str(i)) for i in range(4)]
    for path in slots:
        path.write_bytes(binaries[0])
        path.chmod(0o755)
    inode = [p.stat().st_ino for p in slots]
    assert len(set(inode)) == len(slots)
    # No name or inode rotation. Only write chunks whose contents differ.
    common = min(map(len,binaries))
    diffs = [i for i in range(0,common,4096)
             if binaries[0][i:i+4096] != binaries[1][i:i+4096]]
    diffs += list(range(((common+4095)//4096)*4096,max(map(len,binaries)),4096))
    active = [0]*4
    def assign(order):
        seen = []
        for i, ver in enumerate(order):
            p = slots[i]
            if active[i] != ver:
                data = binaries[ver]
                with p.open("r+b") as output:
                    for pos in diffs:
                        if pos >= len(data):
                            continue
                        output.seek(pos)
                        output.write(data[pos:pos+4096])
                    output.truncate(len(data))
                active[i] = ver
            assert p.stat().st_ino == inode[i]
            h = sha256(p.read_bytes()).hexdigest()
            assert h == digests[ver]
            seen.append(h)
        return seen

    out = dict(inodes=inode, digests=digests, chunks=len(diffs),
               affinity=sorted(os.sched_getaffinity(0)), cases={})
    running = w / "active-benchmark"
    for key in keys:
        name, route, mode = key.split('/')
        buf, idx, bits = selected[name]
        assert route == 'intel' and int(bits)==32 and mode=='2'
        def play(slot,n):
            exe = slots[slot] if slot < 4 else w / "gas"
            running.unlink(missing_ok=True)
            os.link(exe, running)
            assert os.path.samefile(running, exe)
            row = list(map(int,get('setarch','x86_64','-R', running,
                'capstone' if slot<4 else 'fast', mode,str(n),buf,idx,bits).split()))
            assert len(row)==6 and min(row[:2])>0
            return row
        assign([0,1,0,1])
        warm = [play(slot,1) for slot in range(5)]
        assert len({tuple(z[2:5]) for z in warm}) == 1
        assert len({tuple(z[2:]) for z in warm[:4]}) == 1
        reps = max(1, math.ceil(45e6/min(z[0] for z in warm)))
        records = [play(slot,reps)[2:] for slot in range(5)]
        assert all(v==records[0]for v in records[:4]) and records[0][:3]==records[4][:3]
        rng = random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
        blocks=[]
        patterns=[[0,0,1,1],[0,1,0,1],[0,1,1,0]]
        for block in range(41):
            if block%3==0:
                rng.shuffle(patterns)
            initial = patterns[block%3][:]
            if rng.randrange(2): initial = [1-i for i in initial]
            mirror = [1-i for i in initial]
            order = list(range(5))
            rng.shuffle(order)
            rounds = []
            # Symmetric time and execution order for each slot, independent
            # of which of the two builds it contains at the start.
            for versions, sequence in ((initial, order), (mirror, order),
                                        (mirror, order[::-1]), (initial, order[::-1])):
                hashes = assign(versions)
                t = [None]*5
                for i in sequence:
                    row=play(i,reps)
                    assert row[2:]==records[i]
                    t[i]=row[:2]
                rounds.append(dict(hashes=hashes,sequence=sequence,t=t))
            blocks.append(rounds)
        out['cases'][key] = dict(reps=reps,records=records,one=[z[2:]for z in warm],blocks=blocks)
    save('cross',out)
