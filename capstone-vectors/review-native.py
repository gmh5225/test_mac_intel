from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes())
run=rd(p/'native-run.json');assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
expected=rd(p/'measured-base.json');hosts={};samples=None;rows={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');bins=rd(h/'window-samples.json');times=rd(h/'window-times.json')
    assert q['complete'] and q['program']==expected['score'] and q['workloads']==len(times) and rd(h/'cleanup.json')['removed']
    assert samples is None or bins==samples
    samples=bins;hosts[h.name]=q
    for k,v in times.items():
        name,width,where,mode=k.split('/');g=bins[f'{name}/{width}']['groups'][where];n=g['instructions'];raw=v['blocks']
        assert len(raw)==15 and all(r[:2]==[n,0] for r in v['one'].values())
        cells={}
        for engine in ('private','capstone','iced','fast'):
            ns=statistics.median(b[engine][0]/(2*v['reps']*n) for b in raw)
            ranges=[sorted(b['fast'][i]/b[engine][i] for b in raw) for i in range(2)]
            cells[engine]=dict(ns_per_instruction=round(ns,3),vs_fast_percent=round(100*(statistics.median(statistics.median(r) for r in ranges)-1),2),
                               direction=int(all(r[3]>1 for r in ranges))-int(all(r[-4]<1 for r in ranges)))
        rows.setdefault(k,{})[h.name]=cells
assert len(hosts)==2 and all(len(v)==2 for v in rows.values())
out=dict(complete=True,overall_goal_complete=False,run=run,hosts=hosts,samples=samples,rows=rows,source=rd(p/'source.json')['base'],
    interpretation='Real contiguous windows with equal numbers of successful instructions, original code and IP. Low and high are disjoint quartiles by observed calls into the full decoder. Both engines are timed from the same unmodified release executable. This stratification gives associations, not a causal decomposition of whole-program elapsed time.')
(p/'decision.json').write_text(json.dumps(out,indent=2)+'\n')

