from pathlib import Path
from collections import Counter
import json,re
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');src=rd(p/'source.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
out={}
for h in (p/'native').iterdir():
    v=rd(h/'complete.json');assert v['complete'] and v['source']==src and v['inputs']==rd(p/'pe-inputs.json') and rd(h/'cleanup.json')['removed']
    rows=rd(h/'att-profile.json');assert v['rows']==len(rows)==13
    stages={k:rd(h/('archive-'+k+'.json'))['archive'] for k in src};assert stages['base']==rd(p/'expected-base.json')[v['isa']]
    results={}
    for k,ds in rows.items():
        raw={}
        for tag,s in ds.items():
            c=Counter()
            for cost,name in s['functions']:c[re.sub(r"'\d+$",'',name)]+=cost
            assert sum(c.values())==s['total'];raw[tag]=c
        n=ds['base']['domain'][0]
        deltas={}
        for a,b in [('base','records'),('entry','records'),('base','entry')]:
            changes={name:raw[b][name]-raw[a][name] for name in raw[a].keys()|raw[b].keys()}
            total=sum(changes.values());assert total==ds[b]['total']-ds[a]['total']
            touched={name:round(delta/n,4) for name,delta in sorted(changes.items(),key=lambda x:-abs(x[1])) if delta}
            deltas[a+'/'+b]=dict(per_record=round(total/n,4),iterator=round(changes.get('cs_disasm_iter',0)/n,4),other=round((total-changes.get('cs_disasm_iter',0))/n,4),functions=touched)
        results[k]=dict(n=n,per_record={s:rec['per_record'] for s,rec in ds.items()},delta=deltas)
    out[v['isa']]=dict(stages=stages,rows=results,cleanup=rd(h/'cleanup.json'))
assert set(out)=={'aarch64','x86_64'}
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=src,run=run,hosts=out),indent=2)+'\n')
