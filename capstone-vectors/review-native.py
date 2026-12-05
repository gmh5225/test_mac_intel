from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');run=rd(p/'native-run.json');assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
def compare(blocks,a,b):
    med=[];ds=[]
    for aa in ('','-copy'):
        for bb in ('','-copy'):
            for i in (0,1):
                v=sorted(100*(z[a+aa][i]/z[b+bb][i]-1) for z in blocks);assert len(v)==17
                med.append(statistics.median(v));ds.append(1 if v[3]>0 else -1 if v[-4]<0 else 0)
    return dict(percent=round(statistics.median(med),3),direction=ds[0] if len(set(ds))==1 else 0)
hosts={};cmp={}
for h in sorted((p/'native').iterdir()):
    q=rd(h/'complete.json');clean=rd(h/'cleanup.json');samples=rd(h/'timings.json')
    assert q['complete'] and q['source']==s and clean['removed'] and q['cases']==len(samples)==36 and len(rd(h/'pe32-panels.json'))==4
    domains={t:rd(h/('domain-'+t+'.json')) for t in s};assert all(x['comparisons']==6021125 for x in domains.values())
    hosts[h.name]=dict(images=q['images'],layouts={t:rd(h/('loaded-'+t+'.json')) for t in s},boundary_ranges=rd(h/'spans.json'),domains=domains,cleanup=clean)
    admissions={t:rd(h/('admissions-'+t+'.json')) for t in s};assert all(len(v)==4 for v in admissions.values())
    hosts[h.name]['displacement_counts']=admissions
    for case,row in samples.items():
        for engine in ('private','capstone'):
            pairs=[(a+'/'+b,a+'/'+engine,b+'/'+engine) for a,b in [('base','entry'),('entry','records'),('base','records')]]
            if case.startswith('score/'):pairs.extend([(t+'/fast',t+'/fast',t+'/'+engine) for t in s])
            for phase,a,b in pairs:
                cmp.setdefault(phase,{}).setdefault(engine+'/'+case,{})[h.name]=compare(row['blocks'],a,b)
assert len(hosts)==2 and len({json.dumps(z['images'],sort_keys=True) for z in hosts.values()})==1
repeat={q:{t:sorted(k for k,vs in v.items() if all(h['direction']==sign for h in vs.values())) for t,sign in [('gains',1),('losses',-1)]} for q,v in cmp.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,overall_goal_complete=False,source=s,hosts=hosts,comparisons=cmp,repeated=repeat),indent=2)+'\n')
