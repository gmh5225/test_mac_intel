from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');v=rd(p/'variants.json');hosts={}
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==v and rd(h/'cleanup.json')['removed']
    out=q['units'];assert out['prior-test']['code']==out['detail_option']['code']==0,(h.name,out)
    if q['profile']=='full':assert out['shared-handle-control']['code']!=0 and 'cache mismatch for arch' in out['shared-handle-control']['stderr'],(h.name,out)
    hosts[q['host']+'/'+q['profile']]=dict(archive=q['archive'],units=out,cleanup=rd(h/'cleanup.json'))
assert len(hosts)==4
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=v,hosts=hosts),indent=2)+'\n')

