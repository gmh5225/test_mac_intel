"""Attribute exact decoder work and sampled CPU time in the original native PE32 client."""
from bisect import bisect_right
from collections import Counter
import hashlib
import json
import math
import os
from pathlib import Path
import platform
import random
import struct
import subprocess as sp

from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from traffic_symbols import read

def symbols(exe):
    with exe.open('rb') as file:
        elf=ELFFile(file)
        functions=[];objects={}
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            idx=sym['st_shndx'];size=sym['st_size']
            if not isinstance(idx,int) or not sym.name or not size:continue
            sec=elf.get_section(idx);address=sym['st_value'];kind=sym['st_info']['type']
            if kind=='STT_FUNC':
                functions.append((address,size,sym.name))
            if kind not in ('STT_FUNC','STT_OBJECT') or (not sec['sh_flags']&4 and 'rodata' not in sec.name):continue
            objects.setdefault(sym.name,[]).append([sec.name,address,size])
        functions.sort()
        for v in objects.values():v.sort()
    starts=[v[0]for v in functions]
    def owner(pc):
        idx=bisect_right(starts,pc)-1
        if idx>=0:
            start,size,name=functions[idx]
            if pc<start+size:return name
        return '<external or unowned>'
    return owner,objects

def run(r,w,cases,save,layouts,expected):
    stages=("base","once","matched")
    host=platform.machine()
    for st in (*stages,"witness"):
        assert layouts[st]==expected[host][st]
    owners={};positions={}
    for s in stages:owners[s],positions[s]=symbols(w/("att-"+s))
    shifts={}
    for key,original in positions['base'].items():
        if len(original)!=1:continue
        baseline=original[0]
        if not all(len(positions[stage].get(key,[]))==1 for stage in stages):continue
        a,b=(positions[s][key][0]for s in stages[1:])
        if a==b==baseline:continue
        shifts[key]=dict(base=baseline,once=a,matched=b)
    save('symbol-shifts',shifts)
    so=w/'epoch.so';sampler=w/'sample.so'
    for src,lib in ((r/'epoch.c',so),(r/'sample.c',sampler)):
        sp.run(['clang','-std=c11','-O2','-fPIC','-shared',src,'-ldl','-o',lib],check=True)
    def cmd(exe,mode,reps,f,ix,bits):
        return [exe,'capstone',str(mode),str(reps),f,ix,bits]
    cg=w/'callgrind.out'
    rows={};samples={}
    for kind,name in (('att','putty-32-0.85'),('score','jpeg-avx2-i386')):
        m,f,ix,bits=cases[name+'/2']
        native=lambda exe,n:list(map(int,sp.check_output(cmd(exe,m,n,f,ix,bits),text=True).split()))
        one=native(w/(kind+'-base'),1)
        assert native(w/(kind+'-witness'),1)[2:]==one[2:]
        key=kind+'/'+name+'/2';rows[key]={}
        for s in stages:
            exe=w/(kind+'-'+s);trials=[]
            for n in (1,2):
                truth=native(exe,n)[2:]
                call=['valgrind','--tool=callgrind','--instr-atstart=no','--cache-sim=yes','--branch-sim=yes','--compress-strings=no','--callgrind-out-file='+str(cg),*cmd(exe,m,n,f,ix,bits)]
                result=sp.run(call,env=dict(os.environ,LD_PRELOAD=str(so)),text=True,capture_output=True,timeout=360)
                if result.returncode or result.stderr.count('decoder-profile-edges=2')!=1:raise RuntimeError(result.stderr[-2500:])
                assert list(map(int,result.stdout.split()))[2:]==truth and truth[0]==one[2]*n
                dump=cg.with_suffix('.out.1')
                parsed=read(dump,None,None)
                parsed['events']={k:parsed['events'].get(k,0) for k in parsed['accounted']}
                assert parsed['events']==parsed['accounted'] and parsed['events']['Ir']>truth[0]
                exclusive={}
                for fn,counts in parsed['exclusive'].items():
                    obj,symbol=fn.split('/',1)
                    label=('client' if obj==exe.name else obj)+'/'+symbol.split("'")[0]
                    acc=exclusive.setdefault(label,Counter())
                    acc.update(counts)
                trials.append(dict(checks=truth,events=parsed['events'],exclusive=exclusive))
                cg.unlink();dump.unlink()
            rows[key][s]=trials;save('work',rows)
        if kind!='att':continue
        target=FixedProgram(w,'att',save);blocks=[]
        reps=max(1,math.ceil(1.7e9/min(native(w/('att-'+s),1)[0] for s in stages)))
        truth=native(w/'att-base',reps)[2:];sink=w/'cpu-samples.bin'
        rng=random.Random('paired-pc-'+os.environ['GITHUB_RUN_ID']+os.environ.get('RUNNER_NAME',host))
        for _ in range(8):
            order=list(stages);rng.shuffle(order);block={}
            for st in order+order[::-1]:
                exe=target.select(st)
                check=list(map(int,sp.check_output(['setarch',host,'-R',*cmd(exe,m,reps,f,ix,bits)],
                           env=dict(os.environ,LD_PRELOAD=str(sampler),DECODER_SAMPLES=str(sink)),text=True).split()))
                assert check[2:]==truth
                pcdata=sink.read_bytes();sink.unlink()
                pcs=[v for v, in struct.iter_unpack('=Q',pcdata)]
                assert len(pcs)>100
                item=block.setdefault(st,dict(cpu_ns=0,elapsed_ns=0,samples=Counter()))
                item['cpu_ns']+=check[0];item['elapsed_ns']+=check[1];item['samples'].update(owners[st](v)for v in pcs)
            blocks.append(block)
            samples[key]=dict(reps=reps,checksum=truth,blocks=blocks)
            save('pc-samples',samples)
    save('complete',dict(complete=True,host=host,stages=stages,identities={s:{k:z['file'] for k,z in layouts[s].items()} for s in layouts},samples=len(samples),cases=len(rows)))

