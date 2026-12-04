from pathlib import Path
import json
p=Path(__file__).resolve().parent
def rd(f):return json.loads(f.read_bytes())
run=rd(p/'native-run.json');assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
source=rd(p/'source.json');images=rd(p/'matched.json');hosts={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');clean=rd(h/'cleanup.json');v=rd(h/'operand-costs.json')
    assert q['complete'] and q['images']==images and q['source']==source and clean['removed'] and len(v)==12
    for tag in ('base','entry','records'):
        for stem,api,name,mode,accepted in [('score','capstone','cpython-pe32',2,972169),('score','private','cpython-pe32',2,972169),('score','private','seabios16',1,8709),('att','private','openssl-ifma',1,3277)]:
            prefix=f'{stem}/{api}/{name}/{mode}/';z=v[prefix+tag]
            assert z['binary']==images[tag][stem] and z['oracle']==v[prefix+'base']['oracle'] and z['oracle'][0][0]==accepted
    hosts[h.name]=dict(rows=v,cleanup=clean)
assert len(hosts)==2
a,b=hosts.values()
for k,z in a['rows'].items():
    w=b['rows'][k];assert z['oracle']==w['oracle'] and all(z['totals'][e]==w['totals'][e] for e in ('Ir','Dr','Dw','Bc','Bi')),(k,z['totals'],w['totals'])
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,overall_goal_complete=False,source=source,images=images,hosts=hosts),indent=2)+'\n')
