from pathlib import Path
from collections import Counter
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from public_clients import link
from symbols import summarize
import hashlib,io,json,math,os,platform,random,subprocess as sp
def group(r,w,base,build,lib,ice,flags,save,m,cases):
    sha=lambda b:hashlib.sha256(b).hexdigest()
    host=platform.machine();src=json.loads((r/'source.json').read_bytes());expected=json.loads((r/'base-images.json').read_bytes())[host]
    link(r,w,base,lib,flags,'base',save);exe=w/'api-base';assert sha(lib.read_bytes())==expected['archive'] and sha(exe.read_bytes())==expected['api']
    probe=w/'sampler.so';sp.run(['clang','-std=c11','-O2','-Wall','-Wextra','-Werror','-fPIC','-shared',r/'sample.c','-ldl','-o',probe],check=True)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});samples={};counts={};known=json.loads((r/'previous-inputs.json').read_bytes());keys=[];symbols={}
    for entry in json.loads((r/'training.json').read_bytes()):
        arch=entry['arch'];deb=w/(arch+'.deb');sp.run(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180','-o',deb,entry['url']],check=True);assert sha(deb.read_bytes())==known[arch]['package']
        elf=deb_binary(deb,'ls');assert sha(elf)==known[arch]['binary'];section=ELFFile(io.BytesIO(elf)).get_section_by_name('.text');data=section.data();assert sha(data)==known[arch]['text']
        f=w/(arch+'.bin');f.write_bytes(data);deb.unlink()
        for mode in (0,1,2):
            key=arch+'/'+str(mode);args=['setarch',host,'-R',exe,'aarch64' if arch=='arm64' else arch,f,str(mode),'1',str(section['sh_addr'])]
            def visit(args,env=None):return list(map(int,sp.check_output(args,env=env,text=True).split()))
            one=visit(args);assert len(one)==6 and one[2]>0
            args[-2]=str(max(1,math.ceil(16e6/one[0])));cal=visit(args)
            args[-2]=str(max(1,math.ceil(int(args[-2])*2.5e9/cal[0])));ref=visit(args);assert ref[2]==one[2]*int(args[-2])
            counts[key]=dict(single=one[2:],n=int(args[-2]),reference=ref[2:])
            keys.append((key,args))
    assert len(keys)==15;random.Random(os.environ['GITHUB_RUN_ID']).shuffle(keys)
    for interval in (1403,3079):
        for key,args in keys:
            pcs=w/'pcs.bin';maps=w/'maps.tsv';env=dict(os.environ,LD_PRELOAD=str(probe),PC_SAMPLES=str(pcs),PC_MAPS=str(maps),PC_EXE=str(exe),PC_INTERVAL=str(interval))
            observed=visit(args,env);assert observed[2:]==counts[key]['reference']
            funcs,meta=summarize(exe,pcs,maps,symbols,{});n=sum(funcs.values());assert n*16==pcs.stat().st_size and n>150 and sum(c for k,c in funcs.items() if k.startswith('program/'))>n/3
            samples.setdefault(key,{})[str(interval)]=dict(total=n,functions=funcs,libc=meta['libc_samples'],elapsed=observed[:2]);save('profiles',samples);pcs.unlink();maps.unlink()
    save('complete',dict(complete=True,host=host,source=src,lib=expected['archive'],exe=expected['api'],rows=counts,images={k:v for k,v in known.items() if k+'/'+str(0) in counts}))

