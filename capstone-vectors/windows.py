"""Time disjoint real windows matched on the total number of ordinary decodes at exactly 64 records."""
from collections import defaultdict
from pathlib import Path
import hashlib,json,math,os,platform,random,subprocess as sp

KINDS=('legacy-memory','legacy-other','vex','evex')
def pairs(windows,i):
    strata=defaultdict(list)
    for v in windows:strata[v[3]].append(v)
    pool=[]
    for full,items in strata.items():
        order=sorted(items,key=lambda v:(v[4+i],v[0]))
        for a,b in zip(order[:len(order)//2],reversed(order)):
            if a[4+i]>=b[4+i]:break
            pool.append((a,b))
    pool.sort(key=lambda pair:(pair[0][0],pair[1][0]))
    size=min(64,len(pool))
    return [pool[(2*i+1)*len(pool)//(2*size)] for i in range(size)]

def measure(r,w,base,build,lib,flags,save,cases,anchor):
    run=lambda *a:sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    exe=w/'score-base';assert sha(exe)==anchor['score'] and sha(lib)==anchor['archive']
    isa=platform.machine();os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    cc=base/'cs.c';orig=cc.read_text();marker='MCInst_InitX86(&mci);';assert orig.count(marker)==1
    try:
        cc.write_text(orig.replace(marker,'extern unsigned long long path_count[5]; ++path_count[2]; '+marker))
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        run('clang++','-std=c++17','-O2','-I',base,'-I',base/'include',r/'classify.cpp',lib,*flags,'-o',w/'classify')
    finally:
        cc.write_text(orig);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    assert sha(lib)==anchor['archive'] and sha(exe)==anchor['score']
    names=['libmvec-amd64','putty-32-0.85','putty-64-0.85','openssl-ifma','jpeg-avx2-i386','cpython-pe32','sqlite-pe32','libssl3t64-i386']
    sample={};times={};sources={}
    for name in names:
        _,raw,source,bits=cases[name+"/0"];bits=str(bits)
        for mode in (1,2):
            out=get(w/"classify",raw,source,bits,str(mode)).splitlines();windows=[]
            for line in out[:-1]:
                tag,width,off,n,ip,full,*counts=line.split()
                v=tuple(map(int,[off,n,ip,full,*counts]));assert tag=='w' and width=='64' and len(v)==8 and sum(v[4:])==v[3]
                windows.append(v)
            assert out[-1].startswith('total ')
            sourcekey=name+"/"+str(mode)
            sources[sourcekey]=dict(program=sha(Path(raw)),extents=sha(Path(source)),total=list(map(int,out[-1].split()[1:])),eligible=len(windows))
            keep=[];end=0
            for v in sorted(windows):
                if v[0]>=end:
                    keep.append(v);end=v[0]+v[1]
            sources[sourcekey]['nonoverlapping']=len(keep)
            for i,kind in enumerate(KINDS):
                key=name+'/'+kind+'/'+str(mode);pool=pairs(keep,i)
                if len(pool)<8:
                    sample[key]=dict(pairs=len(pool),timed=False);continue
                paths=[];groups={}
                for label,idx in [('low',0),('high',1)]:
                    chosen=sorted(v[idx] for v in pool);path=w/('cohort-'+label);paths.append(path)
                    path.write_text(''.join(f'{v[0]} {v[1]} {v[2]}\n' for v in chosen))
                    audit=get(exe,'audit','0','1',raw,path,bits).splitlines()
                    for v,line in zip(chosen,audit,strict=True):assert list(map(int,line.split()))==[*v[:3],64,64,v[1]]
                    groups[label]=dict(extents=sha(path),instructions=len(chosen)*64,full=sum(v[3] for v in chosen),
                        counts=[sum(v[n] for v in chosen) for n in range(4,8)],offsets=[v[0] for v in chosen])
                lo,hi=groups.values()
                assert lo['full']==hi['full'] and lo['counts'][i]<hi['counts'][i] and not set(lo['offsets'])&set(hi['offsets'])
                sample[key]=dict(pairs=len(pool),timed=True,groups=groups)
                k=key;labels=[(eng,group) for eng in ('private','fast','capstone') for group in (0,1)]
                def visit(t,n):
                    result=list(map(int,get('setarch',isa,'-R',exe,t[0],str(mode),str(n),raw,paths[t[1]],bits).split()))
                    assert min(result[:2])>0 and result[2:4]==[n*len(pool)*64,0]
                    return result
                one={t:visit(t,1) for t in labels};reps=max(1,math.ceil(5e6/min(z[0] for z in one.values())))
                records={t:visit(t,reps)[2:] for t in labels}
                assert all(len({tuple(records[eng,idx][:3]) for eng in ('private','fast','capstone')})==1 for idx in (0,1))
                rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+k);blocks=[]
                for _ in range(15):
                    order=labels[:];rng.shuffle(order);b={}
                    for t in order+order[::-1]:
                        z=visit(t,reps);assert z[2:]==records[t]
                        pair=b.setdefault(t[0]+'/'+('low','high')[t[1]],[0,0]);pair[0]+=z[0];pair[1]+=z[1]
                    blocks.append(b)
                times[k]=dict(reps=reps,blocks=blocks);save('times',times)
        save('sample',sample);save('sources',sources)
    assert len(sources)==16 and len(times)>=8
    save('complete',dict(complete=True,cases=len(times),source=anchor,program=sha(exe)))

