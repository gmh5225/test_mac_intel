"""Map Callgrind data writes to instruction addresses in the original Release ELF."""
from bisect import bisect_right
from collections import Counter, defaultdict
from pathlib import Path
import hashlib, json, os, platform, re, subprocess as sp
from elftools.elf.elffile import ELFFile

def layout(runner):
    with runner.open('rb') as stream:
        elf=ELFFile(stream)
        bias=min(s['p_vaddr']-s['p_offset'] for s in elf.iter_segments() if s['p_type']=='PT_LOAD')
        symbols=sorted((s['st_value'],s['st_size'],s.name) for s in elf.get_section_by_name('.symtab').iter_symbols()
                       if s['st_info']['type']=='STT_FUNC' and s['st_size'] and isinstance(s['st_shndx'],int))
    starts=[s[0] for s in symbols]
    def symbol(pc):
        idx=bisect_right(starts,pc)-1
        if idx<0:return None
        a,size,name=symbols[idx]
        return (name,a) if pc<a+size else None
    instructions={}
    dis=sp.check_output(['objdump','-d','--no-show-raw-insn',runner],text=True)
    for line in dis.splitlines():
        match=re.match(r'^\s*([0-9a-f]+):\s+(\S.*)',line)
        if match:instructions[int(match[1],16)]=match[2].strip()
    return bias,symbol,instructions

def parse(profile,path):
    cells=Counter();votes=Counter();other=Counter();edge=False;obj='';name='';total=None
    with profile.open() as stream:
        for raw in stream:
            line=raw.rstrip()
            if line.startswith('positions:'):assert line.split()[1:]==['instr']
            elif line.startswith('events:'):event=line.split()[1:].index('Dw')+1
            elif line.startswith('ob='):obj=line[3:]
            elif line.startswith('fn='):name=line[3:].split("'")[0]
            elif line.startswith(('calls=','jump=','jcnd=')):edge=True
            elif line.startswith('totals:'):total=int(line.split()[event])
            elif line and line[0].isdigit():
                if edge:edge=False;continue
                f=line.split()
                if len(f)<=event:continue
                pc=int(f[0],0);dw=int(f[event])
                if not dw:continue
                if obj==str(path):
                    cells[pc]+=dw
                    if name in ('cs_disasm_iter','cs_decode_full_insn','X86_getInstruction','readModRM','decodeInstructionFull','iced_run'):
                        votes[(pc,name)]+=dw
                else:other[Path(obj).name or 'unknown']+=dw
    assert total==sum(cells.values())+sum(other.values()) and total>0
    return total,cells,votes,other

def classify(ins,host):
    op=ins.split(None,1)[0]
    if host=='x86_64':
        if op.startswith('push'):return 'push'
        if op in ('call','callq'):return 'call'
        if '%rsp' in ins or '%esp' in ins:return 'stack-pointer'
        if '%rbp' in ins or '%ebp' in ins:return 'frame-register'
    else:
        if re.search(r'\[sp(?:,|\])',ins):return 'stack-pointer'
        if re.search(r'\[x29(?:,|\])',ins):return 'frame-register'
    return 'other-address'

def collect(r,w,src,build,lib,iced,flags,save,manifest,cases,e):
    host=platform.machine();runner=w/'runner';bias,symbol,ins=layout(runner)
    assert hashlib.sha256(lib.read_bytes()).hexdigest()==e['archive']
    assert hashlib.sha256(runner.read_bytes()).hexdigest()==e['score_program']
    so=w/'epoch.so';sp.run(['clang','-std=c11','-O2','-fPIC','-shared',r/'epoch.c','-ldl','-o',so],check=True)
    path=w/'writes.profile';out={}
    for sample in ('openssl-ifma','jpeg-avx2-i386'):
        for mode in (1,2):
            _,f,idx,bits=cases[sample+'/'+str(mode)]
            for engine in ('capstone','private','fast'):
                key=f'{sample}/{mode}/{engine}'
                epochs=[]
                for n in (1,2):
                    args=[runner,engine,str(mode),str(n),f,idx,bits]
                    native=list(map(int,sp.check_output(args,text=True).split()))[2:]
                    cmd=['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(path),*args]
                    result=sp.run(cmd,env=dict(os.environ,LD_PRELOAD=str(so)),capture_output=True,text=True,timeout=160)
                    if result.returncode or result.stderr.count('decoder-profile-edges=2')!=1:raise RuntimeError(result.stderr[-2500:])
                    assert list(map(int,result.stdout.split()))[2:]==native
                    dump=path.with_suffix('.profile.1');epochs.append((native,*parse(dump,runner)));dump.unlink();path.unlink()
                (one,t1,c1,v1,o1),(two,t2,c2,v2,o2)=epochs
                assert two[0]==2*one[0] and abs((t2-t1)/t1-1)<.02
                def anchored(offset):
                    return sum(count for (pc,name),count in v2.items() if symbol(pc+offset) and symbol(pc+offset)[0]==name)
                offsets={delta:anchored(delta) for delta in {0,bias}}
                delta=max(offsets,key=offsets.get)
                assert offsets[delta]>0 and (len(offsets)==1 or offsets[delta]>4*min(offsets.values())),(key,offsets)
                totals=Counter();members=defaultdict(Counter);sites=defaultdict(Counter);unmapped=Counter()
                for raw in c2.keys()|c1.keys():
                    count=c2[raw]-c1[raw]
                    if not count:continue
                    pc=raw+delta;s=symbol(pc)
                    if not s or pc not in ins:
                        unmapped[hex(pc)]+=count;continue
                    name,first=s;kind=classify(ins[pc],host)
                    totals[kind]+=count;members[name][kind]+=count;sites[name][(pc-first,ins[pc])]+=count
                assert sum(c2.values())-sum(c1.values())==sum(totals.values())+sum(unmapped.values())
                by_fn={}
                for name,counts in sorted(members.items(),key=lambda p:-sum(p[1].values()))[:30]:
                    by_fn[name]=dict(counts=dict(counts),sites=[[off,op,n] for (off,op),n in sites[name].most_common(12)])
                rest={name:o2[name]-o1[name] for name in o2.keys()|o1.keys()}
                assert sum(totals.values())+sum(unmapped.values())+sum(rest.values())==t2-t1
                out[key]=dict(records=one[0],checks=one,delta_dw=t2-t1,counts=dict(totals),unmapped=sum(unmapped.values()),external=rest,symbols=by_fn,votes=offsets,bias=delta)
                save('sites',out)
    assert len(out)==12
    save('complete',dict(complete=True,host=host,image=e,source=manifest,rows=len(out)))

