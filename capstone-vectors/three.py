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
    base_lib=w/'layout-base.a';shutil.copyfile(lib,base_lib)
    layouts={'base':link(lib,'base')}
    assert sha(lib)==frozen['base']['archive'] and layouts['base']['file']==frozen['base']['executable']
    patch=r/'records.patch';assert sha(patch)==source['records']['sha256'];get('git','-C',src,'apply','--index',patch)
    assert get('git','-C',src,'write-tree')==source['records']['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    assert get('ar','t',lib).splitlines()==members
    layouts['records']=link(lib,'records')
    assert sha(lib)==frozen['records']['archive'] and layouts['records']['file']==frozen['records']['executable']
    sizes={name:values[1]-layouts['base']['sections'][name][1] for name,values in layouts['records']['sections'].items() if values[1]!=layouts['base']['sections'][name][1]}
    assert sorted(sizes.values())==[148,232,512,2540],sizes
    assert all(name.startswith(('.cs_x86_vector_fallback64_','.cs_x86_vex_immediate_')) for name in sizes)
    for stage,kinds in [('code',('text',)),('data',('rodata',)),('both',('text','rodata'))]:
        lines=[]
        for name,delta in sizes.items():
            if name.rsplit('_',1)[-1] not in kinds:continue
            if name.endswith('_text'):
                assert delta%4==0
                lines.extend([f'.section {name},"axR",%progbits',f'.fill {delta//4},4,0xd503201f'])
            else:
                lines.extend([f'.section {name},"aR",%progbits',f'.zero {delta}'])
        lines.append('.section .note.GNU-stack,"",%progbits')
        asm=w/(stage+'.s');asm.write_text(chr(10).join(lines)+chr(10));obj=w/(stage+'.o')
        run('clang','-c',asm,'-o',obj)
        layouts[stage]=link(base_lib,stage,[obj])
    names=('.cs_x86_i386_text','.cs_x86_memory_fallback32_text','.cs_x86_register_fallback32_text',
           '.cs_x86_i386_rodata','.cs_x86_memory_fallback32_rodata','.cs_x86_register_fallback32_rodata')
    for name in names:
        v={s:layout['sections'][name] for s,layout in layouts.items()}
        assert v['base'][1]==v['records'][1]
        assert v['both'][:2]==v['records'][:2],(name,v)
        if name.endswith('_text'):assert v['code'][:2]==v['records'][:2] and v['data'][:2]==v['base'][:2],(name,v)
    # Equal virtual address and size for every loadable contribution captured by the oracle.
    def positions(layout):return {k:v[:2] for k,v in layout['sections'].items()}
    positions_both=positions(layouts['both']);positions_record=positions(layouts['records'])
    assert positions_both==positions_record,[(k,positions_both.get(k),positions_record.get(k)) for k in positions_both.keys()|positions_record.keys() if positions_both.get(k)!=positions_record.get(k)]
    # All five controls execute the same i386 functions at the same within-section offsets.
    def relative(stage):
        out={}
        with (w/('score-'+stage)).open('rb') as file:
            elf=ELFFile(file)
            for sym in elf.get_section_by_name('.symtab').iter_symbols():
                idx=sym['st_shndx']
                if sym['st_info']['type']!='STT_FUNC' or not isinstance(idx,int) or not sym['st_size']:continue
                section=elf.get_section(idx)
                if section.name in names:
                    out.setdefault(section.name+'/'+sym.name,[]).append([sym['st_value']-section['sh_addr'],sym['st_size']])
        return {k:sorted(v) for k,v in out.items()}
    symbols=relative('base');assert len(symbols)>=3 and all(relative(st)==symbols for st in layouts)
    save('placements',dict(changed_sections=sizes,protected_symbols=symbols,sections={st:{k:layout['sections'][k] for k in names} for st,layout in layouts.items()},files={st:layout['file']for st,layout in layouts.items()}))
    timing=FixedProgram(w,'score',save);aff=['setarch',platform.machine(),'-R'];os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    stages=('base','records','code','data','both');results={}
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
