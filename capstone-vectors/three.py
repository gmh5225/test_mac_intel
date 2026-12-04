"""Link the exact scored image and run classification in a separate executable."""
from pathlib import Path
import hashlib,json,os,platform,subprocess as sp

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    anchor=json.loads((r/'anchor.json').read_bytes())
    assert platform.machine()=='x86_64' and get('git','-C',base,'write-tree')==anchor['tree']
    exe=w/'score-base';run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe)
    assert sha(lib)==anchor['archive'] and sha(exe)==anchor['score']
    os.symlink(exe,w/'score-records')
    save('cpu-model',json.loads(get('lscpu','-J')))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    probe=w/'base.so';run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',probe)
    from static_pe32 import extend
    panels=extend(w,cases,[probe,probe],get,json.loads((r/'published-panels.json').read_bytes()))
    assert len(panels)==4;save('pe32',panels);probe.unlink()
    from windows import measure
    measure(r,w,base,build,lib,flags,save,cases,anchor)

