from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());j=rd(p/'native-run.json');s=rd(p/'source.json')['base'];ref=rd(p/'record-reference.json')
assert j['head_sha']==(p/'native-revision.txt').read_text().strip() and j['conclusion']=='success'
hosts={};curves={};oracles={}
for h in sorted((p/'native').iterdir()):
    v=rd(h/'complete.json');cl=rd(h/'cleanup.json');rows=rd(h/'replays.json')
    assert v['complete'] and v['reference']==ref and v['source']==s and v['cases']==len(rows)==6 and cl['removed']
    hosts[h.name]=dict(v,cleanup=cl)
    for name,row in rows.items():
        stable={k:z for k,z in row.items() if k!='samples'};assert oracles.setdefault(name,stable)==stable
        for mask,blocks in row['samples'].items():
            for t,title in [('1','front'),('2','pieces')]:
                bands=[sorted(100*(z['0'][col]/z[t][col]-1) for z in blocks.values()) for col in (0,1)]
                assert all(len(z)==19 for z in bands)
                curves.setdefault('/'.join((name,mask,title)),{})[h.name]=dict(direction=int(all(z[3]>0 for z in bands))-int(all(z[-4]<0 for z in bands)),percent=round(statistics.median(statistics.median(z) for z in bands),3))
assert len(hosts)==2 and len(curves)==24 and len({v['replay'] for v in hosts.values()})==1
repeated={label:[k for k,vs in curves.items() if all(v['direction']==sign for v in vs.values())] for label,sign in [('gains',1),('losses',-1)]}
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,isolated_detail_writer=True,run=j,source=s,hosts=hosts,inputs=oracles,comparisons=curves,repeated=repeated),indent=2)+'\n')

