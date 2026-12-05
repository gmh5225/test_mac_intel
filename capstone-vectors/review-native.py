from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');spec=rd(p/'source.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={}
for h in (p/'native').iterdir():
    s=rd(h/'complete.json');v=rd(h/'profile.json');cl=rd(h/'cleanup.json')
    assert s['complete'] and s['source']==spec and len(s['domains'])==21 and len(v)==105 and cl['removed']
    rows={}
    for k,q in v.items():
        name,mode,tag=k.split('/');rows.setdefault(name+'/'+mode,{})[tag]=q['per_record']
    assert all(set(q)==set(spec) for q in rows.values())
    hosts[h.name]=dict(per_record=rows,domains=s['domains'],inputs=s['inputs'],cleanup=cl,assembly={t:rd(h/('assembly-'+t+'.json')) for t in spec},profiles=v)
assert len(hosts)==2
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=spec,hosts=hosts),indent=2)+chr(10))
