from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');s=rd(p/'source.json');old=next(p.parent.glob('round7255-*'))
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip();hosts={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');imgs=rd(h/'identities.json');rec=rd(h/'records.json');clean=rd(h/'cleanup.json');isa=q['isa']
    assert q['complete'] and q['source']==s and clean['removed'] and imgs.keys()==s.keys()
    assert all(set(t['objects'])==set(rd(p/'expected-members.json')[isa]) for t in imgs.values())
    assert imgs['shifts']==imgs['previous_shifts'] and imgs['isolated']==imgs['previous'] and (isa=='x86_64' or all(t==imgs['base'] for t in imgs.values()))
    assert q['normal_forms']==12 and all(t==rec['base'] for t in rec.values()) and q['transitions']==rd(old/'transition-oracle.json') and rd(h/'old-cache.json')==rd(old/'cache-oracle.json')
    hosts[isa]=dict(q,cleanup=clean,objects=len(imgs['base']['objects']))
assert set(hosts)=={'x86_64','aarch64'}
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=s,run=r,hosts=hosts),indent=2)+'\n')
