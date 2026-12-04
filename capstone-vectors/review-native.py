from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};first=None
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');counts=rd(h/'vex3-census.json');mutation=rd(h/'mutation.json')
    assert q['complete'] and q['source']==s and q['corpora']==len(counts)==13 and rd(h/'cleanup.json')['removed']
    edges=q['edges'];assert edges['entry']==edges['records'] and edges['entry'][0]==8388608
    assert mutation['code']==3 and 'VEX mismatch' in mutation['observation']
    evidence={'counts':counts,'edges':edges,'mutation':mutation}
    assert first is None or first==evidence
    first=evidence;hosts[h.name]=q['images']
assert len(hosts)==2
report=dict(complete=True,source=s,run=r,hosts=hosts,overall_goal_complete=False,**first)
(p/'decision.json').write_text(json.dumps(report,indent=2)+'\n')

