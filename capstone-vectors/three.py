from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from pe_vectors import prepare
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a,**kw):sp.run(a,check=True,**kw)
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
    from call_cost import measured_source, cost
    frozen={};ids={}
    def identity(f):return [f.stat().st_ino,f.stat().st_size,sha(f)]
    for dialect,archive in bins.items():
        only=measured_source(r,w,'intel-only.cpp' if dialect=='intel' else 'gas-only.cpp')
        f=w/('iced-'+dialect);run('clang++','-O3','-DNDEBUG','-std=c++17',only,archive,*flags,'-o',f);f.chmod(0o555)
        syms=get('nm','--defined-only',f);assert ' iced_run' in syms and ' cs_disasm_iter' not in syms and ' cs_open' not in syms
        frozen[dialect]=f;ids[dialect]=identity(f)
        run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',measured_source(r,w,dialect+'-driver.cpp'),'-o',w/(dialect+'.o'))
        run('clang++','-O2','-std=c++17','-I',base/'include',compare[dialect],'-ldl','-o',w/('compare-'+dialect))
    data=w/'libjpeg-pe32.text';boundary={};records={};hits={};members={};all_hits={}
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        run('clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
        from public_clients import link
        link(r,w,base,lib,flags,tag,save)
        objects={s:hashlib.sha256(sp.check_output(['ar','p',lib,s])).hexdigest() for s in get('ar','t',lib).splitlines()}
        save('archive-'+tag,dict(archive=sha(lib),objects=objects))
        if tag=='base':assert sha(lib)==rd(r/'expected-archives.json')[platform.machine()][tag]
        if tag=='base':base_objects=objects
        members[tag]=sorted(s for s in set(objects)|set(base_objects) if objects.get(s)!=base_objects.get(s));save('changed-members',members)
        unit=w/'cache-unit';run('clang','-O2','-std=c11','-I',base/'include',base/'tests/unit/detail_option.c',lib,'-lm','-o',unit);run(unit)
        seq=w/'transitions';run('clang','-std=c11','-O2','-I',base/'include',r/'transitions.c',lib,'-lm','-o',seq)
        assert [list(map(int,l.split())) for l in get(seq).splitlines()]==rd(r/'transition-oracle.json')
        if tag!='base':
            obj=w/'decoder.o';obj.write_bytes(sp.check_output(['ar','p',lib,'X86DisassemblerDecoder.c.o']))
            refs={l.split()[-1] for l in get('nm','-u',obj).splitlines() if l.split()}
            fixed={'X86_decodeFixedRecord32','X86_decodeFixedRecord64'}
            if tag=='entry':
                assert fixed<=refs,(tag,refs)
            else:
                assert 'X86_intelRecordDecoders' in refs and not fixed.intersection(refs)
                obj.write_bytes(sp.check_output(['ar','p',lib,'X86Module.c.o']))
                module_refs={l.split()[-1] for l in get('nm','-u',obj).splitlines() if l.split()}
                assert fixed<=module_refs,module_refs
        probe=w/'boundaries';run('clang++','-O2','-std=c++17','-I',base/'include',r/'boundaries.cpp',lib,ice_lib,*flags,'-o',probe)
        boundary[tag]={};records[tag]={}
        for key,info in meta['sets'].items():
            ix=w/(key+'.tsv');v=list(map(int,get(probe,data,ix).split()))
            assert len(v)==4 and v[0]==info['functions'] and v[1]>1000 and (key.endswith('sse2') or v[3]>1000);boundary[tag][key]=v
            for dialect in bins:
                eq=list(map(int,get(w/('compare-'+dialect),w/'base.so',w/(tag+'.so'),data,ix,'32').split()))
                assert eq==[4*(v[1]+v[2]),4*v[1]],(tag,key,dialect,eq,v);records[tag][key+'/'+dialect]=eq
        assert boundary[tag]==boundary['base'] and records[tag]==records['base'];save('boundaries',boundary);save('records',records)
        for dialect in bins:
            exe=w/(dialect+'-'+tag);run('clang++',w/(dialect+'.o'),lib,bins[dialect],*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
    domains={};callbacks={};compare=w/'guard'
    run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/'intel-equivalence.cpp','-ldl','-o',compare)
    cb=w/'callbacks';run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/'callback.cpp','-ldl','-o',cb)
    for k in ('entry','records'):
        domains[k]=list(map(int,get(compare,w/'base.so',w/(k+'.so')).split()))
        callbacks[k]=json.loads(get(cb,w/'base.so',w/(k+'.so')))
        assert domains[k]==rd(r/'guard-domain.json') and callbacks[k]['cases']==396
    save('guards',domains);save('callbacks',callbacks)
    isa=platform.machine();os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    indices={k:w/(k+'.tsv') for k in meta['sets']};times={}
    spans={k:(data,ix,'32') for k,ix in indices.items()}
    for extra in ('putty-32-0.85','jpeg-avx2-i386','libmvec-amd64'):
        _,buf,ix,bits=cases[extra+'/0'];spans[extra]=(buf,ix,bits)

    profiles={}
    for sample in ('putty-32-0.85','libjpeg-pe32-sse2'):
        data_,ix,bits=spans[sample]
        # Profile identical function ranges on the frozen source corpus.
        tmp=w/'profile-subset.tsv';tmp.write_text('\n'.join(ix.read_text().splitlines()[:12])+'\n')
        for mode in ('0','2'):
            group={}
            for stage in spec:
                z=cost(w,[w/('intel-'+stage),'capstone',mode,'1',data_,tmp,bits])
                z['top']=z.pop('functions')[:12];group[stage]=z
            assert len({tuple(v['domain']) for v in group.values()})==1
            profiles[sample+'/'+mode]=group
    att_profiles={}
    for api in ('capstone','private'):
        for mode in ('1','2'):
            abc={tag:cost(w,[w/('att-'+tag),api,mode,'1',data,w/'libjpeg-pe32-sse2.tsv','32']) for tag in spec}
            assert len({(tuple(v['domain']),v['output']) for v in abc.values()})==1
            att_profiles[api+'/'+mode]={tag:v['per_record'] for tag,v in abc.items()}
    save('att-costs',att_profiles)
    save('profiles',profiles)
    for dialect in bins:
        fx=FixedProgram(w,dialect,save,tuple(spec))
        for name,(buf,index,bits) in spans.items():
            for mode in ((0,1,2) if dialect=='intel' else (1,2)):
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
    assert len(times)==25 and all(identity(frozen[k])==ids[k] for k in bins)
    from public_samples import check_public
    check_public(r,w,base,cases,save,isa)
    save('complete',dict(complete=True,isa=isa,source=spec,iced=m['iced_revision'],frozen=ids,rows=len(times),inputs=meta,per_function_boundaries=boundary['base']))
