from collections import Counter,defaultdict
from pathlib import Path
import hashlib,json,re,subprocess as sp
from costs import parse,private_functions

functions=('cs_disasm_iter','cs_decode_full_insn','X86_decodeFixedRecord32','X86_decodeFixedRecord64','tryOutput32','tryOutput64','X86_decodeOutputMiss32','X86_decodeOutputMiss64','X86_reg_access','cs_regs_access')
def disassemble(image,name):
    body=sp.check_output(['objdump','-d','--no-show-raw-insn','--disassemble='+name,image],text=True)
    result={}
    for line in body.splitlines():
        m=re.match(r'^\s*([a-fA-F0-9]+):\s+(\S.*)$',line)
        if m:result[int(m[1],16)]=m[2]
    assert result and '<'+name+'>:' in body
    return result

def frequencies(path,assembly,image):
    rows=defaultdict(Counter);name='';skip=False
    for text in path.open():
        t=text.strip()
        if t.startswith('fn='):name=t[3:].split("'")[0]
        elif t.startswith(('calls=','jump=','jcnd=')):skip=True
        elif t and t[0].isdigit():
            if skip:skip=False;continue
            if name in assembly:
                fields=t.split();pc=int(fields[0],0)
                if len(fields)>1:rows[name][pc]+=int(fields[1])
    out={}
    for name,pc_counts in rows.items():
        actual={a:v for a,v in pc_counts.items() if v>0}
        if not actual:continue
        addrs=assembly[name]
        slide=min(actual)-min(addrs)
        assert slide%4096==0 and all(pc-slide in addrs for pc in actual),(name,hex(slide),[hex(k) for k in list(actual)[:8]],hex(min(addrs)))
        out[name]=Counter({pc-slide:v for pc,v in actual.items()})
    return out

def collect_shared(r,w,save,cases,module,env,exe):
    image=w/'module-records';asm={n:disassemble(image,n) for n in functions}
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    module.select('records');priv=private_functions(image)-private_functions(exe)
    preload=w/'epoch.so';sp.run(['clang','-std=c11','-O2','-fPIC','-shared',r/'epoch.c','-ldl','-o',preload],check=True)
    save('assembly',{n:{hex(pc):op for pc,op in code.items()} for n,code in asm.items()})
    receipts={}
    for sample,mode in [('putty-32-0.85',0),('putty-32-0.85',1),('putty-32-0.85',2),('libmvec-amd64',1),('openssl-ifma',1),('openssl-ifma',2)]:
        _,raw,ix,bits=cases[sample+'/'+str(mode)]
        epochs=[];oracle=[]
        for reps in (1,2):
            args=[exe,'capstone',str(mode),str(reps),raw,ix,bits]
            native=list(map(int,sp.check_output(args,text=True,env=env).split()))[2:]
            pf=w/'cost.profile'
            q=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*args],capture_output=True,text=True,env=dict(env,LD_PRELOAD=str(preload)),timeout=650)
            assert q.returncode==0 and q.stderr.count('decoder-profile-edges=2')==1 and list(map(int,q.stdout.split()))[2:]==native,(q.returncode,q.stderr[-1300:])
            dump=pf.with_suffix('.profile.1');total,by,_=parse(dump,exe,priv);count=frequencies(dump,asm,image)
            for name,z in count.items():assert sum(z.values())==by['capstone/'+name]['Ir'],(name,sum(z.values()),by['capstone/'+name]['Ir'])
            epochs.append((total,by,count));oracle.append(native);dump.unlink();pf.unlink()
        assert oracle[1][0]==2*oracle[0][0]
        (tot1,by1,r1),(tot2,by2,r2)=epochs
        rows={}
        for name in r1.keys()|r2.keys():
            a=r1.get(name,Counter());b=r2.get(name,Counter());c={pc:b[pc]-a[pc] for pc in a.keys()|b.keys() if b[pc]!=a[pc]}
            assert min(c.values(),default=0)>=0 and sum(c.values())==by2['capstone/'+name]['Ir']-by1['capstone/'+name]['Ir']
            if c:rows[name]={hex(v):z for v,z in sorted(c.items())}
        key=sample+'/'+str(mode);receipts[key]=dict(oracle=oracle[0],ir=tot2['Ir']-tot1['Ir'],functions=rows);save('frequencies',receipts)
    save('complete',dict(complete=True,source=json.loads((r/'source.json').read_bytes()),image=sha(image),client=sha(exe),cases=len(receipts)))

