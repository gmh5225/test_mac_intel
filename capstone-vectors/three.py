from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
from public_clients import link
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a,env=None):return sp.check_output(a,text=True,env=env).strip()
    def run(*a):sp.run(a,check=True)
    src=json.loads((r/'source.json').read_bytes());stages=('base','entry','records');selected='records';images={};isa=platform.machine()
    control=json.loads((r/'base-images.json').read_bytes())[isa]
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    solo_images={}
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base/'include','-c',r/'riscv-options.cpp','-o',w/'riscv-options.o')
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        assert set(objs)==set(ref)
        delta=sorted(n for n in ref if ref[n]!=objs[n])
        if tag=='base':assert not delta
        if tag=='entry':assert delta==['X86Sse64Output.c.o'],delta
        if tag=='records':assert delta==['X86Sse64Output.c.o','X86Vex32Output.c.o'],delta
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        if tag=='base':assert img==json.loads((r/'measured-base.json').read_bytes())
        exe=w/('options-'+tag);run('clang++',w/'riscv-options.o',lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        run('clang','-std=c11','-O2','-I',base,'-I',base/'include',r/'memory-test.c',lib,'-lm','-o',w/'memory-edges')
        count=int(get(w/'memory-edges'));assert count==221788,count
        save('memory-edges-'+tag,dict(comparisons=count))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    verified={}
    exe=w/'split-options';run('clang++','-std=c++17','-O2','-I',base/'include',r/'split-options.cpp','-ldl','-o',exe)
    for tag in ('entry','records'):
        row=json.loads(get(exe,w/'base.so',w/(tag+'.so'),'options'));assert row['records']==28375 and row['callback_events']==6 and row['reentrant_details']
        verified[tag]=row
    save('split-validation',verified)
    assert isa=='x86_64';pair=[w/'base.so',w/'records.so']
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'families.cpp','-ldl','-o',w/'families')
    guard={}
    for tag in ('entry','records'):
        for api in (0,1):
            out=list(map(int,get(w/'families',w/'base.so',w/(tag+'.so'),str(api)).split()))
            assert out[0]==10809344+4*2*8*32*256*2 and 0<out[2]<out[1]<out[0],out
            guard[tag+'/'+str(api)]=out
    save('family-guard',guard)
    original_cases=dict(cases)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    refs=json.loads((r/'reference-spans.json').read_bytes())[isa];spans={}
    for key,(mode,data,index,bits) in cases.items():
        if mode:continue
        raw=get(w/'score-records','audit','0','1',data,index,bits);lines=[list(map(int,k.split())) for k in raw.splitlines()];assert all(s[3]==s[4] and s[5]==s[1] for s in lines)
        spans[key]=[hashlib.sha256(raw.encode()).hexdigest(),len(lines),sum(s[4] for s in lines)]
    assert spans==refs;save('spans',spans);save('cpu-model',json.loads(get('lscpu','-J')))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,pair,get,json.loads((r/'published-panels.json').read_bytes()));save('pe32-panels',panels)

    from public_samples import check_public
    check_public(r,w,base,cases,save,isa)
    from riscv_modes import measure
    measure(r,w,save,isa)
    if isa=='x86_64':
        from firmware_inputs import firmware
        bios,spans,evidence=firmware(w,images)
        previous=json.loads((r/'firmware-reference.json').read_bytes())
        assert all(evidence[k]==previous[k] for k in ('source','extents','code_bytes','code_sha256','extent_sha256','records')),(evidence,previous)
        save('seabios',evidence)
    targets={stem:FixedProgram(w,stem,save) for stem in ('score','att')};obs={}
    def time(key,stem,engines,form):
        labels=[(tag,eng,copy) for eng in engines for tag in (('records',) if eng in ('fast','iced') else stages) for copy in ('','-copy')]
        def visit(label,n):
            tag,eng,copy=label;exe=targets[stem].select(tag+copy)
            return list(map(int,get('setarch',isa,'-R',exe,*form(eng,n)).split()))
        reps=1;first={t:visit(t,1) for t in labels}
        while min(min(v[:2]) for v in first.values())<25000:
            reps*=4;first={t:visit(t,reps) for t in labels}
        assert len({tuple(v[2:5]) for v in first.values()})==1,(key,first)
        reps=max(1,math.ceil(5e6*reps/min(v[0] for v in first.values())))
        want={t:visit(t,reps)[2:] for t in labels}
        for tag,eng,copy in labels:
            assert want[tag,eng,copy]==want[tag,eng,'']
            if eng not in ('fast','iced'):assert want[tag,eng,'']==want['base',eng,'']
        blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
        for _ in range(17):
            rng.shuffle(labels);blk={}
            for t in labels+labels[::-1]:
                v=visit(t,reps);assert min(v[:2])>0 and v[2:]==want[t]
                j=blk.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);j[0]+=v[0];j[1]+=v[1]
            blocks.append(blk)
        obs[key]=dict(reps=reps,blocks=blocks);save('timings',obs)
    for key,(mode,f,ix,bits) in cases.items():
        eng=['private','capstone','iced']+(['fast'] if mode else [])
        time('score/'+key,'score',eng,lambda engine,n:[engine,str(mode),str(n),f,ix,bits])
        if mode and (key.rsplit('/',1)[0] in panels or key.rsplit('/',1)[0] in ('openssl-ifma','putty-32-0.85','putty-complete','jpeg-avx2-i386','libssl3t64-i386','libmvec-amd64')):
            time('att/'+key,'att',['private','capstone'],lambda engine,n:[engine,str(mode),str(n),f,ix,bits])
    if isa=='x86_64':
        for mode in range(3):
            time('firmware/seabios16/'+str(mode),'score',['private','capstone','iced']+(['fast'] if mode else []),lambda eng,n:[eng,str(mode),str(n),bios,spans,'16'])
    assert len([k for k in obs if k.startswith('score/')])==39 and len([k for k in obs if k.startswith('firmware/')])==3
    # The timed programs above retain the original archive. Count actual admitted byte TESTs separately.
    header=base/'arch/X86/X86MemoryOutputImpl.h';original=header.read_text();pos=original.rindex('\treturn true;')
    header.write_text(original[:pos]+"""#if defined(X86_MEMORY_IMMEDIATE) && !defined(X86_GROUP1_IMMEDIATE)
	extern unsigned long long memory_tests[2];
	if (opcode == 0xf6)
		++memory_tests[X86_IMMEDIATE_WIDE != 0];
#endif
"""+original[pos:])
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang','-O2','-c',r/'memory-count.c','-o',w/'counter.o')
    diag=w/'test-census';run('clang++',w/'driver.o',w/'counter.o',lib,ice_lib,*flags,'-o',diag)
    evidence={};counter=w/'counts.txt';env=dict(os.environ,CAPSTONE_MEMORY_TEST_COUNTS=str(counter))
    for key,(mode,raw,idx,bits) in cases.items():
        if mode!=1:continue
        samples=[]
        for n in (1,2):
            ctl=list(map(int,get(w/'score-records','private','1',str(n),raw,idx,bits).split()))
            counter.unlink(missing_ok=True)
            vals=list(map(int,get(diag,'private','1',str(n),raw,idx,bits,env=env).split()))
            assert vals[2:]==ctl[2:]
            samples.append(list(map(int,counter.read_text().split())))
        hits=[v-u for u,v in zip(*samples)];assert len(hits)==2 and min(hits)>=0
        if bits=='32':assert hits[1]==0
        if bits=='64':assert hits[0]==0
        evidence[key]=dict(admitted=hits,instructions=ctl[2]//2,code=sha(raw),spans=sha(idx))
    assert len(evidence)==13 and 0<evidence['libmvec-amd64/1']['admitted'][1] and 0<evidence['sqlite-pe32/1']['admitted'][0],evidence
    save('memory-census',evidence);header.write_text(original)
    save('complete',dict(complete=True,source=src,isa=isa,images=images,cases=len(obs),iced=m['iced_revision']))
