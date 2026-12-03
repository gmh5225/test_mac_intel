from bisect import bisect_right
from collections import Counter
from pathlib import Path
import hashlib,json,math,os,platform,random,struct,subprocess as sp
from elftools.elf.elffile import ELFFile
from census import inputs

from symbols import summarize, call_sites

def group(r,w,base,build,lib,ice,flags,save,m,cases):
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    src=json.loads((r/'source.json').read_bytes());reference=json.loads((r/'base-images.json').read_bytes())['x86_64'];exe=w/'runner'
    assert platform.machine()=='x86_64' and sha(lib)==reference['archive'] and sha(exe)==reference['score_program']
    assert sp.check_output(['git','-C',base,'write-tree'],text=True).strip()==src['base']['tree']
    accepted=call_sites(exe)
    probe=w/'sampler.so';sp.run(['clang','-std=c11','-Wall','-Wextra','-Werror','-O2','-fPIC','-shared',r/'sample.c','-ldl','-o',probe],check=True)
    f,ix=inputs(w)
    for mode in (1,2):cases['cpython-pe32/'+str(mode)]=(mode,f,ix,'32')
    timings={};binaries={};symbols={};samples={};keys=[]
    for name in ('cpython-pe32','libmvec-amd64','openssl-ifma'):
        for mode in (1,2):
            _,file,spans,bits=cases[name+'/'+str(mode)];binaries[name]=[sha(file),sha(spans)]
            for engine in ('private','fast'):
                key='/'.join((name,str(mode),engine));args=[exe,engine,str(mode),'1',file,spans,bits]
                def visit(a,options=None):return list(map(int,sp.check_output(['setarch','x86_64','-R',*a],text=True,env=options).split()))
                quick=visit(args);assert quick[2]>0
                args[3]=str(max(1,math.ceil(2e7/max(1,quick[0]))));cal=visit(args)
                reps=max(1,math.ceil(int(args[3])*4e9/cal[0]));args[3]=str(reps)
                baseline=visit(args);assert baseline[2]==quick[2]*reps
                timings[key]=dict(reps=reps,cpu=baseline[0],elapsed=baseline[1],oracle=baseline[2:]);keys.append((key,args))
    random.Random(os.environ['GITHUB_RUN_ID']).shuffle(keys)
    for interval in (1403,4217):
        for key,args in keys:
            pcs=w/'pcs.bin';maps=w/'maps.tsv';env=dict(os.environ,LD_PRELOAD=str(probe),PC_SAMPLES=str(pcs),PC_MAPS=str(maps),PC_EXE=str(exe),PC_INTERVAL=str(interval))
            got=visit(args,env);assert got[2:]==timings[key]['oracle']
            profile,meta=summarize(exe,pcs,maps,symbols,accepted);n=sum(profile.values());assert n>200 and n*16==pcs.stat().st_size and sum(v for k,v in profile.items() if k.startswith('program/'))>n/2
            samples.setdefault(key,{})[str(interval)]=dict(samples=n,cpu=got[0],elapsed=got[1],by_function=profile,attribution=meta);save('cpu-samples',samples);pcs.unlink();maps.unlink()
    assert len(samples)==12 and len(timings)==12
    save('complete',dict(complete=True,source=src,isa=platform.machine(),cpu=json.loads(sp.check_output(['lscpu','-J'],text=True)),archive=sha(lib),program=sha(exe),sampler=sha(probe),fixtures=binaries,timings=timings))

