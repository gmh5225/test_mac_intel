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
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=q['source'],iced=q['iced'],totals=totals,profiles=profiles,cleanup=rd(h/'cleanup.json')),indent=2)+'\n')


