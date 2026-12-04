from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());m=rd(p/'source.json');r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};configs=0;fixed=0
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==m and rd(h/'cleanup.json')['removed']
    by=q['results'];assert by.keys()=={'base','entry','records'} and all({k:v['records'] for k,v in z.items()}=={k:v['records'] for k,v in by['base'].items()} for z in by.values())
    for name,z in by['base'].items():
        assert set(z['records'])==({'public','fixed'} if '-static' in name else {'public'})
        if '-static' in name:fixed+=1
        assert all(v[0]>0 and v[4]>0 and (v[1]>0 or q['profile']=='reduced') for v in z['records'].values())
        configs+=1
    if q['profile']=='clang' and q['host']=='x86_64':
        expected=rd(p/'generator-reference.json')
        generated={tag:rd(h/('generator-'+tag+'.json')) for tag in ('entry','records')}
        assert generated['entry']=={'32':expected['32']} and generated['records']==expected
        q['generator']=generated
    hosts[h.name]=q
assert sum("generator" in h for h in hosts.values())==1
assert len(hosts)==8 and configs==31 and fixed>15
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=m,run=r,hosts=hosts,configurations=configs,fixed_configurations=fixed),indent=2)+'\n')
