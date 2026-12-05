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
    failures={};stats={};trailing={};rejections={};subsequent={}
    for i,c in enumerate(manifest['cases']):
        z=sp.run([exe,str(i)],capture_output=True,text=True,timeout=15);flag=c['arch'];totals=stats.setdefault(flag,dict(cases=0,passed=0,insns=0));totals['cases']+=1
        if z.returncode:failures[c['key']]=dict(arch=flag,result=z.returncode,stderr=z.stderr[-1500:])
        else:
            live,expected,remain,errors,off,on,endoff,endon=map(int,z.stdout.split());assert expected==c['count']
            if errors:rejections[c['key']]=errors
            subsequent[c['key']]=[off,on,endoff,endon]
            totals['passed']+=1;totals['insns']+=live
            if live!=expected or remain:trailing[c['key']]=[live,expected,remain]
    save('complete',dict(complete=True,commit=manifest['rev'],host=platform.machine(),profile=profile,stats=stats,failures=failures,trailing=trailing,rejections=rejections,subsequent=subsequent))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

