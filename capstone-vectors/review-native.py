from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');src=rd(p/'source.json');hosts={}
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
for h in (p/'native').iterdir():
    complete=rd(h/'complete.json');clean=rd(h/'cleanup.json');rows=rd(h/'counts.json');images=rd(h/'layout.json')
    assert clean['removed'] and complete['complete'] and complete['source']==src and complete['images']==rd(p/'matched.json') and len(rows)==len(images)==15
    for k,z in rows.items():
        case,tag=k.split('/')
        assert z['oracle']==rows[case+'/base']['oracle'] and z['oracle'][0][0]>0
        if z['case'].split('-')[0] in ('score','api'):assert images[k]['sha256']==complete['images'][tag][z['case'].split('-')[0]]
        assert images[k]['symbols']['cs_disasm_iter']
    hosts[h.name]=dict(rows=rows,images=images,cleanup=clean)
assert len(hosts)==2
a,b=hosts.values()
for k,row in a['rows'].items():
    assert row['oracle']==b['rows'][k]['oracle'] and a['images'][k]==b['images'][k]
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=run,source=src,hosts=hosts),indent=2)+'\n')
