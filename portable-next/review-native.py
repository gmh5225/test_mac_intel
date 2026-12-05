from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());src=rd(p/'variants.json');run=rd(p/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==src and rd(h/'cleanup.json')['removed']
    hosts[h.name]={k:dict(hardware=z['hardware'],tests=len(z['tests']),failures=z['failed'],skips=[t for t,s in z['tests'].items() if s=='skipped']) for k,z in q['stages'].items()}
assert len(hosts)==3
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=src,hosts=hosts),indent=2)+'\n')

