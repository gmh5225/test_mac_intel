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
        if tag=='entry':
            keep=w/'direct-consumer';keep.mkdir()
            (keep/'X86Vex32Output.c.o').write_bytes(sp.check_output(['ar','p',lib,'X86Vex32Output.c.o']))
        extra={'X86AbsoluteRead32.c.o'} if tag!='base' else set()
        assert set(objs)==set(ref)|extra
        delta=sorted(extra|{n for n in ref if objs[n]!=ref[n]})
        required={'base': [], 'entry': ['X86AbsoluteRead32.c.o', 'X86MemoryFallback32.c.o', 'X86RegisterFallback32.c.o', 'X86Vex32Output.c.o'], 'records': ['X86AbsoluteRead32.c.o', 'X86MemoryFallback32.c.o', 'X86Module.c.o', 'X86RegisterFallback32.c.o', 'X86Vex32Output.c.o']}
        assert delta==required[tag],(tag,delta)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        if tag=='entry':
            prior=json.loads((r/'prior-combined-images.json').read_bytes())
            assert all(img[k]==prior[k] for k in ('archive','score','att','api'))
        known=json.loads((r/'release-images.json').read_bytes()).get(src[tag]['commit'])
        if known:assert all(img[key]==known[key] for key in ('tree','archive','score','att','api')),(tag,img,known)
        exe=w/('options-'+tag);run('clang++',w/'riscv-options.o',lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        prev=json.loads((r/'measured-stages.json').read_bytes()).get(tag)
        if prev:assert all(img[k]==prev[k] for k in ('archive','score','att','api','changed')),(tag,img,prev)
        if tag=='base':assert img==json.loads((r/'measured-base.json').read_bytes())
        trans=w/('transitions-'+tag)
        run('clang','-std=c11','-O2','-I',base/'include',r/'transitions.c',lib,'-lm','-o',trans)
        fingerprints=[list(map(int,line.split())) for line in get(trans).splitlines()]
        assert len(fingerprints)==2 and all(row[0]==slot and row[1]==1734 and row[2]>0 and row[3]==18207 for slot,row in enumerate(fingerprints)),(tag,fingerprints)
        if tag=='base':option_truth=fingerprints
        else:assert fingerprints==option_truth,(tag,fingerprints,option_truth)
        save('transitions-'+tag,dict(records=fingerprints))
        layout={}
        for stem in ('score','att','api'):
            with (w/(stem+'-'+tag)).open('rb') as fd:
                elf=ELFFile(fd);sections={sec.name:[sec['sh_addr'],sec['sh_size']] for sec in elf.iter_sections() if sec['sh_flags']&2}
                symbols={}
                for sym in elf.get_section_by_name('.symtab').iter_symbols():
                    if sym.name in ('X86_global_init','X86_option','X86_disasmIter32','tryOutput32','tryOutput64','X86_disasmIterText','SStream_concatUImm32','X86_ATT_appendRegister','ARM_formatChar','cs_disasm_iter','X86_getInstruction','RISCV_getInstruction','AArch64_LLVM_printInstruction'):
                        symbols[sym.name]=[sym['st_value'],sym['st_size']]
                layout[stem]=dict(sections=sections,symbols=symbols)
        save('loaded-'+tag,layout)
        exe=w/('sse32-edges-'+tag);run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base/'include','-I',base/'tests/unit',r/'sse32-edges.c',lib,'-lm','-o',exe)
        count=int(get(exe));assert count==4839840;save('sse32-'+tag,dict(comparisons=count))
        exe=w/('absolute32-edges-'+tag);run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base/'include','-I',base/'tests/unit',r/'absolute32-edges.c',lib,'-lm','-o',exe)
        count=int(get(exe));assert count==8198400,(tag,count);save('absolute32-'+tag,dict(comparisons=count))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    path=base/'arch/X86/X86AbsoluteRead32.c';original=path.read_text();mark='memcpy(insn->mnemonic, row->mnemonic, sizeof(row->mnemonic));'
    assert original.count(mark)==1
    path.write_text(original.replace(mark,mark+" insn->mnemonic[0]='?';"))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    bad=w/'absolute-mutant';run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base/'include','-I',base/'tests/unit',r/'absolute32-edges.c',lib,'-lm','-o',bad)
    err=sp.run([bad],capture_output=True,text=True)
    assert err.returncode==3 and 'absolute read mode=4 opt=0 opcode=a1' in err.stderr,(err.returncode,err.stderr)
    save('absolute-mutation',dict(code=err.returncode,observation=err.stderr.strip()))
    path.write_text(original);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    assert sha(lib)==images['records']['archive']
    verified={}
    exe=w/'split-options';run('clang++','-std=c++17','-O2','-I',base/'include',r/'split-options.cpp','-ldl','-o',exe)
    for tag in ('entry','records'):
        row=json.loads(get(exe,w/'base.so',w/(tag+'.so'),'options'));assert row['records']==28375 and row['callback_events']==6 and row['reentrant_details']
        verified[tag]=row
    save('split-validation',verified)
    import hybrid
    hybrid.measure(r,w,base,lib,ice_lib,flags,images,save)
    from extensions import measure
    measure(r,w,base,save,isa)
    save('complete',dict(complete=True,source=src,isa=isa,images=images))
