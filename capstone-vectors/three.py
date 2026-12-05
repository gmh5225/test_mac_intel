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
        assert sha(lib)==rd(r/'expected-archives.json')[platform.machine()][tag]
        shutil.copyfile(lib,w/(tag+'.a'))
    isa=platform.machine()
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    original={tag:w/(tag+'.a') for tag in ('base','entry')}
    selected={'options':'cs.c.o','reader':'X86DisassemblerDecoder.c.o'}
    def members(ar):
        seq=get('ar','t',ar).splitlines();assert len(seq)==len(set(seq))
        return {name:hashlib.sha256(sp.check_output(['ar','p',ar,name])).hexdigest() for name in seq}
    images={k:members(a) for k,a in original.items()}
    assert images['base'].keys()==images['entry'].keys()
    assert {n for n,v in images['entry'].items() if images['base'][n]!=v}==set(selected.values())
    stats={}
    for tag,obj in selected.items():
        ar=w/(tag+'.a');shutil.copyfile(original['base'],ar);part=w/obj
        part.write_bytes(sp.check_output(['ar','p',original['entry'],obj]))
        run('ar','rD',ar,part)
        objhash=members(ar);assert list(objhash)==list(images['base'])
        assert all(v==(images['entry'] if name==obj else images['base'])[name] for name,v in objhash.items())
        original[tag]=ar
    from writer_layout import capture
    inputs={s:(w/'libjpeg-pe32.text',w/(s+'.tsv'),'32') for s in meta['sets']}
    for s in ('putty-32-0.85','libmvec-amd64'):
        _,buf,ix,bits=cases[s+'/0'];inputs[s]=(buf,ix,bits)
    layouts={};canonical=rd(r/'original-images.json')[isa]
    for tag,ar in original.items():
        so=w/(tag+'.so');run('clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',ar,'-Wl,--no-whole-archive','-lm','-o',so)
        exe=w/('att-'+tag);run('clang++',w/'att.o',ar,bins['att'],*flags,'-o',exe);shutil.copy2(exe,w/(exe.name+'-copy'))
        layout=capture(exe);layouts[tag]=dict(file=layout['file'],functions=layout['functions'])
        if tag in canonical:
            assert layouts[tag]['functions']==canonical[tag]['functions'],(tag,isa)
        for s in meta['sets']:
            row=list(map(int,get(w/'compare-att',w/'base.so',so,*inputs[s]).split()))
            assert row==[4*(11123 if s.endswith('sse2') else 8113)]*2,(tag,s,row)
        stats[tag]=dict(archive=sha(ar),program=sha(exe),member=selected.get(tag),changed={n:v for n,v in members(ar).items() if images['base'][n]!=v})
    save('mixed-images',stats);save('mixed-layouts',layouts)
    profiles={}
    for api in ('capstone','private'):
        for mode in ('1','2'):
            rows={}
            for tag in original:
                v=cost(w,[w/('att-'+tag),api,mode,'1',*inputs['libjpeg-pe32-sse2']]);rows[tag]=v
            assert len({(tuple(v['domain']),v['output']) for v in rows.values()})==1
            if api=='private':
                assert len({v['total'] for v in rows.values()})==1
            profiles[api+'/'+mode]=rows
    save('profiles',profiles)
    fx=FixedProgram(w,'att',save,tuple(original));times={}
    for s,(buf,ix,bits) in inputs.items():
        for mode in (1,2):
            for api in ('capstone','private'):
                key='/'.join((s,str(mode),api));labels=[tag+suffix for tag in original for suffix in ('','-copy')]
                def sample(label,reps):
                    out=get('setarch',isa,'-R',fx.select(label),api,str(mode),str(reps),buf,ix,bits)
                    row=list(map(int,out.split()));assert len(row)==6 and min(row[:2])>0
                    return row
                initial={k:sample(k,1) for k in labels};assert len({tuple(v[2:]) for v in initial.values()})==1
                n=max(1,math.ceil(1.2e7/min(v[0] for v in initial.values())))
                truth=sample('base',n)[2:];blocks=[];rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
                for _ in range(21):
                    rng.shuffle(labels);block={}
                    for label in labels+labels[::-1]:
                        row=sample(label,n);assert row[2:]==truth
                        pair=block.setdefault(label,[0,0]);pair[0]+=row[0];pair[1]+=row[1]
                    blocks.append(block)
                times[key]=dict(n=n,truth=truth,blocks=blocks);save('att-timings',times)
    save('complete',dict(complete=True,isa=isa,source=spec,inputs=meta,images=stats,rows=len(times)))

