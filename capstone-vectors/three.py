"""Disable the memory opcode plan after linking while retaining every code byte and virtual address."""
from pathlib import Path
import hashlib, json, math, os, platform, random, shutil, statistics, subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from probe import hardware

def sha(data):
    return hashlib.sha256(data).hexdigest()

def observe(path, control=None):
    data=path.read_bytes()
    with path.open('rb') as f:
        elf=ELFFile(f);symtab=elf.get_section_by_name('.symtab')
        sections={s.name:[s['sh_addr'],s['sh_size'],sha(s.data())] for s in elf.iter_sections() if s['sh_flags']&2 and s['sh_type']!='SHT_NOBITS'}
        functions={}
        for s in symtab.iter_symbols():
            k=s['st_shndx'];size=s['st_size']
            if s['st_info']['type']!='STT_FUNC' or not size or not isinstance(k,int):continue
            if not (s.name.startswith(('X86_','cs_disasm','cs_decode','x86_')) or 'Fallback32' in s.name or 'Fallback64' in s.name):continue
            section=elf.get_section(k);address=s['st_value'];off=section['sh_offset']+address-section['sh_addr']
            functions[s.name]=[address,size,sha(data[off:off+size])]
        assert 'X86_disasmIter32' in functions and 'X86_decodeOutputMiss64' in functions
        if control:
            plans=[s for s in symtab.iter_symbols() if s.name=='vex_base_plans' and isinstance(s['st_shndx'],int) and elf.get_section(s['st_shndx']).name=='.cs_x86_vector_fallback64_rodata']
            assert len(plans)==1,[p.name for p in plans]
            plan=plans[0];sec=elf.get_section(plan['st_shndx']);size=plan['st_size']
            off=sec['sh_offset']+plan['st_value']-sec['sh_addr']
            assert size==768 and sec['sh_flags']&7==2
            table=data[off:off+size];count=sum(bool(x) for x in table);assert count==129 and sha(table)=='108f57f2d225a24275665cae412c3e12d2b43e9811fa14e4c53deee9d7d8718f'
            altered=data[:off]+bytes(size)+data[off+size:]
            assert len(altered)==len(data) and altered!=data
            control.write_bytes(altered);control.chmod(0o755)
            patch=dict(address=plan['st_value'],offset=off,size=size,old_sha256=sha(table),nonzero=count,original=sha(data),disabled=sha(altered))
        else:patch=None
    return dict(sections=sections,functions=functions,plan=patch)

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def get(*v):return sp.check_output(v,text=True).strip()
    def digest(f):return sha(f.read_bytes())
    def objects():return {str(f.relative_to(build)):digest(f) for f in build.rglob('*.c.o')}
    stages=('base','inactive','memory');baseline=w/'score-base';candidate=w/'score-memory';inactive=w/'score-inactive'
    shutil.copy2(w/'runner',baseline);old=objects()
    rec=json.loads((r/'memory.json').read_bytes());patch=r/'memory.patch'
    assert rec['parent']==m['base_commit'] and digest(patch)==rec['sha256']
    get('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==rec['tree']
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True);after=objects()
    assert len(old)==len(after)==60 and [Path(z).name for z in old if old[z]!=after[z]]==['X86VectorFallback64.c.o']
    sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-o',candidate],check=True)
    linked={'base':observe(baseline),'memory':observe(candidate,inactive),'inactive':observe(inactive)}
    assert linked['inactive']['functions']==linked['memory']['functions']
    a=linked['memory']['sections'];b=linked['inactive']['sections']
    assert a.keys()==b.keys() and [k for k in a if a[k]!=b[k]]==['.cs_x86_vector_fallback64_rodata']
    assert all(a[k][:2]==b[k][:2] for k in a)
    save('linked-memory',dict(stages=linked,changed_object='X86VectorFallback64.c.o',edits='Only nonzero bytes of the linked non-executable 3 x 256 VEX memory plan change in the inactive control.'))
    for st in stages:shutil.copyfile(w/('score-'+st),w/('score-'+st+'-copy'))
    target=FixedProgram(w,'score',save);isa=platform.machine();affinity=['setarch',isa,'-R']
    cycles={};events_log={}
    with hardware(r,w,save) as (available,pmu):
        for case,(mode,f,index,bits) in cases.items():
            tags=[(st,engine,copy) for st in stages for engine in ('private','capstone') for copy in ('','-copy')]
            def args(tag,n):
                st,engine,copy=tag
                return [target.select(st+copy),engine,str(mode),str(n),f,index,bits]
            def visit(tag,n):return list(map(int,get(*affinity,*args(tag,n)).split()))
            once={t:visit(t,1)for t in tags};assert len({tuple(x[2:5])for x in once.values()})==1
            reps=max(1,math.ceil(8e6/min(v[0]for v in once.values())))
            digests={t:visit(t,reps)[2:] for t in tags}
            assert all(v==digests[('base',t[1],'')]for t,v in digests.items())
            blocks=[];rng=random.Random('linked memory forms '+case)
            for _ in range(23):
                rng.shuffle(tags);row={}
                for t in tags+tags[::-1]:
                    x=visit(t,reps);assert min(x[:2])>0 and x[2:]==digests[t]
                    y=row.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);y[0]+=x[0];y[1]+=x[1]
                blocks.append(row)
            cycles[case]=dict(reps=reps,blocks=blocks,checks={'/'.join(t):v for t,v in digests.items()});save('timings',cycles)
            if case in ('putty-32-0.85/2','libmvec-amd64/1','openssl-ifma/1'):
                details={};tags=[(st,'private',copy) for st in stages for copy in ('','-copy')]
                for group,counters in available.items():
                    samples=[]
                    for _ in range(9):
                        rng.shuffle(tags);row={}
                        for t in tags+tags[::-1]:
                            ok,counts,stdout,diag=pmu(counters,args(t,reps));assert ok and list(map(int,stdout.split()))[2:]==digests[t],(case,group,diag)
                            cell=row.setdefault(t[0]+t[2],{})
                            for k,v in counts.items():cell[k]=cell.get(k,0)+v
                        samples.append(row)
                    details[group]=samples
                events_log[case]=dict(events=details,reps=reps,attempts=sum(once[tags[0]][2:4]));save('program-events',events_log)
    save('complete',dict(complete=True,rows=len(cycles),neverd=m['neverd'],iced=m['iced_revision'],isa=isa,cpu=get('lscpu'),parent=m['base_commit'],candidate=rec['commit']))

