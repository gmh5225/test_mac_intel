import collections,re,subprocess as sp
def index(binary):
    # The consumer is ET_EXEC, independent of ASLR. Check functions and instructions at the recorded addresses.
    names={'X86_reg_access','tryOutput32','writeFixed32Detail','writeMemory32','X86_disasmIter32','iced_run'}
    result={};cur=None; addresses={}
    dis=sp.check_output(['objdump','-d','-C','--no-show-raw-insn',str(binary)],text=True)
    for l in dis.splitlines():
        m=re.match(r'^([0-9a-f]+) <(.+)>:$',l)
        if m:
            name=m[2];entry=int(m[1],16);cur=name if name in names or 'InstructionInfoFactory>::create' in name or 'Decoder>::decode_out_ptr' in name else None
            if cur:result.setdefault(cur,{'start':entry,'assembly':{}})
        elif 'name' in locals():
            m=re.match(r'\s*([0-9a-f]+):\s+(.+)$',l)
            if m:
                pc=int(m[1],16);addresses[pc]=(name,entry,m[2].strip())
                if cur:result[cur]['assembly'][pc]=m[2].strip()
    assert {'X86_reg_access','tryOutput32','writeMemory32','iced_run'}<=set(result),list(result)
    return result,addresses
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
    selected,addresses=functions;result={}
    # Calibrate using a public symbol. Local and compiler-cloned function names
    # may denote several instruction ranges in the linked executable.
    anchors=[key for key in ('X86_reg_access','iced_run','X86_disasmIter32') if obs.get(key)]
    if not anchors:return result
    fn=anchors[0];raw=obs[fn];sym=selected[fn]
    corrections={0,0x400000,sym['start']-min(raw)}
    off=max(sorted(corrections),key=lambda off:sum(v[0] for addr,v in raw.items()if addr+off in sym['assembly']))
    # Public names with measurable code must map to decoded instructions in this image.
    assert all(addr+off in addresses for addr,vals in raw.items() if vals[0]),(fn,off,min(raw))
    keys=sorted(addresses)
    import bisect
    for fn,raw in obs.items():
        if fn not in selected:continue
        owners=collections.Counter()
        for addr,vals in raw.items():
            it=addresses.get(addr+off)
            owners[it[0] if it else '<unmapped>']+=vals[0]
        assert not owners.get('<unmapped>'),(fn,off,owners)
        sites=[]
        for addr,vals in sorted(raw.items(),key=lambda row:row[1][2]+row[1][4],reverse=True)[:20]:
            pc=addr+off;owner,origin,asm=addresses[pc]
            if not(vals[2]or vals[4]):continue
            i=bisect.bisect_left(keys,pc);context=[[k-origin,addresses[k][2]]for k in keys[max(0,i-2):i+2] if addresses[k][1]==origin]
            sites.append(dict(owner=owner,address=pc,offset=pc-origin,assembly=asm,counts=vals,context=context))
        result[fn]=dict(offset_correction=off,exclusive=[sum(v[i]for v in raw.values())for i in range(5)],linked_owners=dict(owners),hot=sites)
    return result

