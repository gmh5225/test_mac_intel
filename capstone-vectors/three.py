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
    run(*drivers,'-DBOUNDED_TEXT_SIZE','-c',r/'common.cpp','-o',w/'common.o')
    drive=(r/'common.cpp').read_text()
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
    policy=read(r/'triad-policy.json')
    assert {k:source['base'][k]for k in ('commit','tree')}==policy['next']
    assert {k:source['entry'][k]for k in ('commit','tree')}==policy['candidate']
    for tag in ('base','parent','entry'):
        node=source['base'] if tag=='base' else dict(policy['parent'] if tag=='parent' else policy['candidate'],
              from_tree=source['base']['tree']if tag=='parent' else policy['parent']['tree'],
              sha256=config['drivers']['direct.patch' if tag=='parent' else 'increment.patch'])
        assert get("git","-C",base,"write-tree")==node["from_tree"]
        patch = r / dict(base="base.patch",parent="direct.patch",entry="increment.patch")[tag]
        assert sha256(patch.read_bytes()).hexdigest() == node["sha256"]
        if patch.stat().st_size:
            run("git", "-C", base, "apply", "--index", patch)
        assert get("git", "-C", base, "write-tree") == node["tree"]
        run("cmake", "--build", build, "--parallel", "4", "--target", "capstone_static", "capstone_x86_printer_access")
        helper, = build.rglob("libcapstone_x86_printer_access.a")
        interpose = ["-Wl,--wrap=X86_getInstructionAfterExtensions"]
        interpose += ["-Wl,--wrap=X86_get_insn_id"]
        for route in (*dialects,"common","counted"):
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
        for route in (*dialects,"common"):
            binary=w/(route+"-"+tag)
            with binary.open('rb') as stream:
                image=ELFFile(stream);symtab=image.get_section_by_name('.symtab')
                allocated={z.name:[z["sh_addr"],z["sh_size"],sha256(z.data()).hexdigest()]for z in image.iter_sections()if z["sh_flags"]&2}
                wanted={"X86_reg_access","X86_disasmIter32","X86_writeLegacyVectorOutput32","X86_disasmIterPrepared32","tryOutput32","writeIntel32Vector","X86_writeVectorOutput","X86_decodeOutputMiss32","__wrap_X86_decodeRegisterFallback32","x86_i386_modrm_plans"}
                symbols={}
                wanted.update(("X86_writeAdmittedVector64","X86_writeAdmittedMemory64","X86_decodeIntel64ScalarMiss","X86_decodeOutputMiss64","X86_writeVexOutputMiss","X86_writeMemoryOutput","tryOutput64","tryScalarOutput64","writePackedMemory","X86_disasmIterIntelPrepared64","PPC_getInstruction","AArch64_getInstruction","X86_writeVectorOutput","writeVex2Output64","X86_writeSimpleDetail"))
                wanted.update(("X86_disasmIterPacked64","X86_disasmIterPacked32","X86_readEvexScanPlan","X86_readEvexScanPlanPacked","X86_decodeEarlyEVEXScan","readEvexFmaRecord64","cs_disasm_iter_default","readPrimary","readVex2Plan","X86_decodeIntel64SseMiss","X86_selectLegacy16","writeScalarRegisters64"))
                wanted.update(('X86_writeVSIBOutput64','X86_writeGatherOutput64','decodeIntel64RegisterMiss','X86_disasmIterPrepared32','X86_disasmIterPacked32','cs_disasm_iter_default'))
                wanted.update(('X86_decodeATT32Record','att32_mnemonic_mask','att_registers','att_simd_register_index','att_simd_opcodes','att_output_forms','X86_decodeATT32Shift','X86_getATTOperandAccess','X86_decodeATT32Alu','decodeATT32IndexedRecord','X86_decodeATT32VectorMiss'))
                if route=="common":
                    wanted.update(("common_span","cs_regs_access","cs_disasm_iter"))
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
                assert 'X86_decodeATT32Record' in symbols
                assert ('X86_writeVSIBOutput64' in symbols)==(tag!='base')
                assert ('.cs_x86_amd64_scatter' in allocated)==(tag!='base')
                links[tag][route]=dict(sha=sha256(binary.read_bytes()).hexdigest(),sections=allocated,symbols=symbols)
        save('linked-routes',links)
        unit = w / ("unit-x86-simple-output-" + tag)
        run("clang", "-std=c11", "-O2", "-DCAPSTONE_HAS_X86", "-I", base / "include",
            base / "tests/unit/x86_simple_output.c", lib, *flags, helper, *wrappers, *interpose, "-o", unit)
        run(unit)
        save("unit-x86-simple-output-" + tag, dict(passed=True))
        run("clang", "-std=c11", "-O2", "-DCAPSTONE_HAS_X86", "-I", base / "include",
            "-I",base/"tests/unit/include",base/"tests/unit/x86_reg_access.c",lib,*flags,helper,*wrappers,*interpose,"-o",unit)
        run(unit)
        save("unit-x86-reg-access-" + tag, dict(passed=True))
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
    assert counts['base']==counts['parent']==counts['entry']
    save("policy",policy)
    sites={}
    for tag in ("base","parent","entry"):
        obj=w/("common-"+tag)
        lines=get("objdump","-d","--no-show-raw-insn","--disassemble=common_span",obj).splitlines()
        sites[tag]=[s.strip()for s in lines if '<common_span>:' in s or 'call' in s]
        assert sites[tag] and any('<common_span>:'in s for s in sites[tag])
    save("sites",sites)
    times=split(w,selected,links,get,save,policy)
    split_work(w,selected,links,get,save,policy,times)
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

def split(w,selected,links,get,save,policy):
    from pathlib import Path
    assert len(os.sched_getaffinity(0)) == 1
    tags=['base','parent','entry']
    assert list(links)==tags
    active=w/'active-benchmark'
    paths=[w/('file-'+str(i)) for i in range(3)]
    for path in paths:
        path.touch()
        path.chmod(0o755)
    files=[p.stat().st_ino for p in paths]
    assert len(set(files))==3
    out=dict(affinity=sorted(os.sched_getaffinity(0)),inodes=files,cases={})
    current=[None]*3
    def assign(perm):
        hashes=[]
        for i,dig in enumerate(perm):
            p=paths[i]
            if current[i]!=dig:
                img=images[dig]
                old=images.get(current[i],b'')
                with p.open('r+b')as f:
                    for pos in range(0,len(img),4096):
                        block=img[pos:pos+4096]
                        if block!=old[pos:pos+4096]:
                            f.seek(pos)
                            f.write(block)
                    f.truncate(len(img))
                current[i]=dig
            assert p.stat().st_ino==files[i]
            hashes.append(sha256(p.read_bytes()).hexdigest())
        assert perm==hashes
        return hashes
    for key in policy['keys']:
        name,route,syntax,mode=key.split('/')
        buf,index,bits=selected[name]
        images={links[a][route]['sha']:(w/(route+'-'+a)).read_bytes()for a in tags}
        digs=list(images)
        assert len(digs)==3 and all(sha256(img).hexdigest()==k for k,img in images.items())
        engine=('i' if syntax=='intel' else 'a') if route=='common' else 'capstone'
        if route!='common':assert syntax==route
        def play(i,n):
            p=paths[i]
            active.unlink(missing_ok=True)
            os.link(p,active)
            assert os.path.samefile(active,p)
            v=list(map(int,get('setarch','x86_64','-R',active,engine,mode,str(n),buf,index,bits).split()))
            assert len(v)==6 and min(v[:2])>0
            return v
        assign(digs)
        one=[play(j,1)for j in range(3)]
        assert one[0][2:]==one[1][2:]==one[2][2:]
        reps=max(1,math.ceil(policy['min_ms']*1e6/min(z[0]for z in one)))
        records=[play(j,reps)[2:]for j in range(3)]
        assert records[0]==records[1]==records[2]
        assert records[0][:2]==[v*reps for v in one[0][2:4]]
        assert records[0][3]==one[0][5]*reps%(1<<64)
        rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
        blocks=[]
        for block in range(policy['blocks']):
            initial=digs[:];rng.shuffle(initial)
            axes=[0,1,2];rng.shuffle(axes)
            forward=[]
            for shift in axes:
                perm=initial[shift:]+initial[:shift]
                seq=[0,1,2];rng.shuffle(seq)
                forward.append((perm,seq))
            rows=[]
            for perm,seq in forward+[(p,s[::-1])for p,s in reversed(forward)]:
                hashes=assign(perm)
                ts=[None]*3
                for position in seq:
                    z=play(position,reps)
                    assert z[2:]==records[0]
                    ts[position]=z[:2]
                rows.append(dict(hashes=hashes,sequence=seq,t=ts))
            blocks.append(rows)
        out['cases'][key]=dict(digests=digs,reps=reps,one=one[0][2:],records=records[0],blocks=blocks)
        save('split',out)
    active.unlink()
    for p in paths:p.unlink()
    return out

def split_work(w,selected,links,get,save,policy,times):
    options=['valgrind','--quiet','--tool=callgrind','--instr-atstart=no',
             '--dump-instr=no','--dump-line=yes','--compress-pos=no',
             '--compress-strings=no','--cache-sim=yes','--branch-sim=yes',
             '--callgrind-out-file='+str(w/'epoch'),'--log-file='+str(w/'vg.log')]
    result={}
    for key in policy['work']:
        name,route,syntax,mode=key.split('/')
        assert route=='common'
        cmd=['i'if syntax=='intel'else'a',mode,'1',*selected[name]]
        result[key]={}
        for tag in ['parent','entry']:
            measured=w/('counted-'+tag)
            normal=w/('common-'+tag)
            assert sha256(normal.read_bytes()).hexdigest()==links[tag][route]['sha']
            original=times['cases'][key]['one']
            val=list(map(int,get(*options,measured,*cmd).split()))
            assert val[2:]==original
            traces=list(w.glob('epoch*'))
            f,=[p for p in traces if 'Client Request: measure' in p.read_text(errors='replace')[:4000]]
            report=profile(f)
            for path in traces:path.unlink()
            result[key][tag]=dict(output=original,events=report['events'],all=report['totals'],
                exclusive=report['exclusive'],incoming=report['incoming'],calls=report['calls'],
                executable=sha256(measured.read_bytes()).hexdigest())
        save('split-work',result)
