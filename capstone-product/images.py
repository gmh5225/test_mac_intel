"""Build the three production Capstone archives inside NeverD's actual Release graph."""
from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;nd=r.parent/'neverd';cs=nd/'third_party/capstone';ll=nd/'third_party/llvm-project';out=r.parent/'product-evidence';out.mkdir(exist_ok=True)
read=lambda p:json.loads(p.read_bytes())
def save(name,value):(out/(name+'.json')).write_text(json.dumps(value,indent=2)+'\n')
def get(*a):return sp.check_output(a,text=True).strip()
def run(*a):sp.run(a,check=True)
git=lambda repo,*a:get('git','-C',repo,*a)
sha=lambda v:hashlib.sha256(v).hexdigest()
m=read(r/'source.json');assert git(nd,'rev-parse','HEAD')==m['dev'] and git(nd,'rev-parse','HEAD:third_party/capstone')==git(cs,'rev-parse','HEAD')==m['checkout']
remote=git(ll,'ls-remote','origin','refs/heads/main').split()[0]
if git(ll,'rev-parse','HEAD')!=remote:
    run('git','-C',ll,'fetch','--depth','1','origin',remote);run('git','-C',ll,'checkout','-q','--detach',remote)
assert git(ll,'rev-parse','HEAD')==remote
w=Path(tempfile.mkdtemp(dir=os.environ['RUNNER_TEMP']));imgs={};rows={}
try:
    b=w/'build';run('cmake','-S',nd,'-B',b,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCMAKE_C_FLAGS=-Wno-error=incompatible-pointer-types-discards-qualifiers','-DNEVERD_LLVM_PREBUILT=OFF','-DBUILD_TESTING=ON','-DNEVERD_ENABLE_WEB_ANALYSIS=OFF','-DNEVERD_ENABLE_CPU_EMULATION=OFF','-DNEVERD_ENABLE_DRIVER_EMULATION=OFF','-DNEVERD_ENABLE_PYTHON_PLUGINS=OFF','-DNEVERD_BUILD_GUI=OFF')
    assert 'NEVERD_LLVM_PREBUILT:BOOL=OFF' in (b/'CMakeCache.txt').read_text()
    for tag,info in m['variants'].items():
        if tag!='base':
            path=r/(tag+'.patch');assert sha(path.read_bytes())==info['sha256'];run('git','-C',cs,'apply','--index',path)
        assert git(cs,'write-tree')==info['tree'] and not git(cs,'diff','--name-only')
        run('cmake','--build',b,'--target','capstone_static','--parallel','4')
        lib=b/'third_party/capstone/libcapstone.a';names=get('ar','t',lib).splitlines();assert len(names)==len(set(names))
        objs={n:sha(sp.check_output(['ar','p',lib,n])) for n in names};rows[tag]=objs;imgs[tag]=sha(lib.read_bytes());save('archives',imgs);save('objects',rows)
    assert all(v.keys()==rows['base'].keys() for v in rows.values())
    assert sorted(n for n in rows['scoped'] if rows['scoped'][n]!=rows['base'][n])==['X86MemoryFallback32.c.o']
    save('complete',dict(complete=True,source=m,llvm=remote,prebuilt=False,isa=platform.machine(),compiler=get('clang','--version'),archives=imgs,prototype_and_scoped_identical=imgs['prototype']==imgs['scoped'],different_objects=sorted(n for n in rows['scoped'] if rows['scoped'][n]!=rows['prototype'][n])))
finally:
    usage=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=usage,removed=not w.exists()))
