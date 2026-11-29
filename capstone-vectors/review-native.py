from pathlib import Path
import json,statistics,collections
r=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(r/'native-run.json');assert run['head_sha']==(r/'native-revision.txt').read_text().strip() and run['conclusion']=='success'
def bounds(data):
    q=sorted(data);i={17:3,35:11}[len(q)];return [statistics.median(q),q[i],q[-1-i]]
hosts={};cells={};src={t:rd(r/(t+'.json')) for t in ('lane','word')}
for h in sorted((r/'native').iterdir()):
    linked=rd(h/'linked.json');cl=rd(h/'cleanup.json');complete=rd(h/'complete.json');timing=rd(h/'timings.json');records=rd(h/'identical-records.json');branches=rd(h/'branch-records.json')
    assert len(timing)==75 and len(records)==10 and all(len(z)==4 for z in records.values()) and branches['extents']>=4500 and len(branches['counts'])==8
    assert cl['removed'] and complete['complete'] and src==complete['source']==linked['source']
    hosts[h.name]=dict(isa='aarch64' if 'ubuntu-24.04-arm-' in h.name else 'x86_64',cleanup=cl,branches=branches,records=records,changed=linked['changed'],identity={t:{k:v for k,v in z.items()if k!='objects'}for t,z in linked['images'].items()})
    info=rd(h/'relative-object-info.json');assert set(info)=={'base','lane','word'}
    assert all(z['sections'] and z['functions'] for z in info.values())
    hosts[h.name]['object_info']=info
    hosts[h.name]['lookup']={t:rd(h/('lookup-'+t+'.json'))['slots'] for t in ('base','lane','word')}
    assert hosts[h.name]['lookup']==dict(base=15289,lane=15289,word=15255)
    guards=rd(h/'memory-record-boundaries.json');assert guards['word']==guards['lane'] and guards['word'][0]>1000000 and all(x>0 for x in guards['word'])
    hits=rd(h/'memory-program-hits.json');assert len(hits)==10
    hosts[h.name]['record_guards']=guards;hosts[h.name]['program_hits']=hits
    hosts[h.name]['placement']={t:rd(h/('record-placement-'+t+'.json')) for t in ('base','lane','word')}
    hosts[h.name]['sections']={t:rd(h/('program-sections-'+t+'.json')) for t in ('base','lane','word')}
    assert all('X86DisassemblerDecoder.c.o' in v and all(obj.startswith('X86')for obj in v) for tag,v in linked['changed'].items())
    for name,z in hits.items():
        assert all(len(v)==6 and v[:2]==z['base'][:2] for v in z.values())
        assert all(z['word'][j]<=z['lane'][j]<=z['base'][j] for j in range(2,6))
    assert all(v['base']==v['lane'] for v in hits.values())
    assert all(v['word']==v['lane']for v in hits.values())
    ext=rd(h/'map38-records.json');pairs=rd(h/'restored-text-splits.json')
    assert all(z[0]==3932160 and all(n>0 for n in z)for z in ext.values())and set(ext)=={'public','fixed'}
    assert all(v[:2]==[3277,0]for v in pairs.values()) and pairs['lane']==pairs['word']
    hosts[h.name]['map38_records']=ext;hosts[h.name]['restored_splits']=pairs
    restored=rd(h/'recovered-functions.json');assert len(restored['audits']['word'])==6 and set(restored['performance'])=={'0','1','2'}
    rec={}
    for k,z in restored['performance'].items():
        assert all(row[2:4]==[3277,0]for row in z['once'].values())
        rec[k]={a+'/'+b:[bounds([v[b][i]/v[a][i]for v in z['blocks']])for i in (0,1)]for a in ('lane','word','public-word')for b in z['once'] if b!=a}
    hosts[h.name]['recovered']=dict(shares=rec,audits=restored['audits'],records=restored['records'])
    for name,row in timing.items():
        assert len(row['checks'])==6 and all(z==row['checks']['base']for z in row['checks'].values())
        for t,b in [('word','base'),('lane','base'),('word','lane')]:
            ratios={a+'/'+bb:[bounds([v[bb][i]/v[a][i]for v in row['blocks']])for i in (0,1)]for a in (t,t+'+copy')for bb in (b,b+'+copy')}
            x=[m for z in ratios.values()for m in z];sign=int(all(z[1]>1 for z in x))-int(all(z[2]<1 for z in x))
            cells.setdefault(t+'/'+b,{}).setdefault(name,{})[h.name]=dict(pairs=ratios,direction=sign)
assert collections.Counter(v['isa']for v in hosts.values())=={'x86_64':2,'aarch64':2}
repeat={}
for contrast,cases in cells.items():
    for isa in ('x86_64','aarch64'):
        hs=[h for h,z in hosts.items()if z['isa']==isa]
        repeat.setdefault(contrast,{})[isa]={k:[name for name,z in cases.items()if all(z[h]['direction']==v for h in hs)]for k,v in [('gains',1),('losses',-1)]}
proof=dict(complete=True,run=run,source=src,hosts=hosts,comparisons=cells,repeated=repeat)
for f in ('map38-program-results','decision','native-review'):(r/(f+'.json')).write_text(json.dumps(proof,indent=2)+'\n')
print({k:{a:{d:len(z)for d,z in h.items()}for a,h in v.items()}for k,v in repeat.items()})
