"""Cross two copies of each fixed program in the same binary slots. Executed in isolated CI."""
def compare(r,w,core,policy,images,get,save):
    import json, math, os, random, subprocess, hashlib
    from pe_panels import prepare
    def run(*args,**kw):subprocess.run(args,check=True,**kw)
    def sha(path):
        with path.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
    os.sched_setaffinity(0,{core})
    assert os.sched_getaffinity(0)=={core}
    fixtures={}
    name,bits,path,spans,raw=next(prepare(w))
    assert name=='putty-32-0.85' and bits==32 and len(spans)==1 and raw['bytes']==path.stat().st_size
    fixtures[name]=path
    from jpeg_archive import jpeg_avx2
    package=json.loads((r/'experiment.json').read_bytes())['provenance']['jpeg-avx2-i386']['source']
    fields={'Package':package['package'],'Version':package['version'],'SHA256':package['package_sha256'],'Filename':package['url']}
    name,bits,path,spans,raw=jpeg_avx2(w,'',{package['package']:'\n'.join(k+': '+v for k,v in fields.items())})
    assert raw==package and bits==32 and len(spans)==45 and sum(k[1]for k in spans)==path.stat().st_size==30496
    fixtures[name]=path
    save('jpeg',dict(spans=spans,raw=raw))
    obj=w/'scalar32.o'
    run('clang','-O2','-ffreestanding','-fno-vectorize','-fno-slp-vectorize','-m32','-c',r/'scalar.c','-o',obj)
    text=obj.with_suffix('.text')
    run('objcopy','-O','binary','-j','.text',obj,text)
    fixtures['scalar32']=text
    assert {k:sha(p)for k,p in fixtures.items()}==policy['fixtures']
    # Capture full public records separately; value_hash alone is not a semantic oracle.
    checks={}
    for key in policy['cases']:
        name,mode=key.split('/')
        for att in (0,1):
            for offset in (0,1):
                dig=[]
                for ver in ('base','parent','entry'):
                    sample=w/'snapshot.bin'
                    with sample.open('wb')as f:
                        run(w/('compare-'+ver)/'decoder-snapshot','32',str(att),str(int(mode!='scan')),str(int(mode=='detail')),str(offset),fixtures[name],stdout=f)
                    assert sample.stat().st_size
                    dig.append([sha(sample),sample.stat().st_size]);sample.unlink()
                assert dig[0]==dig[1]==dig[2]
                checks[key+'/'+str(att)+'/'+str(offset)]=dig[0]
    save('snapshots',checks)
    # Same measure.py calibration, seven stock rounds including all opponents.
    import sys
    drivers=r.parent/'neverd-config/tools/neverd-bench/decoder-comparison'
    manifest=[dict(name=k,path=str(fixtures[k]),bits=32)for k in ('scalar32','putty-32-0.85','jpeg-avx2-i386')]
    (w/'manifest.json').write_text(json.dumps(manifest))
    report=w/'report'
    run('setarch','x86_64','-R',sys.executable,drivers/'measure.py','--baseline',w/'compare-base/decoder-compare','--candidate',w/'compare-entry/decoder-compare','--metadata',w/'build-inputs.json','--manifest',w/'manifest.json','--out',report,'--samples','7')
    save('report',json.loads((report/'report.json').read_bytes()))
    labels=policy['labels'];assert list(images)==labels
    slots=[w/('fixed-'+str(j))for j in range(4)]
    for f in slots:f.touch(mode=0o700)
    inode=[f.stat().st_ino for f in slots];assert len(set(inode))==4
    active=w/'cross-client'
    def assign(seq):
        assert sorted(seq)==list(range(4))
        for f,i,j in zip(slots,inode,seq):
            f.write_bytes(images[labels[j]])
            assert f.stat().st_ino==i and sha(f)==policy['digests'][j]
    def one(j,n):
        tag=j%4;lib='iced' if j>=4 else 'capstone'
        file=slots[seq.index(tag)]
        active.unlink(missing_ok=True);os.link(file,active)
        assert os.path.samefile(file,active)
        v=json.loads(get('setarch','x86_64','-R',active,lib,mode,'32',str(n),fixtures[name]))
        assert v['library']==lib and v['mode']==mode and v['bits']==32 and v['repeats']==n and v['bytes']==fixtures[name].stat().st_size
        row=[v[k]for k in ('cpu_ns','wall_ns','instructions','rejected','boundary_hash','value_hash')]
        assert min(row[:2])>0
        return row
    out=dict(core=core,inodes=inode,cases={},seed=os.environ['GITHUB_RUN_ID']+'/'+os.environ['RUNNER_NAME'])
    seq=list(range(4));assign(seq)
    for key in policy['cases']:
        name,mode=key.split('/')
        warm=[one(j,1)for j in range(8)]
        assert [v[2:]for v in warm]==policy['records'][key]
        n=max(1,math.ceil(policy['ms']*1e6/min(v[0]for v in warm)))
        records=[one(j,n)[2:]for j in range(8)]
        assert records[:4]==[records[0]]*4 and records[4:]==[records[4]]*4 and records[0][:3]==records[4][:3]
        assert all(x[:2]==[t*n for t in z[2:4]]for x,z in zip(records,warm))
        out['cases'][key]=dict(warm=warm,reps=n,records=records,blocks=[])
    rng=random.Random(out['seed'])
    for cycle in range(policy['blocks']//4):
        order=list(range(4));rng.shuffle(order)
        shifts=list(range(4));rng.shuffle(shifts)
        for shift in shifts:
            seq=order[shift:]+order[:shift]
            assign(seq)
            cases=list(policy['cases']);rng.shuffle(cases)
            for key in cases:
                name,mode=key.split('/')
                row=out['cases'][key]
                order8=list(range(8));rng.shuffle(order8)
                times=[]
                for j in order8+order8[::-1]:
                    actual=one(j,row['reps'])
                    assert actual[2:]==row['records'][j]
                    times.append(actual[:2])
                row['blocks'].append([seq,cases,order8,times])
    assert all(len(v['blocks'])==policy['blocks']for v in out['cases'].values())
    save('cross',out)

    from length import diagnose
    diagnose(w,fixtures['scalar32'],policy,get,save,out['seed'])
    if os.environ['SLOT']=='1':
        from cost import count
        count(w,fixtures,policy,save,get)
