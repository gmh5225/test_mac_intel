"""Collect exclusive guest events for repeated traversals of the same real ranges."""
from pathlib import Path
import os, subprocess as sp
from costs import events,parse

def collect(r,w,exe,raw,index,bits,mode,case,group,records,save,profiles):
    seen=None
    for engine in ('private','fast','capstone'):
        epochs=[]
        for reps in (1,2):
            args=[exe,engine,str(mode),str(reps),raw,index,str(bits)]
            direct=list(map(int,sp.check_output(args,text=True).split()))[2:]
            if reps==1:
                if seen is None:seen=direct[:3]
                assert direct[:3]==seen
            assert direct[:2]==[reps*records,0]
            base=w/'time.profile';dump=w/'time.profile.1'
            q=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(base),*args],
                     env=dict(os.environ,LD_PRELOAD=str(w/'epoch.so')),capture_output=True,text=True,timeout=360)
            assert q.returncode==0 and q.stderr.count('decoder-profile-edges=2')==1,(q.returncode,q.stderr[-1000:])
            assert list(map(int,q.stdout.split()))[2:]==direct
            epochs.append(parse(dump,exe))
            dump.unlink();base.unlink()
        (a,fa,ea),(b,fb,eb)=epochs
        functions={f:{k:fb[f][k]-fa[f][k] for k in events} for f in fa.keys()|fb.keys()}
        totals={k:b[k]-a[k] for k in events}
        assert all(sum(row[k] for row in functions.values())==totals[k] for k in events)
        profiles[case+'/'+group+'/'+engine]=dict(records=records,totals=totals,functions={f:v for f,v in functions.items() if any(v.values())},edges={f:eb[f]-ea[f] for f in eb.keys()|ea.keys() if eb[f]>ea[f]},boundaries=seen)
        save('profiles',profiles)

