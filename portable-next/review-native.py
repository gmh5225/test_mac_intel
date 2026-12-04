from pathlib import Path
import statistics,json
p=Path(__file__).resolve().parent;read=lambda f:json.loads(f.read_bytes())
r=read(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
nodes=read(p/'matrix-stages.json');results={};hosts={}
def compare(blocks,left,right,expected=17):
    bands=[]
    for a in ('','-copy'):
        for b in ('','-copy'):
            for i in (0,1):
                z=sorted(v[left+a][i]/v[right+b][i] for v in blocks);assert len(z)==expected
                bands.append((z[3],statistics.median(z),z[-4]))
    return dict(direction=int(all(t[0]>1 for t in bands))-int(all(t[2]<1 for t in bands)),percent=round(100*(statistics.median(t[1] for t in bands)-1),3))

for h in (p/'native').iterdir():
    j=read(h/'complete.json');ok=read(h/'cleanup.json');assert j['complete'] and j['stages']==nodes and j['samples']==7 and j['timed']==21 and ok['removed']
    rec=read(h/'records.json');assert all(z==rec['base'] for z in rec.values()) and len(rec['base'])==21
    full=read(h/'fixed-path-kernels.json');assert len(full['verified'])==6
    t=read(h/'timings.json');assert set(t)==set(rec['base'])
    for a in ('miss','classified'):
        for key,z in t.items():results.setdefault(a,{}).setdefault(key,{})[j['host']]=compare(z['blocks'],'base',a,19)
    hosts[j['host']]=dict(j,cleanup=ok,records=rec['base'])
assert set(hosts)=={'aarch64','x86_64'} and hosts['aarch64']['inputs']==hosts['x86_64']['inputs']
repeated={s:{label:[k for k,rr in rows.items() if all(v['direction']==direction for v in rr.values())] for label,direction in [('gains',1),('losses',-1)]} for s,rows in results.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,source=nodes,run=r,hosts=hosts,comparisons=results,repeated=repeated),indent=2)+'\n')
