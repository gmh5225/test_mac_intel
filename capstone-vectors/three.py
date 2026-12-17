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
    # Separate untimed instrumented executable, shared headers and library.
    drive=(r/'intel-driver.cpp').read_text()
    marker="    Result timed=run(reps);"
    assert drive.count(marker)==1
    (w/'counted.cpp').write_text('#include <valgrind/callgrind.h>\n'+
        drive.replace(marker,'    CALLGRIND_START_INSTRUMENTATION; CALLGRIND_ZERO_STATS; Result timed=run(reps); CALLGRIND_DUMP_STATS_AT("measure"); CALLGRIND_STOP_INSTRUMENTATION;'))
    run(*drivers,'-I',r,'-DBOUNDED_TEXT_SIZE','-c',w/'counted.cpp','-o',w/'counted.o')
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
        run("clang++",w/"counted.o",lib,*flags,helper,*wrappers,*interpose,"-o",w/("counts-"+tag))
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
    targets = sorted(k+'/intel/'+str(m) for k,v in selected.items() if int(v[2])==32 for m in (1,2))
    assert len(targets)==14
    work=measure_detail_work(r,w,targets,selected,source,links,counts,save,get)
    save('simulator',dict(version=get('valgrind','--version'),cases=targets))
    (w/'profile-ip.c').write_text('#define _GNU_SOURCE\n#include <dlfcn.h>\n#include <link.h>\n#include <signal.h>\n#include <stdatomic.h>\n#include <stdint.h>\n#include <stdio.h>\n#include <stdlib.h>\n#include <sys/time.h>\n#include <ucontext.h>\n#include <unistd.h>\n\nstatic const char *output_path;\nstatic volatile sig_atomic_t count;\nstatic _Atomic uintptr_t program_counters[32768];\nstatic void record_pc(int signal_number, siginfo_t *info, void *context)\n{\n    ucontext_t *interrupted = context;\n    (void)signal_number;\n    (void)info;\n    sig_atomic_t i = count;\n    if (i < (sig_atomic_t)(sizeof(program_counters) / sizeof(program_counters[0]))) {\n        uintptr_t pc = (uintptr_t)interrupted->uc_mcontext.gregs[REG_RIP];\n        atomic_store_explicit(&program_counters[i], pc, memory_order_relaxed);\n        count = i + 1;\n    }\n}\n\n__attribute__((constructor))\nstatic void start_profiler(void)\n{\n    output_path = getenv("CS_PROFILE_OUT");\n    if (!output_path)\n        return;\n    struct sigaction action = {.sa_sigaction = record_pc, .sa_flags = SA_RESTART | SA_SIGINFO};\n    sigemptyset(&action.sa_mask);\n    const struct itimerval every_millisecond = {{0, 500}, {0, 500}};\n    if (sigaction(SIGPROF, &action, NULL) || setitimer(ITIMER_PROF, &every_millisecond, NULL))\n        _exit(10);\n}\n\n__attribute__((destructor))\nstatic void save_profiler(void)\n{\n    if (!output_path)\n        return;\n    const struct itimerval stop = {{0, 0}, {0, 0}};\n    if (setitimer(ITIMER_PROF, &stop, NULL))\n        _exit(11);\n    sigset_t pending;\n    sigemptyset(&pending);\n    sigaddset(&pending, SIGPROF);\n    if (sigprocmask(SIG_BLOCK, &pending, NULL))\n        _exit(12);\n    FILE *out = fopen(output_path, "w");\n    if (!out)\n        _exit(13);\n    for (sig_atomic_t i = 0; i < count; i++) {\n        uintptr_t pc = atomic_load_explicit(&program_counters[i], memory_order_relaxed);\n        fprintf(out, "P\\t%lx\\n", (unsigned long)pc);\n    }\n    fclose(out);\n}\n')
    run('clang','-std=c11','-shared','-Wall','-Wextra','-Werror','-O2','-fPIC',w/'profile-ip.c','-o',w/'sample-ip.so','-ldl')
    samples={}
    active=w/'active-benchmark'
    for key in targets:
        args=selected[key.split('/')[0]]
        samples[key]={}
        for tag in source:
            exe=w/('intel-'+tag)
            active.unlink(missing_ok=True)
            os.link(exe,active)
            def cmd(n):return ['setarch','x86_64','-R',active,'private',key[-1],str(n),*args]
            def play(n):return list(map(int,get(*cmd(n)).split()))
            one=play(1)
            assert one[2:]==work[key][tag+'/private']['output']
            small=max(1,math.ceil(35e6 / max(1,one[0])))
            estimate=play(small)
            reps=max(1,math.ceil(2.1e9*small/estimate[0]))
            normal=play(reps)
            item=sampled(exe,cmd,w,reps)
            assert normal[2:]==item['observed'][2:]
            item['normal']=normal
            samples[key][tag]=item
            save('samples',samples)
    save("complete",dict(complete=True,source=source))

import collections
def profile(dump):
    lines=dump.read_text(errors='replace').splitlines()
    events=next(l.split()[1:] for l in lines if l.startswith('events:'))
    positions=len(next(l.split()[1:]for l in lines if l.startswith('positions:')))
    def vec():return [0]*len(events)
    exclusive=collections.defaultdict(vec);incoming=collections.defaultdict(vec)
    calls=collections.Counter();pending=None;owner=None;callee=None
    for line in lines:
        if line.startswith('fn='):owner=line[3:]
        elif line.startswith('cfn='):callee=line[4:]
        elif line.startswith('calls='):
            assert callee is not None
            pending=callee;calls[callee]+=int(line[6:].split()[0])
        elif line.startswith(('jump=','jcnd=')):pending=False
        elif line and line[0].isdigit():
            values=list(map(int,line.split()[positions:]))
            if pending is not False and owner:
                dest=exclusive[owner] if pending is None else incoming[pending]
                for i,v in enumerate(values):dest[i]+=v
            pending=None
    totals=list(map(int,next(l[8:]for l in lines if l.startswith('summary:')).split()))
    totals += [0]*(len(events)-len(totals))
    exclusive_total=[sum(z[i]for z in exclusive.values())for i in range(len(events))]
    assert exclusive and len(totals)==len(events) and {'Ir','Dr','Dw','Bc','Bi'}<=set(events) and totals[0]>0
    # In-flight requests at the very end of an epoch can cause a short difference.
    assert abs(exclusive_total[0]-totals[0])<max(100,totals[0]/1000),(exclusive_total,totals)
    return dict(events=events,totals=totals,exclusive_totals=exclusive_total,exclusive=dict(exclusive),incoming=dict(incoming),calls=calls)

"""Attribution only. Keep public scoring binaries, text contract and controls intact."""
import math,os,random,shutil,subprocess as sp
from collections import Counter
from pathlib import Path
from bisect import bisect_right
from hashlib import sha256

def sampled(exe,cmd,w,repeat):
    rows=sp.check_output(['nm','-S','-n','--defined-only',exe],text=True).splitlines()
    fun={}
    for line in rows:
        a=line.split(maxsplit=3)
        if len(a)==4 and a[2] in 'TtWw' and int(a[1],16):
            fun.setdefault(int(a[0],16),(int(a[1],16),a[3]))
    starts=sorted(fun)
    out=w/'sampled-pc'
    # Do not arm a profiling timer in setarch: the following exec would
    # retain it while resetting the SIGPROF handler to its default.
    setup,bench=cmd(repeat)[:3],cmd(repeat)[3:]
    assert setup==['setarch','x86_64','-R']
    record=list(map(int,sp.check_output([*setup,'env','LD_PRELOAD='+str(w/'sample-ip.so'),
                      'CS_PROFILE_OUT='+str(out),*bench],text=True).split()))
    samples=Counter()
    offsets=Counter()
    for line in out.read_text().splitlines():
        if not line.startswith('P\t'):continue
        pc=int(line.split()[1],16)
        i=bisect_right(starts,pc)-1
        if i>=0 and pc<starts[i]+fun[starts[i]][0]:
            name=fun[starts[i]][1]
            offsets[name,pc-starts[i]]+=1
        else:name='outside-symbols'
        samples[name]+=1
    out.unlink()
    assert 500<=sum(samples.values())<32768
    hot={name for name,num in samples.most_common(7) if name!='outside-symbols'}
    detail={}
    disasm=sp.check_output(['objdump','-d','--no-show-raw-insn',exe],text=True)
    import re
    now=None
    for text in disasm.splitlines():
        match=re.fullmatch('([0-9a-f]+) <(.+)>:',text)
        if match:
            start=int(match[1],16)
            now=fun.get(start,(0,None))[1]
            if now in hot:detail[now]=[]
            continue
        if now not in hot:continue
        pos,_,inst=text.strip().partition(':')
        if not re.fullmatch('[0-9a-f]+',pos):continue
        delta=int(pos,16)-start
        detail[now].append((delta,offsets[now,delta],inst.strip()))
    return dict(reps=repeat,observed=record,samples=sum(samples.values()),counts=samples.most_common(),
                offsets=[(s,i,v)for (s,i),v in offsets.most_common(240)],
                code=detail)


def measure_detail_work(r,w,targets,selected,source,links,counts,save,get):
    import re
    from collections import Counter
    # Explicitly separate simulator costs from the unchanged benchmark images.
    options=['valgrind','--quiet','--tool=callgrind','--instr-atstart=no',
             '--dump-instr=no','--dump-line=yes','--compress-pos=no',
             '--compress-strings=no','--cache-sim=yes','--branch-sim=yes',
             '--callgrind-out-file='+str(w/'epoch'),'--log-file='+str(w/'vg.log')]
    result={}
    for name in targets:
        case=name.split('/')[0]
        args=selected[case]
        result[name]={}
        for tag in source:
            measured=w/('counts-'+tag)
            normal=w/('intel-'+tag)
            assert sha256(normal.read_bytes()).hexdigest()==links[tag]['intel']['sha']
            for engine in ('capstone','private'):
                a=[engine,name[-1],'1',*args]
                original=list(map(int,get(normal,*a).split()))[2:]
                assert original==counts[tag][case+'/'+name[-1]]['values']
                val=list(map(int,get(*options,measured,*a).split()))
                assert val[2:]==original
                traces=list(w.glob('epoch*'))
                f,=[p for p in traces if 'Client Request: measure' in p.read_text(errors='replace')[:4000]]
                report=profile(f)
                for path in traces:path.unlink()
                result[name][tag+'/'+engine]=dict(output=original,events=report['events'],
                            all=report['totals'],exclusive=report['exclusive'],calls=report['calls'],
                            executable=sha256(measured.read_bytes()).hexdigest())
            save('work',result)
    return result
