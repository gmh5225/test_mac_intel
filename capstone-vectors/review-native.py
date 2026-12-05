from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');s=rd(p/'source.json');known=rd(p/'qualified-images.json');hosts={}
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');isa=q['isa'];im=q['images'];assert q['complete'] and q['source']==s and set(im)==set(s)
    assert all(q['regression'].values()) and len(q['regression'])==6 and all(row==rd(p/'transition-oracle.json') for row in q['transitions'].values())
    for t,k in [('amd_byte','byte' if isa=='x86_64' else 'base'),('amd_typed','typed' if isa=='x86_64' else 'base'),('native','byte' if isa=='x86_64' else 'typed')]:assert im[t]==im[k] and im[k]['archive']==known[isa][k]
    assert rd(h/'cleanup.json')['removed'];hosts[isa]=dict(q,cleanup=rd(h/'cleanup.json'))
assert set(hosts)=={'x86_64','aarch64'}
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=s,run=r,hosts=hosts),indent=2)+'\n')
