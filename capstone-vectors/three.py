from pathlib import Path
from elftools.elf.elffile import ELFFile
from collections import Counter
import hashlib
import json
import math
import os
import platform
import random
import re
import shutil
import statistics
import subprocess as sp

def get(*args):return sp.check_output(args,text=True).strip()
def sha(data):return hashlib.sha256(data).hexdigest()
def members(lib):return get('ar','t',lib).splitlines()

def inspect(exe):
    with exe.open('rb') as stream:
        e=ELFFile(stream)
        sections={sec.name:[sec['sh_addr'],sec['sh_size'],sha(sec.data())] for sec in e.iter_sections() if sec['sh_flags']&2 and sec['sh_size'] and sec['sh_type']!='SHT_NOBITS'}
        syms={}
        for z in e.get_section_by_name('.symtab').iter_symbols():
            if not isinstance(z['st_shndx'],int) or z['st_info']['type']!='STT_FUNC' or not z['st_size']:continue
            sec=e.get_section(z['st_shndx'])
            syms.setdefault(sec.name+'/'+z.name,[]).append([z['st_value'],z['st_size']])
        for vals in syms.values():vals.sort()
        return dict(sections=sections,symbols=syms,sha=sha(exe.read_bytes()))

def group(r,w,src,build,lib,ice_lib,flags,save,m,cases):
    assert platform.machine()=='aarch64'
    spec=json.loads((r/'source.json').read_bytes())
    assert get('git','-C',src,'write-tree')==spec['base']['tree']
    baseline=inspect(w/'runner')
    save('baseline-layout',baseline)
    before=members(lib)
    patch=r/'memory.patch'
    assert sha(patch.read_bytes())==spec['memory']['sha256']
    get('git','-C',src,'apply','--index',patch)
    assert get('git','-C',src,'write-tree')==spec['memory']['tree']
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    generated=members(lib)
    leaf='X86Vex2MemoryOutput.c.o'
    assert [n for n in generated if n!=leaf]==before
    opts={'native':None,'before-first':('b',before[0]),'before-i386':('b','X86Vex32Output.c.o'),
          'after-i386':('a','X86Vex32Output.c.o'),'after-amd64':('a','X86Sse64Output.c.o'),
          'before-memory32':('b','X86MemoryFallback32.c.o'),'after-memory32':('a','X86MemoryFallback32.c.o'),
          'before-register32':('b','X86RegisterFallback32.c.o'),'after-tail':('a',before[-1])}
    symbols=('X86_disasmIter32','tryOutput32','X86_decodeOutputMiss32','X86_decodeRegisterFallback32','X86_disasmIterText','tryOutput64','X86_decodeOutputMiss64')
    protected=('.cs_x86_i386_text','.cs_x86_memory_fallback32_text','.cs_x86_register_fallback32_text')
    observed={}
    for label,opt in opts.items():
        target=w/'ordered.a'
        shutil.copyfile(lib,target)
        if opt:
            attr,anchor=opt
            get('ar','m'+attr+'D',anchor,target,leaf)
            get('ar','sD',target)
        order=members(target)
        assert [n for n in order if n!=leaf]==before
        if opt:assert order.index(leaf)-order.index(anchor)==(1 if attr=='a' else -1)
        exe=w/('order-'+label)
        linkmap=w/(label+'.map')
        sp.run(['clang++',w/'driver.o','-Wl,-Map='+str(linkmap),target,ice_lib,*flags,'-o',exe],check=True)
        current=inspect(exe)
        head=linkmap.read_text().split('Discarded input sections')[0]
        linked=list(dict.fromkeys(re.findall(r'(?m)^\S*ordered\.a\(([^) ]+\.o)\)',head)))
        assert leaf in linked and 'X86Vex32Output.c.o' in linked
        sections=current['sections']
        red=[k for k in protected if sections[k][:2]!=baseline['sections'][k][:2]]
        changed_bytes=[k for k in protected if sections[k][2]!=baseline['sections'][k][2]]
        shifted=sum(len(v) for name,v in baseline['symbols'].items() if name in current['symbols'] and current['symbols'][name]!=v)
        positions={k:v for k,v in current['symbols'].items() if k.split('/')[-1] in symbols}
        old={k:baseline['symbols'][k] for k in positions}
        observed[label]=dict(file=current['sha'],order=order,extracted=linked,protected_moved=red,protected_byte_changes=changed_bytes,relocated_functions=shifted,
                             protected={k:[baseline['sections'][k],sections[k]] for k in protected},tracked=positions,original=old,
                             leaf_section=sections['.cs_x86_vex2_memory_text'],placement=opt)
    assert observed['native']['protected_moved']==list(protected)
    save('orders',observed)
    # Select on placement alone, before reading any timings. Also retain the stock candidate as a control.
    eligible=[k for k,v in observed.items() if not v['protected_moved']]
    best=min(eligible,key=lambda k:(len(observed[k]['protected_byte_changes']),observed[k]['relocated_functions'],list(opts).index(k))) if eligible else None
    save('selection',dict(selected=best,eligible=eligible))
    if best:
        stages=['base','native','placed']
        for stage,source in [('base',w/'runner'),('native',w/'order-native'),('placed',w/('order-'+best))]:
            for suffix in ('','-copy'):
                shutil.copyfile(source,w/('score-'+stage+suffix))
        from fixed_program import FixedProgram
        timing=FixedProgram(w,'score',save)
        aff=['setarch',platform.machine(),'-R']
        os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
        results={}
        for fixture in ('putty-32-0.85','jpeg-avx2-i386','libssl3t64-i386','openssl-ifma','libmvec-amd64'):
            for mode in (0,1,2):
                key=fixture+'/'+str(mode)
                _,raw,idx,bits=cases[key]
                def visit(tag,n):
                    return list(map(int,get(*aff,timing.select(tag),'private',str(mode),str(n),raw,idx,bits).split()))
                tags=[s+c for s in stages for c in ('','-copy')]
                once=[visit(tag,1) for tag in tags]
                assert len({tuple(row[2:]) for row in once})==1
                reps=max(1,math.ceil(5e6/min(z[0] for z in once)))
                expected=visit('base',reps)[2:]
                rng=random.Random('VEX2 physical order '+key)
                blocks=[]
                for i in range(17):
                    rng.shuffle(tags);row={}
                    for tag in tags+tags[::-1]:
                        v=visit(tag,reps)
                        assert v[2:]==expected and min(v[:2])>0
                        a=row.setdefault(tag,[0,0])
                        a[0]+=v[0];a[1]+=v[1]
                    blocks.append(row)
                results[key]=dict(records=once[0][2],reps=reps,oracle=expected,blocks=blocks)
                save('selected-times',results)
    save('complete',dict(complete=True,isa=platform.machine(),tree=spec['memory']['tree'],base=baseline['sha'],selected=best,orders=len(opts)))

