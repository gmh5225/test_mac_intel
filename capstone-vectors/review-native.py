from pathlib import Path
from collections import Counter
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};ref=None;windows=None
for h in sorted((p/'native').iterdir()):
    q=rd(h/'complete.json');clean=rd(h/'cleanup.json');rows={t:rd(h/('counts-'+t+'.json')) for t in s};w=rd(h/'windows.json');tm=rd(h/'timings.json')
    assert q['complete'] and q['source']==s and q['modules']==11 and clean['removed'] and len(tm)==12
    assert ref is None or rows==ref;assert windows is None or w==windows;ref=rows;windows=w
    rates={};cpu=next(v['data'] for v in rd(h/'cpu-model.json')['lscpu'] if v['field']=='Model name:')
    for k,rec in tm.items():
        n=rec['instructions']*rec['reps']*2
        clocks={key:[statistics.median(b[key][i]/n for b in rec['blocks']) for i in (0,1)] for key in ('private','fast')}
        rates[k]=dict(ns_per_instruction=clocks,capstone_minus_iced=[round(clocks['private'][i]-clocks['fast'][i],3) for i in (0,1)])
    hosts[h.name]=dict(cpu=cpu,images=q['images'],cleanup=clean,rates=rates)
assert len(hosts)==2
summary={};globalrows={}
for st,vs in ref.items():
    totals=Counter()
    for k,v in vs.items():
        hs=v['histogram'];direct=sum(z[0] for z in hs.values());full=sum(z[1] for z in hs.values());assert direct+full==v['total'][1]
        if k.endswith('/1'):totals.update({key:z[1] for key,z in hs.items()})
        summary.setdefault(k,{})[st]=dict(accepted=direct+full,full=full,direct=direct,frequent=sorted(((key,z[1],z[2]) for key,z in hs.items() if z[1]),key=lambda x:-x[1])[:20])
    globalrows[st]=dict(total=totals.total(),top=totals.most_common(40))
out=dict(complete=True,overall_goal_complete=False,run=r,source=s,hosts=hosts,modules=summary,overall=globalrows,matched_windows=windows)
(p/'decision.json').write_text(json.dumps(out,indent=2)+'\n')
