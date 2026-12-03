from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
import hashlib,io,json,math,os,platform,random,shutil,statistics,subprocess as sp

def group(r,w,source,build,archive,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    rd=lambda f:json.loads(f.read_bytes())
    get=lambda *a,**kw:sp.check_output(a,text=True,**kw).strip()
    def run(*a):sp.run(a,check=True)
    src=rd(r/'source.json');isa=platform.machine()
    assert sha(archive)==rd(r/'base-images.json')[isa]['archive']
    b=w/'shared-build';images={};parts={}
    cache=['-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_STATIC_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF']
    cache += ['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in ('ARM','AARCH64','MIPS','PPC','X86','RISCV')]
    for tag in ('base','records'):
        active=tag=='records' and isa=='x86_64'
        if tag=='records':
            patch=r/'records.patch';assert sha(patch)==src[tag]['sha256'];run('git','-C',source,'apply','--index',patch)
        assert get('git','-C',source,'write-tree')==src[tag]['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4');assert sha(archive)==rd(r/'base-images.json')[isa]['archive']
        run('cmake','-G','Ninja','-S',source,'-B',b,*cache)
        run('cmake','--build',b,'--parallel','4','--target','capstone_shared')
        shared,=[f for f in b.rglob('libcapstone.so*') if f.is_file() and not f.is_symlink()]
        exe=w/('module-'+tag);shutil.copyfile(shared,exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        with exe.open('rb') as stream:
            elf=ELFFile(stream);dynamic=elf.get_section_by_name('.dynamic')
            soname,=[x.soname for x in dynamic.iter_tags('DT_SONAME')]
            code=elf.get_section_by_name('.cs_x86_postprinter_text')
            data=elf.get_section_by_name('.cs_x86_postprinter_data')
            assert code is not None and data is not None and data['sh_size']==185
            symbols=elf.get_section_by_name('.symtab')
            names={s.name for s in symbols.iter_symbols() if s['st_shndx']!='SHN_UNDEF'}
            readers=sorted(n for n in names if n in ('X86_decodeFixedRecord32','X86_decodeFixedRecord64'))
            assert len(readers)==(2 if active else 0),readers
            exports=sorted(s.name for s in elf.get_section_by_name('.dynsym').iter_symbols() if s['st_shndx']!='SHN_UNDEF' and s['st_info']['bind'] in ('STB_GLOBAL','STB_WEAK') and s['st_other']['visibility'] in ('STV_DEFAULT','STV_PROTECTED') and s.name)
            assert 'cs_disasm_iter' in exports
        jumps=get('objdump','-d','--disassemble=cs_decode_full_insn',exe)
        into=get('objdump','-d','--disassemble=cs_disasm_iter',exe)
        reached=[s for s in readers if '<'+s+'>' in into]
        assert 'cs_decode_full_insn>:' in jumps and reached==readers and 'X86_decodePublicRecord' not in names
        assert not any('<'+s+'>' in jumps for s in readers)
        assert '<cs_decode_full_insn>' in into and ('<X86_readPackedScanRecord>' in into)==active
        vexjumps=get('objdump','-d','--disassemble=X86_decodeOutputMiss64',exe) if active else ''
        assert ('X86_writeVexOutputMiss' in names)==active and ('<X86_writeVexOutputMiss>' in vexjumps)==active
        if not active:assert sha(exe)==rd(r/'confirmed-modules.json')[isa]
        aliases={f.relative_to(b).as_posix():sha(f) for f in b.rglob('*.c.o')};assert len(aliases)>40
        parts[tag]=aliases
        images[tag]=dict(library=sha(exe),size=exe.stat().st_size,soname=soname,postprinter=code['sh_size'],readers=readers,direct=reached,exports=exports)
    assert parts['base'].keys()<=parts['records'].keys() and images['base']['soname']==images['records']['soname']
    change=sorted(n for n,v in parts['base'].items() if parts['records'][n]!=v)
    added=sorted(parts['records'].keys()-parts['base'].keys())
    save('shared-images',dict(images=images,changed=change,added=added,object_count=len(parts['base'])))
    assert images['base']['exports']==images['records']['exports'],[set(i['exports'])-set(j['exports']) for i,j in ((images['records'],images['base']),(images['base'],images['records']))]
    if isa=='x86_64':
        assert {Path(n).name for n in added}>={'X86Vex32Output.c.o','X86Sse64Output.c.o','X86MemoryFallback32.c.o','X86VectorFallback64.c.o','X86RegisterFallback32.c.o','X86Vex3MemoryOutput.c.o','X86BatchScan.c.o'},added
        assert {Path(n).name for n in change}=={'cs.c.o','X86DisassemblerDecoder.c.o'},change
    else:assert not added and not change and images['base']==images['records']
    module=FixedProgram(w,'module',save);folder=w/'load';folder.mkdir();(folder/soname).symlink_to(module.path)
    env=dict(os.environ,LD_LIBRARY_PATH=str(folder))
    x=w/'score-public-dynamic';f=w/'public-dynamic';cmp=w/'record-dynamic'
    clang=['clang++','-std=c++17','-O3','-DNDEBUG','-I',source,'-I',source/'include']
    run(*clang,r/'score-dynamic.cpp',w/'module-base',ice_lib,*flags,'-o',x)
    att=w/'score-att';run(*clang,r/'score-att-dynamic.cpp',w/'module-base',ice_lib,*flags,'-o',att)
    run(*clang,r/'public-only.cpp',w/'module-base','-o',f)
    run(*clang,r/'shared-compare.cpp','-ldl','-o',cmp)
    assert all(str(folder/soname) in get('ldd',exe,env=env) for exe in (x,f,att))
    save('clients',dict(score=sha(x),att=sha(att),api=sha(f),load=soname))
    assert rd(r/'reference-shared-clients.json')[isa]==dict(score=sha(x),att=sha(att),api=sha(f),load=soname)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    prefix=['setarch',isa,'-R'];spans={};checks={};obs={}
    def time(key,engines,args):
        labels=[(tag,eng,copy) for eng in engines for tag in (('records',) if eng in ('fast','iced') else ('base','records')) for copy in ('','-copy')]
        def visit(label,n):
            tag,eng,copy=label;module.select(tag+copy);return list(map(int,get(*prefix,*args(eng,n),env=env).split()))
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
                k=blk.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);k[0]+=v[0];k[1]+=v[1]
            blocks.append(blk)
        obs[key]=dict(reps=reps,blocks=blocks);save('timings',obs)
    source_pair=[w/'module-base',w/'module-records']
    opcheck=w/'option-iterator'
    run('clang','-std=c11','-O2','-I',source/'include',source/'tests/unit/text_option.c',w/'module-base','-o',opcheck)
    options={}
    for tag in ('base','records'):
        module.select(tag);options[tag]=get(opcheck,env=env)
    assert options=={'base':'','records':''}
    if isa=='x86_64':
        opt_header=source/'cs_disasm_internal.h';good_header=opt_header.read_text()
        good_call='r = X86_decodeFixedRecord32(handle, *code, *size, insn, &insn_size);'
        assert good_header.count(good_call)==1
        try:
            opt_header.write_text(good_header.replace(good_call,'r = decode_insn(handle, *code, *size, insn, &insn_size, true, false);'))
            run('cmake','--build',b,'--target','capstone_shared','--parallel','4')
            assert sha(shared)!=images['records']['library']
            bad=sp.run([opcheck],env=dict(env,LD_LIBRARY_PATH=str(shared.parent)),capture_output=True,text=True)
            assert bad.returncode==1 and 'iterator follows syntax changes on the same handle' in bad.stderr,(bad.returncode,bad.stderr)
            options['mutated_syntax_detected']=True
        finally:
            opt_header.write_text(good_header);run('cmake','--build',b,'--target','capstone_shared','--parallel','4');assert sha(shared)==images['records']['library']
    save('option-routes',options)

    proof={};opt_env=dict(env,PUBLIC_VEX_DETAIL='1')
    probe=w/'prefix-contract';run(*clang,r/'prefix.cpp','-ldl','-o',probe)
    receipt={'normal':get(probe,*source_pair),'mutant':None}
    assert receipt['normal'].split()==['total','221344','0','46160'],receipt
    if isa=='x86_64':
        cmake=source/'CMakeLists.txt';good=cmake.read_text()
        flag='        set_property(SOURCE arch/X86/X86VexRegisterImmediate.c APPEND PROPERTY\n            COMPILE_DEFINITIONS "$<$<CONFIG:Release>:X86_VEX3_SIGN_MASK_RECORD>")\n'
        assert good.count(flag)==1
        try:
            cmake.write_text(good.replace(flag,''));run('cmake','--build',b,'--target','capstone_shared','--parallel','4')
            assert sha(shared)!=images['records']['library']
            receipt['mutant']=get(probe,w/'module-base',shared)
            assert receipt['mutant'].splitlines()[0].endswith('invalid/0\trorx/6') and receipt['mutant'].splitlines()[-1].split()==['total','221344','288','46160'],receipt
        finally:
            cmake.write_text(good);run('cmake','--build',b,'--target','capstone_shared','--parallel','4')
        assert sha(shared)==images['records']['library']
    unit=w/'vex-public-api';run('clang','-O2','-I',source/'include',source/'tests/unit/x86_vex_legacy_prefix.c',w/'module-base','-o',unit)
    for tag in ('base','records'):
        module.select(tag);get(unit,env=env)
    save('vex-prefix-contract',receipt)
    exe=w/'blend-domain'
    run(*clang,r/'blend.cpp','-ldl','-o',exe)
    normal=get(exe,*source_pair).split();assert normal==['total','2525184','0','1365504'],normal
    blend={'normal':normal}
    if isa=='x86_64':
        file=source/'arch/X86/X86VexRegisterImmediate.c';good=file.read_text();key='code[5] >> 4'
        assert good.count(key)==1
        try:
            file.write_text(good.replace(key,'code[5] >> 5'))
            run('cmake','--build',b,'--target','capstone_shared','--parallel','4')
            assert sha(shared)!=images['records']['library']
            mutant=get(exe,w/'module-base',shared).splitlines()
            summary=mutant[-1].split();assert summary==['total','2525184','93216','1365504'],(summary,mutant[:1])
            blend['mutated']=summary
        finally:
            file.write_text(good);run('cmake','--build',b,'--target','capstone_shared','--parallel','4')
            assert sha(shared)==images['records']['library']
    save('public-blends',blend)


    for stem,expected in [('vex3-domain',11796480),('vex2-private-domain',13107200)]:
        run(*clang,r/(stem+'.cpp'),'-ldl','-o',w/stem)
        v=list(map(int,get(w/stem,*source_pair,env=opt_env).split()))
        assert v[0]==expected and min(v)>0;proof[stem]=v
    for stem in ('public-verify','compare','real-full'):run(*clang,r/(stem+'.cpp'),'-ldl','-o',w/stem)
    run(*clang,r/'scan-all-ops.cpp','-ldl','-o',w/'scan-all-ops')
    scalar=int(get(w/'scan-all-ops',*source_pair,env=opt_env))
    assert scalar==3*2*14*256*256*6
    public=get(w/'public-verify',*source_pair,env=opt_env)
    assert public=='equal public records, cursor and errors for 69140480 inputs',public
    opts=json.loads(get(w/'compare',*source_pair,'options',env=opt_env))
    assert opts['records']==28375 and opts['callback_events']==6 and opts['reentrant_details']
    real={}
    for key in ('putty-32-0.85','putty-64-0.85','openssl-ifma','libmvec-amd64','jpeg-avx2-i386','libssl3t64-i386'):
        _,raw,ix,bits=cases[key+'/0']
        for style in range(8):
            v=list(map(int,get(w/'real-full',*source_pair,raw,ix,bits,str(style),env=opt_env).split()))
            assert len(v)>0 and v[0]>0;real[key+'/'+str(style)]=v
    save('fixed-reader-semantics',dict(scalar=scalar,vex=proof,guarded=public,options=opts,real=real))

    from holdout import extend
    panels=extend(r,w,clang,ice_lib,flags,module,env,get,run,source_pair,cases,save)
    for key,(mode,raw,index,bits) in cases.items():
        if mode:continue
        for tag in ('base','records'):
            module.select(tag);out=get(*prefix,x,'audit','0','1',raw,index,bits,env=env)
            rows=[list(map(int,s.split())) for s in out.splitlines()];assert all(s[3]==s[4] and s[5]==s[1] for s in rows)
            z=[hashlib.sha256(out.encode()).hexdigest(),len(rows),sum(s[4] for s in rows)]
            if key.split('/')[0] in panels:
                assert len(rows)==panels[key.split('/')[0]]['ranges'] and sum(row[1] for row in rows)==panels[key.split('/')[0]]['eligible_bytes']
                if key in spans:assert z==spans[key]
            else:assert z==rd(r/'reference-spans.json')[isa][key]
            spans[key]=z
        # Use bytes from the measured extents for record comparison, including SIMD holdouts.
        data=raw.read_bytes();sample=w/'comparison.bin';raw_parts=[]
        for line in index.read_text().splitlines():
            off,length,_=map(int,line.split());raw_parts.append(data[off:off+min(length,4096)])
            if sum(map(len,raw_parts))>=65536:break
        sample.write_bytes(b''.join(raw_parts));checks[key]=list(map(int,get(cmp,*source_pair,sample,'x86').split()))
        assert checks[key][0]>checks[key][1] and checks[key][2]>0
    save('spans',spans);save('records',checks)
    for key,(mode,raw,index,bits) in cases.items():
        eng=['capstone','iced']+(['fast'] if mode else [])
        time('score/'+key,eng,lambda e,n:[x,e,str(mode),str(n),raw,index,bits])
        if mode:time('att/'+key,['public'],lambda e,n:[att,'capstone',str(mode),str(n),raw,index,bits])
    fixtures={}
    for sample in rd(r/'training.json'):
        arch=sample['arch'];deb=w/(arch+'.deb')
        run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180','-o',deb,sample['url']);assert sha(deb)==sample['package_sha256']
        binary=deb_binary(deb,'ls');deb.unlink();section=ELFFile(io.BytesIO(binary)).get_section_by_name('.text');raw=w/(arch+'.bin');raw.write_bytes(section.data());addr=str(section['sh_addr'])
        checks[arch]=list(map(int,get(cmp,*source_pair,raw,arch).split()));assert checks[arch][0]>checks[arch][1] and checks[arch][2]>0
        fixtures[arch]=dict(bytes=raw.stat().st_size,text=sha(raw),elf=hashlib.sha256(binary).hexdigest())
        for mode in range(3):time('api/'+arch+'/'+str(mode),['public'],lambda eng,n:[f,'aarch64' if arch=='arm64' else arch,raw,str(mode),str(n),addr])
    assert len(obs)==80 and len(fixtures)==5 and len(spans)==13 and len(checks)==18
    save('records',checks);save('complete',dict(complete=True,source=src,isa=isa,images=images,cases=len(obs),fixtures=fixtures,iced=m['iced_revision']))

