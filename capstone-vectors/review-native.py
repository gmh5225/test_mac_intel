from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
h,=(p/'native').iterdir();q=rd(h/'complete.json');assert q['complete'] and q['source']==rd(p/'source.json') and q['census']==12 and q['profiles']==33 and rd(h/'cleanup.json')['removed']
census=rd(h/'census.json');profiles=rd(h/'profile.json');totals={}
for k,v in census.items():
    groups=v['families'];total=sum(t[0] for t in groups.values());miss=sum(t[1] for t in groups.values());assert total==v['summary'][1]
    totals[k]=dict(valid=total,full=miss,forms=v['forms'],coverage=round(100*(1-miss/total),3),top_full=sorted(groups.items(),key=lambda t:-t[1][1])[:20])
for k,profile in profiles.items():
    assert profile['guest_instructions']==profile['self_attribution']
    if '/1/capstone' in k:
        assert any('strlen' in target and calls and count for target,caller,calls,count in profile['callers'])
ref=rd(next(p.parent.glob('round7096-*'))/'decision.json');assert q['iced']==ref['iced']
for k,v in totals.items():
    assert v['valid']==ref['totals'][k]['valid']
for k,row in profiles.items():
    assert [row[f] for f in ('valid','rejected','boundaries')]==[ref['profiles'][k][f] for f in ('valid','rejected','boundaries')]
comparison={k:{'prior':ref['profiles'][k]['guest_instructions_per_decode'],'selected':v['guest_instructions_per_decode']} for k,v in profiles.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=q['source'],iced=q['iced'],totals=totals,before_after=comparison,profiles=profiles,cleanup=rd(h/'cleanup.json')),indent=2)+'\n')


