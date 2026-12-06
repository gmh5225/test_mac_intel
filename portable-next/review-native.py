from pathlib import Path
import json
p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
s=rd(p/'source.json')
r=rd(p/'native-run.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={}
active=[]
printed=0
strict=0
for h in (p/'native').iterdir():
    q=rd(h/'complete.json')
    assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed']
    ident=q['host']+'/'+q['profile']
    out=hosts.setdefault(ident,{})
    stages=q['results']
    assert list(stages)==['base','isolated']
    for shape,base in stages['base'].items():
        tag=q['results']['isolated'][shape]
        assert shape not in out and all(tag[k]==base[k] for k in ('vex','records','signatures','mixed','numeric','public_record','storage'))
        if base['darwin'] or base['archive']:
            assert (base['darwin'] or base['archive'])==(tag['darwin'] or tag['archive'])
            strict+=1
        if '__wrap_X86_get_op_access' in tag['direct']:
            active.append(ident+'/'+shape)
        if base['direct']:printed+=1
        out[shape]=dict(records=tag['records'],exact_original_archive=bool(base['darwin'] or base['archive']),routes=tag['direct'])
assert sum(map(len,hosts.values()))==33
assert sorted(active)==['x86_64/clang/mixed-static','x86_64/clang/mixed-static-gc']
assert printed==6,printed
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,configurations=33,checked_archive_hashes=strict,
    covered_links=printed,active=sorted(active),hosts=hosts),indent=2)+'\n')

