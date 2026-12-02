from collections import Counter,defaultdict
import hashlib,json,os,platform,re,subprocess as sp
from pathlib import Path
from sites import layout,classify
wanted=('Ir','Dr','Dw','I1mr','D1mr','D1mw','Bc','Bcm','Bi','Bim')
def parse(f,exe):
    addr=Counter();func=defaultdict(Counter);cells=defaultdict(Counter);total={};refs=Counter();skip=False;obj=name='';fields=[]
    for row in f.open():
        line=row.rstrip()
        if line.startswith('positions:'):assert line.split()[1:]==['instr']
        elif line.startswith('events:'):
            names=line.split()[1:];fields=[(i,k)for i,k in enumerate(names) if k in wanted];assert len(fields)==len(wanted)
        elif line.startswith('ob='):obj=line[3:]
        elif line.startswith('fn='):name=line[3:].split("'")[0]
        elif line.startswith(('calls=','jump=','jcnd=')):skip=True
        elif line.startswith('totals:'):
            v=list(map(int,line.split()[1:]));total={k:v[i] if len(v)>i else 0 for i,k in fields}
        elif line and line[0].isdigit():
            if skip:skip=False;continue
            n,*v=line.split();pc=int(n,0);nums=[int(a)for a in v]
            for i,k in fields:
                value=nums[i]if i<len(nums)else 0
                if not value:continue
                addr[k]+=value
                fkey=('program' if obj==str(exe) else Path(obj).name or 'other')+'/'+name
                func[fkey][k]+=value
                if obj==str(exe) and ('cs_decode_full_insn' in name or name=='fill_insn'):
                    cells[pc][k]+=value
                    if k=='Ir':refs[pc,name]+=value
    assert total and all(total[k]==addr[k]for k in total),(total,addr)
    return total,func,cells,refs
def collect(r,w,save,cases):
    ref=json.loads((r/'program-hashes.json').read_bytes());stats={};so=w/'epoch.so'
    sp.run(['clang','-std=c11','-O2','-fPIC','-shared',r/'epoch.c','-ldl','-o',so],check=True)
    for stage in ('base','split'):
        exe=w/('score-'+stage);assert hashlib.sha256(exe.read_bytes()).hexdigest()==ref[stage]
        bias,symbol,asm=layout(exe)
        for case in ('putty-32-0.85/1','putty-32-0.85/2','openssl-ifma/1','openssl-ifma/2','libmvec-amd64/1'):
            mode,raw,idx,bits=cases[case];epochs=[];truth=[]
            for n in (1,2):
                args=[exe,'capstone',str(mode),str(n),raw,idx,bits]
                oracle=list(map(int,sp.check_output(args,text=True).split()))[2:];truth.append(oracle)
                pf=w/'split-cost.profile'
                z=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*args],capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(so)),timeout=350)
                assert z.returncode==0 and z.stderr.count('decoder-profile-edges=2')==1 and list(map(int,z.stdout.split()))[2:]==oracle,z.stderr[-1600:]
                dump=pf.with_suffix('.profile.1');epochs.append(parse(dump,exe));dump.unlink();pf.unlink()
            (ta,fa,ca,ra),(tb,fb,cb,rb)=epochs;assert truth[1][0]==2*truth[0][0]
            offsets={k:sum(n for (pc,name),n in rb.items()if symbol(pc+k)and symbol(pc+k)[0]==name)for k in{0,bias}}
            delta=max(offsets,key=offsets.get);assert offsets[delta]>0 and (len(offsets)==1 or offsets[delta]>4*min(offsets.values())),offsets
            byaddr=defaultdict(Counter);tops=[]
            for pc,events in cb.items():
                op=asm.get(pc+delta)
                assert op,(pc,delta)
                diff={k:events[k]-ca[pc][k] for k in wanted};group=classify(op,'x86_64')
                byaddr[group].update(diff);tops.append([sum(diff[k]for k in ('Dr','Dw')),diff['Ir'],pc+delta,op])
            funcs={n:{k:v[k]-fa[n][k]for k in wanted}for n,v in fb.items()}
            stats[stage+'/'+case]=dict(totals={k:tb[k]-ta[k]for k in wanted},functions=funcs,full_decoder_instructions=dict(byaddr),top_decoder_memory=sorted(tops,reverse=True)[:30],instructions=truth[0][0],oracle=truth,base_delta=delta)
            save('costs',stats)
    assert len(stats)==10
    save('complete',dict(complete=True,programs=ref,cases=5,isa=platform.machine()))

