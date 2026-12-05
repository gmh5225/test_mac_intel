from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());m=rd(p/'source.json');r=rd(p/'native-run.json');refs=rd(p/'reference-records.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};configs=fixed=active=direct=0
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==m and rd(h/'cleanup.json')['removed'];ident=q['host']+'/'+q['profile'];rows=q['results']['records'];assert set(q['results'])=={'fixed','typed','records'}
    for tag,table in q['results'].items():
        assert table.keys()==refs[ident].keys()
        for k,v in table.items():
            assert all(v[c]==refs[ident][k][c] for c in ('records',))
            assert v['numeric']==rows[k]['numeric']
            assert v['mixed']==rows[k]['mixed'] and v['flags']==rows[k]['flags'] and v['storage']==rows[k]['storage']
            assert not v['scan'] and bool(v['direct'])==(tag=='fixed' and bool(v['numeric']))
    for k,v in rows.items():
        assert bool(q['results']['fixed'][k]['direct'])==bool(v['numeric'])
        direct+=int(bool(q['results']['fixed'][k]['direct']));fixed+=int('fixed' in v['records']);active+=int(bool(v['numeric']));configs+=1
    hosts[ident]=q['results']
assert len(hosts)==8 and configs==31 and active==2 and fixed>15 and direct==2
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=m,run=r,configurations=configs,fixed_configurations=fixed,active_record_configurations=direct,hosts=hosts),indent=2)+'\n')

