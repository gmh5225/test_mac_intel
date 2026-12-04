from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'interventions.json');r=rd(p/'native-run.json');refs=rd(p/'windows-reference.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};counts=None;table={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');called=rd(h/'observed-counts.json');times=rd(h/'times.json')
    assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed'] and q['workloads']==len(times)==16
    assert set(rd(h/'fixed-path-trial.json')['verified'])==set(s)
    assert counts is None or counts==called;counts=called;hosts[h.name]=q
    for name,groups in called.items():
        for group,v in groups.items():
            assert v['base'][1]==refs[name]['groups'][group]['full'] and all(z[0]==v['base'][0] and z[2]==0 and z[1]<=v['base'][1] for z in v.values())
            if name=='libmvec-amd64':assert all(z==v['base'] for z in v.values())
    for k,vals in times.items():
        obs=vals['one'];assert all(obs[tag]==obs['base'] for tag in s) and obs['base'][:3]==obs['fast'][:3]
        def paired(other,tag):
            rows=[sorted(b[other][i]/b[tag][i] for b in vals['blocks']) for i in range(2)]
            return dict(percent=round(100*(statistics.median(statistics.median(v) for v in rows)-1),3),direction=int(all(v[3]>1 for v in rows))-int(all(v[-4]<1 for v in rows)))
        table.setdefault(k,{})[h.name]={tag:{'vs_release':paired('base',tag),'vs_iced_fast':paired('fast',tag)} for tag in s}
assert len(hosts)==2 and len({json.dumps(z['images'],sort_keys=True) for z in hosts.values()})==1
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=r,source=s,hosts=hosts,counts=counts,windows=refs,comparisons=table),indent=2)+'\n')
