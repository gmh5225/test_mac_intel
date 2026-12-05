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
    other='reader' if isa=='x86_64' else 'options'
    reference=rd(r/'prior-images.json')[isa]
    natural={};programs={}
    def link(archive,tag,*extra):
        exe=w/('att-'+tag)
        run('clang++',w/'att.o',archive,bins['att'],*flags,*extra,'-o',exe)
        shutil.copy2(exe,w/(exe.name+'-copy'))
        return capture(exe)
    for tag,key in [('base','base'),('changed',other)]:
        v=link(original[key],tag)
        assert sha(original[key])==reference[key]['archive'] and v['file']==reference[key]['program']
        natural[tag]=v;programs[tag]=v
    anchor=natural['base' if isa=='x86_64' else 'changed']['sections']
    def orphans(ss):
        return {k:ss[k][:2] for k in sorted(ss,key=lambda n:ss[n][0]) if ss['.text'][0]<ss[k][0]<ss['.fini'][0]}
    pinned=orphans(anchor);assert len(pinned)>=18 and all(k.startswith('.cs_') for k in pinned)
    for tag,v in natural.items():
        assert {k:x[1] for k,x in orphans(v['sections']).items()}=={k:x[1] for k,x in pinned.items()}
        assert min(x[0] for x in pinned.values())>=sum(v['sections']['.text'][:2])
    script=w/'pinned.lds'
    script.write_text('SECTIONS {\n'+''.join('  %s 0x%x : { *(%s) }\n'%(k,x[0],k) for k,x in pinned.items())+'} INSERT BEFORE .fini;\n')
    for tag,key in [('base','base'),('changed',other)]:
        v=link(original[key],tag+'-fixed','-Wl,-T,'+str(script))
        assert orphans(v['sections'])==pinned
        programs[tag+'-fixed']=v
    save('images',{t:{'file':v['file'],'sections':{k:x[:2] for k,x in v['sections'].items()},'functions':v['functions']} for t,v in programs.items()})
    save('anchors',pinned)
    inputs={s:(w/'libjpeg-pe32.text',w/(s+'.tsv'),'32') for s in meta['sets']}
    for s in ('putty-32-0.85','libmvec-amd64'):
        _,buf,ix,bits=cases[s+'/0'];inputs[s]=(buf,ix,bits)
    for tag,key in [('base','base'),('changed',other)]:
        so=w/(tag+'.so');run('clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',original[key],'-Wl,--no-whole-archive','-lm','-o',so)
        for s in meta['sets']:
            z=list(map(int,get(w/'compare-att',w/'base.so',so,*inputs[s]).split()))
            assert z==[4*(11123 if s.endswith('sse2') else 8113)]*2
    prof={}
    for api in ('capstone','private'):
        for mode in (1,2):
            row={t:cost(w,[w/('att-'+t),api,str(mode),'1',*inputs['libjpeg-pe32-sse2']]) for t in programs}
            assert len({(tuple(v['domain']),v['output']) for v in row.values()})==1
            assert row['base']['total']==row['base-fixed']['total'] and row['changed']['total']==row['changed-fixed']['total']
            prof[api+'/'+str(mode)]={k:v['per_record'] for k,v in row.items()}
    save('profiles',prof)
    fx=FixedProgram(w,'att',save,tuple(programs));times={}
    for s,args in inputs.items():
        for api,mode in [('private',1),('capstone',2)]:
            key='/'.join((s,api,str(mode)));labels=[t+suf for t in programs for suf in ('','-copy')]
            def sample(t,n):
                z=list(map(int,get('setarch',isa,'-R',fx.select(t),api,str(mode),str(n),*args).split()))
                assert len(z)==6 and min(z[:2])>0
                return z
            first={t:sample(t,1) for t in labels};assert len({tuple(v[2:]) for v in first.values()})==1
            n=max(1,math.ceil(12e6/min(v[0] for v in first.values())));truth=sample('base',n)[2:]
            rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']);blocks=[]
            for _ in range(21):
                rng.shuffle(labels);b={}
                for t in labels+labels[::-1]:
                    z=sample(t,n);assert z[2:]==truth
                    pair=b.setdefault(t,[0,0]);pair[0]+=z[0];pair[1]+=z[1]
                blocks.append(b)
            times[key]=dict(reps=n,truth=truth,blocks=blocks);save('timings',times)
    save('complete',dict(complete=True,isa=isa,other=other,inputs=meta,rows=len(times),source=spec))
