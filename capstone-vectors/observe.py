from bisect import bisect_right
from collections import Counter
from pathlib import Path
import math, os, random, re, subprocess as sp
from probe import hardware

def measure_all(r, w, cases, save):
    runner = w/'runner'
    pmus = sorted(Path('/usr/lib/linux-tools').glob('*/perf'))
    perf = str(pmus[-1]) if pmus else 'perf'
    prefix = ['setarch', os.uname().machine, '-R']
    exe_name = runner.name
    def record(event, period, cmd):
        ctlr, ctlw = os.pipe()
        ackr, ackw = os.pipe()
        data = w/'trace.perf'
        try:
            data.unlink(missing_ok=True)
            run = sp.run([perf,'record','-q','-o',data,'-D','-1','--control',f'fd:{ctlr},{ackw}',
                          '-e',event,'-c',str(period),'--',*prefix,'env','LD_PRELOAD='+str(w/'window.so'),
                          f'ND_COUNTER_REQUEST={ctlw}',f'ND_COUNTER_ACK={ackr}',*cmd],
                         pass_fds=(ctlr,ctlw,ackr,ackw),capture_output=True,text=True,timeout=25)
            if run.returncode or run.stderr.count('nd-perf-window=2') != 1:
                return None, None, dict(rc=run.returncode,diagnostics=run.stderr[-600:])
            script=sp.run([perf,'script','-i',data,'-F','ip,dso'],capture_output=True,text=True)
            if script.returncode:
                return None,None,dict(rc=script.returncode,diagnostics=script.stderr[-600:])
            ips=[]
            for line in script.stdout.splitlines():
                match=re.fullmatch(r'\s*(?:0x)?([0-9a-fA-F]+)\s+\((.+)\)\s*',line)
                if match:ips.append((int(match[1],16),Path(match[2]).name))
                elif line.strip() and not line.startswith('#'):
                    raise ValueError('Unrecognized sample: '+line[:180])
            return run.stdout,ips,dict(rc=0,diagnostics=script.stderr[-450:])
        finally:
            data.unlink(missing_ok=True)
            for fd in (ctlr,ctlw,ackr,ackw):os.close(fd)
    symbols={}
    for ln in sp.check_output(['nm','-Sn','--defined-only',runner],text=True).splitlines():
        p=ln.split(maxsplit=3)
        if len(p)!=4 or p[2] not in ('t','T','W','w','i','I'):continue
        address,size=int(p[0],16),int(p[1],16)
        if size and (address not in symbols or size>symbols[address][1]):symbols[address]=(p[3],size)
    starts=sorted(symbols)
    def locate(ip,module):
        if module!=exe_name:return '['+module+']'
        i=bisect_right(starts,ip)-1
        if i>=0:
            name,size=symbols[starts[i]]
            if ip-starts[i]<size:return name+'@'+hex(starts[i])
        return '[runner outside function symbols]'
    targets={k:c for k,c in cases.items()if k.split('/')[0] in ('libmvec-amd64','putty-32-0.85','libssl3t64-i386','openssl-ifma','jpeg-avx2-i386') and c[0] in (1,2)}
    assert len(targets)==10
    preflight={};out={};sites=Counter();hot={}
    with hardware(r,w,save) as (groups,count):
        smoke=(r/'smoke.c').read_text().replace('i < 1000000;','i < 30000000;')
        (w/'long-smoke.c').write_text(smoke);smoke=w/'long-smoke'
        sp.run(['clang','-O2','-fno-builtin-clock',w/'long-smoke.c','-o',smoke],check=True)
        active=[]
        for event in ('instructions:u','cycles:u'):
            _,off,diag0=record(event,180503,[smoke,'0'])
            _,on,diag1=record(event,180503,[smoke,'1'])
            counted,counts,_,stat=count([event],[smoke,'1'])
            idle,zero,_,quiet=count([event],[smoke,'0']) if counted else (False,{},'',{})
            counted=bool(counted and idle and counts[event]>1000000 and zero[event]<counts[event]/30)
            supported=counted and on is not None and off is not None and len(on)>40 and (len(off)+1)*20<len(on) and sum(module==smoke.name for _,module in on)>len(on)*.95
            preflight[event]=dict(supported=supported,counted=counted,active_count=counts,inactive_count=zero,stat=stat,quiet=quiet,setup=diag0,active=diag1,off=len(off) if off is not None else None,on=len(on)if on is not None else None)
            if supported:active.append(event)
        save('record-capability',preflight)
        for key,case in targets.items():
            mode,blob,spans,bits=case
            def args(tag,n):return [runner,tag,str(mode),str(n),blob,spans,str(bits)]
            tags=('private','capstone','iced','fast')
            one={t:list(map(int,sp.check_output(prefix+args(t,1),text=True).split())) for t in tags}
            assert all(x[2:5]==one['fast'][2:5] for x in one.values())
            reps={t:max(1,math.ceil(260e6/max(1,x[0]))) for t,x in one.items()}
            sig={t:list(map(int,sp.check_output(prefix+args(t,reps[t]),text=True).split()))[2:]for t in tags}
            attempts=sum(one['fast'][2:4]);events={}
            for event in active:
                per_tag={};totals={}
                for t in tags:
                    ok,counts,stdout,diag=count([event],args(t,reps[t]));assert ok and list(map(int,stdout.split()))[2:]==sig[t],diag
                    totals[t]=counts[event]/(reps[t]*attempts)
                for trial,period in enumerate((160001,219997,280001)):
                    order=list(tags);random.Random(key+event+str(trial)).shuffle(order)
                    for t in order:
                        stdout,ips,diag=record(event,period,args(t,reps[t]))
                        assert ips is not None and list(map(int,stdout.split()))[2:]==sig[t] and len(ips)>300,(key,t,event,diag)
                        counts=Counter(locate(ip,mod) for ip,mod in ips)
                        native=Counter(ip for ip,mod in ips if mod==exe_name)
                        assert sum(native.values())>.60*len(ips)
                        per_tag.setdefault(t,[]).append(dict(period=period,samples=len(ips),functions=dict(counts.most_common()),runner_samples=sum(native.values())))
                        hot.setdefault(key,{}).setdefault(event,{}).setdefault(t,Counter()).update(native);sites.update(native)
                events[event]=dict(totals=totals,profiles=per_tag)
            out[key]=dict(attempts=attempts,reps=reps,checks=sig,events=events);save('sampled-work',out)
    top={ip for events in hot.values()for bytag in events.values()for counts in bytag.values()for ip,n in counts.most_common(20)}
    save('hot-addresses',{k:{e:{t:{hex(ip):n for ip,n in c.most_common(20)}for t,c in y.items()}for e,y in z.items()}for k,z in hot.items()})
    code={}
    if top:
        proc=sp.Popen(['objdump','-dw','--no-show-raw-insn',runner],stdout=sp.PIPE,text=True)
        with proc.stdout as lines:
            for line in lines:
                m=re.match(r'^\s*([0-9a-f]+):\s+(\S.*)',line)
                if m:
                    ip=int(m[1],16)
                    if ip in top:code[hex(ip)]=dict(symbol=locate(ip,exe_name),assembly=m[2],samples=sites[ip])
        assert proc.wait()==0 and code
    save('hot-instructions',code)

