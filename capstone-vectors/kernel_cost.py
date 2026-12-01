"""Measure uninstrumented CPU cost, then sample leaf PCs and available frame-pointer chains in the same window."""
from collections import Counter
from pathlib import Path
import math, os, platform, random, re, shutil, statistics, subprocess as sp
from stack_cost import phase
from stack_report import short_name

def profile(r,w,cases,save,manifest):
    host=platform.machine()
    runner=w/'runner'
    command=lambda tag,n:[runner,tag[2],tag[1],str(n),*cases[tag[0]+'/'+tag[1]][1:]]
    prefix=['setarch',host,'-R']
    def bare(tag,n):
        return list(map(int,sp.check_output([*prefix,*command(tag,n)],text=True).split()))
    from stack_report import load
    from libc_cost import configure,operation
    configure(w,save)
    sp.run(['clang','-O2','-std=c11','-fPIC','-shared',r/'sample.c','-ldl','-pthread','-o',w/'sample.so'],check=True)
    sp.run(['clang','-O2','-fno-omit-frame-pointer','-mno-omit-leaf-frame-pointer','-fno-builtin-clock',r/'smoke.c','-o',w/'smoke'],check=True)
    from instruction_pcs import InstructionLocations
    sites=InstructionLocations(runner)
    from callers import DirectCalls
    readers={runner:DirectCalls(runner,sites)}

    def record(cmd,hz,nice=False):
        trace=w/'capture.bin';maps=w/'capture.maps';links=w/'returns.bin'
        captured=sp.run([*prefix,'env','LD_PRELOAD='+str(w/'sample.so'),'BENCH_SAMPLE_FILE='+str(trace),
                         'BENCH_MAP_FILE='+str(maps),'BENCH_RETURN_FILE='+str(links),'SAMPLE_HZ='+str(hz),*cmd],text=True,capture_output=True,check=True,timeout=55)
        import struct
        magic,count,dropped=struct.unpack('<3Q',trace.read_bytes()[:24]);assert magic==0x4e44505246 and dropped==0
        samples=[stack for _,_,stack in load(str(trace))];assert count==len(samples)
        example=sites.sample(trace, maps) if cmd[0]==runner else repr(samples[:3])
        if cmd[0] in readers:
            matched=readers[cmd[0]].count(trace,maps,links,samples)
            if cmd[0]==runner:example['calls']=matched
            else:example=matched
        links.unlink()
        trace.unlink();maps.unlink()
        return captured.stdout,samples,count,example
    permission=Path('/proc/sys/kernel/perf_event_paranoid')
    default=permission.read_text().strip()
    try:
        _,active,_,example=record([w/'smoke','1'],997)
        _,off,_,_=record([w/'smoke','0'],997,True)
        stacked=sum('burn' in s and 'call_burn' in s for s in active)
        save('sampler-control',dict(method='SIGPROF PC and bounded frame-pointer chains',active=len(active),idle=len(off),known_chain=stacked,example=example))
        assert len(active)>=90 and stacked>=len(active)*.8 and len(off)<len(active)/15,(len(active),stacked,len(off),example)
        sp.run(['clang','-O2','-std=c11','-fno-builtin','-no-pie',r/'libc-control.c','-o',w/'libc-control'],check=True)
        readers[w/'libc-control']=DirectCalls(w/'libc-control');controls={}
        for arg,family in [('clear','memset'),('copy','memcpy/memmove'),('len','strlen/strnlen')]:
            _,rows,_,matches=record([w/'libc-control',{'clear':'m','len':'l','copy':'c'}[arg]],997)
            tally=Counter(operation(row[0])for row in rows)
            controls[family]=dict(total=len(rows),leaf=tally,examples=Counter(row[0]for row in rows).most_common(6))
            correct=sum(n for k,n in matches.items()if k.startswith(family+'\tmeasure_'+arg+'+'))
            controls[family].update(matched=correct,call_sites=matches)
            assert correct>.75*tally[family] and tally[family]>.55*len(rows) and len(rows)>150,controls
        save('libc-controls',controls)
        names=('openssl-ifma','jpeg-avx2-i386','putty-32-0.85','libmvec-amd64')
        engines=('private','capstone','fast','iced')
        tags=[(name,mode,engine)for name in names for mode in ('1','2')for engine in engines]
        data={}
        for tag in tags:
            once=bare(tag,1)
            reps=max(1,math.ceil(1.25e9/once[0]))
            repeated=bare(tag,reps)
            assert once[2]>0 and once[2]*reps==repeated[2]
            data[tag]=dict(reps=reps,once=once[2:],check=repeated[2:],timings=[repeated[:2]],epochs=[])
        for name in names:
            for mode in ('1','2'):
                assert len({tuple(data[name,mode,e]['once'][:3])for e in engines})==1
        rng=random.Random(host+os.environ['GITHUB_RUN_ID'])
        for hz in (997,619,461):
            order=tags[:];rng.shuffle(order)
            for tag in order:
                v=data[tag];n=v['reps']
                result=bare(tag,n);out,stacks,_,sites_report=record(command(tag,n),hz)
                measured=list(map(int,out.split()))
                assert result[2:]==measured[2:]==v['check'] and len(stacks)>=100,(tag,len(stacks))
                v['timings'].append(result[:2])
                groups=Counter(phase(s,tag[2]) for s in stacks)
                leaves=Counter(s[0]for s in stacks)
                paths=Counter(tuple(s[:6])for s in stacks)
                v['epochs'].append(dict(hz=hz,inside=len(stacks),locations=sites_report,groups=dict(groups),self=dict(leaves),stack_depths=dict(Counter(map(len,stacks))),stacks=paths.most_common(36)))
            save('cost-epochs',{'/'.join(key):val for key,val in data.items()})
        output={}
        for tag,v in data.items():
            groups=Counter();leaves=Counter()
            for e in v['epochs']:groups.update(e['groups']);leaves.update(e['self'])
            count=sum(groups.values())
            timing=[statistics.median(row[i] for row in v['timings'])/v['check'][0] for i in (0,1)]
            output['/'.join(tag)]=dict(accepted=v['once'][0],timing_ns=timing,seen=count,
                per_instruction_cpu={key:timing[0]*n/count for key,n in groups.items()},
                libc_ns={op:timing[0]*sum(n for key,n in leaves.items() if operation(key)==op)/count for op in ('memset','memcpy/memmove','strlen/strnlen','unresolved libc')},
                top_cpu=[[key,timing[0]*n/count]for key,n in leaves.most_common(18)],
                canonical_cpu_fraction=sum(n for key,n in groups.items()if key.startswith('canonical')or 'full-record' in key)/count)
        save('per-instruction',output)
        save('complete',dict(complete=True,host=host,source=manifest,rows=len(output),cpu=sp.check_output(['lscpu'],text=True)))
    finally:
        save('sampling-cleanup',dict(original=default,restored=permission.read_text().strip()==default))

