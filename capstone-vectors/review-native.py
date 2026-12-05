from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());d=lambda n:next(p.parent.glob(f'round{n}-*'));r=rd(p/'native-run.json');s=rd(p/'source.json');m=rd(p/'pe-inputs.json');j=rd(d(7255)/'decision.json');small=rd(d(7257)/'verification.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};results={}
def compare(blocks,first,last):
    med=[];sense=[]
    for a in ('','-copy'):
        for b in ('','-copy'):
            for i in (0,1):
                rates=sorted(100*(block[first+a][i]/block[last+b][i]-1) for block in blocks);assert len(rates)==19
                med.append(statistics.median(rates));sense.append(1 if rates[4]>0 else -1 if rates[-5]<0 else 0)
    return dict(sign=sense[0] if len(set(sense))==1 else 0,median=round(statistics.median(med),3))
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and q['isa']=='x86_64' and q['inputs']==m and rd(h/'cleanup.json')['removed']
    images={t:rd(h/('archive-'+t+'.json')) for t in s}
    assert {v['archive'] for v in j['hosts'].values() if v['isa']=='x86_64'}=={images['base']['archive']}
    assert {v['simd_archive'] for v in j['hosts'].values() if v['isa']=='x86_64'}=={images['entry']['archive']}
    changed=[n for n in images['entry']['objects'] if images['records']['objects'][n]!=images['entry']['objects'][n]]
    assert sorted(changed)==['X86MemoryFallback32.c.o','X86VectorFallback64.c.o']
    rr=rd(h/'records.json');bd=rd(h/'boundaries.json');assert all(rr[t]==rr['base'] and bd[t]==bd['base'] for t in s)
    assert rd(h/'packed-domain.json')==small['packed_domain'] and rd(h/'riscv-domain.json')['records']==[11352864,2812704,6405120]
    hits=rd(h/'hits.json')['records'];assert all(z[2]==small['activity'][k.split('/')[0]][1] for k,z in hits.items())
    hosts[h.name]=dict(q,archive={t:v['archive'] for t,v in images.items()},hits=hits,changed=changed,cleanup=rd(h/'cleanup.json'))
    tt=rd(h/'held-out-timings.json');assert len(tt)==25
    for k,t in tt.items():
        _,syntax,mode=k.split('/');pairs=[(a+'/'+e,b+'/'+e) for a,b in [('base','entry'),('entry','records'),('base','records')] for e in ('capstone','private')]
        pairs +=[(ref,'records/'+e) for ref in (['iced','fast'] if syntax=='intel' and mode!='0' else ['iced']) for e in ('capstone','private')]
        for a,b in pairs:results.setdefault(a+' -> '+b,{}).setdefault(k,{})[h.name]=compare(t['blocks'],a,b)
    controls=rd(h/'public-timings.json');assert len(controls)==39
    for k,t in controls.items():
        for a,b in [('base','entry'),('entry','records'),('base','records')]:results.setdefault(a+' -> '+b,{}).setdefault(k,{})[h.name]=compare(t['blocks'],a,b)
assert len(hosts)==2
summary={}
for pair,rows in results.items():
    rr={}
    for key,v in rows.items():
        assert v.keys()==hosts.keys()
        signs={x['sign'] for x in v.values()};rr[key]=dict(direction=next(iter(signs)) if len(signs)==1 else 0,percent=sorted(x['median'] for x in v.values()))
    summary[pair]=dict(gains=[k for k,v in rr.items() if v['direction']==1],losses={k:v['percent'] for k,v in rr.items() if v['direction']==-1},rows=rr)
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,results=summary),indent=2)+'\n')
