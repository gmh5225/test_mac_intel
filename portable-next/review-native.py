from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/"source.json");run=rd(p/"native-run.json")
assert run["conclusion"]=="success" and run["head_sha"]==(p/"native-revision.txt").read_text().strip()
hosts={};configs=debug=0
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');cl=rd(h/'cleanup.json')
    assert q['complete'] and q['source']==s and cl['removed'] and q['results']['base']==q['results']['mapped']
    for name,rec in q['results']['base'].items():
        z=rec['records'];assert z[0]==353920 and 0<z[1]<z[0];configs+=1;debug+=name.endswith(('-debug','-relwithdebinfo'))
    hosts[h.name]=dict(q,cleanup=cl)
assert len(hosts)==8 and configs==31 and debug==4
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=s,run=run,hosts=hosts,configurations=configs,debug_or_relwithdebinfo=debug),indent=2)+'\n')
