from pathlib import Path
import json
p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
run=rd(p/'native-run.json');src=rd(p/'source.json');reference=rd(p/'matched.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={}
for h in (p/'native').iterdir():
    end=rd(h/'complete.json');clean=rd(h/'cleanup.json');rows=rd(h/'format-owners.json')
    assert end['complete'] and end['source']==src and clean['removed'] and len(rows)==15
    for t,img in end['images'].items():assert all(v==reference['images'][t][k] for k,v in img.items())
    hosts[h.name]=dict(cleanup=clean,rows=rows)
assert len(hosts)==2
left,right=hosts.values();assert left['rows']==right['rows']
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,source=src,run=run,hosts=hosts,
    measured_program=reference['images']['entry']['api']),indent=2)+'\n')
