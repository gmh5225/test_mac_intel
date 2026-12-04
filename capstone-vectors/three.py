from pathlib import Path
from collections import Counter
import hashlib, json, os, random, subprocess as sp
from costs import events,parse

def group(r,w,base,build,lib,ice_lib,flags,save,manifest,cases):
    exe=w/'runner'
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    ref=json.loads((r/'record-reference.json').read_bytes())
    src=json.loads((r/'source.json').read_bytes())['base']
    assert sha(exe)==ref['score_program'] and sha(lib)==ref['archive']
    assert sp.check_output(['git','-C',base,'write-tree'],text=True).strip()==src['tree']
    epoch=w/'epochs.so'
    sp.run(['clang','-std=c11','-Werror','-shared','-fPIC','-O2',r/'epoch.c','-ldl','-o',epoch],check=True)
    modes=(1,3,4,2)
    rows={};bench={}
    def observe(args):return list(map(int,sp.check_output(args,text=True).split()))
    for name in ('libmvec-amd64','openssl-ifma','jpeg-avx2-i386'):
        _,raw,idx,bits=cases[name+'/0']
        for api in ('private','capstone','fast'):
            oracles={};samples=[]
            def command(mode,reps):return [exe,api,str(mode),str(reps),raw,idx,str(bits)]
            for m in modes:
                snapshots=[];answers=[]
                for n in (1,2):
                    args=command(m,n);want=observe(args)[2:];answers.append(want)
                    pf=w/'step.callgrind'
                    run=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*args],
                               env=dict(os.environ,LD_PRELOAD=str(epoch)),text=True,capture_output=True,timeout=600)
                    assert run.returncode==0 and 'decoder-profile-edges=2' in run.stderr and list(map(int,run.stdout.split()))[2:]==want,(name,api,m,run.stderr[-600:])
                    second=pf.with_name(pf.name+'.1');snapshots.append(parse(second,exe));second.unlink();pf.unlink()
                assert answers[1][:2]==[2*v for v in answers[0][:2]]
                (total1,f1,c1),(total2,f2,c2)=snapshots
                totals={e:total2[e]-total1[e] for e in events}
                functions={n:{e:f2[n][e]-f1[n][e] for e in events} for n in f1.keys()|f2.keys()}
                assert all(sum(v[e] for v in functions.values())==totals[e] for e in events)
                perfunc={n:v for n,v in functions.items() if v['Ir']}
                calls={n:c2[n]-c1[n] for n in c1.keys()|c2.keys() if c2[n]>c1[n] and any(s in n for s in ('cs_regs_access','X86_reg_access','instruction_info','iced_run'))}
                rows[f'{name}/{api}/{m}']=dict(oracle=answers[0],totals=totals,functions=perfunc,calls=calls,text=sha(raw),ranges=sha(idx))
                save('counters',rows)
                elapsed=observe(command(m,8));samples.append(elapsed[0]/8)
            reps=max(2,min(2048,round(55000000/min(samples))))
            observed={}
            for b in range(19):
                order=list(modes);random.Random(68100+b).shuffle(order)
                block={}
                for m in order:
                    result=observe(command(m,reps))
                    if m not in oracles:oracles[m]=result[2:]
                    assert oracles[m]==result[2:] and result[2]==reps*rows[f'{name}/{api}/{m}']['oracle'][0]
                    block[m]=result[:2]
                observed[b]=block
            bench[name+'/'+api]=dict(replays=reps,blocks=observed,oracles=oracles)
            save('native-stages',bench)
    assert len(rows)==36 and len(bench)==9
    save('complete',dict(complete=True,archive=sha(lib),executable=sha(exe),source=src))
