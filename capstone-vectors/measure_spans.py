import math,os,random,shutil,subprocess as sp

def measure(w,cases,save):
    tables={};work={}
    cpu=os.uname().machine;prefix=['setarch',cpu,'-R']
    for key,(mode,blob,ranges,bits) in cases.items():
        if mode not in (1,2):continue
        def argv(tag,reps):
            return [w/('stock' if tag.startswith('stock-') else 'experiment'),tag.removeprefix('stock-'),str(mode),str(reps),blob,ranges,str(bits)]
        def get(tag,reps):
            vals=list(map(int,sp.check_output(prefix+argv(tag,reps),text=True).split()))
            assert len(vals)==6 and min(vals[:2])>0
            return vals
        names=['private','capstone','outer','inner','generic-outer','generic-inner','fast','stock-private','stock-capstone']
        warm={t:get(t,1) for t in names};cap=warm['private'][2:]
        for group in (('private','outer','inner','stock-private'),('capstone','generic-outer','generic-inner','stock-capstone')):
            assert all(warm[t][2:]==warm[group[0]][2:] for t in group),(key,group,warm)
        assert all(v[2:5]==cap[:3] for v in warm.values()),(key,warm)
        reps=max(1,math.ceil(12e6/min(v[0]for v in warm.values())))
        ref={t:get(t,reps)[2:]for t in names}
        order=list(names);rng=random.Random('bounded-text-span/'+key);rows=[]
        for i in range(17):
            rng.shuffle(order);row={}
            for t in order+order[::-1]:
                v=get(t,reps);assert v[2:]==ref[t]
                z=row.setdefault(t,[0,0]);z[0]+=v[0];z[1]+=v[1]
            rows.append(row)
        tables[key]=dict(cycles=rows,results=ref,reps=reps);save('loop-timings',tables)
        if key.split('/')[0] in ('putty-32-0.85','libmvec-amd64') and shutil.which('perf'):
            counts={}
            for t in ('outer','inner','generic-outer','generic-inner','fast'):
                p=sp.run(prefix+['perf','stat','-e','instructions:u','-x',',','--']+argv(t,reps),text=True,capture_output=True)
                lines=[s.split(',')for s in p.stderr.splitlines() if ',instructions' in s]
                if p.returncode or not lines or not lines[0][0].strip().isdigit():
                    counts['unavailable']=p.stderr.strip()[:500];break
                counts[t]=int(lines[0][0])
            work[key]=counts;save('loop-work',work)
        print('Verified',key,flush=True)
