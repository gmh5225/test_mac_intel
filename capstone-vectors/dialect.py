import hashlib,math,os,random,shlex,subprocess as sp
from pathlib import Path

def build(r,w,base,build_dir,lib,ice,flags,tag):
    drv=(r/'driver.cpp').read_text();mark='  cs_insn *insn=cs_malloc(handle);'
    assert drv.count(mark)==1
    (w/'att-driver.cpp').write_text(drv.replace(mark,'  if(cs_option(handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT)!=CS_ERR_OK) return 4;\n'+mark))
    sp.run(['clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'att-driver.cpp','-o',w/'att-driver.o'],check=True)
    row=next(c for c in __import__('json').loads((build_dir/'compile_commands.json').read_text()) if Path(c['file']).name=='X86Vex32Output.c')
    cmd=shlex.split(row['command']);cmd[cmd.index('-o')+1]=str(w/'count.o');cmd[cmd.index('-c')+1]=str(r/'miss-count.c')
    sp.run(cmd+['-I',base],check=True,cwd=row['directory'])
    sp.run(['clang++',w/'att-driver.o',lib,ice,*flags,'-o',w/('att-'+tag)],check=True)
    sp.run(['clang++',w/'att-driver.o',w/'count.o','-Wl,--wrap=X86_decodeOutputMiss32',lib,ice,*flags,'-o',w/('count-'+tag)],check=True)

def measure(w,cases,save):
    tags=['prior','now'];images={t:(w/('att-'+t)).read_bytes()for t in tags};target=w/'att-pair'
    size=max(map(len,images.values()));blobs={t:v.ljust(size,bytes(1)) for t,v in images.items()};blocks=[i for i in range(0,size,4096) if blobs['prior'][i:i+4096]!=blobs['now'][i:i+4096]]
    target.write_bytes(blobs['prior']);target.chmod(0o755);ino=target.stat().st_ino;checked=set();out={}
    cpu=os.uname().machine
    for name,(mode,blob,ext,bits) in cases.items():
        if bits!='32' or not mode:continue
        args=lambda exe,reps:['setarch',cpu,'-R',exe,'private',str(mode),str(reps),blob,ext,bits]
        counts={};expect={}
        for tag in tags:
            p=sp.run(args(w/('count-'+tag),1),capture_output=True,text=True,check=True)
            counts[tag]=int(p.stderr.strip());expect[tag]=list(map(int,p.stdout.split()))[2:]
        assert expect['now']==expect['prior'] and counts['prior']==2*sum(expect['prior'][:2]) and counts['now']==(0 if cpu=='x86_64' else counts['prior']),(name,expect,counts)
        def run(tag,reps):
            with target.open('r+b',buffering=0)as f:
                for i in blocks:f.seek(i);data=blobs[tag][i:i+4096];assert f.write(data)==len(data)
            if tag not in checked:assert target.read_bytes()==blobs[tag];checked.add(tag)
            assert target.stat().st_ino==ino
            return list(map(int,sp.check_output(args(target,reps)).split()))
        warm=[run(t,1)for t in tags];assert all(v[2:]==expect['prior'] for v in warm)
        n=max(1,math.ceil(16e6/min(v[0] for v in warm)));ref=run('prior',n)[2:]
        # The uninstrumented controls use the same executable path, inode and process arguments.
        order=['prior','now','prior-copy','now-copy'];rng=random.Random('dialect/'+name);samples=[]
        for _ in range(21):
            rng.shuffle(order);row={}
            for t in order+order[::-1]:
                v=run(t.split('-')[0],n);assert v[2:]==ref
                totals=row.setdefault(t,[0,0]);totals[0]+=v[0];totals[1]+=v[1]
            samples.append(row)
        out[name]=dict(reps=n,once=expect,secondary_calls=counts,cycles=samples);save('att-programs',out)
    assert len(out)==6 and len(checked)==2
    save('dialect-images',dict(inode=ino,hashes={t:hashlib.sha256(v).hexdigest()for t,v in images.items()}))

