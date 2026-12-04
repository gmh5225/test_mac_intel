from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');src=rd(p/'source.json');ref=rd(p/'placement-reference.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
def cmp(b,a,c):
    bands=[]
    for x in ('','-copy'):
        for y in ('','-copy'):
            for i in (0,1):
                z=sorted(row[a+x][i]/row[c+y][i] for row in b)
                assert len(z)==21
                bands.append((z[4],statistics.median(z),z[-5]))
    return dict(percent=round(100*(statistics.median(v[1] for v in bands)-1),3),direction=int(all(v[0]>1 for v in bands))-int(all(v[2]<1 for v in bands)))
hosts={};rows={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');cl=rd(h/'cleanup.json');loc=rd(h/'placement.json');obs=rd(h/'native-placement.json')
    assert q['complete'] and q['source']==src and q['images']==ref['images'] and cl['removed'] and set(obs)==set(ref['cases'])
    assert loc['relocations']>0 and loc['padding']==1024 and all(loc['matching_addresses'].values()) and loc['changed_members']==['RISCVDisassembler.c.o']
    fixed=rd(h/'fixed-path-att.json')['verified']
    assert all(fixed[t]==fixed[t+'-copy'] for t in ('base','entry','records'))
    hosts[h.name]=dict(cleanup=cl,placement=loc)
    for k,v in obs.items():
        b=v['blocks'];rows.setdefault(k,{})[h.name]={name:cmp(b,a,c) for name,a,c in [('release/raw','base','entry'),('raw/restored','entry','records'),('release/restored','base','records')]}
assert len(hosts)==2
a,b=hosts.values();assert a['placement']==b['placement']
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=r,source=src,hosts=hosts,timing=rows),indent=2)+'\n')
