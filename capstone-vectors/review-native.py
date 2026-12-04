from pathlib import Path
from collections import Counter,defaultdict
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');s=rd(p/'source.json');assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};paired={phase:{} for phase in ("base/entry","base/records","entry/records")}
def compare(blocks,left,right,expected=17):
    bands=[]
    for a in ('','-copy'):
        for b in ('','-copy'):
            for i in (0,1):
                z=sorted(v[left+a][i]/v[right+b][i] for v in blocks);assert len(z)==expected
                bands.append((z[3],statistics.median(z),z[-4]))
    return dict(direction=int(all(t[0]>1 for t in bands))-int(all(t[2]<1 for t in bands)),percent=round(100*(statistics.median(t[1] for t in bands)-1),3))
peer={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');clean=rd(h/'cleanup.json')
    assert clean['removed'] and q['complete'] and q['source']==s and q['images']['base']==rd(p/'measured-base.json')
    pe=rd(h/'extension-timings.json');assert len(pe)==88
    ext=rd(h/'extension-records.json');shape=rd(p/'extensions.json')['modules']
    assert set(ext)==set(shape) and all(rows['entry']==rows['records']==[shape[name]['results'][str(i)] for i in range(8)] for name,rows in ext.items())
    assert all(rd(h/('test-'+tag+'.json'))['comparisons']==685138 for tag in s)
    assert len(rd(h/'fixed-path-att.json')['verified'])==len(rd(h/'fixed-path-score.json')['verified'])==6
    assert rd(h/'test-mutation.json')['exit']==3
    assert q['iced']=='8cfc5f57c08fd2e80a4cec9d3d9d36f642b2de31'
    spans=rd(h/'peer-spans.json');peer_rows=rd(h/'peer-timings.json')
    assert len(spans)==11 and len(peer_rows)==22 and len(rd(h/'peer-fixed-path-score.json')['verified'])==4
    reach=rd(h/'dword-reach.json');assert set(reach)==set(spans) and all(row[2]==sum(row[3:]) for row in reach.values())
    for key,row in peer_rows.items():
        name,mode=key.rsplit('/',1)
        assert row['first'][:2]==[spans[name]['accepted'],spans[name]['rejected']]
        for stage in ('base','records'):
            for eng in ('iced','fast'):
                peer.setdefault(stage+'/'+key+'/'+eng,{})[h.name]=compare(row['blocks'],stage+'-'+eng,stage+'-private',15)
    tt=pe
    for phase,results in paired.items():
        for k,row in tt.items():
            results.setdefault(k,{})[h.name]=compare(row['blocks'],*phase.split('/'),19)
    hosts[h.name]=dict(reached=reach,matched_spans=spans,extension_records=ext,images=q["images"],cleanup=clean)
assert len({json.dumps(h['images'],sort_keys=True) for h in hosts.values()})==1
assert len(hosts)==2 and len({json.dumps(h['extension_records'],sort_keys=True) for h in hosts.values()})==1
assert len({json.dumps(h['matched_spans'],sort_keys=True) for h in hosts.values()})==1
peer_counts={}
for key,hs in peer.items():
    stage,name,mode,other=key.split('/')
    label='win' if all(v['direction']==1 for v in hs.values()) else 'loss' if all(v['direction']==-1 for v in hs.values()) else 'inconclusive'
    bucket=peer_counts.setdefault(stage+'/'+mode+'/'+other,{'win':0,'loss':0,'inconclusive':0})
    bucket[label]+=1
out={phase:{label:[k for k,row in rows.items() if all(v['direction']==sign for v in row.values())] for label,sign in (('gains',1),('losses',-1))} for phase,rows in paired.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=s,overall_goal_complete=False,hosts=hosts,iced_comparisons=peer,iced_counts=peer_counts,comparisons=paired,repeated=out),indent=2)+'\n')
