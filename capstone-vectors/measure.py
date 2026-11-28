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
    import shlex
    cfg=next(x for x in rd(build/'compile_commands.json') if Path(x['file']).name=='cs.c')
    cmd=shlex.split(cfg['command']);cmd[cmd.index('-o')+1]=str(w/'wrap.o');cmd[cmd.index('-c')+1]=str(r/'wrap.c');cmd.extend(['-iquote',str(base)]);run(*cmd,cwd=cfg['directory'])
    run('clang++','-O2','-std=c++17','-I',base,'-I',base/'include','-c',r/'hist.cpp','-o',w/'hist.o')
    run('clang++',w/'hist.o',lib,*flags,'-o',w/'plain')
    dec=next(x for x in rd(build/'compile_commands.json')if Path(x['file']).name=='X86DisassemblerDecoder.c')
    original=Path(dec['file']);src=original.read_text();marker='\tif (mcInst)\n\t\treturn readOperandsScan(insn, mcInst, size);\n\tif (readOperands(insn) || finishDecodedInstruction(insn, true))'
    assert src.count(marker)==1
    hook='\tif (fullMCInst && insn->vectorExtensionType != TYPE_EVEX && insn->instructionID != X86_UD1) {\n\t\textern unsigned census_shape;\n\t\tcensus_shape = 1u + insn->spec->operands;\n\t}\n'
    pos=src.index('\tif (readOperands(insn) || finishDecodedInstruction(insn, true))',src.index(marker))
    traced=w/'traced-decoder.c';traced.write_text(src[:pos]+hook+src[pos:])
    cmd=shlex.split(dec['command']);obj=w/Path(cmd[cmd.index('-o')+1]).name
    cmd[cmd.index('-o')+1]=str(obj);cmd[cmd.index('-c')+1]=str(traced);cmd.extend(['-iquote',str(original.parent)]);run(*cmd,cwd=dec['directory'])
    archive=w/'traced.a';shutil.copyfile(lib,archive);entries=get('ar','t',lib).splitlines()
    assert entries.count(obj.name)==1;run('llvm-ar','rcs',archive,obj);assert entries==get('ar','t',archive).splitlines()
    run('clang++',w/'hist.o',w/'wrap.o','-Wl,--wrap=cs_decode_full_insn',archive,*flags,'-o',w/'wrapped')

    results={}
    for name,(mode,data,spans,bits)in cases.items():
        if mode!=2:continue
        def inspect(exe):
            rows=get(exe,bits,data,spans).splitlines()
            hdr=list(map(int,rows.pop(0).split()));values={}
            for line in rows:
                key,total,full,sample,shapes=line.split('\t');values[key]=[int(total),int(full),sample,{int(a):int(b)for a,b in (p.split(':')for p in shapes.split(',')if p)}]
            return hdr,values
        raw,v=inspect(w/'plain');traced,z=inspect(w/'wrapped')
        save('census-header-'+name.split('/')[0],dict(plain=raw,wrapped=traced,differing=[k for k in v.keys() & z.keys() if v[k][0]!=z[k][0]]))
        assert raw[:4]==traced[:4] and raw[4:]==[0,0] and 0<traced[4]<=traced[5]<=traced[1]
        assert set(v)==set(z) and all(v[k][0]==z[k][0] for k in v)
        assert sum(x[0]for x in z.values())==traced[2] and sum(x[1]for x in z.values())==traced[4]
        assert all(not x[3] for x in v.values()) and all(sum(x[3].values())<=x[1] for x in z.values())
        results[name]=dict(plain=raw,traced=traced,forms=z)
    assert len(results)==6;save('canonical-forms',results)
    save('complete',dict(complete=True,source=q,neverd=dev,iced=m['iced_revision'],cpu=get('lscpu'),cases=list(cases)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
