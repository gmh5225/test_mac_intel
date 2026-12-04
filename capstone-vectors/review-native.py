from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');s=rd(p/'source.json');im=rd(p/'images.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};curves={}
for h in sorted((p/'native').iterdir()):
    q=rd(h/'complete.json');cl=rd(h/'cleanup.json');lyt=rd(h/'layout.json');tt=rd(h/'paired-layout.json')
    assert q['complete'] and q['images']==im and q['source']==s and cl['removed'] and len(tt)==10
    assert all(lyt[t]['base']['image']==im['base'][t] and lyt[t]['records']['image']==im['records'][t] for t in ('score','att'))
    for k,x in tt.items():
        for a,b in [('base','records'),('base','relocated'),('records','relocated')]:
            bands=[sorted(100*(v[a+aa][col]/v[b+bb][col]-1) for v in x['blocks']) for col in (0,1) for aa in ('','-copy') for bb in ('','-copy')]
            assert all(len(z)==21 for z in bands)
            curves.setdefault(a+'/'+b+'/'+k,{})[h.name]=dict(percent=round(statistics.median(statistics.median(z) for z in bands),3),direction=int(all(z[4]>0 for z in bands))-int(all(z[-5]<0 for z in bands)))
    hosts[h.name]=dict(layout=lyt,cleanup=cl)
x,y=hosts.values();assert x['layout']==y['layout']
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=run,source=s,hosts=hosts,comparisons=curves),indent=2)+'\n')
