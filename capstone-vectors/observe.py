"""Sample post-warmup PCs in the same released executable for every route."""
from bisect import bisect_right
from collections import Counter
from pathlib import Path
import hashlib,math,os,random,re,subprocess as sp

def measure_all(r,w,cases,save):
    exe=w/'runner';preload=w/'sample.so';dump=w/'addresses.txt'
    call=lambda *args,**kw:sp.check_output(args,text=True,**kw)
    call('cc','-std=c11','-O2','-shared','-fPIC',r/'sample.c','-ldl','-o',preload)
    smoke=(r/'smoke.c').read_text().replace('i < 1000000;', 'i < 30000000;');(w/'smoke.c').write_text(smoke)
    call('cc','-std=c11','-O2','-fno-builtin-clock',w/'smoke.c','-o',w/'smoke')
    prefix=['setarch',os.uname().machine,'-R']
    def sample(args,period):
        env=dict(os.environ,LD_PRELOAD=str(preload),ND_IP_PERIOD_US=str(period),ND_IP_LOG=str(dump))
        output=call(*prefix,*args,env=env);ips=[(int(row.split()[0],16),row.split()[1],int(row.split()[2],16),int(row.split()[3],16))for row in dump.read_text().splitlines()]
        dump.unlink();return output,ips
    _,off=sample([w/'smoke','0'],997);_,on=sample([w/'smoke','1'],997)
    assert not off and any(z[1]=='smoke'for z in on),[off,on]
    save('active-window',dict(inactive=len(off),active=len(on),library_sha256=hashlib.sha256(preload.read_bytes()).hexdigest()))
    starts=[];symbols={}
    for ln in call('nm','-Sn','--defined-only',exe).splitlines():
        parts=ln.split(maxsplit=3)
        if len(parts)!=4 or parts[2]not in ('t','T','w','W','i','I'):continue
        address=int(parts[0],16);size=int(parts[1],16)
        if size and (address not in symbols or size>symbols[address][1]):symbols[address]=(parts[3],size)
    starts=sorted(symbols)
    def lookup(ip,module):
        if module!='runner':return '['+module+']'
        k=bisect_right(starts,ip)-1
        if k<0:return '[runner:unknown]'
        start=starts[k];name,size=symbols[start]
        return name+'@'+hex(start) if ip<start+size else '[runner:unknown]'
    # Only a return PC immediately after an actual direct call to a named
    # PLT routine in this executable qualifies. Unknown frames remain unknown.
    edges={};driver_sites=[]
    proc=sp.Popen(['objdump','-dw',exe],text=True,stdout=sp.PIPE)
    with proc.stdout as listing:
        for ln in listing:
            m=re.match(r'^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2,8}\s+)+)\s*(?:callq?|bl)\s+[0-9a-fx]+\s+<([^>]+)@plt>',ln)
            if not m:continue
            start=int(m[1],16);end=start+sum(len(z)//2 for z in m[2].split())
            edges[end]=(m[3],lookup(start,'runner'))
            if m[3]=='strlen' and edges[end][1].startswith('_ZZ4main'):driver_sites.append([hex(start),hex(end)])
    assert proc.wait()==0 and any(v[0]=='strlen' for v in edges.values())
    save('caller-proof',dict(n=len(edges),strlen_sites=[(hex(k),v[1])for k,v in edges.items()if v[0]=='strlen']))
    import json
    offsets=w/'offsets.c'
    offsets.write_text('#include <capstone/capstone.h>\n#include <stddef.h>\n#include <stdio.h>\nint main(void){printf("%zu %zu\\n",offsetof(cs_insn,mnemonic),offsetof(cs_insn,op_str));return 0;}\n')
    call('cc','-I',r.parent/'source/include',offsets,'-o',w/'offsets')
    fields=dict(zip(('mnemonic','op_str'),map(int,call(w/'offsets').split())))
    assert fields['mnemonic']<fields['op_str'] and len(driver_sites)>=4
    arm=os.uname().machine=='aarch64'
    cfg=dict(sites=driver_sites,fields=fields,arg='x0' if arm else 'rdi',ret='x0' if arm else 'rax')
    config_file=w/'probe-config.json';out=w/'field-rows.json';config_file.write_text(json.dumps(cfg))
    probe_file=w/'field-probe.bin';probe_spans=w/'field-spans.tsv'
    probe_file.write_bytes(bytes.fromhex('90 89 d8 b8 07 00 00 00 90 c3'));probe_spans.write_text('0 10 4096\n')
    tagged={};nonfield=set();runs={}
    for route in ('capstone','private'):
        for mode in (1,2):
            res=call('gdb','-nx','-q','-batch','-x',r/'field-probe.py','--args',exe,route,str(mode),'1',probe_file,probe_spans,'32',env=dict(os.environ,FIELD_PROBE_INPUT=str(config_file),FIELD_PROBE_OUTPUT=str(out)),stderr=sp.STDOUT)
            assert out.exists(),res[-3500:]
            values=json.loads(out.read_text());out.unlink()
            assert values['allocation_count']==1 and sorted({k for vs in values['calls'].values() for k in vs})==['mnemonic','op_str'],values
            for pc,vs in values['calls'].items():
                assert len(vs)==1 and set(vs)=={tagged.setdefault(pc,next(iter(vs)))}
            nonfield.update(values['other']);runs[route+'/'+str(mode)]=values
    mapping={k:v for k,v in tagged.items() if k not in nonfield}
    assert set(mapping.values())==set(fields)
    save('field-probes',dict(fields=fields,sites=driver_sites,mapping=mapping,pilots=runs,program_sha256=hashlib.sha256(exe.read_bytes()).hexdigest()))
    rows={};seen=Counter();profiles={};periods=(997,1999,1399)
    for name,case in cases.items():
        mode,blob,spans,bits=case
        if not mode:continue
        def args(tag,n):return [exe,tag,str(mode),str(n),blob,spans,str(bits)]
        tags=['capstone','private','fast']
        one={tag:list(map(int,call(*prefix,*args(tag,1)).split())) for tag in tags}
        assert all(v[2:5]==one['private'][2:5] for v in one.values())
        reps={tag:max(1,math.ceil(850000000/max(1,v[0]))) for tag,v in one.items()}
        sig={tag:list(map(int,call(*prefix,*args(tag,reps[tag])).split()))[2:] for tag in tags}
        traces={tag:[] for tag in tags};observed={tag:Counter()for tag in tags}
        for trial,period in enumerate(periods):
            order=tags.copy();random.Random(name+'/'+str(trial)).shuffle(order)
            for tag in order:
                text,ips=sample(args(tag,reps[tag]),period);assert list(map(int,text.split()))[2:]==sig[tag]
                count=Counter(lookup(ip,module)for ip,module,ret,rel in ips);assert sum(count.values())==len(ips)>0
                native=Counter(ip for ip,module,ret,rel in ips if module=='runner')
                libc=[(ret,rel) for ip,module,ret,rel in ips if module=='libc.so.6']
                actual=Counter(' / '.join(edges[ret]) if ret in edges else '[unresolved]' for ret,rel in libc)
                offsets=Counter(hex(rel)for ret,rel in libc)
                field_counts=Counter(mapping.get(hex(ret),'unresolved') for ret,rel in libc if ret in edges and edges[ret][0]=='strlen' and edges[ret][1].startswith('_ZZ4main'))
                per_site=Counter(hex(ret) for ret,rel in libc if ret in edges and edges[ret][0]=='strlen' and edges[ret][1].startswith('_ZZ4main'))
                assert sum(field_counts.values())==sum(per_site.values())
                traces[tag].append(dict(period_us=period,samples=len(ips),functions=dict(count.most_common()),libc=len(libc),callers=dict(actual.most_common()),offsets=offsets.most_common(20),field_counts=field_counts,strlen_per_site=per_site))
                observed[tag].update(native);seen.update(native)
        profiles[name]={tag:dict(observed[tag].most_common(60)) for tag in tags}
        rows[name]=dict(reps=reps,checks=sig,attempts=sum(one['private'][2:4]),per_run=traces);save('sampled-functions',rows)
    assert len(rows)==12
    # Disassemble from symbol boundaries, then select actual instructions at sampled addresses.
    top={ip for table in profiles.values() for pcs in table.values() for ip in pcs}
    annotated={};unknown=set(top)
    proc=sp.Popen(['objdump','-dw','--no-show-raw-insn',exe],text=True,stdout=sp.PIPE)
    with proc.stdout as stream:
        for ln in stream:
            match=re.match(r'^\s*([0-9a-f]+):\s+(\S.*)',ln)
            if match:
                ip=int(match[1],16)
                if ip in top:
                    annotated[hex(ip)]=dict(symbol=lookup(ip,'runner'),instruction=match[2].strip(),hits=seen[ip]);unknown.discard(ip)
    assert proc.wait()==0 and annotated
    save('sampled-instructions',dict(hot={k:{t:{hex(a):c for a,c in pcs.items()} for t,pcs in m.items()}for k,m in profiles.items()},code=annotated,unmapped=sorted(map(hex,unknown))))

