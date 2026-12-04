from pathlib import Path
from collections import Counter,defaultdict
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');s=rd(p/'source.json');assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};paired={phase:{} for phase in ("base/entry","base/records")}
def compare(blocks,left,right,expected=17):
    bands=[]
    for a in ('','-copy'):
        for b in ('','-copy'):
            for i in (0,1):
                z=sorted(v[left+a][i]/v[right+b][i] for v in blocks);assert len(z)==expected
                bands.append((z[3],statistics.median(z),z[-4]))
    return dict(direction=int(all(t[0]>1 for t in bands))-int(all(t[2]<1 for t in bands)),percent=round(100*(statistics.median(t[1] for t in bands)-1),3))
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');clean=rd(h/'cleanup.json');records=rd(h/'records.json');inputs=rd(h/'inputs.json')
    assert clean['removed'] and q['complete'] and q['source']==s and q['images']['base']==rd(p/'measured-base.json')
    assert len(inputs)==len(records)==7 and all(v['entry']==v['records'] and min(v['entry'])>0 for v in records.values())
    assert len(rd(h/'fixed-path-api.json')['verified'])==6
    arm=rd(h/'public-timings.json');pe=rd(h/'extension-timings.json')
    assert len(arm)==21 and len(pe)==56 and not set(arm)&set(pe)
    ext=rd(h/'extension-records.json');shape=rd(p/'extensions.json')['modules']
    assert set(ext)==set(shape) and all(rows['entry']==rows['records']==[shape[name]['results'][str(i)] for i in range(8)] for name,rows in ext.items())
    assert all(rd(h/('memory-edges-'+tag+'.json'))['comparisons']==221788 for tag in s)
    assert len(rd(h/'fixed-path-att.json')['verified'])==len(rd(h/'fixed-path-score.json')['verified'])==6
    tt=arm|pe
    for phase,results in paired.items():
        for k,row in tt.items():
            results.setdefault(k,{})[h.name]=compare(row['blocks'],*phase.split('/'),19)
    hosts[h.name]=dict(inputs=inputs,records=records,extension_records=ext,images=q["images"],cleanup=clean)
assert len({json.dumps(h['images'],sort_keys=True) for h in hosts.values()})==1
assert len(hosts)==2 and len({json.dumps(h['inputs'],sort_keys=True) for h in hosts.values()})==1
out={phase:{label:[k for k,row in rows.items() if all(v['direction']==sign for v in row.values())] for label,sign in (('gains',1),('losses',-1))} for phase,rows in paired.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=s,overall_goal_complete=False,hosts=hosts,comparisons=paired,repeated=out),indent=2)+'\n')
