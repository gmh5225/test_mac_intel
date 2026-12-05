from pathlib import Path
import collections,hashlib,json,os,platform,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;src=r.parent/'source';out=r.parent/'evidence';out.mkdir(exist_ok=True);manifest=json.loads((r/'source.json').read_bytes())
def run(*args):sp.run(args,check=True)
def save(k,x):(out/(k+'.json')).write_text(json.dumps(x,indent=2)+'\n')
assert sp.check_output(['git','-C',src,'rev-parse','HEAD'],text=True).strip()==manifest['rev']
assert all(hashlib.sha256((src/name).read_bytes()).hexdigest()==value for name,value in manifest['files'].items())
w=Path(tempfile.mkdtemp());profile=os.environ['SCAN_PROFILE'];assert profile in ('full','diet')
try:
    b=w/'build';run('cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_C_COMPILER=clang','-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_DIET='+('ON' if profile=='diet' else 'OFF'))
    run('cmake','--build',b,'--target','capstone_static','--parallel','4')
    exe=w/'check';run('clang','-std=c11','-O2','-I',src/'include',r/'check.c',b/'libcapstone.a','-lm','-o',exe)
    outcomes={}
    for tag in ('prior-test','shared-handle-control','detail_option'):
        unit=w/tag;run('clang','-std=c11','-O2','-I',src/'include',r/(tag+'.c'),b/'libcapstone.a','-lm','-o',unit)
        z=sp.run([unit],capture_output=True,text=True,timeout=180);outcomes[tag]=dict(code=z.returncode,stdout=z.stdout[-900:],stderr=z.stderr[-2000:])
    print(outcomes,flush=True)
    save('complete',dict(complete=True,source=json.loads((r/'variants.json').read_bytes()),host=platform.machine(),profile=profile,archive=hashlib.sha256((b/'libcapstone.a').read_bytes()).hexdigest(),units=outcomes))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

