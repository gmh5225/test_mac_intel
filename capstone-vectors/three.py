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
        extra={'X86AbsoluteRead32.c.o'} if tag!='base' else set()
        assert set(objs)==set(ref)|extra
        delta=sorted(extra|{n for n in ref if objs[n]!=ref[n]})
        required={'base': [], 'entry': ['X86AbsoluteRead32.c.o', 'X86MemoryFallback32.c.o', 'X86RegisterFallback32.c.o'], 'records': ['X86AbsoluteRead32.c.o', 'X86MemoryFallback32.c.o', 'X86RegisterFallback32.c.o', 'X86Vex32Output.c.o']}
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
    assert isa=='x86_64';pair=[w/'base.so',w/'records.so']
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'families.cpp','-ldl','-o',w/'families')
    guard={}
    for tag in ('entry','records'):
        for api in (0,1):
            out=list(map(int,get(w/'families',w/'base.so',w/(tag+'.so'),str(api)).split()))
            assert out[0]==10809344+4*2*8*32*256*2 and 0<out[2]<out[1]<out[0],out
            guard[tag+'/'+str(api)]=out
    save('family-guard',guard)
    original_cases=dict(cases)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    refs=json.loads((r/'reference-spans.json').read_bytes())[isa];spans={}
    for key,(mode,data,index,bits) in cases.items():
        if mode:continue
        raw=get(w/'score-records','audit','0','1',data,index,bits);lines=[list(map(int,k.split())) for k in raw.splitlines()];assert all(s[3]==s[4] and s[5]==s[1] for s in lines)
        spans[key]=[hashlib.sha256(raw.encode()).hexdigest(),len(lines),sum(s[4] for s in lines)]
    assert spans==refs;save('spans',spans);save('cpu-model',json.loads(get('lscpu','-J')))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,pair,get,json.loads((r/'published-panels.json').read_bytes()));save('pe32-panels',panels)

    from public_samples import check_public
    check_public(r,w,base,cases,save,isa)
    from riscv_modes import measure
    measure(r,w,save,isa)
    if isa=='x86_64':
        from firmware_inputs import firmware
        bios,spans,evidence=firmware(w,images)
        previous=json.loads((r/'firmware-reference.json').read_bytes())
        assert all(evidence[k]==previous[k] for k in ('source','extents','code_bytes','code_sha256','extent_sha256','records')),(evidence,previous)
        save('seabios',evidence)
    targets={stem:FixedProgram(w,stem,save) for stem in ('score','att')};obs={}
    def time(key,stem,engines,form):
        labels=[(tag,eng,copy) for eng in engines for tag in (('records',) if eng in ('fast','iced') else stages) for copy in ('','-copy')]
        def visit(label,n):
            tag,eng,copy=label;exe=targets[stem].select(tag+copy)
            return list(map(int,get('setarch',isa,'-R',exe,*form(eng,n)).split()))
        reps=1;first={t:visit(t,1) for t in labels}
        while min(min(v[:2]) for v in first.values())<25000:
            reps*=4;first={t:visit(t,reps) for t in labels}
        assert len({tuple(v[2:5]) for v in first.values()})==1,(key,first)
        reps=max(1,math.ceil(5e6*reps/min(v[0] for v in first.values())))
        want={t:visit(t,reps)[2:] for t in labels}
        for tag,eng,copy in labels:
            assert want[tag,eng,copy]==want[tag,eng,'']
            if eng not in ('fast','iced'):assert want[tag,eng,'']==want['base',eng,'']
        blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
        for _ in range(17):
            rng.shuffle(labels);blk={}
            for t in labels+labels[::-1]:
                v=visit(t,reps);assert min(v[:2])>0 and v[2:]==want[t]
                j=blk.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);j[0]+=v[0];j[1]+=v[1]
            blocks.append(blk)
        obs[key]=dict(reps=reps,blocks=blocks);save('timings',obs)
    for key,(mode,f,ix,bits) in cases.items():
        eng=['private','capstone','iced']+(['fast'] if mode else [])
        time('score/'+key,'score',eng,lambda engine,n:[engine,str(mode),str(n),f,ix,bits])
        if mode and (key.rsplit('/',1)[0] in panels or key.rsplit('/',1)[0] in ('openssl-ifma','putty-32-0.85','putty-complete','jpeg-avx2-i386','libssl3t64-i386','libmvec-amd64')):
            time('att/'+key,'att',['private','capstone'],lambda engine,n:[engine,str(mode),str(n),f,ix,bits])
    if isa=='x86_64':
        for mode in range(3):
            time('firmware/seabios16/'+str(mode),'score',['private','capstone','iced']+(['fast'] if mode else []),lambda eng,n:[eng,str(mode),str(n),bios,spans,'16'])
    assert len([k for k in obs if k.startswith('score/')])==39 and len([k for k in obs if k.startswith('firmware/')])==3
    save('complete',dict(complete=True,source=src,isa=isa,images=images,cases=len(obs),iced=m['iced_revision']))
