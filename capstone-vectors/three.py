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
    src=json.loads((r/'source.json').read_bytes());stages=('base','records');selected='records';images={};isa=platform.machine()
    from index_census import count_ifma
    import re,shlex
    control=json.loads((r/'base-images.json').read_bytes())[isa]
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    solo_images={}
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        assert set(objs)==set(ref)
        delta=sorted(n for n in ref if ref[n]!=objs[n]);assert delta==(['X86ATTRegisterOutput.c.o','X86Vex3MemoryOutput.c.o'] if tag=='records' and isa=='x86_64' else []),(tag,delta)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        single=w/'riscv-build'
        run('cmake','-G','Ninja','-S',base,'-B',single,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_RISCV_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF')
        run('cmake','--build',single,'--target','capstone_static','--parallel','4')
        archlib,=single.rglob('libcapstone.a')
        members={n:hashlib.sha256(sp.check_output(['ar','p',archlib,n])).hexdigest() for n in get('ar','t',archlib).splitlines()}
        assert 'RISCVDisassembler.c.o' in members and 'X86DisassemblerDecoder.c.o' not in members
        if tag=='base':original=members
        else:
            assert members==original
        solo=w/('solo-'+tag);run('clang++','-O3','-std=c++17','-I',base/'include',r/'public-only.cpp',archlib,*flags,'-o',solo);shutil.copyfile(solo,w/(solo.name+'-copy'))
        run('clang','-shared','-fPIC','-Wl,--whole-archive',archlib,'-Wl,--no-whole-archive','-lm','-o',w/('solo-'+tag+'.so'))
        solo_images[tag]=dict(archive=sha(archlib),client=sha(solo),member=members['RISCVDisassembler.c.o'])
        qualified=json.loads((r/'qualified-libraries.json').read_bytes())[platform.machine()]
        shared=w/'mixed-shared-build'
        shared_flags=['-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_STATIC_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF']
        run('cmake','-G','Ninja','-S',base,'-B',shared,*shared_flags,*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in ('ARM','AARCH64','MIPS','PPC','X86','RISCV')])
        run('cmake','--build',shared,'--target','capstone_shared','--parallel','4')
        dso,=[f for f in shared.rglob('libcapstone.so*') if f.is_file() and not f.is_symlink()]
        img['dso']=sha(dso)
        expected=json.loads((r/'scoped-reference.json').read_bytes())[isa][tag]
        assert all(img[k]==v for k,v in expected.items()),(isa,tag,img,expected)
        shutil.copyfile(dso,w/('public-'+tag+'.so'))
        if tag=='base':assert img['dso']==qualified['dso'] and all(img[k]==v for k,v in qualified['static']['records'].items())
        assert solo_images[tag]==qualified['solo'][tag]
        gen=w/'native-register-generator';run('clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_vector_output.cpp',lib,'-lm','-o',gen)
        assert sp.check_output([gen,'--vex-register-immediates'])==(base/'arch/X86/X86GenVexRegisterImmediates.inc').read_bytes()
        assert sp.check_output([gen])==(base/'arch/X86/X86GenVectorOutput.inc').read_bytes()
        assert sp.check_output([gen,'--vex-base-memory'])==(base/'arch/X86/X86GenVexBaseMemory.inc').read_bytes()
        if isa=='x86_64':
            commands=json.loads((build/'compile_commands.json').read_bytes());cmd,=[c for c in commands if Path(c['file']).name=='X86ATTInstPrinter.c'];args=shlex.split(cmd['command']);args=args[:args.index('-o')]
            regs=(base/'arch/X86/X86GenRegisterName.inc').read_text();num=len([v for v in re.search(r'RegAsmOffset\[\]\s*=\s*\{([^}]+)\}',regs)[1].split(',') if v.strip()])
            exe=w/('verify-stream-'+tag);sp.run([*args,'-I',base,'-DLEGACY_REGS='+str(num),r/'register-stream.c',lib,'-lm','-o',exe],check=True,cwd=cmd['directory'])
            tested=json.loads(get(exe));assert tested=={'names':340,'states':11206400,'callbacks':4169760};save('stream-'+tag,tested)
        asm=get('objdump','-d','--disassemble=RISCV_LLVM_getInstruction',w/('api-'+tag));assert 'RISCV_LLVM_getInstruction>:' in asm
        save('riscv-decode-'+tag,asm)
        run('python3','-B',base/'suite/synctools/aarch64_postprocess.py','--check')
        run('python3','-B',base/'tests/unit/test_aarch64_postprocess.py')
        run('python3','-B',base/'suite/synctools/operand_writeback.py','--check')
        run('python3','-B',base/'tests/unit/test_operand_writeback.py')
        cc=['clang','-O2','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include']
        run(*cc,r/'membership.c',lib,'-o',w/'membership')
        assert int(get(w/'membership'))==4915200
        unit=base/'tests/unit/writeback_postprocess.c'
        for arch,library in [('RISCV',lib),('RISCV',archlib),('ARM',lib)]:
            run(*cc,*(['-DRISCV_PACKED_WRITEBACK'] if library==archlib and isa=='aarch64' else []),'-DWRITEBACK_TEST_'+arch,unit,library,'-lm','-o',w/'oracle')
            run(w/'oracle')
        asm=get('objdump','-d','--disassemble=MCInst_handleWriteback',w/('api-'+tag))
        assert 'MCInst_handleWriteback>:' in asm
        save('writeback-'+tag,asm)


        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
        count_ifma(r,w,base,build,lib,tag,img,cases,save)
    save('images',images)
    for stem in ('real-full','compare'):
        run('clang++','-O2','-std=c++17','-I',base/'include',r/(stem+'.cpp'),'-ldl','-o',w/stem)
    pair=[w/'base.so', w/'records.so'];proof={};modes={}
    bx=w/'native-blend-contract';run('clang++','-std=c++17','-O2','-I',base/'include',r/'blend.cpp','-ldl','-o',bx)
    checked={}
    for tag,libs,nenv in [('public-static',pair,os.environ),('native',pair,dict(os.environ,TEST_NATIVE_BLEND='1')),('shared',[w/'public-base.so',w/'public-records.so'],os.environ)]:
        counts=get(bx,*libs,env=nenv).split()
        assert counts[0]=='total' and list(map(int,counts[1:3]))==[2525184,0] and int(counts[3])>0,(tag,counts)
        checked[tag]=counts
    save('native-blends',checked)
    exe=w/'acc-domain'
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'guard.cpp','-ldl','-o',exe)
    guards={}
    for label,libs,env in [('fixed-and-public',pair,os.environ),('shared',[w/'public-base.so',w/'public-records.so'],dict(os.environ,ACC_PUBLIC_ONLY='1'))]:
        row=list(map(int,get(exe,*libs,env=env).split()))
        assert row==[11069184,5795072],(label,row)
        guards[label]=row
    save('acc-domain',guards)
    exe=w/'indexed-domain'
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'indexed.cpp','-ldl','-o',exe)
    guards={}
    for label,libs,env in [('native',pair,dict(os.environ,TEST_NATIVE_INDEX='1')),('public-static',pair,os.environ),('public-shared',[w/'public-base.so',w/'public-records.so'],os.environ)]:
        row=get(exe,*libs,env=env).split()
        assert row==['total','2961408','0','1815424'],(label,row)
        guards[label]=row
    save('indexed-domain',guards)
    if isa=='x86_64':
        header=base/'arch/X86/X86VexIndexedMemory.h';original=header.read_text();needle='vex_aligned_load_rows[flags & 1]';assert original.count(needle)==1
        try:
            header.write_text(original.replace(needle,'vex_aligned_load_rows[0]'));run('cmake','--build',build,'--parallel','4','--target','capstone_static')
            mutant=w/'indexed-mutant.so';run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',mutant)
            wrong=get(exe,pair[0],mutant,env=dict(os.environ,TEST_NATIVE_INDEX='1')).splitlines();q=wrong[-1].split()
            assert q[0]=='total' and q[1]=='2961408' and int(q[2])>0 and q[3]=='1815424',wrong[:3]
            save('indexed-mutant',dict(summary=q,first=wrong[0]))
            mutant.unlink()
        finally:
            header.write_text(original);run('cmake','--build',build,'--parallel','4','--target','capstone_static');assert sha(lib)==images['records']['archive']






    save('standalone',solo_images)
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'aarch64-domain.cpp','-ldl','-o',w/'aarch64-domain')
    counts=list(map(int,get(w/'aarch64-domain',*pair).split()));assert counts==[2752512,131072];proof['mixed']=counts
    opts=json.loads(get(w/'compare',*pair,'options'));assert opts['records']==28375 and opts['callback_events']==6
    for key in ('putty-32-0.85','putty-64-0.85','openssl-ifma','libmvec-amd64','jpeg-avx2-i386','libssl3t64-i386'):
        _,raw,ix,bits=cases[key+'/0']
        for style in range(8):
            v=list(map(int,get(w/'real-full',*pair,raw,ix,bits,str(style)).split()));assert v[0]>0;modes[key+'/'+str(style)]=v
    save('semantics',dict(domain=proof,options=opts,real=modes))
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

    if isa=='x86_64':
        from firmware_inputs import firmware
        bios,spans,evidence=firmware(w,images)
        previous=json.loads((r/'firmware-reference.json').read_bytes())
        assert all(evidence[k]==previous[k] for k in ('source','extents','code_bytes','code_sha256','extent_sha256','records')),(evidence,previous)
        save('seabios',evidence)
    targets={stem:FixedProgram(w,stem,save) for stem in ('api','score','att','solo')};obs={}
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
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'foreign-records.cpp','-ldl','-o',w/'foreign-records')
    records={};inputs={}
    for sample in json.loads((r/'training.json').read_bytes()):
        arch=sample['arch'];deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180','--output',deb,sample['url']);assert sha(deb)==sample['package_sha256']
        for name in (('ls','cat','cp') if arch=='riscv64' else ('ls',)):
            elf=deb_binary(deb,name);section=ELFFile(io.BytesIO(elf)).get_section_by_name('.text');sample_key=arch if name=='ls' else arch+'-'+name
            f=w/(sample_key+'-foreign.bin');f.write_bytes(section.data());addr=str(section['sh_addr'])
            inputs[sample_key]=dict(package=sample['package_sha256'],binary=hashlib.sha256(elf).hexdigest(),text=sha(f),bytes=f.stat().st_size)
            results=list(map(int,get(w/'foreign-records',*pair,f,arch).split()));assert results[0]>0;records[sample_key]=results;save('foreign-records',records)
            if arch=='riscv64':
                sv=list(map(int,get(w/'foreign-records',w/'solo-base.so',w/'solo-records.so',f,arch).split()))
                assert sv==results,(sample_key,sv,results)
            for stem in (('api','solo') if arch=='riscv64' else ('api',)):
                for mode in range(3):
                    time(stem+'/'+sample_key+'/'+str(mode),stem,['public'],lambda eng,n:['aarch64' if arch=='arm64' else arch,f,str(mode),str(n),addr])
        deb.unlink()
    for name in ('putty-32-0.85','putty-64-0.85','libmvec-amd64','jpeg-avx2-i386','libssl3t64-i386'):
        _,f,ix,bits=cases[name+'/0'];addr,={int(row.split()[2])-int(row.split()[0]) for row in ix.read_text().splitlines()}
        for mode in range(3):
            time('api/'+name+'/'+str(mode),'api',['public'],lambda eng,n:['i386' if bits=='32' else 'amd64',f,str(mode),str(n),str(addr)])
    if isa=='x86_64':
        for mode in range(3):
            time('firmware/seabios16/'+str(mode),'score',['private','capstone','iced']+(['fast'] if mode else []),lambda eng,n:[eng,str(mode),str(n),bios,spans,'16'])
    assert len(obs)==(107 if isa=='x86_64' else 104) and len(inputs)==7
    save('foreign-fixtures',inputs);save('complete',dict(complete=True,source=src,isa=isa,images=images,cases=len(obs),iced=m['iced_revision']))

