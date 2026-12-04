from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json')['base'];run=rd(p/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};reference=None
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');counts=rd(h/'counts.json');clean=rd(h/'cleanup.json')
    assert q['complete'] and q['source']==s and q['keys']==len(counts)==112 and clean['removed']
    obs={}
    for key,state in counts.items():
        records=state['summary'];name,route,detail=key.split('/')
        assert records==counts['/'.join((name,str(int(route)^1),detail))]['summary']
        hist={tuple(map(int,k.split('/'))):n for k,n in state['hist'].items()}
        assert sum(hist.values())==sum(records[:2])
        assert all(f<=1 and denied<=checks for checks,denied,f,_ in hist)
        obs[key]=dict(accepted=records[0],invalid=records[1],total_checks=sum(v*n for (v,_,_,_),n in hist.items()),redundant_visits=sum(max(0,v-1)*n for (v,_,_,_),n in hist.items()),repeated_records=sum(n for (v,_,_,_),n in hist.items() if v>1),all_denied=sum(n for (v,t,_,_),n in hist.items() if v and v==t),full_decode=sum(f*n for (_,_,f,_),n in hist.items()),sites=state['sites'])
    assert reference is None or counts==reference
    reference=counts;hosts[h.name]=dict(cleanup=clean,isa=q['isa'],archives=q['archives'])
assert len(hosts)==2
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=s,hosts=hosts,observations=obs,overall_goal_complete=False),indent=2)+'\n')

