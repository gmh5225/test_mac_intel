from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
def compare(blocks,a,b):
    med=[];sign=[]
    for i in (0,1):
        for l in ('','-copy'):
            for h in ('','-copy'):
                v=sorted(100*(q[a+l][i]/q[b+h][i]-1) for q in blocks);assert len(v)==19
                med.append(statistics.median(v));sign.append(1 if v[4]>0 else -1 if v[-5]<0 else 0)
    return {'percent':round(statistics.median(med),3),'direction':sign[0] if len(set(sign))==1 else 0}
hosts={};cmp={}
for h in (p/'native').iterdir():
    v=rd(h/'complete.json');layout=rd(h/'layout.json');rows=rd(h/'timings.json');cleanup=rd(h/'cleanup.json');assert v['complete'] and v['source']==s and v['programs']==9 and v['rows']==len(rows) and cleanup['removed']
    b,c=layout['dormant'],layout['active'];foreign={k:v==c['symbols'][k] for k,v in b['symbols'].items()};hosts[h.name]=dict(v,layout=layout,matched_sections={k:v==c['sections'][k] for k,v in b['sections'].items()},matched_symbols=foreign,cleanup=cleanup)
    for k,z in rows.items():
        for a,b in [('base','active'),('base','dormant'),('dormant','active')]:cmp.setdefault(a+'/'+b,{}).setdefault(k,{})[h.name]=compare(z['blocks'],a,b)
assert len(hosts)==2
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,comparisons=cmp),indent=2)+'\n')
