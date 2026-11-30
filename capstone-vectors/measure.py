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
    assert q==rd(r/'source.json')['base'] and q['commit']==m['base_commit']
    assert get('git','-C',root,'rev-parse',dev+':third_party/capstone').strip()==m['checkout_commit']
    patch=r/'source-parent.patch';assert sha(patch)==m['source_patch_sha256']
    if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
    assert get('git','-C',base,'write-tree').strip()==q['tree']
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
    from identity import signature
    stages=rd(r/'source.json');isa=platform.machine();baseline=rd(r/'base-images.json')[isa];expected=rd(r/'expected.json')[isa];images={};comparison={}
    for tag,src in stages.items():
        if tag!='base':
            get('git','-C',base,'restore','--source','HEAD','--staged','--worktree','--','.')
            patch=r/(tag+'.patch');assert sha(patch)==src['sha256'];run('git','-C',base,'apply','--index',patch)
            assert get('git','-C',base,'write-tree').strip()==src['tree'];run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        exe=w/('runner-'+tag);run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe)
        obj={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest()for n in get('ar','t',lib).splitlines()}
        image=dict(archive=sha(lib),score_program=sha(exe),objects=obj);images[tag]=image
        key='X86VexRegisterImmediate.c.o'
        if tag=='base':
            assert all(image[k]==baseline[k]for k in image)
            baseline_obj=sp.check_output(['ar','p',lib,key])
        if tag.startswith('full-') or tag=='base':assert all(image[k]==v for k,v in expected[tag.removeprefix('full-')].items())
        else:
            want='full-'+tag if isa=='x86_64'else'base';ref=images[want]
            delta={k for k in ref['objects']|obj if ref['objects'].get(k)!=obj.get(k)}
            raw=(image==ref)
            if not raw:
                assert isa=='aarch64' and delta=={key},(tag,delta)
                trial_obj=sp.check_output(['ar','p',lib,key]);a=signature(baseline_obj);b=signature(trial_obj)
                assert a==b,(tag,'object',[(k,a[k]==b[k])for k in a])
                a=signature((w/('runner-'+want)).read_bytes());b=signature(exe.read_bytes())
                assert a==b,(tag,'executable',[(k,a[k]==b[k])for k in a])
            comparison[tag]=dict(reference=want,raw_identical=raw,changed_members=sorted(delta),runtime_identical=True)
        save('images',images);save('equivalence',comparison)
    save('complete',dict(complete=True,source=stages,isa=isa,dev=dev,images=images,equivalence=comparison))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
