from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice,flags,save,m,cases):
    read=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*args):return sp.check_output(args,text=True).strip()
    def run(*args):sp.run(args,check=True)
    src=read(r/'source.json');stages=tuple(src['variants']);assert stages==('base','memory','entry','transfers')
    assert platform.machine()=='x86_64'
    run('clang++','-DNDEBUG','-O3','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    images={};assembly={};peers=read(r/'arm-programs.json')
    for tag,node in src['variants'].items():
        run('git','-C',base,'read-tree','--reset','-u',src['base']['tree'])
        patch=r/('stage-'+tag+'.patch');assert sha(patch)==node['sha256'];run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':baseline=objs
        assert set(objs)==set(baseline)
        changed=sorted(n for n,h in objs.items() if h!=baseline[n])
        assert changed==([] if tag=='base' else ['X86MemoryFallback32.c.o'])
        images[tag]=dict(archive=sha(lib),changed=changed)
        if tag in ('base','memory'):assert images[tag]['archive']==peers[tag]
        for stem in ('score','att'):
            exe=w/(stem+'-'+tag);run('clang++',w/('driver.o' if stem=='score' else 'att.o'),lib,ice,*flags,'-o',exe)
            shutil.copyfile(exe,w/(exe.name+'-copy'));images[tag][stem]=sha(exe)
        sym='X86_decodeOutputMiss32';raw=get('objdump','-M','intel','-d','--disassemble='+sym,w/('score-'+tag));head=raw.partition('<'+sym+'>:');assert head[1]
        assembly[tag]=head[2].strip().splitlines()
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
        if tag=='base':
            from entry_counts import instrument
            instrument(r,w,base,build,lib)
    save('images',images);save('miss-entry-assembly',assembly)
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,[w/'base.so',w/'transfers.so'],get,read(r/'published-panels.json'),'score-transfers');save('pe32-panels',panels)
    from entry_counts import measure
    measure(r,w,base,cases,save)
    inputs=['cpython-pe32','jpeg-avx2-i386','putty-32-0.85','lzma-pe32','libssl3t64-i386']
    # Compare records through public and fixed iterators before using a timing.
    records={}
    for name in inputs:
        _,f,ix,bits=cases[name+'/0'];assert bits=='32'
        for tag in stages[1:]:
            rows=[list(map(int,get(w/'pe32-real-full',w/'base.so',w/(tag+'.so'),f,ix,bits,str(mode)).split())) for mode in range(8)]
            assert all(row[0]>0 for row in rows);records.setdefault(name,{})[tag]=rows
    save('records',records)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});targets={k:FixedProgram(w,k,save) for k in ('score','att')};timings={}
    for name in inputs:
        for stem,mode in [('score',0),('score',1),('score',2),('att',1),('att',2)]:
            _,f,ix,bits=cases[name+'/'+str(mode)];labels=[(s,copy) for s in stages for copy in ('','-copy')]
            def visit(t,n):
                exe=targets[stem].select(t[0]+t[1]);v=list(map(int,get('setarch','x86_64','-R',exe,'private',str(mode),str(n),f,ix,bits).split()));assert min(v[:2])>0;return v
            reps=1;first=[visit(t,reps) for t in labels]
            while min(v[0] for v in first)<25000:reps*=4;first=[visit(t,reps) for t in labels]
            reps=max(1,math.ceil(6e6*reps/min(v[0] for v in first)));expected=visit(labels[0],reps)[2:];key=stem+'/'+name+'/'+str(mode)
            rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']);blocks=[]
            for _ in range(17):
                rng.shuffle(labels);block={}
                for t in labels+labels[::-1]:
                    v=visit(t,reps);assert v[2:]==expected
                    cell=block.setdefault(t[0]+t[1],[0,0]);cell[0]+=v[0];cell[1]+=v[1]
                blocks.append(block)
            timings[key]=dict(blocks=blocks,expected=expected,reps=reps);save('timings',timings)
    save('complete',dict(complete=True,source=src,images=images,iced=m['iced_revision'],cases=len(timings)))
