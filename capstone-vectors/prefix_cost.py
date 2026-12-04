import os,re,subprocess as sp
from sites import describe,capture
from costs import parse

def collect(r,w,save,cases):
    epoch=w/'epochs.so';sp.run(['clang','-std=c11','-shared','-fPIC','-O2',r/'epoch.c','-ldl','-o',epoch],check=True)
    rows={}
    for tag in ('base','entry','records'):
        exe=w/('score-'+tag);info=describe(exe);assembly,_,pie=info
        targets={pc:inst for pc,(start,name,inst) in assembly.items() if name=='writeVexBaseMemory' and 'call' in inst and 'memcpy' in inst}
        first,={start for start,name,s in assembly.values() if name=='writeVexBaseMemory'}
        assert len(targets)=={'base':2,'entry':1,'records':0}[tag]
        for case in ('openssl-ifma','libmvec-amd64','libssl3t64-amd64'):
            _,data,idx,bits=cases[case+'/0']
            for mode in ('1','2'):
                costs=[];observed=[];oracles=[]
                for rep in (1,2):
                    cmd=[exe,'private',mode,str(rep),data,idx,bits];truth=list(map(int,sp.check_output(cmd,text=True).split()))[2:]
                    pf=w/'calls.raw';job=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*cmd],capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(epoch)),timeout=450)
                    assert job.returncode==0 and 'decoder-profile-edges=2' in job.stderr and list(map(int,job.stdout.split()))[2:]==truth
                    bias=int(re.search('main-load-bias=([0-9a-f]+)',job.stderr)[1],16)
                    dump=pf.with_name(pf.name+'.1');costs.append(parse(dump,exe)[0]);hits,_,_,_,_=capture(dump,exe,info,bias)
                    observed.append({pc:hits[pc]['Ir'] for pc in set(targets)|{first}});oracles.append(truth);dump.unlink();pf.unlink()
                a,b=costs;x,y=observed;assert oracles[1][0]==2*oracles[0][0]
                rows['/'.join((tag,case,mode))]=dict(oracle=oracles,totals={k:b[k]-a[k] for k in a},
                    writer_entries=y[first]-x[first],copy_sites={hex(pc-first):dict(assembly=s,executions=y[pc]-x[pc]) for pc,s in targets.items()})
                save('prefix-costs',rows)
