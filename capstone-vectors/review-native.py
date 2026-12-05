from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());d=lambda n:next(p.parent.glob(f'round{n}-*'));run=rd(p/'native-run.json');s=rd(p/'source.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};data={};frozen=rd(p/'pe-inputs.json');ident=rd(d(7261)/'decision.json')
def add(name,key,h,blocks,a,b):
    signs=[];med=[]
    for left in ('','-copy'):
        for right in ('','-copy'):
            for i in (0,1):
                rates=sorted(100*(row[a+left][i]/row[b+right][i]-1) for row in blocks);assert len(rates)==19
                signs.append(1 if rates[4]>0 else -1 if rates[-5]<0 else 0);med.append(statistics.median(rates))
    data.setdefault(name,{}).setdefault(key,{})[h]=dict(sign=signs[0] if len(set(signs))==1 else 0,median=round(statistics.median(med),3))
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and q['inputs']==frozen and rd(h/'cleanup.json')['removed']
    assert rd(h/'domain-results.json')==rd(p/'domains.json') and rd(h/'riscv-domain.json')['records']==[11352864,2812704,6405120]
    ar={k:rd(h/('archive-'+k+'.json')) for k in s};assert all(ar[k]['archive']==digest for k,digest in rd(p/'expected-archives.json')[q['isa']].items())
    counts={k:rd(h/('probe-'+k+'.json')) for k in s}
    for a,b in [('base','entry'),('entry','records')]:
        before,after=ar[a]['objects'],ar[b]['objects']
        assert before.keys()<=after.keys()
        diff={k for k in after if before.get(k)!=after[k]}
        want={'X86I386PackedMemory.c.o'} if q['isa']=='x86_64' else set()
        if want and a=='base':want.add('X86MemoryFallback32.c.o')
        assert diff==want,(q['isa'],a,b,diff,want)
        if not want:assert ar[a]==ar[b]
        first,last=counts[a]['census'],counts[b]['census'];assert len(first)==len(last)==16
        for k,v in first.items():
            small=k.startswith('libjpeg-pe32-sse2/')
            assert v['signature']==last[k]['signature'] and v['total']==last[k]['total']
            eligible=q['isa']=='x86_64' and '/intel/private/' in k
            expected=((1546 if small else 3) if a=='base' else (215 if small else 16)) if eligible else 0
            assert v['full']-last[k]['full']==expected,(k,a,b,v['full'],last[k]['full'],expected)
    q['public_generic']={k:{row:t['full'] for row,t in v['census'].items() if '/capstone/' in row and row.endswith('/1')} for k,v in counts.items()}
    records=rd(h/'records.json');boundary=rd(h/'boundaries.json');assert all(records[k]==records['base'] and boundary[k]==boundary['base'] for k in s)
    hosts[h.name]=dict(q,cleanup=rd(h/'cleanup.json'),archives={k:v['archive'] for k,v in ar.items()})
    times=rd(h/'held-out-timings.json');assert len(times)==25
    for key,row in times.items():
        _,syntax,mode=key.split('/')
        pairs=[('base','entry'),('entry','records'),('base','records')]
        for api in ('capstone','private'):
            for a,b in pairs:add(a+'/'+b+'/'+api,key,h.name,row['blocks'],a+'/'+api,b+'/'+api)
            for ref in (['iced','fast'] if syntax=='intel' and mode!='0' else ['iced']):
                for stage in ('entry','records'):
                    add(ref+'/'+stage+'/'+api,key,h.name,row['blocks'],ref,stage+'/'+api)
    tt=rd(h/'public-timings.json');assert len(tt)==39
    for k,t in tt.items():
        for a,b in [('base','entry'),('entry','records'),('base','records')]:add(a+'/'+b+'/control',k,h.name,t['blocks'],a,b)
out={}
for isa in ('x86_64','aarch64'):
    hh=[n for n,v in hosts.items() if v['isa']==isa];assert len(hh)==2
    for pair,rows in data.items():
        rr={}
        for key,vs in rows.items():
            values=[vs[n] for n in hh];dirs={v['sign'] for v in values};rr[key]=dict(direction=dirs.pop() if len(dirs)==1 else 0,percent=sorted(v['median'] for v in values))
        out.setdefault(isa,{})[pair]=dict(rows=rr,gains=[k for k,v in rr.items() if v['direction']==1],losses={k:v['percent'] for k,v in rr.items() if v['direction']==-1})
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=s,hosts=hosts,results=out),indent=2)+'\n')

