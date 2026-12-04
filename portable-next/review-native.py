from pathlib import Path
import json
p=Path(__file__).resolve().parent
def read(f):return json.loads(f.read_bytes())
j=read(p/'native-run.json');s=read(p/'source.json')
assert j['conclusion']=='success' and j['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};active=[];configs=0
for h in sorted((p/'native').iterdir()):
    v=read(h/'complete.json');cl=read(h/'cleanup.json')
    assert v['complete'] and v['source']==s and cl['removed']
    base=v['results']['base'];candidate=v['results']['candidate']
    assert base.keys()==candidate.keys()
    for k,z in candidate.items():
        assert z==base[k] and z['records'][0]>70000 and z['vector'][0]>400
        if z['source_units']:active.append(h.name+'/'+k)
        configs+=1
    hosts[h.name]=dict(v,cleanup=cl)
assert len(hosts)==8 and len(active)>0 and configs==31
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=j,source=s,hosts=hosts,configurations=configs,with_source_units=active),indent=2)+'\n')

