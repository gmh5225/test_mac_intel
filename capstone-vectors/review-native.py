from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');assert r['conclusion']=='success'
hosts={};tab={}
for h in sorted((p/'native').iterdir()):
    q=rd(h/'complete.json');cl=rd(h/'cleanup.json');tim=rd(h/'timings.json');maps=rd(h/'layouts.json');assert cl['removed'] and q['source']==s and q['workloads']==len(tim)==6 and q['complete']
    hosts[h.name]=dict(q,cleanup=cl,placement={k:z['symbols'] for k,z in maps.items()})
    for k,z in tim.items():
        for l,t in [('register_after','register_before'),('scalar_after','scalar_before'),('memory_after','scalar_after'),('integer_after','integer_before')]:
            med=[];dir=[]
            for a in ('','-copy'):
                for b in ('','-copy'):
                    for clock in (0,1):
                        q1=sorted(100*(i[l+a][clock]/i[t+b][clock]-1) for i in z['blocks']);assert len(q1)==23;med.append(statistics.median(q1));dir.append(1 if q1[5]>0 else -1 if q1[-6]<0 else 0)
            tab.setdefault(l+'/'+t,{}).setdefault(k,{})[h.name]=dict(percent=round(statistics.median(med),3),direction=dir[0] if len(set(dir))==1 else 0)
assert len(hosts)==2 and len({json.dumps(v['placement'],sort_keys=True) for v in hosts.values()})==1
repeat={k:{label:[n for n,row in z.items() if all(v['direction']==sg for v in row.values())] for label,sg in [('gains',1),('losses',-1)]} for k,z in tab.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,comparisons=tab,repeated=repeat),indent=2)+'\n')
