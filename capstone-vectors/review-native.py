from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
prior=None;hosts={};summary={}
for h in sorted((p/'native').iterdir()):
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and q['modules']==6 and rd(h/'cleanup.json')['removed']
    by={t:rd(h/('counts-'+t+'.json')) for t in s};assert prior is None or by==prior;prior=by
    hosts[h.name]=dict(images=q['images'],cleanup=rd(h/'cleanup.json'))
assert len(hosts)==2
for key in by['entry']:
    if not key.endswith('/1'):continue
    res={}
    for tag in s:
        q=by[tag][key];assert q==by[tag][key[:-1]+'2'];hist=q['histogram'];res[tag]=dict(total=q['total'],full=sum(v[1] for v in hist.values()),top=sorted(([k,v[1],v[2]] for k,v in hist.items() if v[1]),key=lambda z:-z[1])[:30])
    summary[key[:-2]]=res
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,modules=summary),indent=2)+'\n')
