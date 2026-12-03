from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;read=lambda f:json.loads(f.read_bytes())
run=read(p/'native-run.json');assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
source=read(p/'source.json');hosts={};comp={stage:{} for stage in source if stage!='base'}
truths={}
for h in sorted((p/'native').iterdir()):
    done=read(h/'complete.json');cl=read(h/'cleanup.json');assert done['complete'] and cl['removed'] and done['source']==source
    assert read(h/'ppc-parser-indexed.json')['comparisons']==275204
    fixtures=read(h/'foreign-fixtures.json');assert len(fixtures)==5
    times=read(h/'timings.json');assert len(times)==done['cases']==50
    for name in ('api','att'):
        verified=read(h/('fixed-path-'+name+'.json'))['verified']
        assert len(verified)==2*len(source) and all(verified[stage]==verified[stage+'-copy'] for stage in source)
    hosts[h.name]=dict(isa=done['isa'],cleanup=cl,fixtures=fixtures)
    for key,z in times.items():
        if z['control']!=z['expected']:assert any('/'+f+'/' in key for f in ('putty-32-0.85','jpeg-avx2-i386','libssl3t64-i386')) and key.endswith('/2'),key
        assert len(z['blocks'])==19
        for stage,rows in comp.items():
            bands=[]
            for l in ('','-copy'):
                for r in ('','-copy'):
                    for col in (0,1):
                        v=sorted(b['base'+r][col]/b[stage+l][col] for b in z['blocks'])
                        bands.append([statistics.median(v),v[4],v[-5]])
            rows.setdefault(key,{})[h.name]=dict(bands=bands,direction=int(all(t[1]>1 for t in bands))-int(all(t[2]<1 for t in bands)))
isa_groups={a:[h for h,v in hosts.items() if a==v['isa']] for a in ('x86_64','aarch64')};assert all(len(x)==2 for x in isa_groups.values())
assert all(x['fixtures']==next(iter(hosts.values()))['fixtures'] for x in hosts.values())
repeated={s:{a:{key:[k for k,v in rows.items() if all(v[h]['direction']==direction for h in hs)] for key,direction in [('gains',1),('losses',-1)]} for a,hs in isa_groups.items()} for s,rows in comp.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,source=source,run=run,hosts=hosts,comparisons=comp,repeated=repeated),indent=2)+'\n')
