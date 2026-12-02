"""Measure source locations with a matched debug ELF and retain sufficient coordinates to validate every attributed instruction."""
from collections import Counter, defaultdict
from pathlib import Path
from bisect import bisect_right
import json
import os
import platform
import re
import subprocess as sp
from lines import digest,sidecar,symbols,owners
from elftools.elf.elffile import ELFFile

def parse(path,exe,bias,syms,loads):
    table=sorted((a,a+s,n) for n,(a,s) in syms.items() if n in owners)
    starts=[row[0] for row in table]
    data=defaultdict(Counter)
    byname=defaultdict(Counter)
    files=defaultdict(Counter)
    named_places=defaultdict(Counter)
    ob=''
    fn=''
    file=''
    pending=''
    main_aliases=set()
    def owner(x):
        i=bisect_right(starts,x)-1
        return table[i][2] if i>=0 and x<table[i][1] else ''
    for l in path.read_text().splitlines():
        if l.startswith('positions:'):
            pos=l.split()[1:]
            assert pos==['instr','line'],pos
        elif l.startswith('events:'):
            idx=l.split()[1:].index('Ir')+2
        elif l.startswith('ob='):
            ob=l[3:]
        elif l.startswith('fn='):
            fn=l[3:].split("'")[0]
        elif l.startswith(('fl=','fi=','fe=')):
            file=l[3:]
        elif l.startswith(('calls=','jump=','jcnd=')):
            pending=l.split('=')[0]
        elif l and l[0].isdigit():
            fields=l.split()
            ir=int(fields[idx]) if len(fields)>idx else 0
            pc=int(fields[0],0)
            if not pending and ir:
                byname[ob][fn]+=ir
                if fn in owners:
                    named_places[fn][(ob,pc)]+=ir
                loc=Path(file).name+':'+fields[1]
                if Path(file).name in ('X86SimpleOutputImpl.h','X86Vex32Output.c','X86Sse64Output.c','X86Mapping.c','utils.h','cs_disasm_internal.h'):
                    files[ob][loc]+=ir
                # Known ELF objects use file-relative addresses. Some mappings
                # outside the main .text section are emitted under an unknown
                # object at a relocated PC. Only accept it in an executable LOAD segment.
                main=Path(ob.strip()).name==exe.name
                source=[]
                if main:
                    for off,virt,size in loads:
                        if off<=pc<off+size:source.append(('file',virt+pc-off))
                    source.append(('main',pc))
                    main_aliases.add(ob)
                if not main and (not ob or '?' in ob or 'unknown' in ob.lower() or fn in owners or ob.endswith(exe.name)):
                    source.append(('unknown-relative',pc))
                if any(virt<=pc-bias<virt+size for off,virt,size in loads):
                    source.append(('relocated',pc-bias))
                for method,addr in source:
                    n=owner(addr)
                    if n:
                        data[(ob,method,n)][addr]+=ir
            pending=''
        elif l.startswith('totals:'):
            total=int(l.split()[1])
    assert total>0 and sum(sum(v.values()) for v in byname.values())==total and not pending
    return data,byname,files,named_places,main_aliases,total

def collect(r,w,src,build,lib,ice_lib,flags,save,cases):
    exe=w/'runner'
    isa=platform.machine()
    expect=json.loads((r/'program-hashes.json').read_bytes())[isa]['base']
    assert digest(exe)==expect
    linked,proof=sidecar(w,src,build,lib,ice_lib,flags,exe)
    assert linked!=exe and proof['all_executable_sections_equal'] and all(v['allocated_sections_equal'] for v in proof['updated'].values())
    with linked.open('rb') as f:
        elf=ELFFile(f)
        loads=[[seg['p_offset'],seg['p_vaddr'],seg['p_filesz']] for seg in elf.iter_segments() if seg['p_type']=='PT_LOAD' and seg['p_flags']&1]
    save('sidecar',dict(**proof,loads=loads))
    syms=symbols(linked)
    ep=w/'epoch-route.c'
    ep.write_text((r/'epoch.c').read_text()+'''
#include <link.h>
#include <inttypes.h>
static int bias(struct dl_phdr_info *i,size_t s,void *d) {
    if (!i->dlpi_name || !*i->dlpi_name) fprintf(stderr,"routing-base=%jx\\n",(uintmax_t)i->dlpi_addr);
    return 0;
}
__attribute__((constructor)) static void bind_image(void) { dl_iterate_phdr(bias,0); }
''')
    so=w/'routing-epoch.so'
    sp.run(['clang','-O2','-std=c11','-shared','-fPIC',ep,'-ldl','-o',so],check=True)
    summary={}
    for fixture in ('putty-32-0.85','openssl-ifma','libmvec-amd64'):
        for mode in (1,2):
            key=fixture+'/'+str(mode)
            _,raw,ix,bits=cases[key]
            epochs=[]
            for reps in (1,2):
                args=['private',str(mode),str(reps),raw,ix,bits]
                truth=sp.check_output([exe,*args],text=True).split()[2:]
                assert sp.check_output([linked,*args],text=True).split()[2:]==truth
                pf=w/'coordinate.cost'
                cp=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=yes','--separate-callers=4',
                           '--compress-strings=no','--compress-pos=no','--callgrind-out-file='+str(pf),linked,*args],
                          text=True,capture_output=True,env=dict(os.environ,LD_PRELOAD=str(so)),timeout=450)
                assert cp.returncode==0 and cp.stdout.split()[2:]==truth and 'decoder-profile-edges=2' in cp.stderr,cp.stderr[-1300:]
                base=int(re.findall(r'^routing-base=([a-f0-9]+)$',cp.stderr,re.M)[-1],16)
                a,fn,fl,named,aliases,total=parse(pf.with_suffix('.cost.1'),linked,base,syms,loads)
                def obj(x):return Path(x).name if x else '(none)'
                record=dict(bias=base,records=int(truth[0]),total=total,aliases=list(map(obj,aliases)),
                    by_object={obj(n):sum(row.values()) for n,row in fn.items()},address_methods={},
                    named_coordinates={},named_source_lines={},function_totals={n:{x:v for x,v in q.items() if x in owners} for n,q in fn.items() if any(x in owners for x in q)},
                    top_functions_by_object={obj(o):dict(row.most_common(10)) for o,row in fn.items()},purpose='separate attribution to release functions by ELF addresses, DWARF source lines, and the simulated calling context')
                for n,points in named.items():
                    record['named_coordinates'][n]={'total':sum(points.values()),'hot':[(obj(o),hex(addr),ir) for (o,addr),ir in points.most_common(8)]}
                for o,locations in fl.items():
                    record['named_source_lines'][obj(o)]=dict(locations.most_common(80))
                for (o,method,n),points in a.items():
                    label=obj(o)+'/'+method+'/'+n
                    pcs=sorted(points)
                    labels=sp.check_output(['addr2line','-e',linked,*map(hex,pcs)],text=True).splitlines()
                    assert len(labels)==len(pcs)
                    result=Counter()
                    for pc,loc in zip(pcs,labels):
                        result[Path(loc).name.split(' (discriminator')[0]]+=points[pc]
                    record['address_methods'][label]=dict(ir=sum(points.values()),locations=dict(result),coordinates={hex(pc-syms[n][0]):points[pc] for pc in pcs})
                epochs.append(record)
                pf.unlink();pf.with_suffix('.cost.1').unlink()
            assert epochs[1]['records']==2*epochs[0]['records']
            summary[key]=epochs
            save('route-coordinates',summary)
    save('complete',dict(complete=True,run_cases=len(summary),program=expect,isa=isa))

