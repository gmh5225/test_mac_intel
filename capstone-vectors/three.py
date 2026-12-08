from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from pe_vectors import prepare
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    save('cpu',json.loads(get('lscpu','--json')))
    spec=rd(r/'source.json')
    meta=prepare(w,rd(r/'pe-inputs.json'));save('inputs',meta)
    bins={'intel':ice_lib}
    adapter=w/'held-out-gas';adapter.mkdir();iced_src=r.parent/'iced-source'
    assert get('git','-C',iced_src,'rev-parse','HEAD')==m['iced_revision']
    cargo=(r/'Cargo.toml').read_text().replace('ICED_ROOT',str(iced_src));assert cargo.count('"intel"')==1
    (adapter/'Cargo.toml').write_text(cargo.replace('"intel"','"gas"'))
    rust=(r/'iced.rs').read_text();assert rust.count('IntelFormatter')==3
    (adapter/'iced.rs').write_text(rust.replace('IntelFormatter','GasFormatter')+(r/'gas-smoke.rs').read_text());shutil.copyfile(r/'Cargo.lock',adapter/'Cargo.lock')
    smoke=sp.check_output(['cargo','test','--locked','--release','--lib','--','--nocapture'],cwd=adapter,text=True)
    assert 'gas_example=add' in smoke and '1 passed' in smoke
    run('cargo','build','--locked','--release',cwd=adapter);bins['att']=adapter/'target/release/libiced_compare.a'
    compare={'intel':r/'intel-equivalence.cpp','att':r/'address-compare.cpp'}
    frozen={};ids={}
    def identity(f):return [f.stat().st_ino,f.stat().st_size,sha(f)]
    for dialect,archive in bins.items():
        only=r/('intel-only.cpp' if dialect=='intel' else 'gas-only.cpp')
        f=w/('iced-'+dialect);run('clang++','-O3','-DNDEBUG','-std=c++17',only,archive,*flags,'-o',f);f.chmod(0o555)
        syms=get('nm','--defined-only',f);assert ' iced_run' in syms and ' cs_disasm_iter' not in syms and ' cs_open' not in syms
        frozen[dialect]=f;ids[dialect]=identity(f)
        run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/(dialect+'-driver.cpp'),'-o',w/(dialect+'.o'))
        run('clang++','-O2','-std=c++17','-I',base/'include',compare[dialect],'-ldl','-o',w/('compare-'+dialect))
    data=w/'libjpeg-pe32.text';boundary={};records={};hits={};members={};all_hits={}
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        active=platform.machine()=='x86_64'
        helpers=[]
        if active:
            run('cmake','--build',build,'--target','capstone_x86_printer_access','--parallel','4')
            helper,=build.rglob('libcapstone_x86_printer_access.a')
            script=base/'arch/X86/X86PrinterAccess.ld'
            helpers=[helper,'-Wl,--wrap=X86_get_op_access','-Wl,-T,'+str(script)]
            helpers+=['-Wl,--wrap=X86_option','-Wl,--wrap=X86_postprinter']
            helpers+=['-Wl,--wrap=X86_scanNativeBatch']
            helpers+=['-Wl,--wrap=X86_decodeRegisterFallback32','-Wl,--wrap=X86_decodeATT32VectorMiss']
        objects={s:hashlib.sha256(sp.check_output(['ar','p',lib,s])).hexdigest() for s in get('ar','t',lib).splitlines()}
        ar=dict(archive=sha(lib),objects=objects)
        if tag=='base': first_archive=ar
        else:
            leaf=set()
            assert set(ar['objects'])-set(first_archive['objects'])==leaf
            assert not set(first_archive['objects'])-set(ar['objects'])
            changed={k for k,v in ar['objects'].items() if v!=first_archive['objects'].get(k)}
            assert not changed,changed
            save('changed-core-objects',sorted(changed))
        save('archive-'+tag,ar)
        x86_helpers={n:hashlib.sha256(sp.check_output(['ar','p',helper,n])).hexdigest()
                     for n in get('ar','t',helper).splitlines()}
        if tag=='base':
            first_helper=x86_helpers
        else:
            assert x86_helpers.keys()==first_helper.keys()
            assert {k for k in x86_helpers if x86_helpers[k]!=first_helper[k]}=={'X86PrinterAccess.c.o'}
        save('helper-'+tag,x86_helpers)

        probe_object=w/('att64-'+tag+'.o')
        probe_object.write_bytes(sp.check_output(['ar','p',lib,'X86ATTPlainEvexOutput.c.o']))
        merged=w/('merged-'+tag)
        run('objcopy','--dump-section','.rodata.str1.1='+str(merged),probe_object)
        dependencies=sorted(line.strip() for line in get('nm','-u',probe_object).splitlines())
        footprint=dict(merged=merged.read_bytes().hex(),dependencies=dependencies)
        save('att64-footprint-'+tag,footprint)
        if tag=='base':
            fixed_footprint=footprint
        else:
            assert footprint['dependencies']==fixed_footprint['dependencies']
            assert footprint['merged']==fixed_footprint['merged']
        sections=get('objdump','-h',probe_object)
        symbols=get('nm','-S','--defined-only',probe_object)
        interested=('tryATT64Output','writeATTScalar64','writeATTPair64','writeATTMoveMemory64','writeATTRoundedRegisters','writeATTVexOutput','X86_disasmIterATT64')
        save('att64-placement-'+tag,dict(sections=sections,symbols=[x for x in symbols.splitlines()
                                                                       if x.split()[-1].split('.')[0] in interested]))
        probe_object.unlink()
        merged.unlink()

        # The unaccelerated direct and whole-archive forms stay byte-identical.
        raw_bridge=w/('raw-'+tag+'.so')
        run('clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',lib,
            '-Wl,--no-whole-archive','-lm','-o',raw_bridge)

        if not active:
            shutil.copyfile(raw_bridge,w/(tag+'.so'))
        else:
            run('clang','-shared','-fPIC','-I',base/'include',r/'bridge.c',
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive',*helpers,'-lm','-o',w/(tag+'.so'))
        from public_clients import link
        link(r,w,base,lib,[*flags,*helpers],tag,save)
        if active:
            link(r,w,base,lib,[*flags,*helpers,'-Wl,--emit-relocs'],tag+'-reloc',save)
        run('cmake','--build',build,'--target','capstone_probe','--parallel','4')
        route,=build.rglob('capstone_probe')
        syms=get('nm','--defined-only',route)
        assert (' __wrap_X86_get_op_access' in syms)==active
        assert (' __wrap_X86_option' in syms)==active
        assert (' __wrap_X86_postprinter' in syms)==active
        raw=sp.check_output([route]);assert len(raw)==4*2*(15297+3)*15
        if tag=='base':canonical=raw
        assert raw==canonical,tag
        if active:
            unit=w/'generator-check'
            run('clang','-std=c11','-O2','-DX86_VERIFY_ACCESS_ROWS','-DCAPSTONE_HAS_X86','-I',base,'-I',base/'include',
                base/'suite/synctools/x86_access_rows.c',lib,'-lm','-o',unit)
            assert get(unit)=='15297 163'
            hw=w/'x87-hardware'
            run('clang','-std=gnu11','-O2','-I',base/'include',base/'tests/unit/x86_x87_environment_hardware.c',
                lib,*helpers,'-lm','-o',hw)
            log=get(hw)
            assert 'translated=0' in log and '608 x87 CPU memory-boundary/access observations' in log
            save('x87-hardware-'+tag,dict(output=log))
        save('opcode-access-'+tag,dict(bytes=len(raw),records=len(raw)//15,sha256=hashlib.sha256(raw).hexdigest()))
        unit=w/'cache-unit';run('clang','-std=c11','-O2','-I',base/'include',base/'tests/unit/detail_option.c',lib,*helpers,'-lm','-o',unit);run(unit)
        seq=w/'transitions';run('clang','-O2','-std=c11','-I',base/'include',r/'transitions.c',lib,*helpers,'-lm','-o',seq)
        transition_rows=[list(map(int,v.split())) for v in get(seq).splitlines()]
        save('transitions-'+tag,transition_rows)
        assert transition_rows==rd(r/'transition-oracle.json'),transition_rows
        unit=w/'mode-switch'
        run('clang','-std=c11','-O2','-I',base/'include',r/'mode-switch.c',lib,*helpers,'-lm','-o',unit)
        record=sp.check_output([unit])
        assert record
        if tag=='base':original_modes=record
        assert record==original_modes,tag
        save('mode-switch-'+tag,dict(bytes=len(record),sha256=hashlib.sha256(record).hexdigest()))
        if active and tag=='entry':
            unit=w/'short-records';run('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86',
                '-I',base,'-I',base/'include',r/'short-records.c',lib,*helpers,'-lm','-o',unit)
            exact_short=get(unit)
            assert exact_short=='61440 first-byte records agree\n61440 iterator records agree'
            save('scalar-equivalence',dict(count=2*61440,output=exact_short))
            oracle=w/'address-oracle'
            run('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-DX86_VERIFY_ATT_REGISTER_RECORDS',
                '-I',base,'-I',base/'include',base/'suite/synctools/x86_att_register_records.c',lib,'-lm','-o',oracle)
            run(oracle)
            save('memory-oracle',dict(canonical=True))
        if active and tag=='entry':
            move=w/'verify-move'
            run('clang','-O2','-std=c11','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM',
                '-I',base,'-I',base/'include',r/'verify-move.c',lib,*helpers,'-lm','-o',move)
            result=get(move)
            assert result=='1160432 records, 1047888 successful decodes'
            save('move-oracle',dict(exact=True,records=1160432))
            shift=w/'verify-shifts'
            run('clang','-O2','-std=c11','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM',
                '-I',base,'-I',base/'include',r/'verify-shifts.c',lib,*helpers,'-lm','-o',shift)
            assert get(shift)=='1419264 shift records agree'
            save('shift-oracle',dict(exact=True,records=1419264))
        if active and tag=='entry':
            asm=get('objdump','-dr','--disassemble=print_att32_vector',helper)
            save('att-dispatch-machine-code',dict(assembly=asm[-6000:]))
            import re
            sections=get('objdump','-h',helper)
            regular=re.findall(r'(?m)^\s+\d+\s+(\.text(?:\.[^\s]+)?)\s+([0-9a-f]+)',sections)
            assert regular,sections
            save('att-isolated-objects',dict(legacy_text_sections=regular))
        if tag=='entry':
            run('python3','-B',base/'suite/synctools/x86_att_register_forms.py','--check')



        from call_cost import cost,measured_source
        if tag=='base':run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',measured_source(r,w,'att-driver.cpp'),'-o',w/'profile.o')
        run('clang++',w/'profile.o',lib,*flags,*helpers,'-o',w/('profile-'+tag))
        probe=w/'boundaries';run('clang++','-O2','-std=c++17','-I',base/'include',r/'boundaries.cpp',lib,ice_lib,*flags,*helpers,'-o',probe)
        boundary[tag]={};records[tag]={}
        for key,info in meta['sets'].items():
            ix=w/(key+'.tsv');v=list(map(int,get(probe,data,ix).split()))
            assert len(v)==4 and v[0]==info['functions'] and v[1]>1000 and (key.endswith('sse2') or v[3]>1000);boundary[tag][key]=v
            for dialect in bins:
                eq=list(map(int,get(w/('compare-'+dialect),w/'base.so',w/(tag+'.so'),data,ix,'32').split()))
                assert eq==[4*(v[1]+v[2]),4*v[1]],(tag,key,dialect,eq,v);records[tag][key+'/'+dialect]=eq
                if tag!='base' and active:
                    nz=list(map(int,get(w/('compare-'+dialect),w/'raw-base.so',raw_bridge,data,ix,'32').split()))
                    assert nz==eq,(tag,key,dialect,nz,eq)
        assert boundary[tag]==boundary['base'] and records[tag]==records['base'];save('boundaries',boundary);save('records',records)
        for dialect in bins:
            exe=w/(dialect+'-'+tag);run('clang++',w/(dialect+'.o'),lib,*flags,*helpers,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
            if active:
                run('clang++',w/(dialect+'.o'),lib,*flags,*helpers,'-Wl,--emit-relocs',
                    '-o',w/(exe.name+'-reloc'))
    for tag in spec:
        for dialect in bins:
            syms=get('nm','--defined-only',w/(dialect+'-'+tag))
            assert ' cs_disasm_iter' in syms and ' iced_run' not in syms and ' iced_create' not in syms
    save('standalone-engines',dict(separate=True))
    amd64={}
    for name in ('putty-complete','libmvec-amd64','openssl-expanded'):
        _,buf,index,bits=cases[name+'/0']
        assert bits=='64'
        amd64[name]=list(map(int,get(w/'compare-att',w/'base.so',w/'entry.so',buf,index,bits).split()))
        assert len(amd64[name])==2 and amd64[name][0] >= amd64[name][1] > 0
    save('private-att64-exact',amd64)
    for tag in spec:
        exe=w/('intel-'+tag)
        selected=('__wrap_X86_decodeRegisterFallback32','writeIntel32Vector','writeVex32IndexedMemory',
                  'writeIntel32Vex3Lane','writeIntel32Vex2ShortMove','intel32_vector_miss')
        raw=get('nm','-nS','--defined-only',exe).splitlines()
        rows={line.split()[-1]: line.split()[:2] for line in raw if
              line.split() and line.split()[-1] in selected}
        for n in selected:
            if n in rows and n not in ('intel32_vector_miss',):
                rows[n].append(get('objdump','-d','--disassemble='+n,exe).split('Disassembly of section')[-1])
        save('selector-placement-'+tag,rows)

    from ownership import proof as ownership
    local_proof={kind:ownership(w/(kind+'-base'),w/(kind+'-entry'))
                 for kind in ('api','att','intel')}
    save('ownership',local_proof)
    for kind,row in local_proof.items():
        assert row["geometry"] and row["exact"],(kind,row)
    from layout_effective import effective_proof
    for name in ('api','att','intel'):
        save('effective-'+name,effective_proof(w/(name+'-base-reloc'),w/(name+'-entry-reloc')))
    from layout import compare as compare_layout
    save('layout-proof',{name:compare_layout(w/(name+'-base'),w/(name+'-entry'),platform.machine()=='x86_64')
                         for name in ('api','att','intel')})
    domains={};callbacks={};fees={}
    guard=w/'guard-att';run('clang++','-std=c++17','-O2','-I',base/'include','-I',r,r/'guard-att.cpp','-ldl','-o',guard)
    cb=w/'callbacks';run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/'callback.cpp','-ldl','-o',cb)
    for k in spec:
        callbacks[k]=json.loads(get(cb,w/'base.so',w/(k+'.so')))
        assert callbacks[k]['callbacks']==542
        if k!='base':
            domains[k]=list(map(int,get(guard,w/'base.so',w/(k+'.so')).split()))
            assert domains[k][0]>domains[k][1]>0
        _,amd,indices,bits=cases['libmvec-amd64/0']
        profile={mode:cost(w,[w/('profile-'+k),'private',str(mode),'1',amd,indices,bits]) for mode in (1,2,4)}
        for v in profile.values():
            v['functions']=v['functions'][:100]
        save('libmvec-profile-'+k,profile)
        for name in meta['sets']:
            for mode in (1,2):
                v=cost(w,[w/('profile-'+k),'capstone',str(mode),'1',data,w/(name+'.tsv'),'32'])
                assert v['domain'][0]==(11123 if name.endswith('sse2') else 8113)
                fees.setdefault(name+'/'+str(mode),{})[k]=v
    save('att-costs',fees);save('callbacks',callbacks);save('guard-domain',domains)
    isa=platform.machine();os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    indices={k:w/(k+'.tsv') for k in meta['sets']};times={}
    spans={k:(data,ix,'32') for k,ix in indices.items()}
    for extra in ('putty-32-0.85','jpeg-avx2-i386','libmvec-amd64','putty-complete','openssl-expanded'):
        _,buf,ix,bits=cases[extra+'/0'];spans[extra]=(buf,ix,bits)


    from openblas import prepare as openblas_corpus
    blas, blas_meta = openblas_corpus(w, json.loads((r/'openblas.json').read_bytes()))
    assert len(blas)==5 and not spans.keys() & blas.keys()
    save('openblas-inputs',blas_meta)
    from vlc import cases as vlc_corpus
    vlc, vlc_meta = vlc_corpus(w, json.loads((r/'vlc.json').read_bytes()))
    assert len(vlc)==6 and not spans.keys() & vlc.keys()
    save('vlc-inputs',vlc_meta)
    spans.update(blas)
    spans.update(vlc)
    exact_vlc={}
    for name, (binary, index, bits) in vlc.items():
        n = list(map(int,get(w/'compare-att',w/'base.so',w/'entry.so',binary,index,bits).split()))
        assert len(n)==2 and n[0]>=n[1]>0,name
        exact_vlc[name]=n
    save('vlc-records-exact',exact_vlc)
    exact_openblas={}
    for name, (binary, index, bits) in blas.items():
        n = list(map(int,get(w/'compare-att',w/'base.so',w/'entry.so',binary,index,bits).split()))
        assert len(n)==2 and n[0]>=n[1]>0,name
        exact_openblas[name]=n
    save('openblas-records-exact',exact_openblas)

    selected=('openblas-i386-core2','openblas-i386-nehalem','vlc-avcodec-avx2','vlc-avcodec-sse2','vlc-x264-sse2',
              'vlc-x264-avx2','vlc-swscale-avx2','putty-32-0.85',
              'libmvec-amd64','putty-complete','openssl-expanded')
    spans={name:spans[name] for name in selected}
    compare_source=w/'compare-intel.cpp'
    compare_source.write_text((r/'address-compare.cpp').read_text().replace('CS_OPT_SYNTAX_ATT','CS_OPT_SYNTAX_INTEL'))
    compare_intel=w/'compare-intel'
    run('clang++','-std=c++17','-O2','-I',base/'include','-I',r,compare_source,'-ldl','-o',compare_intel)
    intel_exact={}
    for name,(binary,index,bits) in spans.items():
        n=list(map(int,get(compare_intel,w/'base.so',w/'entry.so',binary,index,bits).split()))
        assert len(n)==2 and n[0]>=n[1]>0,name
        intel_exact[name]=n
    save('intel-exact',intel_exact)
    for dialect in bins:
        fx=FixedProgram(w,dialect,save,tuple(spec))
        for name,(buf,index,bits) in spans.items():
            target = ('openblas-i386-nehalem','openblas-i386-core2','vlc-x264-sse2','vlc-avcodec-avx2','putty-complete','libmvec-amd64') if dialect=='intel' else (
                'openblas-i386-nehalem','vlc-avcodec-avx2','vlc-x264-sse2')
            if name not in target:
                continue
            for mode in (1,2):
                key=name+'/'+dialect+'/'+str(mode)
                eligible=tuple(spec)
                comps=[s+'/'+engine for s in eligible for engine in ('capstone','private')]+['iced']
                if dialect=='intel' and mode:comps.append('fast')
                labels=[tag+c for tag in comps for c in ('','-copy')]
                def one(tag,reps):
                    stem=tag.removesuffix('-copy');suffix=tag[len(stem):]
                    if '/' in stem:
                        t,engine=stem.split('/');exe=fx.select(t+suffix)
                    else:engine=stem;exe=frozen[dialect]
                    v=list(map(int,get('setarch',isa,'-R',exe,engine,str(mode),str(reps),buf,index,bits).split()))
                    assert len(v)==6 and min(v[:2])>0
                    return v
                once={k:one(k,1) for k in labels};assert len({tuple(v[2:5]) for v in once.values()})==1
                assert len({v[5] for k,v in once.items() if '/' in k})==1
                n=max(1,math.ceil(7e6/min(v[0] for v in once.values())));truth={k:one(k,n)[2:] for k in labels};blocks=[]
                rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
                for _ in range(19):
                    rng.shuffle(labels);block={}
                    for label in labels+labels[::-1]:
                        row=one(label,n);assert row[2:]==truth[label];slot=block.setdefault(label,[0,0]);slot[0]+=row[0];slot[1]+=row[1]
                    blocks.append(block)
                times[key]=dict(inputs=once,repetitions=n,blocks=blocks);save('held-out-timings',times)
    assert len(times)==18 and all(identity(frozen[k])==ids[k] for k in bins)
    save('complete',dict(complete=True,isa=isa,source=spec,iced=m['iced_revision'],frozen=ids,rows=len(times),inputs=meta,per_function_boundaries=boundary['base']))
