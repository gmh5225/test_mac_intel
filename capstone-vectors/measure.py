from pathlib import Path
import hashlib,itertools,json,math,os,platform,random,shutil,statistics,subprocess as sp,sys,tempfile
r=Path(__file__).resolve().parent;p=r.parent
e=p/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_text())
q=rd(r/'tree.json');m=rd(r/'experiment.json');dev=m['neverd'];base=p/'source';root=p/'neverd-config';ice=p/'iced-source'
def save(name,value):
    f=e/(name+'.json');temp=f.with_suffix('.tmp');temp.write_text(json.dumps(value,indent=2)+'\n');temp.replace(f)
def get(*args,**kwargs):return sp.check_output(args,text=True,**kwargs)
def run(*args,**kwargs):sp.run(args,check=True,**kwargs)
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def interval(values):
    x=sorted(values);n=len(x)
    def rank(q):
        return next(k for k in range(1,n+1) if 40*sum(math.comb(n,i)*k**i*(n-k)**(n-i) for i in range(n//2+1,n+1))>=q*n**n)-1
    return [statistics.median(x),x[rank(1)],x[rank(39)]]
w=Path(tempfile.mkdtemp());project=w/'project';build=w/'build';ad=w/'adapter'
try:
    assert get('git','-C',base,'rev-parse','HEAD').strip()==m['checkout_commit'] and get('git','-C',base,'write-tree').strip()==m['checkout_tree']
    parent=rd(r/'array-parent.json')
    assert parent['source']['commit']==m['checkout_commit']==q['parent']==rd(r/'minimal.json')['parent']
    assert get('git','-C',root,'rev-parse','HEAD').strip()==dev
    assert get('git','-C',ice,'rev-parse','HEAD').strip()==m['iced_revision']
    assert all(sha(r/f)==v for f,v in m['drivers'].items())
    (project/'third_party').mkdir(parents=True);(project/'third_party/capstone').symlink_to(base)
    (project/'cmake').mkdir();cm='cmake/NeverDCapstoneCompilerOptions.inc'
    (project/cm).write_bytes(sp.check_output(['git','-C',root,'show',dev+':'+cm]))
    v=get('git','-C',root,'show',dev+':CMakeLists.txt')
    (project/'CMakeLists.txt').write_text('cmake_minimum_required(VERSION 3.22)\nproject(Layers LANGUAGES C CXX)\n'+v[v.index('# --- Capstone (our fork'):v.index('# --- NeverD CMake helpers')])
    run('cmake','-G','Ninja','-S',project,'-B',build,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
    run('cmake','--build',build,'--target','capstone_static','--parallel','4');lib,=build.rglob('libcapstone.a')
    files={Path(c['file']).name for c in rd(build/'compile_commands.json')};assert {'MipsMapping.c','AArch64Mapping.c','ARMMapping.c','X86Sse64Output.c'}<=files and 'X86PublicOutput.c' not in files
    ad.mkdir()
    for f in ('Cargo.lock','iced.rs'):shutil.copyfile(r/f,ad/f)
    (ad/'Cargo.toml').write_text((r/'Cargo.toml').read_text().replace('ICED_ROOT',str(ice)))
    run('cargo','build','--release','--locked',cwd=ad)
    ice_lib=ad/'target/release/libiced_compare.a'
    shutil.copyfile(r/'driver.cpp',w/'driver.cpp')
    flags=['-lpthread','-lm']+(['-framework','Security','-framework','CoreFoundation','-liconv']if sys.platform=='darwin'else['-ldl','-no-pie'])
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'driver.cpp','-o',w/'driver.o')
    for f in ('frozen_deb.py','jpeg_archive.py','pe_panels.py','pdata.py','pe-images.json','inputs.json','vectors.cpp','libmvec.py','libmvec.json'):shutil.copyfile(r/f,w/f)
    run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/'runner')
    save('linked',dict(archive=sha(lib),program=sha(w/'runner'),drivers=m['drivers'],compiler=get('clang','--version'),rust=get('rustc','--version'),source=q,neverd=dev,iced=m['iced_revision']))
    run('clang++','-O2','-I',base/'include',w/'vectors.cpp',lib,'-o',w/'vectors')
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    cases={}
    inputs=rd(w/'inputs.json');(w/'inputs.json').write_text(json.dumps({n:v for n,v in inputs.items()if n in m['samples']}))
    sys.path.insert(0,str(w));import pe_panels,frozen_deb
    run(sys.executable,'-B',w/'libmvec.py');raw=rd(w/'libmvec.json')
    fixtures=list(itertools.chain([('libmvec-amd64',64,w/'libmvec.text',[(0,raw['bytes'],raw['address'])],raw)],pe_panels.prepare(w),frozen_deb.prepare(w)))
    assert {row[0]for row in fixtures}==set(m["samples"])
    for name,bits,f,spans,_ in fixtures:
        spec=m['provenance'][name]
        assert sha(f)==spec['text_sha256']
        selected=[s for s in spans if tuple(s) not in {tuple(a[:3]) for a in spec['excluded_incompatible_extents']}]
        path=w/(name+'.tsv')
        def emit(v):path.write_text(''.join('%d %d %d\n'%tuple(a) for a in v))
        emit(selected)
        if m['samples'][name]=='simd-functions':
            view=[list(map(int,z.split())) for z in get(w/'vectors',str(bits),f,path).splitlines()]
            assert len(view)==len(selected)
            selected=[s for s,x in zip(selected,view)if x[1]>=8 and x[1]>=.15*x[0]];emit(selected)
        assert sha(path)==spec['extent_sha256']
        checks=[list(map(int,row.split()))for row in get(w/'runner','audit','0','1',f,path,str(bits)).splitlines()]
        assert len(checks)==len(selected) and all(z[3]==z[4] and z[1]==z[5] for z in checks)
        for mode in (0,1,2):
            cases[name+'/'+str(mode)]=(mode,f,path,str(bits))
    assert len(cases)==18
    held=w/'retained-cargo';held.mkdir()
    for item in ('Cargo.toml','Cargo.lock'):shutil.copyfile(ad/item,held/item)
    shutil.copyfile(r/'retained.rs',held/'iced.rs')
    run('cargo','build','--release','--locked',cwd=held)
    (w/'bulk_shared.h').write_text((r/'bulk.cpp').read_text().split('static void plan(')[0])
    retained=w/'retained'
    run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base/'include','-I',w,r/'retained.cpp',lib,held/'target/release/libiced_compare.a',*flags,'-o',retained)
    reference=rd(r/'retained-reference.json')
    methods=('time','intel','fast','fast-fresh')
    receipts={};timing={};natural={}
    cpuid=get('lscpu');save('allocation-sources',dict(revision=m['checkout_commit'],iced=m['iced_revision'],neverd=dev,program=sha(retained),library=sha(lib),active_cpu=sorted(os.sched_getaffinity(0)),cpu=cpuid))
    for name in ('putty-32-0.85','putty-64-0.85','libmvec-amd64','libssl3t64-i386'):
        unused,text,bounds,guest=cases[name+'/0']
        for detail in (0,1):
            key=name+'/'+str(detail)
            for limit in (0,64,1024):
                cell=key+'/'+str(limit)
                def invoke(method,reps):
                    vals=list(map(int,get(retained,method,guest,text,bounds,str(detail),str(reps),str(limit)).split()))
                    assert len(vals)==13 and min(vals[:2])>0 and vals[-1]>0
                    return vals
                once={t:invoke(t,1)for t in (*methods,'oracle','audit')}
                assert all(v[2:7]==reference['shipping/'+key]for v in once.values()),(cell,once)
                assert {tuple(once[t][9:11]) for t in (*methods,'audit')}=={tuple(once['time'][9:11])}
                assert once['audit'][-5]==once['time'][-5] and once['fast'][8:12]==once['fast-fresh'][8:12]
                if limit==0:natural[key]={t:v[2:9]for t,v in once.items()}
                else:assert natural[key]=={t:v[2:9]for t,v in once.items()},(cell,once,natural[key])
                receipts[cell]={t:v[2:]for t,v in once.items()}
                save('retained-groups',receipts)
                reps=max(1,round(18_000_000/max(once['time'][:2])))
                expected={t:invoke(t,reps)[2:12]for t in methods}
                rng=random.Random('complete-instruction-groups/'+cell);blocks=[]
                for pair in range(11):
                    order=list(methods);rng.shuffle(order);z={}
                    for t in order+order[::-1]:
                        v=invoke(t,reps);assert v[2:12]==expected[t],(cell,t,v,expected[t])
                        rec=z.setdefault(t,[0,0,0])
                        rec[0]+=v[0];rec[1]+=v[1];rec[2]=max(rec[2],v[12])
                    blocks.append(z)
                timing[cell]=dict(reps=reps,cycles=blocks)
                save('retained-timing',timing)
    assert len(timing)==len(receipts)==24
    save('complete',dict(complete=True,samples=4,cases=24,capstone=m['checkout_commit'],iced=m['iced_revision'],neverd=dev))
finally:
    size=sum(a.stat().st_size for a in w.rglob('*')if a.is_file()and not a.is_symlink())
    shutil.rmtree(w);save('cleanup',dict(bytes=size,removed=not w.exists()))

