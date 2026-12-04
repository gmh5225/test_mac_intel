"""Map calls, branches and stores in already timed production machine code."""
from collections import Counter,defaultdict
from pathlib import Path
import bisect,re,subprocess as sp
from elftools.elf.elffile import ELFFile

fields=('Ir','Dr','Dw','Bc','Bcm','Bi','Bim')
families=('strlen','memset','memcpy','memmove','strnlen','bzero','stringObserver')
def function_group(name):
    if name.startswith(('X86_disasmIter','X86_reg_access','X86_writeMemoryOutput','writeVexBaseMemory','X86_decodeOutputMiss','tryOutput','cs_regs_access','cs_decode_full_insn','iced_run','main::$_','(anonymous namespace)::main','main::','text_observer')):return True
    return any(x in name for x in ('FastFormatter','fast_fmt','SpecializedFormatter','decode_out_ptr','InstructionInfoFactory','detail::','writeVexSibTransferRecord'))
def describe(exe):
    # GNU objdump prints the linked symbol at each instruction, including private/PGO clones.
    by_pc={};symbol='';start=0;cur=None
    with sp.Popen(['objdump','-w','-d','-C','--no-show-raw-insn',exe],stdout=sp.PIPE,text=True) as proc:
        for line in proc.stdout:
            m=re.match(r'^([0-9a-f]+) <(.+)>:$',line.rstrip())
            if m:
                start=int(m[1],16);symbol=m[2];cur=symbol;continue
            if not cur:continue
            m=re.match(r'^\s*([0-9a-f]+):\s+(.+)$',line)
            if m:
                pc=int(m[1],16);by_pc[pc]=(start,symbol,m[2].strip())
        assert proc.wait()==0
    with exe.open('rb') as f:
        a=ELFFile(f)
        is_pie=a['e_type']=='ET_DYN'
    return by_pc,sorted(by_pc),is_pie
def capture(path,exe,code,relocation):
    asm,keys,is_pie=code
    pc_events=defaultdict(Counter);calls=Counter();unknown=Counter();owners=Counter()
    shell=Counter();by=Counter();obj=fn=callee='';arc=None;cols=None
    def locate(raw,fn):
        # Callgrind uses relative symbol addresses for ELF objects and map addresses for unidentified sections.
        candidates=[pc for pc in dict.fromkeys((raw,raw-relocation)) if pc in asm]
        if len(candidates)>1:
            chosen=[pc for pc in candidates if asm[pc][1]==fn or asm[pc][1].startswith(fn+'(')]
            if len(chosen)==1:return chosen[0]
            return None
        return candidates[0] if candidates else None
    for raw in path.open():
        line=raw.rstrip()
        if line.startswith('positions:'):assert line.split()[1:]==['instr']
        elif line.startswith('events:'):
            cols=[line.split()[1:].index(s) for s in fields]
        elif line.startswith('ob='):obj=line[3:]
        elif line.startswith('fn='):fn=line[3:].split("'")[0]
        elif line.startswith('cfn='):callee=line[4:].split("'")[0]
        elif line.startswith('calls='):arc=(callee,int(line[6:].split()[0]))
        elif line.startswith(('jump=','jcnd=')):arc=('',0)
        elif line and line[0].isdigit():
            v=line.split();rawpc=int(v[0],0);counts=[int(n) for n in v[1:]]
            want=(obj==str(exe) or obj=='???')
            pc=locate(rawpc,fn) if want else None
            if arc is not None:
                target,n=arc;arc=None
                if n and any(f in target.lower() for f in families):
                    if pc is not None:calls[pc,target]+=n
                    else:unknown[(Path(obj).name,fn,target)]+=n
                continue
            if not want or not counts:continue
            if pc is None:
                if function_group(fn):by[fn]+=counts[cols[0]]
                continue
            owner=asm[pc][1]
            owners[owner]+=counts[cols[0]]
            if function_group(owner) or function_group(fn):
                z=pc_events[pc]
                for key,col in zip(fields,cols):
                    if col<len(counts):z[key]+=counts[col]
                shell[owner]+=counts[cols[0]]
    assert cols and pc_events and owners and not arc
    return pc_events,calls,unknown,owners,by
def summarize(a,b,code):
    asm,keys,is_pie=code
    pa,ca,ua,oa,ba=a;pb,cb,ub,ob,bb=b
    weights={}
    for pc in pa.keys()|pb.keys():
        v={key:pb[pc][key]-pa[pc][key] for key in fields}
        if v['Ir']>0:weights[pc]=v
    def where(pc):
        origin,fn,ins=asm[pc];i=bisect.bisect_left(keys,pc)
        context=[[hex(k-origin),asm[k][2]] for k in keys[max(0,i-4):i+2] if asm[k][0]==origin]
        return dict(function=fn,offset=hex(pc-origin),instruction=ins,context=context)
    relevant=Counter({k:ob[k]-oa[k] for k in oa.keys()|ob.keys() if ob[k]>oa[k]})
    unresolved={k:bb[k]-ba[k] for k in ba.keys()|bb.keys() if bb[k]>ba[k]}
    aggregate=defaultdict(Counter)
    for pc,v in weights.items():aggregate[asm[pc][1]].update(v)
    top={}
    for k in ('Dw','Bcm','Bim','Ir'):
        pcs=sorted((pc for pc,v in weights.items() if v[k]>0),key=lambda pc:(-weights[pc][k],pc))
        top[k]=[dict(where(pc),events=weights[pc]) for pc in pcs[:32]]
    def differences(left,right):return Counter({k:right[k]-left[k] for k in left.keys()|right.keys() if right[k]>left[k]})
    call_sites=differences(ca,cb);unresolved_calls=differences(ua,ub);by_target=Counter()
    for (pc,f),count in call_sites.items():by_target[f]+=count
    return dict(pie=is_pie,owners=dict(relevant.most_common(36)),mapped_focus=dict(aggregate),unmapped_focus=unresolved,sites=top,
                calls_by_target=dict(by_target),call_sites=[dict(where(pc),callee=f,calls=n) for (pc,f),n in call_sites.most_common(90)],
                unresolved_calls=[dict(object=obj,fn=fn,callee=f,calls=n) for (obj,fn,f),n in unresolved_calls.most_common(24)])

