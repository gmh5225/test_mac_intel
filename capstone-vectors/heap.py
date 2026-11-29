from pathlib import Path
import hashlib,math,os,random,subprocess as sp
def measure(w,cases,save):
    image={n:(w/(n+'-linked')).read_bytes() for n in ('base','fixed')};size=max(map(len,image.values()))
    padded={n:body.ljust(size,b'\0') for n,body in image.items()};pages=[i for i in range(0,size,4096) if padded['base'][i:i+4096]!=padded['fixed'][i:i+4096]]
    path=w/'heap-runner';path.write_bytes(padded['base']);path.chmod(0o755);inode=path.stat().st_ino;current=None;seen=set()
    rows={'base':('base',15289,0),'grown':('base',15289,8),'fixed':('fixed',15297,0),'larger':('fixed',15297,8)}
    layouts={};timings={}
    def visit(stage,route,mode,n,blob,ext,bits,trace=False):
        nonlocal current
        lib,count,extra=rows[stage.split('/')[0]]
        if lib!=current:
            with path.open('r+b',buffering=0) as dst:
                for i in pages:
                    dst.seek(i);part=padded[lib][i:i+4096];assert dst.write(part)==len(part)
            assert path.stat().st_ino==inode
            if lib not in seen:assert path.read_bytes()==padded[lib];seen.add(lib)
            current=lib
        env=dict(os.environ,CS_LOOKUP_ROWS=str(count),CS_LOOKUP_PADDING=str(extra),CS_LOOKUP_TRACE=str(int(trace)))
        q=sp.run(['setarch',os.uname().machine,'-R',path,route,str(mode),str(n),blob,ext,str(bits)],env=env,capture_output=True,text=True,check=True)
        value=list(map(int,q.stdout.split()))
        if trace:
            ptr=list(map(int,q.stderr.split()));assert len(ptr)==7 and ptr[:2]==[count,extra] and min(ptr[2:6])>0 and bool(ptr[6])==(mode==2)
            return value,ptr
        assert not q.stderr
        return value
    tags=[k+s for k in rows for s in ('','/copy')]
    for k,(mode,blob,ext,bits) in cases.items():
        if mode not in (1,2) or k.split('/')[0] not in ('putty-32-0.85','putty-64-0.85','libmvec-amd64'):continue
        for route in ('capstone','private'):
            key=route+'/'+k;args=(blob,ext,bits);warmed={t:visit(t,route,mode,1,*args,True) for t in tags}
            assert len({tuple(v[0][2:]) for v in warmed.values()})==1 and all(warmed[t][1]==warmed[t+'/copy'][1] for t in rows)
            layouts[key]={t:warmed[t][1]for t in rows}
            n=max(1,math.ceil(12e6/min(v[0][0] for v in warmed.values())))
            expect=visit('base',route,mode,n,*args)[2:];rng=random.Random('canonical-heap/'+key);blocks=[]
            for _ in range(35):
                rng.shuffle(tags);block={}
                for t in tags+tags[::-1]:
                    v=visit(t,route,mode,n,*args);assert v[2:]==expect
                    total=block.setdefault(t,[0,0]);total[0]+=v[0];total[1]+=v[1]
                blocks.append(block)
            timings[key]=dict(reps=n,check=expect,cycles=blocks)
            save('heap-timings',timings);save('addresses',layouts)
    assert len(timings)==12 and seen==set(image)
    save('heap-images',dict(inode=inode,pages=len(pages),hashes={k:hashlib.sha256(v).hexdigest()for k,v in image.items()}))

