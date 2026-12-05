from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};raw={};costs={}
def compare(data,a,b):
    med=[];sense=[]
    for left in ('','-copy'):
        for right in ('','-copy'):
            for i in (0,1):
                vs=sorted(100*(x[a+left][i]/x[b+right][i]-1) for x in data);assert len(vs)==19
                med.append(statistics.median(vs));sense.append(1 if vs[4]>0 else -1 if vs[-5]<0 else 0)
    return dict(rate=round(statistics.median(med),3),direction=sense[0] if len(set(sense))==1 else 0)
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');tim=rd(h/'timings.json');assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed'] and q['samples']==rd(p/'pe-inputs.json') and len(tim)==q['rows']==24
    assert len(q['layout'])==8 and all(x['redirected_calls']=={'X86_writeAttPackedMemory32':1} for x in q['layout'].values())
    hosts[h.name]=dict(q,cleanup=rd(h/'cleanup.json'))
    if (h/'profiles.json').is_file():
        info=rd(h/'profiles.json');assert len(info)==5 and q['isa'] not in costs;costs[q['isa']]=info
    for k,z in tim.items():
        pairs=[('base','early'),('base','records'),('early','records'),('early_off','early'),('records_off','records'),('base','early_off'),('base','records_off')]
        if k.startswith('att/'):pairs.append(('iced','records'))
        for a,b in pairs:raw.setdefault(a+'/'+b,{}).setdefault(k,{})[h.name]=compare(z['blocks'],a,b)
assert len(hosts)==4 and set(costs)=={'aarch64','x86_64'}
result={}
for isa in costs:
    hn=[n for n,h in hosts.items() if h['isa']==isa];assert len(hn)==2
    for k,rr in raw.items():
        rows={}
        for name,vs in rr.items():
            signs={vs[n]['direction'] for n in hn};rows[name]=dict(direction=next(iter(signs)) if len(signs)==1 else 0,percent=sorted(vs[n]['rate'] for n in hn))
        result.setdefault(isa,{})[k]=dict(rows=rows,gains=[n for n,v in rows.items() if v['direction']==1],losses={n:v['percent'] for n,v in rows.items() if v['direction']==-1})
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,costs=costs,results=result),indent=2)+'\n')
