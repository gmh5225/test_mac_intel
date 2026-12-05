from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;d=lambda n:next(p.parent.glob(f'round{n}-*'));rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
def compare(blocks,left,right):
    med=[];directions=[]
    for a in ('','-copy'):
        for b in ('','-copy'):
            for clock in (0,1):
                z=sorted(100*(v[left+a][clock]/v[right+b][clock]-1) for v in blocks);assert len(z)==15
                med.append(statistics.median(z));directions.append(1 if z[3]>0 else -1 if z[-4]<0 else 0)
    return dict(percent=round(statistics.median(med),3),direction=directions[0] if len(set(directions))==1 else 0)
hosts={};rows={}
for h in sorted((p/'native').iterdir()):
 q=rd(h/'complete.json');m=rd(h/'matched.json');assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed'] and q['modules']==len(m)==11
 assert all(rd(h/('guard-'+tag+'.json'))['comparisons']==609756 for tag in s)
 assert sum(v['entry'][1] for v in m.values())==sum(v['entry'][0] for v in m.values())==4480323
 assert all(len({tuple(v0) for v0 in v.values()})==1 for v in m.values())
 j=rd(h/'timings.json');assert len(j)==44 and q['timed']==44
 for key,row in j.items():
    co,name,mode=key.split('/')
    pairs=[(co+'/'+a+'/'+b+'/'+eng,a+'/'+eng,b+'/'+eng) for a,b in (('base','entry'),('entry','records'),('base','records')) for eng in ('private','capstone')]
    if co=='score':
        pairs.extend([(tag+'/'+eng+'/'+peer,tag+'/'+peer,tag+'/'+eng) for tag in s for eng in ('private','capstone') for peer in ('iced','fast')])
    for phase,left,right in pairs:
        rows.setdefault(phase,{}).setdefault(name+'/'+mode,{})[h.name]=compare(row['blocks'],left,right)
 hosts[h.name]=dict(images=q['images'],matched=m)
assert len(hosts)==2 and len({json.dumps(v,sort_keys=True) for v in hosts.values()})==1
repeat={pair:{label:[k for k,hs in rr.items() if all(v['direction']==sign for v in hs.values())] for label,sign in [('gains',1),('losses',-1)]} for pair,rr in rows.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,comparisons=rows,repeated=repeat),indent=2)+'\n')

