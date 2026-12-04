"""Measure authentic public binaries against the released tree and a mode-aware reference."""
from pathlib import Path
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp,sys
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
from public_clients import link
def group(r,w,base,build,lib,ice,flags,save,m,cases):
    stages=('base', 'reference', 'correct')
    read=lambda p:json.loads(p.read_bytes())
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    run=lambda *a:sp.run(a,check=True)
    source=read(r/'source.json')
    machine=platform.machine();control=read(r/'base-images.json')[machine]
    assert control['archive']==sha(lib) and get('git','-C',base,'write-tree')==read(r/'tree.json')['tree']
    images={}
    for name in ('att','att-oracle'):
        run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/('att-driver.cpp' if name=='att' else 'att-oracle.cpp'),'-o',w/(name+'.o'))
    att_boot=w/'att-bootstrap'
    run('clang++',w/'att.o',lib,ice,*flags,'-o',att_boot)
    assert sha(att_boot)==control['att'] and sha(w/'runner')==control['score_program']
    patch=r/'release.patch';assert sha(patch)==source['base']['sha256']
    get('git','-C',base,'apply','--index',patch)
    assert get('git','-C',base,'write-tree')==source['base']['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    control=read(r/'release-images.json')[machine];assert sha(lib)==control['archive']
    for stage in stages:
        if stage!='base':
            info=source[stage];patch=r/(stage+'.patch')
            assert sha(patch)==info['sha256'] and info['patch_base']==source['base']['commit']
            get('git','-C',base,'read-tree','--reset','-u',source['base']['tree'])
            get('git','-C',base,'apply','--index',patch)
            assert get('git','-C',base,'write-tree')==info['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        score=w/('score-'+stage);run('clang++',w/'driver.o',lib,ice,*flags,'-o',score);shutil.copyfile(score,w/(score.name+'-copy'))
        if stage=='base':
            if 'score' in control:assert sha(score)==control['score']
            run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include',r/'score-oracle.cpp',lib,ice,*flags,'-o',w/'score-oracle')
        link(r,w,base,lib,flags,stage,save)
        att=w/('att-'+stage);run('clang++',w/'att.o',lib,ice,*flags,'-o',att);shutil.copyfile(att,w/(att.name+'-copy'))
        if stage=='base':
            run('clang++',w/'att-oracle.o',lib,ice,*flags,'-o',w/'att-oracle')
            run('clang++','-O3','-std=c++17','-I',base/'include',r/'api-oracle.cpp',lib,*flags,'-o',w/'api-oracle')
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        images[stage]=dict(score=sha(score),archive=sha(lib),api=sha(w/('api-'+stage)),att=sha(att),objects=objs)
        prior=images['base']['objects'];delta={n for n in objs.keys()|prior.keys() if objs.get(n)!=prior.get(n)}
        expected={'X86Mapping.c.o'} if stage!='base' else set()
        assert delta==expected,(stage,delta,expected)
        if stage=='base':
            baseline_members=list(objs)
            assert images[stage]['api']==control['api']
            if 'att' in control:assert images[stage]['att']==control['att']
        else:assert list(objs)==baseline_members
        run('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base/'include',base/'tests/unit/x86_mapping_counts.c',lib,'-o',w/'count-check')
        run(w/'count-check')
        run(sys.executable,'-B',base/'suite/synctools/x86_mapping_counts.py','--check')
        if stage!='base':
            run('clang','-std=c11','-O2','-I',base/'include',base/'tests/unit/x86_reg_access.c',lib,'-lm','-o',w/'clear-tests');run(w/'clear-tests')

        if stage=='base':run('clang++','-O2','-std=c++17','-I',base/'include',r/'probe.cpp','-ldl','-o',w/'probe')
        module=w/(stage+'.so')
        run('clang','-O2','-shared','-fPIC','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',module)
        probes=list(map(int,get(w/'probe',module,str(int(stage!='base'))).split()))
        assert probes==[576,144,144,288];save('probes-'+stage,probes)
        if stage!='base':
            shared=w/('domain-'+stage+'.so')
            defs=['-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-DMAPPING_LIBRARY']
            run('clang','-shared','-fPIC','-std=c11','-O2',*defs,'-I',base,'-I',base/'include',r/'mapping-domain.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',shared)
    run('clang','-std=c11','-O2','-I',base/'include',r/'mapping-domain.c','-ldl','-o',w/'domain-check')
    raw=list(map(int,get(w/'domain-check',w/'domain-reference.so',w/'domain-correct.so').split()))
    assert raw==[2396196,554724,1841472],raw;save('mapping-domain',raw)
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,[w/'reference.so',w/'correct.so'],get,read(r/'published-panels.json'));save('complete-panels',panels)
    save('archive-images',images)
    affinity=['setarch',machine,'-R'];os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    layouts={key:FixedProgram(w,key,save) for key in ('api','att','score')}
    def visit_key(stem,case,style,bits,engine,form):
        first_key=stem+'/'+engine+'/'+case+'/'+str(style)
        def visit(tag,n):
            exe=w/(stem+'-oracle') if tag=='oracle' else layouts[stem].select(tag)
            return list(map(int,get(*affinity,exe,*form(n)).split()))
        first=visit('base',1);assert len(first)==6 and min(first[:2])>0 and first[2]>0,(first_key,first)
        reps=max(1,math.ceil(7e6/first[0]))
        raw=visit('base',reps)[2:]
        corrected=visit('oracle',reps)[2:] if bits==32 and style==2 else raw
        assert raw[:3]==corrected[:3]
        tags=[k+c for k in stages for c in ('','-copy')]
        checks={k:(raw if k.removesuffix('-copy')=='base' else corrected) for k in tags}
        for tag,val in checks.items():assert visit(tag,reps)[2:]==val,(first_key,tag,val)
        rng=random.Random(first_key+os.environ['GITHUB_RUN_ID']+platform.node());blocks=[]
        for _ in range(19):
            rng.shuffle(tags);block={}
            for tag in tags+tags[::-1]:
                out=visit(tag,reps);assert out[2:]==checks[tag] and min(out[:2])>0,(first_key,tag)
                row=block.setdefault(tag,[0,0]);row[0]+=out[0];row[1]+=out[1]
            blocks.append(block)
        times[first_key]=dict(blocks=blocks,reps=reps,control=raw,expected=corrected);save('timings',times)
    times={};fixtures={}
    for name in ('jpeg-avx2-i386','libssl3t64-i386','putty-32-0.85','putty-64-0.85','libmvec-amd64'):
        _,f,ix,b=cases[name+'/0'];bits=int(b)
        address,={int(line.split()[2])-int(line.split()[0]) for line in ix.read_text().splitlines()}
        for style in (0,1,2):
            arch='i386' if bits==32 else 'amd64'
            visit_key('api',name,style,bits,'public',lambda n:[arch,f,str(style),str(n),str(address)])
    for sample in read(r/'training.json'):
        arch=sample['arch'];deb=w/(arch+'.deb')
        run('curl','-fsSL','--retry','3','--max-time','120',sample['url'],'-o',deb);assert sha(deb)==sample['package_sha256']
        data=deb_binary(deb,'ls');deb.unlink();sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text')
        raw=sec.data();f=w/(arch+'.text');f.write_bytes(raw);address=sec['sh_addr']
        fixtures[arch]=dict(package=sample['package_sha256'],binary=hashlib.sha256(data).hexdigest(),text=sha(f),bytes=len(raw),address=address)
        name='aarch64' if arch=='arm64' else arch
        for style in (0,1,2):visit_key('api',arch,style,0,'public',lambda n:[name,f,str(style),str(n),str(address)])
    save('foreign-fixtures',fixtures)
    for name in ('putty-32-0.85','putty-complete','openssl-ifma','openssl-expanded','jpeg-avx2-i386'):
        _,f,ix,b=cases[name+'/0']
        for style in (1,2):
            for engine in ('private','capstone'):
                visit_key('att',name,style,int(b),engine,lambda n:[engine,str(style),str(n),f,ix,b])
    for name in ('jpeg-avx2-i386','libssl3t64-i386','putty-32-0.85','putty-64-0.85','libmvec-amd64','openssl-ifma',*panels):
        _,f,ix,b=cases[name+'/0']
        for style in (0,1,2):
            for engine in ('private','capstone'):
                visit_key('score',name,style,int(b),engine,lambda n:[engine,str(style),str(n),f,ix,b])
    assert len(times)==110 and len(fixtures)==5
    save('complete',dict(complete=True,source=source,isa=machine,cases=len(times),inputs=m['provenance']))
