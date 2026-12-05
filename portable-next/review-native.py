from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
data={};counts={'flags':0}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');cl=rd(h/'cleanup.json');assert q['source']==s and q['complete'] and cl['removed']
    rows=q['results'];assert set(rows)=={'base','candidate'}
    assert set(rows['base'])==set(rows['candidate'])==({'solo-static','solo-shared','mixed-static','mixed-shared'} if 'ubuntu' in h.name else {'solo-static','solo-shared','mixed-static'})
    for shape,out in rows['candidate'].items():
        for key in counts:counts[key]+=bool(out[key]);assert out[key]==rows['base'][shape][key]
        assert out['records']==rows['base'][shape]['records'] and out['records'][3]==82240 and min(out['records'])>0
    data[h.name]=dict(q,cleanup=cl)
assert len(data)==8 and counts=={'flags':2}
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=r,source=s,hosts=data,active=counts),indent=2)+'\n')
