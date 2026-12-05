from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());src=rd(p/'variants.json');r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['source']==src and q['complete'] and rd(h/'cleanup.json')['removed']
    results={};baseline=q['results']['base']['tests']
    for t,v in q['results'].items():
        assert v['archive_before']==v['archive_after']
        assert v['tests']==dict(baseline,**({'unit_x86_opcode_access_rows':'pass'} if t!='base' else {}))
        assert all(n not in ('error','failure') for n in v['tests'].values())
        results[t]=dict(archive=v['archive_after'],tests=len(v['tests']),skipped=v['skipped'],hardware=v['hardware'],aggregates=v['aggregates'])
    hosts[h.name]=dict(profile=q['profile'],system=q['system'],isa=q['isa'],results=results,cleanup=rd(h/'cleanup.json'))
assert len(hosts)==3
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,hosts=hosts,source=src),indent=2)+'\n')

