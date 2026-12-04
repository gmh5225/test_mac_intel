from pathlib import Path
import hashlib,json,os,platform,subprocess as sp

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*args):return sp.check_output(args,text=True).strip()
    def run(*args):sp.run(args,check=True)
    stages=rd(r/'source.json');native=stages['base'];proof=rd(r/'record-reference.json')
    assert platform.machine()=='x86_64' and get('git','-C',base,'write-tree')==native['tree'] and sha(lib)==proof['archive']
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    tags=['base','end','remaining','end_small','remaining_small'];objects=[]
    for tag in tags:
        source=r/('access-'+tag+'.c');assert sha(source)==stages['fragments'][tag]['sha256']
        obj=w/('access-'+tag+'.o')
        run('clang','-std=c99','-fPIC','-O3','-DNDEBUG','-I',base,'-I',base/'include','-c',source,'-o',obj);objects.append(obj)
        f='baseline_access' if tag=='base' else tag+'_access'
        asm=get('objdump','-dwr','--disassemble='+f,obj)
        assert '<'+f+'>:' in asm;save('assembly-'+tag,dict(instructions=asm.splitlines(),sha=sha(obj)))

    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base/'include','-c',r/'replay.cpp','-o',w/'replay.o')
    rows={};images={};inputs={};names=['native','base','end','remaining','end_small','remaining_small']
    for order,files in [('forward',objects),('reverse',list(reversed(objects)))]:
        exe=w/('replay-'+order);run('clang++',w/'replay.o',*files,lib,*flags,'-o',exe)
        images[order]=dict(sha256=sha(exe),symbols=[s for s in get('nm','-S',exe).splitlines() if any(s.endswith(' '+n) for n in ('X86_reg_access','baseline_access','end_access','remaining_access','end_small_access','remaining_small_access'))]);assert len(images[order]['symbols'])==6
        for name in ('jpeg-avx2-i386','libmvec-amd64','libssl3t64-amd64','libssl3t64-i386','openssl-ifma','putty-32-0.85'):
            _,data,ix,bits=cases[name+'/2']
            seed=int(hashlib.sha256((name+order+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID']).encode()).hexdigest()[:16],16)
            raw=get('setarch',platform.machine(),'-R',exe,data,ix,bits,str(seed)).splitlines()
            tag,accepted,rejected,kept=raw[0].split();assert tag=='records' and int(kept)==min(int(accepted),4096)
            info=dict(accepted=int(accepted),rejected=int(rejected),sampled=int(kept),text=sha(data),spans=sha(ix))
            assert inputs.setdefault(name,info)==info
            result={};checks=set()
            for line in raw[1:]:
                hot,block,method,cpu,wall,value=map(int,line.split())
                assert hot in(0,1) and 0<=block<19 and 0<=method<6 and min(cpu,wall)>0
                checks.add(value);result.setdefault(str(hot),{}).setdefault(str(block),{})[names[method]]=[cpu,wall]
            assert len(checks)==1 and len(raw)==1+2*19*6 and all(len(z)==19 and all(set(b)==set(names) for b in z.values()) for z in result.values())
            rows[order+'/'+name]=dict(checksum=checks.pop(),observations=result);save('timings',rows)
    assert images['forward']['sha256']!=images['reverse']['sha256']
    save('complete',dict(complete=True,source=stages,real_inputs=inputs,images=images,cpu=get('lscpu'),rows=len(rows),baseline_archive=sha(lib)))
