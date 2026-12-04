from collections import defaultdict
from pathlib import Path
import hashlib,json,math,os,platform,random,statistics,subprocess as sp

def measure(r,w,base,build,lib,flags,save,cases):
    def get(*args):return sp.check_output(args,text=True).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    run=lambda *a:sp.run(a,check=True)
    frozen=json.loads((r/'measured-base.json').read_bytes());controls=json.loads((r/'window-controls.json').read_bytes())
    exe=w/'runner';assert sha(exe)==frozen['score'] and sha(lib)==frozen['archive']
    source=base/'cs.c';old=source.read_text();mark='MCInst_InitX86(&mci);'
    assert old.count(mark)==1
    source.write_text(old.replace(mark,'extern unsigned long long path_count[5]; ++path_count[2]; '+mark))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    counter=w/'classify';run('clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/'classify.cpp',lib,*flags,'-o',counter)
    isa=platform.machine();assert isa=='x86_64'
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    evidence={};timings={}
    for name,expected in controls.items():
        mode,raw,original,bits=cases[name+'/0'];assert mode==0
        by_size=defaultdict(list);lines=get(counter,raw,original,str(bits)).splitlines()
        assert lines[-1].split()[0]=='total' and list(map(int,lines[-1].split()[1:]))==expected,(name,lines[-1],expected)
        for line in lines[:-1]:
            word,width,off,n,ip,count=line.split();assert word=='w'
            by_size[int(width)].append(tuple(map(int,(off,n,ip,count))))
        for width in (64,256):
            windows=sorted(by_size[width],key=lambda v:(v[-1],v[0]))
            key=f'{name}/{width}';row=evidence[key]=dict(eligible=len(windows),eligible_instructions=len(windows)*width,
                file_sha=sha(Path(raw)),source_ranges_sha=sha(Path(original)),groups={})
            if len(windows)<8:continue
            quarter=len(windows)//4
            for label,pool in [('low',windows[:quarter]),('high',windows[-quarter:])]:
                n=min(64,len(pool))
                chosen=sorted(pool[(2*i+1)*len(pool)//(2*n)] for i in range(n))
                path=w/'window-extents';path.write_text(''.join(f'{off} {size} {ip}\n' for off,size,ip,count in chosen))
                audit=get(exe,'audit','0','1',raw,path,str(bits)).splitlines()
                for (off,size,ip,_),line in zip(chosen,audit,strict=True):
                    assert list(map(int,line.split()))==[off,size,ip,width,width,size],(name,line,width)
                row['groups'][label]=dict(windows=n,instructions=n*width,full=sum(v[-1] for v in chosen),
                    min_full=min(v[-1] for v in chosen),max_full=max(v[-1] for v in chosen),extents_sha=sha(path))
                for text_mode in (1,2):
                    workload=f'{key}/{label}/{text_mode}';engines=['private','capstone','fast','iced']
                    def visit(engine,reps):
                        v=list(map(int,get('setarch',isa,'-R',exe,engine,str(text_mode),str(reps),raw,path,str(bits)).split()))
                        assert len(v)==6 and min(v[:2])>0 and v[2:4]==[reps*n*width,0],(workload,engine,v)
                        return v
                    first={e:visit(e,1) for e in engines};assert len({tuple(v[2:5]) for v in first.values()})==1
                    reps=max(1,math.ceil(6e6/min(v[0] for v in first.values())))
                    truths={e:visit(e,reps)[2:] for e in engines};assert len({tuple(v[:3]) for v in truths.values()})==1
                    blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+workload)
                    for _ in range(15):
                        rng.shuffle(engines);block={}
                        for e in engines+engines[::-1]:
                            v=visit(e,reps);assert v[2:]==truths[e]
                            pair=block.setdefault(e,[0,0]);pair[0]+=v[0];pair[1]+=v[1]
                        blocks.append(block)
                    timings[workload]=dict(reps=reps,one={e:v[2:] for e,v in first.items()},blocks=blocks);save('window-times',timings)
            save('window-samples',evidence)
    assert sha(exe)==frozen['score'] and len(timings)>=16
    save('complete',dict(complete=True,program=sha(exe),archive=frozen['archive'],workloads=len(timings),source=json.loads((r/'source.json').read_bytes())['base']))

