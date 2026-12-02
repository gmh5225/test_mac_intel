"""Attribute retired instructions to the release executable and identify the callers that actually request string lengths."""
from bisect import bisect_right
from collections import Counter
from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib
import json
import os
import platform
import re
import shlex
import shutil
import subprocess as sp

owners=('tryOutput32','tryOutput64','X86_disasmIter32','X86_disasmIterText','X86_reg_access','X86_printFeatureExtension')
def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def executables(path,alloc=False):
    with path.open('rb') as stream:
        elf=ELFFile(stream)
        limit=2 if alloc else 4
        return {sec.name:(sec['sh_addr'],sec['sh_size'],hashlib.sha256(sec.data()).hexdigest())
                for sec in elf.iter_sections() if sec['sh_flags']&limit and sec['sh_size'] and sec['sh_type']!='SHT_NOBITS'}

def symbols(path):
    with path.open('rb') as stream:
        elf=ELFFile(stream)
        return {s.name:(int(s['st_value']),int(s['st_size'])) for s in elf.get_section_by_name('.symtab').iter_symbols()
                if s['st_info']['type']=='STT_FUNC' and s['st_size'] and isinstance(s['st_shndx'],int)}

def sidecar(w,src,build,lib,ice_lib,flags,exe):
    archive=w/'line-lib.a'
    shutil.copyfile(lib,archive)
    database=json.loads((build/'compile_commands.json').read_bytes())
    selected={}
    names=('X86Vex32Output.c','X86Sse64Output.c','X86Mapping.c')
    for name in names:
        rows=[e for e in database if Path(e['file']).name==name]
        assert len(rows)==1,(name,len(rows))
        e=rows[0]
        args=e.get('arguments') or shlex.split(e['command'])
        where=args.index('-o')+1
        original=Path(e['directory'])/args[where]
        assert original.name==name+'.o'
        new=w/original.name
        args[where]=str(new)
        args.append('-gline-tables-only')
        sp.run(args,cwd=e['directory'],check=True)
        old_sections=executables(original,True)
        new_sections=executables(new,True)
        equal=old_sections==new_sections
        selected[name]=dict(allocated_sections_equal=equal,original=digest(original),debug_sha=digest(new),
                            differences=[k for k in old_sections.keys()|new_sections.keys() if old_sections.get(k)!=new_sections.get(k)])
        if equal:
            sp.run(['ar','rD',archive,new],check=True)
    output=w/'line-program'
    sp.run(['clang++',w/'driver.o',archive,ice_lib,*flags,'-o',output],check=True)
    equal=executables(output)==executables(exe)
    reference=symbols(exe)
    assert all(k in reference for k in owners)
    return (output if equal else exe),dict(updated=selected,all_executable_sections_equal=equal,
                                             symbols={k:reference[k] for k in owners})

def parse(path,program,focus):
    weights=Counter()
    names=Counter()
    positions={}
    object_name=''
    function=''
    pending=''
    bias=None
    total=None
    for line in path.read_text().splitlines():
        if line.startswith('positions:'):
            columns=line.split()[1:]
            positions={s:i for i,s in enumerate(columns)}
            assert positions=={'instr':0},positions
        elif line.startswith('events:'):
            events=line.split()[1:]
            ir=events.index('Ir')
        elif line.startswith('ob='):
            object_name=line[3:]
        elif line.startswith('fn='):
            function=line[3:].split("'")[0]
        elif line.startswith(('calls=','jump=','jcnd=')):
            pending=line.split('=')[0]
        elif line and line[0].isdigit():
            fields=line.split()
            event=int(fields[1+ir]) if len(fields)>1+ir else 0
            if not pending and event and Path(object_name).name==program.name:
                pc=int(fields[0],0)
                weights[pc]+=event
                if function in focus:
                    names[function]+=event
                    # ELF relative addresses and loader-adjusted PCs are both supported.
                    if bias is None:
                        start,length=focus[function]
                        if start<=pc<start+length:
                            bias=0
            pending=''
        elif line.startswith('totals:'):
            total=int(line.split()[1+ir])
    assert not pending and weights and total and names,(program,positions,object_name,len(weights),names)
    return weights,names,bias,total

def attribute(samples,syms,loader_bias):
    # Choose only a mapping actually supported by the captured symbol intervals.
    values=[]
    for bias in sorted({0,loader_bias}):
        rows={}
        hits=0
        for name in owners:
            addr,length=syms[name]
            tagged={p-bias:n for p,n in samples.items() if addr<=p-bias<addr+length and n>0}
            rows[name]=tagged
            hits+=sum(tagged.values())
        values.append((hits,bias,rows))
    best=max(values,key=lambda t:t[0])
    assert best[0]>0 and (len(values)==1 or sorted(v[0] for v in values)[0]<best[0])
    return best[1],best[2]

def string_sites(w,root,src,lib,ice_lib,flags,cases,exe):
    wrapped=w/'string-sites'
    sp.run(['clang','-std=c11','-O2','-c',root/'sites.c','-o',w/'sites.o'],check=True)
    sp.run(['clang++','-no-pie',w/'driver.o',w/'sites.o','-Wl,--wrap=strlen',lib,ice_lib,*flags,'-o',wrapped],check=True)
    table=symbols(wrapped)
    order=sorted((v[0],v[0]+v[1],k) for k,v in table.items())
    starts=[z[0] for z in order]
    result={}
    for fixture in ('putty-32-0.85','openssl-ifma','libmvec-amd64'):
        for mode in (1,2):
            key=fixture+'/'+str(mode)
            _,raw,ix,bits=cases[key]
            for api in ('private','capstone','fast'):
                epochs=[]
                for rep in (1,2):
                    args=[api,str(mode),str(rep),raw,ix,bits]
                    answer=sp.check_output([exe,*args],text=True).split()[2:]
                    cp=sp.run([wrapped,*args],text=True,capture_output=True,check=True)
                    assert cp.stdout.split()[2:]==answer
                    hist=Counter()
                    for l in cp.stderr.splitlines():
                        m=re.fullmatch(r'strlen-site ([0-9a-fA-F]+) ([0-9]+)',l)
                        assert m,l
                        pc=int(m[1],16)-1
                        i=bisect_right(starts,pc)-1
                        assert 0<=i and pc<order[i][1],(hex(pc),order[i])
                        hist[order[i][2]+'+'+hex(pc-order[i][0])]+=int(m[2])
                    epochs.append(hist)
                diff=(epochs[1]-epochs[0])
                assert all(epochs[1][k]>=n for k,n in epochs[0].items())
                result[api+'/'+key]=dict(records=int(answer[0])//2,sites=dict(diff.most_common()),calls=sum(diff.values()))
    return result

def collect(root,w,src,build,lib,ice_lib,flags,save,cases):
    exe=w/'runner'
    isa=platform.machine()
    expected=json.loads((root/'program-hashes.json').read_bytes())[isa]['base']
    assert digest(exe)==expected
    deb,proof=sidecar(w,src,build,lib,ice_lib,flags,exe)
    save('sidecar',proof)
    syms=symbols(exe)
    focus={k:syms[k] for k in owners}
    save('strlen-sites',string_sites(w,root,src,lib,ice_lib,flags,cases,exe))
    # Record the load bias of the PHDR for this run and use the exact baseline timing boundaries.
    source=(root/'epoch.c').read_text()
    source+='''
#include <link.h>
#include <inttypes.h>
static int capture_main(struct dl_phdr_info *info, size_t size, void *arg)
{
    (void)size; (void)arg;
    if (!info->dlpi_name || !*info->dlpi_name)
        fprintf(stderr, "main-load-bias=%jx\\n", (uintmax_t)info->dlpi_addr);
    return 0;
}
__attribute__((constructor)) static void discover_main(void) { dl_iterate_phdr(capture_main,NULL); }
'''
    epoch=w/'line-epoch.c'
    epoch.write_text(source)
    so=w/'line-epoch.so'
    sp.run(['clang','-D_GNU_SOURCE','-std=c11','-O2','-shared','-fPIC',epoch,'-ldl','-o',so],check=True)
    rows={}
    for fixture in ('openssl-ifma','libmvec-amd64','putty-32-0.85'):
        for mode in (1,2):
            key=fixture+'/'+str(mode)
            _,raw,ix,bits=cases[key]
            for api in ('private','capstone'):
                epochs=[]
                audit=[]
                interpretations=[]
                for reps in (1,2):
                    args=[api,str(mode),str(reps),raw,ix,bits]
                    truth=sp.check_output([exe,*args],text=True).split()[2:]
                    pf=w/'line.cost'
                    cp=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no',
                               '--compress-pos=no','--callgrind-out-file='+str(pf),exe,*args],capture_output=True,text=True,
                              env=dict(os.environ,LD_PRELOAD=str(so)),timeout=470)
                    assert cp.returncode==0 and cp.stdout.split()[2:]==truth and 'decoder-profile-edges=2' in cp.stderr,cp.stderr[-1200:]
                    biases=re.findall(r'^main-load-bias=([0-9a-f]+)$',cp.stderr,re.M)
                    assert biases,cp.stderr[-1200:]
                    weights,names,_,total=parse(pf.with_suffix('.cost.1'),exe,focus)
                    bias,owned=attribute(weights,syms,int(biases[-1],16))
                    epochs.append(owned)
                    interpretations.append(dict(address_bias=bias,program_instructions=sum(weights.values()),total_ir=total,reported_functions=dict(names)))
                    audit.append(truth)
                    pf.unlink();pf.with_suffix('.cost.1').unlink()
                n=int(audit[0][0])
                assert int(audit[1][0])==2*n
                detailed={}
                for name in owners:
                    a,b=(s[name] for s in epochs)
                    delta=Counter({pc:b.get(pc,0)-a.get(pc,0) for pc in a.keys()|b.keys()})
                    if not delta:continue
                    pcs=sorted(delta)
                    ls=sp.check_output(['addr2line','-e',deb,*map(hex,pcs)],text=True).splitlines()
                    assert len(ls)==len(pcs)
                    lines=Counter()
                    for pc,entry in zip(pcs,ls):
                        place=Path(entry).name.split(' (discriminator')[0]
                        if place.startswith('??:'):place=name+'+'+hex(pc-syms[name][0])
                        lines[place]+=delta[pc]
                    detailed[name]=dict(ir=sum(delta.values()),lines=dict(lines.most_common()),instructions={hex(pc-syms[name][0]):delta[pc] for pc in pcs if delta[pc]})
                rows[api+'/'+key]=dict(records=n,epochs=interpretations,functions=detailed,output=audit[0])
                save('line-costs',rows)
    assert len(rows)==12
    save('complete',dict(complete=True,isa=isa,program=expected,rows=len(rows),release=False))

