"""Attribute the calibrated, uninstrumented cost per decoded instruction to stacks sampled inside that same workload."""
from collections import Counter
from pathlib import Path
import json, math, os, platform, random, statistics, struct, subprocess
from stack_report import load

def phase(stack,engine):
    names=' '.join(stack)
    if engine in ('fast','iced'):
        if any('format' in n.lower() and 'formatter' in n.lower() for n in stack): return 'iced formatter'
        if 'instr_info' in names or 'InstructionInfoFactory' in names: return 'iced instruction information'
        if 'decoder' in names.lower(): return 'iced decoder'
        return 'iced adapter and other'
    if 'cs_decode_full_insn' in names:
        if 'X86_Intel_printInst' in names or 'printInstruction' in names: return 'canonical printer'
        if 'X86_getInstruction' in names or 'decodeInstruction' in names: return 'canonical decoder'
        if 'X86_get_insn_id' in names: return 'canonical ID mapping'
        return 'other work inside full-record call'
    if 'X86_regs_access' in names or 'cs_regs_access' in names: return 'register access query'
    if any(token in names for token in ('writeVector','writeVex','Output','cs_disasm_iter','X86_disasmIter')): return 'other iterator and direct record work'
    return 'other or unresolved stack'

def profile(r,w,cases,save,manifest):
    image=w/'runner'
    get=lambda *a,**kw:subprocess.check_output(a,text=True,**kw)
    subprocess.run(['clang++','-std=c++20','-O2','-fPIC','-shared',r/'sigprof.cpp','-o',w/'sigprof.so'],check=True)
    subprocess.run(['clang','-O2','-fPIC','-shared',r/'window.c','-ldl','-o',w/'clock-window.so'],check=True)
    host=platform.machine(); affinity=['setarch',host,'-R']; rng=random.Random(host+os.environ['GITHUB_RUN_ID'])
    names=['openssl-ifma','libmvec-amd64','putty-32-0.85','libssl3t64-i386']
    engines=['private','capstone','fast','iced']
    subjects=[(name,str(mode),engine) for name in names for mode in (1,2) for engine in engines]
    def take(tag,reps,env=None):
        name,mode,engine=tag
        _,raw,index,bits=cases[name+'/'+mode]
        return list(map(int,get(*affinity,image,engine,mode,str(reps),raw,index,bits,env=env).split()))
    samples={}
    for tag in subjects:
        cpu,wall,*first=take(tag,1)
        reps=max(1,math.ceil(1.45e9/cpu))
        check=take(tag,reps)
        if first[0]*reps!=check[2] or min(first[:1])<=0:raise ValueError((tag,reps,first,check))
        samples[tag]=dict(reps=reps,first=first,check=check[2:],timings=[[check[0],check[1]]],samples=[])
    for name in names:
        for mode in ('1','2'):
            assert len({tuple(samples[name,mode,engine]['first'][:3])for engine in engines})==1
    for k,hz in enumerate((997,619,461)):
        order=list(subjects);rng.shuffle(order)
        for tag in order:
            name,mode,engine=tag;data=samples[tag];n=data['reps']
            prefix=w/'capture';window=w/'edges.txt'
            env=dict(os.environ,LD_PRELOAD=str(w/'clock-window.so')+':'+str(w/'sigprof.so'),
                     NEVERD_SIGPROF_OUT=str(prefix),NEVERD_SIGPROF_HZ=str(hz),BENCH_CLOCK_WINDOW=str(window))
            bare=take(tag,n);obs=take(tag,n,env)
            assert bare[2:]==obs[2:]==data['check'],(tag,k)
            data['timings'].append(bare[:2])
            fn,=w.glob('capture.*.bin');maps=fn.with_suffix('.maps')
            magic,count,discarded=struct.unpack('<3Q',fn.read_bytes()[:24]);assert magic==0x4e44505246 and not discarded
            lo,hi=map(int,window.read_text().split())
            all_samples=load(str(fn));assert len(all_samples)==count
            interval=[s for thread,t,s in all_samples if lo<=t<=hi]
            assert len(interval)>=100,(tag,k,count,len(interval),n)
            groups=Counter(phase(stack,engine)for stack in interval)
            self_time=Counter(stack[0]for stack in interval)
            callers=Counter(tuple(stack[:4])for stack in interval)
            data['samples'].append(dict(hz=hz,inside=len(interval),outside=count-len(interval),interval_ns=hi-lo,
                groups=dict(groups),self=dict(self_time),stacks=[[list(path),cnt]for path,cnt in callers.most_common(32)]))
            for path in (fn,maps,window):path.unlink()
        save('cost-epochs',{'/'.join(tag):v for tag,v in samples.items()})
    out={}
    for (name,mode,engine),v in samples.items():
        groups=Counter();leaves=Counter()
        for item in v['samples']:groups.update(item['groups']);leaves.update(item['self'])
        count=sum(groups.values());per=[statistics.median(z[c]for z in v['timings'])/v['check'][0] for c in (0,1)]
        out[name+'/'+mode+'/'+engine]=dict(accepted=v['first'][0],timing_ns=per,seen=count,
            per_instruction_cpu={key:per[0]*n/count for key,n in groups.items()},
            top_cpu=[[key,per[0]*n/count]for key,n in leaves.most_common(15)],
            canonical_cpu_fraction=sum(n for key,n in groups.items()if key.startswith('canonical')or 'full-record' in key)/count)
    save('per-instruction',out)
    save('complete',dict(complete=True,host=host,rows=len(out),source=manifest,cpu=get('lscpu'))) 
