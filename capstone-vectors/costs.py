import hashlib,json,os,platform,subprocess as sp
from collections import Counter,defaultdict
from pathlib import Path

events=('Ir','Dr','Dw','I1mr','D1mr','D1mw','Bc','Bcm','Bi','Bim')
def parse(path,exe):
    obj=fn=owner=target=''
    column={}
    skip=False
    total={}
    byfunc=defaultdict(Counter)
    edges=Counter()
    for raw in path.open():
        line=raw.rstrip()
        if line.startswith('events:'):
            names=line.split()[1:];column={i:k for i,k in enumerate(names)if k in events}
            assert set(column.values())==set(events)
        elif line.startswith('ob='):obj=line[3:]
        elif line.startswith('fn='):fn=line[3:].split("'")[0]
        elif line.startswith('cob='):owner=line[4:]
        elif line.startswith('cfn='):target=line[4:].split("'")[0]
        elif line.startswith('calls='):
            skip=True
            if obj==str(exe) or owner==str(exe):
                edges[fn+' -> '+target]+=int(line[6:].split()[0])
        elif line.startswith(('jump=','jcnd=')):skip=True
        elif line.startswith('totals:'):
            values=list(map(int,line.split()[1:]));total={k:values[i] if i<len(values)else 0 for i,k in column.items()}
        elif line and line[0].isdigit():
            if skip:skip=False;continue
            nums=list(map(int,line.split()[1:]));f=('program' if obj==str(exe) else Path(obj).name or 'other')+'/'+fn
            for i,k in column.items():
                if i<len(nums):byfunc[f][k]+=nums[i]
    assert total and all(sum(row[k] for row in byfunc.values())==v for k,v in total.items())
    return total,byfunc,edges

def collect(r,w,save,cases,public):
    host=platform.machine();hashes={st:hashlib.sha256((w/('score-'+st)).read_bytes()).hexdigest() for st in ('base','entry','records')};assert all(hashes[k]==json.loads((r/'qualified-images.json').read_bytes())[host][k]['score'] for k in hashes)
    so=w/'epoch.so';sp.run(['clang','-std=c11','-O2','-fPIC','-shared',r/'epoch.c','-ldl','-o',so],check=True)
    runs={}
    subjects=[('sqlite-pe32/0','capstone'),('cpython-pe32/2','private'),('libmvec-amd64/1','capstone'),('libssl3t64-i386/2','private'),('arm-ls/0','api'),('putty-32-0.85/0','api'),('jpeg-avx2-i386/1','api')]
    for stage in ('base','entry','records'):
        for case,api in subjects:
            stem='api' if api=='api' else 'score';exe=w/(stem+'-'+stage)
            assert hashlib.sha256(exe.read_bytes()).hexdigest()==json.loads((r/'qualified-images.json').read_bytes())[host][stage][stem]
            sample,mode=case.split('/');epochs=[];results=[]
            for n in (1,2):
                if api=='api':
                    arch,raw,addr=public[sample];args=[exe,arch,raw,mode,str(n),str(addr)]
                else:
                    _,raw,index,bits=cases[case];args=[exe,api,mode,str(n),raw,index,bits]
                oracle=list(map(int,sp.check_output(args,text=True).split()))[2:]
                pf=w/'counter.profile'
                q=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*args],
                         capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(so)),timeout=500)
                assert q.returncode==0 and q.stderr.count('decoder-profile-edges=2')==1 and list(map(int,q.stdout.split()))[2:]==oracle,(q.returncode,q.stderr[-1200:])
                dump=pf.with_suffix('.profile.1');epochs.append(parse(dump,exe));results.append(oracle);dump.unlink();pf.unlink()
            (ta,fa,ea),(tb,fb,eb)=epochs
            assert results[1][0]==2*results[0][0]
            functions={name:{k:fb[name][k]-fa[name][k] for k in events} for name in fa.keys()|fb.keys()}
            exclusive=functions
            assert sum(v['Ir'] for v in exclusive.values())==tb['Ir']-ta['Ir']
            functions=dict(sorted(exclusive.items(),key=lambda item:-item[1]['Ir']))
            edges=dict(sorted(((name,eb[name]-ea[name]) for name in eb.keys()|ea.keys() if eb[name]>ea[name]),key=lambda item:-item[1]))
            runs['/'.join((stage,api,case))]=dict(records=results[0][0],oracle=results[0],totals={k:tb[k]-ta[k] for k in events},functions=functions,calls=edges)
            save('costs',runs)
    assert len(runs)==21
    return runs
