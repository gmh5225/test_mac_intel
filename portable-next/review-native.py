from pathlib import Path
import json
r=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());q=rd(r/'scoped-text.json');run=rd(r/'native-run.json')
assert run['head_sha']==(r/'native-revision.txt').read_text().strip()and run['conclusion']=='success'
hosts={}
for h in (r/'native').iterdir():
 done=rd(h/'complete.json');cs=rd(h/'profiles.json');cl=rd(h/'cleanup.json')
 assert done['source']==q and done['complete']and done['profiles']==len(cs)==6 and cl['removed']
 assert all(z['equal_object'] for k,z in cs.items())and all('100% tests passed'in t['tests']for z in cs.values()for t in z['variants'].values())
 hosts[h.name]=dict(compiler_profile=done['compiler_profile'],host=done['host'],native=done['native'],profiles={k:dict(active=z['active'],equal_object=z['equal_object'],native=z['variants']['scoped']['native'])for k,z in cs.items()},cleanup=cl)
assert len(hosts)==7
out=dict(complete=True,run=run,source=q,profiles=42,hosts=hosts)
for k in ('portability','native-review','decision'):(r/(k+'.json')).write_text(json.dumps(out,indent=2)+'\n')

