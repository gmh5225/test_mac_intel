"""Count successful and rejected visits through the actual release's text paths."""
from pathlib import Path
import hashlib
import json
import platform
import subprocess as sp

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def sha(f):
        return hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*args):
        return sp.check_output(args,text=True).strip()
    import os,shutil
    for stage in ('base','records'):
        os.symlink(w/'runner',w/('score-'+stage))
    from firmware_inputs import firmware
    fw,index,evidence=firmware(w,{'base':None})
    reference=json.loads((r/'firmware-reference.json').read_bytes())
    assert all(evidence[k]==reference[k] for k in ('source','extents','code_bytes','code_sha256','extent_sha256','records'))
    cases['seabios16/0']=(0,fw,index,'16');save('firmware',evidence)
    # Use the pinned complete .text baselines and both register/operand policies.
    sp.run(['clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full'],check=True)
    probe=w/'base.so';sp.run(['clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',probe],check=True)
    from static_pe32 import extend
    pe=extend(w,cases,[probe,probe],get,json.loads((r/'published-panels.json').read_bytes()))
    assert len(pe)==4;save('pe32',pe);probe.unlink()
    from measure_windows import measure
    measure(r,w,base,build,lib,ice_lib,flags,save,cases)
