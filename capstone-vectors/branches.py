import collections,re,subprocess as sp
def index(binary):
    # The consumer is ET_EXEC, independent of ASLR. Check functions and instructions at the recorded addresses.
    names={'X86_reg_access','tryOutput32','writeFixed32Detail','writeMemory32','X86_disasmIter32','iced_run'}
    result={};cur=None
    dis=sp.check_output(['objdump','-d','-C','--no-show-raw-insn',str(binary)],text=True)
    for l in dis.splitlines():
        m=re.match(r'^([0-9a-f]+) <(.+)>:$',l)
        if m:
            name=m[2];cur=name if name in names or 'InstructionInfoFactory>::create' in name or 'Decoder>::decode_out_ptr' in name else None
            if cur:result[cur]={'start':int(m[1],16),'assembly':{}}
        elif cur:
            m=re.match(r'\s*([0-9a-f]+):\s+(.+)$',l)
            if m:result[cur]['assembly'][int(m[1],16)]=m[2].strip()
    assert {'X86_reg_access','tryOutput32','writeMemory32','iced_run'}<=set(result),list(result)
    return result
def rank(lines,events,functions):
    names={'X86_reg_access','tryOutput32','writeFixed32Detail','writeMemory32','X86_disasmIter32','iced_run'}
    idx=[events.index(n)for n in ('Ir','Bc','Bcm','Bi','Bim')];obs=collections.defaultdict(dict);fn=None;arc=False
    assert 'positions: instr' in [l.strip()for l in lines]
    for l in lines:
        if l.startswith('fn='):
            raw=l[3:];fn=raw if raw in names else None;arc=False
        elif l.startswith(('calls=','jump=','jcnd=')):arc=True
        elif l and l[0].isdigit():
            if fn and not arc:
                cols=l.split();addr=int(cols[0],0);cost=list(map(int,cols[1:]));cost+=[0]*(len(events)-len(cost))
                dest=obs[fn].setdefault(addr,[0]*len(idx))
                for i,field in enumerate(idx):dest[i]+=cost[field]
            arc=False
    result={}
    for fn,raw in obs.items():
        if fn not in functions:continue
        a=functions[fn];ops=a['assembly'];keys=sorted(ops)
        # Different Valgrind builds display link-time or image-relative addresses.
        candidates={0,0x400000,a['start']-min(raw)}
        off=max(sorted(candidates),key=lambda off:sum(v[0] for addr,v in raw.items() if addr+off in ops))
        matched=sum(v[0] for addr,v in raw.items()if addr+off in ops);total=sum(v[0]for v in raw.values())
        assert matched==total,(fn,off,matched,total,a['start'],min(raw))
        sites=[]
        for addr,vals in sorted(raw.items(),key=lambda row:row[1][2]+row[1][4],reverse=True)[:20]:
            pc=addr+off
            if pc not in ops or not(vals[2]or vals[4]):continue
            i=keys.index(pc);context=[[k-a['start'],ops[k]]for k in keys[max(0,i-2):i+2]]
            sites.append(dict(offset=pc-a['start'],assembly=ops[pc],counts=vals,context=context))
        result[fn]=dict(start=a['start'],offset_correction=off,exclusive=[sum(v[i]for v in raw.values())for i in range(5)],hot=sites)
    return result

