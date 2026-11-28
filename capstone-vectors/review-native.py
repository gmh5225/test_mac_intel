from pathlib import Path
import json,statistics,collections
r=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(r/'native-run.json');assert run['head_sha']==(r/'native-revision.txt').read_text().strip() and run['conclusion']=='success'
def bounds(data):
    q=sorted(data);i={21:5}[len(q)];return [statistics.median(q),q[i],q[-1-i]]
hosts={};cells={};targets={t:rd(r/(t+'.json'))for t in ('broad','scoped')}
for path in sorted((r/'native').iterdir()):
    done=rd(path/'complete.json');clean=rd(path/'cleanup.json');compiled=rd(path/'compiled.json')
    assert done['complete'] and clean['removed'] and done['source']==compiled['source']==targets and done['base']==rd(r/'tree.json')
    assert compiled['images']['base']==compiled['images']['scoped'] and not compiled['changed']['scoped']
    records=rd(path/'records.json');timings=rd(path/'timings.json');assert len(records)==4 and len(timings)==39
    hosts[path.name]=dict(isa=done['machine'],cpu=done['cpu'],cleanup=clean,compiled=compiled,records=records)
    for key,row in timings.items():
        rng={}
        for x in ('broad','broad+copy'):
            for y in ('base','base+copy'):
                rng[x+'/'+y]=[bounds([block[y][i]/block[x][i]for block in row['blocks']])for i in (0,1)]
        iv=[v for pair in rng.values()for v in pair]
        direction=int(all(v[1]>1 for v in iv))-int(all(v[2]<1 for v in iv))
        cells.setdefault(key,{})[path.name]=dict(pairs=rng,direction=direction)
assert collections.Counter(v['isa']for v in hosts.values())=={'x86_64':2,'arm64':2}
repeated={}
for isa in ('x86_64','arm64'):
    hs=[h for h,d in hosts.items() if d['isa']==isa]
    repeated[isa]={lab:[name for name,v in cells.items()if all(v[h]['direction']==t for h in hs)]for lab,t in [('gains',1),('losses',-1)]}
proof=dict(complete=True,source=targets,run=run,hosts=hosts,comparisons=cells,repeated=repeated)
for name in ('darwin-memory-test-results','decision','native-review'):(r/(name+'.json')).write_text(json.dumps(proof,indent=2)+chr(10))
print(repeated)
