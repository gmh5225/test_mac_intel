from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');s=rd(p/'source.json');hosts={}
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed'];ident=q['host']+'/'+q['profile'];a,b,c=q['results'].values();assert a.keys()==b.keys()==c.keys()=={'mixed-static','solo-static'}
    results={}
    for k,x in a.items():
        ar=x['ar'];members=[m[:3] for m in ar['members']];assert members and x['records']==b[k]['records']==c[k]['records']
        assert all([m[:3] for m in t[k]['ar']['members']]==members for t in (b,c))
        assert ar['sha_without_member_times']==b[k]['ar']['sha_without_member_times']==c[k]['ar']['sha_without_member_times']
        results[k]=dict(members=len(members),normalized=ar['sha_without_member_times'],raw=[t[k]['archive'] for t in (a,b,c)],changed_times=[sum(v[3]!=w[3] for v,w in zip(ar['members'],t[k]['ar']['members'])) for t in (b,c)])
    hosts[ident]=results
assert set(hosts)=={'arm64/reduced','x86_64/full'}
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=s,run=r,hosts=hosts),indent=2)+'\n')
