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

def collect(r,w,save,cases):
    hashes={st:hashlib.sha256((w/('score-'+st)).read_bytes()).hexdigest() for st in ('base','profile')}
    measured=json.loads((r/'measured.json').read_bytes())
    assert all(hashes[k]==measured['programs'][k] for k in hashes)
    so=w/'epoch.so';sp.run(['clang','-std=c11','-O2','-fPIC','-shared',r/'epoch.c','-ldl','-o',so],check=True)
    runs={}
    from sites import describe,capture,summarize
    import re
    sites={}
    for stage in ('profile',):
        exe=w/('score-'+stage);index_code=describe(exe)
        plan=[(sample,str(mode),api,'buffer') for sample in ('libmvec-amd64','sqlite-pe32','openssl-ifma') for mode in (1,2) for api in ('private','fast')]
        for sample,mode,api,kind in plan:
            _,raw,index,bits=cases[sample+'/0'];epochs=[];results=[];pc_epochs=[]
            case=sample+'/'+mode+'/'+kind
            for n in (1, 2):
                args=[exe,api,str(mode),str(n),raw,index,bits,str({"null":1,"buffer":2,"digest":3}[kind])]
                oracle=list(map(int,sp.check_output(args,text=True).split()))[2:]
                pf=w/'counter.profile'
                q=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*args],
                         capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(so)),timeout=500)
                assert q.returncode==0 and q.stderr.count('decoder-profile-edges=2')==1 and list(map(int,q.stdout.split()))[2:]==oracle,(q.returncode,q.stderr[-1200:])
                dump=pf.with_suffix('.profile.1')
                bias=re.findall(r'^main-load-bias=([0-9a-f]+)$',q.stderr,re.M)
                assert bias,(args,q.stderr[-1600:])
                pc_epochs.append(capture(dump,exe,index_code,int(bias[-1],16)))
                epochs.append(parse(dump,exe));results.append(oracle);dump.unlink();pf.unlink()
            (ta,fa,ea),(tb,fb,eb)=epochs
            assert results[1][0]==2*results[0][0]
            functions={name:{k:fb[name][k]-fa[name][k] for k in events} for name in fa.keys()|fb.keys()}
            exclusive=functions
            assert sum(v['Ir'] for v in exclusive.values())==tb['Ir']-ta['Ir']
            functions=dict(sorted(exclusive.items(),key=lambda item:-item[1]['Ir']))
            edges=dict(sorted(((name,eb[name]-ea[name]) for name in eb.keys()|ea.keys() if eb[name]>ea[name]),key=lambda item:-item[1]))
            runs['/'.join((stage,api,case))]=dict(records=results[0][0],oracle=results[0],totals={k:tb[k]-ta[k] for k in events},functions=functions,calls=edges)
            key='/'.join((stage,api,case));sites[key]=summarize(*pc_epochs,index_code)
            save('sites',sites);save('costs',runs)
    assert len(runs)==len(sites)==12
    return runs
