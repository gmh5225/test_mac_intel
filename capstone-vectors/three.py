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
    cases_to_check = [('putty-complete', 'intel', 0), ('libmvec-amd64', 'intel', 0), ('jpeg-avx2-i386', 'intel', 0), ('vlc-avcodec-avx2', 'intel', 0), ('openblas-i386-core2', 'intel', 0), ('jpeg-avx2-i386', 'att', 2), ('libmvec-amd64', 'intel', 1), ('vlc-x264-sse2', 'intel', 2)]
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
    ref={'base': {'.text': [4203264, 2012228, '27a371169cd069d84d7eb097c435aadd567a2b731e475daab48a361fe6a3b25b'], '.cs_x86_i386_text': [6216160, 10546, 'd43b715d169c00016187df4844d8b7c6b693655133c2a353329301147f7c8ce8'], '.cs_x86_intel32_vector': [17537392, 26926, 'adb0c36bf324e7bea74d6d62b1d0fb04a6fcfced46e630ad457bfe5ff89d6de1'], '.cs_x86_public_iter_text': [17834432, 6115, '989fd35987f091778934f11b22b6463f523f8f73facaeea0adca018d60912838'], '.cs_x86_legacy16_text': [17878560, 22896, '99a3415a3a5d573346ca9f29048830d60b44077ea0ff9632a40c0374133a0ed6']}, 'entry': {'.text': [4203264, 2012228, '27a371169cd069d84d7eb097c435aadd567a2b731e475daab48a361fe6a3b25b'], '.cs_x86_i386_text': [6216160, 10546, '10ed7f10a6141bcab8d2c1449f989b616c680d6781814e4baa7de4fc534a21dc'], '.cs_x86_intel32_vector': [17537392, 26926, 'dab8bd19e154c418110c748fbea91a96755da4aec241f2a366fe081ccc07966d'], '.cs_x86_public_iter_text': [17834432, 6115, '989fd35987f091778934f11b22b6463f523f8f73facaeea0adca018d60912838'], '.cs_x86_legacy16_text': [17878560, 22896, '99a3415a3a5d573346ca9f29048830d60b44077ea0ff9632a40c0374133a0ed6']}}
    assert all(images[stage]['sections'][name]==row for stage,secs in ref.items() for name,row in secs.items())
    assert images['base']['functions']==images['entry']['functions']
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
            reps=max(1,math.ceil(42e6/min(z[0]for z in one)))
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
    assert len(cores)==2 and len(times)==16*len(cores)
    save("complete",dict(complete=True,source=source))
