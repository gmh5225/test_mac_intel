import hashlib
import os
import subprocess
from collections import Counter
from costs import events,parse

def collect(r,w,save,cases,bios,spans):
    epoch=w/'epochs.so'
    subprocess.run(['clang','-std=c11','-shared','-fPIC','-O2',r/'epoch.c','-ldl','-o',epoch],check=True)
    rows={}
    _,py,py_idx,py_bits=cases['cpython-pe32/0']
    _,ssl,ssl_idx,ssl_bits=cases['openssl-ifma/0']
    plan=[('score','capstone','cpython-pe32',py,py_idx,py_bits,2),
          ('score','private','cpython-pe32',py,py_idx,py_bits,2),
          ('score','private','seabios16',bios,spans,'16',1),
          ('att','private','openssl-ifma',ssl,ssl_idx,ssl_bits,1)]
    for stem,api,name,data,index,bits,mode in plan:
        for tag in ('base','entry','records'):
            exe=w/(stem+'-'+tag)
            results=[]
            counts=[]
            for replay in (1,2):
                args=[exe,api,str(mode),str(replay),data,index,str(bits)]
                want=list(map(int,subprocess.check_output(args,text=True).split()))[2:]
                profile=w/'one.profile'
                job=subprocess.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(profile),*args],env=dict(os.environ,LD_PRELOAD=str(epoch)),capture_output=True,text=True,timeout=700)
                assert job.returncode==0 and 'decoder-profile-edges=2' in job.stderr and list(map(int,job.stdout.split()))[2:]==want,(name,tag,job.stderr[-1000:])
                dump=profile.with_name(profile.name+'.1')
                counts.append(parse(dump,exe))
                results.append(want)
                dump.unlink()
                profile.unlink()
            assert results[1][:2]==[2*x for x in results[0][:2]]
            (a,fa,ca),(b,fb,cb)=counts
            totals={k:b[k]-a[k] for k in events}
            ops={n:{k:fb[n][k]-fa[n][k] for k in events} for n in fa.keys()|fb.keys()}
            assert all(totals[k]==sum(x[k] for x in ops.values()) for k in events)
            relevant=('X86_disasmIter','decodeInstructionFull','readOperands','decodeLegacy','translateInstruction','cs_disasm_iter','X86_scanNativeBatch','dispatchText')
            owners={n:x for n,x in ops.items() if any(s in n for s in relevant) and x['Ir']}
            calls={n:cb[n]-ca[n] for n in ca.keys()|cb.keys() if any(s in n for s in relevant) and cb[n]>ca[n]}
            key='/'.join((stem,api,name,str(mode),tag))
            rows[key]=dict(binary=hashlib.sha256(exe.read_bytes()).hexdigest(),oracle=results,totals=totals,owners=owners,calls=calls)
            save('operand-costs',rows)
    return rows
