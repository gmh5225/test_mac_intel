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
        if tag=='base':base_objects=objects
        members[tag]=sorted(s for s in set(objects)|set(base_objects) if objects.get(s)!=base_objects.get(s));save('changed-members',members)
        unit=w/'cache-unit';run('clang','-O2','-std=c11','-I',base/'include',base/'tests/unit/detail_option.c',lib,'-lm','-o',unit);run(unit)
        seq=w/'transitions';run('clang','-std=c11','-O2','-I',base/'include',r/'transitions.c',lib,'-lm','-o',seq)
        assert [list(map(int,l.split())) for l in get(seq).splitlines()]==rd(r/'transition-oracle.json')
        if tag!='base':
            obj=w/'decoder.o';obj.write_bytes(sp.check_output(['ar','p',lib,'X86DisassemblerDecoder.c.o']))
            refs={l.split()[-1] for l in get('nm','-u',obj).splitlines() if l.split()}
            want={'X86_decodeFixedRecord32','X86_decodeFixedRecord64'}
            assert want<=refs,(tag,refs,want)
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
    isa=platform.machine()
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    assert rd(r.parent/'evidence'/'archive-base.json')['archive']==rd(r/'expected-base.json')[isa]
    for tag in ('entry','records'):
        want={'X86DisassemblerDecoder.c.o','X86Sse64Output.c.o','X86Vex32Output.c.o'}
        want.add('cs.c.o' if tag=='entry' else 'X86Module.c.o')
        assert set(members[tag])==want,(tag,members,want)
    assert rd(r.parent/'evidence'/'archive-entry.json')['archive']==rd(r/'expected-entry.json')[isa]
    libraries = {s: rd(r.parent / 'evidence' / ('archive-' + s + '.json'))['archive'] for s in spec}
    assert libraries == rd(r / 'expected-libraries.json')[isa]
    profiles = {}
    for sample in meta['sets']:
        index = w / (sample + '.tsv')
        count = 11123 if sample.endswith('sse2') else 8113
        assert boundary['base'][sample][1:3] == [count, 0]
        for dialect in bins:
            programs = {'base': (w / (dialect + '-base'), 'capstone'),
                        'records': (w / (dialect + '-records'), 'capstone'),
                        'iced': (frozen[dialect], 'iced')}
            if dialect == 'intel':
                programs['fast'] = (frozen[dialect], 'fast')
            group = {}
            for engine, (program, api) in programs.items():
                group[engine] = {}
                for mode in ((1, 3, 4, 2) if engine == 'fast' else (0, 1, 3, 4, 2)):
                    measurement = cost(w, [program, api, str(mode), '1', data, index, '32'])
                    assert measurement['domain'][:2] == [count, 0]
                    group[engine][str(mode)] = measurement
                assert group[engine]['3']['output'] == group[engine]['1']['output']
            assert len({tuple(v['domain']) for row in group.values() for v in row.values()}) == 1
            for mode in group['base']:
                assert group['base'][mode]['output'] == group['records'][mode]['output']
            profiles[sample + '/' + dialect] = group
            save('phase-profiles', profiles)
    assert all(identity(frozen[k]) == ids[k] for k in bins)
    save('complete', dict(complete=True, isa=isa, source=spec, iced=m['iced_revision'],
                          archives=libraries, inputs=meta, rows=len(profiles), frozen=ids,
                          records=records, boundaries=boundary))
