"""Measure VEX operation changes separately from instruction and table placement."""
from pathlib import Path
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from writer_layout import capture
def group(r,w,src,build,lib,ice,flags,save,m,cases):
    assert platform.machine()=='aarch64'
    def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
    def run(*args):return sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    def read(*args):return sp.check_output(args)
    source=json.loads((r/'source.json').read_bytes())
    frozen=json.loads((r/'natural.json').read_bytes())
    assert get('git','-C',src,'write-tree')==source['base']['tree']
    def link(archive,stage,extra=()):
        exe=w/('score-'+stage)
        run('clang++',w/'driver.o',archive,ice,*extra,*flags,'-o',exe)
        shutil.copyfile(exe,w/(exe.name+'-copy'))
        return capture(exe)
    members=get('ar','t',lib).splitlines()
    stages=('base','records','aligned','both')
    layouts={};objects={};symbols={};protected={'.cs_x86_i386_text','.cs_x86_memory_fallback32_text','.cs_x86_register_fallback32_text'}
    for stage in stages:
        if stage!='base':
            get('git','-C',src,'read-tree','--reset','-u',source['base']['tree'])
            patch=r/(stage+'.patch');assert sha(patch)==source[stage]['sha256'];get('git','-C',src,'apply','--index',patch)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',src,'write-tree')==source[stage]['tree'] and get('ar','t',lib).splitlines()==members
        layouts[stage]=link(lib,stage);objects[stage]={n:hashlib.sha256(read('ar','p',lib,n)).hexdigest() for n in members}
        if stage in frozen:assert sha(lib)==frozen[stage]['archive'] and layouts[stage]['file']==frozen[stage]['executable']
        with (w/('score-'+stage)).open('rb') as f:
            el=ELFFile(f);rows={}
            for sym in el.get_section_by_name('.symtab').iter_symbols():
                ndx=sym['st_shndx']
                if isinstance(ndx,int) and sym['st_info']['type']=='STT_FUNC' and sym['st_size'] and el.get_section(ndx).name in protected:
                    rows.setdefault(el.get_section(ndx).name+'/'+sym.name,[]).append([sym['st_value'],sym['st_size']])
            symbols[stage]=rows
        if stage in ('aligned','both'):
            natural='base' if stage=='aligned' else 'records'
            changed={k for k in members if objects[natural][k]!=objects[stage][k]}
            allowed={'X86Vex32Output.c.o','X86MemoryFallback32.c.o','X86RegisterFallback32.c.o'}
            assert changed<=allowed and 'X86Vex32Output.c.o' in changed
            hotname='.cs_x86_i386_text/tryOutput32';assert hotname in rows and rows[hotname][0][0]%64==0
            for k in protected:assert layouts[stage]['sections'][k][0]%64==0
    assert symbols['base'].keys()==symbols['records'].keys() and symbols['aligned'].keys()==symbols['both'].keys()
    save('placements',dict(files={k:v['file'] for k,v in layouts.items()},sections={st:{k:v['sections'][k] for k in protected} for st,v in layouts.items()},protected_symbols=symbols))
    timing=FixedProgram(w,'score',save);aff=['setarch',platform.machine(),'-R'];os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    results={}
    for fixture in ('putty-32-0.85','jpeg-avx2-i386','libssl3t64-i386','openssl-ifma','libmvec-amd64'):
        for mode in (1,2):
            key=fixture+'/'+str(mode);_,f,index,bits=cases[key]
            def visit(tag,n):return list(map(int,get(*aff,timing.select(tag),'private',str(mode),str(n),f,index,bits).split()))
            tags=[s+x for s in stages for x in ('','-copy')];once={tag:visit(tag,1) for tag in tags}
            assert len({tuple(row[2:])for row in once.values()})==1
            reps=max(1,math.ceil(8e6/min(row[0]for row in once.values())));want=visit('base',reps)[2:]
            rng=random.Random('VEX object sections '+key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']);blocks=[]
            for _ in range(19):
                rng.shuffle(tags);block={}
                for tag in tags+tags[::-1]:
                    row=visit(tag,reps);assert min(row[:2])>0 and row[2:]==want
                    t=block.setdefault(tag,[0,0]);t[0]+=row[0];t[1]+=row[1]
                blocks.append(block)
            results[key]=dict(reps=reps,checksum=want,blocks=blocks);save('timings',results)
    save('complete',dict(complete=True,source=source,stages=stages,isa=platform.machine(),cases=len(results)))
