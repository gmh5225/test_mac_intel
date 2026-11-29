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
    outputs={}
    control={}
    archives={}
    for traced in (False,True):
        if traced:
            f=base/'arch/X86/X86OutputOptions.h'
            h=f.read_text()
            original='#define X86_OUTPUT_UNSUPPORTED(handle, mode_mismatch)'
            assert h.count(original)==1
            h=h.replace(original,'#define OBSERVE_OUTPUT_OPTIONS(handle, mode_mismatch)')
            pos=h.rindex('#endif')
            observe = """extern unsigned long long path_count[3];
static inline bool observeOutputOptions(bool unsupported)
{
    ++path_count[0];
    path_count[2] += unsupported;
    return unsupported;
}
#define X86_OUTPUT_UNSUPPORTED(handle, mode_mismatch) observeOutputOptions(OBSERVE_OUTPUT_OPTIONS(handle, mode_mismatch))

"""
            f.write_text(h[:pos]+observe+h[pos:])
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        archives[str(int(traced))]=sha(lib)
        exe=w/'observe'
        sp.run(['clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/'records.cpp',lib,*flags,'-o',exe],check=True)
        for case,(mode,raw,ranges,bits) in cases.items():
            if mode:continue
            name=case.rsplit('/',1)[0]
            for api in ('public','private'):
                for kind,detail in [('text','0'),('detail','1')]:
                    key='/'.join((name,api,kind))
                    lines=get(exe,raw,ranges,bits,detail,str(int(api=='private'))).splitlines()
                    summary=list(map(int,lines[0].split()));rows={}
                    for line in lines[1:]:
                        col=line.split('\t')
                        rows[col[0]]=[*map(int,col[1:5]),col[5] if len(col)>5 else '']
                    assert sum(row[0] for row in rows.values())==sum(summary[:2])
                    basis=[summary,{k:v[0] for k,v in rows.items()}]
                    if traced:
                        assert control[key]==basis,key
                        outputs[key]=dict(summary=summary,rows=rows)
                    else:
                        assert all(row[1:4]==[0,0,0] for row in rows.values())
                        control[key]=basis
    assert len(outputs)==36 and archives['0']!=archives['1']
    save('counts',outputs)
    save('complete',dict(complete=True,source=json.loads((r/'tree.json').read_bytes()),isa=platform.machine(),archives=archives,keys=len(outputs)))

