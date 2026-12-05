from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');v=rd(p/'variants.json');hosts={}
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==v and q['baseline_archive']==q['test_archive'] and rd(h/'cleanup.json')['removed']
    if q['profile']=='full':
        assert q['units']==['detail_option','x86_simple_output'] and 'mismatch at length 8 bytes 66 0f f5 05' in q['negative']['stderr']
    else:
        assert q['units']==['detail_option','x86_diet_feature_details'] and q['negative'] is None
    hosts[q['host']+'/'+q['profile']]=dict(q,cleanup=rd(h/'cleanup.json'))
assert set(hosts)=={a+'/'+p for a in ('x86_64','aarch64') for p in ('full','diet')}
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=v,run=run,hosts=hosts),indent=2)+'\n')

