from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
def compare(b,a,c):
    vals=[];sg=[]
    for old in ('','-copy'):
        for new in ('','-copy'):
            for i in (0,1):
                v=sorted(100*(x[a+old][i]/x[c+new][i]-1) for x in b);assert len(v)==15
                vals.append(statistics.median(v));sg.append(1 if v[3]>0 else -1 if v[-4]<0 else 0)
    return dict(percent=round(statistics.median(vals),3),direction=sg[0] if len(set(sg))==1 else 0)
hosts={};cmp={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and q['workloads']==12 and rd(h/'cleanup.json')['removed']
    gas=rd(h/'gas.json');assert gas['iced']==q['iced'] and gas['sample']
    initial=rd(h/'gas-control.json');final=rd(h/'gas-control-after.json')
    assert all(initial[k]==v for k,v in final.items()) and initial['archive']==gas['library']
    hosts[h.name]=dict(q,gas=gas,frozen=initial,cleanup=rd(h/'cleanup.json'))
    eq=rd(h/'records.json');assert len(eq)==7 and eq['domain']['attempts']>1000000 and all(q['hits']>0 for q in eq.values())
    hosts[h.name]['equivalence']=eq
    hosts[h.name]['misses']={f.stem[7:]:rd(f) for f in h.glob('misses-*.json')};assert len(hosts[h.name]['misses'])==6
    for key,row in rd(h/'timings.json').items():
        for a,b in [('entry/capstone','records/capstone'),('base/capstone','entry/capstone'),('base/capstone','records/capstone'),('base/iced','base/capstone'),('entry/iced','entry/capstone'),('records/iced','records/capstone'),('base/iced','entry/iced'),('entry/iced','records/iced'),('base/iced','records/iced'),('base/linked','entry/linked'),('entry/linked','records/linked'),('base/linked','records/linked'),('base/iced','base/linked'),('entry/iced','entry/linked'),('records/iced','records/linked')]:
            cmp.setdefault(a+'->'+b,{}).setdefault(key,{})[h.name]=compare(row['blocks'],a,b)
assert len(hosts)==4 and len({v['gas']['adapter'] for v in hosts.values()})==1
repeated={k:{lab:[n for n,v in rows.items() if all(z['direction']==sign for z in v.values())] for lab,sign in [('gains',1),('losses',-1)]} for k,rows in cmp.items()}
def byarch(arch):
    select={h for h in hosts if ('-arm-' in h)==(arch=='aarch64')}
    assert len(select)==2,select
    return {k:{lab:[name for name,per in rows.items() if all(per[h]['direction']==sign for h in select)] for lab,sign in [('gains',1),('losses',-1)]} for k,rows in cmp.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,comparisons=cmp,repeated=repeated,per_isa={a:byarch(a) for a in ("x86_64","aarch64")}),indent=2)+chr(10))
