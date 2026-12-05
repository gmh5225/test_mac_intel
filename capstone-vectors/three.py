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
    control=json.loads((r/'prior-image.json').read_bytes())
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        assert set(ref)==set(objs)
        delta=sorted(n for n in objs if objs[n]!=ref[n])
        expected=(['X86MemoryFallback32.c.o'] if tag!='base' else [])+(['X86PlainEvexOutput.c.o','X86VectorFallback64.c.o'] if tag=='records' else [])
        assert delta==expected,(tag,delta)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score']
        if tag=='entry':assert [img['archive'],img['score']]==['e3ccb177eb868ea7daf49776379dbeb1ea23417da30ebd06a2f60d9e2ff23bcd', 'a4d27373326e897599f211e7541e1a76d4aeed485471e48b0b62d504393db033']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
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
        exe=w/'escaped-domain'
        run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include','-I',base/'tests/unit',r/'edges.c',lib,'-lm','-o',exe)
        count=int(get(exe));assert count==6021125;save('domain-'+tag,dict(comparisons=count))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
        from admissions import measure as verify_admission
        verify_admission(r,w,base,build,lib,flags,save,cases,tag)
    assert isa=='x86_64';pair=[w/'base.so',w/'records.so']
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

    targets={stem:FixedProgram(w,stem,save) for stem in ('score','att')};obs={}
    def time(key,stem,engines,form):
        labels=[(tag,eng,copy) for eng in engines for tag in stages for copy in ('','-copy')]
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
    for mode in (1,2):
        _,raw,_,bits=cases['libmvec-amd64/'+str(mode)]
        for label in ('low','high'):
            ix=w/('evex-'+label+'-'+str(mode)+'.tsv')
            assert ix.is_file()
            cases['libmvec-evex-'+label+'/'+str(mode)]=(mode,raw,ix,bits)
    for key,(mode,f,ix,bits) in cases.items():
        if not mode:continue
        time('score/'+key,'score',['private','fast','capstone'],lambda engine,n:[engine,str(mode),str(n),f,ix,bits])
        if key.rsplit('/',1)[0] in ('libmvec-amd64','putty-32-0.85','jpeg-avx2-i386'):
            time('att/'+key,'att',['private','capstone'],lambda engine,n:[engine,str(mode),str(n),f,ix,bits])
    assert len(obs)==36 and len(panels)==4
    save('complete',dict(complete=True,source=src,isa=isa,images=images,cases=len(obs),iced=m['iced_revision']))
