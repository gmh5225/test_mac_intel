from pathlib import Path
import hashlib
import json
import platform
import subprocess as sp
from firmware_inputs import firmware

def group(r, w, base, build, lib, ice, flags, save, manifest, cases):
    def get(*args):
        return sp.check_output(args, text=True).strip()
    def run(*args):
        sp.run(args,check=True)
    def sha(path):
        return hashlib.sha256(path.read_bytes()).hexdigest()
    def once(text,old,new):
        assert text.count(old)==1,old
        return text.replace(old,new)
    source=json.loads((r/'source.json').read_bytes())['base']
    proven=json.loads((r/'base-images.json').read_bytes())['x86_64']
    assert platform.machine()=='x86_64' and get('git','-C',base,'write-tree')==source['tree']
    exe=w/'score-base'
    run('clang++',w/'driver.o',lib,ice,*flags,'-o',exe)
    assert sha(lib)==proven['archive'] and sha(exe)==proven['score_program']
    def module(name):
        run('clang','-shared','-O2','-fPIC','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/name)
    module('baseline.so')
    before=sha(w/'baseline.so')
    bios,spans,record=firmware(w,{'base':proven})
    previous=json.loads((r/'firmware-reference.json').read_bytes())
    assert all(record[k]==previous[k] for k in ('source','code_sha256','extent_sha256','extents','records'))
    cases['seabios16/0']=(0,bios,spans,'16')
    sites=[
        ('cs.c','generic','/* Keep the full decoder','\t\tMCInst_InitX86(&mci);'),
        ('arch/X86/X86VectorFallback64.c','miss64','/* The fixed-width AMD64 iterator has already tried','\n#ifdef X86_EARLY_INTEL_PRINTER\n\t/* All vector records'),
        ('arch/X86/X86MemoryFallback32.c','miss32','/* The fixed-width iterator delegates uncommon encodings here. */','\t/* All register and memory miss handlers below produce Intel syntax. */')]
    originals={}
    try:
        for path,label,decl,site in sites:
            unit=base/path
            text=originals[unit]=unit.read_text()
            var='counted_'+label
            text=once(text,decl,'static uint64_t '+var+';\nCAPSTONE_EXPORT uint64_t count_'+label+'(void) { return '+var+'; }\n'+decl)
            unit.write_text(once(text,site,'\n\t++'+var+';\n'+site))
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert sha(lib)!=proven['archive']
        module('diagnostic.so')
    finally:
        for unit,text in originals.items(): unit.write_text(text)
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert sha(lib)==proven['archive']
    counter=w/'count-entry'
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'count-entry.cpp','-ldl','-o',counter)
    inputs={};results={}
    for name in ('libmvec-amd64','libssl3t64-amd64','openssl-ifma','jpeg-avx2-i386','putty-32-0.85','seabios16'):
        _,raw,idx,mode=cases[name+'/0']
        assert mode in ('16','32','64')
        inputs[name]=dict(mode=mode,text=sha(raw),spans=sha(idx),extent_count=len(idx.read_text().splitlines()))
        for api in ('private','public'):
            for detail in (0,1):
                paths=['generic']+(['miss'+mode] if mode in ('64','32') else [])
                for route in paths:
                    lines=get(counter,w/'baseline.so',w/'diagnostic.so',raw,idx,mode,str(detail),api,'intel','count_'+route).splitlines()
                    head=lines[0].split('\t');assert head[0]=='TOTAL' and len(head)==5
                    total=list(map(int,head[1:]))
                    forms={}
                    for line in lines[1:]:
                        kind,n,hits,ex=line.split('\t');forms[kind]=[int(n),int(hits),ex]
                    assert sum(v[0] for v in forms.values())==total[0] and sum(v[1] for v in forms.values())==total[2]
                    if name=='seabios16':assert total[0]==8709 and total[1]==0
                    if name=='libmvec-amd64':assert total[0]==25021 and total[1]==0
                    results['/'.join((name,api,str(detail),route))]=dict(total=total,forms=forms)
    assert len(results)==44 and sha(w/'baseline.so')==before
    save('forms',results);save('inputs',inputs)
    save('complete',dict(complete=True,source=source,images=proven,firmware=record,measurements=len(results),cases=len(inputs)))
