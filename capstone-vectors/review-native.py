from pathlib import Path
from collections import Counter
import json
p=Path(__file__).resolve().parent;d=lambda n:next(p.parent.glob(f'round{n}-*'));rd=lambda f:json.loads(f.read_bytes())
r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
ref=rd(d(6818)/'decision.json')['observations'];prev=rd(d(6819)/'decision.json')['summaries']
hosts={};reference=None
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');cols=rd(h/'counts.json')
    assert q['complete'] and q['keys']==len(cols)==14 and rd(h/'cleanup.json')['removed']
    for name,row in cols.items():
        forms=row['forms'];control=ref[name]
        assert row['summary'][:2]==[control['accepted'],control['invalid']]
        assert sum(v[0] for v in forms.values())==control['full_decode']
        byname=Counter()
        for key,(n,offset,ip,raw) in forms.items():
            assert int(raw,16)>=0 and n>0 and offset>=0 and ip>=0
            byname[key.split('/')[0]]+=n
        earlier=prev[name[:-1]+'0']['full_mnemonics']
        assert dict(byname)==earlier,(name,byname,earlier)
    assert reference is None or reference==cols
    reference=cols;hosts[h.name]=q['archives']
assert len(hosts)==2
rows={k:dict(sorted(v['forms'].items(),key=lambda it:-it[1][0])) for k,v in reference.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=r,source=rd(p/'source.json')['base'],hosts=hosts,shapes=rows),indent=2)+'\n')

