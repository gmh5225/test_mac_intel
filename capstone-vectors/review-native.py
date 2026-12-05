from pathlib import Path
import itertools, json, statistics
p=Path(__file__).resolve().parent
read=lambda f:json.loads(f.read_bytes())
src=read(p/'source.json');run=read(p/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
pairs=list(itertools.combinations(src,2));ppc=read(p/'ppc-inputs.json')
hosts={};per_isa={}
for f in (p/'native').iterdir():
    q=read(f/'complete.json');isa=q['isa']
    assert q['complete'] and q['source']==src and q['ppc']==ppc and q['pe']['dll']==read(p/'pe-inputs.json')['dll']
    cleanup=read(f/'cleanup.json');assert cleanup['removed']
    imgs=read(f/'programs.json');ar=read(f/'archives.json');order=read(f/'order.json')
    assert all(ar[t]['archive']==v for t,v in q['known'].items())
    assert order['base']==order['entry']==order['records']
    baseline=read(f/'semantic-base.json');assert set(baseline)==set(ppc)
    assert all(read(f/('semantic-'+tag+'.json'))==baseline for tag in src)
    frequencies=read(f/'name-frequencies-base.json')
    assert all(read(f/('name-frequencies-'+t+'.json'))==frequencies for t in src)
    assert set(frequencies)==set(ppc)
    changed=read(f/'changed-image-data.json')
    assert all(not row['bytes'] or row['only_first_and_next'] for row in changed.values())
    assert len(ppc)==10
    if isa=='x86_64':
        for tag in src:assert read(f/('alias-names-'+tag+'.json'))['comparisons']==275204
        for tag in ('entry','records'):
            assert {k for k,v in ar[tag]['objects'].items() if v!=ar['base']['objects'][k]}=={'PPCMapping.c.o'}
    else:
        assert isa=='aarch64' and ar['base']==ar['entry']==ar['records'] and imgs['base']==imgs['entry']==imgs['records']
    assert imgs==per_isa.setdefault(isa,imgs)
    times=read(f/'timings.json');cases={}
    for api in ('public','widths','intel'):
        keys=set()
        if len({imgs[t][api]['sha'] for t in src})>1:
            if api=='intel':keys={api+'/'+name+'/2' for name in q['pe']['sets']}
            else:keys={api+'/'+name+'/'+str(mode) for name in ppc for mode in ([1,2] if name.endswith(('ls','cat')) else [1])}
        assert {k for k in times if k.startswith(api+'/')}==keys
    for a,b in pairs:
        res={}
        for k,row in times.items():
            api=k.split('/')[0]
            if imgs[a][api]==imgs[b][api]:
                res[k]=dict(identical=True)
                continue
            signs=[];med=[]
            for u,v,i in itertools.product(('','-copy'),('','-copy'),(0,1)):
                vals=sorted(100*(block[a+u][i]/block[b+v][i]-1) for block in row['blocks'])
                assert len(vals)==19
                signs.append(1 if vals[4]>0 else -1 if vals[-5]<0 else 0)
                med.append(statistics.median(vals))
            res[k]=dict(sign=signs[0] if len(set(signs))==1 else 0,percent=round(statistics.median(med),3))
        cases[a+'/'+b]=res
    hosts[f.name]=dict(isa=isa,cases=cases,cleanup=cleanup,archives={k:i['archive'] for k,i in ar.items()})
results={}
for isa,images in per_isa.items():
    hh=[v for v in hosts.values() if v['isa']==isa];assert len(hh)==2
    out={}
    for a,b in pairs:
        pk=a+'/'+b;rr={}
        for k,item in hh[0]['cases'][pk].items():
            v=[h['cases'][pk][k] for h in hh]
            if 'identical' in item:assert all(x==item for x in v);rr[k]=item
            else:
                signs={x['sign'] for x in v}
                rr[k]=dict(direction=signs.pop() if len(signs)==1 else 0,percent=sorted(x['percent'] for x in v))
        out[pk]=dict(rows=rr,losses=[k for k,x in rr.items() if x.get('direction')==-1],
                     gains=[k for k,x in rr.items() if x.get('direction')==1],
                     unchanged=[api for api in images[a] if images[a][api]==images[b][api]])
    results[isa]=out
assert set(results)=={'aarch64','x86_64'}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=src,programs=per_isa,hosts=hosts,results=results),indent=2)+'\n')
