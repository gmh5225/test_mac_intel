"""Count original full-string searches on real images and check every candidate output."""
from pathlib import Path
import hashlib,subprocess as sp
from instrument import instrument
def measure(root,w,src,build,lib,stage,cases,save,domain=False):
    path=src/'arch/X86/X86Mapping.c';old=path.read_text()
    digest=lambda:hashlib.sha256(lib.read_bytes()).hexdigest()
    def run(*args):return sp.check_output(args,text=True).strip()
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    original=digest()
    try:
        path.write_text(instrument(old,stage));rebuild()
        exe=w/'count-searches';run('clang','-O2','-I',src/'include',root/'probe.c',lib,'-lm','-o',exe)
        rows={k:list(map(int,run(exe,f,i,b,str(m)).split()))for k,(m,f,i,b)in cases.items()if m in (1,2)}
        assert len(rows)==18 and all(z[3]>=z[4]>=z[5] for z in rows.values())
        save('detail-loads-'+stage,dict(records=rows))
        if domain:
            so=w/('broadcast-'+stage+'.so');run('clang','-shared','-fPIC','-I',src/'include',root/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
            if stage!='base':
                records=list(map(int,run(w/'detail-domain',w/'broadcast-base.so',so).split()))
                assert records[0]>500000 and records[1]>5000;save('full-mapping-'+stage,records)
    finally:
        path.write_text(old);rel=str(path.relative_to(src))
        assert run('git','-C',src,'hash-object',rel)==run('git','-C',src,'rev-parse',':'+rel)
        run('git','-C',src,'update-index','--refresh');rebuild();assert digest()==original

