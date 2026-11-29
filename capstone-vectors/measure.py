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
    assert get('git','-C',root,'rev-parse','HEAD').strip()==dev
    parent=m['checkout_commit']
    for st in ('ifma',):
        q0=rd(r/(st+'.json'));patch=r/(st+'.patch');assert q0['parent']==parent and sha(patch)==q0['sha256']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree').strip()==q0['tree'];parent=q0['commit']
    assert parent==m['base_commit']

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
    for label,kind in [('openssl-ifma','restored'),('openssl-expanded','expanded')]:
        n='libssl3t64-amd64';_,binary,old_index,bits=cases[n+'/1']
        extra=[row[:3]for row in m['provenance'][n]['excluded_incompatible_extents']];assert len(extra)==6
        rows=extra if kind=='restored'else sorted(extra+[list(map(int,x.split()))for x in old_index.read_text().splitlines()])
        ix=w/(label+'.tsv');ix.write_text(''.join('%d %d %d\n'%tuple(v)for v in rows))
        assert len(rows)==(6 if kind=='restored'else 326) and sha(ix)==rd(r/'expanded-indices.json')[label]
        for mode in (0,1,2):cases[label+'/'+str(mode)]=(mode,binary,ix,bits)

    mode,binary,_,bits=cases['putty-64-0.85/0']
    index=r/'putty-complete.tsv'
    assert sha(index)=='cd0a2801739c0079643c89e82fbd0a0af727553d23e61e99ba312dc64f1042bb' and len(index.read_text().splitlines())==2430
    for mode in (0,1,2):cases['putty-complete/'+str(mode)]=(mode,binary,index,bits)
    stages=rd(r/'source.json');libs={};outputs={};states={};coverage={}
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'all-records.cpp','-ldl','-o',w/'compare')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'domain.cpp','-ldl','-o',w/'domain')
    for st in ('base','header','fused'):
        if st!='base':
            patch=r/(st+'.patch');expected=stages[st];assert sha(patch)==expected['sha256']
            run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree').strip()==expected['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        libs[st]=sha(lib);run('clang','-shared','-fPIC','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(st+'.so'))
        if st=='base':continue
        pair=[w/'base.so',w/(st+'.so')];outputs[st]={};states[st]={}
        for api in (0,1):
            obs=list(map(int,get(w/'domain',*pair,str(api)).split()));assert obs[0]==4423680 and obs[2]>0;states[st][str(api)]=obs
        save('evex-domain',states)
        for key,(mode,data,index,bits)in cases.items():
            if mode!=0:continue
            n=key.rsplit('/',1)[0];outputs[st][n]=[list(map(int,get(w/'compare',*pair,data,index,bits,str(i)).split()))for i in range(8)]
        save('record-comparisons',outputs)
    assert states['header']==states['fused'] and outputs['header']==outputs['fused']
    unit=base/'arch/X86/X86DisassemblerDecoder.c';src=unit.read_text();mark='\\tinitializeInstructionHeader(insn, code, codeSize, CS_MODE_64);';assert src.count(mark)==1
    unit.write_text('unsigned long long evex_register_headers,evex_register_tuples;\\n'+src.replace(mark,'\\t++evex_register_headers;\\n'+mark))
    inc=base/'arch/X86/X86GenEVEXFullRegisters.inc';src=inc.read_text();mark='\\treturn X86_DECODE_OPERANDS_READY;';assert src.count(mark)==12
    inc.write_text(src.replace(mark,'\\t++evex_register_tuples;\\n'+mark))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/'counts.cpp',lib,'-ldl','-lm','-o',w/'counts')
    for key,(mode,data,index,bits)in cases.items():
        if mode!=0:continue
        n=key.rsplit('/',1)[0];row={}
        for api in (0,1):
            for att in (0,1):
                for detail in (0,1):
                    out=list(map(int,get(w/'counts',data,index,bits,str(api),str(att),str(detail)).split()))
                    assert out[:2]==outputs['fused'][n][0][:2] and out[2]>=out[3]
                    row['/'.join(('public'if api else'private','att'if att else'intel',str(detail)))]=out
        coverage[n]=row;save('native-coverage',coverage)
    save('complete',dict(complete=True,source=stages,host=platform.machine(),archives=libs,records=sum(x[0]+x[1]for row in outputs['fused'].values()for x in row),domains=states))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
