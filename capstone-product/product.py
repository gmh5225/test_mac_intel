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
    for name in ('shipping','scoped'):
        if name=='scoped':command(['git','apply','--index',r/'scoped.patch'],'apply-scoped',cs)
        assert git(cs,'write-tree')==m[name]['tree']
        command([sys.executable,nd/'scripts/build.py',build,'--target','capstone_static','--parallel','4'],'build-'+name,nd)
        assert git(cs,'write-tree')==m[name]['tree'] and not git(cs,'diff','--name-only') and git(ll,'rev-parse','HEAD')==llvm
        lib,=build.rglob('libcapstone.a')
        objects={str(f.relative_to(build)):sha(f) for f in build.rglob('*.c.o') if '/capstone' in str(f.relative_to(build))}
        names={Path(k).name for k in objects}
        assert len(objects)>=60 and {'PPCDisassembler.c.o','PPCInstPrinter.c.o','PPCMapping.c.o','X86ATTInstPrinter.c.o','RISCVMapping.c.o'}<=names
        images[name]=dict(archive=sha(lib),objects=objects,size=lib.stat().st_size)
    assert images['shipping']==images['scoped']
    save('product-parity',dict(complete=True,llvm=llvm,neverd=m['dev'],source=m,isa=os.uname().machine,images=images))
finally:
    shutil.rmtree(t)
    save('cleanup',dict(removed=not t.exists()))
