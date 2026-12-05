from pathlib import Path
from collections import Counter
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};previous=None
for h in sorted((p/'native').iterdir()):
    c=rd(h/'complete.json');assert c['complete'] and c['source']==s and c['modules']==11 and rd(h/'cleanup.json')['removed']
    by={k:rd(h/('counts-'+k+'.json')) for k in s};assert previous is None or previous==by;previous=by;hosts[h.name]=dict(images=c['images'],cleanup=rd(h/'cleanup.json'))
assert len(hosts)==2
keys={k:set(v) for k,v in by.items()};assert all(x==keys['base'] and len(x)==22 for x in keys.values())
totals={};classes={};modes={}
for tag,rows in by.items():
    hist=Counter();modes[tag]={}
    for k,z in rows.items():
        if not k.endswith('/1'):continue
        both=rows[k[:-1]+'2'];assert z['histogram']==both['histogram'] and z['total']==both['total']
        hist.update({key:rec[1] for key,rec in z['histogram'].items()});modes[tag][k[:-2]]=sum(rec[1] for rec in z['histogram'].values())
    totals[tag]=sum(hist.values());classes[tag]=hist
assert totals['entry']==56086 and totals['base']==59825
deltas={right:dict(classes[left]-classes[right]) for left,right in [('entry','bare'),('bare','segment')]}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,totals=totals,converted=deltas,modules=modes),indent=2)+'\n')
