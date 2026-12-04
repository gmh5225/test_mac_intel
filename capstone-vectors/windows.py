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
    ref=json.loads((r/'controls.json').read_bytes())['samples'];names=[k for k in names if any(x.startswith(k+'/') for x in ref)]
    run('clang','-std=c11','-O2','-fPIC','-shared',r/'epoch.c','-ldl','-o',w/'epoch.so')
    from profile_family import collect
    sample={};sources={};profiles={}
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
                key=name+'/'+kind+'/'+str(mode)
                if key not in ref:continue
                pool=pairs(keep,i)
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
                assert sample[key]==ref[key]
                for idx,g in enumerate(('low','high')):collect(r,w,exe,raw,paths[idx],bits,mode,key,g,len(pool)*64,save,profiles)
        save('sample',sample);save('sources',sources)
    assert len(sources)==2*len(names) and len(profiles)==6*len(ref)
    save('complete',dict(complete=True,cases=len(profiles),source=anchor,program=sha(exe)))
