from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());spec=rd(p/'source.json');r=rd(p/'native-run.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');images=rd(h/'identities.json');records=rd(h/'records.json');clean=rd(h/'cleanup.json');isa=q['isa']
    assert q['complete'] and q['source']==spec and clean['removed'] and set(images)==set(spec)
    assert images['address']==images[q['chosen']] and images['combined']==images['combined_reference' if isa=='x86_64' else 'typed']
    assert len(images['address']['objects'])>100 and q['normal_forms']==12 and all(z==records['base'] for z in records.values())
    assert q['transitions']==rd(p/'transition-oracle.json') and rd(h/'old-cache.json')==rd(p/'cache-oracle.json')
    assert all(images['address'][k]==v for k,v in rd(p/'qualified-images.json')[isa][q['chosen']].items())
    hosts[h.name]=dict(q,cleanup=clean,objects=len(images['address']['objects']))
assert len(hosts)==4 and sum(v['isa']=='aarch64' for v in hosts.values())==2
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=spec,hosts=hosts),indent=2)+'\n')
