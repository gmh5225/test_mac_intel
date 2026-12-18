"""Separate the run-length, link-name and underlying file factors on the two frozen R12623 executables."""
def diagnose(w,fixture,policy,get,save,seed):
    import hashlib,json,os,random
    files=[w/('compare-'+name)/'decoder-compare'for name in ['base','parent']]
    def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
    assert [digest(f) for f in files]==[policy['result'][k] for k in ['base','parent']]
    copies=[w/('fresh-'+str(i))for i in range(2)]
    active=w/'same-name'
    src=[p.read_bytes()for p in files]
    for p,s in zip(copies,src):p.touch(mode=0o700);p.write_bytes(s)
    ino=[p.stat().st_ino for p in files+copies];assert len(set(ino))==4
    def run(k,r,n):
        file=files[k]if r<2 else copies[k^swap]
        exe=file
        if r:
            active.unlink(missing_ok=True);os.link(file,active);exe=active
            assert os.path.samefile(file,active)
        x=json.loads(get('setarch','x86_64','-R',exe,'capstone','format','32',str(n),fixture))
        assert x['library']=='capstone' and x['mode']=='format' and x['bits']==32 and x['repeats']==n and x['bytes']==fixture.stat().st_size
        y=[x[z]for z in ('cpu_ns','wall_ns','instructions','rejected','boundary_hash','value_hash')]
        assert min(y[:2])>0
        return y
    swap=0
    ref=policy['records']['scalar32/format'][0]
    reps=policy['control_reps'];runs={}
    for n in [1,*reps]:
        values=[run(k,r,n)[2:]for k in range(2)for r in range(3)]
        assert values==[values[0]]*6 and values[0][:2]==[v*n for v in ref[:2]]
        if n==1:assert values[0]==ref
        runs[n]=values[0]
    rng=random.Random(seed+'/length')
    results=[]
    for cycle in range(policy['control_blocks']//2):
        swaps=[0,1];rng.shuffle(swaps)
        for swap in swaps:
            for j,p in enumerate(copies):
                p.write_bytes(src[j^swap]);assert digest(p)==digest(files[j^swap])
            assert [p.stat().st_ino for p in files+copies]==ino
            order=[(r,n) for r in range(3)for n in reps];rng.shuffle(order)
            times=[]
            for r,n in order:
                k=rng.randrange(2);pair=[]
                for index in (k,k^1,k^1,k):
                    y=run(index,r,n)
                    assert y[2:]==runs[n];pair.append(y[:2])
                times.append([r,n,k,pair])
            results.append([swap,times])
    assert [p.read_bytes()for p in files]==src
    save('length',dict(seed=seed,ino=ino,runs=runs,results=results))
