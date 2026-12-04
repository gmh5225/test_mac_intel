from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
from public_clients import link
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a,env=None):return sp.check_output(a,text=True,env=env).strip()
    def run(*a):sp.run(a,check=True)
    src=json.loads((r/'source.json').read_bytes());stages=('base','entry','records');selected='records';images={};isa=platform.machine()
    control=json.loads((r/'base-images.json').read_bytes())[isa]
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    solo_images={}
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base/'include','-c',r/'riscv-options.cpp','-o',w/'riscv-options.o')
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        required={'base': [], 'entry': ['X86Sse64Output.c.o', 'X86Vex3MemoryOutput.c.o'], 'records': ['X86Sse64Output.c.o', 'X86VectorFallback64.c.o', 'X86Vex3MemoryOutput.c.o']}
        assert set(ref)==set(objs)
        delta=sorted(n for n in objs if objs[n]!=ref[n]);assert delta==required[tag],(tag,delta)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        known=json.loads((r/'release-images.json').read_bytes()).get(src[tag]['commit'])
        if known:assert all(img[key]==known[key] for key in ('tree','archive','score','att','api')),(tag,img,known)
        exe=w/('options-'+tag);run('clang++',w/'riscv-options.o',lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        if tag=='base':assert img==json.loads((r/'measured-base.json').read_bytes())
        layout={}
        for stem in ('score','att','api'):
            with (w/(stem+'-'+tag)).open('rb') as fd:
                elf=ELFFile(fd);sections={sec.name:[sec['sh_addr'],sec['sh_size']] for sec in elf.iter_sections() if sec['sh_flags']&2}
                symbols={}
                for sym in elf.get_section_by_name('.symtab').iter_symbols():
                    if sym.name in ('tryOutput32','tryOutput64','X86_disasmIterText','SStream_concatUImm32','X86_ATT_appendRegister','ARM_formatChar','cs_disasm_iter','X86_getInstruction','RISCV_getInstruction','AArch64_LLVM_printInstruction'):
                        symbols[sym.name]=[sym['st_value'],sym['st_size']]
                layout[stem]=dict(sections=sections,symbols=symbols)
        save('loaded-'+tag,layout)
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    exe=w/'vex3-edges';run('clang++','-std=c++17','-O2','-I',base/'include',r/'vex3-edges.cpp','-ldl','-o',exe)
    outputs={}
    for tag in ('entry','records'):
        rows=list(map(int,get(exe,w/'base.so',w/(tag+'.so')).split()))
        assert rows[0]==8388608 and 0<rows[2]<rows[1]<rows[0]
        outputs[tag]=rows
    assert outputs['entry']==outputs['records'];save('vex3-edges',outputs)
    assert isa=='x86_64'
    from static_pe32 import extend
    peprog=w/'pe32-real-full'
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',peprog)
    extend(w,cases,[w/'base.so',w/'records.so'],get,json.loads((r/'published-panels.json').read_bytes()))
    source=base/'arch/X86/X86Vex3MemoryOutput.c';original=source.read_text()
    old='return writeVexBaseMemory(code, size, 3, insn, length, regs);';assert original.count(old)==1
    source.write_text(original.replace(old,'''extern unsigned long long memory_tests[2];
    bool ok = writeVexBaseMemory(code, size, 3, insn, length, regs);
    ++memory_tests[ok]; return ok;'''))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang','-O2','-c',r/'memory-count.c','-o',w/'counter.o')
    diag=w/'census';run('clang++',w/'driver.o',w/'counter.o',lib,ice_lib,*flags,'-o',diag)
    evidence={};counter=w/'counts.txt';env=dict(os.environ,CAPSTONE_MEMORY_TEST_COUNTS=str(counter))
    for key,(mode,raw,idx,bits) in cases.items():
        if mode!=1:continue
        samples=[]
        for n in (1,2):
            ctl=list(map(int,get(w/'score-records','private','1',str(n),raw,idx,bits).split()))
            counter.unlink(missing_ok=True)
            vals=list(map(int,get(diag,'private','1',str(n),raw,idx,bits,env=env).split()))
            assert vals[2:]==ctl[2:]
            samples.append(list(map(int,counter.read_text().split())))
        hits=[v-u for u,v in zip(*samples)];assert len(hits)==2 and min(hits)>=0
        if bits=='32':assert hits==[0,0]
        evidence[key]=dict(declined=hits[0],admitted=hits[1],instructions=ctl[2]//2,code=sha(raw),spans=sha(idx))
    assert len(evidence)==13 and evidence['openssl-ifma/1']['admitted'] and evidence['libmvec-amd64/1']['admitted']
    save('vex3-census',evidence)
    source.write_text(original.replace(old,'''bool ok = writeVexBaseMemory(code, size, 3, insn, length, regs);
    if (ok) insn->mnemonic[0]='?';
    return ok;'''))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/'mutation.so')
    mutation=sp.run([exe,w/'base.so',w/'mutation.so'],capture_output=True,text=True)
    assert mutation.returncode==3 and 'VEX mismatch mode=8 option=0' in mutation.stderr,(mutation.returncode,mutation.stderr[:300])
    source.write_text(original);save('mutation',dict(code=mutation.returncode,observation=mutation.stderr.strip()))
    save('complete',dict(complete=True,source=src,isa=isa,images=images,edges=outputs,corpora=len(evidence)))
