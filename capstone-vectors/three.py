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
    selected.update({k: (blas | vlc)[k] for k in ("openblas-i386-nehalem", "openblas-i386-core2", "vlc-avcodec-avx2", "vlc-x264-sse2")})
    save("inputs", dict(openblas=blas_meta, vlc=vlc_meta))
    wrappers = ["-Wl,--wrap=" + n for n in ("X86_get_op_access", "X86_option", "X86_postprinter",
                "X86_scanNativeBatch", "X86_decodeRegisterFallback32", "X86_decodeATT32VectorMiss", "cs_option")]
    wrappers.append("-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld"))
    dialects = ("intel","att")
    drivers = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-I", base, "-I", base / "include"]
    for route in dialects:
        run(*drivers, "-DBOUNDED_TEXT_SIZE", "-c", r / (route + "-driver.cpp"), "-o", w / (route + ".o"))
    run(*drivers, r / "gas.cpp", ice, *flags, "-o", w / "gas")
    images = {}
    for tag, node in source.items():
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
    for stage in source:
        for route in dialects:
            binary = w / (route + "-" + stage)
            copy = binary.with_name(binary.name + "-copy")
            shutil.copy2(binary, copy)
            assert sha256(binary.read_bytes()).digest() == sha256(copy.read_bytes()).digest()

    # The tested driver and its code stay unchanged across fixed/native and both cores.
    import itertools
    assert len(os.sched_getaffinity(0))==1
    first=min(os.sched_getaffinity(0))
    available=sorted(map(int,os.environ["TEST_CPUS"].split(",")))
    cores=list(dict.fromkeys([first,available[-1]]))
    save("cores",dict(first=first,available=available,used=cores))
    cases_to_check = [('putty-complete','att',2),('putty-complete','att',1),('vlc-x264-sse2','intel',1)]
    times = {}
    executing = w / 'active-benchmark'
    checks={}
    for route in ('intel','att'):
        positions={}
        byseg={}
        for stage in ('base','entry'):
            with (w / (route+"-" + stage)).open("rb") as f:
                elf=ELFFile(f)
                positions[stage]=dict(filesha=sha256((w/(route+'-'+stage)).read_bytes()).hexdigest(),functions={})
                for sym in elf.get_section_by_name(".symtab").iter_symbols():
                    if sym['st_info']['type']!='STT_FUNC' or not sym['st_size']:continue
                    section=elf.get_section(sym['st_shndx'])
                    offset=sym['st_value']-section['sh_addr']
                    idx=stage,sym['st_shndx']
                    if idx not in byseg:byseg[idx]=section.data()
                    data=byseg[idx][offset:offset+sym['st_size']]
                    positions[stage]['functions'].setdefault(sym.name,[]).append([sym['st_value'],sym['st_size'],sha256(data).hexdigest()])
        a,b=[v['functions'] for v in positions.values()]
        checks[route]=dict(delta={k:[a[k],b.get(k)] for k in a if a[k]!=b.get(k)},extra=sorted(set(b)-set(a)),count=len(a),hashes=[v['filesha'] for v in positions.values()])
    save("address-check",checks)
    assert {k:v['hashes']for k,v in checks.items()}=={'intel': ['278918d61cfcb66d888dbc4729ff90b885eea6fbbb381e0f81b9507531e59a15', '924572353e973c62d06fb0cc91db8a55321f1dfe46dfd9c1b482609c48b35680'], 'att': ['679e688e1d5822293fdc7d909591fcd100808c78c3bc104d082bc83935a748bf', '30ceb5504805b0131a521a8266384b4082e7422c075b7ff07065bad59ab3acc8']}
    # Reuse each slot for every revision and both copies. We re-read and
    # hash after each install; no writes while a sample is running.
    slots=[w/('slot-'+str(i)) for i in range(4)]
    for slot in slots:
        shutil.copy2(w/'att-base',slot)
    inodes=[s.stat().st_ino for s in slots]
    assert len(set(inodes))==4
    def install(order):
        executing.unlink(missing_ok=True)
        for i,tag in enumerate(order):
            slot=slots[i]
            blob=payload[tag.split('-')[0]]
            with slot.open('r+b') as fp:
                fp.write(blob)
                fp.truncate()
            assert slot.stat().st_ino==inodes[i]
            assert sha256(slot.read_bytes()).hexdigest()==checks[route]['hashes'][int(tag.startswith('entry'))]
        return dict(zip(order,slots))
    def play(tag, n):
        exe=assigned[tag]
        executing.unlink(missing_ok=True)
        os.link(exe,executing)
        row = list(map(int, get("setarch","x86_64",*(["-R"]if fixed else []),executing,"capstone",
                               str(mode),str(n),buf,index,bits).split()))
        assert len(row)==6 and min(row[:2])>0
        return row
    tags=['base','entry','base-copy','entry-copy']
    for name,route,mode in cases_to_check:
        buf,index,bits=selected[name]
        payload={k:(w/(route+'-'+k)).read_bytes()for k in source}
        for core,fixed in itertools.product(cores,(True,False)):
            os.sched_setaffinity(0,{core})
            assert os.sched_getaffinity(0)=={core}
            key=f"{name}/{route}/{mode}/cpu{core}/"+("fixed" if fixed else "native")
            assigned=install(tags)
            one=[play(t,1)for t in tags]
            assert all(z[2:]==one[0][2:] for z in one)
            reps=max(1,math.ceil(65e6/min(z[0]for z in one)))
            truth=play('base',reps)[2:]
            rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
            blocks=[];history=[]
            for blockno in range(32):
                if blockno%16==0:
                    order=tags[:]
                    rng.shuffle(order)
                    shifts=list(range(4))
                    rng.shuffle(shifts)
                if blockno%4==0:
                    i=shifts.pop()
                    layout=order[i:]+order[:i]
                    assigned=install(layout)
                    history.append(layout)
                rng.shuffle(tags);block={}
                for tag in tags+tags[::-1]:
                    row=play(tag,reps)
                    assert row[2:]==truth
                    v=block.setdefault(tag,[0,0]);v[0]+=row[0];v[1]+=row[1]
                blocks.append(block)
            times[key]=dict(one=one[0][2:],expected=truth,reps=reps,blocks=blocks,slots=history,inodes=inodes)
            save("public-timings",times)
    assert len(times)==6*len(cores)
    save("complete",dict(complete=True,source=source))
