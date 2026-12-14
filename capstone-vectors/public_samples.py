import hashlib,json,math,os,random,subprocess as sp
def check_public(r,w,base,cases,save,host):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda b:hashlib.sha256(b).hexdigest()
    get=lambda *args:sp.check_output(args,text=True).strip()
    tags=['base','entry','base-copy','entry-copy']
    selected=w/'api-measure'
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    info={}
    for t in tags:
        f=w/('api-'+t)
        if t.endswith('-copy'):f.chmod((w/('api-'+t.removesuffix('-copy'))).stat().st_mode&0o777)
        assert os.access(f,os.X_OK)
        assert sha(f.read_bytes())==sha((w/('api-'+t.removesuffix('-copy'))).read_bytes())
        info[t]=[f.stat().st_ino,f.stat().st_size,sha(f.read_bytes())]
    assert len(set(row[0] for row in info.values()))==4
    save('files',info)
    _,path,index,bits=cases['putty-64-0.85/0']
    assert sha(path.read_bytes())=='c000443a8b8924ed28e75eec48a68f7a77dbb09b41244c60313d4c84237d32ab'
    addr,={int(line.split()[2])-int(line.split()[0]) for line in index.read_text().splitlines()}
    assert addr==5368713216
    def run(t,n):
        selected.unlink(missing_ok=True)
        os.link(w/('api-'+t),selected)
        assert selected.stat().st_ino==info[t][0]
        cmd=['setarch',host]+(['-R'] if fixed else [])
        row=list(map(int,get(*cmd,selected,arch,path,str(mode),str(n),str(addr)).split()))
        assert len(row)==6 and min(row[:3])>0
        return row
    timings={}
    for arch,mode in [('att-amd64',1),('att-amd64',2),('amd64',1),('amd64',0)]:
      for fixed in (True,False):
        k=arch+'/'+str(mode)+('/fixed' if fixed else '/native')
        one=[run(t,1)for t in tags];assert all(z[2:]==one[0][2:] for z in one)
        reps=max(1,math.ceil(40e6/min(z[0] for z in one)))
        truth=run('base',reps)[2:]
        rng=random.Random(k+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
        blocks=[]
        for _ in range(19):
            rng.shuffle(tags);block={}
            for t in tags+tags[::-1]:
                z=run(t,reps);assert z[2:]==truth
                v=block.setdefault(t,[0,0]);v[0]+=z[0];v[1]+=z[1]
            blocks.append(block)
        timings[k]=dict(one=one[0][2:],expected=truth,reps=reps,blocks=blocks)
        save('public-timings',timings)
