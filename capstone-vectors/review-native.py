from pathlib import Path
import json
p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
r=rd(p/'native-run.json');spec=rd(p/'source.json');assert r['conclusion']=='success'
out={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');s=rd(h/'profile.json');assert q['complete'] and q['source']==spec and len(s)==q['profiles']==27 and rd(h/'cleanup.json')['removed']
    by={}
    for name in q['domains']:
        by[name]={}
        for t in ('iced','base','entry'):
            rows=[s[f'{name}/{mode}/{t}'] for mode in range(3)]
            assert all(v['guest_instructions']==v['self_attribution'] and v['valid']+v['rejected']>0 for v in rows)
            costs=[v['guest_instructions_per_decode'] for v in rows]
            by[name][t]=dict(total=costs,text_minus_scan=round(costs[1]-costs[0],2),detail_minus_text=round(costs[2]-costs[1],2))
    out[h.name]=dict(q,profiles=s,per_decode=by,cleanup=rd(h/'cleanup.json'))
assert {v['isa'] for v in out.values()}=={'aarch64','x86_64'}
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=spec,run=r,hosts=out),indent=2)+chr(10))
