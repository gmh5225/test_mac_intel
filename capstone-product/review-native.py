from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');run=rd(p/'native-run.json');assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');clean=rd(h/'cleanup.json');log=rd(h/'source.json');raw=rd(h/'records.json');samples=rd(h/'inputs.json');stages=list(s['variants'])
    assert q['complete'] and q['source']==s and q['llvm']==log['llvm_main_at_start']==log['llvm'] and not log['prebuilt'] and clean['removed']
    assert q['tests']>=43 and q['records']==len(raw['base'])==69 and q['samples']==len(samples)==14 and all(raw[k]==raw['base'] for k in stages)
    hashes=q['images'];control='miss' if q['isa']=='x86_64' else 'base';assert hashes['classified']==hashes[control] and not hashes['base']['changed']
    assert all(len(v)==int(q['isa']=='aarch64') for v in q['skipped'].values());rv={k:rd(h/('riscv-tests-'+k+'.json')) for k in stages};assert all(len(z)>=15 and z==rv['base'] for z in rv.values())
    hosts[h.name]=dict(q,cleanup=clean,records_checked=raw['base'],inputs=samples)
assert len(hosts)==2 and {v['isa'] for v in hosts.values()}=={'x86_64','aarch64'}
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=s,hosts=hosts,run=run),indent=2)+'\n')
