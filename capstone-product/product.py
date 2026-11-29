from pathlib import Path
import hashlib,json,time,os,random,shutil,statistics,subprocess as sp,sys,tempfile
r=Path(__file__).resolve().parent;nd=r.parent/'neverd';out=r.parent/'product-evidence';out.mkdir(exist_ok=True)
cs=nd/'third_party/capstone';ll=nd/'third_party/llvm-project'
def save(n,v):(out/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def command(args,label,cwd=None):
    print(label,flush=True)
    with (out/(label+'.log')).open('w')as f:z=sp.run(list(map(str,args)),stdout=f,stderr=sp.STDOUT,cwd=cwd)
    if z.returncode:print((out/(label+'.log')).read_text(errors='replace')[-3500:],flush=True);z.check_returncode()
def git(path,*args):return sp.check_output(['git','-C',path,*args],text=True).strip()
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
m=json.loads((r/'source.json').read_text());dev=m['dev']
assert git(nd,'rev-parse','HEAD')==dev and git(cs,'rev-parse','HEAD')==m['checkout']
assert sha(r/'scoped.patch')==m['scoped']['sha256']
assert git(cs,'write-tree')==m['shipping']['tree']
llvm=git(ll,'rev-parse','HEAD');assert llvm==git(ll,'ls-remote','origin','refs/heads/main').split()[0]
save('source',dict(m,llvm=llvm,prebuilt=False))
t=Path(tempfile.mkdtemp(dir=os.environ['RUNNER_TEMP']));build=t/'build';images={}
try:
    command(['cmake','-S',nd,'-B',build,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers','-DNEVERD_LLVM_PREBUILT=OFF','-DBUILD_TESTING=ON','-DNEVERD_ENABLE_WEB_ANALYSIS=OFF','-DNEVERD_ENABLE_CPU_EMULATION=OFF','-DNEVERD_ENABLE_DRIVER_EMULATION=OFF','-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF','-DNEVERD_BUILD_GUI=OFF'],'configure')
    assert 'NEVERD_LLVM_PREBUILT:BOOL=OFF'in (build/'CMakeCache.txt').read_text()
    dedicated=t/'x86'
    command(['cmake','-G','Ninja','-S',cs,'-B',dedicated,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_INSTALL=OFF'],'configure-x86')
    profiles={'six':build,'x86':dedicated};images={p:{}for p in profiles}
    for name in ('shipping','broad','scoped','extended'):
        command(['git','restore','--source=HEAD','--worktree','--staged','--','.'],'restore-'+name,cs)
        if name!='shipping':
            pat=r/(name+'.patch');assert sha(pat)==m[name]['sha256'];command(['git','apply','--index',pat],'apply-'+name,cs)
        assert git(cs,'write-tree')==m[name]['tree']
        for profile,path in profiles.items():
            label=profile+'-'+name
            argv=[sys.executable,nd/'scripts/build.py',path,'--target','capstone_static','--parallel','4']if profile=='six'else['cmake','--build',path,'--target','capstone_static','--parallel','4']
            command(argv,'build-'+label,nd);assert git(cs,'write-tree')==m[name]['tree'] and not git(cs,'diff','--name-only') and git(ll,'rev-parse','HEAD')==llvm
            lib,=path.rglob('libcapstone.a')
            objects={str(f.relative_to(path)):sha(f) for f in path.rglob('*.c.o')if profile=='x86' or '/capstone' in str(f.relative_to(path))}
            names={Path(k).name for k in objects};assert 'X86Vex32Output.c.o' in names and ('PPCMapping.c.o' in names)==(profile=='six')
            if profile=='six':assert len(objects)>=60
            exe=t/'verify-simple-output'
            command(['clang','-O2','-I',cs/'include',cs/'tests/unit/x86_simple_output.c',lib,'-lm','-o',exe],'link-'+label)
            command([exe],'semantics-'+label)
            images[profile][name]=dict(archive=sha(lib),objects=objects,program=sha(exe),size=lib.stat().st_size)
            save('archives',images)
    isa=os.uname().machine
    expected={'x86':{'scoped':'broad','extended':'broad'},'six':{'scoped':'shipping','extended':'broad'if isa=='x86_64'else'shipping'}}
    for p,stages in images.items():
        old,new=stages['shipping'],stages['broad']
        assert set(old['objects'])==set(new['objects']) and old['archive']!=new['archive']
        assert [Path(k).name for k in old['objects']if old['objects'][k]!=new['objects'][k]]==['X86Vex32Output.c.o']
        for tag,ref in expected[p].items():assert stages[tag]==stages[ref],(p,tag,ref)
    save('product-parity',dict(complete=True,llvm=llvm,neverd=m['dev'],source=m,isa=isa,images=images,expected=expected))
finally:
    shutil.rmtree(t)
    save('cleanup',dict(removed=not t.exists()))
