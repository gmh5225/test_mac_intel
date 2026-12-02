"""Relink each of two exact source archives with the same cache-line alignment for the i386 scan loop."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from writer_layout import capture
import hashlib,json,math,os,platform,random,shutil,statistics,subprocess as sp
def group(r,w,src,build,lib,ice,flags,save,m,cases):
    def run(*args):return sp.check_output(args,text=True).strip()
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    def objects(a):
        names=run('ar','t',a).splitlines()
        return {n:hashlib.sha256(sp.check_output(['ar','p',a,n])).hexdigest()for n in names}
    q=json.loads((r/'source.json').read_bytes());want=json.loads((r/'natural.json').read_bytes())[platform.machine()]
    stages=('base','base-line','bank','bank-line');batch='X86Sse64Output.c.o';section='.cs_x86_amd64_text'
    oracle=json.loads((r/'layout-oracle.json').read_bytes())[platform.machine()];alignment=oracle['alignment']
    proof={}
    for st in ('base','bank'):
        if st=='bank':
            patch=r/'whole-bank.patch';assert sha(patch)==q['bank']['sha256']
            run('git','-C',src,'apply','--index',patch);assert run('git','-C',src,'write-tree')==q['bank']['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert sha(lib)==want[st]['archive']
        natural=w/('controlled-'+st);run('clang++',w/'driver.o',lib,ice,*flags,'-o',natural);assert sha(natural)==want[st]['executable']
        full=w/(st+'.a');shutil.copyfile(lib,full);obj=w/batch;obj.write_bytes(sp.check_output(['ar','p',lib,batch]))
        def sections():
            with obj.open('rb')as f:
                return {s.name:[s['sh_addralign'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()] for s in ELFFile(f).iter_sections()if s['sh_flags']&2 and s.name}
        before=sections();assert before[section][0]<=64
        tool=shutil.which('llvm-objcopy-18') or shutil.which('llvm-objcopy') or shutil.which('objcopy')
        run(tool,'--set-section-alignment',section+'='+str(alignment),obj);after=sections();expected=dict(before);expected[section]=[alignment,*before[section][1:]];assert after==expected
        run('ar','rD',full,obj);run('ranlib','-D',full);original=objects(lib);altered=objects(full)
        assert list(original)==list(altered) and [k for k in original if original[k]!=altered[k]]==[batch]
        line=w/('controlled-'+st+'-line');run('clang++',w/'driver.o',full,ice,*flags,'-o',line)
        for t in (natural,line):shutil.copyfile(t,w/(t.name+'-copy'))
        orig,new=capture(natural),capture(line)
        record=lambda z:z['functions']['X86_disasmIterText'][0]
        assert record(orig)[0]==record(new)[0]==section and record(orig)[2]==record(new)[2] and record(new)[1]%alignment==0 and record(orig)[1]==oracle[st]['start']
        foreign={}
        for suffix,archive in [('',lib),('-line',full)]:
            image=w/('foreign-'+st+suffix)
            run('clang++','-O3','-std=c++17','-I',src/'include',r/'split-timing.cpp',archive,*flags,'-o',image)
            shutil.copyfile(image,w/(image.name+'-copy'))
            foreign[st+suffix]=sha(image)
        assert foreign[st]==oracle[st]['foreign']
        save('placements-'+st,{'natural':orig,'controlled':new,'foreign':foreign,'alignment':alignment})
        proof[st]=dict(natural=record(orig),aligned=record(new),object_before=before[section],object_after=after[section],original_archive=sha(lib),controlled_archive=sha(full),original_exe=sha(natural),controlled_exe=sha(line))
    assert proof['base']['object_before']==proof['bank']['object_before']
    assert proof['base']['aligned'][1:3]==proof['bank']['aligned'][1:3]
    save('objects-alignment',proof);fixed=FixedProgram(w,'controlled',save,stages);rows={}
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for case in ('putty-32-0.85/0','putty-32-0.85/1','putty-32-0.85/2','putty-64-0.85/1','putty-64-0.85/2','openssl-ifma/1','openssl-ifma/2','jpeg-avx2-i386/2'):
        mode,blob,index,bits=cases[case]
        for api in ('private','capstone'):
            key=api+'/'+case;tags=[st+suffix for st in stages for suffix in ('','-copy')]
            def timed(t,n):
                v=list(map(int,run('setarch',platform.machine(),'-R',fixed.select(t),api,str(mode),str(n),blob,index,str(bits)).split()))
                assert min(v[:2])>0;return v
            once=[timed(t,1)for t in tags];assert len({tuple(v[2:]) for v in once})==1
            reps=max(1,math.ceil(12e6/min(v[0]for v in once)));fields=timed('base',reps)[2:];blocks=[]
            rng=random.Random('formatter section placement '+key+os.environ['GITHUB_RUN_ID']+platform.node())
            for _ in range(31):
                rng.shuffle(tags);blk={}
                for st in tags+tags[::-1]:
                    v=timed(st,reps);assert v[2:]==fields
                    z=blk.setdefault(st,[0,0]);z[0]+=v[0];z[1]+=v[1]
                blocks.append(blk)
            rows[key]=dict(reps=reps,records=fields,blocks=blocks);save('timings',rows)
    from foreign_program import compare
    compare(r,w,save)
    save('complete',dict(complete=True,source=q,host=platform.machine(),cases=len(rows),objects=proof))

