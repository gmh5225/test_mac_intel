"""Time exact native programs under a controlled initial stack displacement."""
import hashlib
import json
import math
import os
from pathlib import Path
import random
import subprocess as sp
import time
from fixed_program import FixedProgram

def measure(r,w,save,cases,images):
    expected=json.loads((r/'placement-reference.json').read_bytes())
    assert images==expected['images']
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    program=FixedProgram(w,'att',save)
    offsets=tuple(range(0,128,16))
    env={off:dict(os.environ,CAPSTONE_STACK_PAD='A'*off) for off in offsets}
    labels=['base','base-copy','records','records-copy']
    observations={}
    for key in expected['cases']:
        mode,data,index,bits=cases[key]
        def command(tag,n):
            return ['setarch','x86_64','-R',program.select(tag),'private',str(mode),str(n),data,index,bits]
        def timed(tag,n,off):
            return list(map(int,sp.check_output(command(tag,n),env=env[off],text=True).split()))
        def stack(tag,n,off):
            # This observer runs only outside the timed blocks.
            args=command(tag,n);path=str(Path(args[3]).resolve())
            with sp.Popen(args,env=env[off],stdout=sp.PIPE,text=True) as child:
                proc=Path('/proc')/str(child.pid)
                deadline=time.monotonic()+4
                pos=None
                while child.poll() is None and time.monotonic()<deadline:
                    try:
                        if os.readlink(proc/'exe')==path:
                            fields=(proc/'stat').read_text().rsplit(') ',1)[1].split()
                            pos=int(fields[25])
                            if pos:break
                    except FileNotFoundError:
                        pass
                    time.sleep(0.0002)
                raw=child.communicate(timeout=20)[0]
                assert child.returncode==0 and pos,(tag,key,off)
                return pos,list(map(int,raw.split()))[2:]
        n=1
        while True:
            ns=timed('base',n,0)[0]
            if ns>=100000:break
            n*=4
        n=max(1,math.ceil(5500000*n/ns))
        first=timed('base',n,0);want=first[2:]
        assert want[0]>0 and min(first[:2])>0
        phase={}
        for off in offsets:
            a,out=stack('base',n,off);b,other=stack('records',n,off)
            assert a==b and out==other==want,(key,off,a,b)
            phase[off]=a
        save('initial-stack-'+key.replace('/','-'),{o:v%4096 for o,v in phase.items()})
        blocks={o:[] for o in offsets}
        rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
        for _ in range(17):
            sequence=list(offsets);rng.shuffle(sequence)
            for off in sequence:
                order=list(labels);rng.shuffle(order);row={}
                for label in order+order[::-1]:
                    v=timed(label,n,off)
                    assert min(v[:2])>0 and v[2:]==want
                    t=row.setdefault(label,[0,0]);t[0]+=v[0];t[1]+=v[1]
                blocks[off].append(row)
        observations[key]=dict(n=n,answer=want,stack_page_offset={o:v%4096 for o,v in phase.items()},blocks=blocks,
                               data=hashlib.sha256(Path(data).read_bytes()).hexdigest(),index=hashlib.sha256(Path(index).read_bytes()).hexdigest())
        save('placement-time',observations)
