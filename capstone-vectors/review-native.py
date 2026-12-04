from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
run=rd(p/'native-run.json');src=rd(p/'source.json');ref=rd(p/'placement-reference.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};pooled={}
def compare(blocks):
    bands=[]
    for a in ('','-copy'):
        for b in ('','-copy'):
            for i in (0,1):
                z=sorted(row['base'+a][i]/row['records'+b][i] for row in blocks)
                assert len(z)==17
                bands.append([z[3],statistics.median(z),z[-4]])
    return dict(direction=int(all(x[0]>1 for x in bands))-int(all(x[2]<1 for x in bands)),percent=round(100*(statistics.median(b[1] for b in bands)-1),3))
for host in (p/'native').iterdir():
    q=rd(host/'complete.json');clean=rd(host/'cleanup.json');obs=rd(host/'placement-time.json')
    assert q['complete'] and q['source']==src and q['images']==ref['images'] and clean['removed']
    checked=rd(host/'fixed-path-att.json')['verified']
    assert all(checked[t]==checked[t+'-copy'] for t in ('base','records')) and set(obs)==set(ref['cases'])
    rows={}
    for key,v in obs.items():
        verified=rd(host/('initial-stack-'+key.replace('/','-')+'.json'))
        assert v['stack_page_offset']==verified and len(verified)==8 and set(verified)==set(v['blocks'])
        cells={o:dict(compare(b),stack_page_offset=verified[o]) for o,b in v['blocks'].items()}
        for k in (key,):pooled.setdefault(k,[]).append(dict(cells=cells,data=v['data'],index=v['index']))
        rows[key]=dict(answers=v['answer'],phases=len({k%128 for k in verified.values()}),cells=cells)
    hosts[host.name]=dict(cleanup=clean,rows=rows)
assert len(hosts)==2 and len(pooled)==5
summary={}
for k,items in pooled.items():
    a,b=items
    assert (a['data'],a['index'])==(b['data'],b['index'])
    both={o:(a['cells'][o]['direction'] if a['cells'][o]['direction']==b['cells'][o]['direction'] else 0) for o in a['cells']}
    summary[k]=dict(samples=len(both),repeated_gain=sum(d==1 for d in both.values()),repeated_loss=sum(d==-1 for d in both.values()),directions=both)
out=dict(complete=True,overall_goal_complete=False,run=run,source=src,hosts=hosts,by_displacement=summary)
(p/'decision.json').write_text(json.dumps(out,indent=2)+'\n')
