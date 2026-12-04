from pathlib import Path
import os,subprocess as sp
from costs import parse,events
def collect(r,w,save,files):
    so=w/'epoch.so';sp.run(['clang','-std=c11','-shared','-fPIC','-O2',r/'epoch.c','-ldl','-o',so],check=True);rows={}
    for key,mode in [('arm-ls',0),('riscv64-ls',2),('putty-32-0.85',0),('libmvec-amd64',1)]:
        arch,path,addr=files[key]
        for tag in ('base','entry','records'):
            exe=w/('api-'+tag);exe.chmod(0o755);epochs=[];seen=[]
            for n in (1,2):
                a=[exe,arch,path,str(mode),str(n),str(addr)]
                exact=list(map(int,sp.check_output(a,text=True).split()))[2:];pf=w/'counter.profile'
                job=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*a],capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(so)),timeout=420)
                assert job.returncode==0 and 'decoder-profile-edges=2' in job.stderr and list(map(int,job.stdout.split()))[2:]==exact,(key,tag,job.stderr[-1800:])
                dump=pf.with_suffix('.profile.1');epochs.append(parse(dump,exe)[:2]);seen.append(exact);dump.unlink();pf.unlink()
            (a,fa),(b,fb)=epochs
            assert seen[1][:2]==[2*x for x in seen[0][:2]]
            owners={f:{k:fb[f][k]-fa[f][k] for k in events} for f in fa.keys()|fb.keys()};tot={k:b[k]-a[k] for k in events}
            assert all(x==sum(t[k] for t in owners.values()) for k,x in tot.items())
            rows[f'{key}/{mode}/{tag}']=dict(totals=tot,accepted=seen[0][0],rejected=seen[0][1],oracles=seen,hot={f:v for f,v in sorted(owners.items(),key=lambda p:-p[1]['Ir'])[:32]})
            save('link-costs',rows)

