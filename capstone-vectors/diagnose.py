"""Attribution only. Keep public scoring binaries, text contract and controls intact."""
import math,os,random,shutil,subprocess as sp
from collections import Counter
from pathlib import Path
from bisect import bisect_right
from hashlib import sha256

def profile(exe,cmd,w,repeat):
    rows=sp.check_output(['nm','-S','-n','--defined-only',exe],text=True).splitlines()
    fun={}
    for line in rows:
        a=line.split(maxsplit=3)
        if len(a)==4 and a[2] in 'TtWw' and int(a[1],16):
            fun.setdefault(int(a[0],16),(int(a[1],16),a[3]))
    starts=sorted(fun)
    out=w/'sampled-pc'
    # Do not arm a profiling timer in setarch: the following exec would
    # retain it while resetting the SIGPROF handler to its default.
    setup,bench=cmd(repeat)[:3],cmd(repeat)[3:]
    assert setup==['setarch','x86_64','-R']
    record=list(map(int,sp.check_output([*setup,'env','LD_PRELOAD='+str(w/'sample-ip.so'),
                      'CS_PROFILE_OUT='+str(out),*bench],text=True).split()))
    samples=Counter()
    offsets=Counter()
    for line in out.read_text().splitlines():
        if not line.startswith('P\t'):continue
        pc=int(line.split()[1],16)
        i=bisect_right(starts,pc)-1
        if i>=0 and pc<starts[i]+fun[starts[i]][0]:
            name=fun[starts[i]][1]
            offsets[name,pc-starts[i]]+=1
        else:name='outside-symbols'
        samples[name]+=1
    out.unlink()
    assert 500<=sum(samples.values())<32768
    hot=set(name for name,num in samples.most_common(18) if name!='outside-symbols')
    detail={}
    disasm=sp.check_output(['objdump','-d','--no-show-raw-insn',exe],text=True)
    import re
    now=None
    for text in disasm.splitlines():
        match=re.fullmatch('([0-9a-f]+) <(.+)>:',text)
        if match:
            start=int(match[1],16)
            now=fun.get(start,(0,None))[1]
            if now in hot:detail[now]=[]
            continue
        if now not in hot:continue
        pos,_,inst=text.strip().partition(':')
        if not re.fullmatch('[0-9a-f]+',pos):continue
        delta=int(pos,16)-start
        detail[now].append((delta,offsets[now,delta],inst.strip()))
    return dict(reps=repeat,observed=record,samples=sum(samples.values()),counts=samples.most_common(),
                offsets=[(s,i,v)for (s,i),v in offsets.most_common(240)],
                code=detail)

def attribution(r,w,selected,save,drivers,lib,flags,helper,wrappers,interpose,refs):
    run=lambda *args:sp.run(args,check=True)
    run('clang','-std=c11','-shared','-Wall','-Wextra','-Werror','-O2','-fPIC',r/'profile-ip.c','-o',w/'sample-ip.so','-ldl')
    run(*drivers,'-DBOUNDED_TEXT_SIZE','-c',r/'diagnostic.cpp','-o',w/'diagnostic.o')
    run('clang++',w/'diagnostic.o',lib,*flags,helper,*wrappers,*interpose,'-o',w/'diagnostic')
    run(*drivers,'-DBOUNDED_TEXT_SIZE','-c',r/'intel-count.cpp','-o',w/'intel-count.o')
    run('clang++',w/'intel-count.o',lib,*flags,helper,*wrappers,*interpose,
        '-Wl,--wrap=cs_decode_full_insn','-Wl,--wrap=X86_decodeOutputMiss64','-o',w/'intel-count')
    path=w/'active-benchmark'
    def activate(file):
        path.unlink(missing_ok=True);os.link(w/file,path)
    for tag in ('diagnostic','gas'):
        shutil.copy2(w/tag,w/(tag+'-copy'))
    sha=lambda f:sha256((w/f).read_bytes()).hexdigest()
    save('additional-images',{f:sha(f) for f in ['gas','gas-copy','diagnostic','diagnostic-copy','intel-count','intel-entry','intel-entry-copy']})
    shapes={};times={};pc={}
    for name in ['openblas-amd64-core2','openblas-amd64-skylakex']:
        args=selected[name]
        normal=refs[name+'/intel/1']['one']
        reference=normal['public-entry']
        assert reference[1]==0
        rows=sp.check_output([w/'intel-count','capstone','1','1',*args],text=True).splitlines()
        assert list(map(int,rows[0].split()[2:]))==reference
        shapes[name]=[s.split('\t')for s in rows[1:]]
        assert sum(int(a[-1])for a in shapes[name])==reference[0]
        def launch(file,engine,mode,reps):
            activate(file)
            return list(map(int,sp.check_output(['setarch','x86_64','-R',path,engine,str(mode),str(reps),*args],text=True).split()))
        variants={'scan':0,'fields':1,'produce':5,'mnemonic':6,'operands':7}
        def play(tag,reps):
            copy=tag.endswith('-copy');main=tag.removesuffix('-copy')
            label='intel-entry' if main=='stock' else 'diagnostic'
            return launch(label+('-copy' if copy else ''),'capstone',variants.get(main,1),reps)
        tags=[t+s for t in [*variants,'stock']for s in ('','-copy')]
        one={t:play(t,1)for t in tags}
        reps=max(1,math.ceil(30e6/min(v[0]for v in one.values())))
        base={t:play(t,reps)for t in tags}
        for data,n in [(one,1),(base,reps)]:
            assert len({tuple(row[2:5])for row in data.values()})==1
            assert all(data[t][2:]==data[t+'-copy'][2:] for t in [*variants,'stock'])
            vals={k:v[-1]for k,v in data.items()}
            assert vals['scan']==vals['produce'] and vals['fields']==vals['stock']
            assert vals['mnemonic']+vals['operands']==vals['produce']+vals['fields']
            assert vals['stock']==reference[-1]*n
        assert one['stock'][2:]==reference
        rng=random.Random(name+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
        blocks=[]
        for _ in range(19):
            rng.shuffle(tags)
            block={k:[0,0] for k in tags}
            for tag in tags+tags[::-1]:
                obs=play(tag,reps)
                assert obs[2:]==base[tag][2:]
                for c in (0,1):block[tag][c]+=obs[c]
            blocks.append(block)
        times[name]=dict(reps=reps,one=one,baseline=base,blocks=blocks)
    save('text-diagnostics',times);save('intel-census',shapes)
    for name in ['openblas-amd64-core2','openblas-amd64-skylakex']:
        args=selected[name]
        for kind,file,engine,mode in [('original','intel-entry','capstone',1),('scan','intel-entry','capstone',0),('fast','gas','fast',1)]:
            calibration=launch(file,engine,mode,12)
            repeats=max(2,math.ceil(6e9*12/calibration[0]))
            expected=launch(file,engine,mode,repeats)
            def command(n):return ['setarch','x86_64','-R',path,engine,str(mode),str(n),*args]
            item=profile(w/file,command,w,repeats)
            assert expected[2:]==item['observed'][2:]
            item['normal']=expected
            pc[name+'/'+kind]=item
            save('sample-'+name+'-'+kind,item)
    save('published-profiles',pc)
