import os,subprocess as sp
from costs import events,parse
def collect(r,w,cases,save):
    so=w/'mask-epoch.so';sp.run(['clang','-std=c11','-shared','-fPIC','-O2',r/'epoch.c','-ldl','-o',so],check=True)
    rows={}
    for sample,api in [('libmvec-amd64','private'),('libmvec-amd64','capstone'),('libssl3t64-amd64','private')]:
        _,f,index,bits=cases[sample+'/2']
        for tag in ('base','entry','records'):
            exe=w/('score-'+tag);epochs=[];expected=[]
            for reps in (1,2):
                args=[exe,api,'2',str(reps),f,index,bits];truth=list(map(int,sp.check_output(args,text=True).split()))[2:];pf=w/'counter.profile'
                job=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*args],capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(so)),timeout=450)
                assert job.returncode==0 and 'decoder-profile-edges=2' in job.stderr and list(map(int,job.stdout.split()))[2:]==truth,(sample,tag,job.stderr[-1200:])
                dump=pf.with_suffix('.profile.1');epochs.append(parse(dump,exe));expected.append(truth);dump.unlink();pf.unlink()
            (a,fa,ea),(b,fb,eb)=epochs;assert expected[1][0]==expected[0][0]*2
            owners={f:{k:fb[f][k]-fa[f][k] for k in events} for f in fa.keys()|fb.keys()};total={k:b[k]-a[k] for k in events}
            assert all(v==sum(x[k] for x in owners.values()) for k,v in total.items())
            terms=('strlen','mnemonic','vector_element_size','X86_postprinter','SStream_extract_mnem_opstr')
            rows[sample+'/'+api+'/'+tag]=dict(totals=total,oracle=expected,
                functions={f:v for f,v in owners.items() if any(t in f for t in terms)},
                calls={e:eb[e]-ea[e] for e in ea.keys()|eb.keys() if any(t in e for t in terms) and eb[e]>ea[e]})
            save('mask-costs',rows)

