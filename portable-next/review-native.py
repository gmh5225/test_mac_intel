from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');assert r['head_sha']==(p/'native-revision.txt').read_text().strip() and r['conclusion']=='success'
hosts={}
for h in (p/'native').iterdir():
    v=rd(h/'complete.json');assert v['complete'] and v['commit']==s['rev'] and rd(h/'cleanup.json')['removed'] and set(v['stats'])==set(s['arches'])
    assert sum(n['cases'] for n in v['stats'].values())==len(s['cases'])==1159
    hosts[v['host']+'/'+v['profile']]=dict(v,cleanup=rd(h/'cleanup.json'))
assert len(hosts)==4
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s['rev'],architectures=23,fixture_cases=1159,hosts=hosts),indent=2)+'\n')
for k,h in hosts.items():print(k,'failures',len(h['failures']),'instructions',sum(r['insns'] for r in h['stats'].values()),'partial',len(h['trailing']))

