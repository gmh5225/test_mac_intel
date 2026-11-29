from pathlib import Path
import json
r=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(r/'native-run.json');q=rd(r/'source.json')
assert run['conclusion']=='success'and run['head_sha']==(r/'native-revision.txt').read_text().strip()
hosts={}
for h in (r/'native').iterdir():
 j=rd(h/'complete.json');cl=rd(h/'cleanup.json');sc=rd(h/'scope.json');hashes=rd(h/'copy-object-hashes.json')
 assert j['source']==q and cl['removed']and j['complete'] and j['rows']['base']==j['rows']['fixed'] and sc['equal']
 for k,ref in sc['reference'].items():assert hashes['fixed'][k]==hashes[ref][k]
 for tag in j['rows']:assert '100% tests passed' in (h/(tag+'-ctest.txt')).read_text()
 if j['active_rows']:
  assert j['active_rows']['base']==j['active_rows']['canonical']==j['active_rows']['fixed']and j['rows']['base']==j['rows']['canonical']
  for tag in j['rows']:assert '100% tests passed' in (h/(tag+'-static-ctest.txt')).read_text()
 hosts[h.name]=dict(profile=j['profile'],units=j['units'],active=bool(j['active_rows']),scope=sc,enabled=sc['enabled'],cleanup=cl,records=j['rows']['fixed'])
assert len(hosts)==19 and sum(v['active']for v in hosts.values())==2 and sum(v['enabled']for v in hosts.values())==1
out=dict(complete=True,run=run,source=q,hosts=hosts,profiles=len(hosts))
for name in ('decision','native-review','portability'):(r/(name+'.json')).write_text(json.dumps(out,indent=2)+'\n')

