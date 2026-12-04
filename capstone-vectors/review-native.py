from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes())
r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
source=rd(p/'source.json');hosts={};cmp={}
def compare(blocks,left,right,expected=17):
    bands=[]
    for a in ('','-copy'):
        for b in ('','-copy'):
            for i in (0,1):
                z=sorted(v[left+a][i]/v[right+b][i] for v in blocks);assert len(z)==expected
                bands.append((z[3],statistics.median(z),z[-4]))
    return dict(direction=int(all(t[0]>1 for t in bands))-int(all(t[2]<1 for t in bands)),percent=round(100*(statistics.median(t[1] for t in bands)-1),3))

for h in (p/'native').iterdir():
    q=rd(h/'complete.json');cl=rd(h/'cleanup.json');t=rd(h/'timings.json');layout=rd(h/'placement.json')
    assert q['complete'] and q['isa']=='x86_64' and q['source']==source and q['images']==rd(p/'checked-images.json') and cl['removed'] and len(t)==22
    assert all(x['all_allocated_extents_equal'] and x['natural_i386_shift']==-128 for x in layout.values())
    assert all(len(rd(h/('fixed-path-'+s+'.json'))['verified'])==6 for s in ('width','dialect'))
    for a,b in [('base','entry'),('base','records'),('entry','records')]:
        for k,row in t.items():cmp.setdefault(a+'/'+b,{}).setdefault(k,{})[h.name]=compare(row['blocks'],a,b,19)
    hosts[h.name]=dict(q,cleanup=cl,geometry=layout)
assert len(hosts)==2
repeated={phase:{label:[k for k,hs in rows.items() if all(v['direction']==sign for v in hs.values())] for label,sign in [('gains',1),('losses',-1)]} for phase,rows in cmp.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,publish=False,diagnostic_only=True,overall_goal_complete=False,source=source,run=r,hosts=hosts,comparisons=cmp,repeated=repeated),indent=2)+'\n')
