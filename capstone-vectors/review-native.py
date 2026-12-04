from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());src=rd(p/'source.json');tests=rd(p/'test-revisions.json');expected=next(iter(rd(next(p.parent.glob('round6844-*'))/'decision.json')['hosts'].values()))['images'];run=rd(p/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');clean=rd(h/'cleanup.json')
    assert q['complete'] and q['source']==src and q['images']==expected and clean['removed']
    units={t:rd(h/('unit-'+t+'.json')) for t in src}
    for tag,row in units.items():
        fields={'full','focused'}|({'bank'} if tag!='base' else set())|({'signed'} if tag=='records' else set())
        assert row['tests']==tests[tag] and row['image']==expected[tag] and set(row['checks'])==fields
        for key,v in row['checks'].items():
            assert v['status']==(0 if key in ('full','focused') else 3)
    hosts[h.name]=dict(units=units,cleanup=clean)
assert len(hosts)==2
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=src,test_revisions=tests,images=expected,hosts=hosts,run=run),indent=2)+'\n')
