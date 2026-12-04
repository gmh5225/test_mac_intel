from pathlib import Path
import json
p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
run=rd(p/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
ref=rd(p/'matched.json');source=rd(p/'source.json');hosts={}
for h in (p/'native').iterdir():
    end=rd(h/'complete.json');clean=rd(h/'cleanup.json');rows=rd(h/'link-costs.json');inputs=rd(h/'inputs.json')
    assert len(rows)==24 and len(inputs)==7 and clean['removed'] and end['complete'] and end['source']==source
    assert all(v==ref['inputs'][k] for k,v in inputs.items())
    for t,img in end['images'].items():assert all(k in ('api','archive') and v==ref['images'][t][k] for k,v in img.items())
    for k,v in rows.items():
        name,mode,tag=k.split('/');assert v['accepted']>0 and v['oracles']==rows[f'{name}/{mode}/base']['oracles']
    hosts[h.name]=dict(rows=rows,images=end['images'],cleanup=clean)
assert len(hosts)==2
a,b=hosts.values()
for k,v in a['rows'].items():
    other=b['rows'][k];assert v['oracles']==other['oracles']
    assert all(v['totals'][ev]==other['totals'][ev] for ev in ('Ir','Dr','Dw','Bi','Bc'))
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=run,source=source,hosts=hosts),indent=2)+'\n')
