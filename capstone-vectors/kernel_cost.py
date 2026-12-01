"""Profile a user-space benchmark in its timing window, with kernel DWARF unwinding."""
from collections import Counter
from pathlib import Path
import math, os, platform, random, re, shutil, statistics, subprocess as sp
from stack_cost import phase
from stack_report import short_name

def profile(r,w,cases,save,manifest):
    host=platform.machine()
    runner=w/'runner'
    tools=sorted(Path('/usr/lib/linux-tools').glob('*/perf'))
    perf=str(tools[-1]) if tools else 'perf'
    command=lambda tag,n:[runner,tag[2],tag[1],str(n),*cases[tag[0]+'/'+tag[1]][1:]]
    prefix=['setarch',host,'-R']
    def bare(tag,n):
        return list(map(int,sp.check_output([*prefix,*command(tag,n)],text=True).split()))
    sp.run(['clang','-O2','-fPIC','-shared',r/'window.c','-ldl','-o',w/'clock-window.so'],check=True)
    sp.run(['clang','-O2','-fno-builtin-clock',r/'smoke.c','-o',w/'smoke'],check=True)
    tool=[perf]; user=[]
    def record(cmd,hz,nice=False):
        # The kernel attributes user events to this child. The benchmark toggles
        # recording at the same two calls that bound its uninstrumented timer.
        request_in,request_out=os.pipe()
        ack_in,ack_out=os.pipe()
        trace=w/'timer.data';trace.unlink(missing_ok=True)
        try:
            opts=[*tool,'record','--quiet','--no-buildid','-o',trace,'-D','-1','--control',
                  f'fd:{request_in},{ack_out}','-e','cpu-clock:u','-F',str(hz),
                  '--call-graph','dwarf,4096','--',*user,*prefix,'env','LD_PRELOAD='+str(w/'clock-window.so'),
                  f'ND_COUNTER_REQUEST={request_out}',f'ND_COUNTER_ACK={ack_in}',*cmd]
            capture=sp.run(opts,text=True,capture_output=True,pass_fds=(request_in,request_out,ack_in,ack_out),timeout=55)
        finally:
            for fd in (request_in,request_out,ack_in,ack_out):os.close(fd)
        if capture.returncode or 'nd-perf-window=2' not in capture.stderr:
            raise RuntimeError(capture.stderr[-1800:])
        script=sp.run([*tool,'script','-i',trace,'--demangle','-F','comm,ip,sym,dso'],text=True,capture_output=True,check=True,timeout=55)
        trace.unlink(missing_ok=True)
        # Each event has a single command header and a tab-indented call chain.
        # Use the IP without a guessed symbol for frames perf cannot resolve.
        stacks=[];chain=[]
        for line in script.stdout.splitlines()+['']:
            if not line.strip():
                if chain:stacks.append(chain);chain=[]
                continue
            m=re.match(r'^\s+([0-9a-fA-F]+)\s+(.+?)\s+\((.*)\)\s*$',line)
            if not m:continue
            symbol=re.sub(r'\+0x[0-9a-fA-F]+$','',m[2])
            if symbol.startswith('[unknown]'):symbol='?? ('+Path(m[3]).name+')'
            chain.append(short_name(symbol))
        if not stacks and not nice:
            raise RuntimeError('perf returned no parsed call chains: '+script.stdout[:750]+' '+script.stderr[:300])
        return capture.stdout,stacks,len(script.stdout),script.stdout[:1000]
    # Check that the clock interposer can reject the large untimed loop and
    # that symbolization recognizes both frames of a known hot call chain.
    permission=Path('/proc/sys/kernel/perf_event_paranoid')
    default=permission.read_text().strip()
    permission_changed=False
    try:
        try:
            _,active,sz,example=record([w/'smoke','1'],997)
        except (RuntimeError,sp.CalledProcessError) as initial:
            if int(default)<=2:raise
            cfg=sp.run(['sudo','-n','sysctl','-w','kernel.perf_event_paranoid=2'],capture_output=True,text=True)
            if cfg.returncode:raise RuntimeError((str(initial),cfg.stderr))
            permission_changed=True
            _,active,sz,example=record([w/'smoke','1'],997)
        _,off,_,_=record([w/'smoke','0'],997,True)
        stacked=sum('burn' in s and 'call_burn' in s for s in active)
        save('sampler-control',dict(method='perf cpu-clock:u DWARF',enable=default,active=len(active),idle=len(off),known_chain=stacked,perf=perf,example=example))
        assert len(active)>=90 and stacked>=len(active)*.8 and len(off)<len(active)/15,(len(active),stacked,len(off),example)
        names=('openssl-ifma','libmvec-amd64','putty-32-0.85','libssl3t64-i386')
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
                result=bare(tag,n);out,stacks,_,_=record(command(tag,n),hz)
                measured=list(map(int,out.split()))
                assert result[2:]==measured[2:]==v['check'] and len(stacks)>=100,(tag,len(stacks))
                v['timings'].append(result[:2])
                groups=Counter(phase(s,tag[2]) for s in stacks)
                leaves=Counter(s[0]for s in stacks)
                paths=Counter(tuple(s[:6])for s in stacks)
                v['epochs'].append(dict(hz=hz,inside=len(stacks),groups=dict(groups),self=dict(leaves),stacks=paths.most_common(36)))
            save('cost-epochs',{'/'.join(key):val for key,val in data.items()})
        output={}
        for tag,v in data.items():
            groups=Counter();leaves=Counter()
            for e in v['epochs']:groups.update(e['groups']);leaves.update(e['self'])
            count=sum(groups.values())
            timing=[statistics.median(row[i] for row in v['timings'])/v['check'][0] for i in (0,1)]
            output['/'.join(tag)]=dict(accepted=v['once'][0],timing_ns=timing,seen=count,
                per_instruction_cpu={key:timing[0]*n/count for key,n in groups.items()},
                top_cpu=[[key,timing[0]*n/count]for key,n in leaves.most_common(18)],
                canonical_cpu_fraction=sum(n for key,n in groups.items()if key.startswith('canonical')or 'full-record' in key)/count)
        save('per-instruction',output)
        save('complete',dict(complete=True,host=host,source=manifest,rows=len(output),cpu=sp.check_output(['lscpu'],text=True)))
    finally:
        if permission_changed:
            sp.run(['sudo','-n','sysctl','-w','kernel.perf_event_paranoid='+default],check=True,capture_output=True)
        save('sampling-cleanup',dict(original=default,restored=permission.read_text().strip()==default))

