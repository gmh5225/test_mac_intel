from pathlib import Path
import json
r=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());q=rd(r/'source.json');run=rd(r/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(r/'native-revision.txt').read_text().strip()
hosts={}
for h in (r/'native').iterdir():
    cl=rd(h/'cleanup.json');j=rd(h/'complete.json');proof=rd(h/'patch-input.json')
    assert cl['removed'] and j['complete'] and j['source']==q and j['rows']['base']==j['rows']['fixed']==j['rows']['canonical']
    assert proof['blob_sha256']==q['sha256'] and proof['parent']==q['parent']
    assert all('100% tests passed' in (h/(t+'-ctest.txt')).read_text() for t in ('base','canonical','fixed'))
    assert set(j['rows']['fixed'])=={t+'/'+driver for t in ('static','shared')for driver in ('branches','secondary')}
    if j['profile']=='clang':
        assert set(j['active_rows']['base'])=={'branches','secondary'} and len(j['active_rows'])==3 and j['active_rows']['base']==j['active_rows']['fixed']==j['active_rows']['canonical'] and all('100% tests passed' in (h/(t+'-static-ctest.txt')).read_text() for t in ('base','canonical','fixed'))
    hosts[h.name]=dict(profile=j['profile'],tests=j['units'],observations=j['rows']['fixed'],cleanup=cl,active=j['active_rows'])
    scope=rd(h/'copy-scope.json');hashes=rd(h/'copy-object-hashes.json')
    assert scope['equal'] and hashes['fixed']==hashes[scope['reference']]
    hosts[h.name]['scope']=scope
assert len(hosts)==19
result=dict(complete=True,hosts=hosts,run=run,source=q)
for f in ('decision','native-review','portability'):(r/(f+'.json')).write_text(json.dumps(result,indent=2)+'\n')
