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
    shutil.copyfile(lib,w/'baseline.a')
    patch=r/'entry.patch'
    assert sha(patch.read_bytes())==spec['entry']['sha256']
    get('git','-C',src,'apply','--index',patch)
    assert get('git','-C',src,'write-tree')==spec['entry']['tree']
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    generated=members(lib)
    leaf='X86FeaturePrinter.c.o'
    assert [n for n in generated if n!=leaf]==before
    protected=('.cs_x86_i386_text','.cs_x86_memory_fallback32_text','.cs_x86_register_fallback32_text')
    feature='.cs_x86_feature_printer_entry'
    def link(exe,archive,object_file=None,script=None):
        extra=[] if object_file is None else [object_file]
        options=[] if script is None else ['-Wl,-T,'+str(script)]
        sp.run(['clang++',w/'driver.o',*extra,archive,ice_lib,*flags,*options,'-o',exe],check=True)
        return inspect(exe)
    normal=link(w/'order-native',lib)
    member=w/leaf
    member.write_bytes(sp.check_output(['ar','p',lib,leaf]))
    def ordering(layout):
        sections=layout['sections']
        start=sections['.text'][0]+sections['.text'][1]
        end=sections['.fini'][0]
        names=sorted((v[0],k) for k,v in sections.items() if start<=v[0]<end)
        assert names and all(k.startswith('.cs_') for _,k in names)
        return [k for _,k in names]
    baseline_order=ordering(baseline)
    default_order=ordering(normal)
    assert set(default_order)==set(baseline_order)|{feature}
    assert [key for key in default_order if key!=feature]==baseline_order
    pinned_order=baseline_order+[feature]
    def script(name,order):
        out=w/(name+'.ld')
        rows=[f'  {key} : {{ KEEP(*({key})) }}' if key==feature else f'  {key} : {{ *({key}) }}' for key in order]
        out.write_text(chr(10).join(['SECTIONS {', *rows, '} INSERT AFTER .text;', '']))
        return out
    unshifted=script('unshifted',pinned_order)
    shifted=script('shifted',default_order)
    layouts={'base':baseline,'native':normal}
    layouts['placed']=link(w/'order-placed',lib,script=unshifted)
    layouts['displaced']=link(w/'order-displaced',w/'baseline.a',object_file=member,script=shifted)
    # A live, identically compiled leaf in the displaced baseline is never called.
    # It keeps the loadable data sizes of both 28-byte-offset controls comparable.
    images={}
    for label,layout in layouts.items():
        sections=layout['sections']
        offsets={k:sections[k][0]-baseline['sections'][k][0] for k in protected}
        assert all(sections[k][1]==baseline['sections'][k][1] for k in protected)
        expected=28 if label in ('native','displaced') else 0
        assert set(offsets.values())=={expected},(label,offsets,sections)
        protected_symbols={n:v for n,v in layout['symbols'].items() if n.split('/')[0] in protected}
        for n,vals in protected_symbols.items():
            assert [(a-expected,b) for a,b in vals]==[tuple(x) for x in baseline['symbols'][n]],(label,n)
        source_order=ordering(layout)
        if label in ('native','displaced'):
            assert source_order==default_order
        elif label=='placed':
            assert source_order==pinned_order
        # The default .text lays out the same-sized original functions. Record all other differences.
        drift={k:(baseline['symbols'][k],v) for k,v in layout['symbols'].items() if k in baseline['symbols'] and baseline['symbols'][k]!=v}
        images[label]=dict(file=layout['sha'],sections={k:sections[k] for k in protected},leaf=sections.get(feature),offsets=offsets,
                           relocated=len(drift),order=source_order,protected_symbols=protected_symbols)
    save('placements',images)
    best='placed'
    if best:
        stages=['base','native','placed','displaced']
        for stage,source in [('base',w/'runner'),('native',w/'order-native'),('placed',w/'order-placed'),('displaced',w/'order-displaced')]:
            for suffix in ('','-copy'):
                shutil.copyfile(source,w/('score-'+stage+suffix))
        from fixed_program import FixedProgram
        timing=FixedProgram(w,'score',save)
        aff=['setarch',platform.machine(),'-R']
        os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
        results={}
        for engine in ('private','capstone'):
          for fixture in ('putty-32-0.85','jpeg-avx2-i386','libssl3t64-i386','openssl-ifma','libmvec-amd64'):
            for mode in (0,1,2):
                key=engine+'/'+fixture+'/'+str(mode)
                _,raw,idx,bits=cases[fixture+'/'+str(mode)]
                def visit(tag,n):
                    return list(map(int,get(*aff,timing.select(tag),engine,str(mode),str(n),raw,idx,bits).split()))
                tags=[s+c for s in stages for c in ('','-copy')]
                once=[visit(tag,1) for tag in tags]
                assert len({tuple(row[2:]) for row in once})==1
                reps=max(1,math.ceil(5e6/min(z[0] for z in once)))
                expected=visit('base',reps)[2:]
                rng=random.Random('public formatter physical order '+key)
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
    save('complete',dict(complete=True,isa=platform.machine(),tree=spec['entry']['tree'],base=baseline['sha'],selected=best,variants=len(layouts)))

