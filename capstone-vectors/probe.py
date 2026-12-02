"""Attribute memory references to their actual Release instructions."""
from collections import Counter,defaultdict
from pathlib import Path
import hashlib,json,os,platform,subprocess as sp
from sites import layout,classify

def read(dump,exe):
    fields=None;edge=False;current='';symbol='';totals=None
    global_counts=[0,0,0];op_counts=defaultdict(lambda:[0,0,0]);units=defaultdict(lambda:[0,0,0])
    for line in dump.open():
        if line.startswith('positions:'):
            assert line.split()[1:]==['instr']
        elif line.startswith('events:'):
            ev=line.split()[1:];fields=[ev.index(k) for k in ('Ir','Dr','Dw')]
        elif line.startswith('ob='):current=line[3:].rstrip()
        elif line.startswith('fn='):symbol=line[3:].strip().split("'")[0]
        elif line.startswith(('calls=','jump=','jcnd=')):edge=True
        elif line.startswith('totals:'):
            ev=list(map(int,line.split()[1:]));totals=[ev[i] if i<len(ev) else 0 for i in fields]
        elif line and line[0].isdigit():
            if edge:edge=False;continue
            loc,*s=line.split();ev=[int(s[i]) if i<len(s) else 0 for i in fields]
            key=('client' if current==str(exe) else Path(current).name or 'unknown')+'/'+symbol
            fn=units[key]
            for i,v in enumerate(ev):global_counts[i]+=v;fn[i]+=v
            if current==str(exe) and symbol in ('decodeInstructionFull','getModRMDecision','readOperands','readModRM','getNonLongVectorID'):
                cell=op_counts[symbol,int(loc,0)]
                for i,v in enumerate(ev):cell[i]+=v
    assert totals==global_counts and totals[0]>0
    return units,op_counts

def collect(r,w,src,build,lib,iced,flags,save,m,cases):
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    q=json.loads((r/'source.json').read_bytes());host=platform.machine()
    expected=json.loads((r/'expected.json').read_bytes())[host]
    _,code,idx,bits=cases['putty-32-0.85/2'];epoch=w/'epoch.so'
    get('clang','-std=c11','-O2','-shared','-fPIC',r/'epoch.c','-ldl','-o',epoch)
    get('clang++','-O3','-DNDEBUG','-std=c++17','-I',src,'-I',src/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    data={};descs={};oracle=None
    for stage,desc in q.items():
        get('git','-C',src,'read-tree','--reset','-u',q['base']['tree'])
        if stage!='base':
            patch=r/(stage+'.patch');assert sha(patch)==desc['sha256']
            get('git','-C',src,'apply','--index',patch)
        assert get('git','-C',src,'write-tree')==desc['tree']
        get('cmake','--build',build,'--parallel','4','--target','capstone_static')
        exe=w/('att-'+stage);score=w/('score-'+stage)
        get('clang++',w/'att.o',lib,iced,*flags,'-o',exe)
        get('clang++',w/'driver.o',lib,iced,*flags,'-o',score)
        descs[stage]=dict(archive=sha(lib),att=sha(exe),score=sha(score))
        if stage in ('base','once'):
            assert descs[stage]['att']==expected[stage]['att']['file'] and descs[stage]['score']==expected[stage]['score']['file']
        bias,owner,dis=layout(exe)
        path=w/'probe.out';one=None
        for n in (1,2):
            args=[exe,'capstone','2',str(n),code,idx,bits]
            truth=list(map(int,get(*args).split()))[2:]
            if oracle is None:oracle=truth
            assert truth[:2]==[n*v for v in oracle[:2]]
            call=['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(path),*args]
            z=sp.run(call,env=dict(os.environ,LD_PRELOAD=str(epoch)),capture_output=True,text=True,timeout=360)
            if z.returncode or z.stderr.count('decoder-profile-edges=2')!=1:raise RuntimeError(z.stderr[-2500:])
            assert list(map(int,z.stdout.split()))[2:]==truth
            dump=w/'probe.out.1';current=read(dump,exe);dump.unlink();path.unlink()
            if n==1:one=current
        f1,c1=one;f2,c2=current;zero=[0,0,0]
        units={k:[a-b for a,b in zip(f2.get(k,zero),f1.get(k,zero))] for k in f2.keys()|f1.keys()}
        anchored={delta:sum(a[0] for (name,pc),a in c2.items() if owner(pc+delta) and owner(pc+delta)[0]==name) for delta in {0,bias}}
        adjust=max(anchored,key=anchored.get)
        assert anchored[adjust]>0 and (len(anchored)==1 or anchored[adjust]>4*min(anchored.values())),anchored
        functions=defaultdict(list);attribution=defaultdict(list)
        for name,raw in sorted(c2.keys()|c1.keys()):
            pc=raw+adjust;belongs=owner(pc);asm=dis.get(pc)
            delta=[x-y for x,y in zip(c2.get((name,raw),zero),c1.get((name,raw),zero))]
            if delta==zero:continue
            if belongs and belongs[0]==name and asm is not None:
                functions[name].append([pc-belongs[1],asm,classify(asm,host),*delta])
            else:
                attribution[name].append([hex(pc),belongs,asm,*delta])
        for name in functions.keys()|attribution.keys():
            assert [sum(v[3+i] for v in functions.get(name,[]))+sum(v[3+i] for v in attribution.get(name,[])) for i in range(3)]==units['client/'+name]
        data[stage]=dict(checks=truth,units=units,functions=functions,other_attribution=attribution,anchored=anchored)
        save('sites',data);save('images',descs)
    save('complete',dict(complete=True,stages=descs,source=q,isa=host,oracle=oracle))

