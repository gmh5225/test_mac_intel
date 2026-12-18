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
        for route in (*dialects,"common"):
            run("clang++", w / (route + ".o"), lib, *flags, helper, *wrappers, *interpose, "-o", w / (route + "-" + tag))
        run("clang++",w/"census.o",lib,*flags,helper,*wrappers,*interpose,
            "-Wl,--wrap=X86_writeLegacyVectorOutput32","-Wl,--wrap=X86_decodeOutputMiss32","-o",w/("census-"+tag))
        if tag in ('base','entry'):
            import foreign
            foreign.link(r,w,base,lib,[*flags,helper,*wrappers,'-Wl,--undefined=X86_disasmIterText',*interpose],tag,save)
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
    import axis
    axis.measure(r,w,base,build,lib,drivers,[*flags,helper,*wrappers,*interpose],selected,save,get)
    foreign.measure(r,w,save,get)
    assert get('git','-C',base,'write-tree')==source['entry']['tree']
    for route in dialects:
        triad(w,selected,links,get,save,policy,route)
    sites={}
    for tag in ("base","parent","entry"):
        obj=w/("common-"+tag)
        lines=get("objdump","-d","--no-show-raw-insn","--disassemble=common_span",obj).splitlines()
        sites[tag]=[s.strip()for s in lines if '<common_span>:' in s or 'call' in s]
        assert sites[tag] and any('<common_span>:'in s for s in sites[tag])
    save("sites",sites)

    split(w,selected,links,get,save,dict(policy,keys=policy['common']))
    core=sorted(os.sched_getaffinity(0))
    assert len(core)==1
    from stock_epoch import group as stock
    for tag in ('entry','base'):
        patch = r / (tag+'.patch')
        assert get('git','-C',base,'write-tree')==source[tag]['tree']
        assert sha256(patch.read_bytes()).hexdigest()==source[tag]['sha256']
        run('git','-C',base,'apply','--reverse','--index',patch)
        assert get('git','-C',base,'write-tree')==source[tag]['from_tree']
    def save_stock(k,v):
        save('cli-'+k,v)
    stock(r,w,base,build,lib,ice,flags,save_stock,config,cases)
    assert get('git','-C',base,'write-tree')==source['entry']['tree']
    assert core==sorted(os.sched_getaffinity(0))
    save("complete",dict(complete=True,source=source,core=core))

def triad(w, selected, links, get, save, policy, route):
    from pathlib import Path
    agent = ['base', 'parent', 'entry']
    assert len(os.sched_getaffinity(0))==1 and list(links)==agent
    running=w/'active-benchmark'
    def digest(path):
        return sha256(path.read_bytes()).hexdigest()
    slots=[w/('slot-'+route+str(i))for i in range(3)]
    refs=[w/('iced-'+route+str(i))for i in range(3)]
    for p in refs:
        shutil.copyfile(w/'gas',p)
        p.chmod(0o755)
    ice=digest(w/'gas')
    images=[(w/(route+'-'+a)).read_bytes()for a in agent]
    digs=[sha256(b).hexdigest() for b in images]
    assert len(set(digs))==3 and digs==[links[k][route]['sha']for k in agent]
    for i,p in enumerate(slots):
        p.write_bytes(images[i])
        p.chmod(0o755)
    inodes=[p.stat().st_ino for p in slots+refs]
    assert len(set(inodes))==6 and all(digest(p)==ice for p in refs)
    active=[0,1,2]
    diffs={}
    for a,old in enumerate(images):
        for b,new in enumerate(images):
            diffs[a,b]=[i for i in range(0,len(new),4096)if new[i:i+4096]!=old[i:i+4096]]
    def assign(versions):
        hashes=[]
        for i,v in enumerate(versions):
            p=slots[i];prior=active[i]
            if v!=prior:
                buf=images[v]
                with p.open("r+b")as f:
                    for pos in diffs[prior,v]:
                        f.seek(pos);f.write(buf[pos:pos+4096])
                    f.truncate(len(buf))
                active[i]=v
            assert p.stat().st_ino==inodes[i]
            hashes.append(digest(p))
            assert hashes[-1]==digs[v]
        return hashes
    out=dict(inodes=inodes,digests=digs+[ice],affinity=sorted(os.sched_getaffinity(0)),
             chunks=[[len(diffs[i,j])for j in range(3)]for i in range(3)],cases={})
    for key in policy['keys']:
        name,dialect,mode=key.split('/')
        if route!=dialect:continue
        buf,index,bits=selected[name]
        def play(i,ref,n):
            path=slots[i] if i<3 else refs[ref]
            running.unlink(missing_ok=True)
            os.link(path,running)
            assert os.path.samefile(running,path)
            engine='capstone' if i<3 else ('fast' if route=='intel' else 'gas')
            row=list(map(int,get('setarch','x86_64','-R',running,engine,mode,str(n),buf,index,bits).split()))
            assert len(row)==6 and min(row[:2])>0
            return row
        assign([0,1,2])
        warm=[play(j,0,1)for j in range(4)]
        assert len({tuple(v[2:])for v in warm[:3]})==1 and warm[0][2:5]==warm[3][2:5]
        reps=max(1,math.ceil(policy['min_ms']*1e6/min(z[0]for z in warm)))
        records=[play(j,0,reps)[2:]for j in range(4)]
        assert records[0]==records[1]==records[2] and records[3][:3]==records[0][:3]
        rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
        blocks=[]
        for block in range(policy['blocks']):
            initial=[0,1,2];rng.shuffle(initial)
            axes=[0,1,2];rng.shuffle(axes)
            orders=[0,1,2];rng.shuffle(orders)
            runlist=[]
            for shift in axes:
                perm=initial[shift:]+initial[:shift]
                seq=[0,1,2,3];rng.shuffle(seq)
                runlist.append((perm,orders.pop(),seq))
            rounds=[]
            for perm,ref,seq in runlist+[(p,k,s[::-1])for p,k,s in reversed(runlist)]:
                hashes=assign(perm)
                assert refs[ref].stat().st_ino==inodes[3+ref] and digest(refs[ref])==ice
                timings=[None]*4
                for slot in seq:
                    z=play(slot,ref,reps)
                    assert z[2:]==records[slot]
                    timings[slot]=z[:2]
                rounds.append(dict(hashes=hashes,ref=ref,sequence=seq,t=timings))
            blocks.append(rounds)
        out['cases'][key]=dict(reps=reps,one=[z[2:]for z in warm],records=records,blocks=blocks)
        save('triad-'+route,out)
    running.unlink(missing_ok=True)
    for p in slots+refs:p.unlink()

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

