from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip();h,=(p/'native').iterdir();q=rd(h/'complete.json');assert q['complete'] and q['source']==rd(p/'source.json') and rd(h/'cleanup.json')['removed']
j=rd(h/'profile.json');assert len(j)==q['profiles']==24
out={}
for name in sorted({k.split('/')[0] for k in j}):
    rows={s:j[name+'/capstone/'+s] for s in ['base','entry','records']};iced=j[name+'/iced/base'];all_rows=[*rows.values(),*[j[name+'/iced/'+s] for s in rows]]
    assert all(x['guest_instructions']==x['self_attribution'] for x in all_rows)
    assert len({(z['valid'],z['rejected'],z['boundaries']) for z in all_rows})==1
    total=iced['valid']+iced['rejected']
    out[name]=dict(instructions_per_decode={s:m['guest_instructions_per_decode'] for s,m in rows.items()},iced=iced['guest_instructions_per_decode'],observations=total,boundary_hash=iced['boundaries'],calls={s:m['calls'] for s,m in rows.items()})
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=q['source'],results=out,profiles=j,cleanup=rd(h/'cleanup.json')),indent=2)+'\n')

